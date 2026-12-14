#include "openblood/decompiled.h"
#include "payloads.h"
#include "M10_M10_Scientistbodyguard.h"
#include "Alllevels/Guard.h"


typedef struct {
    LocalVarEntry header;
    s8 itemincontainer2;
    u8 unknown15[3];
    u32 itemincontainer;
} M10_M10_Scientistbodyguard_GetBombFromItem_Frame;
typedef char check_m10_m10_scientistbodyguard_getbombfromitem_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_GetBombFromItem_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    union {
        u32 carryFlags;
        struct {
            u8 ownerIsSelf : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u32 owner;
} M10_M10_Scientistbodyguard_IsCarryingItem_Frame;
typedef char check_m10_m10_scientistbodyguard_iscarryingitem_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_IsCarryingItem_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Scientistbodyguard_IsObjectInsideBox_Frame;
typedef char check_m10_m10_scientistbodyguard_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 itemFlags;
    u8 unknown15[3];
    s32 pickUpFrame;
    f32 standDistance;
    f32 standDepth;
    u8 unknown24[4];
    v3 standDirection;
    v3 standPosition;
    f32 x;
    f32 y;
    f32 z;
    f32 x2;
    f32 y2;
    f32 z2;
    REF item;
} M10_M10_Scientistbodyguard_PickUpItem_Frame;
typedef char check_m10_m10_scientistbodyguard_pickupitem_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_PickUpItem_Frame) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 putDown : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 putDownFrame;
    f32 forwardOffset;
    f32 heightOffset;
    f32 x;
    f32 y;
    f32 z;
    f32 x2;
    f32 y2;
    f32 z2;
    REF item;
    f32 x3;
    f32 y3;
    f32 z3;
    f32 x4;
    f32 y4;
    f32 z4;
} M10_M10_Scientistbodyguard_PutDownItem_Frame;
typedef char check_m10_m10_scientistbodyguard_putdownitem_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_PutDownItem_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Scientistbodyguard_RandomIntInRange_Frame;
typedef char check_m10_m10_scientistbodyguard_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Scientistbodyguard_FollowTargetState_run_Frame;
typedef char check_m10_m10_scientistbodyguard_followtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_FollowTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Scientistbodyguard_RunToWaypointState_run_Frame;
typedef char check_m10_m10_scientistbodyguard_runtowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_RunToWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    s32 moveResult;
} M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_Frame;
typedef char check_m10_m10_scientistbodyguard_walktosuitcaseplacestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actionFlags;
    u8 unknown15[3];
    const STATECONTROLLER *callResult;
} M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Frame;
typedef char check_m10_m10_scientistbodyguard_walktoitemandpickupstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *callResult;
} M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_Frame;
typedef char check_m10_m10_scientistbodyguard_walktosuitcasedropstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[8];
} M10_M10_Scientistbodyguard_DeliverToCourierState_run_Frame;
typedef char check_m10_m10_scientistbodyguard_delivertocourierstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_DeliverToCourierState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_Frame;
typedef char check_m10_m10_scientistbodyguard_deliversuitcaseforcheckstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Scientistbodyguard_FollowFormationState_run_Frame;
typedef char check_m10_m10_scientistbodyguard_followformationstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_FollowFormationState_run_Frame) == 0x18) ? 1 : -1];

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
} M10_M10_Scientistbodyguard_MoveToFormationPositionState_run_Frame;
typedef char check_m10_m10_scientistbodyguard_movetoformationpositionstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_MoveToFormationPositionState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M10_M10_Guard_Room_root_enter_fc;
extern const FUNCTIONCONTROLLER M10_M10_Guard_Room_IsObjectInArea_fc;
extern const SCRIPTCREATOR __ob_script_M10_M10_Guard_Room;
extern const STATECONTROLLER M10_M10_Guard_Room_root;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M10_M10_Guard_Room_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_WalkToItemAndPickUpState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_PickUpPropertyItemState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_PickUpPropertyItemState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_WalkToSuitcaseDropState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_StartIdleState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_StartIdleState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_DeliverToCourierState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_DeliverToCourierState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_FollowFormationState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_FollowFormationState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_SetFormationIdleState_enter_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_SetFormationIdleState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_MoveToFormationPositionState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_MoveToFormationPositionState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_FollowTargetState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_FollowTargetState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_IsCarryingItem_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_GetBombFromItem_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_RunToWaypointState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_RunToWaypointState;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_PickUpItem_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_PutDownItem_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_root_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_root;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_SetIdleState_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_RememberStateAndSetIdle_fc;
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_fc;
const STATECONTROLLER M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState;
f32 M10_M10_Scientistbodyguard_root_enter(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_PickUpPropertyItemState_run(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run(ScriptState *pSS);
void M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_on_firealarm(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Scientistbodyguard_StartIdleState_run(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_DeliverToCourierState_run(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_FollowFormationState_run(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_SetFormationIdleState_enter(ScriptState *pSS);
void M10_M10_Scientistbodyguard_FollowFormationState_on_m10_stopfollow(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientistbodyguard_FollowFormationState_on_standformation(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientistbodyguard_FollowFormationState_on_updateposition(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientistbodyguard_FollowFormationState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Scientistbodyguard_MoveToFormationPositionState_run(ScriptState *pSS);
void M10_M10_Scientistbodyguard_FollowTargetState_on_evm10_fetchdiamonds(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientistbodyguard_FollowTargetState_on_firealarm(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientistbodyguard_FollowTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Scientistbodyguard_FollowTargetState_run(ScriptState *pSS);
void M10_M10_Scientistbodyguard_Imports(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_IsCarryingItem(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_IsObjectInsideBox(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_GetBombFromItem(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_RunToWaypointState_run(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_PickUpItem(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_PutDownItem(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_root_run(ScriptState *pSS);
void M10_M10_Scientistbodyguard_StaticImports(ScriptState *pSS);
void M10_M10_Scientistbodyguard_Initialize(void);
f32 M10_M10_Scientistbodyguard_SetIdleState(ScriptState *pSS);
f32 M10_M10_Scientistbodyguard_RememberStateAndSetIdle(ScriptState *pSS);
void M10_M10_Scientistbodyguard_UnpackResources(ScriptState *pSS);
void M10_M10_Scientistbodyguard_UnpackStaticResources(ScriptState *pSS);
void M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_on_m10_scientistarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Scientistbodyguard_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_fc,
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
    &M10_M10_Scientistbodyguard_IsObjectInsideBox_fc,
    &M10_M10_Scientistbodyguard_IsCarryingItem_fc,
    &M10_M10_Scientistbodyguard_PickUpItem_fc,
    &M10_M10_Scientistbodyguard_GetBombFromItem_fc,
    &M10_M10_Scientistbodyguard_RememberStateAndSetIdle_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Scientistbodyguard_virtual_states[] = {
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
    &M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState,
    &M10_M10_Scientistbodyguard_StartIdleState,
};
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_root_enter_fc = { M10_M10_Scientistbodyguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_fc = { M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run, sizeof(M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Frame, actionFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_PickUpPropertyItemState_run_fc = { M10_M10_Scientistbodyguard_PickUpPropertyItemState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_fc = { M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run, sizeof(M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_StartIdleState_run_fc = { M10_M10_Scientistbodyguard_StartIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_DeliverToCourierState_run_fc = { M10_M10_Scientistbodyguard_DeliverToCourierState_run, sizeof(M10_M10_Scientistbodyguard_DeliverToCourierState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_DeliverToCourierState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_fc = { M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run, sizeof(M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_FollowFormationState_run_fc = { M10_M10_Scientistbodyguard_FollowFormationState_run, sizeof(M10_M10_Scientistbodyguard_FollowFormationState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_FollowFormationState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_SetFormationIdleState_enter_fc = { M10_M10_Scientistbodyguard_SetFormationIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_MoveToFormationPositionState_run_fc = { M10_M10_Scientistbodyguard_MoveToFormationPositionState_run, sizeof(M10_M10_Scientistbodyguard_MoveToFormationPositionState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_MoveToFormationPositionState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_FollowTargetState_run_fc = { M10_M10_Scientistbodyguard_FollowTargetState_run, sizeof(M10_M10_Scientistbodyguard_FollowTargetState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_FollowTargetState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_RandomIntInRange_fc = { M10_M10_Scientistbodyguard_RandomIntInRange, sizeof(M10_M10_Scientistbodyguard_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_IsCarryingItem_fc = { M10_M10_Scientistbodyguard_IsCarryingItem, sizeof(M10_M10_Scientistbodyguard_IsCarryingItem_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_IsCarryingItem_Frame, carryFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_IsObjectInsideBox_fc = { M10_M10_Scientistbodyguard_IsObjectInsideBox, sizeof(M10_M10_Scientistbodyguard_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_GetBombFromItem_fc = { M10_M10_Scientistbodyguard_GetBombFromItem, sizeof(M10_M10_Scientistbodyguard_GetBombFromItem_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_GetBombFromItem_Frame, itemincontainer), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_RunToWaypointState_run_fc = { M10_M10_Scientistbodyguard_RunToWaypointState_run, sizeof(M10_M10_Scientistbodyguard_RunToWaypointState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_RunToWaypointState_run_Frame, callResult), 0 };
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_Frame;
typedef char check_m10_m10_scientistbodyguard_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_fc = { M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel, sizeof(M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_PickUpItem_fc = { M10_M10_Scientistbodyguard_PickUpItem, sizeof(M10_M10_Scientistbodyguard_PickUpItem_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_PickUpItem_Frame, itemFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_PutDownItem_fc = { M10_M10_Scientistbodyguard_PutDownItem, sizeof(M10_M10_Scientistbodyguard_PutDownItem_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_PutDownItem_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_root_run_fc = { M10_M10_Scientistbodyguard_root_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} M10_M10_Scientistbodyguard_SetIdleState_Frame;
typedef char check_m10_m10_scientistbodyguard_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame) == 0x18) ? 1 : -1];
static unsigned short M10_M10_Scientistbodyguard_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Scientistbodyguard_SetIdleState_Frame, nextState), SC_MEMBER_END(M10_M10_Scientistbodyguard_SetIdleState_Frame, nextState), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_SetIdleState_fc = { M10_M10_Scientistbodyguard_SetIdleState, sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame), 0, M10_M10_Scientistbodyguard_SetIdleState_fc_strings };
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *rememberedState;
} M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame;
typedef char check_m10_m10_scientistbodyguard_rememberstateandsetidle_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame) == 0x18) ? 1 : -1];
static unsigned short M10_M10_Scientistbodyguard_RememberStateAndSetIdle_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame, rememberedState), SC_MEMBER_END(M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame, rememberedState), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_RememberStateAndSetIdle_fc = { M10_M10_Scientistbodyguard_RememberStateAndSetIdle, sizeof(M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame), 0, M10_M10_Scientistbodyguard_RememberStateAndSetIdle_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_fc = { M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run, sizeof(M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_Frame, flags), 0 };
static unsigned short M10_M10_Scientistbodyguard_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Scientistbodyguard_Variables, rememberedState), SC_MEMBER_END(M10_M10_Scientistbodyguard_Variables, rememberedState), FIXUP_END };
const STATECONTROLLER M10_M10_Scientistbodyguard_root = { &M10_M10_Scientistbodyguard_root_run_fc, &M10_M10_Scientistbodyguard_root_enter_fc, 0, 0, M10_M10_Scientistbodyguard_functions, 1, 8, &M10_M10_Guard_Room_root, M10_M10_Scientistbodyguard_root_strings };
const STATECONTROLLER M10_M10_Scientistbodyguard_WalkToItemAndPickUpState = { &M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_fc, 0, 0, M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_messages, M10_M10_Scientistbodyguard_functions, 3, 8, &M10_M10_Scientistbodyguard_StartIdleState, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_PickUpPropertyItemState = { &M10_M10_Scientistbodyguard_PickUpPropertyItemState_run_fc, 0, 0, M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_messages, M10_M10_Scientistbodyguard_functions, 3, 8, &M10_M10_Scientistbodyguard_StartIdleState, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_WalkToSuitcaseDropState = { &M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_fc, 0, 0, M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_messages, M10_M10_Scientistbodyguard_functions, 3, 8, &M10_M10_Scientistbodyguard_StartIdleState, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_StartIdleState = { &M10_M10_Scientistbodyguard_StartIdleState_run_fc, 0, 0, M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_messages, M10_M10_Scientistbodyguard_functions, 2, 8, &M10_M10_Scientistbodyguard_root, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_DeliverToCourierState = { &M10_M10_Scientistbodyguard_DeliverToCourierState_run_fc, 0, 0, M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_messages, M10_M10_Scientistbodyguard_functions, 3, 8, &M10_M10_Scientistbodyguard_StartIdleState, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState = { &M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_fc, 0, 0, M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_messages, M10_M10_Scientistbodyguard_functions, 3, 8, &M10_M10_Scientistbodyguard_StartIdleState, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_FollowFormationState = { &M10_M10_Scientistbodyguard_FollowFormationState_run_fc, 0, 0, M10_M10_Scientistbodyguard_FollowFormationState_messages, M10_M10_Scientistbodyguard_functions, 3, 8, &M10_M10_Scientistbodyguard_SetFormationIdleState, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_SetFormationIdleState = { &SuspendState_run_fc, &M10_M10_Scientistbodyguard_SetFormationIdleState_enter_fc, 0, M10_M10_Scientistbodyguard_FollowFormationState_messages, M10_M10_Scientistbodyguard_functions, 2, 8, &M10_M10_Scientistbodyguard_root, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_MoveToFormationPositionState = { &M10_M10_Scientistbodyguard_MoveToFormationPositionState_run_fc, 0, 0, M10_M10_Scientistbodyguard_FollowFormationState_messages, M10_M10_Scientistbodyguard_functions, 3, 8, &M10_M10_Scientistbodyguard_SetFormationIdleState, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_FollowTargetState = { &M10_M10_Scientistbodyguard_FollowTargetState_run_fc, 0, 0, M10_M10_Scientistbodyguard_FollowTargetState_messages, M10_M10_Scientistbodyguard_functions, 2, 8, &M10_M10_Scientistbodyguard_root, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_RunToWaypointState = { &M10_M10_Scientistbodyguard_RunToWaypointState_run_fc, 0, 0, 0, M10_M10_Scientistbodyguard_functions, 2, 8, &M10_M10_Scientistbodyguard_root, 0 };
const STATECONTROLLER M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState = { &M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_fc, 0, 0, M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_messages, M10_M10_Scientistbodyguard_functions, 2, 8, &M10_M10_Scientistbodyguard_root, 0 };
static const SCRIPTIMPORT M10_M10_Scientistbodyguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Scientistbodyguard_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        s32 positionFlags;
        struct {
            u8 positionUpdated : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 x;
    f32 y;
    f32 z;
    u8 unknown10[44];
} M10_M10_Scientistbodyguard_FollowFormationState_Variables;
typedef char check_m10_m10_scientistbodyguard_followformationstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_FollowFormationState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 formationPosX;
    s32 formationPosY;
    s32 formationPosZ;
    u8 unknown10[44];
} M10_M10_Scientistbodyguard_SetFormationIdleState_Variables;
typedef char check_m10_m10_scientistbodyguard_setformationidlestate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_SetFormationIdleState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[4];
    v3 formationPosition;
    u8 unknown10[44];
} M10_M10_Scientistbodyguard_MoveToFormationPositionState_Variables;
typedef char check_m10_m10_scientistbodyguard_movetoformationpositionstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_MoveToFormationPositionState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M10_M10_Scientistbodyguard_FollowFormationState_Variables followFormationState;
    M10_M10_Scientistbodyguard_SetFormationIdleState_Variables setFormationIdleState;
    M10_M10_Scientistbodyguard_MoveToFormationPositionState_Variables moveToFormationPositionState;
    Alllevels_Guard_StateVariables inherited;
} M10_M10_Scientistbodyguard_StateVariables;

const SCRIPTCREATOR __ob_script_M10_M10_Scientistbodyguard = {
    "M10_M10_Scientistbodyguard",
    sizeof(M10_M10_Scientistbodyguard_Variables),
    sizeof(M10_M10_Scientistbodyguard_StateVariables),
    &M10_M10_Scientistbodyguard_root,
    &__ob_script_M10_M10_Guard_Room,
    M10_M10_Scientistbodyguard_virtual_states,
    0,
    M10_M10_Scientistbodyguard_Initialize,
    M10_M10_Scientistbodyguard_statics,
    M10_M10_Scientistbodyguard_Imports,
    M10_M10_Scientistbodyguard_StaticImports,
    M10_M10_Scientistbodyguard_UnpackResources,
    M10_M10_Scientistbodyguard_UnpackStaticResources,
    M10_M10_Scientistbodyguard_properties
};



typedef union {
    LocalVarEntry header;
    M10_M10_Scientistbodyguard_SetIdleState_Frame M10_M10_Scientistbodyguard_SetIdleState;
} M10_M10_Scientistbodyguard_root_enter_Children;

f32 M10_M10_Scientistbodyguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    s16 anim2;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Guard_Room_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->pickUpClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Suitcase_Ground");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Hero_Generic/PutDown_Suitcase");
        pScriptVariables->item2 = 0;
        pScriptVariables->putDownClip = anim;
        pScriptVariables->putSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Put_Suitcase");
        pScriptVariables->checkSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Check_Suitcase");
        anim2 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Get_Suitcase");
        *(volatile sptr *)&pScriptVariables->rememberedState = 0;
        pScriptVariables->flag2FC_0 = 0;
        *(volatile s16 *)&pScriptVariables->animation = anim2;
        pScriptVariables->noRagdollDeath = 1;
        pScriptVariables->ignoreHelpRequests = 0;
        ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Scientistbodyguard_SetIdleState_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Guard_Room_IsObjectInArea_Frame M10_M10_Guard_Room_IsObjectInArea;
    M10_M10_Scientistbodyguard_PickUpItem_Frame M10_M10_Scientistbodyguard_PickUpItem;
    M10_M10_Scientistbodyguard_SetIdleState_Frame M10_M10_Scientistbodyguard_SetIdleState;
} M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Children;

f32 M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Frame *frame;
    volatile M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Frame *vframe;
    LocalVarEntry *next;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    LocalVarEntry *next3;
    LocalVarEntry *child;
    s32 item;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        item = pScriptVariables->item3;
        next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        pScriptVariables->item2 = item;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->target = item;
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next3 = pFrame->m_pNextVariables;
        vframe->callResult = (const STATECONTROLLER *)((Alllevels_Basefunc_WalkToWaypoint_Frame *)next3)->result;
        ((volatile M10_M10_Guard_Room_IsObjectInArea_Frame *)next3)->object = pScriptVariables->item2;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Guard_Room_IsObjectInArea_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        frame->actionFlags = (vframe->actionFlags & 0xFE) | ((u8)((M10_M10_Guard_Room_IsObjectInArea_Frame *)next)->insideArea & 1);
        if (!(vframe->actionFlags & 1)) {
            ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)next)->nextState = &M10_M10_Scientistbodyguard_RunToWaypointState;
            __ob_rt_call(pSS, pFrame, 4, &M10_M10_Scientistbodyguard_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Scientistbodyguard_PickUpItem_fc);
        return SC_CONTINUE;
    case 5:
        ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Scientistbodyguard_DeliverToCourierState;
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Scientistbodyguard_SetIdleState_fc);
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

typedef union {
    M10_M10_Scientistbodyguard_PickUpItem_Frame M10_M10_Scientistbodyguard_PickUpItem;
    M10_M10_Scientistbodyguard_SetIdleState_Frame M10_M10_Scientistbodyguard_SetIdleState;
} M10_M10_Scientistbodyguard_PickUpPropertyItemState_run_Children;

f32 M10_M10_Scientistbodyguard_PickUpPropertyItemState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_PickUpPropertyItemState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_PickUpPropertyItemState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->item2 = pScriptVariables->propertyItem;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Scientistbodyguard_PickUpItem_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Item__Setforceunpickablebyhm(pScriptVariables->item2, 0);
        pFrame->m_lFunctionIndex = 3;
        return 8.0f;
    case 3:
        ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Scientistbodyguard_WalkToSuitcaseDropState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Scientistbodyguard_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Scientistbodyguard_SetIdleState_Frame M10_M10_Scientistbodyguard_SetIdleState;
} M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_Children;

f32 M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_WalkToSuitcaseDropState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->courierWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->callResult = (const STATECONTROLLER *)((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)next2)->nextState = &M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Scientistbodyguard_SetIdleState_fc);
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

void M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_on_firealarm(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    Alllevels_Human_MakeActorVisible_Frame *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    u32 perceivedActor;
    void (*process)(ScriptState *, u16, void *);
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Human_MakeActorVisible_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->type == ePerceptionType_CorpseVisible) {
        perceivedActor = payload->source;
        if ((perceivedActor == pScriptVariables->courierReceiver) && (ScriptImports.Zgeom__Getdistancetoobject(perceivedActor, Alllevels_Perceptionconverter_savedHitman) < 400.0f)) {
            pScriptVariables->idleState = &M10_M10_Scientistbodyguard_RunToWaypointState;
            callFrame->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, &callFrame->header, 6, &Alllevels_Human_MakeActorVisible_fc);
        }
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_7:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_7;
        }
    }
    SF.Free(callFrame);
}

void M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_firealarm:
        M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_on_firealarm(pSS, MSG_firealarm, pData);
        return;
    case MSG_perception:
        M10_M10_Scientistbodyguard_WalkToItemAndPickUpState_on_perception(pSS, MSG_perception, pData);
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

f32 M10_M10_Scientistbodyguard_StartIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Scientistbodyguard_WalkToItemAndPickUpState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Scientistbodyguard_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Scientistbodyguard_PutDownItem_Frame M10_M10_Scientistbodyguard_PutDownItem;
    M10_M10_Scientistbodyguard_SetIdleState_Frame M10_M10_Scientistbodyguard_SetIdleState;
} M10_M10_Scientistbodyguard_DeliverToCourierState_run_Children;

f32 M10_M10_Scientistbodyguard_DeliverToCourierState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord walkResult;
        ScriptArgumentWord approachResult;
    } CourierFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    LocalVarEntry *pFrame;
    CourierFrame *frame;
    volatile CourierFrame *vframe;
    const M10_M10_Scientistbodyguard_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (CourierFrame *)pFrame;
    vframe = (volatile CourierFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_DeliverToCourierState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_DeliverToCourierState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->courierWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = variables->courierTarget;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        frame->approachResult = ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(variables->courierReceiver, MSG_m10_courierarrived, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Scientistbodyguard_PutDownItem_fc);
        return SC_CONTINUE;
    case 5:
        ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Scientistbodyguard_PickUpPropertyItemState;
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Scientistbodyguard_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    M10_M10_Scientistbodyguard_PutDownItem_Frame M10_M10_Scientistbodyguard_PutDownItem;
    M10_M10_Scientistbodyguard_SetIdleState_Frame M10_M10_Scientistbodyguard_SetIdleState;
} M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_Children;

f32 M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_Frame *frame;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_DeliverSuitcaseForCheckState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->suitcaseCheckWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Scientistbodyguard_PutDownItem_fc);
        return SC_CONTINUE;
    case 3:
        SF.SendCommand(pScriptVariables->suitcaseCheckTarget, MSG_m10_checksuitcase, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Scientistbodyguard_FollowTargetState;
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Scientistbodyguard_SetIdleState_fc);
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

f32 M10_M10_Scientistbodyguard_FollowFormationState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_FollowFormationState_run_Frame *frame;
    volatile M10_M10_Scientistbodyguard_FollowFormationState_run_Frame *vframe;
    Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame *next;
    LocalVarEntry *child;
    M10_M10_Scientistbodyguard_FollowFormationState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_FollowFormationState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Scientistbodyguard_FollowFormationState_run_Frame *)pFrame;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
        if (!(pStateVariables->positionFlags & 1) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        if (200.0f < ScriptImports.Zgeom__Getdistancetopos(pSS->m_rThis, (v3 *)&pStateVariables->x)) {
            pStateVariables->positionUpdated = 0;
            next = (Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame *)pFrame->m_pNextVariables;
            *(volatile s32 *)&next->destination.x = (s32) * (s32 *)&pStateVariables->x;
            *(volatile s32 *)&next->destination.y = (s32) * (s32 *)&pStateVariables->y;
            *(volatile s32 *)&next->destination.z = (s32) * (s32 *)&pStateVariables->z;
            ((volatile Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame *)next)->nearDistance = 500.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc);
            return SC_CONTINUE;
        }
    default:
loop_continue:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 3:
        vframe->callResult = (frame->callResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        goto loop_continue;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Scientistbodyguard_SetFormationIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Scientistbodyguard_SetFormationIdleState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->formationPosX = 0;
        pStateVariables->formationPosY = 0;
        pStateVariables->formationPosZ = 0;
        pStateVariables->flag0_0 = 0;
        ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Scientistbodyguard_FollowFormationState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Scientistbodyguard_SetIdleState_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Scientistbodyguard_FollowFormationState_on_m10_stopfollow(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Scientistbodyguard_SetIdleState_Frame *callFrame;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    *(volatile sptr *)&callFrame->nextState = (sptr)pScriptVariables->rememberedState;
    __ob_rt_call(pSS, &callFrame->header, 5, &M10_M10_Scientistbodyguard_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Scientistbodyguard_FollowFormationState_on_standformation(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Scientistbodyguard_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->nextState = &M10_M10_Scientistbodyguard_MoveToFormationPositionState;
    __ob_rt_call(pSS, &callFrame->header, 4, &M10_M10_Scientistbodyguard_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Scientistbodyguard_FollowFormationState_on_updateposition(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_updateposition_Payload *payload = pData;
    M10_M10_Scientistbodyguard_FollowFormationState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->x = payload->position.x;
    pStateVariables->y = payload->position.y;
    pStateVariables->z = payload->position.z;
    pStateVariables->positionUpdated = 1;
}

void M10_M10_Scientistbodyguard_FollowFormationState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_standformation:
        M10_M10_Scientistbodyguard_FollowFormationState_on_standformation(pSS, msg, pData);
        return;
    case MSG_m10_stopfollow:
        M10_M10_Scientistbodyguard_FollowFormationState_on_m10_stopfollow(pSS, msg, pData);
        return;
    case MSG_updateposition:
        M10_M10_Scientistbodyguard_FollowFormationState_on_updateposition(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame Alllevels_Basefunc_WalkOrRunToPositionByDistance;
    M10_M10_Scientistbodyguard_SetIdleState_Frame M10_M10_Scientistbodyguard_SetIdleState;
} M10_M10_Scientistbodyguard_MoveToFormationPositionState_run_Children;

f32 M10_M10_Scientistbodyguard_MoveToFormationPositionState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile u8 reached : 1;
        u8 : 7;
    } FormationFrame;
    typedef struct {
        LocalVarEntry header;
        u8 moved : 1;
        u8 : 7;
        f32 nearDistance;
        v3 destination;
    } MoveArguments;
    typedef char check_move_arguments[(sizeof(void *) != 4 || sizeof(MoveArguments) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *nextState;
    } NextStateArguments;
    enum { MoveFrameSize = sizeof(M10_M10_Scientistbodyguard_MoveToFormationPositionState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Scientistbodyguard_Variables *variables = pSS->m_pScriptVariables;
    const M10_M10_Scientistbodyguard_MoveToFormationPositionState_Variables *state = pSS->m_pStateVariables;
    FormationFrame *frame = (FormationFrame *)pFrame;
    REF self;
    REF formationMember;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(MoveFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = MoveFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (state->formationPosition.x == 0.0f && state->formationPosition.y == 0.0f && state->formationPosition.z == 0.0f) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 1.0f;
        }
    case 6: {
        volatile MoveArguments *args = (volatile MoveArguments *)pFrame->m_pNextVariables;
        args->destination = state->formationPosition;
        args->nearDistance = 300.0f;
    }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc);
        return SC_CONTINUE;
    case 7:
        frame->reached = ((const MoveArguments *)pFrame->m_pNextVariables)->moved;
        self = pSS->m_rThis;
        formationMember = self;
        SF.SendCommand(variables->formationLeader, MSG_onformation, &formationMember, self);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        ((volatile NextStateArguments *)pFrame->m_pNextVariables)->nextState = &M10_M10_Scientistbodyguard_FollowFormationState;
        __ob_rt_call(pSS, pFrame, 9, &M10_M10_Scientistbodyguard_SetIdleState_fc);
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

void M10_M10_Scientistbodyguard_FollowTargetState_on_evm10_fetchdiamonds(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Scientistbodyguard_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->nextState = &M10_M10_Scientistbodyguard_StartIdleState;
    __ob_rt_call(pSS, &callFrame->header, 4, &M10_M10_Scientistbodyguard_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Scientistbodyguard_FollowTargetState_on_firealarm(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_firealarm_Payload *payload = pData;
    M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->active != 0) {
        callFrame->rememberedState = &M10_M10_Scientistbodyguard_FollowTargetState;
        __ob_rt_call(pSS, &callFrame->header, 5, &M10_M10_Scientistbodyguard_RememberStateAndSetIdle_fc);
    }
    SF.Free(callFrame);
}

void M10_M10_Scientistbodyguard_FollowTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_fetchdiamonds:
        M10_M10_Scientistbodyguard_FollowTargetState_on_evm10_fetchdiamonds(pSS, msg, pData);
        return;
    case MSG_firealarm:
        M10_M10_Scientistbodyguard_FollowTargetState_on_firealarm(pSS, msg, pData);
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

f32 M10_M10_Scientistbodyguard_FollowTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M10_M10_Scientistbodyguard_FollowTargetState_run_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Scientistbodyguard_FollowTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        typedef volatile struct {
            LocalVarEntry header;
            u8 unknown[4];
            u8 runFollowUp : 1;
            u8 unknown2[3];
            uptr target;
            const FUNCTIONCONTROLLER *callback;
        } FollowArguments;
        const M10_M10_Scientistbodyguard_Variables *variables = pScriptVariables;
        FollowArguments *arguments = (FollowArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->target3;
        arguments->callback = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        vframe->callResult = *(volatile s32 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        return 10.0f;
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

void M10_M10_Scientistbodyguard_Imports(ScriptState *pSS) {
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Guard_Room_Imports(pSS);
    SF.Input(&pScriptVariables->formationLeader, sizeof(pScriptVariables->formationLeader));
    SF.Input(&pScriptVariables->item3, sizeof(pScriptVariables->item3));
    SF.Input(&pScriptVariables->propertyItem, sizeof(pScriptVariables->propertyItem));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->suitcaseCheckWaypoint, sizeof(pScriptVariables->suitcaseCheckWaypoint));
    SF.Input(&pScriptVariables->courierTarget, sizeof(pScriptVariables->courierTarget));
    SF.Input(&pScriptVariables->courierWaypoint, sizeof(pScriptVariables->courierWaypoint));
    SF.Input(&pScriptVariables->runWaypoint, sizeof(pScriptVariables->runWaypoint));
    SF.Input(&pScriptVariables->suitcaseCheckTarget, sizeof(pScriptVariables->suitcaseCheckTarget));
    SF.Input(&pScriptVariables->courierReceiver, sizeof(pScriptVariables->courierReceiver));
}

f32 M10_M10_Scientistbodyguard_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Scientistbodyguard_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Scientistbodyguard_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minSec2 = vframe->minSec;
        frame->randomValue = (s32)((f32)minSec2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxSec - vframe->minSec) + 1)));
        if (vframe->randomValue > vframe->maxSec) {
            frame->randomValue = vframe->maxSec;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Scientistbodyguard_IsCarryingItem(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_IsCarryingItem_Frame *frame;
    volatile M10_M10_Scientistbodyguard_IsCarryingItem_Frame *vframe;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_IsCarryingItem_Frame *)pFrame;
    vframe = (volatile M10_M10_Scientistbodyguard_IsCarryingItem_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->owner = ScriptImports.Item__Getowner(pScriptVariables->item2);
        vframe->ownerIsSelf = vframe->owner == pSS->m_rThis;
        frame->result = *(volatile u8 *)&frame->carryFlags & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Scientistbodyguard_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Scientistbodyguard_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Scientistbodyguard_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->result = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Scientistbodyguard_GetBombFromItem(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_GetBombFromItem_Frame *frame;
    const volatile M10_M10_Scientistbodyguard_GetBombFromItem_Frame *vframe;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_GetBombFromItem_Frame *)pFrame;
    vframe = (const volatile M10_M10_Scientistbodyguard_GetBombFromItem_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->itemincontainer = ScriptImports.Item__Getitemincontainer(pScriptVariables->item2, "Equip_Bomb_01");
        frame->itemincontainer2 = (s8)vframe->itemincontainer;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Scientistbodyguard_RunToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_RunToWaypointState_run_Frame *frame;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_RunToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_RunToWaypoint_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_RunToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->runWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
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

f32 M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_Frame *frame;
    const volatile M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_Frame *vframe;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M10_M10_Scientistbodyguard_AdjustSoundPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.type == ePerceptionType_Sound_HelpRequest && vframe->perception.source != pScriptVariables->formationLeader) {
            frame->result = 0;
            break;
        }
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToPositionAndFace_Frame Alllevels_Basefunc_WalkToPositionAndFace;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M10_M10_Scientistbodyguard_PickUpItem_Children;

f32 M10_M10_Scientistbodyguard_PickUpItem(ScriptState *pSS) {
    typedef enum { MoveCouldNotStart = 1,
        MoveComplete = 2 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        u8 itemFlags;
        s32 pickUpFrame;
        f32 standDistance;
        f32 standDepth;
        MoveResult moveResult;
        v3 standDirection;
        v3 standPosition;
        v3 itemDirection;
        v3 itemPosition;
        REF item;
    } PickUpFrame;
    typedef char check_pick_up_frame[(sizeof(void *) != 4 ||
                                         (sizeof(PickUpFrame) == 0x5C &&
                                             SC_MEMBER_OFFSET(PickUpFrame, moveResult) == 0x24 &&
                                             SC_MEMBER_OFFSET(PickUpFrame, itemDirection) == 0x40 &&
                                             SC_MEMBER_OFFSET(PickUpFrame, item) == 0x58))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        sptr options;
        v3 direction;
        v3 position;
    } MoveArguments;
    typedef char check_move_arguments[(sizeof(void *) != 4 || sizeof(MoveArguments) == 0x34) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        REF actor;
        REF item;
    } ItemTransferArguments;
    typedef char check_item_transfer[(sizeof(void *) != 4 || sizeof(ItemTransferArguments) == 0x20) ? 1 : -1];
    enum { ItemTaken = 1,
        UpperBodySegment = 1,
        ChildFrameSize = sizeof(M10_M10_Scientistbodyguard_PickUpItem_Children),
        CleanupIndex = 6 };
    LocalVarEntry *pFrame;
    PickUpFrame *pPickUp;
    volatile PickUpFrame *pLivePickUp;
    const M10_M10_Scientistbodyguard_Variables *pScriptVariables;
    volatile MoveArguments *pMove;
    volatile ScriptAnimationSegmentFrame *pReachForItem;
    volatile ScriptAnimationSegmentFrame *pLiftItem;
    volatile ItemTransferArguments *pTakeItem;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pPickUp = (PickUpFrame *)pFrame;
    pLivePickUp = (volatile PickUpFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee;

        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pCallee = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = CleanupIndex;
    }
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pLivePickUp->item = pScriptVariables->item2;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(pLivePickUp->item, &pPickUp->itemPosition, &pPickUp->itemDirection);
        pLivePickUp->standDistance = 30.0f;
        pLivePickUp->standDepth = 45.0f;
        pLivePickUp->itemDirection.y = 0.0f;
        pLivePickUp->standDirection.x = -pLivePickUp->itemDirection.z;
        pLivePickUp->standDirection.y = pLivePickUp->itemDirection.y;
        pLivePickUp->standDirection.z = pLivePickUp->itemDirection.x;
        pLivePickUp->standPosition.x = pLivePickUp->itemPosition.x + -pLivePickUp->itemDirection.x * pLivePickUp->standDistance;
        pLivePickUp->standPosition.y = pLivePickUp->itemPosition.y - pLivePickUp->standDepth;
        pLivePickUp->standPosition.z = pLivePickUp->itemPosition.z + -pLivePickUp->itemDirection.z * pLivePickUp->standDistance;
        pLivePickUp->standDirection.z = -pLivePickUp->standDirection.z;
        pLivePickUp->standDirection.x = -pLivePickUp->standDirection.x;
        pMove = (volatile MoveArguments *)pFrame->m_pNextVariables;
        pMove->position = pLivePickUp->standPosition;
        pMove->direction = pLivePickUp->standDirection;
        pMove->options = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionAndFace_fc);
        return SC_CONTINUE;
    case 2:
        pLivePickUp->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->result;
        pLivePickUp->pickUpFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pickUpClip, eMeta_PICKUP);
        pReachForItem = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pReachForItem->clip = pScriptVariables->pickUpClip;
        pReachForItem->mode = UpperBodySegment;
        pReachForItem->from = 0.0f;
        pReachForItem->to = (f32)pLivePickUp->pickUpFrame;
        pReachForItem->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        pTakeItem = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        pTakeItem->actor = pSS->m_rThis;
        pTakeItem->item = pScriptVariables->item2;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        pLivePickUp->itemFlags = (pLivePickUp->itemFlags & ~ItemTaken) |
            (((const ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & ItemTaken);
        pLiftItem = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pLiftItem->clip = pScriptVariables->pickUpClip;
        pLiftItem->mode = UpperBodySegment;
        pLiftItem->from = (f32)pLivePickUp->pickUpFrame;
        pLiftItem->to = -1.0f;
        pLiftItem->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5:
        if (__ob_rt_check_timeout(pSS, CleanupIndex)) {
            return 0.0f;
        }
    case CleanupIndex:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M10_M10_Scientistbodyguard_PutDownItem_Children;

f32 M10_M10_Scientistbodyguard_PutDownItem(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 putDown : 1;
        u8 : 7;
        u8 padding[3];
        s32 putDownFrame;
        f32 forwardOffset;
        f32 heightOffset;
        v3 direction;
        v3 position;
        REF item;
        v3 itemDirection;
        v3 itemPosition;
    } PutDownFrame;
    typedef struct {
        LocalVarEntry header;
        u8 putDown : 1;
        u8 : 7;
        u8 padding[3];
        REF actor;
        REF item;
    } PutDownArguments;
    typedef char CheckPutDownFrameSize[(sizeof(void *) != 4 ||
                                           sizeof(PutDownFrame) == 0x58)
            ? 1
            : -1];
    typedef char CheckPutDownArgumentsSize[(sizeof(void *) != 4 ||
                                               sizeof(PutDownArguments) == 0x20)
            ? 1
            : -1];
    enum { PlayOnce = 1,
        ChildFrameSize = sizeof(M10_M10_Scientistbodyguard_PutDownItem_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    const M10_M10_Scientistbodyguard_Variables *variables;
    PutDownFrame *frame;
    volatile PutDownFrame *live;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (PutDownFrame *)pFrame;
    live = (volatile PutDownFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = 5;
    case 1: {
        volatile ScriptAnimationSegmentFrame *playback;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= (u16)~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->position, &frame->direction);
        live->forwardOffset = 30.0f;
        live->heightOffset = 45.0f;
        live->direction.y = 0.0f;
        live->itemDirection.x = live->direction.z;
        live->itemDirection.y = live->direction.y;
        live->itemDirection.z = -live->direction.x;
        live->itemPosition.x = live->position.x + live->direction.z * live->forwardOffset;
        live->itemPosition.y = live->position.y + live->heightOffset;
        live->itemPosition.z = live->position.z + -live->direction.x * live->forwardOffset;
        live->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->putDownClip, eMeta_PUT_DOWN);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->putDownClip;
        playback->mode = PlayOnce;
        playback->from = 0.0f;
        playback->to = live->putDownFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 2: {
        PutDownArguments *args = (PutDownArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->item2;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3: {
        volatile ScriptAnimationSegmentFrame *playback;
        live->putDown = ((const PutDownArguments *)pFrame->m_pNextVariables)->putDown;
        live->item = variables->item2;
        ScriptImports.Zgeom__Setposdir(live->item, &frame->itemPosition, &frame->itemDirection);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->putDownClip;
        playback->mode = PlayOnce;
        playback->from = live->putDownFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Scientistbodyguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Scientistbodyguard_root_enter_fc);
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

void M10_M10_Scientistbodyguard_StaticImports(ScriptState *pSS) {
}

void M10_M10_Scientistbodyguard_Initialize(void) {
}

f32 M10_M10_Scientistbodyguard_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Scientistbodyguard_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Scientistbodyguard_SetIdleState_Frame *)pFrame;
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

f32 M10_M10_Scientistbodyguard_RememberStateAndSetIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Scientistbodyguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->rememberedState = (sptr)vframe->rememberedState;
        ((M10_M10_Scientistbodyguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Scientistbodyguard_SetFormationIdleState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Scientistbodyguard_SetIdleState_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Scientistbodyguard_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Scientistbodyguard_UnpackStaticResources(ScriptState *pSS) {
}

void M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_on_m10_scientistarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_RememberStateAndSetIdle_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->rememberedState = &M10_M10_Scientistbodyguard_FollowTargetState;
    __ob_rt_call(pSS, &callFrame->header, 5, &M10_M10_Scientistbodyguard_RememberStateAndSetIdle_fc);
    SF.Free(callFrame);
}

void M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_scientistarrived:
        M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_on_m10_scientistarrived(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
} M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_Children;

f32 M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile u8 flags;
        volatile s32 moveResult;
    } RunFrame;
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
        v3 destination;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 turnOptions;
        f32 angleTolerance;
        v3 facing;
    } FaceArguments;
    typedef volatile struct {
        LocalVarEntry header;
        sptr duration;
    } FinishArguments;
    enum { DID_TURN = 1,
        QUICK_TURN = 1 };
    v3 position;
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    RunFrame *arguments;
    M10_M10_Scientistbodyguard_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    arguments = (RunFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_Children));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientistbodyguard_WalkToSuitcasePlaceState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(&position, pSS->m_rThis);
        if (50.0f < ScriptImports.Math__Vdist(&variables->destination, &position)) {
            {
                MoveArguments *args = (MoveArguments *)pFrame->m_pNextVariables;
                args->destination = variables->destination;
                args->followUp = NULL;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        }
        goto face_destination;
    case 2:
        arguments->moveResult = ((MoveArguments *)pFrame->m_pNextVariables)->result;
face_destination:
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->facing = variables->suitcasePlaceDir;
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->turnOptions &= ~QUICK_TURN;
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 3:
        arguments->flags = (arguments->flags & ~DID_TURN) |
            (((const FaceArguments *)pFrame->m_pNextVariables)->result & DID_TURN);
        ((FinishArguments *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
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
