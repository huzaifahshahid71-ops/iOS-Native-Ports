#include "openblood/decompiled.h"
#include "M06_M06_Levelcontrol.h"
#include "M06_M06_Armedwalkie.h"
#include "payloads.h"
#include "Alllevels/Armed.h"

#define M06_M06_RAYMOND_VARIABLES \
    M06_M06_ARMEDWALKIE_VARIABLES \
    union { \
        s32 raymondFlags; \
        struct { \
            u8 meeting : 1; \
            u8 insideArea : 1; \
            u8 flag2B8_2 : 1; \
            u8 waiting : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 teaseLine; \
    s32 startChoice; \
    f32 waitTime; \
    REF partner2; \
    REF firstRoute; \
    REF firstPath; \
    REF postUsePoint; \
    s32 startSpeeds[3]; \
    s32 startSpeed; \
    REF importedRef2E8; \
    REF rifle; \
    REF secondProp; \
    REF secondPropSpot; \
    REF secondPropSpots[3]; \
    REF firstPropSpot; \
    REF firstPropSpots[3]; \
    REF secondRoute; \
    REF secondPath; \
    REF thirdRoute; \
    REF thirdPath; \
    REF startSpot; \
    REF startSpots[3];

typedef struct {
    M06_M06_RAYMOND_VARIABLES
} M06_M06_Raymond_Variables;
typedef char check_m06_m06_raymond_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_Variables) == 0x334) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M06_M06_Raymond_AdjustFinalPerceptionLevel_Frame;
typedef char check_m06_m06_raymond_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M06_M06_Raymond_AdjustSoundPerceptionLevel_Frame;
typedef char check_m06_m06_raymond_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_GETAIMDELAY_ARGUMENTS
    f32 inheritedDelay;
} M06_M06_Raymond_GetAimDelay_Frame;
typedef char check_m06_m06_raymond_getaimdelay_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_GetAimDelay_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[3];
    f32 roll;
    u8 unknown1C[24];
    REF startSpot;
    REF self;
    REF firstProp;
    REF secondProp;
} M06_M06_Raymond_root_enter_Frame;
typedef char check_m06_m06_raymond_root_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_root_enter_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[12];
} M06_M06_Raymond_FollowRoutesState_run_Frame;
typedef char check_m06_m06_raymond_followroutesstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_FollowRoutesState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M06_M06_Raymond_WalkToPostState_run_Frame;
typedef char check_m06_m06_raymond_walktopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_WalkToPostState_run_Frame) == 0x18) ? 1 : -1];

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
    REF levelControl;
} M06_M06_Raymond_ShootTargetState_enter_Frame;
typedef char check_m06_m06_raymond_shoottargetstate_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_ShootTargetState_enter_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 shot1Res : 1;
            u8 shot2Res : 1;
            u8 turnRes : 1;
            u8 pickupRes : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 walkieRes;
    s32 dist;
    REF weaponTemplate;
    u8 unknown24[8];
    REF targetCheck;
    REF snipeRef;
} M06_M06_Raymond_ShootTargetState_run_Frame;
typedef char check_m06_m06_raymond_shoottargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_ShootTargetState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M06_M06_Raymond_WarnPerceivedHitmanState_run_Frame;
typedef char check_m06_m06_raymond_warnperceivedhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_WarnPerceivedHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M06_M06_Raymond_HolsterAndRunAwayState_run_Frame;
typedef char check_m06_m06_raymond_holsterandrunawaystate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_HolsterAndRunAwayState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[12];
} M06_M06_Raymond_TeaseFemaleAssassinState_run_Frame;
typedef char check_m06_m06_raymond_teasefemaleassassinstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Raymond_TeaseFemaleAssassinState_run_Frame) == 0x20) ? 1 : -1];

extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnToFaceObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_CopyActorToReference_fc;
extern const STATECONTROLLER Alllevels_Human_UnconsciousState;
extern const STATECONTROLLER Alllevels_Human_ZombieState;
extern const STATECONTROLLER Alllevels_Human_RagdollWaitState;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSoundPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_root_enter_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_IsPointInRoom_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_EnterIdle_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_PlayWalkieSpeech_fc;
extern const SCRIPTCREATOR __ob_script_M06_M06_Armedwalkie;
extern const STATECONTROLLER M06_M06_Armedwalkie_root;
extern const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsMoneyDelivered_fc;
void M06_M06_Armedwalkie_Imports(ScriptState *pSS);
extern u32 Alllevels_Perceptionconverter_savedDifficultyLevel;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M06_M06_Raymond_FollowRoutesState_run_fc;
const STATECONTROLLER M06_M06_Raymond_FollowRoutesState;
const FUNCTIONCONTROLLER M06_M06_Raymond_LeaveAreaAndEnterIdle_fc;
const FUNCTIONCONTROLLER M06_M06_Raymond_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Raymond_GetAimDelay_fc;
const FUNCTIONCONTROLLER M06_M06_Raymond_WalkToPostState_run_fc;
const STATECONTROLLER M06_M06_Raymond_WalkToPostState;
const FUNCTIONCONTROLLER M06_M06_Raymond_ShootTargetState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Raymond_ShootTargetState_destroy_fc;
const FUNCTIONCONTROLLER M06_M06_Raymond_ShootTargetState_run_fc;
const STATECONTROLLER M06_M06_Raymond_ShootTargetState;
const FUNCTIONCONTROLLER M06_M06_Raymond_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M06_M06_Raymond_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M06_M06_Raymond_root_run_fc;
const FUNCTIONCONTROLLER M06_M06_Raymond_WarnPerceivedHitmanState_run_fc;
const STATECONTROLLER M06_M06_Raymond_WarnPerceivedHitmanState;
const FUNCTIONCONTROLLER M06_M06_Raymond_HolsterAndRunAwayState_run_fc;
const STATECONTROLLER M06_M06_Raymond_HolsterAndRunAwayState;
const STATECONTROLLER M06_M06_Raymond_root;
const FUNCTIONCONTROLLER M06_M06_Raymond_TeaseFemaleAssassinState_run_fc;
const STATECONTROLLER M06_M06_Raymond_TeaseFemaleAssassinState;
f32 M06_M06_Raymond_FollowRoutesState_run(ScriptState *pSS);
f32 M06_M06_Raymond_LeaveAreaAndEnterIdle(ScriptState *pSS);
f32 M06_M06_Raymond_root_enter(ScriptState *pSS);
f32 M06_M06_Raymond_GetAimDelay(ScriptState *pSS);
f32 M06_M06_Raymond_WalkToPostState_run(ScriptState *pSS);
void M06_M06_Raymond_Imports(ScriptState *pSS);
f32 M06_M06_Raymond_ShootTargetState_enter(ScriptState *pSS);
f32 M06_M06_Raymond_ShootTargetState_destroy(ScriptState *pSS);
f32 M06_M06_Raymond_ShootTargetState_run(ScriptState *pSS);
void M06_M06_Raymond_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Raymond_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Raymond_on_m06_moneydelivered(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Raymond_on_m06_politicianat(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Raymond_on_m06_tease(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Raymond_AdjustSoundPerceptionLevel(ScriptState *pSS);
f32 M06_M06_Raymond_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M06_M06_Raymond_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Raymond_root_run(ScriptState *pSS);
f32 M06_M06_Raymond_WarnPerceivedHitmanState_run(ScriptState *pSS);
f32 M06_M06_Raymond_HolsterAndRunAwayState_run(ScriptState *pSS);
void M06_M06_Raymond_StaticImports(ScriptState *pSS);
void M06_M06_Raymond_Initialize(void);
f32 M06_M06_Raymond_TeaseFemaleAssassinState_run(ScriptState *pSS);
void M06_M06_Raymond_UnpackResources(ScriptState *pSS);
void M06_M06_Raymond_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Raymond_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M06_M06_Armedwalkie_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M06_M06_Raymond_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M06_M06_Raymond_AdjustFinalPerceptionLevel_fc,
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
    &M06_M06_Raymond_GetAimDelay_fc,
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
    &M06_M06_Armedwalkie_IsPointInRoom_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M06_M06_Raymond_virtual_states[] = {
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
    &M06_M06_Raymond_HolsterAndRunAwayState,
    &M06_M06_Raymond_WalkToPostState,
    &M06_M06_Raymond_TeaseFemaleAssassinState,
};
const FUNCTIONCONTROLLER M06_M06_Raymond_FollowRoutesState_run_fc = { M06_M06_Raymond_FollowRoutesState_run, sizeof(M06_M06_Raymond_FollowRoutesState_run_Frame), SC_LOCALS_SIZE(M06_M06_Raymond_FollowRoutesState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_LeaveAreaAndEnterIdle_fc = { M06_M06_Raymond_LeaveAreaAndEnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_root_enter_fc = { M06_M06_Raymond_root_enter, sizeof(M06_M06_Raymond_root_enter_Frame), SC_LOCALS_SIZE(M06_M06_Raymond_root_enter_Frame, resultFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_GetAimDelay_fc = { M06_M06_Raymond_GetAimDelay, sizeof(M06_M06_Raymond_GetAimDelay_Frame), SC_LOCALS_SIZE(M06_M06_Raymond_GetAimDelay_Frame, inheritedDelay), 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_WalkToPostState_run_fc = { M06_M06_Raymond_WalkToPostState_run, sizeof(M06_M06_Raymond_WalkToPostState_run_Frame), SC_LOCALS_SIZE(M06_M06_Raymond_WalkToPostState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_ShootTargetState_enter_fc = { M06_M06_Raymond_ShootTargetState_enter, sizeof(M06_M06_Raymond_ShootTargetState_enter_Frame), SC_LOCALS_SIZE(M06_M06_Raymond_ShootTargetState_enter_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_ShootTargetState_destroy_fc = { M06_M06_Raymond_ShootTargetState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_ShootTargetState_run_fc = { M06_M06_Raymond_ShootTargetState_run, sizeof(M06_M06_Raymond_ShootTargetState_run_Frame), SC_LOCALS_SIZE(M06_M06_Raymond_ShootTargetState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_AdjustSoundPerceptionLevel_fc = { M06_M06_Raymond_AdjustSoundPerceptionLevel, sizeof(M06_M06_Raymond_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_AdjustFinalPerceptionLevel_fc = { M06_M06_Raymond_AdjustFinalPerceptionLevel, sizeof(M06_M06_Raymond_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_root_run_fc = { M06_M06_Raymond_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_WarnPerceivedHitmanState_run_fc = { M06_M06_Raymond_WarnPerceivedHitmanState_run, sizeof(M06_M06_Raymond_WarnPerceivedHitmanState_run_Frame), SC_LOCALS_SIZE(M06_M06_Raymond_WarnPerceivedHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_HolsterAndRunAwayState_run_fc = { M06_M06_Raymond_HolsterAndRunAwayState_run, sizeof(M06_M06_Raymond_HolsterAndRunAwayState_run_Frame), SC_LOCALS_SIZE(M06_M06_Raymond_HolsterAndRunAwayState_run_Frame, runResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Raymond_TeaseFemaleAssassinState_run_fc = { M06_M06_Raymond_TeaseFemaleAssassinState_run, sizeof(M06_M06_Raymond_TeaseFemaleAssassinState_run_Frame), SC_LOCALS_SIZE(M06_M06_Raymond_TeaseFemaleAssassinState_run_Frame, unknown14), 0 };
const STATECONTROLLER M06_M06_Raymond_root = { &M06_M06_Raymond_root_run_fc, &M06_M06_Raymond_root_enter_fc, 0, 0, M06_M06_Raymond_functions, 1, 7, &M06_M06_Armedwalkie_root, 0 };
const STATECONTROLLER M06_M06_Raymond_FollowRoutesState = { &M06_M06_Raymond_FollowRoutesState_run_fc, 0, 0, 0, M06_M06_Raymond_functions, 2, 7, &M06_M06_Raymond_root, 0 };
const STATECONTROLLER M06_M06_Raymond_WalkToPostState = { &M06_M06_Raymond_WalkToPostState_run_fc, 0, 0, 0, M06_M06_Raymond_functions, 2, 7, &M06_M06_Raymond_root, 0 };
const STATECONTROLLER M06_M06_Raymond_ShootTargetState = { &M06_M06_Raymond_ShootTargetState_run_fc, &M06_M06_Raymond_ShootTargetState_enter_fc, &M06_M06_Raymond_ShootTargetState_destroy_fc, 0, M06_M06_Raymond_functions, 2, 7, &M06_M06_Raymond_root, 0 };
const STATECONTROLLER M06_M06_Raymond_WarnPerceivedHitmanState = { &M06_M06_Raymond_WarnPerceivedHitmanState_run_fc, 0, 0, 0, M06_M06_Raymond_functions, 2, 7, &M06_M06_Raymond_root, 0 };
const STATECONTROLLER M06_M06_Raymond_HolsterAndRunAwayState = { &M06_M06_Raymond_HolsterAndRunAwayState_run_fc, 0, 0, 0, M06_M06_Raymond_functions, 2, 7, &M06_M06_Raymond_root, 0 };
const STATECONTROLLER M06_M06_Raymond_TeaseFemaleAssassinState = { &M06_M06_Raymond_TeaseFemaleAssassinState_run_fc, 0, 0, 0, M06_M06_Raymond_functions, 2, 7, &M06_M06_Raymond_root, 0 };
static const SCRIPTIMPORT M06_M06_Raymond_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M06_M06_Raymond_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Raymond = {
    "M06_M06_Raymond",
    sizeof(M06_M06_Raymond_Variables),
    sizeof(Alllevels_Armed_StateVariables),
    &M06_M06_Raymond_root,
    &__ob_script_M06_M06_Armedwalkie,
    M06_M06_Raymond_virtual_states,
    M06_M06_Raymond_ProcessMessage,
    M06_M06_Raymond_Initialize,
    M06_M06_Raymond_statics,
    M06_M06_Raymond_Imports,
    M06_M06_Raymond_StaticImports,
    M06_M06_Raymond_UnpackResources,
    M06_M06_Raymond_UnpackStaticResources,
    M06_M06_Raymond_properties
};

typedef union {
    Alllevels_Basefunc_SetPathFollowerWaypointList_Frame Alllevels_Basefunc_SetPathFollowerWaypointList;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Raymond_FollowRoutesState_run_Children;

f32 M06_M06_Raymond_FollowRoutesState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord lineResult[3];
    } InPlaceFrame;
    typedef char check_in_place_frame_layout[(sizeof(void *) != 4 || sizeof(InPlaceFrame) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
    } OnelinerResult;
    enum { ChildFrameSize = sizeof(M06_M06_Raymond_FollowRoutesState_run_Children) };
    LocalVarEntry *pFrame;
    volatile InPlaceFrame *frame;
    M06_M06_Raymond_Variables *variables;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *arguments;
    const STATECONTROLLER *nextState;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile InPlaceFrame *)pFrame;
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
        switch (variables->startChoice) {
        case 1:
            ((volatile Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame->m_pNextVariables)->waypoints = variables->firstRoute;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
            return SC_CONTINUE;
        case 3:
            ((volatile Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame->m_pNextVariables)->waypoints = variables->thirdRoute;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
            return SC_CONTINUE;
        case 2:
            ((volatile Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame->m_pNextVariables)->waypoints = variables->secondRoute;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
            return SC_CONTINUE;
        }
changeState:
        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        nextState = variables->idleState;
        if (nextState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 2:
        arguments = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
        arguments->speech = "/M06/Oneliners/MaleAssassinIsInPlace/M06_MAIIP_01AssassinMale";
        ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->wait = 1;
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 3:
        frame->lineResult[0] = ((const OnelinerResult *)pFrame->m_pNextVariables)->result;
        goto changeState;
    case 4:
        arguments = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
        arguments->speech = "/M06/Oneliners/MaleAssassinIsInPlace/M06_MAIIP_03AssassinMale";
        ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->wait = 1;
        __ob_rt_call(pSS, pFrame, 5, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 5:
        frame->lineResult[1] = ((const OnelinerResult *)pFrame->m_pNextVariables)->result;
        goto changeState;
    case 6:
        arguments = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
        arguments->speech = "/M06/Oneliners/MaleAssassinIsInPlace/M06_MAIIP_02AssassinMale";
        ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->wait = 1;
        __ob_rt_call(pSS, pFrame, 7, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 7:
        frame->lineResult[2] = ((const OnelinerResult *)pFrame->m_pNextVariables)->result;
        goto changeState;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M06_M06_Raymond_LeaveAreaAndEnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;
    M06_M06_Raymond_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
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
        pScriptVariables->insideArea = 0;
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

typedef union {
    Alllevels_Basefunc_SetPathFollowerWaypointList_Frame Alllevels_Basefunc_SetPathFollowerWaypointList;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    M06_M06_Armedwalkie_root_enter_Frame M06_M06_Armedwalkie_root_enter;
} M06_M06_Raymond_root_enter_Children;

f32 M06_M06_Raymond_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        volatile f32 roll;
        v3 direction;
        v3 position;
        volatile REF startSpot;
        volatile REF self;
        volatile REF firstProp;
        volatile REF secondProp;
    } StartFrame;
    typedef char check_start_frame_layout[(sizeof(void *) != 4 || sizeof(StartFrame) == 0x44) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 result;
        REF actor;
        s32 animation;
    } ArmArguments;
    enum { ChildFrameSize = sizeof(M06_M06_Raymond_root_enter_Children),
        FirstStart = 0,
        SecondStart = 1,
        ThirdStart = 2,
        Armed = 1,
        ChildSucceeded = 1 };
    LocalVarEntry *pFrame;
    StartFrame *frame;
    volatile StartFrame *vframe;
    M06_M06_Raymond_Variables *variables;
    LocalVarEntry *allocated;
    s32 startChoice;
    s32 arrivalMessage;

    pFrame = __ob_rt_frame(pSS);
    frame = (StartFrame *)pFrame;
    vframe = (volatile StartFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Armedwalkie_root_enter_fc);
        return SC_CONTINUE;
    case 2: {
        Alllevels_Human_AttachItemToLeftHand_Frame *arguments;
        variables->waitTime = 0.0f;
        variables->insideArea = 0;
        variables->flag2B8_2 = 0;
        variables->waiting = 1;
        variables->meeting = 0;
        arguments = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        arguments->actor = pSS->m_rThis;
        arguments->item = variables->walkieItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframe->resultFlags = (frame->resultFlags & ~Armed) |
            (((const volatile ArmArguments *)pFrame->m_pNextVariables)->result & ChildSucceeded);
        frame->roll = ScriptImports.Engine__Random();
        if (frame->roll < 0.66f) {
            if (frame->roll < 0.33f) {
                variables->firstPropSpot = variables->firstPropSpots[0];
                variables->secondPropSpot = variables->secondPropSpots[0];
                variables->startSpot = variables->startSpots[0];
                variables->startSpeed = variables->startSpeeds[0];
                ((Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame->m_pNextVariables)->waypoints = variables->firstPath;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
                return SC_CONTINUE;
            }
            variables->firstPropSpot = variables->firstPropSpots[1];
            variables->secondPropSpot = variables->secondPropSpots[1];
            variables->startSpot = variables->startSpots[1];
            variables->startSpeed = variables->startSpeeds[1];
            ((Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame->m_pNextVariables)->waypoints = variables->secondPath;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
            return SC_CONTINUE;
        }
        variables->firstPropSpot = variables->firstPropSpots[2];
        variables->secondPropSpot = variables->secondPropSpots[2];
        variables->startSpot = variables->startSpots[2];
        variables->startSpeed = variables->startSpeeds[2];
        ((Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame->m_pNextVariables)->waypoints = variables->thirdPath;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
        return SC_CONTINUE;
    case 4:
        startChoice = 1;
placeRaymond:
        variables->startChoice = startChoice;
        frame->firstProp = variables->rifle;
        frame->secondProp = variables->secondProp;
        ScriptImports.Zgeom__Copyobjectposdir(frame->firstProp, variables->firstPropSpot);
        ScriptImports.Zgeom__Copyobjectposdir(frame->secondProp, variables->secondPropSpot);
        frame->startSpot = variables->startSpot;
        ScriptImports.Zgeom__Getposdir(frame->startSpot, &frame->position, &frame->direction);
        ScriptImports.Pathfinder__Teleportboid(pSS->m_rThis, &frame->position);
        ScriptImports.Zactor__Copytoref(pSS->m_rThis, variables->startSpot);
        variables->ignoreNotoriety = 1;
        arrivalMessage = variables->startChoice;
        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        variables->turnTowardSource = &M06_M06_Raymond_WarnPerceivedHitmanState;
        SF.SendScriptCommand(variables->partner2, MSG_m06_raymondat, &arrivalMessage, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7: {
        struct {
            s32 startChoice;
            REF raymond;
        } positionMessage = { variables->startChoice, pSS->m_rThis };
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m06_raymondpos, &positionMessage, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    }
    case 8:
        if (Alllevels_Perceptionconverter_savedDifficultyLevel != 0) {
            frame->self = pSS->m_rThis;
            ScriptImports.Zhm3Actor__Removefrommap(frame->self);
        }
        break;
    case 5:
        startChoice = 2;
        goto placeRaymond;
    case 6:
        startChoice = 3;
        goto placeRaymond;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Raymond_GetAimDelay(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 delay;
        f32 inheritedDelay;
    } DelayFrame;
    enum { ChildFrameSize = sizeof(Alllevels_Human_GetAimDelay_Frame) };
    LocalVarEntry *pFrame;
    M06_M06_Raymond_GetAimDelay_Frame *frame;
    const M06_M06_Raymond_Variables *variables;
    LocalVarEntry *allocated;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Raymond_GetAimDelay_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        if (variables->meeting) {
            frame->precision = 0.0f;
            break;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_GetAimDelay_fc);
        return SC_CONTINUE;
    case 2:
        frame->inheritedDelay = ((Alllevels_Human_GetAimDelay_Frame *)pFrame->m_pNextVariables)->precision;
        frame->precision = ((volatile DelayFrame *)pFrame)->inheritedDelay;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Raymond_WalkToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Raymond_WalkToPostState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *next;
    LocalVarEntry *child;
    M06_M06_Raymond_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Raymond_WalkToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->waypoint = SC_ARGUMENT_WORD(pScriptVariables->postUsePoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->callFlags = *(volatile u8 *)&next->callFlags | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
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

void M06_M06_Raymond_Imports(ScriptState *pSS) {
    M06_M06_Raymond_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M06_M06_Armedwalkie_Imports(pSS);
    SF.Input(&pScriptVariables->startSpots, 4);
    SF.Input(&pScriptVariables->startSpots[1], sizeof(pScriptVariables->startSpots[1]));
    SF.Input(&pScriptVariables->startSpots[2], sizeof(pScriptVariables->startSpots[2]));
    SF.Input(&pScriptVariables->importedRef2E8, sizeof(pScriptVariables->importedRef2E8));
    SF.Input(&pScriptVariables->rifle, sizeof(pScriptVariables->rifle));
    SF.Input(&pScriptVariables->firstPropSpots, 4);
    SF.Input(&pScriptVariables->firstPropSpots[1], sizeof(pScriptVariables->firstPropSpots[1]));
    SF.Input(&pScriptVariables->firstPropSpots[2], sizeof(pScriptVariables->firstPropSpots[2]));
    SF.Input(&pScriptVariables->secondProp, sizeof(pScriptVariables->secondProp));
    SF.Input(&pScriptVariables->secondPropSpots, 4);
    SF.Input(&pScriptVariables->secondPropSpots[1], sizeof(pScriptVariables->secondPropSpots[1]));
    SF.Input(&pScriptVariables->secondPropSpots[2], sizeof(pScriptVariables->secondPropSpots[2]));
    SF.Input(&pScriptVariables->startSpeeds, 4);
    SF.Input(&pScriptVariables->startSpeeds[1], sizeof(pScriptVariables->startSpeeds[1]));
    SF.Input(&pScriptVariables->startSpeeds[2], sizeof(pScriptVariables->startSpeeds[2]));
    SF.Input(&pScriptVariables->postUsePoint, sizeof(pScriptVariables->postUsePoint));
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
    SF.Input(&pScriptVariables->firstRoute, sizeof(pScriptVariables->firstRoute));
    SF.Input(&pScriptVariables->firstPath, sizeof(pScriptVariables->firstPath));
    SF.Input(&pScriptVariables->secondRoute, sizeof(pScriptVariables->secondRoute));
    SF.Input(&pScriptVariables->secondPath, sizeof(pScriptVariables->secondPath));
    SF.Input(&pScriptVariables->thirdRoute, sizeof(pScriptVariables->thirdRoute));
    SF.Input(&pScriptVariables->thirdPath, sizeof(pScriptVariables->thirdPath));
}

typedef union {
    M06_M06_Levelcontrol_IsMoneyDelivered_Frame M06_M06_Levelcontrol_IsMoneyDelivered;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Raymond_ShootTargetState_enter_Children;

f32 M06_M06_Raymond_ShootTargetState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile u8 answered : 1;
        u8 : 7;
        REF levelControl;
    } MeetingEntryFrame;
    enum { ChildFrameSize = sizeof(M06_M06_Raymond_ShootTargetState_enter_Children) };
    LocalVarEntry *pFrame;
    MeetingEntryFrame *entry;
    M06_M06_Raymond_Variables *variables;
    LocalVarEntry *allocated;

    pFrame = __ob_rt_frame(pSS);
    volatile MeetingEntryFrame *vframe = (volatile MeetingEntryFrame *)pFrame;
    entry = (MeetingEntryFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        variables->waiting = 0;
        variables->meeting = 1;
        entry->levelControl = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m06.m06_levelcontrol");
        return __ob_rt_alien_call(pSS, vframe->levelControl, pFrame, 2, &M06_M06_Levelcontrol_IsMoneyDelivered_fc);
    case 2:
        entry->answered = ((M06_M06_Levelcontrol_IsMoneyDelivered_Frame *)pFrame->m_pNextVariables)->result;
        if (!vframe->answered) {
            variables->idleState = &Alllevels_Basefunc_FollowPathState;
            if (variables->idleState != NULL) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        } else {
            variables->idleState = &M06_M06_Raymond_WalkToPostState;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Raymond_ShootTargetState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Raymond_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->meeting = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_LoadWeaponSettings_Frame Alllevels_Human_LoadWeaponSettings;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Raymond_ShootTargetState_run_Children;

f32 M06_M06_Raymond_ShootTargetState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct ActorHandle *ActorRef;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 shot1Res : 1;
        u8 shot2Res : 1;
        u8 turnRes : 1;
        u8 pickupRes : 1;
        u8 : 4;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[SC_MEMBER_OFFSET(M06_M06_Raymond_ShootTargetState_run_Frame, walkieRes) - (SC_MEMBER_OFFSET(M06_M06_Raymond_ShootTargetState_run_Frame, frameFlags) + 1)];
        s32 walkieRes;
        s32 dist;
        REF weaponTemplate;
        MoveResult approachRes;
        MoveResult snipePosRes;
        REF targetCheck;
        REF snipeRef;
    } RaymondFrame;
    typedef char check_raymond_frame[(sizeof(void *) != 4 ||
                                         (SC_MEMBER_OFFSET(RaymondFrame, walkieRes) == 0x18 &&
                                             SC_MEMBER_OFFSET(RaymondFrame, dist) == 0x1C &&
                                             SC_MEMBER_OFFSET(RaymondFrame, weaponTemplate) == 0x20 &&
                                             SC_MEMBER_OFFSET(RaymondFrame, approachRes) == 0x24 &&
                                             SC_MEMBER_OFFSET(RaymondFrame, snipePosRes) == 0x28 &&
                                             SC_MEMBER_OFFSET(RaymondFrame, targetCheck) == 0x2C &&
                                             SC_MEMBER_OFFSET(RaymondFrame, snipeRef) == 0x30))
            ? 1
            : -1];
    typedef union {
        s32 word;
        struct {
            u32 pad0 : 28;
            u32 hasWeapon : 1;
            u32 pad29 : 3;
        } bits;
    } ActorFlagWord;
    typedef struct {
        s32 baseFlags;
        u8 pad4[SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, actorFlags) - SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, lastVisualFlags)];
        ActorFlagWord actorFlags;
        u8 pad180[SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, walkieItem) - SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, seatIndex)];
        REF walkieItem;
        u8 pad2A8[SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, importedRef2E8) - SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, talkClip)];
        SC_POINTER_TYPED_WORD(ActorRef) victim;
        REF rifle;
        u8 pad2F0[SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, firstPropSpot) - SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, secondProp)];
        REF sniperArea;
        u8 pad308[SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, startSpot) - SC_MEMBER_OFFSET(M06_M06_Raymond_Variables, firstPropSpots)];
        REF snipeSpot;
    } RaymondVars;
    typedef char check_raymond_vars[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(RaymondVars, actorFlags) == 0x17C &&
                                            SC_MEMBER_OFFSET(RaymondVars, walkieItem) == 0x2A4 &&
                                            SC_MEMBER_OFFSET(RaymondVars, victim) == 0x2E8 &&
                                            SC_MEMBER_OFFSET(RaymondVars, rifle) == 0x2EC &&
                                            SC_MEMBER_OFFSET(RaymondVars, sniperArea) == 0x304 &&
                                            SC_MEMBER_OFFSET(RaymondVars, snipeSpot) == 0x324))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        s32 camType;
        f32 duration;
        REF lookAt;
        REF focus;
        s32 mode;
    } EventCamArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 4];
        u8 wait : 1;
        u8 : 7;
    } WalkieBitView;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad19[3];
        const char *speech;
    } WalkieArgs;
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
        u8 header[sizeof(LocalVarEntry) + 1];
        u8 quickTurn : 1;
        u8 : 7;
    } TurnFlagView;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 flags;
        u8 pad16[2];
        f32 tolerance;
        uptr target;
    } TurnArgs;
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
        s32 mode;
        SC_POINTER_SLOT(ActorRef) target;
    } AimArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 1];
        u8 skipAimCheck : 1;
        u8 turnToTarget : 1;
        u8 : 6;
    } FireBitView;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 flags;
        u8 pad16[2];
        s32 mode;
        uptr target;
    } FireArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 flags;
        u8 pad16[2];
        s32 mode;
        uptr target;
    } AimAtTargetOrPositionArgs;
    enum { ChildFrameSize = sizeof(M06_M06_Raymond_ShootTargetState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    volatile LocalVarEntry *vpFrame = pFrame;
    RaymondVars *variables = (RaymondVars *)pSS->m_pScriptVariables;
    RaymondFrame *frame = (RaymondFrame *)pFrame;
    volatile RaymondFrame *vframe = (volatile RaymondFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            vpFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->snipeRef = variables->sniperArea;
        frame->dist = (s32)ScriptImports.Zgeom__Getdistancetoitem(vframe->snipeRef, variables->rifle);
        if (vframe->dist >= 501) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Raymond_WalkToPostState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        ScriptImports.Hm3Gui__Displaypipinfo("/M06/Info/RaymondInPosition");
        {
            volatile EventCamArgs *args = (volatile EventCamArgs *)pFrame->m_pNextVariables;
            args->focus = (REF)(*(const ScriptReference *)&pSS->m_rThis);
            args->mode = 11;
            args->camType = 5;
            args->duration = 20.0f;
            args->lookAt = 0;
            __ob_rt_call_any(pSS, pFrame, 3, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 3: {
        WalkieArgs *args = (WalkieArgs *)pFrame->m_pNextVariables;
        args->speech = "/M06/Oneliners/MaleAssassinIsReady/M06_MAIR_01AssassinMale";
        ((WalkieBitView *)args)->wait = 1;
        __ob_rt_call(pSS, pFrame, 4, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->walkieRes = ((const WalkieArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -20.0f);
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->rifle;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 5:
        frame->approachRes = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zhm3Actor__Putiteminleftpocket(pSS->m_rThis, variables->walkieItem);
        {
            ((volatile TurnArgs *)pFrame->m_pNextVariables)->target = variables->rifle;
            ((volatile TurnFlagView *)pFrame->m_pNextVariables)->quickTurn = 0;
            ((volatile TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 6:
        vframeBits->turnRes = ((const TurnArgs *)pFrame->m_pNextVariables)->status.result;
        ((volatile PickupArgs *)pFrame->m_pNextVariables)->item = variables->rifle;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    case 7:
        vframeBits->pickupRes = ((const PickupArgs *)pFrame->m_pNextVariables)->status.result;
        ScriptImports.Zhm3Actor__Resetweapon(pSS->m_rThis);
        variables->actorFlags.bits.hasWeapon = 1;
        ScriptImports.Zhm3Actor__Setweapon(pSS->m_rThis, variables->rifle);
        frame->weaponTemplate = ScriptImports.Zhm3Actor__Getweapontemplate(pSS->m_rThis);
        if (vframe->weaponTemplate != 0) {
            {
                volatile Alllevels_Human_LoadWeaponSettings_Frame *args = (volatile Alllevels_Human_LoadWeaponSettings_Frame *)pFrame->m_pNextVariables;
                args->weaponTemplate = vframe->weaponTemplate;
                args->profile = eWeaponProfile_NoAimDelay;
            }
            ((volatile Alllevels_Human_LoadWeaponSettings_Frame *)pFrame->m_pNextVariables)->enableRadio = 1;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_LoadWeaponSettings_fc);
            return SC_CONTINUE;
        }
    case 8: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        args->target = variables->snipeSpot;
        args->followUp = NULL;
        ((volatile MoveBitView *)args)->run = 1;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile EventCamArgs *args = (volatile EventCamArgs *)pFrame->m_pNextVariables;
        vframe->snipePosRes = ((const volatile MoveTargetArgs *)args)->result;
        args->focus = pSS->m_rThis;
        args->mode = 4;
        args->camType = 6;
        args->duration = 20.0f;
        args->lookAt = 0;
        __ob_rt_call_any(pSS, pFrame, 10, &Alllevels_Basefunc_StartEventCamera_fc);
        return SC_CONTINUE;
    }
    case 10:
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, (REF)variables->victim);
        {
            volatile AimArgs *args = (volatile AimArgs *)pFrame->m_pNextVariables;
            args->target = variables->victim;
            args->mode = 0;
        }
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 11:
        pFrame->m_lFunctionIndex = 12;
        return 2.0f;
    case 12: {
        volatile EventCamArgs *args = (volatile EventCamArgs *)pFrame->m_pNextVariables;
        args->focus = (REF)variables->victim;
        args->mode = 11;
        args->camType = 7;
        args->duration = 20.0f;
        args->lookAt = 0;
        __ob_rt_call_any(pSS, pFrame, 13, &Alllevels_Basefunc_StartEventCamera_fc);
        return SC_CONTINUE;
    }
    case 13:
        pFrame->m_lFunctionIndex = 14;
        return 2.0f;
    case 14: {
        volatile FireArgs *args = (volatile FireArgs *)pFrame->m_pNextVariables;
        args->target = (uptr)variables->victim;
        args->mode = 0;
        ((volatile FireBitView *)args)->skipAimCheck = 0;
        ((volatile FireBitView *)pFrame->m_pNextVariables)->turnToTarget = 1;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    }
    case 15:
        vframeBits->shot1Res = ((const AimAtTargetOrPositionArgs *)pFrame->m_pNextVariables)->status.result;
        pFrame->m_lFunctionIndex = 16;
        return 2.0f;
    case 16:
        frame->targetCheck = (REF)variables->victim;
        if (!ScriptImports.Zactor__Isdead(vframe->targetCheck)) {
            volatile FireArgs *args = (volatile FireArgs *)pFrame->m_pNextVariables;
            args->target = (uptr)variables->victim;
            args->mode = 0;
            ((volatile FireBitView *)args)->skipAimCheck = 0;
            ((volatile FireBitView *)pFrame->m_pNextVariables)->turnToTarget = 1;
            __ob_rt_call(pSS, pFrame, 17, &Alllevels_Human_AimAtTargetOrPosition_fc);
            return SC_CONTINUE;
        case 17:
            vframeBits->shot2Res = ((const AimAtTargetOrPositionArgs *)pFrame->m_pNextVariables)->status.result;
            SF.SendScriptCommand((REF)variables->victim, MSG_m06_die, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 18)) {
                return 0.0f;
            }
        }
    case 18: {
        s32 f = variables->baseFlags;
        ((volatile RaymondVars *)variables)->baseFlags = f | 6;
        ((volatile ScriptStateChangeArguments *)vpFrame->m_pNextVariables)->target = &M06_M06_Raymond_HolsterAndRunAwayState;
    }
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

void M06_M06_Raymond_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    M06_M06_Raymond_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->startSpeed) {
        pScriptVariables->insideArea = 1;
    }
}

void M06_M06_Raymond_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    LocalVarEntry *callFrame;
    M06_M06_Raymond_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->area == pScriptVariables->startSpeed) {
        __ob_rt_call(pSS, callFrame, 4, &M06_M06_Raymond_LeaveAreaAndEnterIdle_fc);
    }
    SF.Free(callFrame);
}

void M06_M06_Raymond_on_m06_moneydelivered(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M06_M06_Raymond_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->waitTime = ScriptImports.Engine__Gettime();
    ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Raymond_FollowRoutesState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M06_M06_Raymond_on_m06_politicianat(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        s32 spot;
    } PoliticianAtMessage;
    const M06_M06_Raymond_Variables *variables = pSS->m_pScriptVariables;
    const PoliticianAtMessage *message = pData;
    LocalVarEntry *frame;

    frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (message->spot == variables->startChoice && ScriptImports.Engine__Gettime() > variables->waitTime + 300.0f) {
        ((ScriptStateChangeArguments *)frame)->target = &M06_M06_Raymond_ShootTargetState;
        __ob_rt_call_state(pSS, frame, 3, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M06_M06_Raymond_on_m06_tease(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M06_M06_Raymond_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->raymondFlags & 8) && ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Raymond_TeaseFemaleAssassinState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M06_M06_Raymond_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    enum { HitmanInsideArea = 1 << 1 };
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        volatile eInterestlevel level;
        volatile ScriptPerception perception;
    } InterestFilterFrame;
    typedef char check_interest_filter_frame[(sizeof(void *) != 4 || sizeof(InterestFilterFrame) == 0x44) ? 1 : -1];
    LocalVarEntry *pFrame;
    InterestFilterFrame *filter;
    const M06_M06_Raymond_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    filter = (InterestFilterFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (filter->perception.source == Alllevels_Perceptionconverter_savedHitman && (variables->raymondFlags & HitmanInsideArea)) {
            filter->result = filter->level;
        } else {
            filter->result = eInterestlevel_Neutral;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Raymond_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Raymond_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M06_M06_Raymond_AdjustFinalPerceptionLevel_Frame *vframe;
    M06_M06_Raymond_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Raymond_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M06_M06_Raymond_AdjustFinalPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.source != Alllevels_Perceptionconverter_savedHitman) {
            frame->result = 0;
            break;
        }
        if (pScriptVariables->raymondFlags & 2) {
            frame->result = 4;
            break;
        }
        frame->result = 0;
    }
    return __ob_rt_return(pSS);
}

void M06_M06_Raymond_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M06_M06_Raymond_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M06_M06_Raymond_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m06_politicianat:
        M06_M06_Raymond_on_m06_politicianat(pSS, msg, pData);
        return;
    case MSG_m06_moneydelivered:
        M06_M06_Raymond_on_m06_moneydelivered(pSS, msg, pData);
        return;
    case MSG_m06_tease:
        M06_M06_Raymond_on_m06_tease(pSS, msg, pData);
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

f32 M06_M06_Raymond_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M06_M06_Raymond_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Raymond_root_enter_fc);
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

f32 M06_M06_Raymond_WarnPerceivedHitmanState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
    } ReactionFrame;
    typedef struct {
        LocalVarEntry header;
        u8 handled;
        ScriptPerception perception;
    } PerceptionArguments;
    typedef char check_perception_arguments_layout[(sizeof(void *) != 4 || sizeof(PerceptionArguments) == 0x40) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        eInterestlevel interest;
    } WarningArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 waitForArrival : 1;
        u8 : 7;
        f32 radius;
        uptr target;
    } ApproachArguments;
    enum {
        WarningSlot = 161,
        FinishSlot = 3,
        ChildFrameSize = sizeof(PerceptionArguments),
        Handled = 1 << 0,
        Approached = 1 << 1,
        ChildSucceeded = 1
    };
    u16 frameSize = ChildFrameSize;
    LocalVarEntry *pFrame;
    ReactionFrame *frame;
    volatile ReactionFrame *vframe;
    const M06_M06_Raymond_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (ReactionFrame *)pFrame;
    vframe = (volatile ReactionFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        const FUNCTIONCONTROLLER *const *table = pSS->m_pFunctionsVirtualTable;
        LocalVarEntry *allocated;
        u16 requiredSize;
        requiredSize = table[WarningSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = table[FinishSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((PerceptionArguments *)pFrame->m_pNextVariables)->perception = variables->perception;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        return SC_CONTINUE;
    case 2: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        frame->resultFlags = (vframe->resultFlags & ~Handled) |
            (((const PerceptionArguments *)next)->handled & ChildSucceeded);
        if (vframe->resultFlags & Handled) {
            ((WarningArguments *)next)->interest = variables->perception.level;
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, WarningSlot));
            return SC_CONTINUE;
        }
    }
    case 3:
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->target = variables->perception.source;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->waitForArrival = 0;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 4:
        frame->resultFlags = (frame->resultFlags & ~Approached) |
            ((((const volatile ApproachArguments *)pFrame->m_pNextVariables)->result & ChildSucceeded) * Approached);
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, FinishSlot));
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

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Raymond_HolsterAndRunAwayState_run_Children;

f32 M06_M06_Raymond_HolsterAndRunAwayState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Raymond_HolsterAndRunAwayState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M06_M06_Raymond_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Raymond_HolsterAndRunAwayState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Raymond_HolsterAndRunAwayState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Raymond_HolsterAndRunAwayState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables)->flag = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->startSpot;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        *(const STATECONTROLLER **)&pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        ((ScriptStateChangeArguments *)next)->target = &Alllevels_Basefunc_FollowPathState;
        frame->runResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next)->result;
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

void M06_M06_Raymond_StaticImports(ScriptState *pSS) {
}

void M06_M06_Raymond_Initialize(void) {
}

typedef union {
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Raymond_TeaseFemaleAssassinState_run_Children;

f32 M06_M06_Raymond_TeaseFemaleAssassinState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord lineResult[3];
    } TeaseFrame;
    typedef char check_tease_frame_layout[(sizeof(void *) != 4 || sizeof(TeaseFrame) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
    } OnelinerResult;
    enum { LineCount = 3,
        ChildFrameSize = sizeof(M06_M06_Raymond_TeaseFemaleAssassinState_run_Children) };
    LocalVarEntry *pFrame;
    volatile TeaseFrame *frame;
    M06_M06_Raymond_Variables *variables;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *arguments;
    const STATECONTROLLER *nextState;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile TeaseFrame *)pFrame;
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
        if (variables->teaseLine > LineCount) {
            variables->teaseLine = 1;
        }
        switch (variables->teaseLine++) {
        case 1:
            arguments = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
            arguments->speech = "/M06/Oneliners/MaleAssassinTeasesFemaleAssassin/M06_MATFA_01AssassinMale";
            ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->wait = 1;
            __ob_rt_call(pSS, pFrame, 2, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        case 3:
            arguments = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
            arguments->speech = "/M06/Oneliners/MaleAssassinTeasesFemaleAssassin/M06_MATFA_03AssassinMale";
            ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->wait = 1;
            __ob_rt_call(pSS, pFrame, 4, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        case 2:
            arguments = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
            arguments->speech = "/M06/Oneliners/MaleAssassinTeasesFemaleAssassin/M06_MATFA_02AssassinMale";
            ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->wait = 1;
            __ob_rt_call(pSS, pFrame, 3, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        }
changeState:
        nextState = variables->idleState;
        if (nextState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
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
    case 2:
        frame->lineResult[0] = ((const OnelinerResult *)pFrame->m_pNextVariables)->result;
        goto changeState;
    case 3:
        frame->lineResult[1] = ((const OnelinerResult *)pFrame->m_pNextVariables)->result;
        goto changeState;
    case 4:
        frame->lineResult[2] = ((const OnelinerResult *)pFrame->m_pNextVariables)->result;
        goto changeState;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M06_M06_Raymond_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Raymond_UnpackStaticResources(ScriptState *pSS) {
}
