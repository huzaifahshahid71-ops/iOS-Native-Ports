#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M06_M06_HOTELROOM2BOYFRIEND_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    REF firstBeer; \
    REF secondBeer; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    targetController; \
    REF pickupWaypoint; \
    REF yellWaypoint; \
    REF currentBeer; \
    REF girlfriend;

typedef struct {
    M06_M06_HOTELROOM2BOYFRIEND_VARIABLES
} M06_M06_Hotelroom2Boyfriend_Variables;
typedef char check_m06_m06_hotelroom2boyfriend_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Hotelroom2Boyfriend_Variables) == 0x2ac) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_Frame;
typedef char check_m06_m06_hotelroom2boyfriend_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 attachResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 attachResultFlagsPad;
    u8 unknown16;
    u8 unknown17;
} M06_M06_Hotelroom2Boyfriend_root_enter_Frame;
typedef char check_m06_m06_hotelroom2boyfriend_root_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Hotelroom2Boyfriend_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_Frame;
typedef char check_m06_m06_hotelroom2boyfriend_drinkbeerstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_Frame;
typedef char check_m06_m06_hotelroom2boyfriend_waitatroompointstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_Frame;
typedef char check_m06_m06_hotelroom2boyfriend_waitforbeerstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnedToBeer : 1;
            u8 pickedUpBeer : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[8];
} M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run_Frame;
typedef char check_m06_m06_hotelroom2boyfriend_pickupbeerstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facingGirlfriend : 1;
            u8 turnedToGirlfriend : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 waitUntil;
    u8 unknown1C[4];
} M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_Frame;
typedef char check_m06_m06_hotelroom2boyfriend_yellfornewbeerstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_ConsumeItem_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_AI_Point_Direction;

const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_fc;
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_DrinkBeerState;
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_fc;
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState;
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_fc;
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_WaitForBeerState;
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run_fc;
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_PickUpBeerState;
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_state1;
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_fc;
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_YellForNewBeerState;
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_root_run_fc;
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_root;
f32 M06_M06_Hotelroom2Boyfriend_root_enter(ScriptState *pSS);
void M06_M06_Hotelroom2Boyfriend_Imports(ScriptState *pSS);
f32 M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run(ScriptState *pSS);
f32 M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run(ScriptState *pSS);
void M06_M06_Hotelroom2Boyfriend_WaitForBeerState_on_evm06beerishere(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Hotelroom2Boyfriend_WaitForBeerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run(ScriptState *pSS);
f32 M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run(ScriptState *pSS);
void M06_M06_Hotelroom2Boyfriend_DrinkBeerState_on_evm06someoneisinourroomhelpmeboyfriend(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Hotelroom2Boyfriend_DrinkBeerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run(ScriptState *pSS);
f32 M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel(ScriptState *pSS);
f32 M06_M06_Hotelroom2Boyfriend_root_run(ScriptState *pSS);
void M06_M06_Hotelroom2Boyfriend_StaticImports(ScriptState *pSS);
void M06_M06_Hotelroom2Boyfriend_Initialize(void);
void M06_M06_Hotelroom2Boyfriend_UnpackResources(ScriptState *pSS);
void M06_M06_Hotelroom2Boyfriend_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Hotelroom2Boyfriend_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_fc,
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
};
static const STATECONTROLLER *const M06_M06_Hotelroom2Boyfriend_virtual_states[] = {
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
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_root_enter_fc = { M06_M06_Hotelroom2Boyfriend_root_enter, sizeof(M06_M06_Hotelroom2Boyfriend_root_enter_Frame), SC_LOCALS_SIZE(M06_M06_Hotelroom2Boyfriend_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_fc = { M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run, sizeof(M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_Frame), SC_LOCALS_SIZE(M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_fc = { M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run, sizeof(M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_Frame), SC_LOCALS_SIZE(M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_fc = { M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run, sizeof(M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_Frame), SC_LOCALS_SIZE(M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run_fc = { M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run, sizeof(M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run_Frame), SC_LOCALS_SIZE(M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_fc = { M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run, sizeof(M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_Frame), SC_LOCALS_SIZE(M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_fc = { M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel, sizeof(M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Hotelroom2Boyfriend_root_run_fc = { M06_M06_Hotelroom2Boyfriend_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_root = { &M06_M06_Hotelroom2Boyfriend_root_run_fc, &M06_M06_Hotelroom2Boyfriend_root_enter_fc, 0, 0, M06_M06_Hotelroom2Boyfriend_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_DrinkBeerState = { &M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_fc, 0, 0, M06_M06_Hotelroom2Boyfriend_DrinkBeerState_messages, M06_M06_Hotelroom2Boyfriend_functions, 3, 5, &M06_M06_Hotelroom2Boyfriend_state1, 0 };
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState = { &M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_fc, 0, 0, M06_M06_Hotelroom2Boyfriend_DrinkBeerState_messages, M06_M06_Hotelroom2Boyfriend_functions, 3, 5, &M06_M06_Hotelroom2Boyfriend_state1, 0 };
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_WaitForBeerState = { &M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_fc, 0, 0, M06_M06_Hotelroom2Boyfriend_WaitForBeerState_messages, M06_M06_Hotelroom2Boyfriend_functions, 3, 5, &M06_M06_Hotelroom2Boyfriend_state1, 0 };
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_PickUpBeerState = { &M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run_fc, 0, 0, M06_M06_Hotelroom2Boyfriend_DrinkBeerState_messages, M06_M06_Hotelroom2Boyfriend_functions, 3, 5, &M06_M06_Hotelroom2Boyfriend_state1, 0 };
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_state1 = { &SuspendState_run_fc, 0, 0, M06_M06_Hotelroom2Boyfriend_DrinkBeerState_messages, M06_M06_Hotelroom2Boyfriend_functions, 2, 5, &M06_M06_Hotelroom2Boyfriend_root, 0 };
const STATECONTROLLER M06_M06_Hotelroom2Boyfriend_YellForNewBeerState = { &M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_fc, 0, 0, M06_M06_Hotelroom2Boyfriend_DrinkBeerState_messages, M06_M06_Hotelroom2Boyfriend_functions, 3, 5, &M06_M06_Hotelroom2Boyfriend_state1, 0 };
static const SCRIPTIMPORT M06_M06_Hotelroom2Boyfriend_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M06_M06_Hotelroom2Boyfriend_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Hotelroom2Boyfriend = {
    "M06_M06_Hotelroom2Boyfriend",
    sizeof(M06_M06_Hotelroom2Boyfriend_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M06_M06_Hotelroom2Boyfriend_root,
    &__ob_script_Alllevels_Civilian,
    M06_M06_Hotelroom2Boyfriend_virtual_states,
    0,
    M06_M06_Hotelroom2Boyfriend_Initialize,
    M06_M06_Hotelroom2Boyfriend_statics,
    M06_M06_Hotelroom2Boyfriend_Imports,
    M06_M06_Hotelroom2Boyfriend_StaticImports,
    M06_M06_Hotelroom2Boyfriend_UnpackResources,
    M06_M06_Hotelroom2Boyfriend_UnpackStaticResources,
    M06_M06_Hotelroom2Boyfriend_properties
};

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M06_M06_Hotelroom2Boyfriend_root_enter_Children;

f32 M06_M06_Hotelroom2Boyfriend_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M06_M06_Hotelroom2Boyfriend_root_enter_Frame *frame;
    LocalVarEntry *child;
    M06_M06_Hotelroom2Boyfriend_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Hotelroom2Boyfriend_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Hotelroom2Boyfriend_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Hotelroom2Boyfriend_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->currentBeer = pScriptVariables->firstBeer;
        pScriptVariables->civilianPerception = 0;
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->currentBeer;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->attachResultFlags = (frame->attachResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = &M06_M06_Hotelroom2Boyfriend_DrinkBeerState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Hotelroom2Boyfriend_Imports(ScriptState *pSS) {
    M06_M06_Hotelroom2Boyfriend_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->girlfriend, sizeof(pScriptVariables->girlfriend));
    SF.Input(&pScriptVariables->pickupWaypoint, sizeof(pScriptVariables->pickupWaypoint));
    SF.Input(&pScriptVariables->targetController, sizeof(pScriptVariables->targetController));
    SF.Input(&pScriptVariables->yellWaypoint, sizeof(pScriptVariables->yellWaypoint));
    SF.Input(&pScriptVariables->firstBeer, sizeof(pScriptVariables->firstBeer));
    SF.Input(&pScriptVariables->secondBeer, sizeof(pScriptVariables->secondBeer));
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_Children;

f32 M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_Frame *frame;
    LocalVarEntry *child;
    M06_M06_Hotelroom2Boyfriend_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Hotelroom2Boyfriend_DrinkBeerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = (uptr)pScriptVariables->targetController;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->itemArg = pScriptVariables->currentBeer;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->biteLimit = 5;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->biteDelay = (sptr)(const STATECONTROLLER *)5;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->checkInfection = 1;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->clearAnim = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_ConsumeItem_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->idleState = &M06_M06_Hotelroom2Boyfriend_YellForNewBeerState;
        if (&M06_M06_Hotelroom2Boyfriend_YellForNewBeerState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Hotelroom2Boyfriend_YellForNewBeerState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_Children;

f32 M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    M06_M06_Hotelroom2Boyfriend_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->girlfriend);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next2)->duration = 0xF;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        nextState = pScriptVariables->idleState;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

void M06_M06_Hotelroom2Boyfriend_WaitForBeerState_on_evm06beerishere(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M06_M06_Hotelroom2Boyfriend_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->idleState = &M06_M06_Hotelroom2Boyfriend_PickUpBeerState;
    if (&M06_M06_Hotelroom2Boyfriend_PickUpBeerState != NULL) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Hotelroom2Boyfriend_PickUpBeerState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M06_M06_Hotelroom2Boyfriend_WaitForBeerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm06beerishere:
        M06_M06_Hotelroom2Boyfriend_WaitForBeerState_on_evm06beerishere(pSS, msg, pData);
        return;
    }
    M06_M06_Hotelroom2Boyfriend_DrinkBeerState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_Children;

f32 M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M06_M06_Hotelroom2Boyfriend_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Hotelroom2Boyfriend_WaitForBeerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->targetController);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry noArguments;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run_Children;

f32 M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run(ScriptState *pSS) {
    typedef enum { PathCouldNotStart = 1,
        PathComplete = 2 } PathResult;
    typedef struct {
        LocalVarEntry header;
        u8 turnedToBeer : 1;
        u8 pickedUpBeer : 1;
        u8 : 6;
        PathResult firstPathResult;
        PathResult secondPathResult;
    } FetchFrame;
    typedef struct {
        LocalVarEntry header;
        PathResult result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } PathArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result : 1;
        u8 : 7;
        u8 waitForTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result : 1;
        u8 : 7;
        uptr object;
    } PickupArguments;
    typedef char check_fetch_frame[sizeof(void *) != 4 || sizeof(FetchFrame) == 0x20 ? 1 : -1];
    typedef char check_path_arguments[sizeof(void *) != 4 || sizeof(PathArguments) == 0x24 ? 1 : -1];
    typedef char check_turn_arguments[sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20 ? 1 : -1];
    typedef char check_pickup_arguments[sizeof(void *) != 4 || sizeof(PickupArguments) == 0x1C ? 1 : -1];
    enum { MinimumCallFrame = sizeof(M06_M06_Hotelroom2Boyfriend_PickUpBeerState_run_Children),
        DialogueAnimation = 79 };
    const f32 listenSeconds = 10.0f;
    const REF noLookAtTarget = 0;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Hotelroom2Boyfriend_Variables *boyfriend = pSS->m_pScriptVariables;
    volatile FetchFrame *liveFetch = (volatile FetchFrame *)pFrame;
    LocalVarEntry *allocated;
    u16 frameSize = MinimumCallFrame;
    u16 requiredSize;
    const STATECONTROLLER *nextState;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, DialogueAnimation)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile PathArguments *path = (volatile PathArguments *)pFrame->m_pNextVariables;
        path->waypoint = boyfriend->pickupWaypoint;
        path->followUp = NULL;
        path->faceWaypoint = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        liveFetch->firstPathResult = ((PathArguments *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(boyfriend->girlfriend, MSG_evm06iamboyfriendhearmetalk, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = boyfriend->girlfriend;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, DialogueAnimation));
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return listenSeconds;
    case 6:
        ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = noLookAtTarget;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 8: {
        volatile PathArguments *path;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
        path = (volatile PathArguments *)pFrame->m_pNextVariables;
        path->waypoint = boyfriend->pickupWaypoint;
        path->followUp = NULL;
        path->faceWaypoint = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 9:
        liveFetch->secondPathResult = ((PathArguments *)pFrame->m_pNextVariables)->result;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = boyfriend->currentBeer;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->waitForTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 10:
        liveFetch->turnedToBeer = ((TurnArguments *)pFrame->m_pNextVariables)->result;
        ((volatile PickupArguments *)pFrame->m_pNextVariables)->object = boyfriend->currentBeer;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 11:
        liveFetch->pickedUpBeer = ((PickupArguments *)pFrame->m_pNextVariables)->result;
        nextState = &M06_M06_Hotelroom2Boyfriend_DrinkBeerState;
        boyfriend->idleState = nextState;
        if (nextState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 12:
        break;
    }
    pFrame->m_lFunctionIndex = 1;
    if (SF.CheckTimeout()) {
        return 0.0f;
    }
    goto resume;
}

void M06_M06_Hotelroom2Boyfriend_DrinkBeerState_on_evm06someoneisinourroomhelpmeboyfriend(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Hotelroom2Boyfriend_WaitAtRoomPointState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M06_M06_Hotelroom2Boyfriend_DrinkBeerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm06someoneisinourroomhelpmeboyfriend:
        M06_M06_Hotelroom2Boyfriend_DrinkBeerState_on_evm06someoneisinourroomhelpmeboyfriend(pSS, msg, pData);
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
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_Children;

f32 M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run(ScriptState *pSS) {
    typedef enum { PathCouldNotStart = 1,
        PathComplete = 2 } PathResult;
    typedef struct {
        LocalVarEntry header;
        u8 facingGirlfriend : 1;
        u8 turnedToGirlfriend : 1;
        u8 : 6;
        f32 waitUntil;
        PathResult pathResult;
    } YellFrame;
    typedef struct {
        LocalVarEntry header;
        PathResult result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } PathArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result : 1;
        u8 : 7;
        u8 waitForTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef char check_yell_frame[sizeof(void *) != 4 || sizeof(YellFrame) == 0x20 ? 1 : -1];
    typedef char check_path_arguments[sizeof(void *) != 4 || sizeof(PathArguments) == 0x24 ? 1 : -1];
    typedef char check_turn_arguments[sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20 ? 1 : -1];
    enum { ChildFrameSize = sizeof(M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_Children),
        PlayOnce = 1 };
    const f32 pauseSeconds = 1.0f;
    const f32 yellSeconds = 15.0f;
    const REF noLookAtTarget = 0;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    YellFrame *yell = (YellFrame *)pFrame;
    volatile M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_Frame *liveYell = (volatile M06_M06_Hotelroom2Boyfriend_YellForNewBeerState_run_Frame *)pFrame;
    M06_M06_Hotelroom2Boyfriend_Variables *boyfriend = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    const STATECONTROLLER *nextState;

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
    case 1: {
        volatile PathArguments *path = (volatile PathArguments *)pFrame->m_pNextVariables;
        path->waypoint = boyfriend->yellWaypoint;
        path->followUp = NULL;
        path->faceWaypoint = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        yell->pathResult = ((volatile PathArguments *)pFrame->m_pNextVariables)->result;
        ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        pFrame->m_lFunctionIndex = 3;
        return pauseSeconds;
    case 3:
        if (boyfriend->currentBeer == boyfriend->firstBeer) {
            boyfriend->currentBeer = boyfriend->secondBeer;
        } else {
            boyfriend->currentBeer = boyfriend->firstBeer;
        }
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = boyfriend->girlfriend;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = boyfriend->girlfriend;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->waitForTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        liveYell->turnedToGirlfriend = ((TurnArguments *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(boyfriend->girlfriend, MSG_evm06yellfornewbeer, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_AI_Point_Direction;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        yell->waitUntil = ScriptImports.Engine__Gettime() + yellSeconds;
    case 8:
    case 9:
    case 12:
        if (!(liveYell->waitUntil <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        case 10:
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = boyfriend->girlfriend;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->waitForTurn = 0;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 13:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = noLookAtTarget;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 11:
        liveYell->facingGirlfriend = ((TurnArguments *)pFrame->m_pNextVariables)->result;
        pFrame->m_lFunctionIndex = 12;
        return pauseSeconds;
    case 14:
        nextState = &M06_M06_Hotelroom2Boyfriend_WaitForBeerState;
        boyfriend->idleState = nextState;
        if (nextState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 15:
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

f32 M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_Frame *frame;
    const volatile M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_Frame *vframe;
    M06_M06_Hotelroom2Boyfriend_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M06_M06_Hotelroom2Boyfriend_AdjustSoundPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.source == pScriptVariables->firstBeer) {
            frame->result = 0;
            break;
        }
        if (vframe->perception.source == pScriptVariables->secondBeer) {
            frame->result = 0;
            break;
        }
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Hotelroom2Boyfriend_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M06_M06_Hotelroom2Boyfriend_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Hotelroom2Boyfriend_root_enter_fc);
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

void M06_M06_Hotelroom2Boyfriend_StaticImports(ScriptState *pSS) {
}

void M06_M06_Hotelroom2Boyfriend_Initialize(void) {
}

void M06_M06_Hotelroom2Boyfriend_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Hotelroom2Boyfriend_UnpackStaticResources(ScriptState *pSS) {
}
