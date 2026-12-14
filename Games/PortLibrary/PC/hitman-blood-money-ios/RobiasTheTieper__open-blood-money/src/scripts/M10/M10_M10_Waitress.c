#include "openblood/decompiled.h"
#include "M10_M10_Levelcontrol.h"
#include "M10_M10_Civilian.h"
#include "Alllevels/Civilian.h"
#include "M10_M10_Afrikaaner.h"

#define M10_M10_WAITRESS_VARIABLES \
    M10_M10_CIVILIAN_VARIABLES \
    union { \
        u32 waitressFlags; \
        struct { \
            u8 flag294_0 : 1; \
            u8 gaveNote : 1; \
            u8 flag294_2 : 1; \
            u8 pendingNote : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF roomObj; \
    REF notifyTarget; \
    REF notePlacePos; \
    REF stationWaypoint; \
    REF afrikaaner; \
    REF activeNote; \
    REF dialogObj; \
    anim giveAnim; \
    anim takeAnim; \
    anim pointDirectionAnim; \
    anim talkAnim;

typedef struct {
    M10_M10_WAITRESS_VARIABLES
} M10_M10_Waitress_Variables;
typedef char check_m10_m10_waitress_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *state;
} M10_M10_Waitress_ChangeState_Frame;
typedef char check_m10_m10_waitress_changestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_ChangeState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seat;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_Frame;
typedef char check_m10_m10_waitress_playidleanimationrangeuntildialogueends_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 allowedInArea;
    u8 unknown15[3];
    u32 currenthitmansuit;
    u32 levelControlState;
} M10_M10_Waitress_IsLevelControlFlagSet_Frame;
typedef char check_m10_m10_waitress_islevelcontrolflagset_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_IsLevelControlFlagSet_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 isInside;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF box;
    REF position;
    v3 objectPosition;
} M10_M10_Waitress_IsObjectInsideBox_Frame;
typedef char check_m10_m10_waitress_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Waitress_RandomIntInRange_Frame;
typedef char check_m10_m10_waitress_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF levelControl;
} M10_M10_Waitress_UpdateActionAvailability_Frame;
typedef char check_m10_m10_waitress_updateactionavailability_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_UpdateActionAvailability_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 equipRes : 1;
            u8 unequipRes : 1;
            u8 checkRes : 1;
            u8 turnRes : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 dialogStart;
    REF noteItem;
    REF afrikaanerScript;
} M10_M10_Waitress_ServiceConversationState_run_Frame;
typedef char check_m10_m10_waitress_serviceconversationstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_ServiceConversationState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Waitress_WaitAtStationState_run_Frame;
typedef char check_m10_m10_waitress_waitatstationstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_WaitAtStationState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationRange_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationWithHandTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
extern const STATECONTROLLER Alllevels_Human_AttackTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Human_MakeActorVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SaveInterruptedState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartEatingBites_fc;
extern const STATECONTROLLER Alllevels_Human_ConsumeItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayWaitingIdle_fc;
extern const STATECONTROLLER Alllevels_Human_DropRightHandItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M10_M10_Civilian_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M10_M10_Civilian;
extern const STATECONTROLLER M10_M10_Civilian_root;
void M10_M10_Civilian_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M10_M10_Waitress_UpdateActionAvailability_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_ServiceConversationState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_ServiceConversationState_run_fc;
const STATECONTROLLER M10_M10_Waitress_ServiceConversationState;
const FUNCTIONCONTROLLER M10_M10_Waitress_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_WaitAtStationState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_WaitAtStationState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_WaitAtStationState_run_fc;
const STATECONTROLLER M10_M10_Waitress_WaitAtStationState;
const FUNCTIONCONTROLLER M10_M10_Waitress_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_IsLevelControlFlagSet_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_root_run_fc;
const STATECONTROLLER M10_M10_Waitress_root;
const FUNCTIONCONTROLLER M10_M10_Waitress_ChangeState_fc;
f32 M10_M10_Waitress_UpdateActionAvailability(ScriptState *pSS);
f32 M10_M10_Waitress_ServiceConversationState_destroy(ScriptState *pSS);
f32 M10_M10_Waitress_ServiceConversationState_run(ScriptState *pSS);
f32 M10_M10_Waitress_root_enter(ScriptState *pSS);
void M10_M10_Waitress_Imports(ScriptState *pSS);
f32 M10_M10_Waitress_WaitAtStationState_enter(ScriptState *pSS);
f32 M10_M10_Waitress_WaitAtStationState_destroy(ScriptState *pSS);
void M10_M10_Waitress_WaitAtStationState_on_m10_talk(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Waitress_WaitAtStationState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Waitress_WaitAtStationState_run(ScriptState *pSS);
f32 M10_M10_Waitress_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Waitress_IsLevelControlFlagSet(ScriptState *pSS);
f32 M10_M10_Waitress_IsObjectInsideBox(ScriptState *pSS);
void M10_M10_Waitress_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Waitress_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Waitress_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Waitress_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Waitress_on_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Waitress_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds(ScriptState *pSS);
f32 M10_M10_Waitress_root_run(ScriptState *pSS);
void M10_M10_Waitress_StaticImports(ScriptState *pSS);
void M10_M10_Waitress_Initialize(void);
f32 M10_M10_Waitress_ChangeState(ScriptState *pSS);
void M10_M10_Waitress_UnpackResources(ScriptState *pSS);
void M10_M10_Waitress_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Waitress_functions[] = {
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
    &M10_M10_Waitress_IsObjectInsideBox_fc,
    &M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_fc,
    &M10_M10_Waitress_UpdateActionAvailability_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Waitress_virtual_states[] = {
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
    &M10_M10_Waitress_ServiceConversationState,
};
const FUNCTIONCONTROLLER M10_M10_Waitress_UpdateActionAvailability_fc = { M10_M10_Waitress_UpdateActionAvailability, sizeof(M10_M10_Waitress_UpdateActionAvailability_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_UpdateActionAvailability_Frame, levelControl), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_ServiceConversationState_destroy_fc = { M10_M10_Waitress_ServiceConversationState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_ServiceConversationState_run_fc = { M10_M10_Waitress_ServiceConversationState_run, sizeof(M10_M10_Waitress_ServiceConversationState_run_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_ServiceConversationState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_root_enter_fc = { M10_M10_Waitress_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_WaitAtStationState_enter_fc = { M10_M10_Waitress_WaitAtStationState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_WaitAtStationState_destroy_fc = { M10_M10_Waitress_WaitAtStationState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_WaitAtStationState_run_fc = { M10_M10_Waitress_WaitAtStationState_run, sizeof(M10_M10_Waitress_WaitAtStationState_run_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_WaitAtStationState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_RandomIntInRange_fc = { M10_M10_Waitress_RandomIntInRange, sizeof(M10_M10_Waitress_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_IsLevelControlFlagSet_fc = { M10_M10_Waitress_IsLevelControlFlagSet, sizeof(M10_M10_Waitress_IsLevelControlFlagSet_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_IsLevelControlFlagSet_Frame, currenthitmansuit), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_IsObjectInsideBox_fc = { M10_M10_Waitress_IsObjectInsideBox, sizeof(M10_M10_Waitress_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_fc = { M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds, sizeof(M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_root_run_fc = { M10_M10_Waitress_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Waitress_ChangeState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Waitress_ChangeState_Frame, state), SC_MEMBER_END(M10_M10_Waitress_ChangeState_Frame, state), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Waitress_ChangeState_fc = { M10_M10_Waitress_ChangeState, sizeof(M10_M10_Waitress_ChangeState_Frame), 0, M10_M10_Waitress_ChangeState_fc_strings };
const STATECONTROLLER M10_M10_Waitress_root = { &M10_M10_Waitress_root_run_fc, &M10_M10_Waitress_root_enter_fc, 0, 0, M10_M10_Waitress_functions, 1, 6, &M10_M10_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Waitress_ServiceConversationState = { &M10_M10_Waitress_ServiceConversationState_run_fc, 0, &M10_M10_Waitress_ServiceConversationState_destroy_fc, 0, M10_M10_Waitress_functions, 2, 6, &M10_M10_Waitress_root, 0 };
const STATECONTROLLER M10_M10_Waitress_WaitAtStationState = { &M10_M10_Waitress_WaitAtStationState_run_fc, &M10_M10_Waitress_WaitAtStationState_enter_fc, &M10_M10_Waitress_WaitAtStationState_destroy_fc, M10_M10_Waitress_WaitAtStationState_messages, M10_M10_Waitress_functions, 2, 6, &M10_M10_Waitress_root, 0 };
static const SCRIPTIMPORT M10_M10_Waitress_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Waitress_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Waitress = {
    "M10_M10_Waitress",
    sizeof(M10_M10_Waitress_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Waitress_root,
    &__ob_script_M10_M10_Civilian,
    M10_M10_Waitress_virtual_states,
    M10_M10_Waitress_ProcessMessage,
    M10_M10_Waitress_Initialize,
    M10_M10_Waitress_statics,
    M10_M10_Waitress_Imports,
    M10_M10_Waitress_StaticImports,
    M10_M10_Waitress_UnpackResources,
    M10_M10_Waitress_UnpackStaticResources,
    M10_M10_Waitress_properties
};

f32 M10_M10_Waitress_UpdateActionAvailability(ScriptState *pSS) {
    enum {
        WAITRESS_ActionUsed = 1 << 1,
        WAITRESS_HitmanInsideArea = 1 << 2,
        WAITRESS_AtStation = 1 << 3
    };
    enum { LEVELCONTROL_WaitressActionAvailable = 0x20 };
    typedef struct {
        u32 beforeFlags;
        u32 flags;
    } LevelControlVariables;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Waitress_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Waitress_UpdateActionAvailability_Frame *frame = (M10_M10_Waitress_UpdateActionAvailability_Frame *)pFrame;
    const volatile M10_M10_Waitress_UpdateActionAvailability_Frame *saved = (const volatile M10_M10_Waitress_UpdateActionAvailability_Frame *)pFrame;
    ScriptState *levelControl;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->levelControl = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m10.m10_levelcontrol");
        levelControl = SF.GetAlienScriptState(saved->levelControl);
        if (levelControl == NULL) {
            return SC_TERMINATE;
        }
        if ((variables->waitressFlags & (WAITRESS_ActionUsed | WAITRESS_HitmanInsideArea | WAITRESS_AtStation)) == WAITRESS_AtStation && (((const LevelControlVariables *)levelControl->m_pScriptVariables)->flags & LEVELCONTROL_WaitressActionAvailable)) {
            SF.SendCommand(pSS->m_rThis, MSG_actionshow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        } else {
            SF.SendCommand(pSS->m_rThis, MSG_actionhide, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 2:
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Waitress_ServiceConversationState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Dialog__Stopdialog();
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    LocalVarEntry header;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M10_M10_Waitress_ChangeState_Frame M10_M10_Waitress_ChangeState;
    M10_M10_Waitress_IsObjectInsideBox_Frame M10_M10_Waitress_IsObjectInsideBox;
    M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_Frame M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds;
    M10_M10_Waitress_UpdateActionAvailability_Frame M10_M10_Waitress_UpdateActionAvailability;
} M10_M10_Waitress_ServiceConversationState_run_Children;

f32 M10_M10_Waitress_ServiceConversationState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 equipRes : 1;
        u8 unequipRes : 1;
        u8 checkRes : 1;
        u8 turnRes : 1;
        u8 : 4;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        f32 dialogStart;
        REF noteItem;
        REF afrikaanerScript;
    } WaitressFrame;
    typedef struct {
        u8 pad0[SC_MEMBER_OFFSET(M10_M10_Afrikaaner_Variables, importedRef2E0)];
        REF noteItem;
    } AfrikaanerExternalVars;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF firstRef;
        REF secondRef;
    } CheckPairArgs;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArgs;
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
        u8 header[sizeof(LocalVarEntry)];
        u8 flag0 : 1;
        u8 : 7;
    } FlagBitView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15;
        anim clip;
    } PlayUbArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 from;
        f32 speed;
        f32 to;
        anim clip;
    } AnimSegArgs;
    typedef struct {
        LocalVarEntry header;
        sptr waitSeconds;
    } WaitArgs;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } ChangeStateArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Waitress_ServiceConversationState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    M10_M10_Waitress_Variables *variables = pSS->m_pScriptVariables;
    WaitressFrame *frame = (WaitressFrame *)pFrame;
    volatile WaitressFrame *vframe = (volatile WaitressFrame *)pFrame;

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
    case 1: {
        volatile CheckPairArgs *args = (volatile CheckPairArgs *)pFrame->m_pNextVariables;
        args->firstRef = variables->roomObj;
        args->secondRef = variables->afrikaaner;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Waitress_IsObjectInsideBox_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframeBits->checkRes = ((const CheckPairArgs *)pFrame->m_pNextVariables)->status.result;
        if (vframeBits->checkRes) {
            frame->dialogStart = ScriptImports.Engine__Gettime();
            ScriptImports.Dialog__Startdialog(variables->dialogObj, pSS->m_rThis, "/M10/Dialogue/BarmaidGivesNote2/M10_BGN2_", "HM", "WCF");
        case 3:
        case 4:
        case 6:
            if (ScriptImports.Dialog__Isplaying() != 0 && !(ScriptImports.Engine__Gettime() >= vframe->dialogStart + 14.0f)) {
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                pFrame->m_lFunctionIndex = 6;
                return 0.0f;
            }
        case 7:
            ((volatile LookAtArgs *)pFrame->m_pNextVariables)->target = variables->afrikaaner;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 8: {
            volatile TurnArgs *args = (volatile TurnArgs *)pFrame->m_pNextVariables;
            args->target = variables->afrikaaner;
            ((volatile TurnFlagView *)args)->quickTurn = 1;
            ((volatile TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 9:
            vframeBits->turnRes = ((const TurnArgs *)pFrame->m_pNextVariables)->status.result;
            ((volatile LookAtArgs *)pFrame->m_pNextVariables)->target = variables->afrikaaner;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 10:
        case 11:
        case 12:
        case 14:
            if (ScriptImports.Dialog__Isplaying()) {
                if (__ob_rt_check_timeout(pSS, 13)) {
                    return 0.0f;
                }
            case 13:
                pFrame->m_lFunctionIndex = 14;
                return 0.0f;
            }
        case 15:
            ((volatile LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 16, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        } else {
            ScriptState *alien;
            frame->afrikaanerScript = SF.FindScriptStateByRef(variables->afrikaaner, "m10.m10_afrikaaner");
            alien = SF.GetAlienScriptState(vframe->afrikaanerScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            frame->noteItem = ((const AfrikaanerExternalVars *)alien->m_pScriptVariables)->noteItem;
            variables->activeNote = vframe->noteItem;
            ScriptImports.Dialog__Startdialogex(variables->dialogObj, pSS->m_rThis, "/M10/Dialogue/BarmaidGivesNote1/M10_BGN1_", "HM", "WCF", 1, 1, 1, 1, 0);
            {
                volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                args->clip = variables->talkAnim;
                ((volatile FlagBitView *)args)->flag0 = 0;
                __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
                return SC_CONTINUE;
            }
        case 17:
            frame->dialogStart = ScriptImports.Engine__Gettime();
        case 18:
        case 19:
        case 21:
            if (ScriptImports.Dialog__Isplaying() != 0 && !(ScriptImports.Engine__Gettime() >= vframe->dialogStart + 14.0f)) {
                if (__ob_rt_check_timeout(pSS, 20)) {
                    return 0.0f;
                }
            case 20:
                pFrame->m_lFunctionIndex = 21;
                return 0.0f;
            }
        case 22:
            __ob_rt_call(pSS, pFrame, 23, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
            return SC_CONTINUE;
        case 23: {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->takeAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 0.0f;
            args->to = 11.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 24, &M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_fc);
            return SC_CONTINUE;
        }
        case 24: {
            volatile CheckPairArgs *args = (volatile CheckPairArgs *)pFrame->m_pNextVariables;
            args->firstRef = pSS->m_rThis;
            args->secondRef = vframe->noteItem;
            __ob_rt_call(pSS, pFrame, 25, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        }
        case 25: {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            vframeBits->equipRes = ((const CheckPairArgs *)args)->status.result;
            args->clip = variables->takeAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 11.0f;
            args->to = -1.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 26, &M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_fc);
            return SC_CONTINUE;
        }
        case 26: {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->giveAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 0.0f;
            args->to = 22.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 27, &M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_fc);
            return SC_CONTINUE;
        }
        case 27: {
            volatile CheckPairArgs *args = (volatile CheckPairArgs *)pFrame->m_pNextVariables;
            args->firstRef = pSS->m_rThis;
            args->secondRef = vframe->noteItem;
            __ob_rt_call(pSS, pFrame, 28, &Alllevels_Human_DetachItemFromRightHand_fc);
            return SC_CONTINUE;
        }
        case 28:
            vframeBits->unequipRes = ((const CheckPairArgs *)pFrame->m_pNextVariables)->status.result;
            ScriptImports.Zgeom__Copyobjectposdir(variables->activeNote, variables->notePlacePos);
            {
                volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
                args->clip = variables->giveAnim;
                args->mode = ANIMCON_StopMatching;
                args->from = 22.0f;
                args->to = -1.0f;
                args->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 29, &M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_fc);
                return SC_CONTINUE;
            }
        case 29: {
            volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
            args->clip = variables->talkAnim;
            ((volatile FlagBitView *)args)->flag0 = 0;
            __ob_rt_call(pSS, pFrame, 30, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
            return SC_CONTINUE;
        }
        case 30:
        case 31:
        case 32:
        case 34:
            if (ScriptImports.Dialog__Isplaying()) {
                if (__ob_rt_check_timeout(pSS, 33)) {
                    return 0.0f;
                }
            case 33:
                pFrame->m_lFunctionIndex = 34;
                return 0.0f;
            }
        }
    case 16:
    case 35:
        __ob_rt_call(pSS, pFrame, 36, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 36:
        variables->gaveNote = 1;
        variables->pendingNote = 0;
        __ob_rt_call(pSS, pFrame, 37, &M10_M10_Waitress_UpdateActionAvailability_fc);
        return SC_CONTINUE;
    case 37:
        SF.SendScriptCommand(variables->notifyTarget, MSG_m10_triggerdrunkmandrink, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 38)) {
            return 0.0f;
        }
    case 38:
        ((volatile WaitArgs *)pFrame->m_pNextVariables)->waitSeconds = 0;
        __ob_rt_call(pSS, pFrame, 39, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 39:
        ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M10_M10_Waitress_WaitAtStationState;
        __ob_rt_call(pSS, pFrame, 40, &M10_M10_Waitress_ChangeState_fc);
        return SC_CONTINUE;
    case 40:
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

f32 M10_M10_Waitress_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Waitress_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag294_0 = 1;
        pScriptVariables->flag294_2 = 0;
        pScriptVariables->pendingNote = 0;
        pScriptVariables->gaveNote = 0;
        pScriptVariables->takeAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/PickUp_Keycard");
        pScriptVariables->giveAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Give_Keycard");
        pScriptVariables->talkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Talk_Listen/Talk_01");
        pScriptVariables->pointDirectionAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
        ScriptImports.Silevelcontrol__Subscribehitmanchangeclothes(pSS->m_rThis);
        pScriptVariables->idleState = &M10_M10_Waitress_WaitAtStationState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Waitress_Imports(ScriptState *pSS) {
    M10_M10_Waitress_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->stationWaypoint, sizeof(pScriptVariables->stationWaypoint));
    SF.Input(&pScriptVariables->dialogObj, sizeof(pScriptVariables->dialogObj));
    SF.Input(&pScriptVariables->afrikaaner, sizeof(pScriptVariables->afrikaaner));
    SF.Input(&pScriptVariables->roomObj, sizeof(pScriptVariables->roomObj));
    SF.Input(&pScriptVariables->notePlacePos, sizeof(pScriptVariables->notePlacePos));
    SF.Input(&pScriptVariables->notifyTarget, sizeof(pScriptVariables->notifyTarget));
}

f32 M10_M10_Waitress_WaitAtStationState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Waitress_WaitAtStationState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Waitress_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Waitress_UpdateActionAvailability_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Waitress_UpdateActionAvailability_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->pendingNote = 0;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Waitress_UpdateActionAvailability_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Waitress_WaitAtStationState_on_m10_talk(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Waitress_ServiceConversationState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Waitress_WaitAtStationState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_talk:
        M10_M10_Waitress_WaitAtStationState_on_m10_talk(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M10_M10_Waitress_UpdateActionAvailability_Frame M10_M10_Waitress_UpdateActionAvailability;
} M10_M10_Waitress_WaitAtStationState_run_Children;

f32 M10_M10_Waitress_WaitAtStationState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_WaitAtStationState_run_Frame *frame;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Waitress_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_WaitAtStationState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Waitress_WaitAtStationState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Waitress_WaitAtStationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->stationWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        pScriptVariables->waitressFlags |= 8;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Waitress_UpdateActionAvailability_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M10_M10_Waitress_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Waitress_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Waitress_RandomIntInRange_Frame *)pFrame;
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

f32 M10_M10_Waitress_IsLevelControlFlagSet(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_IsLevelControlFlagSet_Frame *frame;
    const volatile M10_M10_Waitress_IsLevelControlFlagSet_Frame *vframe;
    ScriptState *alien;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_IsLevelControlFlagSet_Frame *)pFrame;
    vframe = (const volatile M10_M10_Waitress_IsLevelControlFlagSet_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->currenthitmansuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        frame->levelControlState = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m10.m10_levelcontrol");
        alien = SF.GetAlienScriptState(vframe->levelControlState);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (((M10_M10_Levelcontrol_Variables *)alien->m_pScriptVariables)->levelFlags & 0x100) {
            frame->allowedInArea = 1;
            break;
        }
        frame->allowedInArea = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Waitress_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Waitress_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Waitress_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->position);
        *(u8 *)&frame->isInside = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Waitress_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    enum {
        WAITRESS_ActionUsed = 1 << 1,
        WAITRESS_HitmanInsideArea = 1 << 2,
        WAITRESS_AtStation = 1 << 3
    };
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M10_M10_Waitress_Variables, waitressFlags)];
        volatile u32 flags;
    } WaitressVariables;
    typedef char check_waitress_variables[(sizeof(void *) != 4 || sizeof(WaitressVariables) == 0x298) ? 1 : -1];
    typedef struct {
        REF visible;
        u32 flags;
        u32 attackFlags;
    } ObjectVisibleMessage;
    typedef struct {
        LocalVarEntry header;
        REF levelControl;
    } ActionFrame;
    typedef char check_action_frame[(sizeof(void *) != 4 || sizeof(ActionFrame) == 0x18) ? 1 : -1];
    WaitressVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ActionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    variables->flags |= WAITRESS_HitmanInsideArea;
    __ob_rt_call(pSS, frame, 4, &M10_M10_Waitress_UpdateActionAvailability_fc);
    if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
        ZSC_EVENT event;
        ObjectVisibleMessage visibility;
        REF self;

        event.zmsg = MSG_objectvisible;
        event.pData = &visibility;
        visibility.visible = Alllevels_Perceptionconverter_savedHitman;
        visibility.flags = 0;
        visibility.attackFlags = 0;
        self = pSS->m_rThis;
        SF.SendCommand(self, event.zmsg, event.pData, self);
    }
    SF.Free(frame);
}

void M10_M10_Waitress_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    M10_M10_Waitress_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Waitress_UpdateActionAvailability_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->flag294_2 = 0;
    __ob_rt_call(pSS, callFrame, 5, &M10_M10_Waitress_UpdateActionAvailability_fc);
    SF.Free(callFrame);
}

void M10_M10_Waitress_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Waitress_UpdateActionAvailability_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 8, &M10_M10_Waitress_UpdateActionAvailability_fc);
    SF.Free(callFrame);
}

void M10_M10_Waitress_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { VISIBLE_InUnallowedZone = 0x8000000 };
    enum {
        WAITRESS_ActionUsed = 1 << 1,
        WAITRESS_HitmanInsideArea = 1 << 2,
        WAITRESS_AtStation = 1 << 3
    };
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M10_M10_Waitress_Variables, waitressFlags)];
        volatile u32 flags;
    } WaitressVariables;
    typedef char check_waitress_variables[(sizeof(void *) != 4 || sizeof(WaitressVariables) == 0x298) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s8 allowedInArea;
        u8 padding[3];
        REF currentSuit;
        REF levelControl;
    } AreaCheckFrame;
    typedef char check_area_check_frame[(sizeof(void *) != 4 || sizeof(AreaCheckFrame) == 0x20) ? 1 : -1];
    typedef struct {
        REF visible;
        u32 flags;
        u32 attackFlags;
    } ObjectVisibleMessage;
    const WaitressVariables *variables = pSS->m_pScriptVariables;
    M10_M10_Waitress_IsLevelControlFlagSet_Frame *frame = SF.Alloc(sizeof(AreaCheckFrame));
    ObjectVisibleMessage *visibility = pData;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (visibility->visible == Alllevels_Perceptionconverter_savedHitman && !(visibility->flags & VISIBLE_InUnallowedZone)) {
        volatile u8 allowedInArea;
        __ob_rt_call(pSS, &frame->header, 6, &M10_M10_Waitress_IsLevelControlFlagSet_fc);
        allowedInArea = frame->allowedInArea;
        if ((variables->flags & WAITRESS_HitmanInsideArea) && !allowedInArea) {
            visibility->flags |= VISIBLE_InUnallowedZone;
        }
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *parent = creator->m_pParentCreator;
        void (*processMessage)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (processMessage != NULL) {
            processMessage(pSS, msg, pData);
            break;
        }
    }
    SF.Free(frame);
}

void M10_M10_Waitress_on_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { VISIBLE_InUnallowedZone = 0x8000000 };
    enum {
        WAITRESS_ActionUsed = 1 << 1,
        WAITRESS_HitmanInsideArea = 1 << 2,
        WAITRESS_AtStation = 1 << 3
    };
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M10_M10_Waitress_Variables, waitressFlags)];
        volatile u32 flags;
    } WaitressVariables;
    typedef char check_waitress_variables[(sizeof(void *) != 4 || sizeof(WaitressVariables) == 0x298) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s8 allowedInArea;
        u8 padding[3];
        REF currentSuit;
        REF levelControl;
    } AreaCheckFrame;
    typedef char check_area_check_frame[(sizeof(void *) != 4 || sizeof(AreaCheckFrame) == 0x20) ? 1 : -1];
    typedef struct {
        REF visible;
        u32 flags;
        u32 attackFlags;
    } ObjectVisibleMessage;
    const WaitressVariables *variables = pSS->m_pScriptVariables;
    M10_M10_Waitress_IsLevelControlFlagSet_Frame *frame = SF.Alloc(sizeof(AreaCheckFrame));
    ObjectVisibleMessage *visibility = pData;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (visibility->visible == Alllevels_Perceptionconverter_savedHitman && !(visibility->flags & VISIBLE_InUnallowedZone)) {
        volatile u8 allowedInArea;
        __ob_rt_call(pSS, &frame->header, 7, &M10_M10_Waitress_IsLevelControlFlagSet_fc);
        allowedInArea = frame->allowedInArea;
        if ((variables->flags & WAITRESS_HitmanInsideArea) && !allowedInArea) {
            visibility->flags |= VISIBLE_InUnallowedZone;
        }
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *parent = creator->m_pParentCreator;
        void (*processMessage)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (processMessage != NULL) {
            processMessage(pSS, msg, pData);
            break;
        }
    }
    SF.Free(frame);
}

void M10_M10_Waitress_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hitmanchangeclothes:
        M10_M10_Waitress_on_hitmanchangeclothes(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        M10_M10_Waitress_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_objectvisibleupdate:
        M10_M10_Waitress_on_objectvisibleupdate(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M10_M10_Waitress_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M10_M10_Waitress_on_checkinsideenter(pSS, msg, pData);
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

f32 M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    const volatile M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Waitress_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Waitress_PlayIdleAnimationRangeUntilDialogueEnds_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *playback = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)next;
            playback->clip = vframe->clip;
            playback->playbackMode = vframe->seat;
            playback->from = vframe->from;
            playback->to = vframe->to;
            playback->speed = vframe->speed;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
        return SC_CONTINUE;
    case 2:
        if (pScriptVariables->idleAnimation != 0) {
        case 3:
        case 4:
        case 6:
            if (!(pScriptVariables->status & BASEFUNC_STATUS_LINK_ANIM_ENDED) && ScriptImports.Dialog__Isplaying() != 0) {
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                pFrame->m_lFunctionIndex = 6;
                return 0.0f;
            } else {
            case 7:
resume_case_7:
                if (!(pScriptVariables->status & BASEFUNC_STATUS_LINK_ANIM_ENDED)) {
                    ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
                }
                break;
            }
        }
        goto resume_case_7;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Waitress_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Waitress_root_enter_fc);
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

void M10_M10_Waitress_StaticImports(ScriptState *pSS) {
}

void M10_M10_Waitress_Initialize(void) {
}

f32 M10_M10_Waitress_ChangeState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Waitress_ChangeState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Waitress_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Waitress_ChangeState_Frame *)pFrame;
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

void M10_M10_Waitress_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Waitress_UnpackStaticResources(ScriptState *pSS) {
}
