#include "openblood/decompiled.h"
#include "M10_M10_Civilian.h"
#include "Alllevels/Civilian.h"

#define M10_M10_BARTENDER_VARIABLES \
    M10_M10_CIVILIAN_VARIABLES \
    union { \
        u32 flags294; \
        struct { \
            u8 hitmanInsideBar : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 unknown298; \
    s32 entryCount; \
    REF servePos; \
    REF bottlePlacePos; \
    REF glassPlacePos; \
    REF clothPlacePos; \
    s32 entries[5]; \
    REF shakerItem; \
    REF barPoint; \
    REF bottleItem; \
    REF glassItem; \
    REF clothItem; \
    anim barAnim; \
    anim shakeAnim; \
    anim pourAnim; \
    anim wipeAnim; \
    REF servingSuits; \
    REF spotList;

typedef struct {
    M10_M10_BARTENDER_VARIABLES
} M10_M10_Bartender_Variables;
typedef char check_m10_m10_bartender_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Bartender_Variables) == 0x2e8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 entry;
} M10_M10_Bartender_AppendEntry_Frame;
typedef char check_m10_m10_bartender_appendentry_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bartender_AppendEntry_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 inside;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Bartender_IsObjectInsideBox_Frame;
typedef char check_m10_m10_bartender_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bartender_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 wearingServingSuit;
    u8 unknown15[3];
    s32 index;
    REF currentSuit;
} M10_M10_Bartender_IsWearingServingSuit_Frame;
typedef char check_m10_m10_bartender_iswearingservingsuit_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bartender_IsWearingServingSuit_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minVal;
    s32 maxVal;
    s32 randomValue;
} M10_M10_Bartender_RandomIntInRange_Frame;
typedef char check_m10_m10_bartender_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bartender_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 equipShaker : 1;
            u8 unequipShaker : 1;
            u8 equipCloth : 1;
            u8 unequipCloth : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 randSpotRes;
    s32 randActRes;
    s32 action;
    s32 spotIndex;
    REF spotRef;
    u8 unknown2C[4];
} M10_M10_Bartender_TendBarState_run_Frame;
typedef char check_m10_m10_bartender_tendbarstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bartender_TendBarState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 unequipBottle : 1;
            u8 equipBottle : 1;
            u8 equipGlass : 1;
            u8 unequipGlass : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M10_M10_Bartender_ServeDrinkState_run_Frame;
typedef char check_m10_m10_bartender_servedrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bartender_ServeDrinkState_run_Frame) == 0x1c) ? 1 : -1];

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
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M10_M10_Bartender_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Bartender_TendBarState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Bartender_TendBarState_run_fc;
const STATECONTROLLER M10_M10_Bartender_TendBarState;
const FUNCTIONCONTROLLER M10_M10_Bartender_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Bartender_IsWearingServingSuit_fc;
const FUNCTIONCONTROLLER M10_M10_Bartender_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Bartender_root_run_fc;
const STATECONTROLLER M10_M10_Bartender_root;
const FUNCTIONCONTROLLER M10_M10_Bartender_ServeDrinkState_run_fc;
const STATECONTROLLER M10_M10_Bartender_ServeDrinkState;
const FUNCTIONCONTROLLER M10_M10_Bartender_SetIdleState_fc;
const FUNCTIONCONTROLLER M10_M10_Bartender_AppendEntry_fc;
f32 M10_M10_Bartender_root_enter(ScriptState *pSS);
void M10_M10_Bartender_Imports(ScriptState *pSS);
f32 M10_M10_Bartender_TendBarState_enter(ScriptState *pSS);
void M10_M10_Bartender_TendBarState_on_evm10_orderdrink2(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Bartender_TendBarState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Bartender_TendBarState_run(ScriptState *pSS);
f32 M10_M10_Bartender_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Bartender_IsWearingServingSuit(ScriptState *pSS);
f32 M10_M10_Bartender_IsObjectInsideBox(ScriptState *pSS);
void M10_M10_Bartender_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Bartender_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Bartender_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Bartender_on_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Bartender_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Bartender_root_run(ScriptState *pSS);
void M10_M10_Bartender_StaticImports(ScriptState *pSS);
void M10_M10_Bartender_Initialize(void);
f32 M10_M10_Bartender_ServeDrinkState_run(ScriptState *pSS);
f32 M10_M10_Bartender_SetIdleState(ScriptState *pSS);
f32 M10_M10_Bartender_AppendEntry(ScriptState *pSS);
void M10_M10_Bartender_UnpackResources(ScriptState *pSS);
void M10_M10_Bartender_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Bartender_functions[] = {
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
    &M10_M10_Bartender_IsObjectInsideBox_fc,
    &M10_M10_Bartender_AppendEntry_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Bartender_virtual_states[] = {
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
    &M10_M10_Bartender_ServeDrinkState,
};
const FUNCTIONCONTROLLER M10_M10_Bartender_root_enter_fc = { M10_M10_Bartender_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bartender_TendBarState_enter_fc = { M10_M10_Bartender_TendBarState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bartender_TendBarState_run_fc = { M10_M10_Bartender_TendBarState_run, sizeof(M10_M10_Bartender_TendBarState_run_Frame), SC_LOCALS_SIZE(M10_M10_Bartender_TendBarState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Bartender_RandomIntInRange_fc = { M10_M10_Bartender_RandomIntInRange, sizeof(M10_M10_Bartender_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Bartender_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Bartender_IsWearingServingSuit_fc = { M10_M10_Bartender_IsWearingServingSuit, sizeof(M10_M10_Bartender_IsWearingServingSuit_Frame), SC_LOCALS_SIZE(M10_M10_Bartender_IsWearingServingSuit_Frame, index), 0 };
const FUNCTIONCONTROLLER M10_M10_Bartender_IsObjectInsideBox_fc = { M10_M10_Bartender_IsObjectInsideBox, sizeof(M10_M10_Bartender_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Bartender_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Bartender_root_run_fc = { M10_M10_Bartender_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bartender_ServeDrinkState_run_fc = { M10_M10_Bartender_ServeDrinkState_run, sizeof(M10_M10_Bartender_ServeDrinkState_run_Frame), SC_LOCALS_SIZE(M10_M10_Bartender_ServeDrinkState_run_Frame, frameFlags), 0 };
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *state;
} M10_M10_Bartender_SetIdleState_Frame;
typedef char check_m10_m10_bartender_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bartender_SetIdleState_Frame) == 0x18) ? 1 : -1];
static unsigned short M10_M10_Bartender_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Bartender_SetIdleState_Frame, state), SC_MEMBER_END(M10_M10_Bartender_SetIdleState_Frame, state), FIXUP_END };

const FUNCTIONCONTROLLER M10_M10_Bartender_SetIdleState_fc = { M10_M10_Bartender_SetIdleState, sizeof(M10_M10_Bartender_SetIdleState_Frame), 0, M10_M10_Bartender_SetIdleState_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Bartender_AppendEntry_fc = { M10_M10_Bartender_AppendEntry, sizeof(M10_M10_Bartender_AppendEntry_Frame), 0, 0 };
const STATECONTROLLER M10_M10_Bartender_root = { &M10_M10_Bartender_root_run_fc, &M10_M10_Bartender_root_enter_fc, 0, 0, M10_M10_Bartender_functions, 1, 6, &M10_M10_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Bartender_TendBarState = { &M10_M10_Bartender_TendBarState_run_fc, &M10_M10_Bartender_TendBarState_enter_fc, 0, M10_M10_Bartender_TendBarState_messages, M10_M10_Bartender_functions, 2, 6, &M10_M10_Bartender_root, 0 };
const STATECONTROLLER M10_M10_Bartender_ServeDrinkState = { &M10_M10_Bartender_ServeDrinkState_run_fc, 0, 0, 0, M10_M10_Bartender_functions, 2, 6, &M10_M10_Bartender_root, 0 };
static const SCRIPTIMPORT M10_M10_Bartender_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Bartender_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 busy : 1;
            u8 hasOrder : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 currentSpot;
    u8 unknown8[52];
} M10_M10_Bartender_TendBarState_Variables;
typedef char check_m10_m10_bartender_tendbarstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Bartender_TendBarState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M10_M10_Bartender_TendBarState_Variables tendBarState;
    Alllevels_Civilian_StateVariables inherited;
} M10_M10_Bartender_StateVariables;

const SCRIPTCREATOR __ob_script_M10_M10_Bartender = {
    "M10_M10_Bartender",
    sizeof(M10_M10_Bartender_Variables),
    sizeof(M10_M10_Bartender_StateVariables),
    &M10_M10_Bartender_root,
    &__ob_script_M10_M10_Civilian,
    M10_M10_Bartender_virtual_states,
    M10_M10_Bartender_ProcessMessage,
    M10_M10_Bartender_Initialize,
    M10_M10_Bartender_statics,
    M10_M10_Bartender_Imports,
    M10_M10_Bartender_StaticImports,
    M10_M10_Bartender_UnpackResources,
    M10_M10_Bartender_UnpackStaticResources,
    M10_M10_Bartender_properties
};



typedef union {
    M10_M10_Bartender_SetIdleState_Frame M10_M10_Bartender_SetIdleState;
    LocalVarEntry header;
} M10_M10_Bartender_root_enter_Children;

f32 M10_M10_Bartender_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M10_M10_Bartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Bartender_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Bartender_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->pourAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pour_Drink");
        pScriptVariables->shakeAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Clean_Table");
        pScriptVariables->barAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Clean_Glass");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Stand");
        pScriptVariables->hitmanInsideBar = 0;
        pScriptVariables->wipeAnim = anim;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->entryCount = 0;
        pScriptVariables->unknown298 = 0;
        ((M10_M10_Bartender_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Bartender_TendBarState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Bartender_SetIdleState_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Item__Enablepickup(pScriptVariables->shakerItem, 0);
        ScriptImports.Item__Hideitem(pScriptVariables->shakerItem);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Bartender_Imports(ScriptState *pSS) {
    M10_M10_Bartender_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->barPoint, sizeof(pScriptVariables->barPoint));
    SF.Input(&pScriptVariables->servePos, sizeof(pScriptVariables->servePos));
    SF.Input(&pScriptVariables->bottleItem, sizeof(pScriptVariables->bottleItem));
    SF.Input(&pScriptVariables->glassItem, sizeof(pScriptVariables->glassItem));
    SF.Input(&pScriptVariables->bottlePlacePos, sizeof(pScriptVariables->bottlePlacePos));
    SF.Input(&pScriptVariables->glassPlacePos, sizeof(pScriptVariables->glassPlacePos));
    SF.Input(&pScriptVariables->spotList, sizeof(pScriptVariables->spotList));
    SF.Input(&pScriptVariables->clothItem, sizeof(pScriptVariables->clothItem));
    SF.Input(&pScriptVariables->clothPlacePos, sizeof(pScriptVariables->clothPlacePos));
    SF.Input(&pScriptVariables->shakerItem, sizeof(pScriptVariables->shakerItem));
    SF.Input(&pScriptVariables->servingSuits, sizeof(pScriptVariables->servingSuits));
}

f32 M10_M10_Bartender_TendBarState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bartender_TendBarState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->currentSpot = -1;
        pStateVariables->busy = 0;
        pStateVariables->hasOrder = 0;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Bartender_TendBarState_on_evm10_orderdrink2(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Bartender_SetIdleState_Frame *callFrame;
    s32 stateFlags;
    M10_M10_Bartender_TendBarState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Bartender_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    stateFlags = pStateVariables->stateFlags;
    if (stateFlags & 1) {
        pStateVariables->stateFlags = stateFlags | 2;
    } else {
        callFrame->state = &M10_M10_Bartender_ServeDrinkState;
        __ob_rt_call(pSS, &callFrame->header, 0x19, &M10_M10_Bartender_SetIdleState_fc);
    }
    SF.Free(callFrame);
}

void M10_M10_Bartender_TendBarState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_orderdrink2:
        M10_M10_Bartender_TendBarState_on_evm10_orderdrink2(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    M10_M10_Bartender_RandomIntInRange_Frame M10_M10_Bartender_RandomIntInRange;
    M10_M10_Bartender_SetIdleState_Frame M10_M10_Bartender_SetIdleState;
} M10_M10_Bartender_TendBarState_run_Children;

f32 M10_M10_Bartender_TendBarState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 equipShaker : 1;
        u8 unequipShaker : 1;
        u8 equipCloth : 1;
        u8 unequipCloth : 1;
        u8 : 4;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        s32 randSpotRes;
        s32 randActRes;
        s32 action;
        s32 spotIndex;
        REF spotRef;
        MoveResult moveRes;
    } Bartender1Frame;
    typedef char check_bt1_frame[(sizeof(void *) != 4 ||
                                     (SC_MEMBER_OFFSET(Bartender1Frame, randSpotRes) == 0x18 &&
                                         SC_MEMBER_OFFSET(Bartender1Frame, action) == 0x20 &&
                                         SC_MEMBER_OFFSET(Bartender1Frame, spotIndex) == 0x24 &&
                                         SC_MEMBER_OFFSET(Bartender1Frame, spotRef) == 0x28 &&
                                         SC_MEMBER_OFFSET(Bartender1Frame, moveRes) == 0x2C))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
        s32 minVal;
        s32 maxVal;
    } RandRangeArgs;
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
        s32 mode;
        anim clip;
    } PlayAnimArgs;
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
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF actor;
        REF item;
    } EquipItemArgs;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } ChangeStateArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Bartender_TendBarState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    volatile LocalVarEntry *vpFrame = pFrame;
    M10_M10_Bartender_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Bartender_TendBarState_Variables *stateVars = pSS->m_pStateVariables;
    Bartender1Frame *frame = (Bartender1Frame *)pFrame;
    volatile Bartender1Frame *vframe = (volatile Bartender1Frame *)pFrame;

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
    case 1: {
        volatile RandRangeArgs *args = (volatile RandRangeArgs *)pFrame->m_pNextVariables;
        args->minVal = 0;
        args->maxVal = ScriptImports.Zlist__Getcount(variables->spotList) - 1;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Bartender_RandomIntInRange_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->randSpotRes = ((const volatile RandRangeArgs *)pFrame->m_pNextVariables)->result;
        frame->spotIndex = vframe->randSpotRes;
        if (vframe->spotIndex != stateVars->currentSpot) {
            frame->spotRef = ScriptImports.Zlist__Getref(variables->spotList, vframe->spotIndex);
            {
                volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
                args->target = vframe->spotRef;
                args->followUp = NULL;
                ((volatile MoveBitView *)args)->run = 1;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            }
        case 3:
            vframe->moveRes = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
            stateVars->currentSpot = vframe->spotIndex;
        }
        {
            volatile RandRangeArgs *args = (volatile RandRangeArgs *)pFrame->m_pNextVariables;
            args->minVal = 0;
            args->maxVal = 3;
            __ob_rt_call(pSS, pFrame, 4, &M10_M10_Bartender_RandomIntInRange_fc);
            return SC_CONTINUE;
        }
    case 4:
        frame->randActRes = ((const volatile RandRangeArgs *)pFrame->m_pNextVariables)->result;
        frame->action = vframe->randActRes;
        switch (vframe->action) {
        case 1: {
            volatile AnimSegArgs *args;
            stateVars->busy = 1;
            args = (volatile AnimSegArgs *)vpFrame->m_pNextVariables;
            args->clip = variables->barAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 0.0f;
            args->to = 27.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        case 2: {
            volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = variables->wipeAnim;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        case 3: {
            volatile AnimSegArgs *args;
            stateVars->busy = 1;
            args = (volatile AnimSegArgs *)vpFrame->m_pNextVariables;
            args->clip = variables->barAnim;
            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            args->from = 6.0f;
            args->to = 27.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        }
        goto check_order;
    case 5: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->clothItem;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        vframeBits->equipCloth = ((const EquipItemArgs *)args)->status.result;
        args->clip = variables->barAnim;
        args->mode = ANIMCON_StopMatching;
        args->from = 28.0f;
        args->to = 195.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->clothItem;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 8:
        vframeBits->unequipCloth = ((const EquipItemArgs *)pFrame->m_pNextVariables)->status.result;
        ScriptImports.Zgeom__Copyobjectposdir(variables->clothItem, variables->clothPlacePos);
        {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->barAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 196.0f;
            args->to = 219.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 9:
        stateVars->busy = 0;
        if (!(stateVars->stateFlags & 2)) {
            pFrame->m_lFunctionIndex = 10;
            return 5.0f;
        }
        goto check_order;
    case 11:
        if (!(stateVars->stateFlags & 2)) {
            pFrame->m_lFunctionIndex = 12;
            return 5.0f;
        }
        goto check_order;
    case 13:
        ScriptImports.Item__Showitem(variables->shakerItem);
        {
            volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
            args->actor = pSS->m_rThis;
            args->item = variables->shakerItem;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_AttachItemToLeftHand_fc);
            return SC_CONTINUE;
        }
    case 14: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        vframeBits->equipShaker = ((const EquipItemArgs *)args)->status.result;
        args->clip = variables->barAnim;
        args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
        args->from = 28.0f;
        args->to = 35.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 15: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        args->clip = variables->wipeAnim;
        args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
        args->from = 0.0f;
        args->to = -1.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 16: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = variables->shakeAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 17: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = variables->wipeAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 18: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        args->clip = variables->barAnim;
        args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
        args->from = 0.0f;
        args->to = 27.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 19: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->shakerItem;
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 20:
        vframeBits->unequipShaker = ((const EquipItemArgs *)pFrame->m_pNextVariables)->status.result;
        ScriptImports.Item__Hideitem(variables->shakerItem);
        {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->barAnim;
            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            args->from = 196.0f;
            args->to = 219.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 21, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 21: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        args->clip = variables->wipeAnim;
        args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
        args->from = 0.0f;
        args->to = -1.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 22:
        stateVars->busy = 0;
        if (!(stateVars->stateFlags & 2)) {
            pFrame->m_lFunctionIndex = 23;
            return 5.0f;
        }
        goto check_order;
    case 10:
    case 12:
    case 23:
check_order:
        if (stateVars->stateFlags & 2) {
            stateVars->hasOrder = 0;
            ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M10_M10_Bartender_ServeDrinkState;
            __ob_rt_call(pSS, pFrame, 24, &M10_M10_Bartender_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 24:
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

f32 M10_M10_Bartender_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bartender_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Bartender_RandomIntInRange_Frame *vframe;
    s32 minVal2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Bartender_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Bartender_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minVal2 = vframe->minVal;
        frame->randomValue = (s32)((f32)minVal2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxVal - vframe->minVal) + 1)));
        if (vframe->randomValue > vframe->maxVal) {
            frame->randomValue = vframe->maxVal;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Bartender_IsWearingServingSuit(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Bartender_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Bartender_IsWearingServingSuit_Frame *frame = (M10_M10_Bartender_IsWearingServingSuit_Frame *)pFrame;
    const volatile M10_M10_Bartender_IsWearingServingSuit_Frame *saved = (const volatile M10_M10_Bartender_IsWearingServingSuit_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->currentSuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        frame->index = 0;
        for (;;) {
        case 2:
        case 4:
            if (saved->index >= ScriptImports.Zlist__Getcount(variables->servingSuits)) {
                break;
            }
            if (saved->currentSuit == ScriptImports.Zlist__Getref(variables->servingSuits, saved->index)) {
                frame->wearingServingSuit = 1;
finish:
                return __ob_rt_return(pSS);
            }
        case 3:
            frame->index = saved->index + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->wearingServingSuit = 0;
        goto finish;
    default:
        goto finish;
    }
}

f32 M10_M10_Bartender_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bartender_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Bartender_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Bartender_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Bartender_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->inside = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Bartender_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF visible;
        u32 flags;
        u32 attackFlags;
    } ObjectVisibleMessage;
    M10_M10_Bartender_Variables *variables = pSS->m_pScriptVariables;

    variables->hitmanInsideBar = 1;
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
}

void M10_M10_Bartender_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Bartender_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInsideBar = 0;
}

void M10_M10_Bartender_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { VISIBLE_InUnallowedZone = 0x8000000 };
    typedef struct {
        LocalVarEntry header;
        s8 wearingServingSuit;
        u8 padding[3];
        s32 index;
        REF currentSuit;
    } SuitCheckFrame;
    typedef char check_suit_check_frame[(sizeof(void *) != 4 || sizeof(SuitCheckFrame) == 0x20) ? 1 : -1];
    typedef struct {
        REF visible;
        u32 flags;
        u32 attackFlags;
    } ObjectVisibleMessage;
    const M10_M10_Bartender_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Bartender_IsWearingServingSuit_Frame *frame = SF.Alloc(sizeof(SuitCheckFrame));
    ObjectVisibleMessage *visibility = pData;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (visibility->visible == Alllevels_Perceptionconverter_savedHitman && !(visibility->flags & VISIBLE_InUnallowedZone)) {
        volatile u8 wearingServingSuit;
        __ob_rt_call(pSS, &frame->header, 6, &M10_M10_Bartender_IsWearingServingSuit_fc);
        wearingServingSuit = frame->wearingServingSuit;
        if (variables->hitmanInsideBar && !wearingServingSuit) {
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

void M10_M10_Bartender_on_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { VISIBLE_InUnallowedZone = 0x8000000 };
    typedef struct {
        LocalVarEntry header;
        s8 wearingServingSuit;
        u8 padding[3];
        s32 index;
        REF currentSuit;
    } SuitCheckFrame;
    typedef char check_suit_check_frame[(sizeof(void *) != 4 || sizeof(SuitCheckFrame) == 0x20) ? 1 : -1];
    typedef struct {
        REF visible;
        u32 flags;
        u32 attackFlags;
    } ObjectVisibleMessage;
    const M10_M10_Bartender_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Bartender_IsWearingServingSuit_Frame *frame = SF.Alloc(sizeof(SuitCheckFrame));
    ObjectVisibleMessage *visibility = pData;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (visibility->visible == Alllevels_Perceptionconverter_savedHitman && !(visibility->flags & VISIBLE_InUnallowedZone)) {
        volatile u8 wearingServingSuit;
        __ob_rt_call(pSS, &frame->header, 7, &M10_M10_Bartender_IsWearingServingSuit_fc);
        wearingServingSuit = frame->wearingServingSuit;
        if (variables->hitmanInsideBar && !wearingServingSuit) {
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

void M10_M10_Bartender_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M10_M10_Bartender_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_objectvisibleupdate:
        M10_M10_Bartender_on_objectvisibleupdate(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M10_M10_Bartender_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M10_M10_Bartender_on_checkinsideenter(pSS, msg, pData);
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

f32 M10_M10_Bartender_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Bartender_root_enter_fc);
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

void M10_M10_Bartender_StaticImports(ScriptState *pSS) {
}

void M10_M10_Bartender_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    M10_M10_Bartender_SetIdleState_Frame M10_M10_Bartender_SetIdleState;
} M10_M10_Bartender_ServeDrinkState_run_Children;

f32 M10_M10_Bartender_ServeDrinkState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 unequipBottle : 1;
        u8 equipBottle : 1;
        u8 equipGlass : 1;
        u8 unequipGlass : 1;
        u8 : 4;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        MoveResult moveRes;
    } Bartender2Frame;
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
        s32 mode;
        f32 from;
        f32 speed;
        f32 to;
        anim clip;
    } AnimSegArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF actor;
        REF item;
    } EquipItemArgs;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } ChangeStateArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Bartender_ServeDrinkState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    M10_M10_Bartender_Variables *variables = pSS->m_pScriptVariables;
    Bartender2Frame *frame = (Bartender2Frame *)pFrame;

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
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        args->target = variables->servePos;
        args->followUp = NULL;
        ((volatile MoveBitView *)args)->run = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveRes = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->pourAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 0.0f;
            args->to = 19.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->bottleItem;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        vframeBits->equipBottle = ((const EquipItemArgs *)args)->status.result;
        args->clip = variables->pourAnim;
        args->mode = ANIMCON_StopMatching;
        args->from = 20.0f;
        args->to = 34.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->glassItem;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        vframeBits->equipGlass = ((const EquipItemArgs *)args)->status.result;
        args->clip = variables->pourAnim;
        args->mode = ANIMCON_StopMatching;
        args->from = 35.0f;
        args->to = 126.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->glassItem;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 8:
        vframeBits->unequipGlass = ((const EquipItemArgs *)pFrame->m_pNextVariables)->status.result;
        ScriptImports.Zgeom__Copyobjectposdir(variables->glassItem, variables->glassPlacePos);
        {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->pourAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 126.0f;
            args->to = 148.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 9: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->bottleItem;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 10:
        vframeBits->unequipBottle = ((const EquipItemArgs *)pFrame->m_pNextVariables)->status.result;
        ScriptImports.Zgeom__Copyobjectposdir(variables->bottleItem, variables->bottlePlacePos);
        {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->pourAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 148.0f;
            args->to = 180.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 11:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        SF.SendCommand(variables->barPoint, MSG_evm10_drinkserved, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12:
        ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M10_M10_Bartender_TendBarState;
        __ob_rt_call(pSS, pFrame, 13, &M10_M10_Bartender_SetIdleState_fc);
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

f32 M10_M10_Bartender_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Bartender_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Bartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Bartender_SetIdleState_Frame *)pFrame;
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

f32 M10_M10_Bartender_AppendEntry(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        M10_M10_Bartender_Variables *bartender = pScriptVariables;
        const volatile M10_M10_Bartender_AppendEntry_Frame *arguments = (const volatile M10_M10_Bartender_AppendEntry_Frame *)pFrame;
        s32 index = bartender->entryCount;
        bartender->entries[index] = arguments->entry;
        bartender->entryCount = index + 1;
    }
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Bartender_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Bartender_UnpackStaticResources(ScriptState *pSS) {
}
