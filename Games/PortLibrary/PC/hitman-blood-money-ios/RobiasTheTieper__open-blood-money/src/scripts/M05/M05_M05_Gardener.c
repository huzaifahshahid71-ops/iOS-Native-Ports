#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M05_M05_GARDENER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 gardenerFlags; \
        struct { \
            u8 strangerInside : 1; \
            u8 flag290_1 : 1; \
            u8 isKneeling : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 unknown294; \
    s32 nextSpeechTime; \
    REF workPoint; \
    REF gardenerSuit; \
    ScriptReference hedgeClipper; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    conversationPartner; \
    REF conversationTarget; \
    REF hedgeObject; \
    REF hedgeTarget; \
    anim trimAnim; \
    anim carryAnim; \
    u16 gardeningGetDownAnim; \
    anim getUpClip; \
    anim idleLookAnim; \
    u8 unknown2C2[2]; \
    s32 hasSpecialTask;

typedef struct {
    M05_M05_GARDENER_VARIABLES
} M05_M05_Gardener_Variables;
typedef char check_m05_m05_gardener_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Gardener_Variables) == 0x2c8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 resultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            anim clip;
        };
    };
} M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame;
typedef char check_m05_m05_gardener_playscriptupperbodyanimation_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SPEAKTRESPASSWARNING_ARGUMENTS
} M05_M05_Gardener_SpeakTrespassWarning_Frame;
typedef char check_m05_m05_gardener_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Gardener_SpeakTrespassWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_WARNABOUTTRESPASSING_ARGUMENTS
    union {
        u32 trespassFlags;
        struct {
            u8 turnedToHitman : 1;
            u8 turnedToTrespasser : 1;
            u8 turnedAfterWarning : 1;
            u8 keepWarning : 1;
            u8 hitmanVisible : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 followResult;
    s32 approachResult;
    s32 warnings;
    f32 hitmanDistance;
    f32 warningDeadline;
    f32 warningDuration;
    f32 warningStart;
    f32 warningInterval;
    f32 nextWarningTime;
    s32 searchResult;
} M05_M05_Gardener_WarnAboutTrespassing_Frame;
typedef char check_m05_m05_gardener_warnabouttrespassing_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Gardener_WarnAboutTrespassing_Frame) == 0x68) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 resultFlags;
        struct {
            u8 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 resultFlagsPad;
    u8 unknown16;
    u8 unknown17;
} M05_M05_Gardener_root_enter_Frame;
typedef char check_m05_m05_gardener_root_enter_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Gardener_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 flag14_3 : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 clipperApproachResult;
    s32 workApproachResult;
} M05_M05_Gardener_GardenState_run_Frame;
typedef char check_m05_m05_gardener_gardenstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Gardener_GardenState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M05_M05_Gardener_StartGardenConversationState_run_Frame;
typedef char check_m05_m05_gardener_startgardenconversationstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Gardener_StartGardenConversationState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 flag14_1 : 1;
            u16 : 14;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M05_M05_Gardener_NeighborAccessSpeechState_run_Frame;
typedef char check_m05_m05_gardener_neighboraccessspeechstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Gardener_NeighborAccessSpeechState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 speech1Result;
    s32 speech2Result;
    s32 speech3Result;
    f32 speechRoll;
} M05_M05_Gardener_TrimHedgesSpeechState_run_Frame;
typedef char check_m05_m05_gardener_trimhedgesspeechstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Gardener_TrimHedgesSpeechState_run_Frame) == 0x28) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_root_enter_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ApproachHitmanIfFar_fc;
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
extern const STATECONTROLLER Alllevels_Human_HideFromThreatState;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern u32 Alllevels_Civilian_savedTrespassWarner;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M05_M05_Gardener_PlayScriptUpperBodyAnimation_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_PlayGardeningGetDownAnimation_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_WarnAboutTrespassing_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_state1_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_GardenState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_GardenState_run_fc;
const STATECONTROLLER M05_M05_Gardener_GardenState;
const FUNCTIONCONTROLLER M05_M05_Gardener_StartGardenConversationState_run_fc;
const STATECONTROLLER M05_M05_Gardener_StartGardenConversationState;
const FUNCTIONCONTROLLER M05_M05_Gardener_NeighborAccessSpeechState_run_fc;
const STATECONTROLLER M05_M05_Gardener_NeighborAccessSpeechState;
const STATECONTROLLER M05_M05_Gardener_state1;
const FUNCTIONCONTROLLER M05_M05_Gardener_TrimHedgesSpeechState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_TrimHedgesSpeechState_run_fc;
const STATECONTROLLER M05_M05_Gardener_TrimHedgesSpeechState;
const FUNCTIONCONTROLLER M05_M05_Gardener_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_SpeakTrespassWarning_fc;
const FUNCTIONCONTROLLER M05_M05_Gardener_root_run_fc;
const STATECONTROLLER M05_M05_Gardener_root;
const FUNCTIONCONTROLLER M05_M05_Gardener_PlayKneelingAnimation_fc;
f32 M05_M05_Gardener_PlayScriptUpperBodyAnimation(ScriptState *pSS);
f32 M05_M05_Gardener_PlayGardeningGetDownAnimation(ScriptState *pSS);
f32 M05_M05_Gardener_root_enter(ScriptState *pSS);
f32 M05_M05_Gardener_WarnAboutTrespassing(ScriptState *pSS);
void M05_M05_Gardener_Imports(ScriptState *pSS);
void M05_M05_Gardener_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Gardener_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Gardener_state1_enter(ScriptState *pSS);
f32 M05_M05_Gardener_GardenState_enter(ScriptState *pSS);
void M05_M05_Gardener_GardenState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Gardener_GardenState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Gardener_GardenState_run(ScriptState *pSS);
f32 M05_M05_Gardener_StartGardenConversationState_run(ScriptState *pSS);
f32 M05_M05_Gardener_NeighborAccessSpeechState_run(ScriptState *pSS);
void M05_M05_Gardener_StartGardenConversationState_on_m05_startgardenconversation(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Gardener_StartGardenConversationState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Gardener_TrimHedgesSpeechState_enter(ScriptState *pSS);
f32 M05_M05_Gardener_TrimHedgesSpeechState_run(ScriptState *pSS);
f32 M05_M05_Gardener_OnFleeStarted(ScriptState *pSS);
f32 M05_M05_Gardener_ReactToThreateningPerception(ScriptState *pSS);
void M05_M05_Gardener_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Gardener_SpeakTrespassWarning(ScriptState *pSS);
f32 M05_M05_Gardener_root_run(ScriptState *pSS);
void M05_M05_Gardener_StaticImports(ScriptState *pSS);
void M05_M05_Gardener_Initialize(void);
f32 M05_M05_Gardener_PlayKneelingAnimation(ScriptState *pSS);
void M05_M05_Gardener_UnpackResources(ScriptState *pSS);
void M05_M05_Gardener_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Gardener_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &M05_M05_Gardener_ReactToThreateningPerception_fc,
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
    &M05_M05_Gardener_OnFleeStarted_fc,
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
    &M05_M05_Gardener_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Civilian_ReactToPerceivedEvent_fc,
    &Alllevels_Civilian_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Civilian_InvestigateDistractionSound_fc,
    &M05_M05_Gardener_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &M05_M05_Gardener_PlayKneelingAnimation_fc,
};
static const STATECONTROLLER *const M05_M05_Gardener_virtual_states[] = {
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
const FUNCTIONCONTROLLER M05_M05_Gardener_PlayScriptUpperBodyAnimation_fc = { M05_M05_Gardener_PlayScriptUpperBodyAnimation, sizeof(M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_PlayGardeningGetDownAnimation_fc = { M05_M05_Gardener_PlayGardeningGetDownAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_root_enter_fc = { M05_M05_Gardener_root_enter, sizeof(M05_M05_Gardener_root_enter_Frame), SC_LOCALS_SIZE(M05_M05_Gardener_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_WarnAboutTrespassing_fc = { M05_M05_Gardener_WarnAboutTrespassing, sizeof(M05_M05_Gardener_WarnAboutTrespassing_Frame), SC_LOCALS_SIZE(M05_M05_Gardener_WarnAboutTrespassing_Frame, trespassFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_state1_enter_fc = { M05_M05_Gardener_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_GardenState_enter_fc = { M05_M05_Gardener_GardenState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_GardenState_run_fc = { M05_M05_Gardener_GardenState_run, sizeof(M05_M05_Gardener_GardenState_run_Frame), SC_LOCALS_SIZE(M05_M05_Gardener_GardenState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_StartGardenConversationState_run_fc = { M05_M05_Gardener_StartGardenConversationState_run, sizeof(M05_M05_Gardener_StartGardenConversationState_run_Frame), SC_LOCALS_SIZE(M05_M05_Gardener_StartGardenConversationState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_NeighborAccessSpeechState_run_fc = { M05_M05_Gardener_NeighborAccessSpeechState_run, sizeof(M05_M05_Gardener_NeighborAccessSpeechState_run_Frame), SC_LOCALS_SIZE(M05_M05_Gardener_NeighborAccessSpeechState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_TrimHedgesSpeechState_enter_fc = { M05_M05_Gardener_TrimHedgesSpeechState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_TrimHedgesSpeechState_run_fc = { M05_M05_Gardener_TrimHedgesSpeechState_run, sizeof(M05_M05_Gardener_TrimHedgesSpeechState_run_Frame), SC_LOCALS_SIZE(M05_M05_Gardener_TrimHedgesSpeechState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_OnFleeStarted_fc = { M05_M05_Gardener_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_ReactToThreateningPerception_fc = { M05_M05_Gardener_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_SpeakTrespassWarning_fc = { M05_M05_Gardener_SpeakTrespassWarning, sizeof(M05_M05_Gardener_SpeakTrespassWarning_Frame), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_root_run_fc = { M05_M05_Gardener_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Gardener_PlayKneelingAnimation_fc = { M05_M05_Gardener_PlayKneelingAnimation, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Gardener_root = { &M05_M05_Gardener_root_run_fc, &M05_M05_Gardener_root_enter_fc, 0, 0, M05_M05_Gardener_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M05_M05_Gardener_GardenState = { &M05_M05_Gardener_GardenState_run_fc, &M05_M05_Gardener_GardenState_enter_fc, 0, M05_M05_Gardener_GardenState_messages, M05_M05_Gardener_functions, 3, 5, &M05_M05_Gardener_state1, 0 };
const STATECONTROLLER M05_M05_Gardener_StartGardenConversationState = { &M05_M05_Gardener_StartGardenConversationState_run_fc, 0, 0, M05_M05_Gardener_StartGardenConversationState_messages, M05_M05_Gardener_functions, 3, 5, &M05_M05_Gardener_state1, 0 };
const STATECONTROLLER M05_M05_Gardener_NeighborAccessSpeechState = { &M05_M05_Gardener_NeighborAccessSpeechState_run_fc, 0, 0, M05_M05_Gardener_StartGardenConversationState_messages, M05_M05_Gardener_functions, 3, 5, &M05_M05_Gardener_state1, 0 };
const STATECONTROLLER M05_M05_Gardener_state1 = { &SuspendState_run_fc, &M05_M05_Gardener_state1_enter_fc, 0, M05_M05_Gardener_StartGardenConversationState_messages, M05_M05_Gardener_functions, 2, 5, &M05_M05_Gardener_root, 0 };
const STATECONTROLLER M05_M05_Gardener_TrimHedgesSpeechState = { &M05_M05_Gardener_TrimHedgesSpeechState_run_fc, &M05_M05_Gardener_TrimHedgesSpeechState_enter_fc, 0, M05_M05_Gardener_StartGardenConversationState_messages, M05_M05_Gardener_functions, 3, 5, &M05_M05_Gardener_state1, 0 };
static const SCRIPTIMPORT M05_M05_Gardener_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Gardener_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Gardener = {
    "M05_M05_Gardener",
    sizeof(M05_M05_Gardener_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M05_M05_Gardener_root,
    &__ob_script_Alllevels_Civilian,
    M05_M05_Gardener_virtual_states,
    M05_M05_Gardener_ProcessMessage,
    M05_M05_Gardener_Initialize,
    M05_M05_Gardener_statics,
    M05_M05_Gardener_Imports,
    M05_M05_Gardener_StaticImports,
    M05_M05_Gardener_UnpackResources,
    M05_M05_Gardener_UnpackStaticResources,
    M05_M05_Gardener_properties
};

f32 M05_M05_Gardener_PlayScriptUpperBodyAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        if (ScriptImports.Zhm3Actor__Setscriptubanim(pSS->m_rThis, (s16)((volatile u16 *)&frame->resultFlags)[1]) != 0) {
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
            *(s8 *)&frame->resultFlags = 1;
            break;
        }
        *(s8 *)&frame->resultFlags = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Gardener_PlayGardeningGetDownAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 gardenerFlags;
    M05_M05_Gardener_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        gardenerFlags = pScriptVariables->gardenerFlags;
        if (!(gardenerFlags & 4)) {
            pScriptVariables->gardenerFlags = gardenerFlags | 4;
            next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            next->playbackMode = ANIMCON_StopMatching;
            next->clip = pScriptVariables->gardeningGetDownAnim;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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
    LocalVarEntry header;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame M05_M05_Gardener_PlayScriptUpperBodyAnimation;
} M05_M05_Gardener_root_enter_Children;

f32 M05_M05_Gardener_root_enter(ScriptState *pSS) {
    M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame *next;
    Alllevels_Human_AttachItemToRightHand_Frame *next2;
    LocalVarEntry *pFrame;
    M05_M05_Gardener_root_enter_Frame *frame;
    LocalVarEntry *child;
    M05_M05_Gardener_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Gardener_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Gardener_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Gardener_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        *(s16 *)&pScriptVariables->getUpClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Gardening_GetUp");
        *(s16 *)&pScriptVariables->gardeningGetDownAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Gardening_GetDown");
        *(s16 *)&pScriptVariables->idleLookAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Gardening_Down");
        *(s16 *)&pScriptVariables->trimAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/CutHedge");
        *(s16 *)&pScriptVariables->carryAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Hold_HedgeCutter");
        pScriptVariables->isKneeling = 0;
        pScriptVariables->strangerInside = 0;
        pScriptVariables->flag290_1 = 0;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        *(s32 *)&pScriptVariables->unknown294 = 0;
        *(s32 *)&pScriptVariables->nextSpeechTime = 0;
        *(const STATECONTROLLER **)&pScriptVariables->idleState = &M05_M05_Gardener_GardenState;
        if (*(s32 *)&pScriptVariables->hasSpecialTask == 0) {
            next2 = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
            next2->actor = pSS->m_rThis;
            *(s32 *)&next2->item = (s32) * (s32 *)&pScriptVariables->hedgeClipper;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        next = (M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame *)pFrame->m_pNextVariables;
        *(u8 *)&frame->resultFlags = (*(volatile u8 *)&frame->resultFlags & 0xFE) | (*(u8 *)&((Alllevels_Human_AttachItemToRightHand_Frame *)next)->frameFlags & 1);
        ((u16 *)&next->resultFlags)[1] = (u16) * (s16 *)&pScriptVariables->carryAnim;
        __ob_rt_call(pSS, pFrame, 4, &M05_M05_Gardener_PlayScriptUpperBodyAnimation_fc);
        return SC_CONTINUE;
    case 4:
        frame->resultFlags = (frame->resultFlags & ~2) | ((*(volatile u8 *)&((M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame *)pFrame->m_pNextVariables)->resultFlags & 1) << 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Human_SetRandomAngryMood_Frame Alllevels_Human_SetRandomAngryMood;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry noArguments;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Gardener_WarnAboutTrespassing_Children;

f32 M05_M05_Gardener_WarnAboutTrespassing(ScriptState *pSS) {
#if __GNUC__ == 3
#define TRESPASS_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define TRESPASS_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef struct {
        u32 importedFlags;
        u8 beforeHumanFlags[SC_MEMBER_OFFSET(M05_M05_Gardener_Variables, status) - SC_MEMBER_OFFSET(M05_M05_Gardener_Variables, lastVisualFlags)];
        u32 humanFlags;
        u8 beforeWarnings[SC_MEMBER_OFFSET(M05_M05_Gardener_Variables, civFlags) + 0x1 - SC_MEMBER_OFFSET(M05_M05_Gardener_Variables, secondsUntilDizzy)];
        s8 repeatedTrespasses;
        u8 beforeWarnedDress[SC_MEMBER_OFFSET(M05_M05_Gardener_Variables, warnedDress) - (SC_MEMBER_OFFSET(M05_M05_Gardener_Variables, civFlags) + 0x2)];
        ScriptReference warnedDress;
        ScriptReference warnedSource;
    } TrespassVariables;
    typedef struct {
        LocalVarEntry header;
        volatile ScriptPerception perception;
        volatile u8 turnedToHitman : 1;
        volatile u8 turnedToTrespasser : 1;
        volatile u8 turnedAfterWarning : 1;
        volatile u8 keepWarning : 1;
        volatile u8 hitmanVisible : 1;
        u8 : 3;
        volatile s32 followResult;
        volatile s32 approachResult;
        volatile s32 warnings;
        volatile f32 hitmanDistance;
        volatile f32 warningDeadline;
        volatile f32 warningDuration;
        volatile f32 warningStart;
        volatile f32 warningInterval;
        volatile f32 nextWarningTime;
        volatile s32 searchResult;
    } TrespassFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 stopDistance;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    } FollowArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 speed;
        f32 stopDistance;
        REF target;
        sptr options;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 duration;
        s32 delay;
        REF actor;
        s32 priority;
    } LookArguments;
    typedef struct {
        LocalVarEntry header;
        s32 warning;
    } WarningArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } TargetArguments;
    typedef char check_trespass_variables[(sizeof(void *) != 4 || (sizeof(TrespassVariables) == 0x27C && TRESPASS_OFFSET(TrespassVariables, humanFlags) == 0xEC && TRESPASS_OFFSET(TrespassVariables, repeatedTrespasses) == 0x271 && TRESPASS_OFFSET(TrespassVariables, warnedDress) == 0x274 && TRESPASS_OFFSET(TrespassVariables, warnedSource) == 0x278)) ? 1 : -1];
    typedef char check_trespass_frame[(sizeof(void *) != 4 || (sizeof(TrespassFrame) == 0x68 && TRESPASS_OFFSET(TrespassFrame, perception.source) == 0x28 && TRESPASS_OFFSET(TrespassFrame, followResult) == 0x40 && TRESPASS_OFFSET(TrespassFrame, hitmanDistance) == 0x4C && TRESPASS_OFFSET(TrespassFrame, nextWarningTime) == 0x60 && TRESPASS_OFFSET(TrespassFrame, searchResult) == 0x64)) ? 1 : -1];
    typedef char check_trespass_arguments[(sizeof(void *) != 4 || (TRESPASS_OFFSET(TurnArguments, tolerance) == 0x18 && TRESPASS_OFFSET(TurnArguments, target) == 0x1C && TRESPASS_OFFSET(WaypointArguments, waypoint) == 0x1C && TRESPASS_OFFSET(WaypointArguments, followUp) == 0x20 && TRESPASS_OFFSET(FollowArguments, followUp) == 0x20 && TRESPASS_OFFSET(ApproachArguments, options) == 0x24 && TRESPASS_OFFSET(AnimationArguments, clip) == 0x18 && TRESPASS_OFFSET(LookArguments, priority) == 0x24 && TRESPASS_OFFSET(TargetArguments, target) == 0x14)) ? 1 : -1];
    /* Big enough for every frame it calls (WarnAboutTrespassing_Children). */
    enum { MinimumChildFrame = sizeof(M05_M05_Gardener_WarnAboutTrespassing_Children),
        Play = 1,
        MaximumWarnings = 3,
        Unarmed = 0x8000,
        SkipFacingHitman = 0x100 };
    enum { EnterIdle = 3,
        SpeakWarning = 166 };
    TrespassFrame *pFrame;
    TrespassVariables *variables;
    const FUNCTIONCONTROLLER *const *controllers;
    u16 frameSize = MinimumChildFrame;
    u16 requiredSize;
    LocalVarEntry *child;
    u32 *const trespassAlert = (u32 *)&Alllevels_Civilian_savedTrespassWarner;

    pFrame = (TrespassFrame *)__ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        controllers = pSS->m_pFunctionsVirtualTable;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        requiredSize = controllers[EnterIdle]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = controllers[SpeakWarning]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->header.m_pNextVariables = child;
        if (child == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = frameSize;
        pFrame->header.m_lExitFunctionIndex = 30;
    case 1:
        if (pFrame->perception.source != variables->warnedSource || pFrame->perception.dress != variables->warnedDress) {
            variables->warnedSource = pFrame->perception.source;
            variables->warnedDress = pFrame->perception.dress;
            variables->repeatedTrespasses = 0;
        }
        __ob_rt_call(pSS, &pFrame->header, 2, &Alllevels_Human_SetRandomAngryMood_fc);
        return SC_CONTINUE;
    case 2:
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (variables->repeatedTrespasses >= MaximumWarnings) {
            ((ScriptStateChangeArguments *)pFrame->header.m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
            __ob_rt_call_state(pSS, &pFrame->header, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            ((volatile TurnArguments *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile TurnArguments *)pFrame->header.m_pNextVariables)->quickTurn = 1;
            ((volatile TurnArguments *)pFrame->header.m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, &pFrame->header, 4, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, &pFrame->header, 28, &Alllevels_Human_PlayTenseStandAnimation_fc);
        return SC_CONTINUE;
    case 4: {
        LocalVarEntry *result = pFrame->header.m_pNextVariables;
        pFrame->turnedToTrespasser = ((TurnArguments *)result)->turned;
        pFrame->warnings = 0;
        if (!(variables->importedFlags & Unarmed)) {
            volatile LookArguments *look = (volatile LookArguments *)result;
            look->actor = pSS->m_rThis;
            look->priority = 4;
            look->mode = Play;
            look->duration = 3.0f;
            look->delay = 0;
            __ob_rt_call_any(pSS, &pFrame->header, 5, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    }
    case 5: {
        LocalVarEntry *turn;
        pFrame->warningDuration = 30.0f;
        pFrame->warningInterval = pFrame->warningDuration * 0.3333333f;
        pFrame->warningStart = ScriptImports.Engine__Gettime();
        turn = pFrame->header.m_pNextVariables;
        pFrame->nextWarningTime = pFrame->warningStart + pFrame->warningInterval;
        pFrame->warningDeadline = pFrame->warningStart + pFrame->warningDuration;
        pFrame->keepWarning = 1;
        {
            volatile TurnArguments *vargs = (volatile TurnArguments *)turn;
            vargs->target = Alllevels_Perceptionconverter_savedHitman;
            vargs->quickTurn = 1;
        }
        ((volatile TurnArguments *)pFrame->header.m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, &pFrame->header, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 6:
        pFrame->turnedAfterWarning = ((TurnArguments *)pFrame->header.m_pNextVariables)->turned;
    case 7:
    case 8:
checkTrespass:
        if (pFrame->keepWarning) {
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            ((WarningArguments *)pFrame->header.m_pNextVariables)->warning = variables->repeatedTrespasses++;
            __ob_rt_call(pSS, &pFrame->header, 10, SC_VIRTUAL_FUNCTION(pSS, SpeakWarning));
            return SC_CONTINUE;
        }
    case 27:
    case 28:
        __ob_rt_call(pSS, &pFrame->header, 29, SC_VIRTUAL_FUNCTION(pSS, EnterIdle));
        return SC_CONTINUE;
    case 10:
        if (pFrame->warningDeadline < ScriptImports.Engine__Gettime() || variables->repeatedTrespasses >= MaximumWarnings) {
            ((ScriptStateChangeArguments *)pFrame->header.m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
            __ob_rt_call_state(pSS, &pFrame->header, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 11:
    case 12:
    case 13:
checkWarningTime:
        if (!(pFrame->nextWarningTime <= ScriptImports.Engine__Gettime()) && pFrame->keepWarning) {
            if (__ob_rt_check_timeout(pSS, 14)) {
                return 0.0f;
            }
        case 14:
            pFrame->hitmanDistance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
            pFrame->hitmanVisible = ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis);
            if (600.0f < pFrame->hitmanDistance || !pFrame->hitmanVisible) {
                if (pFrame->hitmanVisible) {
                    if (pFrame->hitmanDistance < 600.0f) {
                        ((volatile FollowArguments *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
                        ((volatile FollowArguments *)pFrame->header.m_pNextVariables)->stopDistance = -150.0f;
                        ((volatile FollowArguments *)pFrame->header.m_pNextVariables)->followUp = &Alllevels_Civilian_ApproachHitmanIfFar_fc;
                        __ob_rt_call(pSS, &pFrame->header, 15, &Alllevels_Basefunc_FollowObjectWalking_fc);
                        return SC_CONTINUE;
                    }
                    ((volatile ApproachArguments *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
                    ((volatile ApproachArguments *)pFrame->header.m_pNextVariables)->stopDistance = -150.0f;
                    ((volatile ApproachArguments *)pFrame->header.m_pNextVariables)->options = 0;
                    ((volatile ApproachArguments *)pFrame->header.m_pNextVariables)->speed = 20.0f;
                    __ob_rt_call(pSS, &pFrame->header, 16, &Alllevels_Basefunc_FollowObjectRunning_fc);
                    return SC_CONTINUE;
                }
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -150.0f);
                ((volatile WaypointArguments *)pFrame->header.m_pNextVariables)->waypoint = Alllevels_Perceptionconverter_savedHitman;
                ((volatile WaypointArguments *)pFrame->header.m_pNextVariables)->followUp = NULL;
                ((volatile WaypointArguments *)pFrame->header.m_pNextVariables)->faceWaypoint = 0;
                __ob_rt_call(pSS, &pFrame->header, 17, &Alllevels_Basefunc_RunToWaypoint_fc);
                return SC_CONTINUE;
            }
            ((volatile AnimationArguments *)pFrame->header.m_pNextVariables)->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            ((volatile AnimationArguments *)pFrame->header.m_pNextVariables)->mode = Play;
            __ob_rt_call(pSS, &pFrame->header, 18, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        } else {
        case 26:
            pFrame->nextWarningTime = pFrame->nextWarningTime + pFrame->warningInterval;
            goto checkTrespass;
        }
    case 15:
        pFrame->followResult = ((volatile FollowArguments *)pFrame->header.m_pNextVariables)->result;
    case 25:
updateTrespass:
        pFrame->hitmanVisible = ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis);
        pFrame->keepWarning = ScriptImports.Silevelcontrol__Ishitmantrespassing() &&
            (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) <= 1000.0f ||
                pFrame->hitmanVisible);
        goto checkWarningTime;
    case 16:
        pFrame->approachResult = ((volatile ApproachArguments *)pFrame->header.m_pNextVariables)->result;
        goto updateTrespass;
    case 17:
        pFrame->searchResult = ((volatile WaypointArguments *)pFrame->header.m_pNextVariables)->result;
        goto updateTrespass;
    case 18:
    case 19:
    case 20:
    case 24:
        if (!(300.0f <= ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) &&
            !(variables->humanFlags & SkipFacingHitman)) {
            if (__ob_rt_check_timeout(pSS, 21)) {
                return 0.0f;
            }
        case 21:
            ((volatile TurnArguments *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile TurnArguments *)pFrame->header.m_pNextVariables)->quickTurn = 0;
            ((volatile TurnArguments *)pFrame->header.m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, &pFrame->header, 22, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        goto updateTrespass;
    case 22:
        pFrame->turnedToHitman = ((TurnArguments *)pFrame->header.m_pNextVariables)->turned;
        ((volatile TargetArguments *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, &pFrame->header, 23, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 23:
        pFrame->header.m_lFunctionIndex = 24;
        return 0.25f;
    case 29:
        if (__ob_rt_check_timeout(pSS, 30)) {
            return 0.0f;
        }
    case 30:
        *trespassAlert = 0;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Gardener_Imports(ScriptState *pSS) {
    M05_M05_Gardener_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->conversationTarget, sizeof(pScriptVariables->conversationTarget));
    SF.Input(&pScriptVariables->conversationPartner, sizeof(pScriptVariables->conversationPartner));
    SF.Input(&pScriptVariables->workPoint, sizeof(pScriptVariables->workPoint));
    SF.Input(&pScriptVariables->hedgeTarget, sizeof(pScriptVariables->hedgeTarget));
    SF.Input(&pScriptVariables->hedgeClipper, sizeof(pScriptVariables->hedgeClipper));
    SF.Input(&pScriptVariables->gardenerSuit, sizeof(pScriptVariables->gardenerSuit));
    SF.Input(&pScriptVariables->hedgeObject, sizeof(pScriptVariables->hedgeObject));
    SF.Input(&pScriptVariables->hasSpecialTask, sizeof(pScriptVariables->hasSpecialTask));
}

void M05_M05_Gardener_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF sender;
        REF actor;
    } CheckInsideMessage;
    M05_M05_Gardener_Variables *pScriptVariables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    const CheckInsideMessage *entered = pData;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (entered->actor == ((uptr)pScriptVariables->conversationPartner)) {
        if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
            ((ScriptStateChangeArguments *)frame)->target = &M05_M05_Gardener_StartGardenConversationState;
            __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
        }
    } else {
        pScriptVariables->strangerInside = 1;
    }
    SF.Free(frame);
}

void M05_M05_Gardener_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M05_M05_Gardener_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->object != ((sptr)pScriptVariables->conversationPartner)) {
        pScriptVariables->strangerInside = 0;
    }
}

f32 M05_M05_Gardener_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Gardener_GardenState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Gardener_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Gardener_GardenState;
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Gardener_GardenState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Gardener_Variables *pScriptVariables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    const ScriptPerception *perception = pData;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_HitmanVisible && pScriptVariables->strangerInside) {
        if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == pScriptVariables->gardenerSuit) {
            ((ScriptStateChangeArguments *)frame)->target = &M05_M05_Gardener_NeighborAccessSpeechState;
            __ob_rt_call_state(pSS, frame, 24, &__ob_rt_change_state);
        } else {
            sc_forward_message(pSS, msg, pData);
        }
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

void M05_M05_Gardener_GardenState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M05_M05_Gardener_GardenState_on_perception(pSS, msg, pData);
        return;
    }
    M05_M05_Gardener_StartGardenConversationState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    LocalVarEntry header;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame M05_M05_Gardener_PlayScriptUpperBodyAnimation;
} M05_M05_Gardener_GardenState_run_Children;

f32 M05_M05_Gardener_GardenState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15[3];
        s32 clipperApproachResult;
        volatile s32 workApproachResult;
    } GardenerState2Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF item;
    } PickupClipperArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15;
        anim clip;
    } EquipUpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 options;
        u8 pad16[2];
        f32 timeout;
        volatile REF target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToFaceObjectArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;

    enum {
        MinCallFrameSize = sizeof(M05_M05_Gardener_GardenState_run_Children),
        TurnVirtualSlot = 0xC8 / 4,
        FlagNoClipper = 0x2
    };
    u16 allocSize = MinCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Gardener_Variables *vars = pSS->m_pScriptVariables;
    GardenerState2Frame *frame = (GardenerState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, TurnVirtualSlot)->m_lInputSize;
        LocalVarEntry *next;
        if (allocSize < slotSize) {
            allocSize = slotSize;
        }
        next = SF.Alloc(allocSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = allocSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != (REF)vars->hedgeClipper &&
            vars->hasSpecialTask == 0) {
            if (ScriptImports.Item__Getowner((REF)vars->hedgeClipper) == 0 &&
                !(ScriptImports.Scene__Getdistancebetweenobjects((REF)vars->hedgeClipper, vars->workPoint) > 1000.0f)) {
                volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
                args->target = (REF)vars->hedgeClipper;
                args->callback = NULL;
                args->runFollowUp = 0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            }
mark_no_clipper:
            vars->gardenerFlags |= FlagNoClipper;
        }
check_rhand:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            ((volatile EquipUpperBodyArguments *)pFrame->m_pNextVariables)->clip = vars->carryAnim;
            __ob_rt_call(pSS, pFrame, 4, &M05_M05_Gardener_PlayScriptUpperBodyAnimation_fc);
            return SC_CONTINUE;
        } else {
approach_work_point:
            {
                volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
                args->target = vars->workPoint;
                args->callback = NULL;
                args->runFollowUp = 0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            }
        }
    case 2: {
        PickupClipperArguments *args = (PickupClipperArguments *)pFrame->m_pNextVariables;
        frame->clipperApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        args->item = (REF)vars->hedgeClipper;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->stepFlags.b0 = ((const PickupClipperArguments *)pFrame->m_pNextVariables)->result.b0;
        if (frame->stepFlags.b0) {
            vars->gardenerFlags &= ~FlagNoClipper;
        } else {
            goto mark_no_clipper;
        }
        goto check_rhand;
    case 4:
        frame->stepFlags.b1 = ((const EquipUpperBodyArguments *)pFrame->m_pNextVariables)->result.b0;
        goto approach_work_point;
    case 5: {
        s32 special = vars->hasSpecialTask;
        frame->workApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        if (special == 0) {
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->hedgeTarget;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, TurnVirtualSlot));
            return SC_CONTINUE;
        } else {
            ((TurnToFaceObjectArgs *)pFrame->m_pNextVariables)->target = vars->hedgeTarget;
            ((TurnToFaceObjectArgs *)pFrame->m_pNextVariables)->options.b0 = 0;
            ((TurnToFaceObjectArgs *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    }
    case 6:
        frame->stepFlags.b2 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
after_turn:
        if (vars->hasSpecialTask == 0 && !(vars->gardenerFlags & FlagNoClipper)) {
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 19, &M05_M05_Gardener_PlayGardeningGetDownAnimation_fc);
        return SC_CONTINUE;
    case 7:
        frame->stepFlags.b3 = ((const TurnToFaceObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        goto after_turn;
    case 8:
        if (ScriptImports.Engine__Random() > 0.5f) {
            __ob_rt_call(pSS, pFrame, 9, &M05_M05_Gardener_PlayGardeningGetDownAnimation_fc);
            return SC_CONTINUE;
        }
    case 12:
        SF.SendCommand(vars->hedgeObject, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
    case 13: {
        volatile AnimPlayArguments *args;
        ScriptImports.Item__Useitemactivateanimation((REF)vars->hedgeClipper);
        args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->trimAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleLookAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleLookAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 11:
        __ob_rt_call(pSS, pFrame, 12, &M05_M05_Gardener_PlayKneelingAnimation_fc);
        return SC_CONTINUE;
    case 14:
        SF.SendCommand(vars->hedgeObject, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 15)) {
            return 0.0f;
        }
    case 15: {
        volatile AnimPlayArguments *args;
        ScriptImports.Item__Useitemactivateanimation((REF)vars->hedgeClipper);
        args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->trimAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 16:
        SF.SendCommand(vars->hedgeObject, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 17)) {
            return 0.0f;
        }
    case 17: {
        volatile AnimPlayArguments *args;
        ScriptImports.Item__Useitemactivateanimation((REF)vars->hedgeClipper);
        args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->trimAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 18:
    case 23:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 19: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleLookAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 20: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleLookAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 21: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleLookAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 22:
        __ob_rt_call(pSS, pFrame, 23, &M05_M05_Gardener_PlayKneelingAnimation_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame M05_M05_Gardener_PlayScriptUpperBodyAnimation;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Gardener_StartGardenConversationState_run_Children;

f32 M05_M05_Gardener_StartGardenConversationState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Gardener_StartGardenConversationState_run_Frame *frame;
    volatile M05_M05_Gardener_StartGardenConversationState_run_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Gardener_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Gardener_StartGardenConversationState_run_Frame *)pFrame;
    vframe = (volatile M05_M05_Gardener_StartGardenConversationState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Gardener_StartGardenConversationState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Gardener_StartGardenConversationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->hasSpecialTask == 0) {
            *(volatile u16 *)&((M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame *)pFrame->m_pNextVariables)->clip = (u16)pScriptVariables->carryAnim;
            __ob_rt_call(pSS, pFrame, 2, &M05_M05_Gardener_PlayScriptUpperBodyAnimation_fc);
            return SC_CONTINUE;
        case 2:
            vframe->resultFlags = (frame->resultFlags & 0xFE) | (*(volatile u8 *)&((M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame *)pFrame->m_pNextVariables)->resultFlags & 1);
        }
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Gardener_PlayKneelingAnimation_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)pScriptVariables->conversationPartner;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 4:
        frame->resultFlags = (vframe->resultFlags & 0xFD) | ((*(u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) * 2);
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/NeighborAccess/M05_NA_03TFAN");
        pFrame->m_lFunctionIndex = 6;
        return 5.0f;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Gardener_GardenState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame M05_M05_Gardener_PlayScriptUpperBodyAnimation;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Gardener_NeighborAccessSpeechState_run_Children;

f32 M05_M05_Gardener_NeighborAccessSpeechState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
    } GardenerState4Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15;
        anim clip;
    } EquipUpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;

    enum { CallFrameSize = sizeof(M05_M05_Gardener_NeighborAccessSpeechState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Gardener_Variables *vars = pSS->m_pScriptVariables;
    GardenerState4Frame *frame = (GardenerState4Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->hasSpecialTask == 0) {
            ((volatile EquipUpperBodyArguments *)pFrame->m_pNextVariables)->clip = vars->carryAnim;
            __ob_rt_call(pSS, pFrame, 2, &M05_M05_Gardener_PlayScriptUpperBodyAnimation_fc);
            return SC_CONTINUE;
        case 2:
            frame->stepFlags.b0 = ((const EquipUpperBodyArguments *)pFrame->m_pNextVariables)->result.b0;
        }
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Gardener_PlayKneelingAnimation_fc);
        return SC_CONTINUE;
    case 3:
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 4: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->stepFlags.b1 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
        if (ScriptImports.Engine__Gettime() > (f32)vars->nextSpeechTime) {
            vars->nextSpeechTime = (s32)(ScriptImports.Engine__Gettime() + 15.0f);
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M05/Oneliners/NeighborAccess/M05_NA_03TFAN");
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Gardener_GardenState;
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

void M05_M05_Gardener_StartGardenConversationState_on_m05_startgardenconversation(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Gardener_TrimHedgesSpeechState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M05_M05_Gardener_StartGardenConversationState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m05_startgardenconversation:
        M05_M05_Gardener_StartGardenConversationState_on_m05_startgardenconversation(pSS, msg, pData);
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

f32 M05_M05_Gardener_TrimHedgesSpeechState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    M05_M05_Gardener_PlayScriptUpperBodyAnimation_Frame M05_M05_Gardener_PlayScriptUpperBodyAnimation;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Gardener_TrimHedgesSpeechState_run_Children;

f32 M05_M05_Gardener_TrimHedgesSpeechState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15[3];
        volatile s32 speech1Result;
        volatile s32 speech2Result;
        volatile s32 speech3Result;
        volatile f32 speechRoll;
    } GardenerState5Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15;
        anim clip;
    } EquipUpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speechResource;
    } SpeechArguments;

    enum { CallFrameSize = sizeof(M05_M05_Gardener_TrimHedgesSpeechState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Gardener_Variables *vars = pSS->m_pScriptVariables;
    GardenerState5Frame *frame = (GardenerState5Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->hasSpecialTask == 0) {
            ((volatile EquipUpperBodyArguments *)pFrame->m_pNextVariables)->clip = vars->carryAnim;
            __ob_rt_call(pSS, pFrame, 2, &M05_M05_Gardener_PlayScriptUpperBodyAnimation_fc);
            return SC_CONTINUE;
        case 2:
            frame->stepFlags.b0 = ((const EquipUpperBodyArguments *)pFrame->m_pNextVariables)->result.b0;
        }
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Gardener_PlayKneelingAnimation_fc);
        return SC_CONTINUE;
    case 3:
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->conversationTarget;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 4:
        frame->stepFlags.b1 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        pFrame->m_lFunctionIndex = 5;
        return 2.5f;
    case 5:
        frame->speechRoll = ScriptImports.Engine__Random() * 3.0f;
        if (frame->speechRoll < 2.0f) {
            if (frame->speechRoll < 1.0f) {
                ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                    "/M05/Oneliners/NeighborTrimHedges/M05_NTH_01TFANC";
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            } else {
                ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                    "/M05/Oneliners/NeighborTrimHedges/M05_NTH_02TFANC";
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        } else {
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/M05/Oneliners/NeighborTrimHedges/M05_NTH_03TFANC";
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 6:
        frame->speech1Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
return_to_trimming:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Gardener_GardenState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
        frame->speech2Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        goto return_to_trimming;
    case 8:
        frame->speech3Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        goto return_to_trimming;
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

f32 M05_M05_Gardener_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 owner;
    M05_M05_Gardener_Variables *pScriptVariables;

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
        if (pScriptVariables->hasSpecialTask == 0) {
            owner = ScriptImports.Item__Getowner(pScriptVariables->hedgeClipper);
            if (owner == pSS->m_rThis) {
                ScriptImports.Item__Sliprighthanditem(owner);
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
                return SC_CONTINUE;
            }
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Gardener_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 owner;
    M05_M05_Gardener_Variables *pScriptVariables;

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
        if (pScriptVariables->hasSpecialTask == 0) {
            owner = ScriptImports.Item__Getowner(pScriptVariables->hedgeClipper);
            if (owner == pSS->m_rThis) {
                ScriptImports.Item__Sliprighthanditem(owner);
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
                return SC_CONTINUE;
            }
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Gardener_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M05_M05_Gardener_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M05_M05_Gardener_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M05_M05_Gardener_SpeakTrespassWarning(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M05_M05_Gardener_SpeakTrespassWarning_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M05_M05_Gardener_SpeakTrespassWarning_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch (vframe->warning) {
        case 0:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/NeighborAccess/M05_NA_01TFAN");
            break;
        case 2:
        default:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/NeighborAccess/M05_NA_04TFAN");
            break;
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/NeighborAccess/M05_NA_02TFAN");
            break;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Gardener_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M05_M05_Gardener_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Gardener_root_enter_fc);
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

void M05_M05_Gardener_StaticImports(ScriptState *pSS) {
}

void M05_M05_Gardener_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
} M05_M05_Gardener_PlayKneelingAnimation_Children;

f32 M05_M05_Gardener_PlayKneelingAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimationArguments;
    enum { Kneeling = 4 };
    enum { ChildFrameSize = sizeof(M05_M05_Gardener_PlayKneelingAnimation_Children),
        PlayOnceMode = 1,
        LoopMode = 5 };
    LocalVarEntry *pFrame;
    M05_M05_Gardener_Variables *gardener;

    pFrame = __ob_rt_frame(pSS);
    gardener = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (gardener->gardenerFlags & Kneeling) {
            PlayAnimationArguments *play;
            gardener->isKneeling = 0;
            play = (PlayAnimationArguments *)pFrame->m_pNextVariables;
            play->mode = PlayOnceMode;
            play->clip = gardener->getUpClip;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile PlayAnimationArguments *play = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
        play->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        play->mode = LoopMode;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Gardener_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Gardener_UnpackStaticResources(ScriptState *pSS) {
}
