#include "openblood/decompiled.h"
#include "payloads.h"
#include "M02_M02_Partymember.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M02_M02_PARTYGIRL_VARIABLES \
    M02_M02_PARTYMEMBER_VARIABLES \
    f32 lastFlirtTime; \
    s32 suitA; \
    s32 suitB; \
    anim drinkChampagne; \
    anim gettingPatAnim; \
    anim holdChampagne; \
    u8 unknown2D2[2]; \
    s32 suitReaction; \
    REF suitListA; \
    REF suitListB;

typedef struct {
    M02_M02_PARTYGIRL_VARIABLES
} M02_M02_Partygirl_Variables;
typedef char check_m02_m02_partygirl_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_Variables) == 0x2e0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 currenthitmansuit;
} M02_M02_Partygirl_ReactToHitmanSuit_Frame;
typedef char check_m02_m02_partygirl_reacttohitmansuit_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_ReactToHitmanSuit_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 likedSwimsuitLine2;
    s32 photographerLine1;
    s32 photographerLine2;
    s32 photographerSwimsuitLine1;
    s32 photographerSwimsuitLine2;
    s32 likedLine1;
    s32 likedLine2;
    s32 likedSwimsuitLine1;
    f32 idleDeadline;
    f32 lineRoll;
    anim idleClip;
    u8 unknown3E[2];
    s32 moveResult;
} M02_M02_Partygirl_FlirtWithHitmanState_run_Frame;
typedef char check_m02_m02_partygirl_flirtwithhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_FlirtWithHitmanState_run_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 clip;
    u8 unknown16[2];
} M02_M02_Partygirl_ActionFinishedIdleState_run_Frame;
typedef char check_m02_m02_partygirl_actionfinishedidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_ActionFinishedIdleState_run_Frame) == 0x18) ? 1 : -1];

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
} M02_M02_Partygirl_TalkToPartnerState_run_Frame;
typedef char check_m02_m02_partygirl_talktopartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_TalkToPartnerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 clip;
    u8 unknown16[2];
} M02_M02_Partygirl_ConversationIdleState_run_Frame;
typedef char check_m02_m02_partygirl_conversationidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_ConversationIdleState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M02_M02_Partygirl_GoToBartenderState_run_Frame;
typedef char check_m02_m02_partygirl_gotobartenderstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_GoToBartenderState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 pickupFlags;
    u8 unknown15[2];
    u8 unknown17;
} M02_M02_Partygirl_HoldChampagneState_run_Frame;
typedef char check_m02_m02_partygirl_holdchampagnestate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_HoldChampagneState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 idleDeadline;
    anim idleClip;
    u8 unknown1A[2];
} M02_M02_Partygirl_PartyIdleState_run_Frame;
typedef char check_m02_m02_partygirl_partyidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_PartyIdleState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 movementResult;
} M02_M02_Partygirl_SmokingState_run_Frame;
typedef char check_m02_m02_partygirl_smokingstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_SmokingState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpDrinkWithLeftHand_fc;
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
extern const FUNCTIONCONTROLLER M02_M02_Partymember_root_enter_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_ChooseListenAnimation_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_ChooseTalkAnimation_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_ChooseIdleAnimation_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_GetUpFromFront_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_GetUpFromFrontFast_fc;
extern const SCRIPTCREATOR __ob_script_M02_M02_Partymember;
extern const STATECONTROLLER M02_M02_Partymember_root;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_GreetGuest_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M02_M02_Partymember_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M02_M02_Partygirl_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_ReactToHitmanSuit_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_GoToBartenderState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_GoToBartenderState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_GoToBartenderState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_HoldChampagneState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_HoldChampagneState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_HoldChampagneState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_HoldChampagneState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_DrinkServedState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_DrinkServedState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_DrinkServedState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_WaitForDrinkState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_WaitForDrinkState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_WaitForDrinkState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_state1_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_state1_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_SlapButtReactionState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_SlapButtReactionState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_SlapButtReactionState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_GettingPattedState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_GettingPattedState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_GettingPattedState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_PartyIdleState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_PartyIdleState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_PartyIdleState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_PartyIdleState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_SmokingState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_SmokingState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_SmokingState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_FlirtWithHitmanState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_FlirtWithHitmanState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_FlirtWithHitmanState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_ActionFinishedIdleState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_ActionFinishedIdleState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_ActionFinishedIdleState;
const STATECONTROLLER M02_M02_Partygirl_state1;
const FUNCTIONCONTROLLER M02_M02_Partygirl_GuestTalkState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_GuestTalkState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_TalkToPartnerState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_TalkToPartnerState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_TalkToPartnerState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_ConversationIdleState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_ConversationIdleState_run_fc;
const STATECONTROLLER M02_M02_Partygirl_ConversationIdleState;
const FUNCTIONCONTROLLER M02_M02_Partygirl_NotifyPartyControllerActionFinished_fc;
const FUNCTIONCONTROLLER M02_M02_Partygirl_root_run_fc;
const STATECONTROLLER M02_M02_Partygirl_root;
f32 M02_M02_Partygirl_root_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_ReactToHitmanSuit(ScriptState *pSS);
void M02_M02_Partygirl_Imports(ScriptState *pSS);
void M02_M02_Partygirl_on_evm02_partycontroller_init(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_on_evm02_party_changetodrunken(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Partygirl_GoToBartenderState_enter(ScriptState *pSS);
void M02_M02_Partygirl_GoToBartenderState_on_evm02_serveguestdrink(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_GoToBartenderState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Partygirl_GoToBartenderState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_HoldChampagneState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_HoldChampagneState_destroy(ScriptState *pSS);
f32 M02_M02_Partygirl_HoldChampagneState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_DrinkServedState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_DrinkServedState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_WaitForDrinkState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_WaitForDrinkState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_state1_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_state1_destroy(ScriptState *pSS);
f32 M02_M02_Partygirl_SlapButtReactionState_enter(ScriptState *pSS);
void M02_M02_Partygirl_SlapButtReactionState_on_evm02_slapbuttstart(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_SlapButtReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Partygirl_SlapButtReactionState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_GettingPattedState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_GettingPattedState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_PartyIdleState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_PartyIdleState_destroy(ScriptState *pSS);
f32 M02_M02_Partygirl_PartyIdleState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_SmokingState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_SmokingState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_FlirtWithHitmanState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_FlirtWithHitmanState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_ActionFinishedIdleState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_ActionFinishedIdleState_run(ScriptState *pSS);
void M02_M02_Partygirl_PartyIdleState_on_message_9a1(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_PartyIdleState_on_message_9a3(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_PartyIdleState_on_message_9a4(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_PartyIdleState_on_message_9a2(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_PartyIdleState_on_message_9a9(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_PartyIdleState_on_message_9a6(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_PartyIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_GuestTalkState_on_evm02_guesttalk(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partygirl_GuestTalkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Partygirl_GuestTalkState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_TalkToPartnerState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_TalkToPartnerState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_ConversationIdleState_enter(ScriptState *pSS);
f32 M02_M02_Partygirl_ConversationIdleState_run(ScriptState *pSS);
f32 M02_M02_Partygirl_NotifyPartyControllerActionFinished(ScriptState *pSS);
f32 M02_M02_Partygirl_root_run(ScriptState *pSS);
void M02_M02_Partygirl_StaticImports(ScriptState *pSS);
void M02_M02_Partygirl_Initialize(void);
void M02_M02_Partygirl_UnpackResources(ScriptState *pSS);
void M02_M02_Partygirl_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Partygirl_functions[] = {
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
    &M02_M02_Partymember_ChooseListenAnimation_fc,
    &M02_M02_Partymember_GreetGuest_fc,
    &M02_M02_Partymember_GetUpFromFrontFast_fc,
    &M02_M02_Partygirl_ReactToHitmanSuit_fc,
};
static const STATECONTROLLER *const M02_M02_Partygirl_virtual_states[] = {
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
const FUNCTIONCONTROLLER M02_M02_Partygirl_root_enter_fc = { M02_M02_Partygirl_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_ReactToHitmanSuit_fc = { M02_M02_Partygirl_ReactToHitmanSuit, sizeof(M02_M02_Partygirl_ReactToHitmanSuit_Frame), SC_LOCALS_SIZE(M02_M02_Partygirl_ReactToHitmanSuit_Frame, currenthitmansuit), 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_GoToBartenderState_enter_fc = { M02_M02_Partygirl_GoToBartenderState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_GoToBartenderState_run_fc = { M02_M02_Partygirl_GoToBartenderState_run, sizeof(M02_M02_Partygirl_GoToBartenderState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partygirl_GoToBartenderState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_HoldChampagneState_enter_fc = { M02_M02_Partygirl_HoldChampagneState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_HoldChampagneState_destroy_fc = { M02_M02_Partygirl_HoldChampagneState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_HoldChampagneState_run_fc = { M02_M02_Partygirl_HoldChampagneState_run, sizeof(M02_M02_Partygirl_HoldChampagneState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partygirl_HoldChampagneState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_DrinkServedState_enter_fc = { M02_M02_Partygirl_DrinkServedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_DrinkServedState_run_fc = { M02_M02_Partygirl_DrinkServedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_WaitForDrinkState_enter_fc = { M02_M02_Partygirl_WaitForDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_WaitForDrinkState_run_fc = { M02_M02_Partygirl_WaitForDrinkState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_state1_enter_fc = { M02_M02_Partygirl_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_state1_destroy_fc = { M02_M02_Partygirl_state1_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_SlapButtReactionState_enter_fc = { M02_M02_Partygirl_SlapButtReactionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_SlapButtReactionState_run_fc = { M02_M02_Partygirl_SlapButtReactionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_GettingPattedState_enter_fc = { M02_M02_Partygirl_GettingPattedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_GettingPattedState_run_fc = { M02_M02_Partygirl_GettingPattedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_PartyIdleState_enter_fc = { M02_M02_Partygirl_PartyIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_PartyIdleState_destroy_fc = { M02_M02_Partygirl_PartyIdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_PartyIdleState_run_fc = { M02_M02_Partygirl_PartyIdleState_run, sizeof(M02_M02_Partygirl_PartyIdleState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partygirl_PartyIdleState_run_Frame, idleDeadline), 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_SmokingState_enter_fc = { M02_M02_Partygirl_SmokingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_SmokingState_run_fc = { M02_M02_Partygirl_SmokingState_run, sizeof(M02_M02_Partygirl_SmokingState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partygirl_SmokingState_run_Frame, movementResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_FlirtWithHitmanState_enter_fc = { M02_M02_Partygirl_FlirtWithHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_FlirtWithHitmanState_run_fc = { M02_M02_Partygirl_FlirtWithHitmanState_run, sizeof(M02_M02_Partygirl_FlirtWithHitmanState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partygirl_FlirtWithHitmanState_run_Frame, likedSwimsuitLine2), 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_ActionFinishedIdleState_enter_fc = { M02_M02_Partygirl_ActionFinishedIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_ActionFinishedIdleState_run_fc = { M02_M02_Partygirl_ActionFinishedIdleState_run, sizeof(M02_M02_Partygirl_ActionFinishedIdleState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partygirl_ActionFinishedIdleState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_GuestTalkState_run_fc = { M02_M02_Partygirl_GuestTalkState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_TalkToPartnerState_enter_fc = { M02_M02_Partygirl_TalkToPartnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_TalkToPartnerState_run_fc = { M02_M02_Partygirl_TalkToPartnerState_run, sizeof(M02_M02_Partygirl_TalkToPartnerState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partygirl_TalkToPartnerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_ConversationIdleState_enter_fc = { M02_M02_Partygirl_ConversationIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_ConversationIdleState_run_fc = { M02_M02_Partygirl_ConversationIdleState_run, sizeof(M02_M02_Partygirl_ConversationIdleState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partygirl_ConversationIdleState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_NotifyPartyControllerActionFinished_fc = { M02_M02_Partygirl_NotifyPartyControllerActionFinished, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partygirl_root_run_fc = { M02_M02_Partygirl_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M02_M02_Partygirl_root = { &M02_M02_Partygirl_root_run_fc, &M02_M02_Partygirl_root_enter_fc, 0, 0, M02_M02_Partygirl_functions, 1, 6, &M02_M02_Partymember_root, 0 };
const STATECONTROLLER M02_M02_Partygirl_GoToBartenderState = { &M02_M02_Partygirl_GoToBartenderState_run_fc, &M02_M02_Partygirl_GoToBartenderState_enter_fc, 0, M02_M02_Partygirl_GoToBartenderState_messages, M02_M02_Partygirl_functions, 3, 6, &M02_M02_Partygirl_state1, 0 };
const STATECONTROLLER M02_M02_Partygirl_HoldChampagneState = { &M02_M02_Partygirl_HoldChampagneState_run_fc, &M02_M02_Partygirl_HoldChampagneState_enter_fc, &M02_M02_Partygirl_HoldChampagneState_destroy_fc, M02_M02_Partygirl_GoToBartenderState_messages, M02_M02_Partygirl_functions, 4, 6, &M02_M02_Partygirl_GoToBartenderState, 0 };
const STATECONTROLLER M02_M02_Partygirl_DrinkServedState = { &M02_M02_Partygirl_DrinkServedState_run_fc, &M02_M02_Partygirl_DrinkServedState_enter_fc, 0, M02_M02_Partygirl_GoToBartenderState_messages, M02_M02_Partygirl_functions, 4, 6, &M02_M02_Partygirl_GoToBartenderState, 0 };
const STATECONTROLLER M02_M02_Partygirl_WaitForDrinkState = { &M02_M02_Partygirl_WaitForDrinkState_run_fc, &M02_M02_Partygirl_WaitForDrinkState_enter_fc, 0, M02_M02_Partygirl_GoToBartenderState_messages, M02_M02_Partygirl_functions, 4, 6, &M02_M02_Partygirl_GoToBartenderState, 0 };
const STATECONTROLLER M02_M02_Partygirl_SlapButtReactionState = { &M02_M02_Partygirl_SlapButtReactionState_run_fc, &M02_M02_Partygirl_SlapButtReactionState_enter_fc, 0, M02_M02_Partygirl_SlapButtReactionState_messages, M02_M02_Partygirl_functions, 3, 6, &M02_M02_Partygirl_state1, 0 };
const STATECONTROLLER M02_M02_Partygirl_GettingPattedState = { &M02_M02_Partygirl_GettingPattedState_run_fc, &M02_M02_Partygirl_GettingPattedState_enter_fc, 0, M02_M02_Partygirl_SlapButtReactionState_messages, M02_M02_Partygirl_functions, 4, 6, &M02_M02_Partygirl_SlapButtReactionState, 0 };
const STATECONTROLLER M02_M02_Partygirl_PartyIdleState = { &M02_M02_Partygirl_PartyIdleState_run_fc, &M02_M02_Partygirl_PartyIdleState_enter_fc, &M02_M02_Partygirl_PartyIdleState_destroy_fc, M02_M02_Partygirl_PartyIdleState_messages, M02_M02_Partygirl_functions, 3, 6, &M02_M02_Partygirl_state1, 0 };
const STATECONTROLLER M02_M02_Partygirl_SmokingState = { &M02_M02_Partygirl_SmokingState_run_fc, &M02_M02_Partygirl_SmokingState_enter_fc, 0, M02_M02_Partygirl_PartyIdleState_messages, M02_M02_Partygirl_functions, 3, 6, &M02_M02_Partygirl_state1, 0 };
const STATECONTROLLER M02_M02_Partygirl_FlirtWithHitmanState = { &M02_M02_Partygirl_FlirtWithHitmanState_run_fc, &M02_M02_Partygirl_FlirtWithHitmanState_enter_fc, 0, M02_M02_Partygirl_PartyIdleState_messages, M02_M02_Partygirl_functions, 3, 6, &M02_M02_Partygirl_state1, 0 };
const STATECONTROLLER M02_M02_Partygirl_ActionFinishedIdleState = { &M02_M02_Partygirl_ActionFinishedIdleState_run_fc, &M02_M02_Partygirl_ActionFinishedIdleState_enter_fc, 0, M02_M02_Partygirl_PartyIdleState_messages, M02_M02_Partygirl_functions, 3, 6, &M02_M02_Partygirl_state1, 0 };
const STATECONTROLLER M02_M02_Partygirl_state1 = { &SuspendState_run_fc, &M02_M02_Partygirl_state1_enter_fc, &M02_M02_Partygirl_state1_destroy_fc, M02_M02_Partygirl_PartyIdleState_messages, M02_M02_Partygirl_functions, 2, 6, &M02_M02_Partygirl_root, 0 };
const STATECONTROLLER M02_M02_Partygirl_GuestTalkState = { &M02_M02_Partygirl_GuestTalkState_run_fc, 0, 0, M02_M02_Partygirl_GuestTalkState_messages, M02_M02_Partygirl_functions, 3, 6, &M02_M02_Partygirl_state1, 0 };
const STATECONTROLLER M02_M02_Partygirl_TalkToPartnerState = { &M02_M02_Partygirl_TalkToPartnerState_run_fc, &M02_M02_Partygirl_TalkToPartnerState_enter_fc, 0, M02_M02_Partygirl_GuestTalkState_messages, M02_M02_Partygirl_functions, 4, 6, &M02_M02_Partygirl_GuestTalkState, 0 };
const STATECONTROLLER M02_M02_Partygirl_ConversationIdleState = { &M02_M02_Partygirl_ConversationIdleState_run_fc, &M02_M02_Partygirl_ConversationIdleState_enter_fc, 0, M02_M02_Partygirl_GuestTalkState_messages, M02_M02_Partygirl_functions, 4, 6, &M02_M02_Partygirl_GuestTalkState, 0 };
static const SCRIPTIMPORT M02_M02_Partygirl_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Partygirl_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    u8 unknown0[4];
    REF drinkSpot;
    REF bartender;
    REF drink;
    REF drinkSpot2;
    u8 unknown14[40];
} M02_M02_Partygirl_GoToBartenderState_Variables;
typedef char check_m02_m02_partygirl_gotobartenderstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_GoToBartenderState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[12];
    REF drink;
    REF placement;
    u8 unknown14[40];
} M02_M02_Partygirl_HoldChampagneState_Variables;
typedef char check_m02_m02_partygirl_holdchampagnestate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_HoldChampagneState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[8];
    REF bartender;
    u8 unknownC[48];
} M02_M02_Partygirl_DrinkServedState_Variables;
typedef char check_m02_m02_partygirl_drinkservedstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_DrinkServedState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M02_M02_Partygirl_GettingPattedState_Variables;
typedef char check_m02_m02_partygirl_gettingpattedstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_GettingPattedState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 pattedPartner : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF waypoint;
    s32 duration;
    u8 unknownC[48];
} M02_M02_Partygirl_PartyIdleState_Variables;
typedef char check_m02_m02_partygirl_partyidlestate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_PartyIdleState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[4];
    REF waypoint;
    u8 unknown8[52];
} M02_M02_Partygirl_SmokingState_Variables;
typedef char check_m02_m02_partygirl_smokingstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_SmokingState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[4];
    REF waypoint;
    u8 unknown8[52];
} M02_M02_Partygirl_FlirtWithHitmanState_Variables;
typedef char check_m02_m02_partygirl_flirtwithhitmanstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_FlirtWithHitmanState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[4];
    s32 waypoint;
    s32 duration;
    u8 unknownC[48];
} M02_M02_Partygirl_state1_Variables;
typedef char check_m02_m02_partygirl_state1_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_state1_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[4];
    s32 partner;
    u8 unknown8[4];
    s32 dialogueIndex;
    u8 unknown10[44];
} M02_M02_Partygirl_GuestTalkState_Variables;
typedef char check_m02_m02_partygirl_guesttalkstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_GuestTalkState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[4];
    REF partner;
    u8 unknown8[4];
    s32 dialogueIndex;
    u8 unknown10[44];
} M02_M02_Partygirl_TalkToPartnerState_Variables;
typedef char check_m02_m02_partygirl_talktopartnerstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partygirl_TalkToPartnerState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M02_M02_Partygirl_GoToBartenderState_Variables goToBartenderState;
    M02_M02_Partygirl_HoldChampagneState_Variables holdChampagneState;
    M02_M02_Partygirl_DrinkServedState_Variables drinkServedState;
    M02_M02_Partygirl_GettingPattedState_Variables gettingPattedState;
    M02_M02_Partygirl_PartyIdleState_Variables partyIdleState;
    M02_M02_Partygirl_SmokingState_Variables smokingState;
    M02_M02_Partygirl_FlirtWithHitmanState_Variables flirtWithHitmanState;
    M02_M02_Partygirl_state1_Variables state1;
    M02_M02_Partygirl_GuestTalkState_Variables guestTalkState;
    M02_M02_Partygirl_TalkToPartnerState_Variables talkToPartnerState;
    Alllevels_Civilian_StateVariables inherited;
} M02_M02_Partygirl_StateVariables;

const SCRIPTCREATOR __ob_script_M02_M02_Partygirl = {
    "M02_M02_Partygirl",
    sizeof(M02_M02_Partygirl_Variables),
    sizeof(M02_M02_Partygirl_StateVariables),
    &M02_M02_Partygirl_root,
    &__ob_script_M02_M02_Partymember,
    M02_M02_Partygirl_virtual_states,
    M02_M02_Partygirl_ProcessMessage,
    M02_M02_Partygirl_Initialize,
    M02_M02_Partygirl_statics,
    M02_M02_Partygirl_Imports,
    M02_M02_Partygirl_StaticImports,
    M02_M02_Partygirl_UnpackResources,
    M02_M02_Partygirl_UnpackStaticResources,
    M02_M02_Partygirl_properties
};



f32 M02_M02_Partygirl_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M02_M02_Partygirl_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Partymember_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->gettingPatAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/GettingPat");
        pScriptVariables->drinkChampagne = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Eat_Drink/UB_Drink_Champagne");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Eat_Drink/UB_Hold_Champagne");
        pScriptVariables->idleState = &M02_M02_Partygirl_ActionFinishedIdleState;
        pScriptVariables->holdChampagne = anim;
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->lastFlirtTime = 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partygirl_ReactToHitmanSuit(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_ReactToHitmanSuit_Frame *frame;
    const volatile M02_M02_Partygirl_ReactToHitmanSuit_Frame *vframe;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Partygirl_ReactToHitmanSuit_Frame *)pFrame;
    vframe = (const volatile M02_M02_Partygirl_ReactToHitmanSuit_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->currenthitmansuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        if (ScriptImports.Zlist__Contains(pScriptVariables->suitListA, vframe->currenthitmansuit) != 0) {
            pScriptVariables->suitReaction = 0;
            break;
        }
        if (vframe->currenthitmansuit == pScriptVariables->suitA) {
            pScriptVariables->suitReaction = 0;
            break;
        }
        if (ScriptImports.Zlist__Contains(pScriptVariables->suitListB, vframe->currenthitmansuit) != 0) {
            pScriptVariables->suitReaction = 1;
            break;
        }
        if (vframe->currenthitmansuit == pScriptVariables->suitB) {
            pScriptVariables->suitReaction = 2;
        }
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Partygirl_Imports(ScriptState *pSS) {
    M02_M02_Partygirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M02_M02_Partymember_Imports(pSS);
    SF.Input(&pScriptVariables->suitListA, sizeof(pScriptVariables->suitListA));
    SF.Input(&pScriptVariables->suitA, sizeof(pScriptVariables->suitA));
    SF.Input(&pScriptVariables->suitListB, sizeof(pScriptVariables->suitListB));
    SF.Input(&pScriptVariables->suitB, sizeof(pScriptVariables->suitB));
}

void M02_M02_Partygirl_on_evm02_partycontroller_init(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_partycontroller_init_Payload *payload = pData;
    ((M02_M02_Partygirl_Variables *)pSS->m_pScriptVariables)->partyController = payload->controller;
}

void M02_M02_Partygirl_on_evm02_party_changetodrunken(ScriptState *pSS, ZMSG msg, void *pData) {
    ((M02_M02_Partygirl_Variables *)pSS->m_pScriptVariables)->moveSet = eMoveSet_DRUNK;
}

void M02_M02_Partygirl_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_partycontroller_init:
        M02_M02_Partygirl_on_evm02_partycontroller_init(pSS, MSG_evm02_partycontroller_init, pData);
        return;
    case MSG_evm02_party_changetodrunken:
        M02_M02_Partygirl_on_evm02_party_changetodrunken(pSS, MSG_evm02_party_changetodrunken, pData);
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

f32 M02_M02_Partygirl_GoToBartenderState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_GoToBartenderState;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Partygirl_GoToBartenderState_on_evm02_serveguestdrink(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF drink;
        REF spot;
    } ServeDrinkMessage;
    M02_M02_Partygirl_GoToBartenderState_Variables *state = pSS->m_pStateVariables;
    ScriptStateChangeArguments *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    const ServeDrinkMessage *message = pData;

    if (frame == NULL)
        ZDebugBreak();
    if (message->drink == 0) {
        frame->target = &M02_M02_Partygirl_DrinkServedState;
        __ob_rt_call_state(pSS, &frame->header, 5, &__ob_rt_change_state);
    } else {
        state->drink = message->drink;
        state->drinkSpot2 = message->spot;
        frame->target = &M02_M02_Partygirl_HoldChampagneState;
        __ob_rt_call_state(pSS, &frame->header, 6, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M02_M02_Partygirl_GoToBartenderState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_serveguestdrink:
        M02_M02_Partygirl_GoToBartenderState_on_evm02_serveguestdrink(pSS, msg, pData);
        return;
    }
    M02_M02_Partygirl_PartyIdleState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partygirl_GoToBartenderState_run_Children;

f32 M02_M02_Partygirl_GoToBartenderState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord moveResult;
    } DrinkRequestFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord resultWord;
        u8 faceTarget : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    typedef char check_move_arguments[(sizeof(void *) != 4 || sizeof(MoveArguments) == 0x24) ? 1 : -1];
    typedef struct {
        ScriptBool useRandomOffer;
        REF guest;
    } ServeGuestRequest;
    typedef char check_serve_guest_request[(sizeof(void *) != 4 || sizeof(ServeGuestRequest) == 8) ? 1 : -1];
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M02_M02_Partygirl_GoToBartenderState_Variables *state;
    DrinkRequestFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    state = pSS->m_pStateVariables;
    frame = (DrinkRequestFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_GoToBartenderState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_GoToBartenderState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile MoveArguments *arguments = (volatile MoveArguments *)pFrame->m_pNextVariables;
        arguments->target = state->drinkSpot;
        arguments->followUp = NULL;
        arguments->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        ServeGuestRequest request;
        frame->moveResult = ((const volatile MoveArguments *)pFrame->m_pNextVariables)->resultWord;
        request.guest = pSS->m_rThis;
        request.useRandomOffer = 0;
        SF.SendCommand(state->bartender, MSG_evm02_serveguestreq, &request, request.guest);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    }
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partygirl_WaitForDrinkState;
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

f32 M02_M02_Partygirl_HoldChampagneState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_HoldChampagneState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partygirl_HoldChampagneState_destroy(ScriptState *pSS) {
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
    Alllevels_Human_PickUpDrinkWithLeftHand_Frame Alllevels_Human_PickUpDrinkWithLeftHand;
    Alllevels_Human_PutDownDrinkFromLeftHand_Frame Alllevels_Human_PutDownDrinkFromLeftHand;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partygirl_HoldChampagneState_run_Children;

f32 M02_M02_Partygirl_HoldChampagneState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 pickupFlags;
    } ChampagneServiceFrame;
    enum { StopMatchingAnimation = 1,
        ItemPickedUp = 1 };
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_HoldChampagneState_run_Frame *frame;
    LocalVarEntry *child;
    const M02_M02_Partygirl_Variables *animations;
    const M02_M02_Partygirl_HoldChampagneState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Partygirl_HoldChampagneState_run_Frame *)pFrame;
    animations = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_HoldChampagneState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_HoldChampagneState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_PickUpDrinkWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = state->drink;
        ((volatile Alllevels_Human_PickUpDrinkWithLeftHand_Frame *)pFrame->m_pNextVariables)->useRegularDrinkAnimation = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PickUpDrinkWithLeftHand_fc);
        return SC_CONTINUE;
    case 2: {
        LocalVarEntry *lookAtFrame = pFrame->m_pNextVariables;
        frame->pickupFlags =
            (frame->pickupFlags & ~ItemPickedUp) |
            (((const ChampagneServiceFrame *)lookAtFrame)->pickupFlags & ItemPickedUp);
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)lookAtFrame)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = animations->holdChampagne;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = StopMatchingAnimation;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = animations->drinkChampagne;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = StopMatchingAnimation;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5: {
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        ((volatile Alllevels_Human_PutDownDrinkFromLeftHand_Frame *)pFrame->m_pNextVariables)->item = state->drink;
        ((volatile Alllevels_Human_PutDownDrinkFromLeftHand_Frame *)pFrame->m_pNextVariables)->placement = state->placement;
        ((volatile Alllevels_Human_PutDownDrinkFromLeftHand_Frame *)pFrame->m_pNextVariables)->copyOrientation = 1;
        ((volatile Alllevels_Human_PutDownDrinkFromLeftHand_Frame *)pFrame->m_pNextVariables)->useRegularDrinkAnimation = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PutDownDrinkFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partygirl_DrinkServedState;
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
f32 M02_M02_Partygirl_DrinkServedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_DrinkServedState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partygirl_DrinkServedState_run(ScriptState *pSS) {
    typedef struct {
        u8 useRandomOffer;
        REF guest;
    } ServeGuestRequest;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M02_M02_Partygirl_DrinkServedState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    state = pSS->m_pStateVariables;
resume:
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
    case 1: {
        ServeGuestRequest request = { 0, 0 };
        SF.SendCommand(state->bartender, MSG_evm02_serveguestreq, &request, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Partygirl_NotifyPartyControllerActionFinished_fc);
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
f32 M02_M02_Partygirl_WaitForDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_WaitForDrinkState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partygirl_WaitForDrinkState_run_Children;

f32 M02_M02_Partygirl_WaitForDrinkState_run(ScriptState *pSS) {
    Alllevels_Human_PlayStandAnimationByTension_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_WaitForDrinkState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_WaitForDrinkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables;
        next->duration = (s32)(ScriptImports.Engine__Gettime() + 20.0f);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partygirl_DrinkServedState;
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

f32 M02_M02_Partygirl_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_state1_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->waypoint = 0;
        pStateVariables->duration = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partygirl_state1_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partygirl_SlapButtReactionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_SlapButtReactionState;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Partygirl_SlapButtReactionState_on_evm02_slapbuttstart(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partygirl_GettingPattedState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partygirl_SlapButtReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_slapbuttstart:
        M02_M02_Partygirl_SlapButtReactionState_on_evm02_slapbuttstart(pSS, msg, pData);
        return;
    }
    M02_M02_Partygirl_PartyIdleState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
} M02_M02_Partygirl_SlapButtReactionState_run_Children;

f32 M02_M02_Partygirl_SlapButtReactionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_SlapButtReactionState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_SlapButtReactionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0x1E;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Partygirl_NotifyPartyControllerActionFinished_fc);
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

f32 M02_M02_Partygirl_GettingPattedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_GettingPattedState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partygirl_GettingPattedState_run_Children;

f32 M02_M02_Partygirl_GettingPattedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M02_M02_Partygirl_GettingPattedState_Variables *pStateVariables;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_GettingPattedState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_GettingPattedState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->gettingPatAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        pStateVariables->flag0_0 = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partygirl_GuestTalkState;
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

f32 M02_M02_Partygirl_PartyIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_PartyIdleState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partygirl_PartyIdleState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Partymember_GetUpFromFrontFast_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    LocalVarEntry header;
    M02_M02_Partymember_ChooseIdleAnimation_Frame M02_M02_Partymember_ChooseIdleAnimation;
    M02_M02_Partymember_GreetGuest_Frame M02_M02_Partymember_GreetGuest;
} M02_M02_Partygirl_PartyIdleState_run_Children;

f32 M02_M02_Partygirl_PartyIdleState_run(ScriptState *pSS) {
    enum { StopMatchingAnimation = 1 };
    LocalVarEntry *pFrame;
    volatile M02_M02_Partygirl_PartyIdleState_run_Frame *vframe;
    LocalVarEntry *child;
    const M02_M02_Partygirl_Variables *animations;
    const M02_M02_Partygirl_PartyIdleState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M02_M02_Partygirl_PartyIdleState_run_Frame *)pFrame;
    animations = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_PartyIdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_PartyIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M02_M02_Partymember_GreetGuest_Frame *)pFrame->m_pNextVariables)->guest = state->waypoint;
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Partymember_GreetGuest_fc);
        return SC_CONTINUE;
    case 2: {
        f32 earliest = ScriptImports.Engine__Gettime() + 50.0f;
        vframe->idleDeadline = earliest + ScriptImports.Engine__Random() * 30.0f;
    }
    case 3:
    case 4:
    case 7:
idle:
        if (!(vframe->idleDeadline <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5: {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animations->standIdle;
            args->playbackMode = StopMatchingAnimation;
        }
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M02_M02_Partymember_GetUpFromFront_fc);
        return SC_CONTINUE;
    case 6:
        if (ScriptImports.Engine__Gettime() < vframe->idleDeadline) {
            __ob_rt_call(pSS, pFrame, 8, &M02_M02_Partymember_ChooseIdleAnimation_fc);
            return SC_CONTINUE;
        }
        goto idle;
    case 8:
        vframe->idleClip = ((volatile M02_M02_Partymember_ChooseIdleAnimation_Frame *)pFrame->m_pNextVariables)->chosenClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = vframe->idleClip;
            args->playbackMode = StopMatchingAnimation;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 10:
        __ob_rt_call(pSS, pFrame, 11, &M02_M02_Partygirl_NotifyPartyControllerActionFinished_fc);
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

f32 M02_M02_Partygirl_SmokingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_SmokingState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    LocalVarEntry header;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
} M02_M02_Partygirl_SmokingState_run_Children;

f32 M02_M02_Partygirl_SmokingState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 movementResult;
    } MoveResult;
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runArrivalCallback : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    typedef volatile struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    enum { StopMatchingAnimation = 1 };
    const M02_M02_Partygirl_Variables *animations;
    const M02_M02_Partygirl_SmokingState_Variables *state;
    MoveResult *result;

    pFrame = __ob_rt_frame(pSS);
    animations = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    result = (MoveResult *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_SmokingState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_SmokingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        {
            MoveArguments *args = (MoveArguments *)pFrame->m_pNextVariables;
            args->waypoint = state->waypoint;
            args->followUp = NULL;
            args->runArrivalCallback = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        AnimationArguments *play = (AnimationArguments *)pFrame->m_pNextVariables;
        ((volatile MoveResult *)result)->movementResult = ((MoveResult *)play)->movementResult;
        play->clip = animations->smoking;
        ((AnimationArguments *)pFrame->m_pNextVariables)->mode = StopMatchingAnimation;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M02_M02_Partygirl_NotifyPartyControllerActionFinished_fc);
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
f32 M02_M02_Partygirl_FlirtWithHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_FlirtWithHitmanState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
    M02_M02_Partygirl_ReactToHitmanSuit_Frame M02_M02_Partygirl_ReactToHitmanSuit;
    M02_M02_Partymember_ChooseIdleAnimation_Frame M02_M02_Partymember_ChooseIdleAnimation;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
} M02_M02_Partygirl_FlirtWithHitmanState_run_Children;

f32 M02_M02_Partygirl_FlirtWithHitmanState_run(ScriptState *pSS) {
    typedef enum { SuitLiked = 0,
        SuitIgnored = 1,
        SuitPhotographer = 2 } SuitReaction;
    typedef struct {
        LocalVarEntry header;
        s32 likedSwimsuitLine2;
        s32 photographerLine1;
        s32 photographerLine2;
        s32 photographerSwimsuitLine1;
        s32 photographerSwimsuitLine2;
        s32 likedLine1;
        s32 likedLine2;
        s32 likedSwimsuitLine1;
        f32 idleDeadline;
        f32 lineRoll;
        anim idleClip;
        u8 padding[2];
        s32 moveResult;
    } WaitFrame;
    typedef char check_wait_frame[(sizeof(void *) != 4 || sizeof(WaitFrame) == 0x44) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runArrivalCallback : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    typedef volatile struct {
        LocalVarEntry header;
        sptr seconds;
    } TensionArguments;
    typedef volatile struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef struct {
        LocalVarEntry header;
        anim chosenClip;
    } ClipChoiceResult;
    enum { StopMatchingAnimation = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Partygirl_Variables *variables;
    const M02_M02_Partygirl_FlirtWithHitmanState_Variables *state;
    WaitFrame *wait;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    wait = (WaitFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_FlirtWithHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_FlirtWithHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        MoveArguments *args = (MoveArguments *)pFrame->m_pNextVariables;
        args->waypoint = state->waypoint;
        args->followUp = NULL;
        args->runArrivalCallback = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2: {
        f32 earliest;
        wait->moveResult = ((MoveArguments *)pFrame->m_pNextVariables)->result;
        earliest = ScriptImports.Engine__Gettime() + 30.0f;
        wait->idleDeadline = earliest + ScriptImports.Engine__Random() * 20.0f;
    }
    case 3:
    case 4:
    case 16:
idle:
        if (!(((volatile WaitFrame *)wait)->idleDeadline <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            if (variables->lastVisualKind != 0 &&
                ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 300.0f &&
                ScriptImports.Engine__Gettime() > variables->lastFlirtTime + 15.0f) {
                __ob_rt_call(pSS, pFrame, 6, &M02_M02_Partygirl_ReactToHitmanSuit_fc);
                return SC_CONTINUE;
            }
idleTension:
            ((TensionArguments *)pFrame->m_pNextVariables)->seconds = 0;
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 18:
        __ob_rt_call(pSS, pFrame, 19, &M02_M02_Partygirl_NotifyPartyControllerActionFinished_fc);
        return SC_CONTINUE;
    case 6:
        switch (((SuitReaction)variables->suitReaction)) {
        case SuitLiked:
            wait->lineRoll = ScriptImports.Engine__Random() * 4.0f;
            if (((volatile WaitFrame *)wait)->lineRoll < 2.0f) {
                if (((volatile WaitFrame *)wait)->lineRoll < 1.0f) {
                    ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M02/Oneliners/SweetheartLikesHM/M02_SLHM_01Sweet";
                    __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
                    return SC_CONTINUE;
                }
                ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M02/Oneliners/SweetheartLikesHM/M02_SLHM_02Sweet";
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            } else {
                if (((volatile WaitFrame *)wait)->lineRoll < 3.0f) {
                    ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M02/Oneliners/SwimsuitSweetheartLikesHM/M02_SSLHM_01SwimSweet";
                    __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaySpeechLine_fc);
                    return SC_CONTINUE;
                }
                ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M02/Oneliners/SwimsuitSweetheartLikesHM/M02_SSLHM_02SwimSweet";
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        case SuitIgnored:
            break;
        case SuitPhotographer:
            wait->lineRoll = ScriptImports.Engine__Random() * 4.0f;
            if (((volatile WaitFrame *)wait)->lineRoll < 2.0f) {
                if (((volatile WaitFrame *)wait)->lineRoll < 1.0f) {
                    ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M02/Oneliners/SweetheartLikesHMAsPhotographer/M02_SLHMAP_01Sweet";
                    __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlaySpeechLine_fc);
                    return SC_CONTINUE;
                }
                ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M02/Oneliners/SweetheartLikesHMAsPhotographer/M02_SLHMAP_02Sweet";
                __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            } else {
                if (((volatile WaitFrame *)wait)->lineRoll < 3.0f) {
                    ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M02/Oneliners/SwimsuitSweetheartLikesHMAsPhotographer/M02_SSLHMAP_01SwimSweet";
                    __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_PlaySpeechLine_fc);
                    return SC_CONTINUE;
                }
                ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M02/Oneliners/SwimsuitSweetheartLikesHMAsPhotographer/M02_SSLHMAP_02SwimSweet";
                __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        }
flirted:
        variables->lastFlirtTime = ScriptImports.Engine__Gettime();
        goto idleTension;
    case 7:
        wait->likedLine1 = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto flirted;
    case 8:
        wait->likedLine2 = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto flirted;
    case 9:
        wait->likedSwimsuitLine1 = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto flirted;
    case 10:
        wait->likedSwimsuitLine2 = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto flirted;
    case 11:
        wait->photographerLine1 = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto flirted;
    case 12:
        wait->photographerLine2 = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto flirted;
    case 13:
        wait->photographerSwimsuitLine1 = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto flirted;
    case 14:
        wait->photographerSwimsuitLine2 = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto flirted;
    case 15:
        if (ScriptImports.Engine__Gettime() < ((volatile WaitFrame *)wait)->idleDeadline) {
            __ob_rt_call(pSS, pFrame, 17, &M02_M02_Partymember_ChooseIdleAnimation_fc);
            return SC_CONTINUE;
        }
        goto idle;
    case 17:
        ((volatile WaitFrame *)wait)->idleClip = ((ClipChoiceResult *)pFrame->m_pNextVariables)->chosenClip;
        {
            AnimationArguments *args = (AnimationArguments *)pFrame->m_pNextVariables;
            args->clip = ((volatile WaitFrame *)wait)->idleClip;
            args->mode = StopMatchingAnimation;
        }
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 19:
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

f32 M02_M02_Partygirl_ActionFinishedIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_ActionFinishedIdleState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_M02_Partymember_ChooseIdleAnimation_Frame M02_M02_Partymember_ChooseIdleAnimation;
} M02_M02_Partygirl_ActionFinishedIdleState_run_Children;

f32 M02_M02_Partygirl_ActionFinishedIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_ActionFinishedIdleState_run_Frame *frame;
    const volatile M02_M02_Partygirl_ActionFinishedIdleState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Partygirl_ActionFinishedIdleState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Partygirl_ActionFinishedIdleState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_ActionFinishedIdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_ActionFinishedIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 4, &M02_M02_Partymember_ChooseIdleAnimation_fc);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4:
        next = pFrame->m_pNextVariables;
        frame->clip = (u16)((M02_M02_Partymember_ChooseIdleAnimation_Frame *)next)->chosenClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = vframe->clip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M02_M02_Partygirl_PartyIdleState_on_message_9a1(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_partydrink_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partygirl_PartyIdleState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->waypoint = payload->waypoint;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partygirl_GoToBartenderState;
    pStateVariables->duration = payload->duration;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partygirl_PartyIdleState_on_message_9a3(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_idlesit_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partygirl_PartyIdleState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->waypoint = payload->spot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partygirl_PartyIdleState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partygirl_PartyIdleState_on_message_9a4(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_idlesmoke_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partygirl_PartyIdleState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->waypoint = payload->spot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partygirl_SmokingState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partygirl_PartyIdleState_on_message_9a2(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_idlestand_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partygirl_PartyIdleState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->waypoint = payload->spot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partygirl_FlirtWithHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partygirl_PartyIdleState_on_message_9a9(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partygirl_SlapButtReactionState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partygirl_PartyIdleState_on_message_9a6(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_talk_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partygirl_PartyIdleState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->pattedPartner = payload->pattedPartner;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partygirl_GuestTalkState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partygirl_PartyIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    u16 message;
    void (*process)(ScriptState *, u16, void *);

    message = msg;
    switch (message) {
    case MSG_evm02_partydrink:
        M02_M02_Partygirl_PartyIdleState_on_message_9a1(pSS, message, pData);
        return;
    case MSG_evm02_party_idlestand:
        M02_M02_Partygirl_PartyIdleState_on_message_9a2(pSS, message, pData);
        return;
    case MSG_evm02_party_idlesit:
        M02_M02_Partygirl_PartyIdleState_on_message_9a3(pSS, message, pData);
        return;
    case MSG_evm02_party_idlesmoke:
        M02_M02_Partygirl_PartyIdleState_on_message_9a4(pSS, message, pData);
        return;
    case MSG_evm02_party_talk:
        M02_M02_Partygirl_PartyIdleState_on_message_9a6(pSS, message, pData);
        return;
    default:
        if (pSS->m_pMessageHandler != NULL) {
loop_13:
            handler = pSS->m_pMessageHandler;
            parent = handler->m_pParentCreator;
            process = handler->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (process == NULL) {
                if (parent != NULL) {
                    goto loop_13;
                }
            } else {
                process(pSS, message, pData);
            }
        }
        return;
    case MSG_evm02_party_slapgirl:
        M02_M02_Partygirl_PartyIdleState_on_message_9a9(pSS, message, pData);
    }
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partygirl_GuestTalkState_on_evm02_guesttalk_Children;

void M02_M02_Partygirl_GuestTalkState_on_evm02_guesttalk(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_guesttalk_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 dialogueIndex;
    M02_M02_Partygirl_GuestTalkState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(M02_M02_Partygirl_GuestTalkState_on_evm02_guesttalk_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    dialogueIndex = payload->dialogueIndex;
    pStateVariables->dialogueIndex = dialogueIndex;
    pStateVariables->partner = payload->partner;
    if (dialogueIndex == 0) {
        __ob_rt_call(pSS, stateFrame, 3, &M02_M02_Partygirl_NotifyPartyControllerActionFinished_fc);
    } else {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partygirl_TalkToPartnerState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M02_M02_Partygirl_GuestTalkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_guesttalk:
        M02_M02_Partygirl_GuestTalkState_on_evm02_guesttalk(pSS, msg, pData);
        return;
    }
    M02_M02_Partygirl_PartyIdleState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M02_M02_Partygirl_GuestTalkState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partygirl_ConversationIdleState;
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

f32 M02_M02_Partygirl_TalkToPartnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_TalkToPartnerState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M02_M02_Partymember_ChooseTalkAnimation_Frame M02_M02_Partymember_ChooseTalkAnimation;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partygirl_TalkToPartnerState_run_Children;

f32 M02_M02_Partygirl_TalkToPartnerState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turned;
        u8 pad15;
        volatile anim gestureClip;
    } PartyGirlState13Frame;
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
        s32 mode;
        anim clip;
    } AnimArguments;
    enum { CallFrameSize = sizeof(M02_M02_Partygirl_TalkToPartnerState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Partygirl_TalkToPartnerState_Variables *state = pSS->m_pStateVariables;
    PartyGirlState13Frame *frame = (PartyGirlState13Frame *)pFrame;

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
        REF partner = state->partner;
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = partner;
        turn->turnFlags |= 1;
        ((TurnArguments *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->turned.b0 = ((const TurnArguments *)pFrame->m_pNextVariables)->finished.b0;
        __ob_rt_call(pSS, pFrame, 4, &M02_M02_Partymember_ChooseTalkAnimation_fc);
        return SC_CONTINUE;
    case 4: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        frame->gestureClip = ((M02_M02_Partymember_ChooseTalkAnimation_Frame *)animArgs)->chosenClip;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)animArgs;
            vargs->clip = frame->gestureClip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        switch (state->dialogueIndex) {
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartSwimWithVIP1/M02_SSWVIP1_02SweetSwim");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartSwimWithVIP2/M02_SSWVIP2_02SweetSwim");
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartSwimWithVIP3/M02_SSWVIP3_02SweetSwim");
            break;
        case 4:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartSwimWithVIP4/M02_SSWVIP4_02SweetSwim");
            break;
        case 5:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartSwimWithVIP5/M02_SSWVIP5_02SweetSwim");
            break;
        case 6:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartWithVIP1/M02_SWVIP1_02Sweet");
            break;
        case 7:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartWithVIP2/M02_SWVIP2_02Sweet");
            break;
        case 8:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartWithVIP3/M02_SWVIP3_02Sweet");
            break;
        case 9:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartWithVIP4/M02_SWVIP4_02Sweet");
            break;
        case 10:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/SweetheartWithVIP5/M02_SWVIP5_02Sweet");
            break;
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partygirl_ConversationIdleState;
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

f32 M02_M02_Partygirl_ConversationIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partygirl_ConversationIdleState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_M02_Partymember_ChooseIdleAnimation_Frame M02_M02_Partymember_ChooseIdleAnimation;
} M02_M02_Partygirl_ConversationIdleState_run_Children;

f32 M02_M02_Partygirl_ConversationIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partygirl_ConversationIdleState_run_Frame *frame;
    const volatile M02_M02_Partygirl_ConversationIdleState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Partygirl_ConversationIdleState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Partygirl_ConversationIdleState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partygirl_ConversationIdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partygirl_ConversationIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 4, &M02_M02_Partymember_ChooseIdleAnimation_fc);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4:
        next = pFrame->m_pNextVariables;
        frame->clip = (u16)((M02_M02_Partymember_ChooseIdleAnimation_Frame *)next)->chosenClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = vframe->clip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M02_M02_Partygirl_NotifyPartyControllerActionFinished(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 result;
    s32 resume;
    u32 self;
    M02_M02_Partygirl_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        self = pSS->m_rThis;
        messageData = self;
        SF.SendCommand(pScriptVariables->partyController, MSG_evm02_actionfinished, &messageData, self);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partygirl_ActionFinishedIdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M02_M02_Partygirl_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Partygirl_root_enter_fc);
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

void M02_M02_Partygirl_StaticImports(ScriptState *pSS) {
}

void M02_M02_Partygirl_Initialize(void) {
}

void M02_M02_Partygirl_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Partygirl_UnpackStaticResources(ScriptState *pSS) {
}
