#include "openblood/decompiled.h"
#include "M11_M11_Baseguest.h"
#include "M11_M11_Drinkingguest.h"
#include "module-support.h"

#define M11_M11_DRINKINGGUEST_VARIABLES \
    M11_M11_BASEGUEST_VARIABLES \
    union { \
        u32 drinkingFlags; \
        struct { \
            u8 chatter : 1; \
            u8 useFirstSpot : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 nextDrinkTime; \
    REF firstSpot; \
    REF secondSpot; \
    anim drinkClip; \
    u8 unknown2B2[2]; \
    s32 item2;

typedef struct {
    M11_M11_DRINKINGGUEST_VARIABLES
} M11_M11_Drinkingguest_Variables;
typedef char check_m11_m11_drinkingguest_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Drinkingguest_Variables) == 0x2b8) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    union {
        u8 attachResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 attachResultPad;
    u8 unknown16;
    u8 unknown17;
} M11_M11_Drinkingguest_root_enter_Frame;
typedef char check_m11_m11_drinkingguest_root_enter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Drinkingguest_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstSpotResult;
    s32 secondSpotResult;
} M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_Frame;
typedef char check_m11_m11_drinkingguest_walktodrinkingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayStrikingOutDialogue_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_root_enter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_WonderAboutArranger_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHeavenChatter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHellChatter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Drinkingguest_PlayMaleHeavenChatter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayMaleHellChatter_fc;
extern const SCRIPTCREATOR __ob_script_M11_M11_Baseguest;
extern const STATECONTROLLER M11_M11_Baseguest_root;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_ReactToStrikingOutGuy_fc;
extern const FUNCTIONCONTROLLER M11_WalkToViewingSpotWhenLevelControlAllows_fc;
void M11_M11_Baseguest_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

extern f32 M11_M11_Baseguest_savedStatic5;

const FUNCTIONCONTROLLER M11_M11_Drinkingguest_IdleChatterState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_IdleChatterState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_IdleChatterState_run_fc;
const STATECONTROLLER M11_M11_Drinkingguest_IdleChatterState;
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_StartState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_StartState_run_fc;
const STATECONTROLLER M11_M11_Drinkingguest_StartState;
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_root_run_fc;
const STATECONTROLLER M11_M11_Drinkingguest_root;
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_fc;
const STATECONTROLLER M11_M11_Drinkingguest_WalkToDrinkingSpotState;
f32 M11_M11_Drinkingguest_PlayMaleHeavenChatter(ScriptState *pSS);
f32 M11_M11_Drinkingguest_IdleChatterState_enter(ScriptState *pSS);
f32 M11_M11_Drinkingguest_IdleChatterState_destroy(ScriptState *pSS);
f32 M11_M11_Drinkingguest_IdleChatterState_run(ScriptState *pSS);
f32 M11_M11_Drinkingguest_root_enter(ScriptState *pSS);
void M11_M11_Drinkingguest_Imports(ScriptState *pSS);
f32 M11_M11_Drinkingguest_StartState_enter(ScriptState *pSS);
f32 M11_M11_Drinkingguest_StartState_run(ScriptState *pSS);
f32 M11_M11_Drinkingguest_root_run(ScriptState *pSS);
void M11_M11_Drinkingguest_StaticImports(ScriptState *pSS);
void M11_M11_Drinkingguest_Initialize(void);
void M11_M11_Drinkingguest_UnpackResources(ScriptState *pSS);
void M11_M11_Drinkingguest_UnpackStaticResources(ScriptState *pSS);
f32 M11_M11_Drinkingguest_WalkToDrinkingSpotState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Drinkingguest_functions[] = {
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
    &M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc,
    &M11_M11_Baseguest_PlayFemaleHellChatter_fc,
    &M11_M11_Baseguest_PlayFemaleHeavenChatter_fc,
    &M11_M11_Baseguest_PlayMaleHellChatter_fc,
    &M11_M11_Baseguest_ReactToStrikingOutGuy_fc,
    &M11_M11_Baseguest_PlayStrikingOutDialogue_fc,
    &M11_M11_Baseguest_WonderAboutArranger_fc,
};
static const STATECONTROLLER *const M11_M11_Drinkingguest_virtual_states[] = {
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
    &M11_M11_Drinkingguest_StartState,
    &M11_M11_Drinkingguest_IdleChatterState,
};
enum {
    VState_StartState = 24
};
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_IdleChatterState_enter_fc = { M11_M11_Drinkingguest_IdleChatterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_IdleChatterState_destroy_fc = { M11_M11_Drinkingguest_IdleChatterState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_IdleChatterState_run_fc = { M11_M11_Drinkingguest_IdleChatterState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_root_enter_fc = { M11_M11_Drinkingguest_root_enter, sizeof(M11_M11_Drinkingguest_root_enter_Frame), SC_LOCALS_SIZE(M11_M11_Drinkingguest_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_StartState_enter_fc = { M11_M11_Drinkingguest_StartState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_StartState_run_fc = { M11_M11_Drinkingguest_StartState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_root_run_fc = { M11_M11_Drinkingguest_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_fc = { M11_M11_Drinkingguest_WalkToDrinkingSpotState_run, sizeof(M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_Frame), SC_LOCALS_SIZE(M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_Frame, firstSpotResult), 0 };
const STATECONTROLLER M11_M11_Drinkingguest_root = { &M11_M11_Drinkingguest_root_run_fc, &M11_M11_Drinkingguest_root_enter_fc, 0, 0, M11_M11_Drinkingguest_functions, 1, 6, &M11_M11_Baseguest_root, 0 };
const STATECONTROLLER M11_M11_Drinkingguest_IdleChatterState = { &M11_M11_Drinkingguest_IdleChatterState_run_fc, &M11_M11_Drinkingguest_IdleChatterState_enter_fc, &M11_M11_Drinkingguest_IdleChatterState_destroy_fc, 0, M11_M11_Drinkingguest_functions, 2, 6, &M11_M11_Drinkingguest_root, 0 };
const STATECONTROLLER M11_M11_Drinkingguest_StartState = { &M11_M11_Drinkingguest_StartState_run_fc, &M11_M11_Drinkingguest_StartState_enter_fc, 0, 0, M11_M11_Drinkingguest_functions, 2, 6, &M11_M11_Drinkingguest_root, 0 };
const STATECONTROLLER M11_M11_Drinkingguest_WalkToDrinkingSpotState = { &M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_fc, 0, 0, 0, M11_M11_Drinkingguest_functions, 2, 6, &M11_M11_Drinkingguest_root, 0 };
static const SCRIPTIMPORT M11_M11_Drinkingguest_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Drinkingguest_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    f32 nextWalkTime;
    u8 unknown4[56];
} M11_M11_Drinkingguest_IdleChatterState_Variables;
typedef char check_m11_m11_drinkingguest_idlechatterstate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Drinkingguest_IdleChatterState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Drinkingguest_IdleChatterState_Variables idleChatterState;
    M11_M11_Baseguest_StateVariables inherited;
} M11_M11_Drinkingguest_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Drinkingguest = {
    "M11_M11_Drinkingguest",
    sizeof(M11_M11_Drinkingguest_Variables),
    sizeof(M11_M11_Drinkingguest_StateVariables),
    &M11_M11_Drinkingguest_root,
    &__ob_script_M11_M11_Baseguest,
    M11_M11_Drinkingguest_virtual_states,
    0,
    M11_M11_Drinkingguest_Initialize,
    M11_M11_Drinkingguest_statics,
    M11_M11_Drinkingguest_Imports,
    M11_M11_Drinkingguest_StaticImports,
    M11_M11_Drinkingguest_UnpackResources,
    M11_M11_Drinkingguest_UnpackStaticResources,
    M11_M11_Drinkingguest_properties
};


f32 M11_M11_Drinkingguest_PlayMaleHeavenChatter(ScriptState *pSS) {
    f32 *const nextChatterTime = &M11_M11_Baseguest_savedStatic5;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Drinkingguest_PlayMaleHeavenChatter_Frame *frame = (volatile M11_M11_Drinkingguest_PlayMaleHeavenChatter_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && *nextChatterTime < ScriptImports.Engine__Gettime()) {
            *nextChatterTime = ScriptImports.Engine__Gettime() + 3.0f;
            frame->lineRoll = ScriptImports.Engine__Random() * 6.0f;
            if (frame->lineRoll < 3.0f) {
                if (frame->lineRoll < 2.0f) {
                    if (frame->lineRoll < 1.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHeaven/M11_PGMCHV_01GM");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHeaven/M11_PGMCHV_02GM");
                    }
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHeaven/M11_PGMCHV_03GM");
                }
            } else {
                if (frame->lineRoll < 5.0f) {
                    if (frame->lineRoll < 4.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHeaven/M11_PGMCHV_04GM");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHeaven/M11_PGMCHV_05GM");
                    }
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHeaven/M11_PGMCHV_06GM");
                }
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Drinkingguest_IdleChatterState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 deadline;
    M11_M11_Drinkingguest_IdleChatterState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        deadline = ScriptImports.Engine__Gettime() + 30.0f;
        pStateVariables->nextWalkTime = (f32)(deadline + (ScriptImports.Engine__Random() * 40.0f));
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Drinkingguest_IdleChatterState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M11_M11_Drinkingguest_PlayMaleHeavenChatter_Frame M11_M11_Drinkingguest_PlayMaleHeavenChatter;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Drinkingguest_IdleChatterState_run_Children;

f32 M11_M11_Drinkingguest_IdleChatterState_run(ScriptState *pSS) {
    enum { ReactToHitman = 181,
        VariantChatter = 182,
        VariantIdle = 183,
        PlainIdle = 184 };
    enum { VariantOne = 1 };
    u16 frameSize = sizeof(M11_M11_Drinkingguest_IdleChatterState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Drinkingguest_Variables *guest = pSS->m_pScriptVariables;
    const M11_M11_Drinkingguest_IdleChatterState_Variables *state = pSS->m_pStateVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        const FUNCTIONCONTROLLER *const *callbacks = pSS->m_pFunctionsVirtualTable;
        LocalVarEntry *allocated;
        u16 size;
        size = callbacks[ReactToHitman]->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
        }
        size = callbacks[VariantChatter]->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
        }
        size = callbacks[VariantIdle]->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
        }
        size = callbacks[PlainIdle]->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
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
        if (state->nextWalkTime < ScriptImports.Engine__Gettime()) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Drinkingguest_WalkToDrinkingSpotState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 2:
            goto drink;
        }
    case 3:
    case 4:
drink:
        if (!(guest->nextDrinkTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            if (0.8f < ScriptImports.Engine__Random()) {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *drink;
                ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
                drink = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                drink->clip = guest->drinkClip;
                drink->playbackMode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 6:
                ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
            } else {
                ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
                return SC_CONTINUE;
            case 7:;
            }
            if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0 && guest->gender == VariantOne &&
                ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 400.0f &&
                0.5f < ScriptImports.Engine__Random()) {
                __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, ReactToHitman));
                return SC_CONTINUE;
            case 8:;
            }
            goto drink;
        }
    case 9:
        guest->nextDrinkTime = ScriptImports.Engine__Gettime() + 30.0f + ScriptImports.Engine__Random() * 20.0f;
        if (guest->gender == VariantOne) {
            if (guest->chatter) {
                if (ScriptImports.Engine__Random() > 0.7f) {
                    __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, VariantIdle));
                    return SC_CONTINUE;
                case 10:;
                }
            } else {
                if (ScriptImports.Engine__Random() > 0.7f) {
                    __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, VariantChatter));
                    return SC_CONTINUE;
                case 11:;
                }
            }
        } else {
            if (guest->chatter) {
                if (ScriptImports.Engine__Random() > 0.7f) {
                    __ob_rt_call(pSS, pFrame, 12, &M11_M11_Drinkingguest_PlayMaleHeavenChatter_fc);
                    return SC_CONTINUE;
                case 12:;
                }
            } else {
                if (ScriptImports.Engine__Random() > 0.7f) {
                    __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, PlainIdle));
                    return SC_CONTINUE;
                case 13:;
                }
            }
        }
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
} M11_M11_Drinkingguest_root_enter_Children;

f32 M11_M11_Drinkingguest_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M11_M11_Drinkingguest_root_enter_Frame *frame;
    LocalVarEntry *child;
    f32 now;
    s16 anim;
    M11_M11_Drinkingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Drinkingguest_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Drinkingguest_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Drinkingguest_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Baseguest_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Eat_Drink/UB_Drink_Champagne");
        pScriptVariables->useFirstSpot = 1;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->drinkClip = anim;
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->item2;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->attachResult = (frame->attachResult & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = SC_VIRTUAL_STATE(pSS, VState_StartState);
        now = ScriptImports.Engine__Gettime();
        pScriptVariables->nextDrinkTime = (f32)(now + (ScriptImports.Engine__Random() * 30.0f));
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Drinkingguest_Imports(ScriptState *pSS) {
    u8 importedValue;
    M11_M11_Drinkingguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M11_M11_Baseguest_Imports(pSS);
    SF.Input(&pScriptVariables->item2, sizeof(pScriptVariables->item2));
    SF.Input(&pScriptVariables->firstSpot, sizeof(pScriptVariables->firstSpot));
    SF.Input(&pScriptVariables->secondSpot, sizeof(pScriptVariables->secondSpot));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->chatter = importedValue;
}

f32 M11_M11_Drinkingguest_StartState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Drinkingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        __ob_rt_call(pSS, pFrame, 2, &M11_WalkToViewingSpotWhenLevelControlAllows_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Drinkingguest_StartState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Drinkingguest_WalkToDrinkingSpotState;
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

f32 M11_M11_Drinkingguest_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M11_M11_Drinkingguest_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Drinkingguest_root_enter_fc);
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

void M11_M11_Drinkingguest_StaticImports(ScriptState *pSS) {
}

void M11_M11_Drinkingguest_Initialize(void) {
}

void M11_M11_Drinkingguest_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Drinkingguest_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_Children;

f32 M11_M11_Drinkingguest_WalkToDrinkingSpotState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeVariant[SC_MEMBER_OFFSET(M11_M11_Drinkingguest_Variables, gender)];
        s32 variant;
        u8 beforeFlags[SC_MEMBER_OFFSET(M11_M11_Drinkingguest_Variables, drinkingFlags) - SC_MEMBER_OFFSET(M11_M11_Drinkingguest_Variables, guestFlags)];
        s32 chatter : 1;
        s32 useFirstSpot : 1;
        s32 : 30;
        f32 nextDrinkTime;
        REF firstSpot;
        REF secondSpot;
        anim drinkClip;
    } DrinkingGuestVariables;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_Frame *vframe = (volatile M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_Frame *)pFrame;
    DrinkingGuestVariables *guest = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Drinkingguest_WalkToDrinkingSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (guest->useFirstSpot || guest->secondSpot == 0) {
            volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            approach->target = guest->firstSpot;
            approach->callback = NULL;
            approach->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        } else {
            volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            approach->target = guest->secondSpot;
            approach->callback = NULL;
            approach->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 2:
        vframe->firstSpotResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        goto arrived;
    case 3:
        vframe->secondSpotResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
arrived:
        guest->useFirstSpot = !guest->useFirstSpot;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Drinkingguest_IdleChatterState;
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
