#include "openblood/decompiled.h"
#include "M09_M09_Civilian.h"
#include "module-support.h"
#include "M09_M09_Piershooter.h"

#define M09_M09_PIERSHOOTER_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    union { \
        u32 shooterFlags; \
        struct { \
            u8 holdsLeftHandItem : 1; \
            u8 shootCrocsStarted : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 importedInt2D0; \
    REF foodItem; \
    REF importedRef2D8; \
    REF importedRef2DC; \
    REF importedRef2E0; \
    s32 waitDuration; \
    REF weaponDropSpot; \
    REF weaponItem; \
    REF weaponDropTarget;

typedef struct {
    M09_M09_PIERSHOOTER_VARIABLES
} M09_M09_Piershooter_Variables;
typedef char check_m09_m09_piershooter_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Piershooter_Variables) == 0x2f4) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    M09_M09_CIVILIAN_PLAYGESTUREANIMATIONS_ARGUMENTS
    anim drunkStand;
    anim laugh1;
    anim laugh2;
    anim laugh3;
    anim shoot1;
    anim shoot2;
    anim shoot3;
    anim lookLR;
    u8 unknown26[2];
} M09_M09_Piershooter_PlayGestureAnimations_Frame;
typedef char check_m09_m09_piershooter_playgestureanimations_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Piershooter_PlayGestureAnimations_Frame) == 0x28) ? 1 : -1];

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
    SC_POINTER_TYPED_WORD(void *)dropMoveResult;
    s32 foodMoveResult;
    u8 unknown20[4];
    f32 y;
    u8 unknown28[4];
} M09_M09_Piershooter_DrinkBreakState_run_Frame;
typedef char check_m09_m09_piershooter_drinkbreakstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Piershooter_DrinkBreakState_run_Frame) == 0x2c) ? 1 : -1];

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
} M09_M09_Piershooter_CheerState_run_Frame;
typedef char check_m09_m09_piershooter_cheerstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Piershooter_CheerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomRoll;
    s32 moveResult;
} M09_M09_Piershooter_ShootCrocsState_run_Frame;
typedef char check_m09_m09_piershooter_shootcrocsstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Piershooter_ShootCrocsState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 flag14_3 : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 weaponDist;
    SC_POINTER_TYPED_WORD(void *)foodMoveResult;
    SC_POINTER_TYPED_WORD(void *)spotMoveResult;
    SC_POINTER_TYPED_WORD(void *)weaponMoveResult;
} M09_M09_Piershooter_PutDownDrinkState_run_Frame;
typedef char check_m09_m09_piershooter_putdowndrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Piershooter_PutDownDrinkState_run_Frame) == 0x28) ? 1 : -1];

extern s8 M09_M09_Piershooter_savedStatic10;
extern s8 M09_M09_Piershooter_savedStatic11;
extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
extern const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ApplyDamage_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_UseWaypointObject_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Civilian_KeyholeReactionState;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToVisibleBody_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_InterruptConsumeObjectThread_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_LieDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AimWeaponAtObject_fc;
extern const STATECONTROLLER Alllevels_Human_SleepState;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartHurtReaction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_F118_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeEnded_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandlePickedUpWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_F158_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_BeforeSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AskForHelp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpDrinkWithLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemLeftHand100Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemLeftHand120Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemLeftHand75Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemLeftHandDefaultAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithRightHand_fc;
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
extern const STATECONTROLLER M09_M09_Civilian_CoupleChatState;
extern const STATECONTROLLER M09_M09_Civilian_DeclineDrinkState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtTargetUnlessFighting_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayStandAnimation_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_root_enter_fc;
extern const STATECONTROLLER M09_M09_Civilian_WalkToToiletState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_AdjustFinalPerceptionLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_WarnHitmanState;
extern const SCRIPTCREATOR __ob_script_M09_M09_Civilian;
extern const STATECONTROLLER M09_M09_Civilian_root;
extern const STATECONTROLLER M09_M09_Civilian_DrinkState;
extern const STATECONTROLLER M09_M09_Civilian_WeddingGuestState;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M09_M09_Civilian_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;
extern anim M09_M09_Civilian_savedAnim_AI_Point_Direction;
extern anim M09_M09_Piershooter_savedAnim_Drunk_Stand;
extern anim M09_M09_Piershooter_savedAnim__Special_Laugh_01;
extern anim M09_M09_Piershooter_savedAnim__Special_Laugh_02;
extern anim M09_M09_Piershooter_savedAnim__Special_Laugh_03;
extern anim M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01;
extern anim M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02;
extern anim M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03;
extern s16 M09_M09_Piershooter_savedShootCrocs03StartFrame;
extern s16 M09_M09_Piershooter_savedShootCrocs03SecondShotFrame;
extern s16 M09_M09_Piershooter_savedShootCrocs01StartFrame;
extern s16 M09_M09_Piershooter_savedShootCrocs02StartFrame;
extern anim M09_M09_Piershooter_savedAnim_UpperBody_LookLeftRight;
extern anim M09_M09_Piershooter_savedAnim_UpperBody_Shrug_Shoulder;
extern u8 M09_M09_Piershooter_savedOnDrinkBreak;

const FUNCTIONCONTROLLER M09_M09_Piershooter_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_PlayGestureAnimations_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_SlipLeftHandItemIfHolding_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShooterState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShooterState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_DrinkBreakState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_DrinkBreakState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_DrinkBreakState_run_fc;
const STATECONTROLLER M09_M09_Piershooter_DrinkBreakState;
const FUNCTIONCONTROLLER M09_M09_Piershooter_CheerState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_CheerState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_CheerState_run_fc;
const STATECONTROLLER M09_M09_Piershooter_CheerState;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsState_run_fc;
const STATECONTROLLER M09_M09_Piershooter_ShootCrocsState;
const FUNCTIONCONTROLLER M09_M09_Piershooter_PutDownDrinkState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_PutDownDrinkState_run_fc;
const STATECONTROLLER M09_M09_Piershooter_PutDownDrinkState;
const STATECONTROLLER M09_M09_Piershooter_ShooterState;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ReactToDangerousPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_OnStandUp_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ReactToStrangePerception_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsVariantOne_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsVariantTwo_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsTwice_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_root_run_fc;
const STATECONTROLLER M09_M09_Piershooter_root;
const FUNCTIONCONTROLLER M09_M09_Piershooter_FireWeaponIfInView_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_EnableHoldAnimations_fc;
const FUNCTIONCONTROLLER M09_M09_Piershooter_DisableHoldAnimations_fc;
f32 Alllevels_Human_PickUpDrinkWithLeftHand(ScriptState *pSS);
f32 M09_M09_Piershooter_root_enter(ScriptState *pSS);
void M09_M09_Piershooter_Imports(ScriptState *pSS);
f32 M09_M09_Piershooter_PlayGestureAnimations(ScriptState *pSS);
f32 M09_M09_Piershooter_SlipLeftHandItemIfHolding(ScriptState *pSS);
void M09_M09_Piershooter_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Piershooter_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Piershooter_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Piershooter_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Piershooter_ShooterState_enter(ScriptState *pSS);
f32 M09_M09_Piershooter_ShooterState_destroy(ScriptState *pSS);
f32 M09_M09_Piershooter_DrinkBreakState_enter(ScriptState *pSS);
f32 M09_M09_Piershooter_DrinkBreakState_destroy(ScriptState *pSS);
f32 M09_M09_Piershooter_DrinkBreakState_run(ScriptState *pSS);
f32 M09_M09_Piershooter_CheerState_enter(ScriptState *pSS);
f32 M09_M09_Piershooter_CheerState_destroy(ScriptState *pSS);
void M09_M09_Piershooter_CheerState_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Piershooter_CheerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Piershooter_CheerState_run(ScriptState *pSS);
f32 M09_M09_Piershooter_ShootCrocsState_enter(ScriptState *pSS);
f32 M09_M09_Piershooter_ShootCrocsState_destroy(ScriptState *pSS);
f32 M09_M09_Piershooter_ShootCrocsState_run(ScriptState *pSS);
f32 M09_M09_Piershooter_PutDownDrinkState_enter(ScriptState *pSS);
void M09_M09_Piershooter_PutDownDrinkState_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Piershooter_PutDownDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Piershooter_PutDownDrinkState_run(ScriptState *pSS);
f32 M09_M09_Piershooter_ReactToDangerousPerception(ScriptState *pSS);
f32 M09_M09_Piershooter_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M09_M09_Piershooter_OnStandUp(ScriptState *pSS);
f32 M09_M09_Piershooter_ReactToStrangePerception(ScriptState *pSS);
f32 M09_M09_Piershooter_ReactToSuspiciousPerception(ScriptState *pSS);
f32 M09_M09_Piershooter_ReactToThreateningPerception(ScriptState *pSS);
void M09_M09_Piershooter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Piershooter_ShootCrocsVariantOne(ScriptState *pSS);
f32 M09_M09_Piershooter_ShootCrocsVariantTwo(ScriptState *pSS);
f32 M09_M09_Piershooter_ShootCrocsTwice(ScriptState *pSS);
f32 M09_M09_Piershooter_root_run(ScriptState *pSS);
void M09_M09_Piershooter_StaticImports(ScriptState *pSS);
void M09_M09_Piershooter_Initialize(void);
f32 M09_M09_Piershooter_FireWeaponIfInView(ScriptState *pSS);
f32 M09_M09_Piershooter_EnableHoldAnimations(ScriptState *pSS);
f32 M09_M09_Piershooter_DisableHoldAnimations(ScriptState *pSS);
void M09_M09_Piershooter_UnpackResources(ScriptState *pSS);
void M09_M09_Piershooter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Piershooter_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &M09_M09_Piershooter_ReactToStrangePerception_fc,
    &M09_M09_Piershooter_ReactToSuspiciousPerception_fc,
    &M09_M09_Piershooter_ReactToThreateningPerception_fc,
    &M09_M09_Piershooter_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M09_M09_Civilian_AdjustFinalPerceptionLevel_fc,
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
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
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
    &M09_M09_Piershooter_DisableUpperBodyHoldAnimations_fc,
    &M09_M09_Piershooter_OnStandUp_fc,
    &Alllevels_Human_SaveInterruptedState_fc,
    &Alllevels_Human_PressButton_fc,
    &Alllevels_Human_AskForHelp_fc,
    &Alllevels_Human_OnFleeStarted_fc,
    &Alllevels_Human_OnFleeEnded_fc,
    &Alllevels_Armed_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc,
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
    &Alllevels_Armed_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Armed_SetThreatAndObjectResponseStates_fc,
    &Alllevels_Armed_AfterInterestResponse_fc,
    &M09_M09_Piershooter_PlayGestureAnimations_fc,
    &M09_M09_Civilian_PlayStandAnimation_fc,
    &M09_M09_Civilian_LookAtTargetUnlessFighting_fc,
    &M09_M09_Piershooter_FireWeaponIfInView_fc,
    &M09_M09_Piershooter_ShootCrocsVariantOne_fc,
    &M09_M09_Piershooter_ShootCrocsTwice_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M09_M09_Piershooter_virtual_states[] = {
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
    &Alllevels_Armed_PickUpDroppedWeaponState,
    &Alllevels_Armed_FightFromCoverState,
    &M09_M09_Civilian_WeddingGuestState,
    &M09_M09_Civilian_DrinkState,
    &M09_M09_Civilian_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
};
const FUNCTIONCONTROLLER M09_M09_Piershooter_root_enter_fc = { M09_M09_Piershooter_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_PlayGestureAnimations_fc = { M09_M09_Piershooter_PlayGestureAnimations, sizeof(M09_M09_Piershooter_PlayGestureAnimations_Frame), SC_LOCALS_SIZE(M09_M09_Piershooter_PlayGestureAnimations_Frame, drunkStand), 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_SlipLeftHandItemIfHolding_fc = { M09_M09_Piershooter_SlipLeftHandItemIfHolding, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShooterState_enter_fc = { M09_M09_Piershooter_ShooterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShooterState_destroy_fc = { M09_M09_Piershooter_ShooterState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_DrinkBreakState_enter_fc = { M09_M09_Piershooter_DrinkBreakState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_DrinkBreakState_destroy_fc = { M09_M09_Piershooter_DrinkBreakState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_DrinkBreakState_run_fc = { M09_M09_Piershooter_DrinkBreakState_run, sizeof(M09_M09_Piershooter_DrinkBreakState_run_Frame), SC_LOCALS_SIZE(M09_M09_Piershooter_DrinkBreakState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_CheerState_enter_fc = { M09_M09_Piershooter_CheerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_CheerState_destroy_fc = { M09_M09_Piershooter_CheerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_CheerState_run_fc = { M09_M09_Piershooter_CheerState_run, sizeof(M09_M09_Piershooter_CheerState_run_Frame), SC_LOCALS_SIZE(M09_M09_Piershooter_CheerState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsState_enter_fc = { M09_M09_Piershooter_ShootCrocsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsState_destroy_fc = { M09_M09_Piershooter_ShootCrocsState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsState_run_fc = { M09_M09_Piershooter_ShootCrocsState_run, sizeof(M09_M09_Piershooter_ShootCrocsState_run_Frame), SC_LOCALS_SIZE(M09_M09_Piershooter_ShootCrocsState_run_Frame, randomRoll), 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_PutDownDrinkState_enter_fc = { M09_M09_Piershooter_PutDownDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_PutDownDrinkState_run_fc = { M09_M09_Piershooter_PutDownDrinkState_run, sizeof(M09_M09_Piershooter_PutDownDrinkState_run_Frame), SC_LOCALS_SIZE(M09_M09_Piershooter_PutDownDrinkState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ReactToDangerousPerception_fc = { M09_M09_Piershooter_ReactToDangerousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_DisableUpperBodyHoldAnimations_fc = { M09_M09_Piershooter_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_OnStandUp_fc = { M09_M09_Piershooter_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ReactToStrangePerception_fc = { M09_M09_Piershooter_ReactToStrangePerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ReactToSuspiciousPerception_fc = { M09_M09_Piershooter_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ReactToThreateningPerception_fc = { M09_M09_Piershooter_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsVariantOne_fc = { M09_M09_Piershooter_ShootCrocsVariantOne, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsVariantTwo_fc = { M09_M09_Piershooter_ShootCrocsVariantTwo, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_ShootCrocsTwice_fc = { M09_M09_Piershooter_ShootCrocsTwice, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_root_run_fc = { M09_M09_Piershooter_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_FireWeaponIfInView_fc = { M09_M09_Piershooter_FireWeaponIfInView, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_EnableHoldAnimations_fc = { M09_M09_Piershooter_EnableHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Piershooter_DisableHoldAnimations_fc = { M09_M09_Piershooter_DisableHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Piershooter_root = { &M09_M09_Piershooter_root_run_fc, &M09_M09_Piershooter_root_enter_fc, 0, 0, M09_M09_Piershooter_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Piershooter_DrinkBreakState = { &M09_M09_Piershooter_DrinkBreakState_run_fc, &M09_M09_Piershooter_DrinkBreakState_enter_fc, &M09_M09_Piershooter_DrinkBreakState_destroy_fc, 0, M09_M09_Piershooter_functions, 3, 7, &M09_M09_Piershooter_ShooterState, 0 };
const STATECONTROLLER M09_M09_Piershooter_CheerState = { &M09_M09_Piershooter_CheerState_run_fc, &M09_M09_Piershooter_CheerState_enter_fc, &M09_M09_Piershooter_CheerState_destroy_fc, M09_M09_Piershooter_CheerState_messages, M09_M09_Piershooter_functions, 3, 7, &M09_M09_Piershooter_ShooterState, 0 };
const STATECONTROLLER M09_M09_Piershooter_ShootCrocsState = { &M09_M09_Piershooter_ShootCrocsState_run_fc, &M09_M09_Piershooter_ShootCrocsState_enter_fc, &M09_M09_Piershooter_ShootCrocsState_destroy_fc, 0, M09_M09_Piershooter_functions, 3, 7, &M09_M09_Piershooter_ShooterState, 0 };
const STATECONTROLLER M09_M09_Piershooter_PutDownDrinkState = { &M09_M09_Piershooter_PutDownDrinkState_run_fc, &M09_M09_Piershooter_PutDownDrinkState_enter_fc, 0, M09_M09_Piershooter_PutDownDrinkState_messages, M09_M09_Piershooter_functions, 3, 7, &M09_M09_Piershooter_ShooterState, 0 };
const STATECONTROLLER M09_M09_Piershooter_ShooterState = { &SuspendState_run_fc, &M09_M09_Piershooter_ShooterState_enter_fc, &M09_M09_Piershooter_ShooterState_destroy_fc, 0, M09_M09_Piershooter_functions, 2, 7, &M09_M09_Piershooter_root, 0 };
static const SCRIPTIMPORT M09_M09_Piershooter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern anim M09_M09_Piershooter_savedAnim_Drunk_Stand;
extern anim M09_M09_Piershooter_savedAnim__Special_Laugh_01;
extern anim M09_M09_Piershooter_savedAnim__Special_Laugh_02;
extern anim M09_M09_Piershooter_savedAnim__Special_Laugh_03;
extern anim M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01;
extern anim M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02;
extern anim M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03;
extern anim M09_M09_Piershooter_savedAnim_UpperBody_LookLeftRight;
extern anim M09_M09_Piershooter_savedAnim_UpperBody_Shrug_Shoulder;
extern u8 M09_M09_Piershooter_savedOnDrinkBreak;
extern s16 M09_M09_Piershooter_savedShootCrocs01StartFrame;
extern s16 M09_M09_Piershooter_savedShootCrocs02StartFrame;
extern s16 M09_M09_Piershooter_savedShootCrocs03StartFrame;
extern s16 M09_M09_Piershooter_savedShootCrocs03SecondShotFrame;
static const SAVEGAMESTATICS M09_M09_Piershooter_statics[] = { { SGST_RAW, sizeof(M09_M09_Piershooter_savedAnim_Drunk_Stand), &M09_M09_Piershooter_savedAnim_Drunk_Stand }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedAnim__Special_Laugh_01), &M09_M09_Piershooter_savedAnim__Special_Laugh_01 }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedAnim__Special_Laugh_02), &M09_M09_Piershooter_savedAnim__Special_Laugh_02 }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedAnim__Special_Laugh_03), &M09_M09_Piershooter_savedAnim__Special_Laugh_03 }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01), &M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01 }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02), &M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02 }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03), &M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03 }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedAnim_UpperBody_LookLeftRight), &M09_M09_Piershooter_savedAnim_UpperBody_LookLeftRight }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedAnim_UpperBody_Shrug_Shoulder), &M09_M09_Piershooter_savedAnim_UpperBody_Shrug_Shoulder }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedOnDrinkBreak), &M09_M09_Piershooter_savedOnDrinkBreak }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedStatic10), &M09_M09_Piershooter_savedStatic10 }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedStatic11), &M09_M09_Piershooter_savedStatic11 }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedShootCrocs01StartFrame), &M09_M09_Piershooter_savedShootCrocs01StartFrame }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedShootCrocs02StartFrame), &M09_M09_Piershooter_savedShootCrocs02StartFrame }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedShootCrocs03StartFrame), &M09_M09_Piershooter_savedShootCrocs03StartFrame }, { SGST_RAW, sizeof(M09_M09_Piershooter_savedShootCrocs03SecondShotFrame), &M09_M09_Piershooter_savedShootCrocs03SecondShotFrame }, { SGST_END, 0, 0 } };
typedef struct {
    f32 shotInterval;
    u8 unknown4[56];
} M09_M09_Piershooter_ShooterState_Variables;
typedef char check_m09_m09_piershooter_shooterstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Piershooter_ShooterState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M09_M09_Piershooter_ShooterState_Variables shooterState;
    M09_M09_Civilian_StateVariables inherited;
} M09_M09_Piershooter_StateVariables;

const SCRIPTCREATOR __ob_script_M09_M09_Piershooter = {
    "M09_M09_Piershooter",
    sizeof(M09_M09_Piershooter_Variables),
    sizeof(M09_M09_Piershooter_StateVariables),
    &M09_M09_Piershooter_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Piershooter_virtual_states,
    M09_M09_Piershooter_ProcessMessage,
    M09_M09_Piershooter_Initialize,
    M09_M09_Piershooter_statics,
    M09_M09_Piershooter_Imports,
    M09_M09_Piershooter_StaticImports,
    M09_M09_Piershooter_UnpackResources,
    M09_M09_Piershooter_UnpackStaticResources,
    M09_M09_Piershooter_properties
};


typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} Alllevels_Human_PickUpDrinkWithLeftHand_Children;

f32 Alllevels_Human_PickUpDrinkWithLeftHand(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *next2;
    Alllevels_Human_AttachItemToLeftHand_Frame *next3;
    LocalVarEntry *pFrame;
    M09_M09_Piershooter_PickUpDrink_Frame *frame;
    volatile M09_M09_Piershooter_PickUpDrink_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    M09_M09_Piershooter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Piershooter_PickUpDrink_Frame *)pFrame;
    vframe = (volatile M09_M09_Piershooter_PickUpDrink_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Human_PickUpDrinkWithLeftHand_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PickUpDrinkWithLeftHand_Children);
        pFrame->m_lExitFunctionIndex = 5;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (vframe->drinkAnimByte & 1) {
            animationClip = pScriptVariables->pickUpDrink;
        } else {
            animationClip = pScriptVariables->pickUpChampagne;
        }
        vframe->clip = animationClip;
        vframe->pickUpSucceeded = 0;
        if (ScriptImports.Item__Getowner(vframe->item) != 0) {
            goto copy_drink_pickup_result;
        }
        if (ScriptImports.Item__Isitemhidden(vframe->item)) {
            goto copy_drink_pickup_result;
        }
        vframe->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vframe->clip, eMeta_PICKUP);
        if (vframe->metakeyframenr < 0) {
            vframe->metakeyframenr = 0x12;
        }
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = vframe->clip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
copy_drink_pickup_result:
        *(volatile s8 *)&frame->frameFlags = ((u32)(*(volatile u8 *)&frame->extraFlags & 0xFF) >> 1) & 1;
        break;
    case 2:
        next3 = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next3->actor = pSS->m_rThis;
        next3->item = vframe->item;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        vframe->attached = next->frameFlags;
        vframe->pickUpSucceeded = *(volatile u8 *)&frame->extraFlags;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = vframe->clip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        goto copy_drink_pickup_result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M09_M09_Piershooter_PlayGestureAnimations_Frame M09_M09_Piershooter_PlayGestureAnimations;
} M09_M09_Piershooter_root_enter_Children;

f32 M09_M09_Piershooter_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Piershooter_root_enter_Children);
    u32 inputSize;
    u32 weapon;
    M09_M09_Piershooter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->weaponItem = 0;
        pScriptVariables->shootCrocsStarted = 0;
        pScriptVariables->holdsLeftHandItem = 0;
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Piershooter_PlayGestureAnimations_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->upperBodyLocked = 1;
        weapon = ScriptImports.Zhm3Actor__Getweapon(pSS->m_rThis);
        pScriptVariables->weaponItem = weapon;
        pScriptVariables->idleState = &M09_M09_Piershooter_ShootCrocsState;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 4:
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Piershooter_Imports(ScriptState *pSS) {
    M09_M09_Piershooter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedInt2D0, sizeof(pScriptVariables->importedInt2D0));
    SF.Input(&pScriptVariables->importedRef2DC, sizeof(pScriptVariables->importedRef2DC));
    SF.Input(&pScriptVariables->foodItem, sizeof(pScriptVariables->foodItem));
    SF.Input(&pScriptVariables->waitDuration, sizeof(pScriptVariables->waitDuration));
    SF.Input(&pScriptVariables->weaponDropSpot, sizeof(pScriptVariables->weaponDropSpot));
    SF.Input(&pScriptVariables->importedRef2D8, sizeof(pScriptVariables->importedRef2D8));
    SF.Input(&pScriptVariables->weaponDropTarget, sizeof(pScriptVariables->weaponDropTarget));
    SF.Input(&pScriptVariables->importedRef2E0, sizeof(pScriptVariables->importedRef2E0));
}

f32 M09_M09_Piershooter_PlayGestureAnimations(ScriptState *pSS) {
    struct LoadAnimsFrame {
        LocalVarEntry header;
        volatile anim shrug;
        volatile anim drunkStand;
        volatile anim laugh1;
        volatile anim laugh2;
        volatile anim laugh3;
        volatile anim shoot1;
        volatile anim shoot2;
        volatile anim shoot3;
        volatile anim lookLR;
        u16 pad_26;
    };
    struct LoadAnimArgs {
        LocalVarEntry header;
        anim result;
        u16 pad_16;
        const char *name;
        volatile anim cached;
    };
    typedef char check_pier_f183_layout[(sizeof(void *) != 4 || (sizeof(struct LoadAnimsFrame) == 0x28 && sizeof(struct LoadAnimArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct LoadAnimsFrame *frame = (struct LoadAnimsFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        struct LoadAnimArgs *args = (struct LoadAnimArgs *)pFrame->m_pNextVariables;
        args->name = "/Drunk/Stand";
        args->cached = M09_M09_Piershooter_savedAnim_Drunk_Stand;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct LoadAnimArgs *args = (struct LoadAnimArgs *)pFrame->m_pNextVariables;
        args->name = "/_Special/Laugh_01";
        frame->drunkStand = args->result;
        M09_M09_Piershooter_savedAnim_Drunk_Stand = frame->drunkStand;
        args->cached = M09_M09_Piershooter_savedAnim__Special_Laugh_01;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct LoadAnimArgs *args = (struct LoadAnimArgs *)pFrame->m_pNextVariables;
        args->name = "/_Special/Laugh_02";
        frame->laugh1 = args->result;
        M09_M09_Piershooter_savedAnim__Special_Laugh_01 = frame->laugh1;
        args->cached = M09_M09_Piershooter_savedAnim__Special_Laugh_02;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    }
    case 4: {
        struct LoadAnimArgs *args = (struct LoadAnimArgs *)pFrame->m_pNextVariables;
        args->name = "/_Special/Laugh_03";
        frame->laugh2 = args->result;
        M09_M09_Piershooter_savedAnim__Special_Laugh_02 = frame->laugh2;
        args->cached = M09_M09_Piershooter_savedAnim__Special_Laugh_03;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    }
    case 5: {
        struct LoadAnimArgs *args = (struct LoadAnimArgs *)pFrame->m_pNextVariables;
        args->name = "/_Special/Shoot_Crocs_01";
        frame->laugh3 = args->result;
        M09_M09_Piershooter_savedAnim__Special_Laugh_03 = frame->laugh3;
        args->cached = M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    }
    case 6: {
        struct LoadAnimArgs *args = (struct LoadAnimArgs *)pFrame->m_pNextVariables;
        args->name = "/_Special/Shoot_Crocs_02";
        frame->shoot1 = args->result;
        M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01 = frame->shoot1;
        args->cached = M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    }
    case 7: {
        struct LoadAnimArgs *args = (struct LoadAnimArgs *)pFrame->m_pNextVariables;
        args->name = "/_Special/Shoot_Crocs_03";
        frame->shoot2 = args->result;
        M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02 = frame->shoot2;
        args->cached = M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    }
    case 8: {
        struct LoadAnimArgs *args = (struct LoadAnimArgs *)pFrame->m_pNextVariables;
        args->name = "/UpperBody/LookLeftRight";
        frame->shoot3 = args->result;
        M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03 = frame->shoot3;
        args->cached = M09_M09_Piershooter_savedAnim_UpperBody_LookLeftRight;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    }
    case 9: {
        struct LoadAnimArgs *args = (struct LoadAnimArgs *)pFrame->m_pNextVariables;
        args->name = "/UpperBody/Shrug_Shoulder";
        frame->lookLR = args->result;
        M09_M09_Piershooter_savedAnim_UpperBody_LookLeftRight = frame->lookLR;
        args->cached = M09_M09_Piershooter_savedAnim_UpperBody_Shrug_Shoulder;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    }
    case 10: {
        s16 existingKey = M09_M09_Piershooter_savedShootCrocs01StartFrame;
        frame->shrug = ((const struct LoadAnimArgs *)pFrame->m_pNextVariables)->result;
        M09_M09_Piershooter_savedAnim_UpperBody_Shrug_Shoulder = frame->shrug;
        if (existingKey == 0) {
            M09_M09_Piershooter_savedShootCrocs01StartFrame = ScriptImports.Zlink__Getmetakeyframenr(
                pSS->m_rThis, M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01, eMeta_SHOOT_START);
            M09_M09_Piershooter_savedShootCrocs02StartFrame = ScriptImports.Zlink__Getmetakeyframenr(
                pSS->m_rThis, M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02, eMeta_SHOOT_START);
            M09_M09_Piershooter_savedShootCrocs03StartFrame = ScriptImports.Zlink__Getmetakeyframenr(
                pSS->m_rThis, M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03, eMeta_SHOOT_START);
            M09_M09_Piershooter_savedShootCrocs03SecondShotFrame = ScriptImports.Zlink__Getmetakeynrframenr(
                pSS->m_rThis, M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03, eMeta_SHOOT_START, 1);
        }
        break;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_SlipLeftHandItemIfHolding(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Piershooter_Variables *pScriptVariables;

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
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            pScriptVariables->holdsLeftHandItem = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_InterruptConsumeObjectThread_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Piershooter_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Piershooter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Piershooter_CheerState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Piershooter_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, shooterFlags)];
        u32 flags;
    } PiershooterVariables;
    typedef char check_piershooter_variables[(sizeof(void *) != 4 || sizeof(PiershooterVariables) == 0x2D0) ? 1 : -1];
    enum { ShootingForFun = 0x2 };
    const ScriptActorDamage *damage = pData;
    REF attacker = SF.FindScriptStateByRef(damage->rowner, "m09.m09_piershooter");

    if (attacker != 0) {
        ScriptState *alien = SF.GetAlienScriptState(attacker);
        if (alien == NULL) {
            SF.Sleep(-2.0f);
            return;
        }
        if (((const PiershooterVariables *)alien->m_pScriptVariables)->flags & ShootingForFun) {
            return;
        }
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            void (*process)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = creator->m_pParentCreator;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            void (*process)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = creator->m_pParentCreator;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        }
    }
}

void M09_M09_Piershooter_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Piershooter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        __ob_rt_call(pSS, frame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Piershooter_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        REF shooter;
    } ShotReactionArguments;
    const ScriptPerception *perception = pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(M09_M09_Civilian_LookAtTargetUnlessFighting_Frame));

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_Sound_Shot || perception->type == ePerceptionType_Sound_SilentShot) {
        if (ScriptImports.Fightcontroller__Iscombathappening()) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
                const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
                void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
                pSS->m_pMessageHandler = pParent;
                if (pProcess != NULL) {
                    pProcess(pSS, msg, pData);
                    break;
                }
            }
        }
        if (perception->source == Alllevels_Perceptionconverter_savedHitman && perception->distance < 500.0f) {
            ((volatile ShotReactionArguments *)pFrame)->shooter = perception->source;
            __ob_rt_call_any(pSS, pFrame, 4, &M09_M09_Civilian_LookAtTargetUnlessFighting_fc);
        }
    } else if (perception->type != ePerceptionType_Sound_Impact && perception->type != ePerceptionType_WeaponVisible && perception->type != ePerceptionType_Sound_Distraction && perception->type != ePerceptionType_Sound_Empty) {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
            void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
            pSS->m_pMessageHandler = pParent;
            if (pProcess != NULL) {
                pProcess(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(pFrame);
}

typedef union {
    M09_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Piershooter_ShooterState_enter_Children;

f32 M09_M09_Piershooter_ShooterState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 alertLevel;
    } AlertLevelArguments;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *nextState;
    } StateArguments;
    LocalVarEntry *pFrame;
    M09_M09_Piershooter_Variables *variables;
    M09_M09_Piershooter_ShooterState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Piershooter_ShooterState_enter_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Piershooter_ShooterState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->moveSet = eMoveSet_DRUNK;
        state->shotInterval = 0.0f;
        ((AlertLevelArguments *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Suspicious;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        state->shotInterval = variables->fireInterval;
        variables->fireInterval = 0.0f;
        variables->lookAtEnabled = 0;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        if (variables->holdsLeftHandItem) {
            variables->holdsLeftHandItem = 0;
            ((StateArguments *)pFrame->m_pNextVariables)->nextState = &M09_M09_Piershooter_DrinkBreakState;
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

f32 M09_M09_Piershooter_ShooterState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Piershooter_Variables *pScriptVariables;
    M09_M09_Piershooter_ShooterState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = eMoveSet_NORMAL;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2: {
        M09_M09_Piershooter_Variables *shooter = pScriptVariables;
        const M09_M09_Piershooter_ShooterState_Variables *state = pStateVariables;
        shooter->fireInterval = state->shotInterval;
        pScriptVariables->lookAtEnabled = 1;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_DrinkBreakState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Piershooter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Piershooter_DrinkBreakState;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_DrinkBreakState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_UseWaypointObject_Frame Alllevels_Basefunc_UseWaypointObject;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaceRightHandItemAtObject_Frame Alllevels_Human_PlaceRightHandItemAtObject;
    Alllevels_Human_StartEatingBites_Frame Alllevels_Human_StartEatingBites;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M09_M09_Piershooter_PickUpDrink_Frame Alllevels_Human_PickUpDrinkWithLeftHand;
} M09_M09_Piershooter_DrinkBreakState_run_Children;

f32 M09_M09_Piershooter_DrinkBreakState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PierShooterVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *resumeState;
        u8 pad_02C[0xC0];
        ScriptFlagWord actorFlags;
        u8 pad_0F0[0x1E4];
        REF foodItem;
        u8 pad_2D8[0xC];
        s32 waitDuration;
        REF weaponDropSpot;
        REF weaponItem;
        REF weaponDropTarget;
    };
    struct DrinkBreakFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[SC_MEMBER_OFFSET(M09_M09_Piershooter_DrinkBreakState_run_Frame, dropMoveResult) - (SC_MEMBER_OFFSET(M09_M09_Piershooter_DrinkBreakState_run_Frame, frameFlags) + 1)];
        SC_POINTER_TYPED_WORD(void *)dropMoveResult;
        s32 foodMoveResult;
        v3 foodPos;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile u8 runFollowUp : 1;
        u8 : 7;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PutDownWeaponArgs {
        LocalVarEntry header;
        volatile u8 copyDirection : 1;
        u8 : 7;
        u8 pad_15[3];
        REF item;
        REF target;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct PickupFoodArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        REF item;
    };
    struct PickUpItemWithLeftHandArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        uptr item;
    };
    struct ConsumeItemArgs {
        LocalVarEntry header;
        s32 mode;
        s32 bites;
        REF item;
    };
    struct WaitArgs {
        LocalVarEntry header;
        s32 duration;
    };
    typedef char check_pier_s2_layout[(sizeof(void *) != 4 || (sizeof(struct PierShooterVars) == 0x2F4 && sizeof(struct DrinkBreakFrame) == 0x2C && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PutDownWeaponArgs) == 0x20 && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct PickupFoodArgs) == 0x1C && sizeof(struct ConsumeItemArgs) == 0x20 && sizeof(struct WaitArgs) == 0x18)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Piershooter_DrinkBreakState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Piershooter_Variables *vars = pSS->m_pScriptVariables;
    struct DrinkBreakFrame *frame = (struct DrinkBreakFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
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
        if (ScriptImports.Item__Getowner(vars->weaponItem) == pSS->m_rThis) {
            volatile struct MoveToSpotArgs *moveArgs =
                (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->weaponDropSpot;
            moveArgs->callback = NULL;
            moveArgs->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        goto walk_to_food;
    case 2: {
        volatile struct PutDownWeaponArgs *putArgs;
        frame->dropMoveResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
        putArgs = (volatile struct PutDownWeaponArgs *)pFrame->m_pNextVariables;
        putArgs->item = vars->weaponItem;
        putArgs->target = vars->weaponDropTarget;
        putArgs->copyDirection = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
walk_to_food:
        {
            volatile struct MoveToSpotArgs *moveArgs;
            vars->status &= ~BASEFUNC_STATUS_IS_ARMED;
            moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->foodItem;
            moveArgs->callback = NULL;
            moveArgs->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 4: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        REF food = vars->foodItem;
        frame->foodMoveResult = (sptr)((const struct MoveToSpotArgs *)faceArgs)->result;
        faceArgs->target = food;
        faceArgs->flags.b0 = 0;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->flags.b0 = ((const struct FaceTargetArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->idleState = &M09_M09_Piershooter_PutDownDrinkState;
        ScriptImports.Scene__Getobjectposition(&frame->foodPos, vars->foodItem);
        if (frame->foodPos.y < 190.0f) {
            ((volatile struct PickUpItemWithLeftHandArgs *)pFrame->m_pNextVariables)->item = vars->foodItem;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        } else {
            volatile struct PickupFoodArgs *pickArgs = (volatile struct PickupFoodArgs *)pFrame->m_pNextVariables;
            pickArgs->item = vars->foodItem;
            pickArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PickUpDrinkWithLeftHand_fc);
            return SC_CONTINUE;
        }
    case 6:
        frame->flags.b1 = ((const struct PickUpItemWithLeftHandArgs *)pFrame->m_pNextVariables)->result.b0;
        if (!frame->flags.b1) {
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    case 7:
    case 9:
eat_food:
        {
            volatile struct ConsumeItemArgs *eatArgs = (volatile struct ConsumeItemArgs *)pFrame->m_pNextVariables;
            eatArgs->item = vars->foodItem;
            eatArgs->mode = 0;
            eatArgs->bites = (s32)(ScriptImports.Engine__Random() * 3.0f + 2.0f);
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_StartEatingBites_fc);
            return SC_CONTINUE;
        }
    case 8:
        frame->flags.b2 = ((const struct PickupFoodArgs *)pFrame->m_pNextVariables)->result.b0;
        if (!frame->flags.b2) {
            __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
        goto eat_food;
    case 10:
        ((volatile struct WaitArgs *)pFrame->m_pNextVariables)->duration = vars->waitDuration;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_UseWaypointObject_fc);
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

f32 M09_M09_Piershooter_CheerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Piershooter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->shootingTarget);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_CheerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Piershooter_CheerState_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Piershooter_CheerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_activate:
        M09_M09_Piershooter_CheerState_on_activate(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Piershooter_CheerState_run_Children;

f32 M09_M09_Piershooter_CheerState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PierShooterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, shootingTarget)];
        REF pointTarget;
    };
    struct CheerFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_pier_s3_layout[(sizeof(void *) != 4 || (sizeof(struct PierShooterVars) == 0x2C0 && sizeof(struct CheerFrame) == 0x18 && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Piershooter_CheerState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PierShooterVars *vars = (const struct PierShooterVars *)pSS->m_pScriptVariables;
    struct CheerFrame *frame = (struct CheerFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        faceArgs->target = vars->pointTarget;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlayAnimArgs *animArgs;
        frame->flags.b0 = ((const struct FaceTargetArgs *)pFrame->m_pNextVariables)->result.b0;
        switch (M09_M09_Piershooter_savedStatic11) {
        case 0:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/RandomRedneckWhoops/M09_RRW_01WGM");
            break;
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/RandomRedneckWhoops/M09_RRW_02WGM");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/RandomRedneckLaughs/M09_RRL_03WGM");
            break;
        }
        if ((s8)(M09_M09_Piershooter_savedStatic11 = (u8)(M09_M09_Piershooter_savedStatic11 + 1)) == 3) {
            M09_M09_Piershooter_savedStatic11 = 0;
        }
        animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = M09_M09_Civilian_savedAnim_AI_Point_Direction;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M09_M09_Piershooter_ShootCrocsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Piershooter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Piershooter_ShootCrocsState;
        pScriptVariables->shootCrocsStarted = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_ShootCrocsState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Piershooter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->shootCrocsStarted = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Piershooter_ShootCrocsState_run_Children;

f32 M09_M09_Piershooter_ShootCrocsState_run(ScriptState *pSS) {
    struct PierShooterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, status)];
        ScriptFlagWord actorFlags;
        u8 pad_0F0[SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, importedInt2D0) - SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, secondsUntilDizzy)];
        s32 shooterSlot;
        u8 pad_2D4[SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, importedRef2DC) - SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, foodItem)];
        REF pierSpot;
    };
    struct PierShootFrame {
        LocalVarEntry header;
        volatile f32 randomRoll;
        s32 moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        volatile u8 runFollowUp : 1;
        u8 : 7;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct DrawWeaponArgs {
        LocalVarEntry header;
        volatile u8 waitForLinkAction : 1;
        u8 : 7;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_pier_s4_layout[(sizeof(void *) != 4 || (sizeof(struct PierShooterVars) == 0x2E0 && sizeof(struct PierShootFrame) == 0x1C && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct DrawWeaponArgs) == 0x18 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PierShooterVars *vars = (const struct PierShooterVars *)pSS->m_pScriptVariables;
    struct PierShootFrame *frame = (struct PierShootFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Piershooter_ShootCrocsState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Piershooter_ShootCrocsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (!M09_M09_Piershooter_savedOnDrinkBreak && (s8)M09_M09_Piershooter_savedStatic10 == vars->shooterSlot) {
            if (0.3f < ScriptImports.Engine__Random()) {
                M09_M09_Piershooter_savedOnDrinkBreak = 1;
                if ((s8)(M09_M09_Piershooter_savedStatic10 = (u8)(M09_M09_Piershooter_savedStatic10 + 1)) == 3) {
                    M09_M09_Piershooter_savedStatic10 = 0;
                }
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M09_M09_Piershooter_DrinkBreakState;
                __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 2: {
        volatile struct MoveToSpotArgs *moveArgs =
            (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->spot = vars->pierSpot;
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        moveArgs->callback = NULL;
        moveArgs->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->moveResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        if (vars->actorFlags.word & 0x80U) {
            ((volatile struct DrawWeaponArgs *)pFrame->m_pNextVariables)->waitForLinkAction = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
    case 4:
        if (vars->actorFlags.word & 0x80U) {
            frame->randomRoll = ScriptImports.Engine__Random();
            if (frame->randomRoll < 0.9f) {
                if (frame->randomRoll < 0.6f) {
                    if (frame->randomRoll < 0.3f) {
                        __ob_rt_call(pSS, pFrame, 5, &M09_M09_Piershooter_ShootCrocsVariantOne_fc);
                        return SC_CONTINUE;
                    }
                    if (vars->shooterSlot == 2) {
                        __ob_rt_call(pSS, pFrame, 6, &M09_M09_Piershooter_ShootCrocsVariantOne_fc);
                        return SC_CONTINUE;
                    }
                    __ob_rt_call(pSS, pFrame, 7, &M09_M09_Piershooter_ShootCrocsVariantTwo_fc);
                    return SC_CONTINUE;
                }
                __ob_rt_call(pSS, pFrame, 8, &M09_M09_Piershooter_ShootCrocsTwice_fc);
                return SC_CONTINUE;
            } else {
                if (frame->randomRoll < 0.96f) {
                    if (frame->randomRoll < 0.93f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M09/Oneliners/RandomRedneckLaughs/M09_RRL_01WGM");
                        ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
                        {
                            volatile struct PlayAnimArgs *animArgs =
                                (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                            animArgs->clip = M09_M09_Piershooter_savedAnim__Special_Laugh_01;
                            animArgs->mode = ANIMCON_StopMatching;
                        }
                        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    }
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M09/Oneliners/RandomRedneckLaughs/M09_RRL_02WGM");
                    ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
                    {
                        volatile struct PlayAnimArgs *animArgs =
                            (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                        animArgs->clip = M09_M09_Piershooter_savedAnim__Special_Laugh_02;
                        animArgs->mode = ANIMCON_StopMatching;
                    }
                    __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M09/Oneliners/RandomRedneckLaughs/M09_RRL_03WGM");
                ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
                {
                    volatile struct PlayAnimArgs *animArgs =
                        (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = M09_M09_Piershooter_savedAnim__Special_Laugh_03;
                    animArgs->mode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        } else {
            frame->randomRoll = ScriptImports.Engine__Random();
            if (frame->randomRoll < 0.6f) {
                if (frame->randomRoll < 0.3f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M09/Oneliners/RandomRedneckLaughs/M09_RRL_01WGM");
                    {
                        volatile struct PlayAnimArgs *animArgs =
                            (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                        animArgs->clip = M09_M09_Piershooter_savedAnim__Special_Laugh_01;
                        animArgs->mode = ANIMCON_StopMatching;
                    }
                    __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M09/Oneliners/RandomRedneckLaughs/M09_RRL_02WGM");
                {
                    volatile struct PlayAnimArgs *animArgs =
                        (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = M09_M09_Piershooter_savedAnim__Special_Laugh_02;
                    animArgs->mode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/RandomRedneckLaughs/M09_RRL_03WGM");
            {
                volatile struct PlayAnimArgs *animArgs =
                    (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = M09_M09_Piershooter_savedAnim__Special_Laugh_03;
                animArgs->mode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 5:
        goto reload_5;
    case 6:
        goto reload_6;
    case 7:
        goto reload_7;
    case 8:
        goto reload_8;
reload_5:
reload_6:
reload_7:
reload_8:
        ScriptImports.Zhm3Actor__Reloadweapon(pSS->m_rThis, 0);
        goto loop_next;
    case 9:
        goto enable_ub_9;
    case 10:
        goto enable_ub_10;
    case 11:
        goto enable_ub_11;
enable_ub_9:
enable_ub_10:
enable_ub_11:
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
        goto loop_next;
    case 12:
        goto loop_next_12;
    case 13:
        goto loop_next_13;
    case 14:
        goto loop_next_14;
loop_next_12:
loop_next_13:
loop_next_14:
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

f32 M09_M09_Piershooter_PutDownDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Piershooter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Piershooter_PutDownDrinkState;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Piershooter_PutDownDrinkState_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Piershooter_PutDownDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_consumeobjectthreadinterrupted:
        M09_M09_Piershooter_PutDownDrinkState_on_consumeobjectthreadinterrupted(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    Alllevels_Human_PutDownDrinkFromLeftHand_Frame Alllevels_Human_PutDownDrinkFromLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Piershooter_PutDownDrinkState_run_Children;

f32 M09_M09_Piershooter_PutDownDrinkState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PierShooterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, idleState)];
        const STATECONTROLLER *resumeState;
        u8 pad_02C[SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, status) - SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, approachSource)];
        ScriptFlagWord actorFlags;
        u8 pad_0F0[SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, foodItem) - SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, secondsUntilDizzy)];
        REF foodItem;
        REF foodSpot;
        u8 pad_2DC[SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, weaponDropSpot) - SC_MEMBER_OFFSET(M09_M09_Piershooter_Variables, importedRef2DC)];
        REF weaponSpot;
        REF weaponItem;
    };
    struct ReturnWeaponFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[SC_MEMBER_OFFSET(M09_M09_Piershooter_PutDownDrinkState_run_Frame, weaponDist) - (SC_MEMBER_OFFSET(M09_M09_Piershooter_PutDownDrinkState_run_Frame, frameFlags) + 1)];
        volatile f32 weaponDist;
        SC_POINTER_TYPED_WORD(void *)foodMoveResult;
        SC_POINTER_TYPED_WORD(void *)spotMoveResult;
        SC_POINTER_TYPED_WORD(void *volatile) weaponMoveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile u8 runFollowUp : 1;
        u8 : 7;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PutDownFoodArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        REF item;
        REF spot;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct PickupWeaponArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF item;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_pier_s5_layout[(sizeof(void *) != 4 || (sizeof(struct PierShooterVars) == 0x2F0 && sizeof(struct ReturnWeaponFrame) == 0x28 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PutDownFoodArgs) == 0x20 && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct PickupWeaponArgs) == 0x1C && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Piershooter_PutDownDrinkState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PierShooterVars *vars = (struct PierShooterVars *)pSS->m_pScriptVariables;
    struct ReturnWeaponFrame *frame = (struct ReturnWeaponFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToSpotArgs *moveArgs =
            (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->spot = vars->foodSpot;
        moveArgs->callback = NULL;
        moveArgs->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->foodMoveResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_InterruptConsumeObjectThread_fc);
            return SC_CONTINUE;
        }
        goto move_to_weapon_spot;
    case 3: {
        volatile struct PutDownFoodArgs *putArgs =
            (volatile struct PutDownFoodArgs *)pFrame->m_pNextVariables;
        putArgs->item = vars->foodItem;
        putArgs->spot = vars->foodSpot;
        putArgs->flags.b0 = 1;
        ((volatile struct PutDownFoodArgs *)pFrame->m_pNextVariables)->flags.b1 = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PutDownDrinkFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 4:
        ScriptImports.Zhm3Actor__Restoreitembites(pSS->m_rThis, vars->foodItem, 0);
move_to_weapon_spot:
        {
            volatile struct MoveToSpotArgs *moveArgs =
                (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->weaponSpot;
            moveArgs->callback = NULL;
            moveArgs->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 5:
        frame->spotMoveResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        frame->flags.b3 = ScriptImports.Item__Getowner(vars->weaponItem) & 1U;
        frame->weaponDist = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->weaponItem);
        if (!frame->flags.b3 && frame->weaponDist < 1000.0f) {
            if (125.0f < frame->weaponDist) {
                volatile struct PlayAnimArgs *animArgs =
                    (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = M09_M09_Piershooter_savedAnim_UpperBody_LookLeftRight;
                animArgs->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
face_weapon_pickup:
            {
                volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
                faceArgs->target = vars->weaponItem;
                faceArgs->flags.b0 = 0;
                ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
        } else {
            volatile struct PlayAnimArgs *animArgs =
                (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = M09_M09_Piershooter_savedAnim_UpperBody_LookLeftRight;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 6: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        faceArgs->target = vars->weaponItem;
        faceArgs->flags.b0 = 0;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct MoveToSpotArgs *moveArgs =
            (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        frame->flags.b1 = ((const struct FaceTargetArgs *)moveArgs)->result.b0;
        moveArgs->spot = vars->weaponItem;
        moveArgs->callback = NULL;
        moveArgs->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 8:
        frame->weaponMoveResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        goto face_weapon_pickup;
    case 9: {
        volatile struct PickupWeaponArgs *pickArgs =
            (volatile struct PickupWeaponArgs *)pFrame->m_pNextVariables;
        frame->flags.b2 = ((const struct FaceTargetArgs *)pickArgs)->result.b0;
        pickArgs->item = vars->weaponItem;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    }
    case 10:
        frame->flags.b0 = ((const struct PickupWeaponArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->actorFlags.word |= 0x80U;
        goto finish_return;
    case 11: {
        volatile struct PlayAnimArgs *animArgs =
            (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = M09_M09_Piershooter_savedAnim_UpperBody_Shrug_Shoulder;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
finish_return:
        vars->resumeState = &M09_M09_Piershooter_ShootCrocsState;
        M09_M09_Piershooter_savedOnDrinkBreak = 0;
        __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M09_M09_Piershooter_ReactToDangerousPerception(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Piershooter_SlipLeftHandItemIfHolding_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToDangerousPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_ReactToStrangePerception(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Piershooter_SlipLeftHandItemIfHolding_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToStrangePerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_ReactToSuspiciousPerception(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Piershooter_SlipLeftHandItemIfHolding_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToSuspiciousPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_ReactToThreateningPerception(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Piershooter_SlipLeftHandItemIfHolding_fc);
        return SC_CONTINUE;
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

void M09_M09_Piershooter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_activate:
        M09_M09_Piershooter_on_activate(pSS, msg, pData);
        return;
    case MSG_consumeobjectthreadinterrupted:
        M09_M09_Piershooter_on_consumeobjectthreadinterrupted(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M09_M09_Piershooter_on_actordamage(pSS, msg, pData);
        return;
    case MSG_perception:
        M09_M09_Piershooter_on_perception(pSS, msg, pData);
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

f32 M09_M09_Piershooter_ShootCrocsVariantOne(ScriptState *pSS) {
    const s16 *shootStartFrame = &M09_M09_Piershooter_savedShootCrocs01StartFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(ScriptAnimationSegmentFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptAnimationSegmentFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Piershooter_DisableHoldAnimations_fc);
        return SC_CONTINUE;
    case 2: {
        f32 shootStart = *shootStartFrame;
        volatile ScriptAnimationSegmentFrame *playback =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = shootStart;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M09_M09_Piershooter_FireWeaponIfInView_fc);
        return SC_CONTINUE;
    case 4: {
        f32 shootStart = *shootStartFrame;
        volatile ScriptAnimationSegmentFrame *playback =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01;
        playback->mode = ANIMCON_StopMatching;
        playback->from = shootStart;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M09_M09_Piershooter_EnableHoldAnimations_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_ShootCrocsVariantTwo(ScriptState *pSS) {
    const s16 *shootStartFrame = &M09_M09_Piershooter_savedShootCrocs02StartFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(ScriptAnimationSegmentFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptAnimationSegmentFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Piershooter_DisableHoldAnimations_fc);
        return SC_CONTINUE;
    case 2: {
        f32 shootStart = *shootStartFrame;
        volatile ScriptAnimationSegmentFrame *playback =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = shootStart;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M09_M09_Piershooter_FireWeaponIfInView_fc);
        return SC_CONTINUE;
    case 4: {
        f32 shootStart = *shootStartFrame;
        volatile ScriptAnimationSegmentFrame *playback =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02;
        playback->mode = ANIMCON_StopMatching;
        playback->from = shootStart;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M09_M09_Piershooter_EnableHoldAnimations_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_ShootCrocsTwice(ScriptState *pSS) {
    typedef enum {
        AnimClipMin = -32768,
        AnimClipMax = 32767
    } __attribute__((packed)) AnimClipId;
    struct PlayAnimSegmentArgs {
        LocalVarEntry header;
        volatile s32 mode;
        volatile f32 from;
        volatile f32 speed;
        volatile f32 to;
        volatile AnimClipId clip;
        u16 pad_26;
    };
    typedef char check_pier_f188_layout[(sizeof(void *) != 4 ||
                                            sizeof(struct PlayAnimSegmentArgs) == 0x28)
            ? 1
            : -1];

    const s16 *firstShotFrame = &M09_M09_Piershooter_savedShootCrocs03StartFrame;
    const s16 *secondShotFrame = &M09_M09_Piershooter_savedShootCrocs03SecondShotFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(struct PlayAnimSegmentArgs));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct PlayAnimSegmentArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Piershooter_DisableHoldAnimations_fc);
        return SC_CONTINUE;
    case 2: {
        f32 toFrame = *firstShotFrame;
        struct PlayAnimSegmentArgs *segArgs =
            (struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        segArgs->clip = (AnimClipId)M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)segArgs;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 0.0f;
            vargs->to = toFrame;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M09_M09_Piershooter_FireWeaponIfInView_fc);
        return SC_CONTINUE;
    case 4: {
        f32 fromFrame = *firstShotFrame;
        f32 toFrame = *secondShotFrame;
        struct PlayAnimSegmentArgs *segArgs =
            (struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        segArgs->clip = (AnimClipId)M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)segArgs;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = fromFrame;
            vargs->to = toFrame;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M09_M09_Piershooter_FireWeaponIfInView_fc);
        return SC_CONTINUE;
    case 6: {
        f32 fromFrame = *secondShotFrame;
        struct PlayAnimSegmentArgs *segArgs =
            (struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        segArgs->clip = (AnimClipId)M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)segArgs;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = fromFrame;
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M09_M09_Piershooter_EnableHoldAnimations_fc);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Piershooter_root_enter_fc);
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

void M09_M09_Piershooter_StaticImports(ScriptState *pSS) {
}

void M09_M09_Piershooter_Initialize(void) {
    M09_M09_Piershooter_savedAnim_Drunk_Stand = 0;
    M09_M09_Piershooter_savedAnim__Special_Laugh_01 = 0;
    M09_M09_Piershooter_savedAnim__Special_Laugh_02 = 0;
    M09_M09_Piershooter_savedAnim__Special_Laugh_03 = 0;
    M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_01 = 0;
    M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_02 = 0;
    M09_M09_Piershooter_savedAnim__Special_Shoot_Crocs_03 = 0;
    M09_M09_Piershooter_savedAnim_UpperBody_LookLeftRight = 0;
    M09_M09_Piershooter_savedAnim_UpperBody_Shrug_Shoulder = 0;
    M09_M09_Piershooter_savedOnDrinkBreak = 0;
    M09_M09_Piershooter_savedStatic10 = 0;
    M09_M09_Piershooter_savedStatic11 = 0;
    M09_M09_Piershooter_savedShootCrocs01StartFrame = 0;
    M09_M09_Piershooter_savedShootCrocs02StartFrame = 0;
    M09_M09_Piershooter_savedShootCrocs03StartFrame = 0;
    M09_M09_Piershooter_savedShootCrocs03SecondShotFrame = 0;
}

f32 M09_M09_Piershooter_FireWeaponIfInView(ScriptState *pSS) {
    struct PierShooterVars {
        u8 pad_000[0x2EC];
        REF weaponItem;
    };
    struct FireWeaponArgs {
        LocalVarEntry header;
        volatile s32 mode;
        volatile f32 spread;
    };
    typedef char check_pier_f186_layout[(sizeof(void *) != 4 || (sizeof(struct PierShooterVars) == 0x2F0 && sizeof(struct FireWeaponArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Piershooter_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Human_FireWeaponWithPrecision_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_FireWeaponWithPrecision_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zgeom__Isinview(pSS->m_rThis)) {
            ScriptImports.Zhm3Actor__Playfireweaponsound(pSS->m_rThis, vars->weaponItem);
            break;
        } else {
            volatile Alllevels_Human_FireWeaponWithPrecision_Frame *fireArgs = (volatile Alllevels_Human_FireWeaponWithPrecision_Frame *)pFrame->m_pNextVariables;
            fireArgs->shotCount = 1;
            fireArgs->precision = 5.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_FireWeaponWithPrecision_fc);
            return SC_CONTINUE;
        }
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_EnableHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Piershooter_DisableHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Piershooter_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Piershooter_UnpackStaticResources(ScriptState *pSS) {
}
