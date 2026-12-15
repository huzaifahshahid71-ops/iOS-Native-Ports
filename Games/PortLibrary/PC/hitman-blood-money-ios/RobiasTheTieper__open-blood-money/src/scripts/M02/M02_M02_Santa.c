#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"
#include "Alllevels_Basefunc.h"

#define M02_M02_SANTA_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 santaFlags; \
        struct { \
            u8 holdingDrink : 1; \
            u8 drinkPickedUp : 1; \
            u8 insideEntered : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 perceivedActor; \
    REF portRequestTarget; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    moveTarget; \
    REF drinkSpot; \
    REF drinkItem; \
    REF dropTarget; \
    u16 drinkClip; \
    anim sitClip; \
    anim left180Anim; \
    u8 unknown2B2[2];

typedef struct {
    M02_M02_SANTA_VARIABLES
} M02_M02_Santa_Variables;
typedef char check_m02_m02_santa_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Santa_Variables) == 0x2b4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M02_M02_Santa_AdjustFinalPerceptionLevel_Frame;
typedef char check_m02_m02_santa_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Santa_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M02_M02_Santa_PlaySantaSpeech_Frame;
typedef char check_m02_m02_santa_playsantaspeech_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Santa_PlaySantaSpeech_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M02_M02_Santa_SpeakToHitman_Frame;
typedef char check_m02_m02_santa_speaktohitman_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Santa_SpeakToHitman_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M02_M02_Santa_WalkToTargetState_run_Frame;
typedef char check_m02_m02_santa_walktotargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Santa_WalkToTargetState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 placeMoveResult;
    s32 pickupMoveResult;
    s32 drinkMoveResult;
} M02_M02_Santa_PickUpDrinkState_run_Frame;
typedef char check_m02_m02_santa_pickupdrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Santa_PickUpDrinkState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
    u32 portRequestTarget;
} M02_M02_Santa_AskForPortState_run_Frame;
typedef char check_m02_m02_santa_askforportstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Santa_AskForPortState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 attachResult;
    u8 unknown15[2];
    u8 unknown17;
} M02_M02_Santa_HoldDrinkState_enter_Frame;
typedef char check_m02_m02_santa_holddrinkstate_enter_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Santa_HoldDrinkState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M02_M02_Santa_HoldDrinkState_run_Frame;
typedef char check_m02_m02_santa_holddrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Santa_HoldDrinkState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_BeginInfectionCountdown_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M02_M02_Santa_WalkToTargetState_run_fc;
const STATECONTROLLER M02_M02_Santa_WalkToTargetState;
const FUNCTIONCONTROLLER M02_M02_Santa_PickUpDrinkState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_PickUpDrinkState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_PickUpDrinkState_run_fc;
const STATECONTROLLER M02_M02_Santa_PickUpDrinkState;
const FUNCTIONCONTROLLER M02_M02_Santa_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_TalkToHitmanState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_TalkToHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_TalkToHitmanState_run_fc;
const STATECONTROLLER M02_M02_Santa_TalkToHitmanState;
const FUNCTIONCONTROLLER M02_M02_Santa_AskForPortState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_AskForPortState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_AskForPortState_run_fc;
const STATECONTROLLER M02_M02_Santa_AskForPortState;
const FUNCTIONCONTROLLER M02_M02_Santa_HandleDeath_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_EnterIdle_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_HolsterWeaponBeforeMovingToHide_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_SpeakToHitman_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_PlaySantaSpeech_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_root_run_fc;
const STATECONTROLLER M02_M02_Santa_root;
const FUNCTIONCONTROLLER M02_M02_Santa_HoldDrinkState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Santa_HoldDrinkState_run_fc;
const STATECONTROLLER M02_M02_Santa_HoldDrinkState;
f32 M02_M02_Santa_WalkToTargetState_run(ScriptState *pSS);
f32 M02_M02_Santa_PickUpDrinkState_enter(ScriptState *pSS);
f32 M02_M02_Santa_PickUpDrinkState_destroy(ScriptState *pSS);
f32 M02_M02_Santa_PickUpDrinkState_run(ScriptState *pSS);
f32 M02_M02_Santa_root_enter(ScriptState *pSS);
f32 M02_M02_Santa_TalkToHitmanState_enter(ScriptState *pSS);
f32 M02_M02_Santa_TalkToHitmanState_destroy(ScriptState *pSS);
f32 M02_M02_Santa_TalkToHitmanState_run(ScriptState *pSS);
void M02_M02_Santa_Imports(ScriptState *pSS);
f32 M02_M02_Santa_AskForPortState_enter(ScriptState *pSS);
f32 M02_M02_Santa_AskForPortState_destroy(ScriptState *pSS);
f32 M02_M02_Santa_AskForPortState_run(ScriptState *pSS);
void M02_M02_Santa_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Santa_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Santa_HandleDeath(ScriptState *pSS);
f32 M02_M02_Santa_OnFleeStarted(ScriptState *pSS);
f32 M02_M02_Santa_EnterIdle(ScriptState *pSS);
f32 M02_M02_Santa_HolsterWeaponBeforeMovingToHide(ScriptState *pSS);
f32 M02_M02_Santa_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M02_M02_Santa_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Santa_SpeakToHitman(ScriptState *pSS);
f32 M02_M02_Santa_PlaySantaSpeech(ScriptState *pSS);
f32 M02_M02_Santa_root_run(ScriptState *pSS);
void M02_M02_Santa_StaticImports(ScriptState *pSS);
void M02_M02_Santa_Initialize(void);
f32 M02_M02_Santa_HoldDrinkState_enter(ScriptState *pSS);
void M02_M02_Santa_HoldDrinkState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Santa_HoldDrinkState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Santa_HoldDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Santa_HoldDrinkState_run(ScriptState *pSS);
void M02_M02_Santa_UnpackResources(ScriptState *pSS);
void M02_M02_Santa_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Santa_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M02_M02_Santa_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M02_M02_Santa_AdjustFinalPerceptionLevel_fc,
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
    &M02_M02_Santa_HandleDeath_fc,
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
    &M02_M02_Santa_OnFleeStarted_fc,
    &Alllevels_Human_OnFleeEnded_fc,
    &Alllevels_Human_HolsterWeaponBeforeHiding_fc,
    &M02_M02_Santa_HolsterWeaponBeforeMovingToHide_fc,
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
    &M02_M02_Santa_SpeakToHitman_fc,
};
static const STATECONTROLLER *const M02_M02_Santa_virtual_states[] = {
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
    &M02_M02_Santa_HoldDrinkState,
    &M02_M02_Santa_AskForPortState,
};
const FUNCTIONCONTROLLER M02_M02_Santa_WalkToTargetState_run_fc = { M02_M02_Santa_WalkToTargetState_run, sizeof(M02_M02_Santa_WalkToTargetState_run_Frame), SC_LOCALS_SIZE(M02_M02_Santa_WalkToTargetState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_PickUpDrinkState_enter_fc = { M02_M02_Santa_PickUpDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_PickUpDrinkState_destroy_fc = { M02_M02_Santa_PickUpDrinkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_PickUpDrinkState_run_fc = { M02_M02_Santa_PickUpDrinkState_run, sizeof(M02_M02_Santa_PickUpDrinkState_run_Frame), SC_LOCALS_SIZE(M02_M02_Santa_PickUpDrinkState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_root_enter_fc = { M02_M02_Santa_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_TalkToHitmanState_enter_fc = { M02_M02_Santa_TalkToHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_TalkToHitmanState_destroy_fc = { M02_M02_Santa_TalkToHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_TalkToHitmanState_run_fc = { M02_M02_Santa_TalkToHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_AskForPortState_enter_fc = { M02_M02_Santa_AskForPortState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_AskForPortState_destroy_fc = { M02_M02_Santa_AskForPortState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_AskForPortState_run_fc = { M02_M02_Santa_AskForPortState_run, sizeof(M02_M02_Santa_AskForPortState_run_Frame), SC_LOCALS_SIZE(M02_M02_Santa_AskForPortState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_HandleDeath_fc = { M02_M02_Santa_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_OnFleeStarted_fc = { M02_M02_Santa_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_EnterIdle_fc = { M02_M02_Santa_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_HolsterWeaponBeforeMovingToHide_fc = { M02_M02_Santa_HolsterWeaponBeforeMovingToHide, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_AdjustFinalPerceptionLevel_fc = { M02_M02_Santa_AdjustFinalPerceptionLevel, sizeof(M02_M02_Santa_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_SpeakToHitman_fc = { M02_M02_Santa_SpeakToHitman, sizeof(M02_M02_Santa_SpeakToHitman_Frame), SC_LOCALS_SIZE(M02_M02_Santa_SpeakToHitman_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_PlaySantaSpeech_fc = { M02_M02_Santa_PlaySantaSpeech, sizeof(M02_M02_Santa_PlaySantaSpeech_Frame), SC_LOCALS_SIZE(M02_M02_Santa_PlaySantaSpeech_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_root_run_fc = { M02_M02_Santa_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_HoldDrinkState_enter_fc = { M02_M02_Santa_HoldDrinkState_enter, sizeof(M02_M02_Santa_HoldDrinkState_enter_Frame), SC_LOCALS_SIZE(M02_M02_Santa_HoldDrinkState_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M02_M02_Santa_HoldDrinkState_run_fc = { M02_M02_Santa_HoldDrinkState_run, sizeof(M02_M02_Santa_HoldDrinkState_run_Frame), SC_LOCALS_SIZE(M02_M02_Santa_HoldDrinkState_run_Frame, moveResult), 0 };
const STATECONTROLLER M02_M02_Santa_root = { &M02_M02_Santa_root_run_fc, &M02_M02_Santa_root_enter_fc, 0, 0, M02_M02_Santa_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M02_M02_Santa_WalkToTargetState = { &M02_M02_Santa_WalkToTargetState_run_fc, 0, 0, 0, M02_M02_Santa_functions, 2, 5, &M02_M02_Santa_root, 0 };
const STATECONTROLLER M02_M02_Santa_PickUpDrinkState = { &M02_M02_Santa_PickUpDrinkState_run_fc, &M02_M02_Santa_PickUpDrinkState_enter_fc, &M02_M02_Santa_PickUpDrinkState_destroy_fc, 0, M02_M02_Santa_functions, 2, 5, &M02_M02_Santa_root, 0 };
const STATECONTROLLER M02_M02_Santa_TalkToHitmanState = { &M02_M02_Santa_TalkToHitmanState_run_fc, &M02_M02_Santa_TalkToHitmanState_enter_fc, &M02_M02_Santa_TalkToHitmanState_destroy_fc, 0, M02_M02_Santa_functions, 2, 5, &M02_M02_Santa_root, 0 };
const STATECONTROLLER M02_M02_Santa_AskForPortState = { &M02_M02_Santa_AskForPortState_run_fc, &M02_M02_Santa_AskForPortState_enter_fc, &M02_M02_Santa_AskForPortState_destroy_fc, 0, M02_M02_Santa_functions, 2, 5, &M02_M02_Santa_root, 0 };
const STATECONTROLLER M02_M02_Santa_HoldDrinkState = { &M02_M02_Santa_HoldDrinkState_run_fc, &M02_M02_Santa_HoldDrinkState_enter_fc, 0, M02_M02_Santa_HoldDrinkState_messages, M02_M02_Santa_functions, 2, 5, &M02_M02_Santa_root, 0 };
static const SCRIPTIMPORT M02_M02_Santa_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Santa_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M02_M02_Santa = {
    "M02_M02_Santa",
    sizeof(M02_M02_Santa_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M02_M02_Santa_root,
    &__ob_script_Alllevels_Civilian,
    M02_M02_Santa_virtual_states,
    M02_M02_Santa_ProcessMessage,
    M02_M02_Santa_Initialize,
    M02_M02_Santa_statics,
    M02_M02_Santa_Imports,
    M02_M02_Santa_StaticImports,
    M02_M02_Santa_UnpackResources,
    M02_M02_Santa_UnpackStaticResources,
    M02_M02_Santa_properties
};

typedef union {
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Santa_WalkToTargetState_run_Children;

f32 M02_M02_Santa_WalkToTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Santa_WalkToTargetState_run_Frame *frame;
    M02_MoveToTarget_Frame *next;
    LocalVarEntry *child;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Santa_WalkToTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Santa_WalkToTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Santa_WalkToTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->moveTarget;
        args->followCallback = NULL;
        args->flag18_0 = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &Alllevels_Basefunc_FollowPathState;
        frame->walkResult = next->result;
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

f32 M02_M02_Santa_PickUpDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->drinkPickedUp = 0;
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_DRINK, 180.0f);
        pScriptVariables->idleState = &M02_M02_Santa_PickUpDrinkState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_PickUpDrinkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_BeginInfectionCountdown_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_BeginInfectionCountdown_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->drinkPickedUp = 1;
        if (pScriptVariables->infectionType != 0) {
            ((Alllevels_Basefunc_BeginInfectionCountdown_Frame *)pFrame->m_pNextVariables)->delaySeconds = 2;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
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
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M02_M02_Santa_PlaySantaSpeech_Frame M02_M02_Santa_PlaySantaSpeech;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Santa_PickUpDrinkState_run_Children;

f32 M02_M02_Santa_PickUpDrinkState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeInfection[SC_MEMBER_OFFSET(M02_M02_Santa_Variables, status) + 3];
        s8 infectionType;
        u8 padf0[SC_MEMBER_OFFSET(M02_M02_Santa_Variables, moveTarget) - SC_MEMBER_OFFSET(M02_M02_Santa_Variables, secondsUntilDizzy)];
        REF placeSpot;
        REF drinkSpot;
        REF drinkItem;
        REF dropTarget;
        u16 drinkClip;
    } SantaVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 callFlags;
        u8 pad15[3];
        s32 placeMoveResult;
        s32 pickupMoveResult;
        s32 drinkMoveResult;
    } SantaState2Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 finished;
        u8 turnFlags;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 succeeded;
        u8 pad15[3];
        uptr item;
    } GrabItemArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 succeeded;
        u8 pad15[3];
        REF actor;
        REF item;
    } AttachItemArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror;
        u8 pad15;
        u16 clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        uptr waitMode;
    } WaitArguments;
    typedef struct {
        LocalVarEntry header;
        u8 releaseFlags;
        u8 pad15[3];
        REF item;
        REF destination;
    } PlaceItemArguments;
    typedef char check_santa_s2_layout[(sizeof(void *) != 4 || (sizeof(SantaVariables) == 0x2b0 && sizeof(SantaState2Frame) == 0x24 && sizeof(PlaceItemArguments) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M02_M02_Santa_PickUpDrinkState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SantaVariables *vars = pSS->m_pScriptVariables;
    SantaState2Frame *frame = (SantaState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->drinkItem;
        move->callback = NULL;
        move->moveFlags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF item = vars->drinkItem;
        MoveArguments *prev = (MoveArguments *)pFrame->m_pNextVariables;
        volatile TurnArguments *turn = (volatile TurnArguments *)prev;
        frame->pickupMoveResult = prev->moveResult;
        turn->target = item;
        turn->turnFlags &= (u8)~1;
        ((TurnArguments *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        TurnArguments *turn = (TurnArguments *)pFrame->m_pNextVariables;
        frame->callFlags.b0 = turn->finished.b0;
        ((GrabItemArguments *)turn)->item = vars->drinkItem;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    }
    case 4: {
        GrabItemArguments *grab = (GrabItemArguments *)pFrame->m_pNextVariables;
        volatile AttachItemArguments *attach = (volatile AttachItemArguments *)grab;
        frame->callFlags.b1 = grab->succeeded.b0;
        attach->actor = pSS->m_rThis;
        attach->item = vars->drinkItem;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 5: {
        AttachItemArguments *attach = (AttachItemArguments *)pFrame->m_pNextVariables;
        volatile MoveArguments *move = (volatile MoveArguments *)attach;
        frame->callFlags.b2 = attach->succeeded.b0;
        move->target = vars->drinkSpot;
        move->callback = NULL;
        move->moveFlags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 6:
        frame->drinkMoveResult = ((const volatile MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        __ob_rt_call(pSS, pFrame, 7, &M02_M02_Santa_PlaySantaSpeech_fc);
        return SC_CONTINUE;
    case 7: {
        u16 clip = vars->drinkClip;
        volatile UpperBodyArguments *ub = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        ub->clip = clip;
        ub->mirror &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        vars->infectionType = (s8)ScriptImports.Zhm3Actor__Getiteminfectiontype(pSS->m_rThis, vars->drinkItem);
        ((WaitArguments *)pFrame->m_pNextVariables)->waitMode = 5;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 9: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->placeSpot;
        move->callback = NULL;
        move->moveFlags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 10: {
        REF item = vars->drinkItem;
        MoveArguments *prev = (MoveArguments *)pFrame->m_pNextVariables;
        volatile PlaceItemArguments *place = (volatile PlaceItemArguments *)prev;
        frame->placeMoveResult = prev->moveResult;
        place->item = item;
        place->destination = vars->dropTarget;
        place->releaseFlags |= 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 11:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 12:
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

f32 M02_M02_Santa_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    s32 resume;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->drinkClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Eat_Drink/UB_Stand_Drink");
        pScriptVariables->left180Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Left_180");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Relaxed");
        pScriptVariables->moveSet = resume;
        pScriptVariables->sitClip = anim;
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->insideEntered = 0;
        pScriptVariables->drinkPickedUp = 1;
        pScriptVariables->idleState = &M02_M02_Santa_HoldDrinkState;
        pScriptVariables->holdingDrink = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_TalkToHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->drinkPickedUp = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_TalkToHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
        ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_TalkToHitmanState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimArguments;
    enum { FlagDrinkFinished = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Santa_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Santa_SpeakToHitman_fc);
        return SC_CONTINUE;
    case 2: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vars->sitClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vars->sitClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        if (vars->santaFlags & FlagDrinkFinished) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (vars->idleState != NULL) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = vars->idleState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto restart_loop;
    case 5:
        goto restart_loop;
    case 6:
    default:
restart_loop:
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

void M02_M02_Santa_Imports(ScriptState *pSS) {
    M02_M02_Santa_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->dropTarget, sizeof(pScriptVariables->dropTarget));
    SF.Input(&pScriptVariables->drinkItem, sizeof(pScriptVariables->drinkItem));
    SF.Input(&pScriptVariables->drinkSpot, sizeof(pScriptVariables->drinkSpot));
    SF.Input(&pScriptVariables->moveTarget, sizeof(pScriptVariables->moveTarget));
    SF.Input(&pScriptVariables->portRequestTarget, sizeof(pScriptVariables->portRequestTarget));
}

f32 M02_M02_Santa_AskForPortState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Santa_AskForPortState;
        pScriptVariables->drinkPickedUp = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_AskForPortState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->drinkPickedUp = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_M02_Santa_PlaySantaSpeech_Frame M02_M02_Santa_PlaySantaSpeech;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Santa_AskForPortState_run_Children;

f32 M02_M02_Santa_AskForPortState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M02_M02_Santa_AskForPortState_run_Frame *vframe;
    LocalVarEntry *child;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M02_M02_Santa_AskForPortState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Santa_AskForPortState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Santa_AskForPortState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->portRequestTarget = pScriptVariables->portRequestTarget;
        if (!ScriptImports.Zactor__Isdead(vframe->portRequestTarget)) {
            ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M02/Dialogue/SantaWantsPort/M02_SWP_01Santa";
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M02_M02_Santa_PlaySantaSpeech_fc);
        return SC_CONTINUE;
    case 2:
        vframe->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->portRequestTarget, MSG_evm02_wantport, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 5;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_DRINK, 1.0f);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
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

void M02_M02_Santa_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);
    M02_M02_Santa_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->type == ePerceptionType_InterestPoint_Drink) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Santa_PickUpDrinkState;
        pScriptVariables->perceivedActor = payload->source;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_5:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_5;
        }
    }
    SF.Free(stateFrame);
}

void M02_M02_Santa_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        s32 waypoint;
        s32 status;
    } WaypointNotice;
    enum { AskForPort = 10,
        DrinkRoute = 15 };
    const WaypointNotice *notice = pData;
    ScriptStateTransitionFrame *frame = SF.Alloc(sizeof(*frame));
    if (frame == NULL) {
        ZDebugBreak();
    }

    s32 status = notice->status;
    if (status == AskForPort) {
        frame->target = &M02_M02_Santa_AskForPortState;
        __ob_rt_call_state(pSS, &frame->header, 3, &__ob_rt_change_state);
    } else if (status == DrinkRoute) {
        frame->target = &M02_M02_Santa_PickUpDrinkState;
        __ob_rt_call_state(pSS, &frame->header, 4, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
} M02_M02_Santa_HandleDeath_Children;

f32 M02_M02_Santa_HandleDeath(ScriptState *pSS) {
    volatile Alllevels_Basefunc_StartEventCamera_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Santa_HandleDeath_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Santa_HandleDeath_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->infectionType != 0) {
            next = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)pFrame->m_pNextVariables;
            next->subject = pSS->m_rThis;
            next->type = eEventCameraType_TopView;
            next->priority = 1;
            next->duration = 4.0f;
            next->lookAt = 0;
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Santa_Variables *pScriptVariables;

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
        pScriptVariables->moveSet = eMoveSet_NORMAL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Santa_Variables *pScriptVariables;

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
        pScriptVariables->moveSet = eMoveSet_DRUNK;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_HolsterWeaponBeforeMovingToHide(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Santa_Variables *pScriptVariables;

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
        pScriptVariables->moveSet = eMoveSet_NORMAL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeaponBeforeMovingToHide_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Santa_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M02_M02_Santa_AdjustFinalPerceptionLevel_Frame *vframe;
    LocalVarEntry *child;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Santa_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M02_M02_Santa_AdjustFinalPerceptionLevel_Frame *)pFrame;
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
        if (pScriptVariables->perception.level == eInterestlevel_Neutral && vframe->perception.type == ePerceptionType_HitmanVisible) {
            if (vframe->perception.distance < 400.0f && (pScriptVariables->santaFlags & 2)) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Santa_TalkToHitmanState;
                __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 2:
        frame->result = vframe->level;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Santa_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M02_M02_Santa_on_perception(pSS, MSG_perception, pData);
        return;
    case MSG_waypointnotify:
        M02_M02_Santa_on_waypointnotify(pSS, MSG_waypointnotify, pData);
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

f32 M02_M02_Santa_SpeakToHitman(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 lineRoll;
    } SpeechChoiceFrame;
    typedef char check_speech_choice_frame[(sizeof(void *) != 4 || sizeof(SpeechChoiceFrame) == 0x18) ? 1 : -1];
    SpeechChoiceFrame *frame = (SpeechChoiceFrame *)__ob_rt_frame(pSS);

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->lineRoll = 2.0f * ScriptImports.Engine__Random();
        if (((volatile SpeechChoiceFrame *)frame)->lineRoll < 1.0f) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/SantaToHM/M02_STHM_01Santa");
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/SantaToHM/M02_STHM_02Santa");
        }
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_PlaySantaSpeech(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 lineRoll;
    } SpeechChoiceFrame;
    typedef char check_speech_choice_frame[(sizeof(void *) != 4 || sizeof(SpeechChoiceFrame) == 0x18) ? 1 : -1];
    SpeechChoiceFrame *frame = (SpeechChoiceFrame *)__ob_rt_frame(pSS);

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->lineRoll = ScriptImports.Engine__Random() * 5.0f;
        if (((volatile SpeechChoiceFrame *)frame)->lineRoll < 3.0f) {
            if (((volatile SpeechChoiceFrame *)frame)->lineRoll < 2.0f) {
                if (((volatile SpeechChoiceFrame *)frame)->lineRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/SantaSpeaks/M02_SS_01Santa");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/SantaSpeaks/M02_SS_02Santa");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/SantaSpeaks/M02_SS_03Santa");
            }
        } else {
            if (((volatile SpeechChoiceFrame *)frame)->lineRoll < 4.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/SantaSpeaks/M02_SS_04Santa");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/SantaSpeaks/M02_SS_05Santa");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Santa_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Santa_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Santa_HoldDrinkState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M02_M02_Santa_StaticImports(ScriptState *pSS) {
}

void M02_M02_Santa_Initialize(void) {
}

f32 M02_M02_Santa_HoldDrinkState_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M02_M02_Santa_HoldDrinkState_enter_Frame *frame;
    LocalVarEntry *child;
    M02_M02_Santa_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Santa_HoldDrinkState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_AttachItemToLeftHand_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_AttachItemToLeftHand_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        pScriptVariables->idleState = &M02_M02_Santa_HoldDrinkState;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->drinkItem;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 2:
        frame->attachResult = (frame->attachResult & 0xFE) | (((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Santa_HoldDrinkState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Santa_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideEntered = 1;
}

void M02_M02_Santa_HoldDrinkState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M02_M02_Santa_HoldDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M02_M02_Santa_HoldDrinkState_on_checkinsideenter(pSS, msg, pData);
        return;
    }
    M02_M02_Santa_HoldDrinkState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Santa_HoldDrinkState_run_Children;

f32 M02_M02_Santa_HoldDrinkState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 mirror;
        u8 pad15;
        u16 clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        u8 releaseFlags;
        u8 pad15[3];
        REF item;
        REF destination;
    } PlaceItemArguments;
    enum { CallFrameSize = sizeof(M02_M02_Santa_HoldDrinkState_run_Children),
        FlagReadyToDrink = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Santa_HoldDrinkState_run_Frame *frame = (M02_M02_Santa_HoldDrinkState_run_Frame *)pFrame;
    M02_M02_Santa_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 3.4f;
    case 2:
    case 3:
    case 4:
    case 6:
        if (!(vars->santaFlags & FlagReadyToDrink)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.5f;
        }
    case 7: {
        u16 clip = vars->drinkClip;
        volatile UpperBodyArguments *ub = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        ub->clip = clip;
        ub->mirror &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = ((uptr)vars->moveTarget);
        move->callback = NULL;
        move->moveFlags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 9: {
        REF item = vars->drinkItem;
        MoveArguments *prev = (MoveArguments *)pFrame->m_pNextVariables;
        volatile PlaceItemArguments *place = (volatile PlaceItemArguments *)prev;
        frame->moveResult = prev->moveResult;
        {
            volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *vargs = (volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *)place;
            vargs->item = item;
            vargs->destination = vars->dropTarget;
        }
        place->releaseFlags |= 1;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 10:
        vars->holdingDrink = 1;
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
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

void M02_M02_Santa_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Santa_UnpackStaticResources(ScriptState *pSS) {
}
