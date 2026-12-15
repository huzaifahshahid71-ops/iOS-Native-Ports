#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "M06_M06_Socializingtourist.h"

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
    s32 approachResult;
    REF partnerScript;
    const FUNCTIONCONTROLLER *followUp;
    s32 moveResult;
    v3 dancePosition;
} M06_M06_Socializingtourist_ApproachDancePartnerState_run_Frame;
typedef char check_m06_m06_socializingtourist_approachdancepartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtourist_ApproachDancePartnerState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
    REF spot;
    const FUNCTIONCONTROLLER *callback;
} M06_M06_Socializingtourist_WalkToAlternateSpotState_run_Frame;
typedef char check_m06_m06_socializingtourist_walktoalternatespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtourist_WalkToAlternateSpotState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptBool unknown14;
    u8 unknown15[3];
    s32 partner;
} M06_M06_Socializingtourist_AcceptDanceRequest_Frame;
typedef char check_m06_m06_socializingtourist_acceptdancerequest_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtourist_AcceptDanceRequest_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 idx;
    s32 pick;
    s32 remaining;
    s32 randomSpot;
    u8 unknown24[4];
} M06_M06_Socializingtourist_ChooseAlternateSpot_Frame;
typedef char check_m06_m06_socializingtourist_choosealternatespot_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtourist_ChooseAlternateSpot_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 idx;
    s32 pick;
    s32 remaining;
} M06_M06_Socializingtourist_ChoosePrimarySpot_Frame;
typedef char check_m06_m06_socializingtourist_chooseprimaryspot_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtourist_ChoosePrimarySpot_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnRes1 : 1;
            u8 turnRes2 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 genderSum;
    f32 endTime;
    REF partnerScript;
    s32 partnerGender;
    s32 selfGender;
} M06_M06_Socializingtourist_TalkToPartnerState_run_Frame;
typedef char check_m06_m06_socializingtourist_talktopartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtourist_TalkToPartnerState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 alienAccept : 1;
            u8 flag14_1 : 1;
            u8 bothMale : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 scanIdx;
    REF candidateScript;
    u8 unknown20[4];
    s32 candidateGender;
    s32 selfGender;
} M06_M06_Socializingtourist_WalkToSpotState_run_Frame;
typedef char check_m06_m06_socializingtourist_walktospotstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtourist_WalkToSpotState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 savedBit12 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 tension;
} M06_M06_Socializingtourist_SocialAnimationState_run_Frame;
typedef char check_m06_m06_socializingtourist_socialanimationstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtourist_SocialAnimationState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern s8 M06_M06_Socializingtourist_savedPrimarySpotsExhausted[3];
extern s8 M06_M06_Socializingtourist_savedAlternateSpotsExhausted[3];
extern s8 M06_M06_Socializingtourist_savedPrimarySpotOwners[33];
extern u8 M06_M06_Socializingtourist_savedStatic13;
extern u8 M06_M06_Socializingtourist_savedStatic12;
extern u8 M06_M06_Socializingtourist_savedPrimarySpotCount;
extern u8 M06_M06_Socializingtourist_savedGroupCount;
extern u8 M06_M06_Socializingtourist_savedTouristCount;
extern u8 M06_M06_Socializingtourist_savedActiveTouristIndex;
extern u8 M06_M06_Socializingtourist_savedAlternateSpotCount;
extern u8 M06_M06_Socializingtourist_savedHasActiveTourist;
extern REF M06_M06_Socializingtourist_savedScripts[60];
extern s8 M06_M06_Socializingtourist_savedSpotSelectionOrder[63];
extern s8 M06_M06_Socializingtourist_savedAlternateSpotOwners[63];

const FUNCTIONCONTROLLER M06_M06_Socializingtourist_ApproachDancePartnerState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_ApproachDancePartnerState_run_fc;
const STATECONTROLLER M06_M06_Socializingtourist_ApproachDancePartnerState;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_TalkToPartnerState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_TalkToPartnerState_destroy_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_TalkToPartnerState_run_fc;
const STATECONTROLLER M06_M06_Socializingtourist_TalkToPartnerState;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_ChoosePrimarySpot_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_ChooseAlternateSpot_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_root_run_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_CheckPrimarySpotStillOwned_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_CheckAlternateSpotStillOwned_fc;
const STATECONTROLLER M06_M06_Socializingtourist_root;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToSpotState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToSpotState_destroy_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToSpotState_run_fc;
const STATECONTROLLER M06_M06_Socializingtourist_WalkToSpotState;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WatchHitmanState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WatchHitmanState_run_fc;
const STATECONTROLLER M06_M06_Socializingtourist_WatchHitmanState;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_SocialAnimationState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_SocialAnimationState_run_fc;
const STATECONTROLLER M06_M06_Socializingtourist_SocialAnimationState;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_StartWalkingToSpot_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToAlternateSpotState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToAlternateSpotState_run_fc;
const STATECONTROLLER M06_M06_Socializingtourist_WalkToAlternateSpotState;
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_AcceptDanceRequest_fc;
f32 M06_M06_Socializingtourist_ApproachDancePartnerState_enter(ScriptState *pSS);
f32 M06_M06_Socializingtourist_ApproachDancePartnerState_run(ScriptState *pSS);
f32 M06_M06_Socializingtourist_TalkToPartnerState_enter(ScriptState *pSS);
f32 M06_M06_Socializingtourist_TalkToPartnerState_destroy(ScriptState *pSS);
f32 M06_M06_Socializingtourist_TalkToPartnerState_run(ScriptState *pSS);
f32 M06_M06_Socializingtourist_root_enter(ScriptState *pSS);
f32 M06_M06_Socializingtourist_ChoosePrimarySpot(ScriptState *pSS);
f32 M06_M06_Socializingtourist_ChooseAlternateSpot(ScriptState *pSS);
void M06_M06_Socializingtourist_Imports(ScriptState *pSS);
void M06_M06_Socializingtourist_on_evm06cometomefordancing(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Socializingtourist_on_evm06donedancingwithotherguest(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Socializingtourist_on_evm06donedancingwithyou(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Socializingtourist_on_evm06imhereletsdance(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Socializingtourist_OnFleeStarted(ScriptState *pSS);
void M06_M06_Socializingtourist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Socializingtourist_root_run(ScriptState *pSS);
f32 M06_M06_Socializingtourist_CheckPrimarySpotStillOwned(ScriptState *pSS);
f32 M06_M06_Socializingtourist_CheckAlternateSpotStillOwned(ScriptState *pSS);
void M06_M06_Socializingtourist_StaticImports(ScriptState *pSS);
void M06_M06_Socializingtourist_Initialize(void);
f32 M06_M06_Socializingtourist_WalkToSpotState_enter(ScriptState *pSS);
f32 M06_M06_Socializingtourist_WalkToSpotState_destroy(ScriptState *pSS);
f32 M06_M06_Socializingtourist_WalkToSpotState_run(ScriptState *pSS);
f32 M06_M06_Socializingtourist_WatchHitmanState_enter(ScriptState *pSS);
f32 M06_M06_Socializingtourist_WatchHitmanState_run(ScriptState *pSS);
f32 M06_M06_Socializingtourist_SocialAnimationState_enter(ScriptState *pSS);
f32 M06_M06_Socializingtourist_SocialAnimationState_run(ScriptState *pSS);
f32 M06_M06_Socializingtourist_StartWalkingToSpot(ScriptState *pSS);
void M06_M06_Socializingtourist_UnpackResources(ScriptState *pSS);
void M06_M06_Socializingtourist_UnpackStaticResources(ScriptState *pSS);
f32 M06_M06_Socializingtourist_WalkToAlternateSpotState_enter(ScriptState *pSS);
f32 M06_M06_Socializingtourist_WalkToAlternateSpotState_run(ScriptState *pSS);
f32 M06_M06_Socializingtourist_AcceptDanceRequest(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Socializingtourist_functions[] = {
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
    &M06_M06_Socializingtourist_OnFleeStarted_fc,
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
    &M06_M06_Socializingtourist_CheckPrimarySpotStillOwned_fc,
    &M06_M06_Socializingtourist_AcceptDanceRequest_fc,
    &M06_M06_Socializingtourist_ChoosePrimarySpot_fc,
    &M06_M06_Socializingtourist_StartWalkingToSpot_fc,
};
static const STATECONTROLLER *const M06_M06_Socializingtourist_virtual_states[] = {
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
    &M06_M06_Socializingtourist_WalkToSpotState,
    &M06_M06_Socializingtourist_ApproachDancePartnerState,
    &M06_M06_Socializingtourist_SocialAnimationState,
};
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_ApproachDancePartnerState_enter_fc = { M06_M06_Socializingtourist_ApproachDancePartnerState_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M06_M06_Socializingtourist_ApproachDancePartnerState_run_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M06_M06_Socializingtourist_ApproachDancePartnerState_run_Frame, followUp), SC_MEMBER_END(M06_M06_Socializingtourist_ApproachDancePartnerState_run_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_ApproachDancePartnerState_run_fc = { M06_M06_Socializingtourist_ApproachDancePartnerState_run, sizeof(M06_M06_Socializingtourist_ApproachDancePartnerState_run_Frame), SC_LOCALS_SIZE(M06_M06_Socializingtourist_ApproachDancePartnerState_run_Frame, frameFlags), M06_M06_Socializingtourist_ApproachDancePartnerState_run_fc_strings };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_TalkToPartnerState_enter_fc = { M06_M06_Socializingtourist_TalkToPartnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_TalkToPartnerState_destroy_fc = { M06_M06_Socializingtourist_TalkToPartnerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_TalkToPartnerState_run_fc = { M06_M06_Socializingtourist_TalkToPartnerState_run, sizeof(M06_M06_Socializingtourist_TalkToPartnerState_run_Frame), SC_LOCALS_SIZE(M06_M06_Socializingtourist_TalkToPartnerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_root_enter_fc = { M06_M06_Socializingtourist_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_ChoosePrimarySpot_fc = { M06_M06_Socializingtourist_ChoosePrimarySpot, sizeof(M06_M06_Socializingtourist_ChoosePrimarySpot_Frame), SC_LOCALS_SIZE(M06_M06_Socializingtourist_ChoosePrimarySpot_Frame, idx), 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_ChooseAlternateSpot_fc = { M06_M06_Socializingtourist_ChooseAlternateSpot, sizeof(M06_M06_Socializingtourist_ChooseAlternateSpot_Frame), SC_LOCALS_SIZE(M06_M06_Socializingtourist_ChooseAlternateSpot_Frame, idx), 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_OnFleeStarted_fc = { M06_M06_Socializingtourist_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_root_run_fc = { M06_M06_Socializingtourist_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_CheckPrimarySpotStillOwned_fc = { M06_M06_Socializingtourist_CheckPrimarySpotStillOwned, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_CheckAlternateSpotStillOwned_fc = { M06_M06_Socializingtourist_CheckAlternateSpotStillOwned, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToSpotState_enter_fc = { M06_M06_Socializingtourist_WalkToSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToSpotState_destroy_fc = { M06_M06_Socializingtourist_WalkToSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToSpotState_run_fc = { M06_M06_Socializingtourist_WalkToSpotState_run, sizeof(M06_M06_Socializingtourist_WalkToSpotState_run_Frame), SC_LOCALS_SIZE(M06_M06_Socializingtourist_WalkToSpotState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WatchHitmanState_enter_fc = { M06_M06_Socializingtourist_WatchHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WatchHitmanState_run_fc = { M06_M06_Socializingtourist_WatchHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_SocialAnimationState_enter_fc = { M06_M06_Socializingtourist_SocialAnimationState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_SocialAnimationState_run_fc = { M06_M06_Socializingtourist_SocialAnimationState_run, sizeof(M06_M06_Socializingtourist_SocialAnimationState_run_Frame), SC_LOCALS_SIZE(M06_M06_Socializingtourist_SocialAnimationState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_StartWalkingToSpot_fc = { M06_M06_Socializingtourist_StartWalkingToSpot, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToAlternateSpotState_enter_fc = { M06_M06_Socializingtourist_WalkToAlternateSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M06_M06_Socializingtourist_WalkToAlternateSpotState_run_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M06_M06_Socializingtourist_WalkToAlternateSpotState_run_Frame, callback), SC_MEMBER_END(M06_M06_Socializingtourist_WalkToAlternateSpotState_run_Frame, callback), FIXUP_END };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_WalkToAlternateSpotState_run_fc = { M06_M06_Socializingtourist_WalkToAlternateSpotState_run, sizeof(M06_M06_Socializingtourist_WalkToAlternateSpotState_run_Frame), SC_LOCALS_SIZE(M06_M06_Socializingtourist_WalkToAlternateSpotState_run_Frame, walkResult), M06_M06_Socializingtourist_WalkToAlternateSpotState_run_fc_strings };
const FUNCTIONCONTROLLER M06_M06_Socializingtourist_AcceptDanceRequest_fc = { M06_M06_Socializingtourist_AcceptDanceRequest, sizeof(M06_M06_Socializingtourist_AcceptDanceRequest_Frame), 0, 0 };
const STATECONTROLLER M06_M06_Socializingtourist_root = { &M06_M06_Socializingtourist_root_run_fc, &M06_M06_Socializingtourist_root_enter_fc, 0, 0, M06_M06_Socializingtourist_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M06_M06_Socializingtourist_ApproachDancePartnerState = { &M06_M06_Socializingtourist_ApproachDancePartnerState_run_fc, &M06_M06_Socializingtourist_ApproachDancePartnerState_enter_fc, 0, 0, M06_M06_Socializingtourist_functions, 2, 5, &M06_M06_Socializingtourist_root, 0 };
const STATECONTROLLER M06_M06_Socializingtourist_TalkToPartnerState = { &M06_M06_Socializingtourist_TalkToPartnerState_run_fc, &M06_M06_Socializingtourist_TalkToPartnerState_enter_fc, &M06_M06_Socializingtourist_TalkToPartnerState_destroy_fc, 0, M06_M06_Socializingtourist_functions, 2, 5, &M06_M06_Socializingtourist_root, 0 };
const STATECONTROLLER M06_M06_Socializingtourist_WalkToSpotState = { &M06_M06_Socializingtourist_WalkToSpotState_run_fc, &M06_M06_Socializingtourist_WalkToSpotState_enter_fc, &M06_M06_Socializingtourist_WalkToSpotState_destroy_fc, 0, M06_M06_Socializingtourist_functions, 2, 5, &M06_M06_Socializingtourist_root, 0 };
const STATECONTROLLER M06_M06_Socializingtourist_WatchHitmanState = { &M06_M06_Socializingtourist_WatchHitmanState_run_fc, &M06_M06_Socializingtourist_WatchHitmanState_enter_fc, 0, 0, M06_M06_Socializingtourist_functions, 2, 5, &M06_M06_Socializingtourist_root, 0 };
const STATECONTROLLER M06_M06_Socializingtourist_SocialAnimationState = { &M06_M06_Socializingtourist_SocialAnimationState_run_fc, &M06_M06_Socializingtourist_SocialAnimationState_enter_fc, 0, 0, M06_M06_Socializingtourist_functions, 2, 5, &M06_M06_Socializingtourist_root, 0 };
const STATECONTROLLER M06_M06_Socializingtourist_WalkToAlternateSpotState = { &M06_M06_Socializingtourist_WalkToAlternateSpotState_run_fc, &M06_M06_Socializingtourist_WalkToAlternateSpotState_enter_fc, 0, 0, M06_M06_Socializingtourist_functions, 2, 5, &M06_M06_Socializingtourist_root, 0 };
static const SCRIPTIMPORT M06_M06_Socializingtourist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern REF M06_M06_Socializingtourist_savedScripts[60];
extern s8 M06_M06_Socializingtourist_savedAlternateSpotOwners[63];
extern s8 M06_M06_Socializingtourist_savedAlternateSpotsExhausted[3];
extern s8 M06_M06_Socializingtourist_savedPrimarySpotOwners[33];
extern s8 M06_M06_Socializingtourist_savedPrimarySpotsExhausted[3];
extern u8 M06_M06_Socializingtourist_savedGroupCount;
extern u8 M06_M06_Socializingtourist_savedTouristCount;
extern u8 M06_M06_Socializingtourist_savedAlternateSpotCount;
extern u8 M06_M06_Socializingtourist_savedPrimarySpotCount;
extern u8 M06_M06_Socializingtourist_savedHasActiveTourist;
extern u8 M06_M06_Socializingtourist_savedActiveTouristIndex;
extern s8 M06_M06_Socializingtourist_savedSpotSelectionOrder[63];
extern u8 M06_M06_Socializingtourist_savedStatic12;
extern u8 M06_M06_Socializingtourist_savedStatic13;
static const SAVEGAMESTATICS M06_M06_Socializingtourist_statics[] = { { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedScripts), ((u8 *)M06_M06_Socializingtourist_savedScripts) }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedAlternateSpotOwners), ((u8 *)M06_M06_Socializingtourist_savedAlternateSpotOwners) }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedAlternateSpotsExhausted), ((u8 *)M06_M06_Socializingtourist_savedAlternateSpotsExhausted) }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedPrimarySpotOwners), ((u8 *)M06_M06_Socializingtourist_savedPrimarySpotOwners) }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedPrimarySpotsExhausted), ((u8 *)M06_M06_Socializingtourist_savedPrimarySpotsExhausted) }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedGroupCount), &M06_M06_Socializingtourist_savedGroupCount }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedTouristCount), &M06_M06_Socializingtourist_savedTouristCount }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedAlternateSpotCount), &M06_M06_Socializingtourist_savedAlternateSpotCount }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedPrimarySpotCount), &M06_M06_Socializingtourist_savedPrimarySpotCount }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedHasActiveTourist), &M06_M06_Socializingtourist_savedHasActiveTourist }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedActiveTouristIndex), &M06_M06_Socializingtourist_savedActiveTouristIndex }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedSpotSelectionOrder), ((u8 *)M06_M06_Socializingtourist_savedSpotSelectionOrder) }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedStatic12), &M06_M06_Socializingtourist_savedStatic12 }, { SGST_RAW, sizeof(M06_M06_Socializingtourist_savedStatic13), &M06_M06_Socializingtourist_savedStatic13 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Socializingtourist = {
    "M06_M06_Socializingtourist",
    sizeof(M06_M06_Socializingtourist_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M06_M06_Socializingtourist_root,
    &__ob_script_Alllevels_Civilian,
    M06_M06_Socializingtourist_virtual_states,
    M06_M06_Socializingtourist_ProcessMessage,
    M06_M06_Socializingtourist_Initialize,
    M06_M06_Socializingtourist_statics,
    M06_M06_Socializingtourist_Imports,
    M06_M06_Socializingtourist_StaticImports,
    M06_M06_Socializingtourist_UnpackResources,
    M06_M06_Socializingtourist_UnpackStaticResources,
    M06_M06_Socializingtourist_properties
};

f32 M06_M06_Socializingtourist_ApproachDancePartnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 socialFlags2;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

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
        socialFlags2 = pScriptVariables->socialFlags;
        if (socialFlags2 & 2) {
            pScriptVariables->socialFlags = socialFlags2 & ~2;
            M06_M06_Socializingtourist_savedAlternateSpotsExhausted[pScriptVariables->spotGroupIndex] = 0;
            __ob_rt_call(pSS, pFrame, 2, &M06_M06_Socializingtourist_CheckAlternateSpotStillOwned_fc);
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
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Socializingtourist_ApproachDancePartnerState_run_Children;

f32 M06_M06_Socializingtourist_ApproachDancePartnerState_run(ScriptState *pSS) {
    typedef union {
        u32 word;
        struct {
            u8 flags;
            s8 partnerCount;
            u8 unknown[2];
        } group;
    } PartnerGroup;
    typedef struct {
        u8 beforeGroup[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, socialFlags)];
        PartnerGroup partners;
        s8 firstPartner;
        u8 beforeSelectedPartner;
        s8 selectedPartner;
    } TouristVariables;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 padding[3];
        volatile s32 approachResult;
        volatile REF partnerScript;
        const FUNCTIONCONTROLLER *volatile followUp;
        volatile s32 moveResult;
        v3 dancePosition;
    } DanceFrame;
    typedef struct {
        LocalVarEntry header;
        s32 pathResult;
        f32 stopDistance;
        REF partner;
        const FUNCTIONCONTROLLER *followUp;
    } PartnerMoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        const FUNCTIONCONTROLLER *followUp;
        v3 destination;
    } DanceMoveArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 turnOption : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        uptr partner;
    } DanceTurnArguments;
    enum { NoPartner = 99,
        FindPartner = 1,
        ChildFrameSize = sizeof(M06_M06_Socializingtourist_ApproachDancePartnerState_run_Children) };
    LocalVarEntry *pFrame;
    DanceFrame *dance;
    LocalVarEntry *childFrame;
    ScriptState *approachPartner;
    ScriptState *positionPartner;
    ScriptState *dancePartner;
    ScriptState *lookPartner;
    ScriptState *turnPartner;
    s8 firstPartner;
    s8 selectedPartner;
    TouristVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    dance = (DanceFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        selectedPartner = variables->selectedPartner;
        if (selectedPartner != NoPartner) {
            firstPartner = variables->firstPartner;
            if (selectedPartner < firstPartner || (variables->partners.group.partnerCount + firstPartner) < selectedPartner) {
find_partner:
                variables->selectedPartner = NoPartner;
                __ob_rt_call_any(pSS, pFrame, 2, &M06_M06_Socializingtourist_StartWalkingToSpot_fc);
                return SC_CONTINUE;
            }
        case 2:
            dance->partnerScript = M06_M06_Socializingtourist_savedScripts[variables->selectedPartner];
            if (dance->partnerScript == 0) {
                variables->partners.word |= FindPartner;
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 3:
            dance->followUp = NULL;
            approachPartner = SF.GetAlienScriptState(dance->partnerScript);
            if (approachPartner == NULL) {
                return SC_TERMINATE;
            }
            {
                volatile PartnerMoveArguments *move = (volatile PartnerMoveArguments *)pFrame->m_pNextVariables;
                REF partner = approachPartner->m_rThis;
                move->partner = partner;
                move->stopDistance = -100.0f;
                move->followUp = dance->followUp;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_FollowObjectWalking_fc);
            return SC_CONTINUE;
        }
        goto find_partner;
    case 4:
        dance->approachResult = ((const volatile PartnerMoveArguments *)pFrame->m_pNextVariables)->pathResult;
        positionPartner = SF.GetAlienScriptState(dance->partnerScript);
        if (positionPartner == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zgeom__Getobjectrelpos(&dance->dancePosition, positionPartner->m_rThis, 0.0f, 0.0f, -80.0f);
        ((volatile DanceMoveArguments *)pFrame->m_pNextVariables)->destination = ((const volatile DanceFrame *)dance)->dancePosition;
        ((volatile DanceMoveArguments *)pFrame->m_pNextVariables)->followUp = dance->followUp;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 5:
        dance->moveResult = ((const volatile DanceMoveArguments *)pFrame->m_pNextVariables)->moveResult;
        turnPartner = SF.GetAlienScriptState(dance->partnerScript);
        if (turnPartner == NULL) {
            return SC_TERMINATE;
        }
        ((volatile DanceTurnArguments *)pFrame->m_pNextVariables)->partner = turnPartner->m_rThis;
        ((volatile DanceTurnArguments *)pFrame->m_pNextVariables)->turnOption = 0;
        ((volatile DanceTurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile DanceFrame *)dance)->turned = ((const DanceTurnArguments *)pFrame->m_pNextVariables)->turned;
        lookPartner = SF.GetAlienScriptState(dance->partnerScript);
        if (lookPartner == NULL) {
            return SC_TERMINATE;
        }
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = lookPartner->m_rThis;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 7:
        dancePartner = SF.GetAlienScriptState(dance->partnerScript);
        if (dancePartner == NULL) {
            return SC_TERMINATE;
        }
        SF.SendScriptCommand(dancePartner->m_rThis, MSG_evm06imhereletsdance, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_TalkToPartnerState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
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
f32 M06_M06_Socializingtourist_TalkToPartnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Socializingtourist_TalkToPartnerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->partnerIndex = 0x63;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Socializingtourist_TalkToPartnerState_run_Children;

f32 M06_M06_Socializingtourist_TalkToPartnerState_run(ScriptState *pSS) {
    typedef union {
        s32 signedWord;
        u32 word;
        struct {
            u32 b0 : 1;
            u32 pad1 : 11;
            u32 b12 : 1;
            u32 pad13 : 19;
        } bits;
    } TouristFlagWord;
    typedef struct {
        TouristFlagWord baseFlags;
        u8 pad4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, idleState) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, lastVisualFlags)];
        const STATECONTROLLER *defaultState;
        u8 pad2C[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, status) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, approachSource)];
        s32 actorStateFlags;
        u8 padF0[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, playback) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, secondsUntilDizzy)];
        s32 animHandle;
        u8 padFC[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, gender) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, firstScriptAnim)];
        s32 gender;
        union {
            TouristFlagWord socialFlags;
            struct {
                u8 socialByte;
                s8 groupSize;
                s8 primaryBase;
                s8 groupIndex;
            } g;
        } u290;
        s8 memberBase;
        s8 alternateBase;
        s8 partnerIndex;
        s8 primarySpot;
        s8 alternateSpot;
        s8 lastPartner;
        u8 stallCount;
        s8 selfIndex;
        anim talkAnim;
        u8 pad29E[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, primarySpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, unknown29E)];
        REF primarySpotList;
        u8 pad2A4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, alternateSpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, importedRef2A4)];
        REF alternateSpotList;
    } TouristVars;
    typedef char check_tourist_vars[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(TouristVars, defaultState) == 0x28 &&
                                            SC_MEMBER_OFFSET(TouristVars, actorStateFlags) == 0xEC &&
                                            SC_MEMBER_OFFSET(TouristVars, animHandle) == 0xF8 &&
                                            SC_MEMBER_OFFSET(TouristVars, gender) == 0x28C &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.socialFlags) == 0x290 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupSize) == 0x291 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.primaryBase) == 0x292 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupIndex) == 0x293 &&
                                            SC_MEMBER_OFFSET(TouristVars, memberBase) == 0x294 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateBase) == 0x295 &&
                                            SC_MEMBER_OFFSET(TouristVars, partnerIndex) == 0x296 &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpot) == 0x297 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpot) == 0x298 &&
                                            SC_MEMBER_OFFSET(TouristVars, lastPartner) == 0x299 &&
                                            SC_MEMBER_OFFSET(TouristVars, stallCount) == 0x29A &&
                                            SC_MEMBER_OFFSET(TouristVars, selfIndex) == 0x29B &&
                                            SC_MEMBER_OFFSET(TouristVars, talkAnim) == 0x29C &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpotList) == 0x2A0 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpotList) == 0x2A8))
            ? 1
            : -1];
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 turnRes1 : 1;
        u8 turnRes2 : 1;
        u8 : 6;
    } FrameBitFlags;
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
    enum { ChildFrameSize = sizeof(M06_M06_Socializingtourist_TalkToPartnerState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    TouristVars *variables = (TouristVars *)pSS->m_pScriptVariables;
    volatile M06_M06_Socializingtourist_TalkToPartnerState_run_Frame *vframe = (volatile M06_M06_Socializingtourist_TalkToPartnerState_run_Frame *)pFrame;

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
        if (variables->partnerIndex == 99 ||
            variables->partnerIndex < variables->memberBase ||
            variables->partnerIndex > (variables->u290.g.groupSize + variables->memberBase)) {
            variables->partnerIndex = 99;
            __ob_rt_call_any(pSS, pFrame, 2, &M06_M06_Socializingtourist_StartWalkingToSpot_fc);
            return SC_CONTINUE;
        }
    case 2: {
        ScriptState *alien;
        vframe->partnerScript = M06_M06_Socializingtourist_savedScripts[variables->partnerIndex];
        alien = SF.GetAlienScriptState(vframe->partnerScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((volatile TurnArgs *)pFrame->m_pNextVariables)->target = alien->m_rThis;
        ((volatile TurnFlagView *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        ScriptState *alien;
        vframeBits->turnRes1 = ((const TurnArgs *)pFrame->m_pNextVariables)->status.result;
        alien = SF.GetAlienScriptState(vframe->partnerScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = alien->m_rThis;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 4: {
        ScriptState *alien;
        alien = SF.GetAlienScriptState(vframe->partnerScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((volatile TurnArgs *)pFrame->m_pNextVariables)->target = alien->m_rThis;
        ((volatile TurnFlagView *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 5: {
        ScriptState *alien;
        vframeBits->turnRes2 = ((const TurnArgs *)pFrame->m_pNextVariables)->status.result;
        vframe->selfGender = variables->gender;
        alien = SF.GetAlienScriptState(vframe->partnerScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        vframe->partnerGender = ((const TouristVars *)alien->m_pScriptVariables)->gender;
        vframe->genderSum = vframe->selfGender + vframe->partnerGender;
        switch (vframe->genderSum) {
        case 0:
            variables->u290.socialFlags.bits.b0 = 1;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 1: {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->talkAnim;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        case 2: {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->talkAnim;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        default:
            break;
        }
    }
    case 6:
    case 7:
    case 8: {
        f32 dur = (ScriptImports.Engine__Random() * 120.0f) + 60.0f;
        vframe->endTime = dur + ScriptImports.Engine__Gettime();
    }
    case 9:
    case 10:
    case 12:
        if (!(vframe->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
        case 11:
            pFrame->m_lFunctionIndex = 12;
            return 2.0f;
        }
    case 13: {
        ScriptState *alien = SF.GetAlienScriptState(vframe->partnerScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        SF.SendScriptCommand(alien->m_rThis, MSG_evm06donedancingwithyou, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 14)) {
            return 0.0f;
        }
    }
    case 14:
        __ob_rt_call_any(pSS, pFrame, 15, &M06_M06_Socializingtourist_StartWalkingToSpot_fc);
        return SC_CONTINUE;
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

typedef union {
    LocalVarEntry header;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M06_M06_Socializingtourist_root_enter_Children;

f32 M06_M06_Socializingtourist_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Socializingtourist_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Socializingtourist_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->needsSpot = 0;
        pScriptVariables->flag290_1 = 0;
        pScriptVariables->lastPartner = 0;
        pScriptVariables->stallCount = 0;
        pScriptVariables->alternateSpot = -1;
        pScriptVariables->primarySpot = -1;
        pScriptVariables->talkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Dance_01");
        pScriptVariables->partnerIndex = 0x63;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->recalculatePriority = 1;
        pScriptVariables->idleState = &M06_M06_Socializingtourist_WatchHitmanState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Socializingtourist_ChoosePrimarySpot(ScriptState *pSS) {
    typedef union {
        s32 signedWord;
        u32 word;
        struct {
            u32 b0 : 1;
            u32 pad1 : 11;
            u32 b12 : 1;
            u32 pad13 : 19;
        } bits;
    } TouristFlagWord;
    typedef struct {
        TouristFlagWord baseFlags;
        u8 pad4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, idleState) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, lastVisualFlags)];
        const STATECONTROLLER *defaultState;
        u8 pad2C[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, status) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, approachSource)];
        s32 actorStateFlags;
        u8 padF0[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, playback) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, secondsUntilDizzy)];
        s32 animHandle;
        u8 padFC[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, gender) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, firstScriptAnim)];
        s32 gender;
        union {
            TouristFlagWord socialFlags;
            struct {
                u8 socialByte;
                s8 groupSize;
                s8 primaryBase;
                s8 groupIndex;
            } g;
        } u290;
        s8 memberBase;
        s8 alternateBase;
        s8 partnerIndex;
        s8 primarySpot;
        s8 alternateSpot;
        s8 lastPartner;
        u8 stallCount;
        s8 selfIndex;
        anim talkAnim;
        u8 pad29E[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, primarySpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, unknown29E)];
        REF primarySpotList;
        u8 pad2A4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, alternateSpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, importedRef2A4)];
        REF alternateSpotList;
    } TouristVars;
    typedef char check_tourist_vars[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(TouristVars, defaultState) == 0x28 &&
                                            SC_MEMBER_OFFSET(TouristVars, actorStateFlags) == 0xEC &&
                                            SC_MEMBER_OFFSET(TouristVars, animHandle) == 0xF8 &&
                                            SC_MEMBER_OFFSET(TouristVars, gender) == 0x28C &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.socialFlags) == 0x290 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupSize) == 0x291 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.primaryBase) == 0x292 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupIndex) == 0x293 &&
                                            SC_MEMBER_OFFSET(TouristVars, memberBase) == 0x294 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateBase) == 0x295 &&
                                            SC_MEMBER_OFFSET(TouristVars, partnerIndex) == 0x296 &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpot) == 0x297 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpot) == 0x298 &&
                                            SC_MEMBER_OFFSET(TouristVars, lastPartner) == 0x299 &&
                                            SC_MEMBER_OFFSET(TouristVars, stallCount) == 0x29A &&
                                            SC_MEMBER_OFFSET(TouristVars, selfIndex) == 0x29B &&
                                            SC_MEMBER_OFFSET(TouristVars, talkAnim) == 0x29C &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpotList) == 0x2A0 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpotList) == 0x2A8))
            ? 1
            : -1];
    enum { ChildFrameSize = sizeof(LocalVarEntry) + 16 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TouristVars *variables = (TouristVars *)pSS->m_pScriptVariables;
    M06_M06_Socializingtourist_ChoosePrimarySpot_Frame *frame = (M06_M06_Socializingtourist_ChoosePrimarySpot_Frame *)pFrame;
    volatile M06_M06_Socializingtourist_ChoosePrimarySpot_Frame *vframe = (volatile M06_M06_Socializingtourist_ChoosePrimarySpot_Frame *)pFrame;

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
        if (variables->primarySpot == -1 &&
            ((const u8 *)M06_M06_Socializingtourist_savedPrimarySpotsExhausted)[variables->u290.g.groupIndex] == 0) {
            variables->primarySpot = variables->u290.g.primaryBase;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            frame->remaining = ScriptImports.Zlist__Getcount(variables->primarySpotList);
            frame->idx = 0;
            for (;;) {
                if (vframe->idx >= vframe->remaining) {
                    break;
                }
                M06_M06_Socializingtourist_savedSpotSelectionOrder[vframe->idx] = (s8)vframe->idx;
                frame->idx = vframe->idx + 1;
            }
            {
                s32 idx;
                s8 *slot;
                for (;;) {
                    vframe->remaining--;
                    if (vframe->remaining < 0) {
                        break;
                    }
                    vframe->pick = (s32)(ScriptImports.Engine__Random() * (f32)vframe->remaining);
                    variables->primarySpot = (s8)(((const u8 *)M06_M06_Socializingtourist_savedSpotSelectionOrder)[vframe->pick] + variables->u290.g.primaryBase);
                    if ((s8)M06_M06_Socializingtourist_savedPrimarySpotOwners[variables->primarySpot] == -1) {
                        break;
                    }
                    idx = vframe->pick;
                    slot = &M06_M06_Socializingtourist_savedSpotSelectionOrder[idx];
                    *slot = ((const u8 *)M06_M06_Socializingtourist_savedSpotSelectionOrder)[vframe->remaining];
                }
                slot = &M06_M06_Socializingtourist_savedPrimarySpotOwners[variables->primarySpot];
                if (*slot != -1) {
                    idx = variables->u290.g.groupIndex;
                    variables->primarySpot = -1;
                    slot = &M06_M06_Socializingtourist_savedPrimarySpotsExhausted[idx];
                    *slot = 1;
                } else {
                    *slot = variables->selfIndex;
                }
            }
        case 2:
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Socializingtourist_ChooseAlternateSpot_Children;

f32 M06_M06_Socializingtourist_ChooseAlternateSpot(ScriptState *pSS) {
    typedef union {
        s32 signedWord;
        u32 word;
        struct {
            u32 b0 : 1;
            u32 pad1 : 11;
            u32 b12 : 1;
            u32 pad13 : 19;
        } bits;
    } TouristFlagWord;
    typedef struct {
        TouristFlagWord baseFlags;
        u8 pad4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, idleState) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, lastVisualFlags)];
        const STATECONTROLLER *defaultState;
        u8 pad2C[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, status) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, approachSource)];
        s32 actorStateFlags;
        u8 padF0[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, playback) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, secondsUntilDizzy)];
        s32 animHandle;
        u8 padFC[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, gender) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, firstScriptAnim)];
        s32 gender;
        union {
            TouristFlagWord socialFlags;
            struct {
                u8 socialByte;
                s8 groupSize;
                s8 primaryBase;
                s8 groupIndex;
            } g;
        } u290;
        s8 memberBase;
        s8 alternateBase;
        s8 partnerIndex;
        s8 primarySpot;
        s8 alternateSpot;
        s8 lastPartner;
        u8 stallCount;
        s8 selfIndex;
        anim talkAnim;
        u8 pad29E[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, primarySpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, unknown29E)];
        REF primarySpotList;
        u8 pad2A4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, alternateSpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, importedRef2A4)];
        REF alternateSpotList;
    } TouristVars;
    typedef char check_tourist_vars[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(TouristVars, defaultState) == 0x28 &&
                                            SC_MEMBER_OFFSET(TouristVars, actorStateFlags) == 0xEC &&
                                            SC_MEMBER_OFFSET(TouristVars, animHandle) == 0xF8 &&
                                            SC_MEMBER_OFFSET(TouristVars, gender) == 0x28C &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.socialFlags) == 0x290 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupSize) == 0x291 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.primaryBase) == 0x292 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupIndex) == 0x293 &&
                                            SC_MEMBER_OFFSET(TouristVars, memberBase) == 0x294 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateBase) == 0x295 &&
                                            SC_MEMBER_OFFSET(TouristVars, partnerIndex) == 0x296 &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpot) == 0x297 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpot) == 0x298 &&
                                            SC_MEMBER_OFFSET(TouristVars, lastPartner) == 0x299 &&
                                            SC_MEMBER_OFFSET(TouristVars, stallCount) == 0x29A &&
                                            SC_MEMBER_OFFSET(TouristVars, selfIndex) == 0x29B &&
                                            SC_MEMBER_OFFSET(TouristVars, talkAnim) == 0x29C &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpotList) == 0x2A0 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpotList) == 0x2A8))
            ? 1
            : -1];
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        s32 idx;
        s32 pick;
        s32 remaining;
        s32 randomSpot;
        MoveResult moveRes;
    } AltSpotFrame;
    typedef char check_alt_spot_frame[(sizeof(void *) != 4 ||
                                          (SC_MEMBER_OFFSET(AltSpotFrame, idx) == 0x14 &&
                                              SC_MEMBER_OFFSET(AltSpotFrame, pick) == 0x18 &&
                                              SC_MEMBER_OFFSET(AltSpotFrame, remaining) == 0x1C &&
                                              SC_MEMBER_OFFSET(AltSpotFrame, randomSpot) == 0x20 &&
                                              SC_MEMBER_OFFSET(AltSpotFrame, moveRes) == 0x24))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        u8 flags;
        u8 pad19[3];
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveTargetArgs;
    enum { ChildFrameSize = sizeof(M06_M06_Socializingtourist_ChooseAlternateSpot_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TouristVars *variables = (TouristVars *)pSS->m_pScriptVariables;
    M06_M06_Socializingtourist_ChooseAlternateSpot_Frame *frame = (M06_M06_Socializingtourist_ChooseAlternateSpot_Frame *)pFrame;
    volatile AltSpotFrame *vframe = (volatile AltSpotFrame *)pFrame;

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
        if (variables->alternateSpot == -1) {
            if (((const u8 *)M06_M06_Socializingtourist_savedAlternateSpotsExhausted)[variables->u290.g.groupIndex] != 0) {
                f32 roll = ScriptImports.Engine__Random();
                vframe->randomSpot = (s32)(roll * (f32)ScriptImports.Zlist__Getcount(variables->alternateSpotList));
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -300.0f);
                {
                    volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
                    ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args)->target = ScriptImports.Zlist__Getref(variables->alternateSpotList, vframe->randomSpot);
                    {
                        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                        args->followUp = NULL;
                        args->runFollowUp = 0;
                    }
                    __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
                    return SC_CONTINUE;
                }
            case 2: {
                volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
                vframe->moveRes = ((MoveResult)((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args)->result);
                ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)args)->duration = 0;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
                return SC_CONTINUE;
            }
            case 3:
                goto done3;
            } else {
                variables->alternateSpot = variables->alternateBase;
                pSS->m_Flags |= SC_KEEP_RUNNING;
                vframe->remaining = ScriptImports.Zlist__Getcount(variables->alternateSpotList);
                vframe->idx = 0;
                while (vframe->idx < vframe->remaining) {
                    M06_M06_Socializingtourist_savedSpotSelectionOrder[frame->idx] = (s8)vframe->idx;
                    vframe->idx++;
                }
                {
                    s32 idx;
                    u8 *slot;
                    for (;;) {
                        vframe->remaining--;
                        if (vframe->remaining < 0) {
                            break;
                        }
                        vframe->pick = (s32)(ScriptImports.Engine__Random() * (f32)vframe->remaining);
                        variables->alternateSpot = (s8)(((const u8 *)M06_M06_Socializingtourist_savedSpotSelectionOrder)[vframe->pick] + variables->alternateBase);
                        if ((s8)M06_M06_Socializingtourist_savedAlternateSpotOwners[variables->alternateSpot] == -1) {
                            break;
                        }
                        idx = vframe->pick;
                        slot = &((u8 *)M06_M06_Socializingtourist_savedSpotSelectionOrder)[idx];
                        *slot = ((const u8 *)M06_M06_Socializingtourist_savedSpotSelectionOrder)[vframe->remaining];
                    }
                    if ((s8)M06_M06_Socializingtourist_savedAlternateSpotOwners[variables->alternateSpot] != -1) {
                        idx = variables->u290.g.groupIndex;
                        variables->alternateSpot = -1;
                        slot = &((u8 *)M06_M06_Socializingtourist_savedAlternateSpotsExhausted)[idx];
                        *slot = 1;
                    case 4:
                        pSS->m_Flags &= ~SC_KEEP_RUNNING;
                    } else {
                        M06_M06_Socializingtourist_savedAlternateSpotOwners[variables->alternateSpot] = variables->selfIndex;
                        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToAlternateSpotState;
                        pSS->m_Flags &= ~SC_KEEP_RUNNING;
                        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                        return SC_CONTINUE;
                    case 5:
                        goto done5;
                    }
                }
            }
        }
        break;
    }
done3:
done5:
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Socializingtourist_Imports(ScriptState *pSS) {
    M06_M06_Socializingtourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2A4, sizeof(pScriptVariables->importedRef2A4));
    SF.Input(&pScriptVariables->alternateSpotList, sizeof(pScriptVariables->alternateSpotList));
    SF.Input(&pScriptVariables->primarySpotList, sizeof(pScriptVariables->primarySpotList));
}

void M06_M06_Socializingtourist_on_evm06cometomefordancing(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Socializingtourist_ApproachDancePartnerState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M06_M06_Socializingtourist_on_evm06donedancingwithotherguest(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    ScriptState *alien;
    s8 memberBase2;
    s8 partnerIndex2;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    partnerIndex2 = pScriptVariables->partnerIndex;
    if (partnerIndex2 != 0x63) {
        memberBase2 = pScriptVariables->memberBase;
        if (partnerIndex2 >= memberBase2) {
            if ((pScriptVariables->partnerCount + memberBase2) < partnerIndex2) {
                goto start_walking_to_spot;
            }
        } else {
            goto start_walking_to_spot;
        }
    } else {
start_walking_to_spot:
        __ob_rt_call_any(pSS, callFrame, 3, &M06_M06_Socializingtourist_StartWalkingToSpot_fc);
    }
    alien = SF.GetAlienScriptState(M06_M06_Socializingtourist_savedScripts[pScriptVariables->partnerIndex]);
    if (alien == NULL) {
        SF.Sleep(-2.0f);
    } else {
        SF.SendScriptCommand(alien->m_rThis, MSG_evm06donedancingwithyou, NULL, pSS->m_rThis);
        __ob_rt_call_any(pSS, callFrame, 4, &M06_M06_Socializingtourist_StartWalkingToSpot_fc);
        SF.Free(callFrame);
    }
}

void M06_M06_Socializingtourist_on_evm06donedancingwithyou(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call_any(pSS, callFrame, 5, &M06_M06_Socializingtourist_StartWalkingToSpot_fc);
    SF.Free(callFrame);
}

void M06_M06_Socializingtourist_on_evm06imhereletsdance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Socializingtourist_TalkToPartnerState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

f32 M06_M06_Socializingtourist_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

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
        pScriptVariables->partnerIndex = 0x63;
        M06_M06_Socializingtourist_savedPrimarySpotsExhausted[pScriptVariables->spotGroupIndex] = 0;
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

void M06_M06_Socializingtourist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm06donedancingwithyou:
        M06_M06_Socializingtourist_on_evm06donedancingwithyou(pSS, msg, pData);
        return;
    case MSG_evm06imhereletsdance:
        M06_M06_Socializingtourist_on_evm06imhereletsdance(pSS, msg, pData);
        return;
    case MSG_evm06cometomefordancing:
        M06_M06_Socializingtourist_on_evm06cometomefordancing(pSS, msg, pData);
        return;
    case MSG_evm06donedancingwithotherguest:
        M06_M06_Socializingtourist_on_evm06donedancingwithotherguest(pSS, msg, pData);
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

f32 M06_M06_Socializingtourist_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Socializingtourist_root_enter_fc);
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

f32 M06_M06_Socializingtourist_CheckPrimarySpotStillOwned(ScriptState *pSS) {
    enum { NoSpot = -1,
        ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Socializingtourist_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *childFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (variables->primarySpot != NoSpot) {
            if (M06_M06_Socializingtourist_savedPrimarySpotOwners[variables->primarySpot] != variables->selfIndex) {
                variables->needsSpot = 1;
                variables->primarySpot = NoSpot;
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
                __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
            M06_M06_Socializingtourist_savedPrimarySpotOwners[variables->primarySpot] = NoSpot;
            variables->primarySpot = NoSpot;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    case 2:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Socializingtourist_CheckAlternateSpotStillOwned(ScriptState *pSS) {
    enum { NoSpot = -1,
        ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Socializingtourist_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *childFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (variables->alternateSpot != NoSpot) {
            if (M06_M06_Socializingtourist_savedAlternateSpotOwners[variables->alternateSpot] != variables->selfIndex) {
                variables->needsSpot = 1;
                variables->alternateSpot = NoSpot;
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
                __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
            M06_M06_Socializingtourist_savedAlternateSpotOwners[variables->alternateSpot] = NoSpot;
            variables->alternateSpot = NoSpot;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    case 2:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Socializingtourist_StaticImports(ScriptState *pSS) {
}

void M06_M06_Socializingtourist_Initialize(void) {
    (M06_M06_Socializingtourist_savedGroupCount) = 0;
    (M06_M06_Socializingtourist_savedActiveTouristIndex) = 0x63;
    (M06_M06_Socializingtourist_savedTouristCount) = 0;
    (M06_M06_Socializingtourist_savedAlternateSpotCount) = 0;
    (M06_M06_Socializingtourist_savedPrimarySpotCount) = 0;
    (M06_M06_Socializingtourist_savedHasActiveTourist) = 0;
    (M06_M06_Socializingtourist_savedStatic12) = 0;
    (M06_M06_Socializingtourist_savedStatic13) = 0;
}

typedef union {
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry header;
} M06_M06_Socializingtourist_WalkToSpotState_enter_Children;

f32 M06_M06_Socializingtourist_WalkToSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Socializingtourist_WalkToSpotState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Socializingtourist_WalkToSpotState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Socializingtourist_CheckPrimarySpotStillOwned_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M06_M06_Socializingtourist_CheckAlternateSpotStillOwned_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Socializingtourist_WalkToSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((s8)M06_M06_Socializingtourist_savedActiveTouristIndex == pScriptVariables->selfIndex) {
            (M06_M06_Socializingtourist_savedHasActiveTourist) = 0;
            M06_M06_Socializingtourist_savedActiveTouristIndex = 0x63;
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
    M06_M06_Socializingtourist_ChooseAlternateSpot_Frame M06_M06_Socializingtourist_ChooseAlternateSpot;
    M06_M06_Socializingtourist_ChoosePrimarySpot_Frame M06_M06_Socializingtourist_ChoosePrimarySpot;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Socializingtourist_WalkToSpotState_run_Children;

f32 M06_M06_Socializingtourist_WalkToSpotState_run(ScriptState *pSS) {
    typedef union {
        s32 signedWord;
        u32 word;
        struct {
            u32 b0 : 1;
            u32 pad1 : 11;
            u32 b12 : 1;
            u32 pad13 : 19;
        } bits;
    } TouristFlagWord;
    typedef struct {
        TouristFlagWord baseFlags;
        u8 pad4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, idleState) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, lastVisualFlags)];
        const STATECONTROLLER *defaultState;
        u8 pad2C[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, status) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, approachSource)];
        s32 actorStateFlags;
        u8 padF0[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, playback) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, secondsUntilDizzy)];
        s32 animHandle;
        u8 padFC[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, gender) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, firstScriptAnim)];
        s32 gender;
        union {
            TouristFlagWord socialFlags;
            struct {
                u8 socialByte;
                s8 groupSize;
                s8 primaryBase;
                s8 groupIndex;
            } g;
        } u290;
        s8 memberBase;
        s8 alternateBase;
        s8 partnerIndex;
        s8 primarySpot;
        s8 alternateSpot;
        s8 lastPartner;
        u8 stallCount;
        s8 selfIndex;
        anim talkAnim;
        u8 pad29E[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, primarySpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, unknown29E)];
        REF primarySpotList;
        u8 pad2A4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, alternateSpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, importedRef2A4)];
        REF alternateSpotList;
    } TouristVars;
    typedef char check_tourist_vars[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(TouristVars, defaultState) == 0x28 &&
                                            SC_MEMBER_OFFSET(TouristVars, actorStateFlags) == 0xEC &&
                                            SC_MEMBER_OFFSET(TouristVars, animHandle) == 0xF8 &&
                                            SC_MEMBER_OFFSET(TouristVars, gender) == 0x28C &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.socialFlags) == 0x290 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupSize) == 0x291 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.primaryBase) == 0x292 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupIndex) == 0x293 &&
                                            SC_MEMBER_OFFSET(TouristVars, memberBase) == 0x294 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateBase) == 0x295 &&
                                            SC_MEMBER_OFFSET(TouristVars, partnerIndex) == 0x296 &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpot) == 0x297 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpot) == 0x298 &&
                                            SC_MEMBER_OFFSET(TouristVars, lastPartner) == 0x299 &&
                                            SC_MEMBER_OFFSET(TouristVars, stallCount) == 0x29A &&
                                            SC_MEMBER_OFFSET(TouristVars, selfIndex) == 0x29B &&
                                            SC_MEMBER_OFFSET(TouristVars, talkAnim) == 0x29C &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpotList) == 0x2A0 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpotList) == 0x2A8))
            ? 1
            : -1];
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 alienAccept : 1;
        u8 accepted : 1;
        u8 bothMale : 1;
        u8 : 5;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        s32 scanIdx;
        REF candidateScript;
        MoveResult moveRes;
        s32 candidateGender;
        s32 selfGender;
    } FindPartnerFrame;
    typedef char check_s3_frame[(sizeof(void *) != 4 ||
                                    (SC_MEMBER_OFFSET(FindPartnerFrame, scanIdx) == 0x18 &&
                                        SC_MEMBER_OFFSET(FindPartnerFrame, candidateScript) == 0x1C &&
                                        SC_MEMBER_OFFSET(FindPartnerFrame, moveRes) == 0x20 &&
                                        SC_MEMBER_OFFSET(FindPartnerFrame, candidateGender) == 0x24 &&
                                        SC_MEMBER_OFFSET(FindPartnerFrame, selfGender) == 0x28))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        s32 requesterIdx;
    } InvitePartnerArgs;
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
        sptr waitSeconds;
    } WaitArgs;
    enum { ChildFrameSize = sizeof(M06_M06_Socializingtourist_WalkToSpotState_run_Children),
        SlotInvite = 0x2D8 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    TouristVars *variables = (TouristVars *)pSS->m_pScriptVariables;
    volatile FindPartnerFrame *vframe = (volatile FindPartnerFrame *)pFrame;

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
        if (variables->u290.socialFlags.signedWord & 1) {
            __ob_rt_call(pSS, pFrame, 2, &M06_M06_Socializingtourist_CheckPrimarySpotStillOwned_fc);
            return SC_CONTINUE;
        case 2:
            __ob_rt_call(pSS, pFrame, 3, &M06_M06_Socializingtourist_CheckAlternateSpotStillOwned_fc);
            return SC_CONTINUE;
        case 3:
            variables->u290.socialFlags.bits.b0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &M06_M06_Socializingtourist_ChooseAlternateSpot_fc);
            return SC_CONTINUE;
        }
    case 4:
        if (variables->partnerIndex == 99) {
            if (ScriptImports.Engine__Random() < 0.05f) {
                __ob_rt_call(pSS, pFrame, 5, &M06_M06_Socializingtourist_ChooseAlternateSpot_fc);
                return SC_CONTINUE;
            }
            __ob_rt_call(pSS, pFrame, 6, &M06_M06_Socializingtourist_ChoosePrimarySpot_fc);
            return SC_CONTINUE;
        case 6:
            if (variables->primarySpot != -1) {
                vframe->scanIdx = variables->memberBase;
            case 7:
            case 17:
scan_loop:
                if (vframe->scanIdx < (variables->u290.g.groupSize + variables->memberBase)) {
                    if (vframe->scanIdx != variables->selfIndex) {
                        if (M06_M06_Socializingtourist_savedHasActiveTourist &&
                            (s8)M06_M06_Socializingtourist_savedActiveTouristIndex != variables->selfIndex) {
                            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_SocialAnimationState;
                            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
                            return SC_CONTINUE;
                        }
                    case 8:
                        if (variables->partnerIndex == 99) {
                            vframe->candidateScript = M06_M06_Socializingtourist_savedScripts[vframe->scanIdx];
                            if (vframe->candidateScript == 0) {
                                variables->u290.socialFlags.signedWord |= 1;
                                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
                                __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
                                return SC_CONTINUE;
                            }
                        case 9: {
                            ScriptState *alien = SF.GetAlienScriptState(vframe->candidateScript);
                            s32 cand;
                            if (alien == NULL) {
                                return SC_TERMINATE;
                            }
                            vframe->candidateGender = ((const TouristVars *)alien->m_pScriptVariables)->gender;
                            vframe->selfGender = variables->gender;
                            cand = vframe->candidateGender;
                            vframeBits->bothMale = (cand == 1 && vframe->selfGender == cand);
                            if (vframe->candidateGender != vframe->selfGender ||
                                (vframeBits->bothMale && ScriptImports.Engine__Random() < 0.3f)) {
                                const FUNCTIONCONTROLLER *fn = SF.GetAlienVirtualTableEntry(vframe->candidateScript, SlotInvite);
                                if (vframe->candidateScript != 0 && fn->m_lInputSize > pFrame->m_lNextVariablesSize) {
                                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, fn->m_lInputSize);
                                }
                                ((volatile InvitePartnerArgs *)pFrame->m_pNextVariables)->requesterIdx = variables->selfIndex;
                                return __ob_rt_alien_call(pSS, vframe->candidateScript, pFrame, 10U, fn);
                            }
                        }
                            goto release_active;
                        case 11:
                            if (vframeBits->accepted) {
                                variables->partnerIndex = (s8)vframe->scanIdx;
                                M06_M06_Socializingtourist_savedHasActiveTourist = 0;
                                M06_M06_Socializingtourist_savedActiveTouristIndex = 99;
                                if (vframe->candidateScript == 0 || variables->partnerIndex == variables->selfIndex) {
                                    variables->u290.socialFlags.signedWord |= 1;
                                    ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
                                    __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
                                    return SC_CONTINUE;
                                }
                            case 12:
                                if (variables->primarySpot == -1) {
                                    variables->u290.socialFlags.signedWord |= 1;
                                    ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
                                    __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
                                    return SC_CONTINUE;
                                }
                            case 13: {
                                volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
                                args->target = ScriptImports.Zlist__Getref(variables->primarySpotList, variables->primarySpot - variables->u290.g.primaryBase);
                                ((volatile MoveTargetArgs *)pFrame->m_pNextVariables)->followUp = NULL;
                                ((volatile MoveBitView *)pFrame->m_pNextVariables)->run = 1;
                                __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
                                return SC_CONTINUE;
                            }
                            case 14: {
                                ScriptState *alien;
                                vframe->moveRes = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
                                alien = SF.GetAlienScriptState(vframe->candidateScript);
                                if (alien == NULL) {
                                    return SC_TERMINATE;
                                }
                                SF.SendScriptCommand(alien->m_rThis, MSG_evm06cometomefordancing, NULL, pSS->m_rThis);
                                if (__ob_rt_check_timeout(pSS, 15)) {
                                    return 0.0f;
                                }
                            }
                            } else {
                                M06_M06_Socializingtourist_savedHasActiveTourist = 0;
                                M06_M06_Socializingtourist_savedActiveTouristIndex = 99;
                            }
                        }
                    case 15:
release_active:
                        M06_M06_Socializingtourist_savedHasActiveTourist = 0;
                        M06_M06_Socializingtourist_savedActiveTouristIndex = 99;
                    }
                case 16:
                    vframe->scanIdx++;
                    if (__ob_rt_check_timeout(pSS, 17)) {
                        return 0.0f;
                    }
                    goto scan_loop;
                }
            }
        case 5:
        case 18:
            if (variables->partnerIndex == 99) {
                variables->u290.socialFlags.bits.b0 = 1;
            }
        }
        if (variables->partnerIndex != 99) {
            ((volatile WaitArgs *)pFrame->m_pNextVariables)->waitSeconds = 0;
            __ob_rt_call(pSS, pFrame, 19, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 19:
            if (variables->lastPartner == variables->partnerIndex) {
                variables->stallCount = variables->stallCount + 1;
                if ((s8)variables->stallCount >= 6) {
                    variables->partnerIndex = 99;
                    variables->stallCount = 0;
                    variables->u290.socialFlags.bits.b0 = 1;
                }
            }
            variables->lastPartner = variables->partnerIndex;
        }
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 10:
        vframeBits->alienAccept = ((const InvitePartnerArgs *)pFrame->m_pNextVariables)->status.result;
        pFrame->m_lFunctionIndex = 11;
        vframeBits->accepted = vframeBits->alienAccept;
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M06_M06_Socializingtourist_WatchHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->partnerIndex = 0x63;
        pScriptVariables->idleState = &M06_M06_Socializingtourist_WatchHitmanState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Socializingtourist_WatchHitmanState_run_Children;

f32 M06_M06_Socializingtourist_WatchHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Socializingtourist_WatchHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Socializingtourist_WatchHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Socializingtourist_CheckPrimarySpotStillOwned_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Socializingtourist_CheckAlternateSpotStillOwned_fc);
        return SC_CONTINUE;
    case 3:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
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

f32 M06_M06_Socializingtourist_SocialAnimationState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->animationFinished = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Socializingtourist_SocialAnimationState_run_Children;

f32 M06_M06_Socializingtourist_SocialAnimationState_run(ScriptState *pSS) {
    typedef union {
        s32 signedWord;
        u32 word;
        struct {
            u32 b0 : 1;
            u32 pad1 : 11;
            u32 b12 : 1;
            u32 pad13 : 19;
        } bits;
    } TouristFlagWord;
    typedef struct {
        TouristFlagWord baseFlags;
        u8 pad4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, idleState) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, lastVisualFlags)];
        const STATECONTROLLER *defaultState;
        u8 pad2C[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, status) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, approachSource)];
        s32 actorStateFlags;
        u8 padF0[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, playback) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, secondsUntilDizzy)];
        s32 animHandle;
        u8 padFC[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, gender) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, firstScriptAnim)];
        s32 gender;
        union {
            TouristFlagWord socialFlags;
            struct {
                u8 socialByte;
                s8 groupSize;
                s8 primaryBase;
                s8 groupIndex;
            } g;
        } u290;
        s8 memberBase;
        s8 alternateBase;
        s8 partnerIndex;
        s8 primarySpot;
        s8 alternateSpot;
        s8 lastPartner;
        u8 stallCount;
        s8 selfIndex;
        anim talkAnim;
        u8 pad29E[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, primarySpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, unknown29E)];
        REF primarySpotList;
        u8 pad2A4[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, alternateSpotList) - SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, importedRef2A4)];
        REF alternateSpotList;
    } TouristVars;
    typedef char check_tourist_vars[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(TouristVars, defaultState) == 0x28 &&
                                            SC_MEMBER_OFFSET(TouristVars, actorStateFlags) == 0xEC &&
                                            SC_MEMBER_OFFSET(TouristVars, animHandle) == 0xF8 &&
                                            SC_MEMBER_OFFSET(TouristVars, gender) == 0x28C &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.socialFlags) == 0x290 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupSize) == 0x291 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.primaryBase) == 0x292 &&
                                            SC_MEMBER_OFFSET(TouristVars, u290.g.groupIndex) == 0x293 &&
                                            SC_MEMBER_OFFSET(TouristVars, memberBase) == 0x294 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateBase) == 0x295 &&
                                            SC_MEMBER_OFFSET(TouristVars, partnerIndex) == 0x296 &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpot) == 0x297 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpot) == 0x298 &&
                                            SC_MEMBER_OFFSET(TouristVars, lastPartner) == 0x299 &&
                                            SC_MEMBER_OFFSET(TouristVars, stallCount) == 0x29A &&
                                            SC_MEMBER_OFFSET(TouristVars, selfIndex) == 0x29B &&
                                            SC_MEMBER_OFFSET(TouristVars, talkAnim) == 0x29C &&
                                            SC_MEMBER_OFFSET(TouristVars, primarySpotList) == 0x2A0 &&
                                            SC_MEMBER_OFFSET(TouristVars, alternateSpotList) == 0x2A8))
            ? 1
            : -1];
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 savedBit12 : 1;
        u8 : 7;
    } FrameBitFlags;
    enum { ChildFrameSize = sizeof(M06_M06_Socializingtourist_SocialAnimationState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TouristVars *variables = (TouristVars *)pSS->m_pScriptVariables;
    M06_M06_Socializingtourist_SocialAnimationState_run_Frame *frame = (M06_M06_Socializingtourist_SocialAnimationState_run_Frame *)pFrame;
    volatile M06_M06_Socializingtourist_SocialAnimationState_run_Frame *vframe = (volatile M06_M06_Socializingtourist_SocialAnimationState_run_Frame *)pFrame;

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
        if (variables->actorStateFlags & 0x100) {
            frame->tension = ScriptImports.Zhm3Actor__Gettension(pSS->m_rThis);
            if (vframe->tension < 50.0f) {
                if (vframe->tension < 20.0f) {
                    if (ScriptImports.Engine__Random() > 0.85f) {
                        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_IDLE, eAudioEvent_NONE);
                    }
                    variables->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
                } else {
                    variables->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
                }
            } else if (vframe->tension < 60.0f) {
                variables->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
            } else {
                ((volatile FrameBitFlags *)pFrame)->savedBit12 = variables->baseFlags.bits.b12;
                variables->baseFlags.bits.b12 = 0;
                ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                return SC_CONTINUE;
            case 2:
                variables->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
                variables->baseFlags.bits.b12 = ((const volatile FrameBitFlags *)pFrame)->savedBit12;
            }
        } else if (!M06_M06_Socializingtourist_savedHasActiveTourist) {
            M06_M06_Socializingtourist_savedHasActiveTourist = 1;
            M06_M06_Socializingtourist_savedActiveTouristIndex = (u8)variables->selfIndex;
            if (variables->defaultState != NULL) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->defaultState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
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
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Socializingtourist_StartWalkingToSpot_Children;

f32 M06_M06_Socializingtourist_StartWalkingToSpot(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Socializingtourist_StartWalkingToSpot_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Socializingtourist_StartWalkingToSpot_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->partnerIndex = 0x63;
        M06_M06_Socializingtourist_savedPrimarySpotsExhausted[pScriptVariables->spotGroupIndex] = 0;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Socializingtourist_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Socializingtourist_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Socializingtourist_WalkToAlternateSpotState_enter_Children;

f32 M06_M06_Socializingtourist_WalkToAlternateSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 socialFlags2;
    M06_M06_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Socializingtourist_WalkToAlternateSpotState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Socializingtourist_WalkToAlternateSpotState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        socialFlags2 = pScriptVariables->socialFlags;
        if ((socialFlags2 & 2) || pScriptVariables->alternateSpot == -1) {
            pScriptVariables->socialFlags = socialFlags2 & ~2;
            M06_M06_Socializingtourist_savedAlternateSpotsExhausted[pScriptVariables->spotGroupIndex] = 0;
            __ob_rt_call(pSS, pFrame, 2, &M06_M06_Socializingtourist_CheckAlternateSpotStillOwned_fc);
            return SC_CONTINUE;
        }
        pScriptVariables->socialFlags = socialFlags2 | 2;
        break;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Socializingtourist_WalkToAlternateSpotState_run_Children;

f32 M06_M06_Socializingtourist_WalkToAlternateSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 walkResult;
        volatile REF spot;
        const FUNCTIONCONTROLLER *volatile callback;
    } SpotWalkFrame;
    typedef char check_walk_layout[(sizeof(void *) != 4 || sizeof(SpotWalkFrame) == 0x20) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_layout[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    enum { NoSpot = -1,
        ChildFrameSize = sizeof(M06_M06_Socializingtourist_WalkToAlternateSpotState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Socializingtourist_Variables *variables = pSS->m_pScriptVariables;
    SpotWalkFrame *walk = (SpotWalkFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *childFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (variables->alternateSpot == NoSpot ||
            M06_M06_Socializingtourist_savedAlternateSpotOwners[variables->alternateSpot] == NoSpot) {
            variables->needsSpot = 1;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        walk->spot = ScriptImports.Zlist__Getref(variables->alternateSpotList, variables->alternateSpot - variables->alternateBase);
        if (walk->spot == 0) {
            variables->needsSpot = 1;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Socializingtourist_WalkToSpotState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3: {
        InteractionArguments *arguments;
        walk->callback = NULL;
        arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = walk->spot;
        arguments->callback = walk->callback;
        arguments->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 4: {
        LocalVarEntry *childFrame = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)childFrame)->target = &M06_M06_Socializingtourist_WalkToAlternateSpotState;
        walk->walkResult = ((InteractionArguments *)childFrame)->result;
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
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M06_M06_Socializingtourist_AcceptDanceRequest(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptBool accepted;
        u8 padding[3];
        volatile s32 partner;
    } DanceRequestFrame;
    typedef char check_request_layout[(sizeof(void *) != 4 || sizeof(DanceRequestFrame) == 0x1C) ? 1 : -1];
    enum { NoPartner = 99,
        NoSpot = -1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Socializingtourist_Variables *variables = pSS->m_pScriptVariables;
    DanceRequestFrame *request = (DanceRequestFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (variables->perception.level <= eInterestlevel_Neutral && !ScriptImports.Zactor__Isdead(pSS->m_rThis) &&
            !ScriptImports.Zactor__Isunconscious(pSS->m_rThis) && variables->partnerIndex == NoPartner &&
            variables->primarySpot == NoSpot) {
            variables->partnerIndex = request->partner;
            if (variables->partnerIndex == variables->selfIndex) {
                variables->needsSpot = 1;
            }
            request->accepted = 1;
        } else {
            request->accepted = 0;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    return __ob_rt_return(pSS);
}
