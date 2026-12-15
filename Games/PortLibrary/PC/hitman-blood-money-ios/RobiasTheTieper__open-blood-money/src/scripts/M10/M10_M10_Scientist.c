#include "openblood/decompiled.h"
#include "M10_M10_Levelcontrol.h"
#include "M10_M10_Civilian_Room.h"
#include "Alllevels/Civilian.h"
#include "M10_M10_Scientist_Variables.h"

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *state;
} M10_M10_Scientist_SetIdleState_Frame;
typedef char check_m10_m10_scientist_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_SetIdleState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 itemincontainer2;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u32 itemincontainer;
} M10_M10_Scientist_GetBombFromSuitcase_Frame;
typedef char check_m10_m10_scientist_getbombfromsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_GetBombFromSuitcase_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 itemResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 itemResultFlagsPad[3];
    u32 itemincontainer;
    s16 anim;
    s16 anim2;
} M10_M10_Scientist_InspectSuitcase_Frame;
typedef char check_m10_m10_scientist_inspectsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_InspectSuitcase_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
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
} M10_M10_Scientist_IsCarryingSuitcase_Frame;
typedef char check_m10_m10_scientist_iscarryingsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_IsCarryingSuitcase_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Scientist_IsObjectInsideBox_Frame;
typedef char check_m10_m10_scientist_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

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
} M10_M10_Scientist_PickUpSuitcase_Frame;
typedef char check_m10_m10_scientist_pickupsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_PickUpSuitcase_Frame) == 0x5c) ? 1 : -1];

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
} M10_M10_Scientist_PutDownSuitcase_Frame;
typedef char check_m10_m10_scientist_putdownsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_PutDownSuitcase_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Scientist_RandomIntInRange_Frame;
typedef char check_m10_m10_scientist_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SPEAKTRESPASSWARNING_ARGUMENTS
} M10_M10_Scientist_SpeakTrespassWarning_Frame;
typedef char check_m10_m10_scientist_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_SpeakTrespassWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 pickupRes : 1;
            u8 checkRes : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M10_M10_Scientist_InspectSuitcaseState_run_Frame;
typedef char check_m10_m10_scientist_inspectsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_InspectSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actionFlags;
    u8 unknown15[3];
    s32 callResult;
} M10_M10_Scientist_WalkToMeetingSpotState_run_Frame;
typedef char check_m10_m10_scientist_walktomeetingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_WalkToMeetingSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M10_M10_Scientist_ReleaseSecondBodyguardState_run_Frame;
typedef char check_m10_m10_scientist_releasesecondbodyguardstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_ReleaseSecondBodyguardState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M10_M10_Scientist_ReleaseFirstBodyguardState_run_Frame;
typedef char check_m10_m10_scientist_releasefirstbodyguardstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_ReleaseFirstBodyguardState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_Frame;
typedef char check_m10_m10_scientist_notifyfirstbodyguardarrivedstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Scientist_EnterCarWithSuitcaseState_run_Frame;
typedef char check_m10_m10_scientist_entercarwithsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_EnterCarWithSuitcaseState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M10_M10_Scientist_ArrivedAsPassengerState_run_Frame;
typedef char check_m10_m10_scientist_arrivedaspassengerstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_ArrivedAsPassengerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
    ScriptArgumentWord moveResult2;
} M10_M10_Scientist_WaitForSuitcaseCheckState_run_Frame;
typedef char check_m10_m10_scientist_waitforsuitcasecheckstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_WaitForSuitcaseCheckState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_ExitCar_fc;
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
extern const FUNCTIONCONTROLLER M10_M10_Civilian_Room_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M10_M10_Civilian_Room;
extern const STATECONTROLLER M10_M10_Civilian_Room_root;
void M10_M10_Civilian_Room_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Scientist_InspectSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_InspectSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Scientist_InspectSuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Scientist_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_WalkToMeetingSpotState_run_fc;
const STATECONTROLLER M10_M10_Scientist_WalkToMeetingSpotState;
const FUNCTIONCONTROLLER M10_M10_Scientist_ReleaseSecondBodyguardState_run_fc;
const STATECONTROLLER M10_M10_Scientist_ReleaseSecondBodyguardState;
const FUNCTIONCONTROLLER M10_M10_Scientist_ReleaseFirstBodyguardState_run_fc;
const STATECONTROLLER M10_M10_Scientist_ReleaseFirstBodyguardState;
const FUNCTIONCONTROLLER M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_fc;
const STATECONTROLLER M10_M10_Scientist_NotifyFirstBodyguardArrivedState;
const FUNCTIONCONTROLLER M10_M10_Scientist_EnterCarWithSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Scientist_EnterCarWithSuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Scientist_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_IsCarryingSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_GetBombFromSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_PickUpSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_SpeakTrespassWarning_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_PutDownSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_root_run_fc;
const STATECONTROLLER M10_M10_Scientist_root;
const FUNCTIONCONTROLLER M10_M10_Scientist_SetIdleState_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_RideInCarState_run_fc;
const STATECONTROLLER M10_M10_Scientist_RideInCarState;
const FUNCTIONCONTROLLER M10_M10_Scientist_ArrivedAsPassengerState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Scientist_ArrivedAsPassengerState_run_fc;
const STATECONTROLLER M10_M10_Scientist_ArrivedAsPassengerState;
const FUNCTIONCONTROLLER M10_M10_Scientist_WaitForSuitcaseCheckState_run_fc;
const STATECONTROLLER M10_M10_Scientist_WaitForSuitcaseCheckState;
f32 M10_M10_Scientist_InspectSuitcase(ScriptState *pSS);
f32 M10_M10_Scientist_InspectSuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Scientist_root_enter(ScriptState *pSS);
f32 M10_M10_Scientist_WalkToMeetingSpotState_run(ScriptState *pSS);
f32 M10_M10_Scientist_ReleaseSecondBodyguardState_run(ScriptState *pSS);
f32 M10_M10_Scientist_ReleaseFirstBodyguardState_run(ScriptState *pSS);
f32 M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run(ScriptState *pSS);
void M10_M10_Scientist_Imports(ScriptState *pSS);
void M10_M10_Scientist_EnterCarWithSuitcaseState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientist_EnterCarWithSuitcaseState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Scientist_EnterCarWithSuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Scientist_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Scientist_IsCarryingSuitcase(ScriptState *pSS);
f32 M10_M10_Scientist_IsObjectInsideBox(ScriptState *pSS);
f32 M10_M10_Scientist_GetBombFromSuitcase(ScriptState *pSS);
f32 M10_M10_Scientist_PickUpSuitcase(ScriptState *pSS);
f32 M10_M10_Scientist_SpeakTrespassWarning(ScriptState *pSS);
f32 M10_M10_Scientist_PutDownSuitcase(ScriptState *pSS);
f32 M10_M10_Scientist_root_run(ScriptState *pSS);
void M10_M10_Scientist_StaticImports(ScriptState *pSS);
void M10_M10_Scientist_Initialize(void);
f32 M10_M10_Scientist_SetIdleState(ScriptState *pSS);
void M10_M10_Scientist_RideInCarState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientist_RideInCarState_on_evm10_showeventcam(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientist_RideInCarState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientist_RideInCarState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientist_RideInCarState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientist_RideInCarState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Scientist_RideInCarState_run(ScriptState *pSS);
f32 M10_M10_Scientist_ArrivedAsPassengerState_enter(ScriptState *pSS);
void M10_M10_Scientist_ArrivedAsPassengerState_on_starttomove(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientist_ArrivedAsPassengerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Scientist_ArrivedAsPassengerState_run(ScriptState *pSS);
void M10_M10_Scientist_WaitForSuitcaseCheckState_on_m10_checksuitcase(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Scientist_WaitForSuitcaseCheckState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Scientist_WaitForSuitcaseCheckState_run(ScriptState *pSS);
void M10_M10_Scientist_UnpackResources(ScriptState *pSS);
void M10_M10_Scientist_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Scientist_functions[] = {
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
    &M10_M10_Scientist_SpeakTrespassWarning_fc,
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
    &M10_M10_Scientist_IsObjectInsideBox_fc,
    &M10_M10_Scientist_IsCarryingSuitcase_fc,
    &M10_M10_Scientist_PickUpSuitcase_fc,
    &M10_M10_Scientist_GetBombFromSuitcase_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Scientist_virtual_states[] = {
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
    &M10_M10_Scientist_RideInCarState,
    &M10_M10_Scientist_ReleaseSecondBodyguardState,
    &M10_M10_Scientist_ReleaseFirstBodyguardState,
    &M10_M10_Scientist_WaitForSuitcaseCheckState,
};
const FUNCTIONCONTROLLER M10_M10_Scientist_InspectSuitcase_fc = { M10_M10_Scientist_InspectSuitcase, sizeof(M10_M10_Scientist_InspectSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_InspectSuitcase_Frame, itemResultFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_InspectSuitcaseState_run_fc = { M10_M10_Scientist_InspectSuitcaseState_run, sizeof(M10_M10_Scientist_InspectSuitcaseState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_InspectSuitcaseState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_root_enter_fc = { M10_M10_Scientist_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_WalkToMeetingSpotState_run_fc = { M10_M10_Scientist_WalkToMeetingSpotState_run, sizeof(M10_M10_Scientist_WalkToMeetingSpotState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_WalkToMeetingSpotState_run_Frame, actionFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_ReleaseSecondBodyguardState_run_fc = { M10_M10_Scientist_ReleaseSecondBodyguardState_run, sizeof(M10_M10_Scientist_ReleaseSecondBodyguardState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_ReleaseSecondBodyguardState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_ReleaseFirstBodyguardState_run_fc = { M10_M10_Scientist_ReleaseFirstBodyguardState_run, sizeof(M10_M10_Scientist_ReleaseFirstBodyguardState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_ReleaseFirstBodyguardState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_fc = { M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run, sizeof(M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_EnterCarWithSuitcaseState_run_fc = { M10_M10_Scientist_EnterCarWithSuitcaseState_run, sizeof(M10_M10_Scientist_EnterCarWithSuitcaseState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_EnterCarWithSuitcaseState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_RandomIntInRange_fc = { M10_M10_Scientist_RandomIntInRange, sizeof(M10_M10_Scientist_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_IsCarryingSuitcase_fc = { M10_M10_Scientist_IsCarryingSuitcase, sizeof(M10_M10_Scientist_IsCarryingSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_IsCarryingSuitcase_Frame, carryFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_IsObjectInsideBox_fc = { M10_M10_Scientist_IsObjectInsideBox, sizeof(M10_M10_Scientist_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_GetBombFromSuitcase_fc = { M10_M10_Scientist_GetBombFromSuitcase, sizeof(M10_M10_Scientist_GetBombFromSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_GetBombFromSuitcase_Frame, itemincontainer), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_PickUpSuitcase_fc = { M10_M10_Scientist_PickUpSuitcase, sizeof(M10_M10_Scientist_PickUpSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_PickUpSuitcase_Frame, itemFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_SpeakTrespassWarning_fc = { M10_M10_Scientist_SpeakTrespassWarning, sizeof(M10_M10_Scientist_SpeakTrespassWarning_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_PutDownSuitcase_fc = { M10_M10_Scientist_PutDownSuitcase, sizeof(M10_M10_Scientist_PutDownSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_PutDownSuitcase_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_root_run_fc = { M10_M10_Scientist_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Scientist_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Scientist_SetIdleState_Frame, state), SC_MEMBER_END(M10_M10_Scientist_SetIdleState_Frame, state), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Scientist_SetIdleState_fc = { M10_M10_Scientist_SetIdleState, sizeof(M10_M10_Scientist_SetIdleState_Frame), 0, M10_M10_Scientist_SetIdleState_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Scientist_RideInCarState_run_fc = { M10_M10_Scientist_RideInCarState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_ArrivedAsPassengerState_enter_fc = { M10_M10_Scientist_ArrivedAsPassengerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_ArrivedAsPassengerState_run_fc = { M10_M10_Scientist_ArrivedAsPassengerState_run, sizeof(M10_M10_Scientist_ArrivedAsPassengerState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_ArrivedAsPassengerState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Scientist_WaitForSuitcaseCheckState_run_fc = { M10_M10_Scientist_WaitForSuitcaseCheckState_run, sizeof(M10_M10_Scientist_WaitForSuitcaseCheckState_run_Frame), SC_LOCALS_SIZE(M10_M10_Scientist_WaitForSuitcaseCheckState_run_Frame, moveResult), 0 };
const STATECONTROLLER M10_M10_Scientist_root = { &M10_M10_Scientist_root_run_fc, &M10_M10_Scientist_root_enter_fc, 0, 0, M10_M10_Scientist_functions, 1, 7, &M10_M10_Civilian_Room_root, 0 };
const STATECONTROLLER M10_M10_Scientist_InspectSuitcaseState = { &M10_M10_Scientist_InspectSuitcaseState_run_fc, 0, 0, 0, M10_M10_Scientist_functions, 2, 7, &M10_M10_Scientist_root, 0 };
const STATECONTROLLER M10_M10_Scientist_WalkToMeetingSpotState = { &M10_M10_Scientist_WalkToMeetingSpotState_run_fc, 0, 0, 0, M10_M10_Scientist_functions, 2, 7, &M10_M10_Scientist_root, 0 };
const STATECONTROLLER M10_M10_Scientist_ReleaseSecondBodyguardState = { &M10_M10_Scientist_ReleaseSecondBodyguardState_run_fc, 0, 0, 0, M10_M10_Scientist_functions, 2, 7, &M10_M10_Scientist_root, 0 };
const STATECONTROLLER M10_M10_Scientist_ReleaseFirstBodyguardState = { &M10_M10_Scientist_ReleaseFirstBodyguardState_run_fc, 0, 0, 0, M10_M10_Scientist_functions, 2, 7, &M10_M10_Scientist_root, 0 };
const STATECONTROLLER M10_M10_Scientist_NotifyFirstBodyguardArrivedState = { &M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_fc, 0, 0, 0, M10_M10_Scientist_functions, 2, 7, &M10_M10_Scientist_root, 0 };
const STATECONTROLLER M10_M10_Scientist_EnterCarWithSuitcaseState = { &M10_M10_Scientist_EnterCarWithSuitcaseState_run_fc, 0, 0, M10_M10_Scientist_EnterCarWithSuitcaseState_messages, M10_M10_Scientist_functions, 2, 7, &M10_M10_Scientist_root, 0 };
const STATECONTROLLER M10_M10_Scientist_RideInCarState = { &M10_M10_Scientist_RideInCarState_run_fc, 0, 0, M10_M10_Scientist_RideInCarState_messages, M10_M10_Scientist_functions, 2, 7, &M10_M10_Scientist_root, 0 };
const STATECONTROLLER M10_M10_Scientist_ArrivedAsPassengerState = { &M10_M10_Scientist_ArrivedAsPassengerState_run_fc, &M10_M10_Scientist_ArrivedAsPassengerState_enter_fc, 0, M10_M10_Scientist_ArrivedAsPassengerState_messages, M10_M10_Scientist_functions, 2, 7, &M10_M10_Scientist_root, 0 };
const STATECONTROLLER M10_M10_Scientist_WaitForSuitcaseCheckState = { &M10_M10_Scientist_WaitForSuitcaseCheckState_run_fc, 0, 0, M10_M10_Scientist_WaitForSuitcaseCheckState_messages, M10_M10_Scientist_functions, 2, 7, &M10_M10_Scientist_root, 0 };
static const SCRIPTIMPORT M10_M10_Scientist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Scientist_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Scientist = {
    "M10_M10_Scientist",
    sizeof(M10_M10_Scientist_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Scientist_root,
    &__ob_script_M10_M10_Civilian_Room,
    M10_M10_Scientist_virtual_states,
    0,
    M10_M10_Scientist_Initialize,
    M10_M10_Scientist_statics,
    M10_M10_Scientist_Imports,
    M10_M10_Scientist_StaticImports,
    M10_M10_Scientist_UnpackResources,
    M10_M10_Scientist_UnpackStaticResources,
    M10_M10_Scientist_properties
};

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M10_M10_Scientist_InspectSuitcase_Children;

f32 M10_M10_Scientist_InspectSuitcase(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *next3;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next4;
    LocalVarEntry *next5;
    LocalVarEntry *pFrame;
    M10_M10_Scientist_InspectSuitcase_Frame *frame;
    LocalVarEntry *child;
    f32 firstSpeed;
    f32 secondSpeed;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_InspectSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientist_InspectSuitcase_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientist_InspectSuitcase_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->anim2 = ScriptImports.Item__Getanim((pScriptVariables->activeSuitcase), "/Movement/Put_Suitcase");
        frame->anim = ScriptImports.Item__Getanim((pScriptVariables->activeSuitcase), "/Movement/Get_Suitcase");
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        ScriptImports.Zactor__Addtoforcedrawoffscreenlist(pSS->m_rThis);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->putSuitcaseAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = 22.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
        *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->activeSuitcase;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        firstSpeed = 1.0f;
        frame->itemResultFlags = (frame->itemResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zactor__Removefromforcedrawoffscreenlist(pSS->m_rThis);
        ScriptImports.Item__Playanimsegment((pScriptVariables->activeSuitcase), (s16)(u16) * (volatile s16 *)&frame->anim2, 0x801, 0.0f, -1.0f, firstSpeed);
        next3 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next3;
            playback->clip = pScriptVariables->putSuitcaseAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 23.0f;
            playback->to = 64.0f;
            playback->speed = firstSpeed;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        *(volatile u32 *)&frame->itemincontainer = ScriptImports.Item__Getitemincontainer((pScriptVariables->activeSuitcase), "Equip_Bomb_01");
        next4 = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next4->clip = pScriptVariables->checkSuitcaseAnim;
        *(volatile s32 *)&next4->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        if (*(volatile u32 *)&frame->itemincontainer != 0) {
            SF.SendCommand(*(volatile u32 *)&frame->itemincontainer, MSG_hm3explodebombnodelay, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        }
    case 6:
        secondSpeed = 1.0f;
        ScriptImports.Item__Playanimsegment((pScriptVariables->activeSuitcase), (s16)(u16) * (volatile s16 *)&frame->anim, 0x801, 0.0f, -1.0f, secondSpeed);
        next5 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next5;
            playback->clip = pScriptVariables->playbackClip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = 30.0f;
            playback->speed = secondSpeed;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 7:
        *(volatile u32 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
        *(volatile u32 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->activeSuitcase;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 8:
        next = pFrame->m_pNextVariables;
        frame->itemResultFlags = (*(volatile u8 *)&frame->itemResultFlags & 0xFD) | ((*(u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)next)->frameFlags & 1) * 2);
        *(volatile u16 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->clip = pScriptVariables->playbackClip;
        *(volatile u32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->playbackMode = ANIMCON_StopMatching;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->from = 31.0f;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->to = 48.0f;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 9:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame Alllevels_Basefunc_StartEventCameraWithPosition;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    Alllevels_Human_PlaceRightHandItemAtObject_Frame Alllevels_Human_PlaceRightHandItemAtObject;
    M10_M10_Scientist_GetBombFromSuitcase_Frame M10_M10_Scientist_GetBombFromSuitcase;
    M10_M10_Scientist_InspectSuitcase_Frame M10_M10_Scientist_InspectSuitcase;
    M10_M10_Scientist_PickUpSuitcase_Frame M10_M10_Scientist_PickUpSuitcase;
    M10_M10_Scientist_PutDownSuitcase_Frame M10_M10_Scientist_PutDownSuitcase;
    M10_M10_Scientist_SetIdleState_Frame M10_M10_Scientist_SetIdleState;
} M10_M10_Scientist_InspectSuitcaseState_run_Children;

f32 M10_M10_Scientist_InspectSuitcaseState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 pickupRes : 1;
        u8 checkRes : 1;
        u8 : 6;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        MoveResult moveRes;
    } ScientistFrame;
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 4];
        u8 run : 1;
        u8 : 7;
    } MoveBitView;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        u8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveTargetArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF item;
    } PickupArgs;
    typedef struct {
        LocalVarEntry header;
        u32 priority;
        f32 duration;
        REF lookAt;
        REF subject;
        s32 cameraPosition;
    } DnaCheckArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag0 : 1;
        u8 : 7;
    } FlagBitView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        REF item;
        REF target;
    } PlaceItemArgs;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } ChangeStateArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Scientist_InspectSuitcaseState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    M10_M10_Scientist_Variables *variables = pSS->m_pScriptVariables;
    ScientistFrame *frame = (ScientistFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->activeSuitcase = variables->suitcase;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Scientist_PickUpSuitcase_fc);
        return SC_CONTINUE;
    case 2: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        args->target = variables->deskPos;
        args->followUp = NULL;
        ((volatile MoveBitView *)args)->run = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->moveRes = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Scientist_GetBombFromSuitcase_fc);
        return SC_CONTINUE;
    case 4:
        vframeBits->checkRes = ((const PickupArgs *)pFrame->m_pNextVariables)->status.result;
        if (vframeBits->checkRes) {
            volatile DnaCheckArgs *args = (volatile DnaCheckArgs *)pFrame->m_pNextVariables;
            args->subject = variables->bombCameraSubject;
            args->lookAt = variables->bombCameraLookAt;
            args->priority = 42;
            args->duration = 10.0f;
            args->cameraPosition = 0;
            __ob_rt_call_any(pSS, pFrame, 5, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
            return SC_CONTINUE;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Scientist_InspectSuitcase_fc);
        return SC_CONTINUE;
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Scientist_PutDownSuitcase_fc);
        return SC_CONTINUE;
    case 7:
        if (variables->suitcase == variables->realSuitcase) {
            SF.SendCommand(variables->bodyguard, MSG_m10_suitcase_dna_checked, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
            goto after_send;
        } else {
            SF.SendCommand(variables->bodyguard, MSG_m10_suitcase_dna_checked_bad, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
            goto after_send;
        }
    case 8:
        goto after_send8;
    case 9:
        goto after_send9;
after_send:
after_send8:
after_send9:
        ((volatile PickupArgs *)pFrame->m_pNextVariables)->item = variables->phoneItem;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    case 10: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        vframeBits->pickupRes = ((const PickupArgs *)args)->status.result;
        args->clip = variables->phoneAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile PlaceItemArgs *args = (volatile PlaceItemArgs *)pFrame->m_pNextVariables;
        args->item = variables->phoneItem;
        args->target = variables->dropPos;
        ((volatile FlagBitView *)args)->flag0 = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 12:
        ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M10_M10_Scientist_WaitForSuitcaseCheckState;
        __ob_rt_call(pSS, pFrame, 13, &M10_M10_Scientist_SetIdleState_fc);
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

typedef union {
    LocalVarEntry header;
    M10_M10_Scientist_SetIdleState_Frame M10_M10_Scientist_SetIdleState;
} M10_M10_Scientist_root_enter_Children;

f32 M10_M10_Scientist_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    s16 anim2;
    u32 levelcontrol;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientist_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientist_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Civilian_Room_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->pickUpClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Suitcase_Ground");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Hero_Generic/PutDown_Suitcase");
        pScriptVariables->activeSuitcase = 0;
        pScriptVariables->putDownClip = anim;
        pScriptVariables->putSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Put_Suitcase");
        pScriptVariables->checkSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Check_Suitcase");
        anim2 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Get_Suitcase");
        pScriptVariables->passengerArrivalTarget = 0;
        pScriptVariables->levelControlScript = 0;
        pScriptVariables->scientistFlags |= 1;
        pScriptVariables->playbackClip = anim2;
        pScriptVariables->phoneTakeOutAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Take_Out");
        pScriptVariables->phoneAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Talk");
        pScriptVariables->phonePutAwayAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Put_Away");
        pScriptVariables->suitcase = 0;
        pScriptVariables->scientistFlags &= ~2;
        pScriptVariables->rejection = 0;
        levelcontrol = ScriptImports.Silevelcontrol__Getlevelcontrol();
        pScriptVariables->passengerArrivalTarget = levelcontrol;
        pScriptVariables->levelControlScript = SF.FindScriptStateByRef(levelcontrol, "m10.m10_levelcontrol");
        pScriptVariables->activeSuitcase = pScriptVariables->initialSuitcase;
        pScriptVariables->carExitClips[0] = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Car_Out_Front_Left");
        pScriptVariables->carExitClips[2] = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Car_Out_Back_Left");
        pScriptVariables->seatedAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Car_SitPose_LeftFront");
        ((M10_M10_Scientist_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Scientist_EnterCarWithSuitcaseState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Scientist_SetIdleState_fc);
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
    M10_M10_Scientist_IsCarryingSuitcase_Frame M10_M10_Scientist_IsCarryingSuitcase;
    M10_M10_Scientist_PutDownSuitcase_Frame M10_M10_Scientist_PutDownSuitcase;
    M10_M10_Scientist_SetIdleState_Frame M10_M10_Scientist_SetIdleState;
} M10_M10_Scientist_WalkToMeetingSpotState_run_Children;

f32 M10_M10_Scientist_WalkToMeetingSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_WalkToMeetingSpotState_run_Frame *frame;
    volatile M10_M10_Scientist_WalkToMeetingSpotState_run_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_WalkToMeetingSpotState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Scientist_WalkToMeetingSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientist_WalkToMeetingSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientist_WalkToMeetingSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M10_M10_Scientist_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->target3;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Scientist_IsCarryingSuitcase_fc);
        return SC_CONTINUE;
    case 3:
        vframe->actionFlags = (frame->actionFlags & 0xFE) | (((volatile M10_M10_Scientist_IsCarryingSuitcase_Frame *)pFrame->m_pNextVariables)->result & 1);
        if (!(vframe->actionFlags & 1)) {
wait_for_suitcase_check:
            {
                ((volatile M10_M10_Scientist_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Scientist_WaitForSuitcaseCheckState;
            }
            __ob_rt_call(pSS, pFrame, 5, &M10_M10_Scientist_SetIdleState_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Scientist_PutDownSuitcase_fc);
        return SC_CONTINUE;
    case 4:
        goto wait_for_suitcase_check;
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Scientist_SetIdleState_Frame M10_M10_Scientist_SetIdleState;
} M10_M10_Scientist_ReleaseSecondBodyguardState_run_Children;

f32 M10_M10_Scientist_ReleaseSecondBodyguardState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_ReleaseSecondBodyguardState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_ReleaseSecondBodyguardState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientist_ReleaseSecondBodyguardState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientist_ReleaseSecondBodyguardState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->releaseSecondBodyguardWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->secondBodyguard, MSG_m10_stopfollow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((M10_M10_Scientist_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Scientist_NotifyFirstBodyguardArrivedState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Scientist_SetIdleState_fc);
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
    M10_M10_Scientist_SetIdleState_Frame M10_M10_Scientist_SetIdleState;
} M10_M10_Scientist_ReleaseFirstBodyguardState_run_Children;

f32 M10_M10_Scientist_ReleaseFirstBodyguardState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_ReleaseFirstBodyguardState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_ReleaseFirstBodyguardState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientist_ReleaseFirstBodyguardState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientist_ReleaseFirstBodyguardState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->releaseFirstBodyguardWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->firstBodyguard, MSG_m10_stopfollow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((M10_M10_Scientist_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Scientist_WalkToMeetingSpotState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Scientist_SetIdleState_fc);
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
    M10_M10_Scientist_SetIdleState_Frame M10_M10_Scientist_SetIdleState;
} M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_Children;

f32 M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientist_NotifyFirstBodyguardArrivedState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->notifyFirstBodyguardWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->firstBodyguard, MSG_m10_scientistarrived, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((M10_M10_Scientist_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Scientist_ReleaseFirstBodyguardState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Scientist_SetIdleState_fc);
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

void M10_M10_Scientist_Imports(ScriptState *pSS) {
    M10_M10_Scientist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Civilian_Room_Imports(pSS);
    SF.Input(&pScriptVariables->lookAt, sizeof(pScriptVariables->lookAt));
    SF.Input(&pScriptVariables->arrivalWaypoint, sizeof(pScriptVariables->arrivalWaypoint));
    SF.Input(&pScriptVariables->releaseSecondBodyguardWaypoint, sizeof(pScriptVariables->releaseSecondBodyguardWaypoint));
    SF.Input(&pScriptVariables->notifyFirstBodyguardWaypoint, sizeof(pScriptVariables->notifyFirstBodyguardWaypoint));
    SF.Input(&pScriptVariables->releaseFirstBodyguardWaypoint, sizeof(pScriptVariables->releaseFirstBodyguardWaypoint));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->suitcaseCheckWaypoint, sizeof(pScriptVariables->suitcaseCheckWaypoint));
    SF.Input(&pScriptVariables->deskPos, sizeof(pScriptVariables->deskPos));
    SF.Input(&pScriptVariables->firstBodyguard, sizeof(pScriptVariables->firstBodyguard));
    SF.Input(&pScriptVariables->secondBodyguard, sizeof(pScriptVariables->secondBodyguard));
    SF.Input(&pScriptVariables->bodyguard, sizeof(pScriptVariables->bodyguard));
    SF.Input(&pScriptVariables->phoneItem, sizeof(pScriptVariables->phoneItem));
    SF.Input(&pScriptVariables->dropPos, sizeof(pScriptVariables->dropPos));
    SF.Input(&pScriptVariables->realSuitcase, sizeof(pScriptVariables->realSuitcase));
    SF.Input(&pScriptVariables->initialSuitcase, sizeof(pScriptVariables->initialSuitcase));
    SF.Input(&pScriptVariables->bombCameraLookAt, sizeof(pScriptVariables->bombCameraLookAt));
    SF.Input(&pScriptVariables->bombCameraSubject, sizeof(pScriptVariables->bombCameraSubject));
}

void M10_M10_Scientist_EnterCarWithSuitcaseState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Scientist_EnterCarWithSuitcaseState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_getoutofcar:
        M10_M10_Scientist_EnterCarWithSuitcaseState_on_m10_getoutofcar(pSS, msg, pData);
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
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_EnterCarSeat_Frame Alllevels_Human_EnterCarSeat;
    M10_M10_Scientist_SetIdleState_Frame M10_M10_Scientist_SetIdleState;
} M10_M10_Scientist_EnterCarWithSuitcaseState_run_Children;

f32 M10_M10_Scientist_EnterCarWithSuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_EnterCarWithSuitcaseState_run_Frame *frame;
    volatile M10_M10_Scientist_EnterCarWithSuitcaseState_run_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    f32 result;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_EnterCarWithSuitcaseState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Scientist_EnterCarWithSuitcaseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Scientist_EnterCarWithSuitcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Scientist_EnterCarWithSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Human_AttachItemToLeftHand_Frame *args = (volatile Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = pScriptVariables->activeSuitcase;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 2:
        vframe->callResult = (frame->callResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        alien = SF.GetAlienScriptState(pScriptVariables->levelControlScript);
        result = SC_TERMINATE;
        if (alien == NULL) {
            return result;
        }
        {
            volatile Alllevels_Human_EnterCarSeat_Frame *args = (volatile Alllevels_Human_EnterCarSeat_Frame *)pFrame->m_pNextVariables;
            args->vehicle = ((M10_M10_Levelcontrol_Variables *)alien->m_pScriptVariables)->secondCar;
            args->seatIndex = (sptr)(const STATECONTROLLER *)3;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_EnterCarSeat_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile M10_M10_Scientist_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Scientist_RideInCarState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Scientist_SetIdleState_fc);
        return SC_CONTINUE;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        result = 0.0f;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return result;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Scientist_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Scientist_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Scientist_RandomIntInRange_Frame *)pFrame;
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

f32 M10_M10_Scientist_IsCarryingSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_IsCarryingSuitcase_Frame *frame;
    volatile M10_M10_Scientist_IsCarryingSuitcase_Frame *vframe;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_IsCarryingSuitcase_Frame *)pFrame;
    vframe = (volatile M10_M10_Scientist_IsCarryingSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->owner = ScriptImports.Item__Getowner(pScriptVariables->activeSuitcase);
        vframe->ownerIsSelf = vframe->owner == pSS->m_rThis;
        frame->result = *(volatile u8 *)&frame->carryFlags & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Scientist_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Scientist_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Scientist_IsObjectInsideBox_Frame *)pFrame;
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

f32 M10_M10_Scientist_GetBombFromSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_GetBombFromSuitcase_Frame *frame;
    const volatile M10_M10_Scientist_GetBombFromSuitcase_Frame *vframe;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_GetBombFromSuitcase_Frame *)pFrame;
    vframe = (const volatile M10_M10_Scientist_GetBombFromSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->itemincontainer = ScriptImports.Item__Getitemincontainer(pScriptVariables->activeSuitcase, "Equip_Bomb_01");
        *(s8 *)&frame->itemincontainer2 = (s8)vframe->itemincontainer;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToPositionAndFace_Frame Alllevels_Basefunc_WalkToPositionAndFace;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M10_M10_Scientist_PickUpSuitcase_Children;

f32 M10_M10_Scientist_PickUpSuitcase(ScriptState *pSS) {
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
        ChildFrameSize = sizeof(M10_M10_Scientist_PickUpSuitcase_Children),
        CleanupIndex = 6 };
    LocalVarEntry *pFrame;
    PickUpFrame *pPickUp;
    volatile PickUpFrame *pLivePickUp;
    const M10_M10_Scientist_Variables *pScriptVariables;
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
        pLivePickUp->item = pScriptVariables->activeSuitcase;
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
        pTakeItem->item = pScriptVariables->activeSuitcase;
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

f32 M10_M10_Scientist_SpeakTrespassWarning(ScriptState *pSS) {
    enum { RejectionLines = 5 };
    LocalVarEntry *pFrame;
    M10_M10_Scientist_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch (variables->rejection) {
        case 0:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/ScientistRejectsAllComers/M10_SRAC_01Scientist");
            break;
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/ScientistRejectsAllComers/M10_SRAC_02Scientist");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/ScientistRejectsAllComers/M10_SRAC_03Scientist");
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/ScientistRejectsAllComers/M10_SRAC_04Scientist");
            break;
        case 4:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/ScientistRejectsAllComers/M10_SRAC_05Scientist");
            break;
        }
        variables->rejection++;
        if (variables->rejection >= RejectionLines) {
            variables->rejection = 0;
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M10_M10_Scientist_PutDownSuitcase_Children;

f32 M10_M10_Scientist_PutDownSuitcase(ScriptState *pSS) {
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
        ChildFrameSize = sizeof(M10_M10_Scientist_PutDownSuitcase_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    const M10_M10_Scientist_Variables *variables;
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
        args->item = variables->activeSuitcase;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3: {
        volatile ScriptAnimationSegmentFrame *playback;
        live->putDown = ((const PutDownArguments *)pFrame->m_pNextVariables)->putDown;
        live->item = variables->activeSuitcase;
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

f32 M10_M10_Scientist_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Scientist_root_enter_fc);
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

void M10_M10_Scientist_StaticImports(ScriptState *pSS) {
}

void M10_M10_Scientist_Initialize(void) {
}

f32 M10_M10_Scientist_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Scientist_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Scientist_SetIdleState_Frame *)pFrame;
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
        *(sptr *)&pScriptVariables->idleState = (sptr)vframe->state;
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

void M10_M10_Scientist_RideInCarState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Scientist_RideInCarState_on_evm10_showeventcam(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame *callFrame;
    ScriptState *alien;
    M10_M10_Scientist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_StartEventCameraWithPosition_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    alien = SF.GetAlienScriptState(pScriptVariables->levelControlScript);
    if (alien == NULL) {
        SF.Sleep(-2.0f);
    } else {
        {
            volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)callFrame;
            vargs->subject = ((M10_M10_Levelcontrol_Variables *)alien->m_pScriptVariables)->secondCar;
            vargs->lookAt = pScriptVariables->lookAt;
            vargs->priority = 0x2A;
            vargs->duration = 9.0f;
            vargs->position = eEventCameraPosition_Bottom;
        }
        __ob_rt_call_any(pSS, &callFrame->header, 3, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
        ScriptImports.Hm3Gui__Displaypipinfo("M10/Info/ScientistArrives");
        SF.Free(callFrame);
    }
}

void M10_M10_Scientist_RideInCarState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M10_M10_Scientist_RideInCarState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Human_ExitCar_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(Alllevels_Human_ExitCar_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->returnState = &M10_M10_Scientist_ArrivedAsPassengerState;
    __ob_rt_call(pSS, &callFrame->header, 4, &Alllevels_Human_ExitCar_fc);
    SF.Free(callFrame);
}

void M10_M10_Scientist_RideInCarState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M10_M10_Scientist_RideInCarState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        M10_M10_Scientist_RideInCarState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_evm10_showeventcam:
        M10_M10_Scientist_RideInCarState_on_evm10_showeventcam(pSS, msg, pData);
        return;
    case MSG_m10_getoutofcar:
        M10_M10_Scientist_RideInCarState_on_m10_getoutofcar(pSS, msg, pData);
        return;
    case MSG_scriptlnkubanimend:
        M10_M10_Scientist_RideInCarState_on_scriptlnkubanimend(pSS, msg, pData);
        return;
    }
    M10_M10_Scientist_RideInCarState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M10_M10_Scientist_RideInCarState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return SC_SUSPEND;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Scientist_ArrivedAsPassengerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->scientistFlags & 2)) {
            SF.SendCommand(pScriptVariables->passengerArrivalTarget, MSG_m10_passengerarrived, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            pScriptVariables->passengerArrivalSent = 1;
        }
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Scientist_ArrivedAsPassengerState_on_starttomove(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Scientist_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Scientist_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->state = &M10_M10_Scientist_ReleaseSecondBodyguardState;
    __ob_rt_call(pSS, &callFrame->header, 5, &M10_M10_Scientist_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Scientist_ArrivedAsPassengerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_starttomove:
        M10_M10_Scientist_ArrivedAsPassengerState_on_starttomove(pSS, msg, pData);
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

f32 M10_M10_Scientist_ArrivedAsPassengerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_ArrivedAsPassengerState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    u32 self;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_ArrivedAsPassengerState_run_Frame *)pFrame;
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
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->arrivalWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        self = pSS->m_rThis;
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        pScriptVariables->pathNotifyDist = -30.0f;
        SF.SendCommand(self, MSG_activate, NULL, self);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return SC_SUSPEND;
        return 0.0f;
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

void M10_M10_Scientist_WaitForSuitcaseCheckState_on_m10_checksuitcase(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Scientist_SetIdleState_Frame *callFrame;
    M10_M10_Scientist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Scientist_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->suitcase = pScriptVariables->realSuitcase;
    callFrame->state = &M10_M10_Scientist_InspectSuitcaseState;
    __ob_rt_call(pSS, &callFrame->header, 7, &M10_M10_Scientist_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Scientist_WaitForSuitcaseCheckState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_checksuitcase:
        M10_M10_Scientist_WaitForSuitcaseCheckState_on_m10_checksuitcase(pSS, msg, pData);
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

f32 M10_M10_Scientist_WaitForSuitcaseCheckState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Scientist_WaitForSuitcaseCheckState_run_Frame *frame;
    LocalVarEntry *child;
    s32 waypointTarget;
    M10_M10_Scientist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Scientist_WaitForSuitcaseCheckState_run_Frame *)pFrame;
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
    case 1:
        waypointTarget = pScriptVariables->target3;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->firstBodyguard, MSG_m10_stopfollow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 10.0f;
    case 4:
        waypointTarget = pScriptVariables->suitcaseCheckWaypoint;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        *(volatile ScriptArgumentWord *)&frame->moveResult2 = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        return 5.0f;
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

void M10_M10_Scientist_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Scientist_UnpackStaticResources(ScriptState *pSS) {
}
