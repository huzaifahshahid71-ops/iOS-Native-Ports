#include "openblood/decompiled.h"
#include "M11_M11_Baseguest.h"
#include "module-support.h"

#define M11_M11_GUYSTRIKINGOUT_VARIABLES \
    M11_M11_BASEGUEST_VARIABLES \
    u8 savedSpot; \
    u8 unknown2A1[3]; \
    s32 unknown2A4; \
    f32 nextApproachTime; \
    REF pendingActor; \
    REF strikeOutArea; \
    REF hitOnArea; \
    REF spots;

typedef struct {
    M11_M11_GUYSTRIKINGOUT_VARIABLES
} M11_M11_Guystrikingout_Variables;
typedef char check_m11_m11_guystrikingout_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Guystrikingout_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 reachedActor : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M11_M11_Guystrikingout_ApproachPendingActor_Frame;
typedef char check_m11_m11_guystrikingout_approachpendingactor_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Guystrikingout_ApproachPendingActor_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner_Frame;
typedef char check_m11_m11_guystrikingout_playhitonpartygirloneliner_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    M11_M11_BASEGUEST_PLAYSTRIKINGOUTDIALOGUE_ARGUMENTS
    f32 randomValue;
} M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame;
typedef char check_m11_m11_guystrikingout_playstrikingoutdialogue_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 duration;
    union {
        u32 waitFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 waitUntil;
} M11_M11_Guystrikingout_WaitSeconds_Frame;
typedef char check_m11_m11_guystrikingout_waitseconds_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Guystrikingout_WaitSeconds_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M11_M11_Guystrikingout_WalkToRandomSpotState_run_Frame;
typedef char check_m11_m11_guystrikingout_walktorandomspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Guystrikingout_WalkToRandomSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 reachedActor : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M11_M11_Guystrikingout_StrikeOutWithActorState_run_Frame;
typedef char check_m11_m11_guystrikingout_strikeoutwithactorstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Guystrikingout_StrikeOutWithActorState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Guystrikingout_HitOnPartyGirlState_run_Frame;
typedef char check_m11_m11_guystrikingout_hitonpartygirlstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Guystrikingout_HitOnPartyGirlState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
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
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_root_enter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_WonderAboutArranger_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHeavenChatter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHellChatter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayMaleHellChatter_fc;
extern const SCRIPTCREATOR __ob_script_M11_M11_Baseguest;
extern const STATECONTROLLER M11_M11_Baseguest_root;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_ReactToStrikingOutGuy_fc;
extern const FUNCTIONCONTROLLER M11_WalkToViewingSpotWhenLevelControlAllows_fc;
void M11_M11_Baseguest_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;

const FUNCTIONCONTROLLER M11_M11_Guystrikingout_PlayStrikingOutDialogue_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StartState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StartState_run_fc;
const STATECONTROLLER M11_M11_Guystrikingout_StartState;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_WalkToRandomSpotState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_WalkToRandomSpotState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StrikeOutWithActorState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StrikeOutWithActorState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StrikeOutWithActorState_run_fc;
const STATECONTROLLER M11_M11_Guystrikingout_StrikeOutWithActorState;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_HitOnPartyGirlState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_HitOnPartyGirlState_run_fc;
const STATECONTROLLER M11_M11_Guystrikingout_HitOnPartyGirlState;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_WalkToRandomSpotState_run_fc;
const STATECONTROLLER M11_M11_Guystrikingout_WalkToRandomSpotState;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_root_run_fc;
const STATECONTROLLER M11_M11_Guystrikingout_root;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_WaitSeconds_fc;
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_ApproachPendingActor_fc;
f32 M11_M11_Guystrikingout_PlayStrikingOutDialogue(ScriptState *pSS);
f32 M11_M11_Guystrikingout_root_enter(ScriptState *pSS);
void M11_M11_Guystrikingout_Imports(ScriptState *pSS);
f32 M11_M11_Guystrikingout_StartState_enter(ScriptState *pSS);
f32 M11_M11_Guystrikingout_StartState_run(ScriptState *pSS);
f32 M11_M11_Guystrikingout_WalkToRandomSpotState_enter(ScriptState *pSS);
f32 M11_M11_Guystrikingout_WalkToRandomSpotState_destroy(ScriptState *pSS);
f32 M11_M11_Guystrikingout_StrikeOutWithActorState_enter(ScriptState *pSS);
f32 M11_M11_Guystrikingout_StrikeOutWithActorState_destroy(ScriptState *pSS);
void M11_M11_Guystrikingout_StrikeOutWithActorState_on_evm11_guystrikingoutdialogover(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Guystrikingout_StrikeOutWithActorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Guystrikingout_StrikeOutWithActorState_run(ScriptState *pSS);
f32 M11_M11_Guystrikingout_HitOnPartyGirlState_destroy(ScriptState *pSS);
f32 M11_M11_Guystrikingout_HitOnPartyGirlState_run(ScriptState *pSS);
void M11_M11_Guystrikingout_HitOnPartyGirlState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Guystrikingout_HitOnPartyGirlState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Guystrikingout_WalkToRandomSpotState_run(ScriptState *pSS);
f32 M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner(ScriptState *pSS);
f32 M11_M11_Guystrikingout_root_run(ScriptState *pSS);
void M11_M11_Guystrikingout_StaticImports(ScriptState *pSS);
void M11_M11_Guystrikingout_Initialize(void);
f32 M11_M11_Guystrikingout_WaitSeconds(ScriptState *pSS);
f32 M11_M11_Guystrikingout_ApproachPendingActor(ScriptState *pSS);
void M11_M11_Guystrikingout_UnpackResources(ScriptState *pSS);
void M11_M11_Guystrikingout_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Guystrikingout_functions[] = {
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
    &M11_M11_Guystrikingout_PlayStrikingOutDialogue_fc,
    &M11_M11_Baseguest_WonderAboutArranger_fc,
    &M11_M11_Guystrikingout_WaitSeconds_fc,
};
static const STATECONTROLLER *const M11_M11_Guystrikingout_virtual_states[] = {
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
    &M11_M11_Guystrikingout_StartState,
};
enum {
    VState_StartState = 24
};
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_PlayStrikingOutDialogue_fc = { M11_M11_Guystrikingout_PlayStrikingOutDialogue, sizeof(M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame), SC_LOCALS_SIZE(M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_root_enter_fc = { M11_M11_Guystrikingout_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StartState_enter_fc = { M11_M11_Guystrikingout_StartState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StartState_run_fc = { M11_M11_Guystrikingout_StartState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_WalkToRandomSpotState_enter_fc = { M11_M11_Guystrikingout_WalkToRandomSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_WalkToRandomSpotState_destroy_fc = { M11_M11_Guystrikingout_WalkToRandomSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StrikeOutWithActorState_enter_fc = { M11_M11_Guystrikingout_StrikeOutWithActorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StrikeOutWithActorState_destroy_fc = { M11_M11_Guystrikingout_StrikeOutWithActorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_StrikeOutWithActorState_run_fc = { M11_M11_Guystrikingout_StrikeOutWithActorState_run, sizeof(M11_M11_Guystrikingout_StrikeOutWithActorState_run_Frame), SC_LOCALS_SIZE(M11_M11_Guystrikingout_StrikeOutWithActorState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_HitOnPartyGirlState_destroy_fc = { M11_M11_Guystrikingout_HitOnPartyGirlState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_HitOnPartyGirlState_run_fc = { M11_M11_Guystrikingout_HitOnPartyGirlState_run, sizeof(M11_M11_Guystrikingout_HitOnPartyGirlState_run_Frame), SC_LOCALS_SIZE(M11_M11_Guystrikingout_HitOnPartyGirlState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_WalkToRandomSpotState_run_fc = { M11_M11_Guystrikingout_WalkToRandomSpotState_run, sizeof(M11_M11_Guystrikingout_WalkToRandomSpotState_run_Frame), SC_LOCALS_SIZE(M11_M11_Guystrikingout_WalkToRandomSpotState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner_fc = { M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner, sizeof(M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner_Frame), SC_LOCALS_SIZE(M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_root_run_fc = { M11_M11_Guystrikingout_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_WaitSeconds_fc = { M11_M11_Guystrikingout_WaitSeconds, sizeof(M11_M11_Guystrikingout_WaitSeconds_Frame), SC_LOCALS_SIZE(M11_M11_Guystrikingout_WaitSeconds_Frame, waitFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Guystrikingout_ApproachPendingActor_fc = { M11_M11_Guystrikingout_ApproachPendingActor, sizeof(M11_M11_Guystrikingout_ApproachPendingActor_Frame), SC_LOCALS_SIZE(M11_M11_Guystrikingout_ApproachPendingActor_Frame, unknown17), 0 };
const STATECONTROLLER M11_M11_Guystrikingout_root = { &M11_M11_Guystrikingout_root_run_fc, &M11_M11_Guystrikingout_root_enter_fc, 0, 0, M11_M11_Guystrikingout_functions, 1, 6, &M11_M11_Baseguest_root, 0 };
const STATECONTROLLER M11_M11_Guystrikingout_StartState = { &M11_M11_Guystrikingout_StartState_run_fc, &M11_M11_Guystrikingout_StartState_enter_fc, 0, 0, M11_M11_Guystrikingout_functions, 2, 6, &M11_M11_Guystrikingout_root, 0 };
const STATECONTROLLER M11_M11_Guystrikingout_StrikeOutWithActorState = { &M11_M11_Guystrikingout_StrikeOutWithActorState_run_fc, &M11_M11_Guystrikingout_StrikeOutWithActorState_enter_fc, &M11_M11_Guystrikingout_StrikeOutWithActorState_destroy_fc, M11_M11_Guystrikingout_StrikeOutWithActorState_messages, M11_M11_Guystrikingout_functions, 3, 6, &M11_M11_Guystrikingout_WalkToRandomSpotState, 0 };
const STATECONTROLLER M11_M11_Guystrikingout_HitOnPartyGirlState = { &M11_M11_Guystrikingout_HitOnPartyGirlState_run_fc, 0, &M11_M11_Guystrikingout_HitOnPartyGirlState_destroy_fc, M11_M11_Guystrikingout_HitOnPartyGirlState_messages, M11_M11_Guystrikingout_functions, 3, 6, &M11_M11_Guystrikingout_WalkToRandomSpotState, 0 };
const STATECONTROLLER M11_M11_Guystrikingout_WalkToRandomSpotState = { &M11_M11_Guystrikingout_WalkToRandomSpotState_run_fc, &M11_M11_Guystrikingout_WalkToRandomSpotState_enter_fc, &M11_M11_Guystrikingout_WalkToRandomSpotState_destroy_fc, M11_M11_Guystrikingout_HitOnPartyGirlState_messages, M11_M11_Guystrikingout_functions, 2, 6, &M11_M11_Guystrikingout_root, 0 };
static const SCRIPTIMPORT M11_M11_Guystrikingout_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Guystrikingout_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    u8 spot;
    s8 spotCount;
    u8 unknown2[58];
} M11_M11_Guystrikingout_WalkToRandomSpotState_Variables;
typedef char check_m11_m11_guystrikingout_walktorandomspotstate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Guystrikingout_WalkToRandomSpotState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Guystrikingout_WalkToRandomSpotState_Variables walkToRandomSpotState;
    M11_M11_Baseguest_StateVariables inherited;
} M11_M11_Guystrikingout_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Guystrikingout = {
    "M11_M11_Guystrikingout",
    sizeof(M11_M11_Guystrikingout_Variables),
    sizeof(M11_M11_Guystrikingout_StateVariables),
    &M11_M11_Guystrikingout_root,
    &__ob_script_M11_M11_Baseguest,
    M11_M11_Guystrikingout_virtual_states,
    0,
    M11_M11_Guystrikingout_Initialize,
    M11_M11_Guystrikingout_statics,
    M11_M11_Guystrikingout_Imports,
    M11_M11_Guystrikingout_StaticImports,
    M11_M11_Guystrikingout_UnpackResources,
    M11_M11_Guystrikingout_UnpackStaticResources,
    M11_M11_Guystrikingout_properties
};


f32 M11_M11_Guystrikingout_PlayStrikingOutDialogue(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame *frame;
    const volatile M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame *)pFrame;
    vframe = (const volatile M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->strikingOutGuy = 0;
            break;
        }
        frame->randomValue = (f32)(ScriptImports.Engine__Random() * 4.0f);
        if (vframe->randomValue < 2.0f) {
            if (vframe->randomValue < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/GuyStrikingOut1/M11_GSO1_01GM");
                frame->strikingOutGuy = 1;
                break;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/GuyStrikingOut2/M11_GSO2_01GM");
            frame->strikingOutGuy = 2;
        } else {
            if (vframe->randomValue < 3.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/GuyStrikingOut3/M11_GSO3_01GMC");
                frame->strikingOutGuy = 3;
                break;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/GuyStrikingOut4/M11_GSO4_01GM");
            frame->strikingOutGuy = 4;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Guystrikingout_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Guystrikingout_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Baseguest_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        {
            enum { GUY_STRIKING_OUT_INITIAL_STATE = 24 };
            M11_M11_Guystrikingout_Variables *variables = pScriptVariables;
            variables->nextApproachTime = 0.0f;
            variables->pendingActor = 0;
            const STATECONTROLLER *const *states = pSS->m_pCreator->m_pStatesVirtualTable;
            variables->idleState = states[GUY_STRIKING_OUT_INITIAL_STATE];
            variables->unknown2A4 = 0;
            variables->savedSpot = 0;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Guystrikingout_Imports(ScriptState *pSS) {
    M11_M11_Guystrikingout_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M11_M11_Baseguest_Imports(pSS);
    SF.Input(&pScriptVariables->spots, sizeof(pScriptVariables->spots));
    SF.Input(&pScriptVariables->strikeOutArea, sizeof(pScriptVariables->strikeOutArea));
    SF.Input(&pScriptVariables->hitOnArea, sizeof(pScriptVariables->hitOnArea));
}

f32 M11_M11_Guystrikingout_StartState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Guystrikingout_Variables *pScriptVariables;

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

f32 M11_M11_Guystrikingout_StartState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Guystrikingout_WalkToRandomSpotState;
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

f32 M11_M11_Guystrikingout_WalkToRandomSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Guystrikingout_WalkToRandomSpotState_Variables *pStateVariables;
    M11_M11_Guystrikingout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->spotCount = ScriptImports.Zlist__Getcount(pScriptVariables->spots);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Guystrikingout_WalkToRandomSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Guystrikingout_WalkToRandomSpotState_Variables *pStateVariables;
    M11_M11_Guystrikingout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->savedSpot = pStateVariables->spot;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Guystrikingout_StrikeOutWithActorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Guystrikingout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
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
        if (pScriptVariables->pendingActor == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_StartState);
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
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

f32 M11_M11_Guystrikingout_StrikeOutWithActorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Guystrikingout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->pendingActor = 0;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Guystrikingout_StrikeOutWithActorState_on_evm11_guystrikingoutdialogover(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_StartState);
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Guystrikingout_StrikeOutWithActorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_guystrikingoutdialogover:
        M11_M11_Guystrikingout_StrikeOutWithActorState_on_evm11_guystrikingoutdialogover(pSS, msg, pData);
        return;
    }
    M11_M11_Guystrikingout_HitOnPartyGirlState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M11_M11_Guystrikingout_ApproachPendingActor_Frame M11_M11_Guystrikingout_ApproachPendingActor;
    M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame M11_M11_Guystrikingout_PlayStrikingOutDialogue;
    M11_M11_Guystrikingout_WaitSeconds_Frame M11_M11_Guystrikingout_WaitSeconds;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Guystrikingout_StrikeOutWithActorState_run_Children;

f32 M11_M11_Guystrikingout_StrikeOutWithActorState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reached : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    typedef enum { ApproachResultUnset } ApproachOutcome;
    typedef struct {
        LocalVarEntry header;
        u8 reachedActor : 1;
        u8 : 7;
        s8 playedLine;
        s8 line;
        ApproachOutcome approachResult;
    } StrikeOutFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        s8 line;
        REF guy;
    } StrikingOutMessage;
    typedef char check_strike_out_layout[(sizeof(void *) != 4 ||
                                             (sizeof(StrikeOutFrame) == 0x1c && sizeof(ApproachArguments) == 0x24 &&
                                                 sizeof(ApproachPointArguments) == 0x20 && sizeof(StrikingOutMessage) == 8))
            ? 1
            : -1];
    enum { GUY_STRIKING_OUT_INITIAL_STATE = 24 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile StrikeOutFrame *vframeView = (volatile StrikeOutFrame *)pFrame;
    volatile M11_M11_Guystrikingout_StrikeOutWithActorState_run_Frame *vframe = (volatile M11_M11_Guystrikingout_StrikeOutWithActorState_run_Frame *)pFrame;
    const M11_M11_Guystrikingout_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Guystrikingout_StrikeOutWithActorState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Guystrikingout_StrikeOutWithActorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 50.0f);
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->target = variables->pendingActor;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->callback = NULL;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframeView->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = variables->pendingActor;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 0;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        vframe->reachedActor = ((const ApproachPointArguments *)pFrame->m_pNextVariables)->reached;
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = variables->pendingActor;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->pendingActor) < 400.0f) {
            __ob_rt_call(pSS, pFrame, 5, &M11_M11_Guystrikingout_PlayStrikingOutDialogue_fc);
            return SC_CONTINUE;
        }
    case 8:
stopApproach:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target =
            SC_VIRTUAL_STATE(pSS, GUY_STRIKING_OUT_INITIAL_STATE);
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        vframeView->playedLine = ((volatile M11_M11_Guystrikingout_PlayStrikingOutDialogue_Frame *)pFrame->m_pNextVariables)->strikingOutGuy;
        vframeView->line = vframeView->playedLine;
        __ob_rt_call(pSS, pFrame, 6, &M11_M11_Guystrikingout_ApproachPendingActor_fc);
        return SC_CONTINUE;
    case 6:
        if (vframeView->line == 0) {
            goto stopApproach;
        }
        {
            REF self = pSS->m_rThis;
            StrikingOutMessage message = { vframeView->line, self };

            SF.SendScriptCommand(variables->pendingActor, MSG_evm11_guystrikingout, &message, self);
        }
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        ((volatile M11_M11_Guystrikingout_WaitSeconds_Frame *)pFrame->m_pNextVariables)->duration = 20.0f;
        __ob_rt_call(pSS, pFrame, 8, &M11_M11_Guystrikingout_WaitSeconds_fc);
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

f32 M11_M11_Guystrikingout_HitOnPartyGirlState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Guystrikingout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->pendingActor = 0;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M11_M11_Guystrikingout_ApproachPendingActor_Frame M11_M11_Guystrikingout_ApproachPendingActor;
    M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner_Frame M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Guystrikingout_HitOnPartyGirlState_run_Children;

f32 M11_M11_Guystrikingout_HitOnPartyGirlState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Guystrikingout_HitOnPartyGirlState_run_Frame *frame;
    volatile M11_M11_Guystrikingout_HitOnPartyGirlState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Guystrikingout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Guystrikingout_HitOnPartyGirlState_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Guystrikingout_HitOnPartyGirlState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Guystrikingout_HitOnPartyGirlState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Guystrikingout_HitOnPartyGirlState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->pendingActor;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = (vframe->callResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->pendingActor;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner_fc);
        return SC_CONTINUE;
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M11_M11_Guystrikingout_ApproachPendingActor_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_StartState);
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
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

void M11_M11_Guystrikingout_HitOnPartyGirlState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF area;
        REF actor;
    } CheckInsideEvent;
    M11_M11_Guystrikingout_Variables *variables = pSS->m_pScriptVariables;
    ScriptStateTransitionFrame *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    const CheckInsideEvent *event = pData;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (variables->nextApproachTime < ScriptImports.Engine__Gettime() &&
        !ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
        if (event->area == variables->strikeOutArea) {
            variables->pendingActor = event->actor;
            frame->target = &M11_M11_Guystrikingout_StrikeOutWithActorState;
            __ob_rt_call_state(pSS, &frame->header, 4, &__ob_rt_change_state);
        } else if (event->area == variables->hitOnArea) {
            variables->pendingActor = event->actor;
            frame->target = &M11_M11_Guystrikingout_HitOnPartyGirlState;
            __ob_rt_call_state(pSS, &frame->header, 5, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M11_M11_Guystrikingout_HitOnPartyGirlState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M11_M11_Guystrikingout_HitOnPartyGirlState_on_checkinsideenter(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M11_M11_Guystrikingout_WaitSeconds_Frame M11_M11_Guystrikingout_WaitSeconds;
} M11_M11_Guystrikingout_WalkToRandomSpotState_run_Children;

f32 M11_M11_Guystrikingout_WalkToRandomSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Guystrikingout_WalkToRandomSpotState_run_Frame *frame = (M11_M11_Guystrikingout_WalkToRandomSpotState_run_Frame *)pFrame;
    M11_M11_Guystrikingout_Variables *variables = pSS->m_pScriptVariables;
    M11_M11_Guystrikingout_WalkToRandomSpotState_Variables *state = pSS->m_pStateVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Guystrikingout_WalkToRandomSpotState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Guystrikingout_WalkToRandomSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((s8)variables->savedSpot != 0) {
            state->spot = variables->savedSpot;
        } else {
            state->spot = ScriptImports.Engine__Randomrange(0, state->spotCount);
        }
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target =
            ScriptImports.Zlist__Getref(variables->spots, (s8)state->spot);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;

        frame->approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)child)->result;
        ((volatile M11_M11_Guystrikingout_WaitSeconds_Frame *)child)->duration = ScriptImports.Engine__Randomrange(10, 40);
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Guystrikingout_WaitSeconds_fc);
        return SC_CONTINUE;
    }
    case 3:
        variables->savedSpot = 0;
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

f32 M11_M11_Guystrikingout_PlayHitOnPartyGirlOneLiner(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 lineRoll;
    } OnelineFrame;
    typedef char check_oneline_frame[(sizeof(void *) != 4 || sizeof(OnelineFrame) == 0x18) ? 1 : -1];
    OnelineFrame *pFrame = (OnelineFrame *)__ob_rt_frame(pSS);
    M11_M11_Guystrikingout_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            pFrame->lineRoll = ScriptImports.Engine__Random() * 4.0f;
            if (pFrame->lineRoll < 2.0f) {
                if (pFrame->lineRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GuestMaleHitsOnPartyGirlGoth/M11_GMHOPGG_01GMC");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GuestMaleHitsOnPartyGirlGoth/M11_GMHOPGG_02GMC");
                }
            } else {
                if (pFrame->lineRoll < 3.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GuestMaleHitsOnPartyGirlGoth/M11_GMHOPGG_03GMC");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GuestMaleHitsOnPartyGirlGoth/M11_GMHOPGG_04GMC");
                }
            }
            variables->nextApproachTime = ScriptImports.Engine__Gettime() + 20.0f;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Guystrikingout_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Guystrikingout_root_enter_fc);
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

void M11_M11_Guystrikingout_StaticImports(ScriptState *pSS) {
}

void M11_M11_Guystrikingout_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M11_M11_Guystrikingout_WaitSeconds_Children;

f32 M11_M11_Guystrikingout_WaitSeconds(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Guystrikingout_WaitSeconds_Frame *frame;
    volatile M11_M11_Guystrikingout_WaitSeconds_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Guystrikingout_WaitSeconds_Frame *)pFrame;
    vframe = (volatile M11_M11_Guystrikingout_WaitSeconds_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Guystrikingout_WaitSeconds_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Guystrikingout_WaitSeconds_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->flag18_0 = 0;
        *(volatile f32 *)&frame->waitUntil = ScriptImports.Engine__Gettime() + vframe->duration;
    case 2:
    case 3:
check_wait_deadline:
        if (vframe->waitUntil <= ScriptImports.Engine__Gettime()) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        if (*(volatile u8 *)&frame->waitFlags & 1) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        if (0.5f < ScriptImports.Engine__Gettime()) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 6:
    case 7:
        vframe->flag18_0 = *(volatile u8 *)&frame->waitFlags;
        goto check_wait_deadline;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M11_M11_Guystrikingout_ApproachPendingActor_Children;

f32 M11_M11_Guystrikingout_ApproachPendingActor(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reached : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    typedef struct {
        LocalVarEntry header;
        u8 reachedActor : 1;
    } ApproachFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    enum { AmbientPlaybackMode = 5 };
    typedef char check_approach_layout[(sizeof(void *) != 4 ||
                                           (sizeof(ApproachFrame) == 0x18 && sizeof(ApproachPointArguments) == 0x20 &&
                                               sizeof(AmbientArguments) == 0x1c))
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Guystrikingout_ApproachPendingActor_Frame *vframe = (volatile M11_M11_Guystrikingout_ApproachPendingActor_Frame *)pFrame;
    const M11_M11_Guystrikingout_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Guystrikingout_ApproachPendingActor_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Guystrikingout_ApproachPendingActor_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = variables->pendingActor;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 0;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile ApproachFrame *)pFrame)->reachedActor = ((const ApproachPointArguments *)pFrame->m_pNextVariables)->reached;
        if (!vframe->reachedActor) {
            pFrame->m_lFunctionIndex = 6;
            return 0.1f;
        }
        ((volatile AmbientArguments *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile AmbientArguments *)pFrame->m_pNextVariables)->mode = AmbientPlaybackMode;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Guystrikingout_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Guystrikingout_UnpackStaticResources(ScriptState *pSS) {
}
