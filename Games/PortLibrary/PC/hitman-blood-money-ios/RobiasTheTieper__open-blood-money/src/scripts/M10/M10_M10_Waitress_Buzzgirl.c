#include "openblood/decompiled.h"
#include "M10_M10_Civilian.h"
#include "Alllevels/Civilian.h"

#define M10_M10_WAITRESS_BUZZGIRL_VARIABLES \
    M10_M10_CIVILIAN_VARIABLES \
    union { \
        u32 flags294; \
        struct { \
            u8 flag294_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 station; \
    REF target3; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    followUpState; \
    REF approachPoint1; \
    REF approachPoint2; \
    REF approachPoint3; \
    REF approachPoint4; \
    REF tray; \
    REF trayItems; \
    REF itemList1; \
    REF itemList2; \
    REF itemList3; \
    REF itemList4; \
    anim pickupClip; \
    anim putOnTrayClip;

typedef struct {
    M10_M10_WAITRESS_BUZZGIRL_VARIABLES
} M10_M10_Waitress_Buzzgirl_Variables;
typedef char check_m10_m10_waitress_buzzgirl_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_Variables) == 0x2d0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[3];
    s32 count;
} M10_M10_Waitress_Buzzgirl_ClearTrayItems_Frame;
typedef char check_m10_m10_waitress_buzzgirl_cleartrayitems_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_ClearTrayItems_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF items;
    union {
        u32 callFlags;
        struct {
            u8 tookItem : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 initialCount;
    s32 keyframe;
    REF item;
} M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Frame;
typedef char check_m10_m10_waitress_buzzgirl_collectitemontotray_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 nr;
} M10_M10_Waitress_Buzzgirl_DisableItemPickups_Frame;
typedef char check_m10_m10_waitress_buzzgirl_disableitempickups_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_DisableItemPickups_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_Frame;
typedef char check_m10_m10_waitress_buzzgirl_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Waitress_Buzzgirl_RandomIntInRange_Frame;
typedef char check_m10_m10_waitress_buzzgirl_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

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
} M10_M10_Waitress_Buzzgirl_root_enter_Frame;
typedef char check_m10_m10_waitress_buzzgirl_root_enter_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstApproachResult;
    s32 secondApproachResult;
    s32 thirdApproachResult;
    s32 fourthApproachResult;
} M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_Frame;
typedef char check_m10_m10_waitress_buzzgirl_collecttrayitemsstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_Frame;
typedef char check_m10_m10_waitress_buzzgirl_walktotargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_Frame;
typedef char check_m10_m10_waitress_buzzgirl_delivertrayitemsstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER M10_M10_Civilian_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M10_M10_Civilian;
extern const STATECONTROLLER M10_M10_Civilian_root;
void M10_M10_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_fc;
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_CollectTrayItemsState;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_WalkToTargetState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_fc;
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_WalkToTargetState;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_ClearTrayItems_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_fc;
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_StandAmbientState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_StandAmbientState_run_fc;
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_StandAmbientState;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_DisableItemPickups_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_root_run_fc;
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_root;
f32 M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_enter(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_WalkToTargetState_enter(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_WalkToTargetState_run(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_root_enter(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_ClearTrayItems(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_enter(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_CollectItemOntoTray(ScriptState *pSS);
void M10_M10_Waitress_Buzzgirl_Imports(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_StandAmbientState_enter(ScriptState *pSS);
void M10_M10_Waitress_Buzzgirl_StandAmbientState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Waitress_Buzzgirl_StandAmbientState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Waitress_Buzzgirl_StandAmbientState_run(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_DisableItemPickups(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_IsObjectInsideBox(ScriptState *pSS);
f32 M10_M10_Waitress_Buzzgirl_root_run(ScriptState *pSS);
void M10_M10_Waitress_Buzzgirl_StaticImports(ScriptState *pSS);
void M10_M10_Waitress_Buzzgirl_Initialize(void);
void M10_M10_Waitress_Buzzgirl_UnpackResources(ScriptState *pSS);
void M10_M10_Waitress_Buzzgirl_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Waitress_Buzzgirl_functions[] = {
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
    &M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_fc,
    &M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_fc,
    &M10_M10_Waitress_Buzzgirl_ClearTrayItems_fc,
};
static const STATECONTROLLER *const M10_M10_Waitress_Buzzgirl_virtual_states[] = {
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
    &M10_M10_Waitress_Buzzgirl_CollectTrayItemsState,
    &M10_M10_Waitress_Buzzgirl_WalkToTargetState,
};
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_enter_fc = { M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_fc = { M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run, sizeof(M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_Frame, firstApproachResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_WalkToTargetState_enter_fc = { M10_M10_Waitress_Buzzgirl_WalkToTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_fc = { M10_M10_Waitress_Buzzgirl_WalkToTargetState_run, sizeof(M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_root_enter_fc = { M10_M10_Waitress_Buzzgirl_root_enter, sizeof(M10_M10_Waitress_Buzzgirl_root_enter_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_Buzzgirl_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_enter_fc = { M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_ClearTrayItems_fc = { M10_M10_Waitress_Buzzgirl_ClearTrayItems, sizeof(M10_M10_Waitress_Buzzgirl_ClearTrayItems_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_Buzzgirl_ClearTrayItems_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_fc = { M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run, sizeof(M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_fc = { M10_M10_Waitress_Buzzgirl_CollectItemOntoTray, sizeof(M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_StandAmbientState_enter_fc = { M10_M10_Waitress_Buzzgirl_StandAmbientState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_StandAmbientState_run_fc = { M10_M10_Waitress_Buzzgirl_StandAmbientState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_DisableItemPickups_fc = { M10_M10_Waitress_Buzzgirl_DisableItemPickups, sizeof(M10_M10_Waitress_Buzzgirl_DisableItemPickups_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_Buzzgirl_DisableItemPickups_Frame, nr), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_RandomIntInRange_fc = { M10_M10_Waitress_Buzzgirl_RandomIntInRange, sizeof(M10_M10_Waitress_Buzzgirl_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_Buzzgirl_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_fc = { M10_M10_Waitress_Buzzgirl_IsObjectInsideBox, sizeof(M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Waitress_Buzzgirl_root_run_fc = { M10_M10_Waitress_Buzzgirl_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_root = { &M10_M10_Waitress_Buzzgirl_root_run_fc, &M10_M10_Waitress_Buzzgirl_root_enter_fc, 0, 0, M10_M10_Waitress_Buzzgirl_functions, 1, 6, &M10_M10_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_CollectTrayItemsState = { &M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_fc, &M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_enter_fc, 0, 0, M10_M10_Waitress_Buzzgirl_functions, 2, 6, &M10_M10_Waitress_Buzzgirl_root, 0 };
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_WalkToTargetState = { &M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_fc, &M10_M10_Waitress_Buzzgirl_WalkToTargetState_enter_fc, 0, 0, M10_M10_Waitress_Buzzgirl_functions, 2, 6, &M10_M10_Waitress_Buzzgirl_root, 0 };
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState = { &M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_fc, &M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_enter_fc, 0, 0, M10_M10_Waitress_Buzzgirl_functions, 2, 6, &M10_M10_Waitress_Buzzgirl_root, 0 };
const STATECONTROLLER M10_M10_Waitress_Buzzgirl_StandAmbientState = { &M10_M10_Waitress_Buzzgirl_StandAmbientState_run_fc, &M10_M10_Waitress_Buzzgirl_StandAmbientState_enter_fc, 0, M10_M10_Waitress_Buzzgirl_StandAmbientState_messages, M10_M10_Waitress_Buzzgirl_functions, 2, 6, &M10_M10_Waitress_Buzzgirl_root, 0 };
static const SCRIPTIMPORT M10_M10_Waitress_Buzzgirl_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Waitress_Buzzgirl_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Waitress_Buzzgirl = {
    "M10_M10_Waitress_Buzzgirl",
    sizeof(M10_M10_Waitress_Buzzgirl_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Waitress_Buzzgirl_root,
    &__ob_script_M10_M10_Civilian,
    M10_M10_Waitress_Buzzgirl_virtual_states,
    0,
    M10_M10_Waitress_Buzzgirl_Initialize,
    M10_M10_Waitress_Buzzgirl_statics,
    M10_M10_Waitress_Buzzgirl_Imports,
    M10_M10_Waitress_Buzzgirl_StaticImports,
    M10_M10_Waitress_Buzzgirl_UnpackResources,
    M10_M10_Waitress_Buzzgirl_UnpackStaticResources,
    M10_M10_Waitress_Buzzgirl_properties
};

f32 M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M10_M10_Waitress_Buzzgirl_CollectTrayItemsState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Frame M10_M10_Waitress_Buzzgirl_CollectItemOntoTray;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_Children;

f32 M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run(ScriptState *pSS) {
    enum { TrayCapacity = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Waitress_Buzzgirl_Variables *variables = pSS->m_pScriptVariables;
    volatile M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_Frame *frame = (volatile M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_Frame *)pFrame;
    LocalVarEntry *allocated;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach;
    s32 resumeIndex;
    s32 approachResult;
    REF items;

resume:
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Waitress_Buzzgirl_CollectTrayItemsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zlist__Getcount(variables->trayItems) >= TrayCapacity) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        switch (variables->station) {
        case 0:
            approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            approach->target = variables->approachPoint1;
            approach->followUp = NULL;
            approach->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 1:
            approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            approach->target = variables->approachPoint2;
            approach->followUp = NULL;
            approach->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            approach->target = variables->approachPoint3;
            approach->followUp = NULL;
            approach->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 3:
            approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            approach->target = variables->approachPoint4;
            approach->followUp = NULL;
            approach->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (ScriptImports.Zlist__Getcount(variables->trayItems) > 0) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 11:;
        } else {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Waitress_Buzzgirl_WalkToTargetState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 12:;
        }
    case 4:
    case 6:
    case 8:
    case 10:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 3:
        approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        items = variables->itemList1;
        frame->firstApproachResult = approachResult;
        ((volatile M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Frame *)pFrame->m_pNextVariables)->items = items;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_fc);
        return SC_CONTINUE;
    case 5:
        approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        items = variables->itemList2;
        frame->secondApproachResult = approachResult;
        ((volatile M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Frame *)pFrame->m_pNextVariables)->items = items;
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_fc);
        return SC_CONTINUE;
    case 7:
        approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        items = variables->itemList3;
        frame->thirdApproachResult = approachResult;
        ((volatile M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Frame *)pFrame->m_pNextVariables)->items = items;
        __ob_rt_call(pSS, pFrame, 8, &M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_fc);
        return SC_CONTINUE;
    case 9:
        approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        items = variables->itemList4;
        frame->fourthApproachResult = approachResult;
        ((volatile M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Frame *)pFrame->m_pNextVariables)->items = items;
        __ob_rt_call(pSS, pFrame, 10, &M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Waitress_Buzzgirl_WalkToTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M10_M10_Waitress_Buzzgirl_WalkToTargetState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_Children;

f32 M10_M10_Waitress_Buzzgirl_WalkToTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_Frame *frame;
    LocalVarEntry *child;
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Waitress_Buzzgirl_WalkToTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M10_M10_Waitress_Buzzgirl_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->target3;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

typedef union {
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    LocalVarEntry header;
    M10_M10_Waitress_Buzzgirl_DisableItemPickups_Frame M10_M10_Waitress_Buzzgirl_DisableItemPickups;
} M10_M10_Waitress_Buzzgirl_root_enter_Children;

f32 M10_M10_Waitress_Buzzgirl_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_root_enter_Frame *frame;
    LocalVarEntry *child;
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_Buzzgirl_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Waitress_Buzzgirl_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Waitress_Buzzgirl_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->station = 0;
        pScriptVariables->flag294_0 = 1;
        pScriptVariables->pickupClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Picup_75_Right_Tray");
        pScriptVariables->putOnTrayClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Put_On_Tray");
        ScriptImports.Zlist__Clear(pScriptVariables->trayItems);
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Waitress_Buzzgirl_DisableItemPickups_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->tray;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        frame->attachResultFlags = (frame->attachResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = &M10_M10_Waitress_Buzzgirl_StandAmbientState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Waitress_Buzzgirl_ClearTrayItems(ScriptState *pSS) {
    Alllevels_Human_AttachItemToRightHand_Frame *next;
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_ClearTrayItems_Frame *frame;
    volatile M10_M10_Waitress_Buzzgirl_ClearTrayItems_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_Buzzgirl_ClearTrayItems_Frame *)pFrame;
    vframe = (volatile M10_M10_Waitress_Buzzgirl_ClearTrayItems_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_AttachItemToRightHand_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_AttachItemToRightHand_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->count = ScriptImports.Zlist__Getcount(pScriptVariables->trayItems);
    case 2:
    case 5:
check_remaining_tray_items:
        if (vframe->count > 0) {
            pSS->m_Flags |= SC_KEEP_RUNNING;
            ScriptImports.Item__Removeitemfromcontainer(ScriptImports.Zlist__Getref(pScriptVariables->trayItems, vframe->count - 1), pScriptVariables->tray);
            next = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
            next->actor = pSS->m_rThis;
            next->item = ScriptImports.Zlist__Getref(pScriptVariables->trayItems, vframe->count - 1);
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        vframe->callResult = (frame->callResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zlist__Remove(pScriptVariables->trayItems, ScriptImports.Zlist__Getref(pScriptVariables->trayItems, vframe->count - 1));
        ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    case 4:
        frame->count = vframe->count - 1;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto check_remaining_tray_items;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Waitress_Buzzgirl_ClearTrayItems_Frame M10_M10_Waitress_Buzzgirl_ClearTrayItems;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_Children;

f32 M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_Frame *frame;
    LocalVarEntry *child;
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Waitress_Buzzgirl_DeliverTrayItemsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zlist__Getcount(pScriptVariables->trayItems) > 0) {
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = (uptr)pScriptVariables->followUpState;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Waitress_Buzzgirl_ClearTrayItems_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Waitress_Buzzgirl_CollectTrayItemsState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Children;

f32 M10_M10_Waitress_Buzzgirl_CollectItemOntoTray(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF items;
        u8 tookItem : 1;
        u8 padding[3];
        s32 initialCount;
        s32 keyframe;
        REF item;
    } CollectFrame;
    typedef struct {
        LocalVarEntry header;
        u8 tookItem : 1;
        u8 padding[3];
        REF actor;
        REF item;
    } TakeItemArguments;
    typedef char check_collect_frames[(sizeof(void *) != 4 ||
                                          (sizeof(CollectFrame) == 0x28 && sizeof(TakeItemArguments) == 0x20))
            ? 1
            : -1];
    enum { NoPickupKeyframe = -1,
        DefaultPickupKeyframe = 21,
        TrayCapacity = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Waitress_Buzzgirl_Variables *variables = pSS->m_pScriptVariables;
    volatile CollectFrame *frame = (volatile CollectFrame *)pFrame;
    LocalVarEntry *allocated;
    volatile ScriptAnimationSegmentFrame *playback;
    TakeItemArguments *take;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Waitress_Buzzgirl_CollectItemOntoTray_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->perception.level = eInterestlevel_Interesting;
        frame->initialCount = ScriptImports.Zlist__Getcount(frame->items);
    case 2:
    case 3:
nextItem:
        if (ScriptImports.Zlist__Getcount(variables->trayItems) < TrayCapacity && ScriptImports.Zlist__Getcount(frame->items) != 0) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            frame->item = ScriptImports.Zlist__Getref(frame->items, ScriptImports.Zlist__Getcount(frame->items) - 1);
            frame->keyframe = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->pickupClip, eMeta_PICKUP);
            if (frame->keyframe == NoPickupKeyframe) {
                frame->keyframe = DefaultPickupKeyframe;
            }
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
            playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            playback->clip = variables->pickupClip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = frame->keyframe;
            playback->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        } else {
        case 10:
            if (ScriptImports.Zlist__Getcount(frame->items) == 0) {
                variables->station++;
            }
            variables->perception.level = eInterestlevel_Neutral;
            break;
        }
    case 5:
        take = (TakeItemArguments *)pFrame->m_pNextVariables;
        take->actor = pSS->m_rThis;
        take->item = frame->item;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 6:
        frame->tookItem = ((const TakeItemArguments *)pFrame->m_pNextVariables)->tookItem;
        ScriptImports.Zlist__Remove(frame->items, frame->item);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->pickupClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = frame->keyframe;
        playback->to = 38.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 7:
        frame->keyframe = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->putOnTrayClip, eMeta_PICKUP);
        if (frame->keyframe == NoPickupKeyframe) {
            frame->keyframe = DefaultPickupKeyframe;
        }
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->putOnTrayClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = frame->keyframe;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 8:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ScriptImports.Item__Insertitemincontainer(frame->item, variables->tray);
        ScriptImports.Zlist__Add(variables->trayItems, frame->item);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->putOnTrayClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = frame->keyframe;
        playback->to = 32.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 9:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        goto nextItem;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Waitress_Buzzgirl_Imports(ScriptState *pSS) {
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->tray, sizeof(pScriptVariables->tray));
    SF.Input(&pScriptVariables->approachPoint1, sizeof(pScriptVariables->approachPoint1));
    SF.Input(&pScriptVariables->approachPoint2, sizeof(pScriptVariables->approachPoint2));
    SF.Input(&pScriptVariables->approachPoint3, sizeof(pScriptVariables->approachPoint3));
    SF.Input(&pScriptVariables->approachPoint4, sizeof(pScriptVariables->approachPoint4));
    SF.Input(&pScriptVariables->itemList1, sizeof(pScriptVariables->itemList1));
    SF.Input(&pScriptVariables->itemList2, sizeof(pScriptVariables->itemList2));
    SF.Input(&pScriptVariables->itemList3, sizeof(pScriptVariables->itemList3));
    SF.Input(&pScriptVariables->itemList4, sizeof(pScriptVariables->itemList4));
    SF.Input(&pScriptVariables->trayItems, sizeof(pScriptVariables->trayItems));
    SF.Input(&pScriptVariables->followUpState, sizeof(pScriptVariables->followUpState));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
}

f32 M10_M10_Waitress_Buzzgirl_StandAmbientState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M10_M10_Waitress_Buzzgirl_StandAmbientState;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Waitress_Buzzgirl_StandAmbientState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Waitress_Buzzgirl_CollectTrayItemsState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Waitress_Buzzgirl_StandAmbientState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M10_M10_Waitress_Buzzgirl_StandAmbientState_on_checkinsideenter(pSS, msg, pData);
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

f32 M10_M10_Waitress_Buzzgirl_StandAmbientState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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

f32 M10_M10_Waitress_Buzzgirl_DisableItemPickups(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M10_M10_Waitress_Buzzgirl_DisableItemPickups_Frame *vframe;
    M10_M10_Waitress_Buzzgirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Waitress_Buzzgirl_DisableItemPickups_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->nr = 0;
        for (;;) {
        case 2:
        case 4:
            if (vframe->nr >= ScriptImports.Zlist__Getcount(pScriptVariables->itemList1)) {
                break;
            }
            ScriptImports.Item__Enablepickup(ScriptImports.Zlist__Getref(pScriptVariables->itemList1, vframe->nr), 0);
        case 3:
            vframe->nr++;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        vframe->nr = 0;
        for (;;) {
        case 6:
        case 8:
            if (vframe->nr >= ScriptImports.Zlist__Getcount(pScriptVariables->itemList2)) {
                break;
            }
            ScriptImports.Item__Enablepickup(ScriptImports.Zlist__Getref(pScriptVariables->itemList2, vframe->nr), 0);
        case 7:
            vframe->nr++;
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        }
    case 9:
        vframe->nr = 0;
        for (;;) {
        case 10:
        case 12:
            if (vframe->nr >= ScriptImports.Zlist__Getcount(pScriptVariables->itemList3)) {
                break;
            }
            ScriptImports.Item__Enablepickup(ScriptImports.Zlist__Getref(pScriptVariables->itemList3, vframe->nr), 0);
        case 11:
            vframe->nr++;
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        }
    case 13:
        vframe->nr = 0;
        for (;;) {
        case 14:
        case 16:
            if (vframe->nr >= ScriptImports.Zlist__Getcount(pScriptVariables->itemList4)) {
                return __ob_rt_return(pSS);
            }
            ScriptImports.Item__Enablepickup(ScriptImports.Zlist__Getref(pScriptVariables->itemList4, vframe->nr), 0);
        case 15:
            vframe->nr++;
            if (__ob_rt_check_timeout(pSS, 16)) {
                return 0.0f;
            }
        }
    case 17:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Waitress_Buzzgirl_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Waitress_Buzzgirl_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_Buzzgirl_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Waitress_Buzzgirl_RandomIntInRange_Frame *)pFrame;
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

f32 M10_M10_Waitress_Buzzgirl_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Waitress_Buzzgirl_IsObjectInsideBox_Frame *)pFrame;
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

f32 M10_M10_Waitress_Buzzgirl_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M10_M10_Waitress_Buzzgirl_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Waitress_Buzzgirl_root_enter_fc);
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

void M10_M10_Waitress_Buzzgirl_StaticImports(ScriptState *pSS) {
}

void M10_M10_Waitress_Buzzgirl_Initialize(void) {
}

void M10_M10_Waitress_Buzzgirl_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Waitress_Buzzgirl_UnpackStaticResources(ScriptState *pSS) {
}
