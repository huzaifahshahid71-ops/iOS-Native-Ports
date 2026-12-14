#include "openblood/decompiled.h"
#include "M10_M10_Lobbysuitecasemover.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"


typedef struct {
    LocalVarEntry header;
    s8 itemincontainer2;
    u8 unknown15[3];
    u32 itemincontainer;
} M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_Frame;
typedef char check_m10_m10_lobbysuitecasemover_getbombfromsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_Frame) == 0x1c) ? 1 : -1];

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
} M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_Frame;
typedef char check_m10_m10_lobbysuitecasemover_iscarryingsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Lobbysuitecasemover_IsObjectInsideBox_Frame;
typedef char check_m10_m10_lobbysuitecasemover_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Frame;
typedef char check_m10_m10_lobbysuitecasemover_pickupnextsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Frame) == 0x18) ? 1 : -1];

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
} M10_M10_Lobbysuitecasemover_PickUpSuitcase_Frame;
typedef char check_m10_m10_lobbysuitecasemover_pickupsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_PickUpSuitcase_Frame) == 0x5c) ? 1 : -1];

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
} M10_M10_Lobbysuitecasemover_PutDownSuitcase_Frame;
typedef char check_m10_m10_lobbysuitecasemover_putdownsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_PutDownSuitcase_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Lobbysuitecasemover_RandomIntInRange_Frame;
typedef char check_m10_m10_lobbysuitecasemover_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 forwardWalkResult;
    s32 backwardWalkResult;
} M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_Frame;
typedef char check_m10_m10_lobbysuitecasemover_walktosuitcasepickupstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 forwardWalkResult;
    s32 backwardWalkResult;
} M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_Frame;
typedef char check_m10_m10_lobbysuitecasemover_walktosuitcasedropoffstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_Frame) == 0x1c) ? 1 : -1];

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

const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Lobbysuitecasemover_PickUpSuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Lobbysuitecasemover_PutDownSuitcaseState;
const STATECONTROLLER M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_fc;
const STATECONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_fc;
const STATECONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_run_fc;
const STATECONTROLLER M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState;
const STATECONTROLLER M10_M10_Lobbysuitecasemover_state1;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_StandIdleState_run_fc;
const STATECONTROLLER M10_M10_Lobbysuitecasemover_StandIdleState;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PickUpSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PutDownSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_root_run_fc;
const STATECONTROLLER M10_M10_Lobbysuitecasemover_root;
f32 M10_M10_Lobbysuitecasemover_root_enter(ScriptState *pSS);
void M10_M10_Lobbysuitecasemover_Imports(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_IsCarryingSuitcase(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_IsObjectInsideBox(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_GetBombFromSuitcase(ScriptState *pSS);
void M10_M10_Lobbysuitecasemover_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_enter(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_destroy(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_PickUpNextSuitcase(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_enter(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_enter(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_enter(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_enter(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_enter(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_run(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_StandIdleState_run(ScriptState *pSS);
void M10_M10_Lobbysuitecasemover_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbysuitecasemover_PickUpSuitcase(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_PutDownSuitcase(ScriptState *pSS);
f32 M10_M10_Lobbysuitecasemover_root_run(ScriptState *pSS);
void M10_M10_Lobbysuitecasemover_StaticImports(ScriptState *pSS);
void M10_M10_Lobbysuitecasemover_Initialize(void);
void M10_M10_Lobbysuitecasemover_UnpackResources(ScriptState *pSS);
void M10_M10_Lobbysuitecasemover_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Lobbysuitecasemover_functions[] = {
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
    &M10_M10_Lobbysuitecasemover_IsObjectInsideBox_fc,
    &M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_fc,
    &M10_M10_Lobbysuitecasemover_PickUpSuitcase_fc,
    &M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_fc,
};
static const STATECONTROLLER *const M10_M10_Lobbysuitecasemover_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_root_enter_fc = { M10_M10_Lobbysuitecasemover_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_RandomIntInRange_fc = { M10_M10_Lobbysuitecasemover_RandomIntInRange, sizeof(M10_M10_Lobbysuitecasemover_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Lobbysuitecasemover_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_fc = { M10_M10_Lobbysuitecasemover_IsCarryingSuitcase, sizeof(M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_Frame, carryFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_IsObjectInsideBox_fc = { M10_M10_Lobbysuitecasemover_IsObjectInsideBox, sizeof(M10_M10_Lobbysuitecasemover_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Lobbysuitecasemover_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_fc = { M10_M10_Lobbysuitecasemover_GetBombFromSuitcase, sizeof(M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_Frame, itemincontainer), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_enter_fc = { M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_destroy_fc = { M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_fc = { M10_M10_Lobbysuitecasemover_PickUpNextSuitcase, sizeof(M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_enter_fc = { M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_run_fc = { M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_enter_fc = { M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_run_fc = { M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_enter_fc = { M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_fc = { M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run, sizeof(M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_Frame, forwardWalkResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_enter_fc = { M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_fc = { M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run, sizeof(M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_Frame, forwardWalkResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_enter_fc = { M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_run_fc = { M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_StandIdleState_run_fc = { M10_M10_Lobbysuitecasemover_StandIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PickUpSuitcase_fc = { M10_M10_Lobbysuitecasemover_PickUpSuitcase, sizeof(M10_M10_Lobbysuitecasemover_PickUpSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Lobbysuitecasemover_PickUpSuitcase_Frame, itemFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_PutDownSuitcase_fc = { M10_M10_Lobbysuitecasemover_PutDownSuitcase, sizeof(M10_M10_Lobbysuitecasemover_PutDownSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Lobbysuitecasemover_PutDownSuitcase_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbysuitecasemover_root_run_fc = { M10_M10_Lobbysuitecasemover_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M10_M10_Lobbysuitecasemover_root = { &M10_M10_Lobbysuitecasemover_root_run_fc, &M10_M10_Lobbysuitecasemover_root_enter_fc, 0, 0, M10_M10_Lobbysuitecasemover_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Lobbysuitecasemover_PickUpSuitcaseState = { &M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_run_fc, &M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_enter_fc, 0, 0, M10_M10_Lobbysuitecasemover_functions, 4, 5, &M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState, 0 };
const STATECONTROLLER M10_M10_Lobbysuitecasemover_PutDownSuitcaseState = { &M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_run_fc, &M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_enter_fc, 0, 0, M10_M10_Lobbysuitecasemover_functions, 4, 5, &M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState, 0 };
const STATECONTROLLER M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState = { &SuspendState_run_fc, &M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_enter_fc, &M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_destroy_fc, 0, M10_M10_Lobbysuitecasemover_functions, 3, 5, &M10_M10_Lobbysuitecasemover_state1, 0 };
const STATECONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState = { &M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_fc, &M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_enter_fc, 0, 0, M10_M10_Lobbysuitecasemover_functions, 4, 5, &M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState, 0 };
const STATECONTROLLER M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState = { &M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_fc, &M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_enter_fc, 0, 0, M10_M10_Lobbysuitecasemover_functions, 4, 5, &M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState, 0 };
const STATECONTROLLER M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState = { &M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_run_fc, &M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_enter_fc, 0, 0, M10_M10_Lobbysuitecasemover_functions, 3, 5, &M10_M10_Lobbysuitecasemover_state1, 0 };
const STATECONTROLLER M10_M10_Lobbysuitecasemover_state1 = { &SuspendState_run_fc, 0, 0, 0, M10_M10_Lobbysuitecasemover_functions, 2, 5, &M10_M10_Lobbysuitecasemover_root, 0 };
const STATECONTROLLER M10_M10_Lobbysuitecasemover_StandIdleState = { &M10_M10_Lobbysuitecasemover_StandIdleState_run_fc, 0, 0, 0, M10_M10_Lobbysuitecasemover_functions, 3, 5, &M10_M10_Lobbysuitecasemover_state1, 0 };
static const SCRIPTIMPORT M10_M10_Lobbysuitecasemover_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Lobbysuitecasemover_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Lobbysuitecasemover = {
    "M10_M10_Lobbysuitecasemover",
    sizeof(M10_M10_Lobbysuitecasemover_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Lobbysuitecasemover_root,
    &__ob_script_Alllevels_Civilian,
    M10_M10_Lobbysuitecasemover_virtual_states,
    M10_M10_Lobbysuitecasemover_ProcessMessage,
    M10_M10_Lobbysuitecasemover_Initialize,
    M10_M10_Lobbysuitecasemover_statics,
    M10_M10_Lobbysuitecasemover_Imports,
    M10_M10_Lobbysuitecasemover_StaticImports,
    M10_M10_Lobbysuitecasemover_UnpackResources,
    M10_M10_Lobbysuitecasemover_UnpackStaticResources,
    M10_M10_Lobbysuitecasemover_properties
};

f32 M10_M10_Lobbysuitecasemover_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    anim putDownSuitcase;
    anim getSuitcase;
    M10_M10_Lobbysuitecasemover_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->pickUpClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Suitcase_Ground");
        putDownSuitcase = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Hero_Generic/PutDown_Suitcase");
        variables->carriedSuitcase = 0;
        variables->putDownClip = putDownSuitcase;
        variables->putSuitcase = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Put_Suitcase");
        variables->checkSuitcase = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Check_Suitcase");
        getSuitcase = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Get_Suitcase");
        variables->suitcaseIndex = 0;
        variables->nextSuitcase = 0;
        variables->followSuitcaseRoute = 1;
        variables->forwardRoute = 1;
        variables->getSuitcase = getSuitcase;
        variables->scratchHead = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        variables->civilianPerception = 0;
        variables->armedResponse = 1;
        variables->idleState = &M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState;
        variables->perception.level = eInterestlevel_Neutral;
        if (ScriptImports.Zlist__Getcount(variables->suitcases) == 0 || ScriptImports.Zlist__Getcount(variables->firstPoints) == 0 || ScriptImports.Zlist__Getcount(variables->secondPoints) == 0) {
            variables->idleState = &M10_M10_Lobbysuitecasemover_StandIdleState;
        }
        if (ScriptImports.Zlist__Getcount(variables->suitcases) != ScriptImports.Zlist__Getcount(variables->firstPoints) || ScriptImports.Zlist__Getcount(variables->suitcases) != ScriptImports.Zlist__Getcount(variables->secondPoints)) {
            variables->idleState = &M10_M10_Lobbysuitecasemover_StandIdleState;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Lobbysuitecasemover_Imports(ScriptState *pSS) {
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->suitcases, sizeof(pScriptVariables->suitcases));
    SF.Input(&pScriptVariables->firstPoints, sizeof(pScriptVariables->firstPoints));
    SF.Input(&pScriptVariables->secondPoints, sizeof(pScriptVariables->secondPoints));
}

f32 M10_M10_Lobbysuitecasemover_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Lobbysuitecasemover_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbysuitecasemover_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Lobbysuitecasemover_RandomIntInRange_Frame *)pFrame;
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

f32 M10_M10_Lobbysuitecasemover_IsCarryingSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_Frame *frame;
    volatile M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_Frame *vframe;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_Frame *)pFrame;
    vframe = (volatile M10_M10_Lobbysuitecasemover_IsCarryingSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->owner = ScriptImports.Item__Getowner(pScriptVariables->carriedSuitcase);
        vframe->ownerIsSelf = vframe->owner == pSS->m_rThis;
        frame->result = *(volatile u8 *)&frame->carryFlags & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbysuitecasemover_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Lobbysuitecasemover_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbysuitecasemover_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Lobbysuitecasemover_IsObjectInsideBox_Frame *)pFrame;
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

f32 M10_M10_Lobbysuitecasemover_GetBombFromSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_Frame *frame;
    const volatile M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_Frame *vframe;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_Frame *)pFrame;
    vframe = (const volatile M10_M10_Lobbysuitecasemover_GetBombFromSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->itemincontainer = ScriptImports.Item__Getitemincontainer(pScriptVariables->carriedSuitcase, "Equip_Bomb_01");
        frame->itemincontainer2 = (s8)vframe->itemincontainer;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Lobbysuitecasemover_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (payload->event == 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbysuitecasemover_CarrySuitcaseRouteState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)(pScriptVariables->perception.level - 4) < 2U && ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            pSS->m_Flags |= SC_KEEP_RUNNING;
            pScriptVariables->nextSuitcase = ScriptImports.Zlist__Getref(pScriptVariables->suitcases, pScriptVariables->suitcaseIndex);
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Lobbysuitecasemover_PickUpSuitcase_Frame M10_M10_Lobbysuitecasemover_PickUpSuitcase;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Children;

f32 M10_M10_Lobbysuitecasemover_PickUpNextSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Frame *frame;
    LocalVarEntry *child;
    s32 nextSuitcase;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbysuitecasemover_PickUpNextSuitcase_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        nextSuitcase = pScriptVariables->nextSuitcase;
        if (nextSuitcase != 0) {
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = nextSuitcase;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        pScriptVariables->carriedSuitcase = pScriptVariables->nextSuitcase;
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Lobbysuitecasemover_PickUpSuitcase_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->nextSuitcase = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M10_M10_Lobbysuitecasemover_PickUpSuitcaseState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M10_M10_Lobbysuitecasemover_PickUpSuitcase_Frame M10_M10_Lobbysuitecasemover_PickUpSuitcase;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_run_Children;

f32 M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbysuitecasemover_PickUpSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->carriedSuitcase = ScriptImports.Zlist__Getref(pScriptVariables->suitcases, pScriptVariables->suitcaseIndex);
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbysuitecasemover_PickUpSuitcase_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState;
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

f32 M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M10_M10_Lobbysuitecasemover_PutDownSuitcaseState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    M10_M10_Lobbysuitecasemover_PutDownSuitcase_Frame M10_M10_Lobbysuitecasemover_PutDownSuitcase;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_run_Children;

f32 M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeRouteFlags[SC_MEMBER_OFFSET(M10_M10_Lobbysuitecasemover_Variables, flags290)];
        s32 followSuitcaseRoute : 1;
        s32 forwardRoute : 1;
        s32 : 30;
        s32 suitcaseIndex;
        REF nextSuitcase;
        anim checkSuitcase;
        anim getSuitcase;
        anim scratchHead;
        anim pickUpSuitcase;
        anim putDownSuitcase;
        anim putSuitcase;
        REF firstPoints;
        REF secondPoints;
        REF suitcases;
        REF carriedSuitcase;
    } SuitcaseMoverVariables;
    typedef struct {
        LocalVarEntry header;
        u8 loop : 1;
        u8 : 7;
        anim clip;
    } UpperBodyAnimationArguments;
    typedef char check_suitcase_mover_carry[(sizeof(void *) != 4 ||
                                                (sizeof(SuitcaseMoverVariables) == 0x2B8 && sizeof(UpperBodyAnimationArguments) == 0x18 &&
                                                    SC_MEMBER_OFFSET(SuitcaseMoverVariables, suitcaseIndex) == 0x294 &&
                                                    SC_MEMBER_OFFSET(SuitcaseMoverVariables, scratchHead) == 0x2A0 &&
                                                    SC_MEMBER_OFFSET(SuitcaseMoverVariables, suitcases) == 0x2B0))
            ? 1
            : -1];
    enum { ChildFrameSize = sizeof(M10_M10_Lobbysuitecasemover_PutDownSuitcaseState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    SuitcaseMoverVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->carriedSuitcase = ScriptImports.Zlist__Getref(variables->suitcases, variables->suitcaseIndex);
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbysuitecasemover_PutDownSuitcase_fc);
        return SC_CONTINUE;
    case 2:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        variables->suitcaseIndex++;
        if (variables->suitcaseIndex >= ScriptImports.Zlist__Getcount(variables->suitcases)) {
            variables->suitcaseIndex = 0;
            variables->forwardRoute = !variables->forwardRoute;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            volatile UpperBodyAnimationArguments *scratch = (volatile UpperBodyAnimationArguments *)pFrame->m_pNextVariables;
            scratch->clip = variables->scratchHead;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)scratch)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 3:
    case 5:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_Children;

f32 M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeRouteFlags[SC_MEMBER_OFFSET(M10_M10_Lobbysuitecasemover_Variables, flags290)];
        s32 followSuitcaseRoute : 1;
        s32 forwardRoute : 1;
        s32 : 30;
        s32 suitcaseIndex;
        u8 beforePoints[SC_MEMBER_OFFSET(M10_M10_Lobbysuitecasemover_Variables, firstPoints) - SC_MEMBER_END(M10_M10_Lobbysuitecasemover_Variables, suitcaseIndex)];
        REF firstPoints;
        REF secondPoints;
    } SuitcaseMoverVariables;
    typedef char check_route_variables[(sizeof(void *) != 4 ||
                                           (SC_MEMBER_OFFSET(SuitcaseMoverVariables, suitcaseIndex) == 0x294 &&
                                               SC_MEMBER_OFFSET(SuitcaseMoverVariables, firstPoints) == 0x2A8))
            ? 1
            : -1];
    enum { ChildFrameSize = sizeof(M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_Children) };
    LocalVarEntry *pFrame;
    volatile M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_Frame *vframe;
    SuitcaseMoverVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Lobbysuitecasemover_WalkToSuitcasePickupState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        if (variables->forwardRoute) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target =
                ScriptImports.Zlist__Getref(variables->firstPoints, variables->suitcaseIndex);
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            vframe->forwardWalkResult =
                ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        } else {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target =
                ScriptImports.Zlist__Getref(variables->secondPoints, variables->suitcaseIndex);
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 3:
            vframe->backwardWalkResult =
                ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        }
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbysuitecasemover_PickUpSuitcaseState;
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

f32 M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_Children;

f32 M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeRouteFlags[SC_MEMBER_OFFSET(M10_M10_Lobbysuitecasemover_Variables, flags290)];
        s32 followSuitcaseRoute : 1;
        s32 forwardRoute : 1;
        s32 : 30;
        s32 suitcaseIndex;
        u8 beforePoints[SC_MEMBER_OFFSET(M10_M10_Lobbysuitecasemover_Variables, firstPoints) - SC_MEMBER_END(M10_M10_Lobbysuitecasemover_Variables, suitcaseIndex)];
        REF firstPoints;
        REF secondPoints;
    } SuitcaseMoverVariables;
    typedef char check_route_variables[(sizeof(void *) != 4 ||
                                           (SC_MEMBER_OFFSET(SuitcaseMoverVariables, suitcaseIndex) == 0x294 &&
                                               SC_MEMBER_OFFSET(SuitcaseMoverVariables, firstPoints) == 0x2A8))
            ? 1
            : -1];
    enum { ChildFrameSize = sizeof(M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_Children) };
    LocalVarEntry *pFrame;
    volatile M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_Frame *vframe;
    SuitcaseMoverVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Lobbysuitecasemover_WalkToSuitcaseDropoffState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        if (variables->forwardRoute) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target =
                ScriptImports.Zlist__Getref(variables->secondPoints, variables->suitcaseIndex);
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            vframe->forwardWalkResult =
                ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        } else {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target =
                ScriptImports.Zlist__Getref(variables->firstPoints, variables->suitcaseIndex);
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 3:
            vframe->backwardWalkResult =
                ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        }
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbysuitecasemover_PutDownSuitcaseState;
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

f32 M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbysuitecasemover_IdleAfterDeliveryState_run(ScriptState *pSS) {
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

f32 M10_M10_Lobbysuitecasemover_StandIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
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
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M10_M10_Lobbysuitecasemover_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M10_M10_Lobbysuitecasemover_on_waypointnotify(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToPositionAndFace_Frame Alllevels_Basefunc_WalkToPositionAndFace;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M10_M10_Lobbysuitecasemover_PickUpSuitcase_Children;

f32 M10_M10_Lobbysuitecasemover_PickUpSuitcase(ScriptState *pSS) {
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
        ChildFrameSize = sizeof(M10_M10_Lobbysuitecasemover_PickUpSuitcase_Children),
        CleanupIndex = 6 };
    LocalVarEntry *pFrame;
    PickUpFrame *pPickUp;
    volatile PickUpFrame *pLivePickUp;
    const M10_M10_Lobbysuitecasemover_Variables *pScriptVariables;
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
        pLivePickUp->item = pScriptVariables->carriedSuitcase;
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
        pTakeItem->item = pScriptVariables->carriedSuitcase;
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
} M10_M10_Lobbysuitecasemover_PutDownSuitcase_Children;

f32 M10_M10_Lobbysuitecasemover_PutDownSuitcase(ScriptState *pSS) {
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
        ChildFrameSize = sizeof(M10_M10_Lobbysuitecasemover_PutDownSuitcase_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    const M10_M10_Lobbysuitecasemover_Variables *variables;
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
        args->item = variables->carriedSuitcase;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3: {
        volatile ScriptAnimationSegmentFrame *playback;
        live->putDown = ((const PutDownArguments *)pFrame->m_pNextVariables)->putDown;
        live->item = variables->carriedSuitcase;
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

f32 M10_M10_Lobbysuitecasemover_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Lobbysuitecasemover_root_enter_fc);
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

void M10_M10_Lobbysuitecasemover_StaticImports(ScriptState *pSS) {
}

void M10_M10_Lobbysuitecasemover_Initialize(void) {
}

void M10_M10_Lobbysuitecasemover_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Lobbysuitecasemover_UnpackStaticResources(ScriptState *pSS) {
}
