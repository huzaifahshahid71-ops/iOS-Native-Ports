#include "openblood/decompiled.h"
#include "M09_M09_Civilian.h"

#define M09_M09_SQUAREDANCER_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    union { \
        u32 danceFlags; \
        struct { \
            u8 dancing : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 unknown2D0; \
    REF danceFloorBox; \
    REF dancePartner; \
    s32 spot2; \
    u16 squareDance01Anim; \
    u8 unknown2E2[2]; \
    REF eventList;

typedef struct {
    M09_M09_SQUAREDANCER_VARIABLES
} M09_M09_Squaredancer_Variables;
typedef char check_m09_m09_squaredancer_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_Variables) == 0x2e8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M09_M09_Squaredancer_AnswerReadyToDanceState_run_Frame;
typedef char check_m09_m09_squaredancer_answerreadytodancestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_AnswerReadyToDanceState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 levelcontrol;
} M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_Frame;
typedef char check_m09_m09_squaredancer_hitmanwantstodancestate_destroy_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 hitman;
    v3 positionOffset;
} M09_M09_Squaredancer_HitmanWantsToDanceState_enter_Frame;
typedef char check_m09_m09_squaredancer_hitmanwantstodancestate_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_HitmanWantsToDanceState_enter_Frame) == 0x24) ? 1 : -1];

typedef struct {
    v3 direction;
    v3 position;
    u8 unknown18[36];
} M09_M09_Squaredancer_HitmanWantsToDanceState_Variables;
typedef char check_m09_m09_squaredancer_hitmanwantstodancestate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_HitmanWantsToDanceState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 levelcontrol;
} M09_M09_Squaredancer_DanceWithHitmanState_run_Frame;
typedef char check_m09_m09_squaredancer_dancewithhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_DanceWithHitmanState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 moveResult;
} M09_M09_Squaredancer_WalkToDanceWithHitmanState_run_Frame;
typedef char check_m09_m09_squaredancer_walktodancewithhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_WalkToDanceWithHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Squaredancer_WaitAfterWarningState_run_Frame;
typedef char check_m09_m09_squaredancer_waitafterwarningstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_WaitAfterWarningState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M09_M09_Squaredancer_CallPartnerToDanceState_run_Frame;
typedef char check_m09_m09_squaredancer_callpartnertodancestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_CallPartnerToDanceState_run_Frame) == 0x18) ? 1 : -1];

extern f32 M09_M09_Squaredancer_savedStatic2;
extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_CoupleChatState;
extern const STATECONTROLLER M09_M09_Civilian_DeclineDrinkState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtTargetUnlessFighting_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayStandAnimation_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_root_enter_fc;
extern const STATECONTROLLER M09_M09_Civilian_WalkToToiletState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayGestureAnimations_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_AdjustFinalPerceptionLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_WarnHitmanState;
extern const SCRIPTCREATOR __ob_script_M09_M09_Civilian;
extern const STATECONTROLLER M09_M09_Civilian_root;
extern const STATECONTROLLER M09_M09_Civilian_DrinkState;
extern const STATECONTROLLER M09_M09_Civilian_WeddingGuestState;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M09_M09_Civilian_Imports(ScriptState *pSS);
extern u8 M09_M09_Squaredancer_savedHitmanCanDance;
extern u8 M09_M09_Squaredancer_savedTrespassWarningGiven;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceState_run_fc;
const STATECONTROLLER M09_M09_Squaredancer_DanceState;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceWithHitmanState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceWithHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceWithHitmanState_run_fc;
const STATECONTROLLER M09_M09_Squaredancer_DanceWithHitmanState;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_HitmanWantsToDanceState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_fc;
const STATECONTROLLER M09_M09_Squaredancer_HitmanWantsToDanceState;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_WalkToDanceWithHitmanState_run_fc;
const STATECONTROLLER M09_M09_Squaredancer_WalkToDanceWithHitmanState;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_TrespassingHitmanState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_TrespassingHitmanState_destroy_fc;
const STATECONTROLLER M09_M09_Squaredancer_TrespassingHitmanState;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_WarnTrespassState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_WarnTrespassState_run_fc;
const STATECONTROLLER M09_M09_Squaredancer_WarnTrespassState;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_WaitAfterWarningState_run_fc;
const STATECONTROLLER M09_M09_Squaredancer_WaitAfterWarningState;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_root_run_fc;
const STATECONTROLLER M09_M09_Squaredancer_root;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_WaitForPartnerReadyState_run_fc;
const STATECONTROLLER M09_M09_Squaredancer_WaitForPartnerReadyState;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_CallPartnerToDanceState_run_fc;
const STATECONTROLLER M09_M09_Squaredancer_CallPartnerToDanceState;
const FUNCTIONCONTROLLER M09_M09_Squaredancer_AnswerReadyToDanceState_run_fc;
const STATECONTROLLER M09_M09_Squaredancer_AnswerReadyToDanceState;
f32 M09_M09_Squaredancer_DanceState_enter(ScriptState *pSS);
f32 M09_M09_Squaredancer_DanceState_destroy(ScriptState *pSS);
void M09_M09_Squaredancer_DanceState_on_m09_begindance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_DanceState_on_m09_stopdancing(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_DanceState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Squaredancer_DanceState_run(ScriptState *pSS);
f32 M09_M09_Squaredancer_DanceWithHitmanState_enter(ScriptState *pSS);
f32 M09_M09_Squaredancer_DanceWithHitmanState_destroy(ScriptState *pSS);
f32 M09_M09_Squaredancer_DanceWithHitmanState_run(ScriptState *pSS);
f32 M09_M09_Squaredancer_HitmanWantsToDanceState_enter(ScriptState *pSS);
f32 M09_M09_Squaredancer_HitmanWantsToDanceState_destroy(ScriptState *pSS);
void M09_M09_Squaredancer_DanceWithHitmanState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_DanceWithHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_DanceWithHitmanState_on_m09_getreadytodance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_DanceWithHitmanState_on_m09_hmleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_DanceWithHitmanState_on_m09_stopdancing(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_DanceWithHitmanState_on_m09_waitforhmtoleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_DanceWithHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Squaredancer_WalkToDanceWithHitmanState_run(ScriptState *pSS);
f32 M09_M09_Squaredancer_root_enter(ScriptState *pSS);
f32 M09_M09_Squaredancer_TrespassingHitmanState_enter(ScriptState *pSS);
f32 M09_M09_Squaredancer_TrespassingHitmanState_destroy(ScriptState *pSS);
void M09_M09_Squaredancer_TrespassingHitmanState_on_m09_hmleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_TrespassingHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Squaredancer_WarnTrespassState_enter(ScriptState *pSS);
f32 M09_M09_Squaredancer_WarnTrespassState_run(ScriptState *pSS);
f32 M09_M09_Squaredancer_WaitAfterWarningState_run(ScriptState *pSS);
void M09_M09_Squaredancer_Imports(ScriptState *pSS);
void M09_M09_Squaredancer_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_on_m09_getreadytodance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_on_m09_hitmanwantstodance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_on_m09_hmleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_on_m09_waitforhmtoleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Squaredancer_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M09_M09_Squaredancer_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Squaredancer_root_run(ScriptState *pSS);
void M09_M09_Squaredancer_StaticImports(ScriptState *pSS);
void M09_M09_Squaredancer_Initialize(void);
void M09_M09_Squaredancer_UnpackResources(ScriptState *pSS);
void M09_M09_Squaredancer_UnpackStaticResources(ScriptState *pSS);
void M09_M09_Squaredancer_WaitForPartnerReadyState_on_m09_readytodance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_WaitForPartnerReadyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Squaredancer_WaitForPartnerReadyState_run(ScriptState *pSS);
f32 M09_M09_Squaredancer_CallPartnerToDanceState_run(ScriptState *pSS);
void M09_M09_Squaredancer_AnswerReadyToDanceState_on_m09_begindance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Squaredancer_AnswerReadyToDanceState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Squaredancer_AnswerReadyToDanceState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Squaredancer_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M09_M09_Squaredancer_AdjustFinalPerceptionLevel_fc,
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
    &M09_M09_Civilian_PlayGestureAnimations_fc,
    &M09_M09_Civilian_PlayStandAnimation_fc,
    &M09_M09_Civilian_LookAtTargetUnlessFighting_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M09_M09_Squaredancer_virtual_states[] = {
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
    &M09_M09_Civilian_WeddingGuestState,
    &M09_M09_Civilian_DrinkState,
    &M09_M09_Civilian_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
    &M09_M09_Squaredancer_WaitForPartnerReadyState,
    &M09_M09_Squaredancer_DanceState,
    &M09_M09_Squaredancer_HitmanWantsToDanceState,
};
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceState_enter_fc = { M09_M09_Squaredancer_DanceState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceState_destroy_fc = { M09_M09_Squaredancer_DanceState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceState_run_fc = { M09_M09_Squaredancer_DanceState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceWithHitmanState_enter_fc = { M09_M09_Squaredancer_DanceWithHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceWithHitmanState_destroy_fc = { M09_M09_Squaredancer_DanceWithHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_DanceWithHitmanState_run_fc = { M09_M09_Squaredancer_DanceWithHitmanState_run, sizeof(M09_M09_Squaredancer_DanceWithHitmanState_run_Frame), SC_LOCALS_SIZE(M09_M09_Squaredancer_DanceWithHitmanState_run_Frame, levelcontrol), 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_HitmanWantsToDanceState_enter_fc = { M09_M09_Squaredancer_HitmanWantsToDanceState_enter, sizeof(M09_M09_Squaredancer_HitmanWantsToDanceState_enter_Frame), SC_LOCALS_SIZE(M09_M09_Squaredancer_HitmanWantsToDanceState_enter_Frame, hitman), 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_fc = { M09_M09_Squaredancer_HitmanWantsToDanceState_destroy, sizeof(M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_Frame), SC_LOCALS_SIZE(M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_Frame, levelcontrol), 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_WalkToDanceWithHitmanState_run_fc = { M09_M09_Squaredancer_WalkToDanceWithHitmanState_run, sizeof(M09_M09_Squaredancer_WalkToDanceWithHitmanState_run_Frame), SC_LOCALS_SIZE(M09_M09_Squaredancer_WalkToDanceWithHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_root_enter_fc = { M09_M09_Squaredancer_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_TrespassingHitmanState_enter_fc = { M09_M09_Squaredancer_TrespassingHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_TrespassingHitmanState_destroy_fc = { M09_M09_Squaredancer_TrespassingHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_WarnTrespassState_enter_fc = { M09_M09_Squaredancer_WarnTrespassState_enter, sizeof(LocalVarEntry), 0, 0 };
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
    ZSC_EVENT warnEvent;
} M09_M09_Squaredancer_WarnTrespassState_run_Frame;
typedef char check_m09_m09_squaredancer_warntrespassstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_WarnTrespassState_run_Frame) == 0x20) ? 1 : -1];
static unsigned short M09_M09_Squaredancer_WarnTrespassState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Squaredancer_WarnTrespassState_run_Frame, warnEvent), SC_MEMBER_END(M09_M09_Squaredancer_WarnTrespassState_run_Frame, warnEvent.pData), FIXUP_END };
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
    u32 inheritedResponse;
} M09_M09_Squaredancer_AdjustFinalPerceptionLevel_Frame;
typedef char check_m09_m09_squaredancer_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_AdjustFinalPerceptionLevel_Frame) == 0x50) ? 1 : -1];


const FUNCTIONCONTROLLER M09_M09_Squaredancer_WarnTrespassState_run_fc = { M09_M09_Squaredancer_WarnTrespassState_run, sizeof(M09_M09_Squaredancer_WarnTrespassState_run_Frame), SC_LOCALS_SIZE(M09_M09_Squaredancer_WarnTrespassState_run_Frame, frameFlags), M09_M09_Squaredancer_WarnTrespassState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_WaitAfterWarningState_run_fc = { M09_M09_Squaredancer_WaitAfterWarningState_run, sizeof(M09_M09_Squaredancer_WaitAfterWarningState_run_Frame), SC_LOCALS_SIZE(M09_M09_Squaredancer_WaitAfterWarningState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_AdjustFinalPerceptionLevel_fc = { M09_M09_Squaredancer_AdjustFinalPerceptionLevel, sizeof(M09_M09_Squaredancer_AdjustFinalPerceptionLevel_Frame), SC_LOCALS_SIZE(M09_M09_Squaredancer_AdjustFinalPerceptionLevel_Frame, inheritedResponse), 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_root_run_fc = { M09_M09_Squaredancer_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_WaitForPartnerReadyState_run_fc = { M09_M09_Squaredancer_WaitForPartnerReadyState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_CallPartnerToDanceState_run_fc = { M09_M09_Squaredancer_CallPartnerToDanceState_run, sizeof(M09_M09_Squaredancer_CallPartnerToDanceState_run_Frame), SC_LOCALS_SIZE(M09_M09_Squaredancer_CallPartnerToDanceState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Squaredancer_AnswerReadyToDanceState_run_fc = { M09_M09_Squaredancer_AnswerReadyToDanceState_run, sizeof(M09_M09_Squaredancer_AnswerReadyToDanceState_run_Frame), SC_LOCALS_SIZE(M09_M09_Squaredancer_AnswerReadyToDanceState_run_Frame, moveResult), 0 };
const STATECONTROLLER M09_M09_Squaredancer_root = { &M09_M09_Squaredancer_root_run_fc, &M09_M09_Squaredancer_root_enter_fc, 0, 0, M09_M09_Squaredancer_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Squaredancer_DanceState = { &M09_M09_Squaredancer_DanceState_run_fc, &M09_M09_Squaredancer_DanceState_enter_fc, &M09_M09_Squaredancer_DanceState_destroy_fc, M09_M09_Squaredancer_DanceState_messages, M09_M09_Squaredancer_functions, 2, 7, &M09_M09_Squaredancer_root, 0 };
const STATECONTROLLER M09_M09_Squaredancer_DanceWithHitmanState = { &M09_M09_Squaredancer_DanceWithHitmanState_run_fc, &M09_M09_Squaredancer_DanceWithHitmanState_enter_fc, &M09_M09_Squaredancer_DanceWithHitmanState_destroy_fc, M09_M09_Squaredancer_DanceWithHitmanState_messages, M09_M09_Squaredancer_functions, 3, 7, &M09_M09_Squaredancer_HitmanWantsToDanceState, 0 };
const STATECONTROLLER M09_M09_Squaredancer_HitmanWantsToDanceState = { &SuspendState_run_fc, &M09_M09_Squaredancer_HitmanWantsToDanceState_enter_fc, &M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_fc, M09_M09_Squaredancer_DanceWithHitmanState_messages, M09_M09_Squaredancer_functions, 2, 7, &M09_M09_Squaredancer_root, 0 };
const STATECONTROLLER M09_M09_Squaredancer_WalkToDanceWithHitmanState = { &M09_M09_Squaredancer_WalkToDanceWithHitmanState_run_fc, 0, 0, M09_M09_Squaredancer_DanceWithHitmanState_messages, M09_M09_Squaredancer_functions, 3, 7, &M09_M09_Squaredancer_HitmanWantsToDanceState, 0 };
const STATECONTROLLER M09_M09_Squaredancer_TrespassingHitmanState = { &SuspendState_run_fc, &M09_M09_Squaredancer_TrespassingHitmanState_enter_fc, &M09_M09_Squaredancer_TrespassingHitmanState_destroy_fc, M09_M09_Squaredancer_TrespassingHitmanState_messages, M09_M09_Squaredancer_functions, 2, 7, &M09_M09_Squaredancer_root, 0 };
const STATECONTROLLER M09_M09_Squaredancer_WarnTrespassState = { &M09_M09_Squaredancer_WarnTrespassState_run_fc, &M09_M09_Squaredancer_WarnTrespassState_enter_fc, 0, M09_M09_Squaredancer_TrespassingHitmanState_messages, M09_M09_Squaredancer_functions, 3, 7, &M09_M09_Squaredancer_TrespassingHitmanState, 0 };
const STATECONTROLLER M09_M09_Squaredancer_WaitAfterWarningState = { &M09_M09_Squaredancer_WaitAfterWarningState_run_fc, 0, 0, M09_M09_Squaredancer_TrespassingHitmanState_messages, M09_M09_Squaredancer_functions, 3, 7, &M09_M09_Squaredancer_TrespassingHitmanState, 0 };
const STATECONTROLLER M09_M09_Squaredancer_WaitForPartnerReadyState = { &M09_M09_Squaredancer_WaitForPartnerReadyState_run_fc, 0, 0, M09_M09_Squaredancer_WaitForPartnerReadyState_messages, M09_M09_Squaredancer_functions, 2, 7, &M09_M09_Squaredancer_root, 0 };
const STATECONTROLLER M09_M09_Squaredancer_CallPartnerToDanceState = { &M09_M09_Squaredancer_CallPartnerToDanceState_run_fc, 0, 0, 0, M09_M09_Squaredancer_functions, 2, 7, &M09_M09_Squaredancer_root, 0 };
const STATECONTROLLER M09_M09_Squaredancer_AnswerReadyToDanceState = { &M09_M09_Squaredancer_AnswerReadyToDanceState_run_fc, 0, 0, M09_M09_Squaredancer_AnswerReadyToDanceState_messages, M09_M09_Squaredancer_functions, 2, 7, &M09_M09_Squaredancer_root, 0 };
static const SCRIPTIMPORT M09_M09_Squaredancer_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 M09_M09_Squaredancer_savedHitmanCanDance;
extern u8 M09_M09_Squaredancer_savedTrespassWarningGiven;
static const SAVEGAMESTATICS M09_M09_Squaredancer_statics[] = { { SGST_RAW, sizeof(M09_M09_Squaredancer_savedHitmanCanDance), &M09_M09_Squaredancer_savedHitmanCanDance }, { SGST_RAW, sizeof(M09_M09_Squaredancer_savedTrespassWarningGiven), &M09_M09_Squaredancer_savedTrespassWarningGiven }, { SGST_RAW, sizeof(M09_M09_Squaredancer_savedStatic2), &M09_M09_Squaredancer_savedStatic2 }, { SGST_END, 0, 0 } };
typedef struct {
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    u8 unknown18[36];
} M09_M09_Squaredancer_DanceWithHitmanState_Variables;
typedef char check_m09_m09_squaredancer_dancewithhitmanstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_DanceWithHitmanState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[12];
    v3 dancePos;
    u8 unknown18[36];
} M09_M09_Squaredancer_WalkToDanceWithHitmanState_Variables;
typedef char check_m09_m09_squaredancer_walktodancewithhitmanstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Squaredancer_WalkToDanceWithHitmanState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M09_M09_Squaredancer_DanceWithHitmanState_Variables danceWithHitmanState;
    M09_M09_Squaredancer_HitmanWantsToDanceState_Variables hitmanWantsToDanceState;
    M09_M09_Squaredancer_WalkToDanceWithHitmanState_Variables walkToDanceWithHitmanState;
    M09_M09_Civilian_StateVariables inherited;
} M09_M09_Squaredancer_StateVariables;

const SCRIPTCREATOR __ob_script_M09_M09_Squaredancer = {
    "M09_M09_Squaredancer",
    sizeof(M09_M09_Squaredancer_Variables),
    sizeof(M09_M09_Squaredancer_StateVariables),
    &M09_M09_Squaredancer_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Squaredancer_virtual_states,
    M09_M09_Squaredancer_ProcessMessage,
    M09_M09_Squaredancer_Initialize,
    M09_M09_Squaredancer_statics,
    M09_M09_Squaredancer_Imports,
    M09_M09_Squaredancer_StaticImports,
    M09_M09_Squaredancer_UnpackResources,
    M09_M09_Squaredancer_UnpackStaticResources,
    M09_M09_Squaredancer_properties
};



f32 M09_M09_Squaredancer_DanceState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Squaredancer_Variables *pScriptVariables;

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
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        pScriptVariables->lookAtEnabled = 0;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->dancePartner;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Squaredancer_DanceState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Squaredancer_Variables *pScriptVariables;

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
        pScriptVariables->lookAtEnabled = 1;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        SF.SendCommand(pScriptVariables->dancePartner, MSG_m09_stopdancing, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
            break;
        }
        return 0.0f;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Squaredancer_DanceState_on_m09_begindance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Squaredancer_DanceState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Squaredancer_DanceState_on_m09_stopdancing(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Squaredancer_DanceState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_begindance:
        M09_M09_Squaredancer_DanceState_on_m09_begindance(pSS, msg, pData);
        return;
    case MSG_m09_stopdancing:
        M09_M09_Squaredancer_DanceState_on_m09_stopdancing(pSS, msg, pData);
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

f32 M09_M09_Squaredancer_DanceState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *next;
    LocalVarEntry *child;
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)next;
            vargs->clip = pScriptVariables->squareDance01Anim;
            vargs->spot = pScriptVariables->spot2;
        }
        *(volatile s32 *)&next->landing = 0;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)next)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendCommand(pScriptVariables->dancePartner, MSG_m09_begindance, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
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

f32 M09_M09_Squaredancer_DanceWithHitmanState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    LocalVarEntry *frame = __ob_rt_frame(pSS);
    M09_M09_Squaredancer_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(frame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->m_pNextVariables = SF.Alloc(sizeof(LookAtArguments));
        if (frame->m_pNextVariables == NULL) {
            frame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        frame->m_lNextVariablesSize = sizeof(LookAtArguments);
        frame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 0.0f);
        vars->lookAtEnabled = 0;
        ((LookAtArguments *)frame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, frame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(frame->m_pNextVariables);
    frame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
f32 M09_M09_Squaredancer_DanceWithHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Squaredancer_Variables *pScriptVariables;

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
        pScriptVariables->lookAtEnabled = 1;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Squaredancer_DanceWithHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Squaredancer_DanceWithHitmanState_run_Frame *frame;
    const volatile M09_M09_Squaredancer_DanceWithHitmanState_run_Frame *vframe;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *child;
    M09_M09_Squaredancer_DanceWithHitmanState_Variables *pStateVariables;
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Squaredancer_DanceWithHitmanState_run_Frame *)pFrame;
    vframe = (const volatile M09_M09_Squaredancer_DanceWithHitmanState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->levelcontrol = ScriptImports.Silevelcontrol__Getlevelcontrol();
        SF.SendCommand(vframe->levelcontrol, MSG_m09_hitmandancenow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->clip = pScriptVariables->squareDance01Anim;
        *(volatile s32 *)&next->pos.x = pStateVariables->positionX;
        *(volatile s32 *)&next->pos.y = pStateVariables->positionY;
        *(volatile s32 *)&next->pos.z = pStateVariables->positionZ;
        *(volatile s32 *)&next->dir.x = pStateVariables->directionX;
        *(volatile s32 *)&next->dir.y = pStateVariables->directionY;
        *(volatile s32 *)&next->dir.z = pStateVariables->directionZ;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next;
            vargs->blendOut = 10.0f;
            vargs->start = 0.0f;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = 1;
        }
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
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

f32 M09_M09_Squaredancer_HitmanWantsToDanceState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Squaredancer_HitmanWantsToDanceState_enter_Frame *frame;
    const volatile M09_M09_Squaredancer_HitmanWantsToDanceState_enter_Frame *vframe;
    v3 *position;
    v3 *positionOffset;
    M09_M09_Squaredancer_HitmanWantsToDanceState_Variables *pStateVariables;
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Squaredancer_HitmanWantsToDanceState_enter_Frame *)pFrame;
    vframe = (const volatile M09_M09_Squaredancer_HitmanWantsToDanceState_enter_Frame *)pFrame;
    pStateVariables = pSS->m_pStateVariables;
    positionOffset = &frame->positionOffset;
    position = &pStateVariables->position;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->dancing = 1;
        frame->hitman = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposdir(vframe->hitman, position, &pStateVariables->direction);
        ScriptImports.Math__Vscalar(positionOffset, &pStateVariables->direction, 271.0f);
        ScriptImports.Math__Vsub(position, position, positionOffset);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Squaredancer_HitmanWantsToDanceState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_Frame *frame;
    const volatile M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_Frame *vframe;
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_Frame *)pFrame;
    vframe = (const volatile M09_M09_Squaredancer_HitmanWantsToDanceState_destroy_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->dancing = 0;
        frame->levelcontrol = ScriptImports.Silevelcontrol__Getlevelcontrol();
        SF.SendCommand(vframe->levelcontrol, MSG_m09_stopdancing, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Squaredancer_DanceWithHitmanState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Squaredancer_DanceWithHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Squaredancer_DanceWithHitmanState_on_m09_getreadytodance(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Squaredancer_DanceWithHitmanState_on_m09_hmleave(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Squaredancer_DanceWithHitmanState_on_m09_stopdancing(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Squaredancer_DanceWithHitmanState_on_m09_waitforhmtoleave(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Squaredancer_DanceWithHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M09_M09_Squaredancer_DanceWithHitmanState_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M09_M09_Squaredancer_DanceWithHitmanState_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m09_getreadytodance:
        M09_M09_Squaredancer_DanceWithHitmanState_on_m09_getreadytodance(pSS, msg, pData);
        return;
    case MSG_m09_hmleave:
        M09_M09_Squaredancer_DanceWithHitmanState_on_m09_hmleave(pSS, msg, pData);
        return;
    case MSG_m09_waitforhmtoleave:
        M09_M09_Squaredancer_DanceWithHitmanState_on_m09_waitforhmtoleave(pSS, msg, pData);
        return;
    case MSG_m09_stopdancing:
        M09_M09_Squaredancer_DanceWithHitmanState_on_m09_stopdancing(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Squaredancer_WalkToDanceWithHitmanState_run_Children;

f32 M09_M09_Squaredancer_WalkToDanceWithHitmanState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct SquareDancerVars {
        u8 pad_000[0x2D4];
        REF danceFloorBox;
    };
    struct SquareDancerStateVars {
        u8 pad_00[0xC];
        v3 dancePos;
    };
    struct ReturnToDanceFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        s32 moveResult;
    };
    struct MoveToPosArgs {
        LocalVarEntry header;
        s32 result;
        sptr flags;
        v3 targetPos;
    };
    struct FaceHitmanArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    typedef char check_sd_s4_layout[(sizeof(void *) != 4 || (sizeof(struct SquareDancerVars) == 0x2D8 && sizeof(struct SquareDancerStateVars) == 0x18 && sizeof(struct ReturnToDanceFrame) == 0x1C && sizeof(struct MoveToPosArgs) == 0x28 && sizeof(struct FaceHitmanArgs) == 0x20)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Squaredancer_WalkToDanceWithHitmanState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Squaredancer_Variables *vars = pSS->m_pScriptVariables;
    const struct SquareDancerStateVars *state = (const struct SquareDancerStateVars *)pSS->m_pStateVariables;
    struct ReturnToDanceFrame *frame = (struct ReturnToDanceFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToPosArgs *moveArgs;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 0.0f);
        moveArgs = (volatile struct MoveToPosArgs *)pFrame->m_pNextVariables;
        moveArgs->targetPos = state->dancePos;
        moveArgs->flags = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct FaceHitmanArgs *faceArgs = (volatile struct FaceHitmanArgs *)pFrame->m_pNextVariables;
        frame->moveResult = ((const struct MoveToPosArgs *)faceArgs)->result;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 0;
        ((volatile struct FaceHitmanArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->flags.b0 = ((const struct FaceHitmanArgs *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Scene__Isposinsidebox(vars->danceFloorBox, &state->dancePos)) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M09_M09_Squaredancer_DanceWithHitmanState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:
            goto state_loop_4;
        } else {
            __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        case 5:
            goto state_loop_5;
        }
    default:
state_loop_4:
state_loop_5:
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

f32 M09_M09_Squaredancer_root_enter(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(LocalVarEntry);
    u32 inputSize;
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->squareDance01Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/SquareDance_01");
        pScriptVariables->unknown2D0 = 1;
        pScriptVariables->dancing = 0;
        pScriptVariables->idleState = &M09_M09_Squaredancer_CallPartnerToDanceState;
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 3, virtualFunction);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Squaredancer_TrespassingHitmanState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    LocalVarEntry *frame = __ob_rt_frame(pSS);
    M09_M09_Squaredancer_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(frame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->m_pNextVariables = SF.Alloc(sizeof(LookAtArguments));
        if (frame->m_pNextVariables == NULL) {
            frame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        frame->m_lNextVariablesSize = sizeof(LookAtArguments);
        frame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->lookAtEnabled = 0;
        ((LookAtArguments *)frame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, frame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(frame->m_pNextVariables);
    frame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
f32 M09_M09_Squaredancer_TrespassingHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Squaredancer_Variables *pScriptVariables;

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
        pScriptVariables->lookAtEnabled = 1;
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

void M09_M09_Squaredancer_TrespassingHitmanState_on_m09_hmleave(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { ChangeStateSlot = 3 };
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot)->m_lInputSize;
    const M09_M09_Squaredancer_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    sc_forward_message(pSS, msg, pData);
    if (variables->perception.level < eInterestlevel_Suspicious) {
        __ob_rt_call(pSS, frame, 5, SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Squaredancer_TrespassingHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_hmleave:
        M09_M09_Squaredancer_TrespassingHitmanState_on_m09_hmleave(pSS, msg, pData);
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

f32 M09_M09_Squaredancer_WarnTrespassState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        M09_M09_Squaredancer_savedTrespassWarningGiven = 1;
        M09_M09_Squaredancer_savedStatic2 = ScriptImports.Engine__Gettime();
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Squaredancer_WarnTrespassState_run_Children;

f32 M09_M09_Squaredancer_WarnTrespassState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct SquareDancerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Squaredancer_Variables, status)];
        ScriptFlagWord actorFlags;
        u8 pad_0F0[SC_MEMBER_OFFSET(M09_M09_Squaredancer_Variables, unknown2D0) - SC_MEMBER_OFFSET(M09_M09_Squaredancer_Variables, secondsUntilDizzy)];
        s32 trespassLineIndex;
        u8 pad_2D4[SC_MEMBER_OFFSET(M09_M09_Squaredancer_Variables, eventList) - SC_MEMBER_OFFSET(M09_M09_Squaredancer_Variables, danceFloorBox)];
        REF dancerList;
    };
    struct WarnTrespassFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        ZSC_EVENT warnEvent;
    };
    struct FaceHitmanArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct PointAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_sd_s6_layout[(sizeof(void *) != 4 || (sizeof(struct SquareDancerVars) == 0x2E8 && sizeof(struct WarnTrespassFrame) == 0x20 && sizeof(struct FaceHitmanArgs) == 0x20 && sizeof(struct PointAnimArgs) == 0x1C)) ? 1 : -1];
    enum { SpeechFinishedFlag = 0x200,
        ScriptStateInterruptFlag = 8 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct SquareDancerVars *vars = (struct SquareDancerVars *)pSS->m_pScriptVariables;
    struct WarnTrespassFrame *frame = (struct WarnTrespassFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Squaredancer_WarnTrespassState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Squaredancer_WarnTrespassState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct FaceHitmanArgs *faceArgs = (volatile struct FaceHitmanArgs *)pFrame->m_pNextVariables;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceHitmanArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PointAnimArgs *animArgs = (volatile struct PointAnimArgs *)pFrame->m_pNextVariables;
        frame->flags.b0 = ((const struct FaceHitmanArgs *)animArgs)->result.b0;
        ((volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)animArgs)->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
        ((volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        switch (vars->trespassLineIndex) {
        case 1:
            ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_TRESPASS1, eAudioEvent_NONE);
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_TRESPASS2, eAudioEvent_NONE);
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_TRESPASS3, eAudioEvent_NONE);
            break;
        }
        vars->trespassLineIndex++;
        if (vars->trespassLineIndex >= 4) {
            vars->trespassLineIndex = 1;
        }
    case 4:
        if (!(vars->actorFlags.word & SpeechFinishedFlag) && !(pSS->m_Flags & ScriptStateInterruptFlag)) {
            pFrame->m_lFunctionIndex = 4;
            return SC_YIELD;
        }
        {
            void (*const *sendEventToList)(REF, ScriptEventArgument) =
                (void (*const *)(REF, ScriptEventArgument))&ScriptImports.Zlist__Sendeventtolist;
            volatile struct WarnTrespassFrame *vframe = frame;
            vframe->warnEvent.pData = NULL;
            vframe->warnEvent.zmsg = MSG_m09_waitforhmtoleave;
            (*sendEventToList)(vars->dancerList, frame->warnEvent);
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M09_M09_Squaredancer_WaitAfterWarningState;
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

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Squaredancer_WaitAfterWarningState_run_Children;

f32 M09_M09_Squaredancer_WaitAfterWarningState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Squaredancer_WaitAfterWarningState_run_Frame *frame;
    volatile M09_M09_Squaredancer_WaitAfterWarningState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Squaredancer_WaitAfterWarningState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Squaredancer_WaitAfterWarningState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Squaredancer_WaitAfterWarningState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Squaredancer_WaitAfterWarningState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnFlags = (vframe->turnFlags & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        if (10.0f < (ScriptImports.Engine__Gettime() - M09_M09_Squaredancer_savedStatic2)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Squaredancer_WarnTrespassState;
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

void M09_M09_Squaredancer_Imports(ScriptState *pSS) {
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->spot2, sizeof(pScriptVariables->spot2));
    SF.Input(&pScriptVariables->dancePartner, sizeof(pScriptVariables->dancePartner));
    SF.Input(&pScriptVariables->eventList, sizeof(pScriptVariables->eventList));
    SF.Input(&pScriptVariables->danceFloorBox, sizeof(pScriptVariables->danceFloorBox));
}

void M09_M09_Squaredancer_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Squaredancer_savedHitmanCanDance = 1;
    SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m09_hitmancandance, NULL, pSS->m_rThis);
}

void M09_M09_Squaredancer_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    ZSC_EVENT event;

    M09_M09_Squaredancer_savedHitmanCanDance = 0;
    event.zmsg = MSG_m09_hmleave;
    event.pData = NULL;
    M09_M09_Squaredancer_savedTrespassWarningGiven = 0;
    ScriptImports.Zlist__Sendeventtolist_with_event(((M09_M09_Squaredancer_Variables *)pSS->m_pScriptVariables)->eventList, event);
    SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m09_hitmancannotdance, NULL, pSS->m_rThis);
}

void M09_M09_Squaredancer_on_m09_getreadytodance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Squaredancer_AnswerReadyToDanceState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Squaredancer_on_m09_hitmanwantstodance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->gender == 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Squaredancer_WalkToDanceWithHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Squaredancer_on_m09_hmleave(ScriptState *pSS, ZMSG msg, void *pData) {
    ((M09_M09_Squaredancer_Variables *)pSS->m_pScriptVariables)->idleState = &M09_M09_Squaredancer_CallPartnerToDanceState;
}

void M09_M09_Squaredancer_on_m09_waitforhmtoleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    pScriptVariables->idleState = &M09_M09_Squaredancer_WaitAfterWarningState;
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        __ob_rt_call(pSS, frame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

f32 M09_M09_Squaredancer_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u32 response;
        u32 perceptionFlags;
        u32 responseFlags;
        u32 proposedResponse;
        ScriptPerception perception;
        u32 inheritedResponse;
    } PerceptionFilterFrame;
    typedef char check_perception_filter_frame[(sizeof(void *) != 4 || sizeof(PerceptionFilterFrame) == 0x50) ? 1 : -1];
    enum { ChangeStateSlot = 3 };
    const u8 *hitmanCanDance = (const u8 *)&M09_M09_Squaredancer_savedHitmanCanDance;
    const u8 *trespassWarningGiven = (const u8 *)&M09_M09_Squaredancer_savedTrespassWarningGiven;
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    M09_M09_Squaredancer_Variables *variables;
    M09_M09_Squaredancer_AdjustFinalPerceptionLevel_Frame *frame;
    volatile M09_M09_Squaredancer_AdjustFinalPerceptionLevel_Frame *arguments;
    u16 frameSize = sizeof(PerceptionFilterFrame);
    u16 changeStateSize;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (M09_M09_Squaredancer_AdjustFinalPerceptionLevel_Frame *)pFrame;
    arguments = frame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        changeStateSize = SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot)->m_lInputSize;
        if (frameSize < changeStateSize) {
            frameSize = changeStateSize;
        }
        childFrame = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->perception.level < eInterestlevel_Suspicious) {
            if (arguments->perception.type == ePerceptionType_HitmanVisible) {
                if (*hitmanCanDance) {
                    if (!*trespassWarningGiven) {
                        variables->idleState = &M09_M09_Squaredancer_WarnTrespassState;
                    } else {
                        variables->idleState = &M09_M09_Squaredancer_WaitAfterWarningState;
                    }
                    if (!variables->dancing) {
                        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot));
                        return SC_CONTINUE;
                    }
                }
            }
        }
    case 2: {
        volatile M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *parent = (volatile M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *)pFrame->m_pNextVariables;
        parent->perception = frame->perception;
        parent->flagsLo = arguments->flagsLo;
        parent->flagsHi = arguments->flagsHi;
        parent->level = arguments->level;
    }
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Civilian_AdjustFinalPerceptionLevel_fc);
        return SC_CONTINUE;
    case 3:
        arguments->inheritedResponse = ((u32)((M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *)pFrame->m_pNextVariables)->result);
        frame->result = arguments->inheritedResponse;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Squaredancer_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M09_M09_Squaredancer_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M09_M09_Squaredancer_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m09_getreadytodance:
        M09_M09_Squaredancer_on_m09_getreadytodance(pSS, msg, pData);
        return;
    case MSG_m09_hmleave:
        M09_M09_Squaredancer_on_m09_hmleave(pSS, msg, pData);
        return;
    case MSG_m09_waitforhmtoleave:
        M09_M09_Squaredancer_on_m09_waitforhmtoleave(pSS, msg, pData);
        return;
    case MSG_m09_hitmanwantstodance:
        M09_M09_Squaredancer_on_m09_hitmanwantstodance(pSS, msg, pData);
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

f32 M09_M09_Squaredancer_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Squaredancer_root_enter_fc);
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

void M09_M09_Squaredancer_StaticImports(ScriptState *pSS) {
}

void M09_M09_Squaredancer_Initialize(void) {
    M09_M09_Squaredancer_savedHitmanCanDance = 0;
    M09_M09_Squaredancer_savedTrespassWarningGiven = 0;
    M09_M09_Squaredancer_savedStatic2 = 0.0f;
}

void M09_M09_Squaredancer_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Squaredancer_UnpackStaticResources(ScriptState *pSS) {
}

void M09_M09_Squaredancer_WaitForPartnerReadyState_on_m09_readytodance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    SF.SendCommand(pScriptVariables->dancePartner, MSG_m09_begindance, NULL, pSS->m_rThis);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Squaredancer_DanceState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Squaredancer_WaitForPartnerReadyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_readytodance:
        M09_M09_Squaredancer_WaitForPartnerReadyState_on_m09_readytodance(pSS, msg, pData);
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

f32 M09_M09_Squaredancer_WaitForPartnerReadyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Squaredancer_CallPartnerToDanceState_run_Children;

f32 M09_M09_Squaredancer_CallPartnerToDanceState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Squaredancer_CallPartnerToDanceState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Squaredancer_CallPartnerToDanceState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Squaredancer_CallPartnerToDanceState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Squaredancer_CallPartnerToDanceState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->spot2);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->dancePartner, MSG_m09_getreadytodance, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Squaredancer_WaitForPartnerReadyState;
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

void M09_M09_Squaredancer_AnswerReadyToDanceState_on_m09_begindance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Squaredancer_DanceState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Squaredancer_AnswerReadyToDanceState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_begindance:
        M09_M09_Squaredancer_AnswerReadyToDanceState_on_m09_begindance(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M09_M09_Squaredancer_AnswerReadyToDanceState_run_Children;

f32 M09_M09_Squaredancer_AnswerReadyToDanceState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Squaredancer_AnswerReadyToDanceState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M09_M09_Squaredancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Squaredancer_AnswerReadyToDanceState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Squaredancer_AnswerReadyToDanceState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Squaredancer_AnswerReadyToDanceState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->spot2);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->dancePartner, MSG_m09_readytodance, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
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
