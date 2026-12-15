#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M08_M08_POKERPLAYER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 pokerFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 flag290_1 : 1; \
            u8 flag290_2 : 1; \
            u8 flag290_3 : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF cardItem; \
    REF unknown298; \
    anim playCardAnim; \
    u16 cardsLoseAnim; \
    anim cardsGetCardAnim; \
    u8 unknown2A2[2]; \
    REF partner2;

typedef struct {
    M08_M08_POKERPLAYER_VARIABLES
} M08_M08_Pokerplayer_Variables;
typedef char check_m08_m08_pokerplayer_variables[(sizeof(void *) != 4 || sizeof(M08_M08_Pokerplayer_Variables) == 0x2a8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 attachResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 attachResultFlagsPad[3];
    s32 metakeyframenr;
} M08_M08_Pokerplayer_PlayGetCardAnimation_Frame;
typedef char check_m08_m08_pokerplayer_playgetcardanimation_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Pokerplayer_PlayGetCardAnimation_Frame) == 0x1c) ? 1 : -1];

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
    s32 randChoice;
    s32 turnCount;
    f32 waitDeadline;
    REF partnerSS;
} M08_M08_Pokerplayer_PlaySeatedAnimation_Frame;
typedef char check_m08_m08_pokerplayer_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Pokerplayer_PlaySeatedAnimation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minVal;
    s32 maxVal;
    s32 randomValue;
} M08_M08_Pokerplayer_RandomIntInRange_Frame;
typedef char check_m08_m08_pokerplayer_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Pokerplayer_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 line;
} M08_M08_Pokerplayer_SayPokerChatLine_Frame;
typedef char check_m08_m08_pokerplayer_saypokerchatline_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Pokerplayer_SayPokerChatLine_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
} M08_M08_Pokerplayer_HasActorFlagBit20_Frame;
typedef char check_m08_m08_pokerplayer_hasactorflagbit20_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Pokerplayer_HasActorFlagBit20_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern u32 M08_M08_Pokerplayer_savedChatLineIndex;

const FUNCTIONCONTROLLER M08_M08_Pokerplayer_HasActorFlagBit20_fc;
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_SayPokerChatLine_fc;
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_root_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_PlayCardsLoseAnimation_fc;
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_PlayGetCardAnimation_fc;
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_root_run_fc;
const STATECONTROLLER M08_M08_Pokerplayer_root;
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_PlaySeatedAnimation_fc;
f32 M08_M08_Pokerplayer_HasActorFlagBit20(ScriptState *pSS);
f32 M08_M08_Pokerplayer_SayPokerChatLine(ScriptState *pSS);
f32 M08_M08_Pokerplayer_root_enter(ScriptState *pSS);
void M08_M08_Pokerplayer_Imports(ScriptState *pSS);
f32 M08_M08_Pokerplayer_RandomIntInRange(ScriptState *pSS);
f32 M08_M08_Pokerplayer_PlayCardsLoseAnimation(ScriptState *pSS);
f32 M08_M08_Pokerplayer_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M08_M08_Pokerplayer_PlayGetCardAnimation(ScriptState *pSS);
f32 M08_M08_Pokerplayer_root_run(ScriptState *pSS);
void M08_M08_Pokerplayer_StaticImports(ScriptState *pSS);
void M08_M08_Pokerplayer_Initialize(void);
f32 M08_M08_Pokerplayer_PlaySeatedAnimation(ScriptState *pSS);
void M08_M08_Pokerplayer_UnpackResources(ScriptState *pSS);
void M08_M08_Pokerplayer_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_M08_Pokerplayer_functions[] = {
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
    &M08_M08_Pokerplayer_PlaySeatedAnimation_fc,
    &M08_M08_Pokerplayer_DisableUpperBodyHoldAnimations_fc,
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
    &M08_M08_Pokerplayer_SayPokerChatLine_fc,
    &M08_M08_Pokerplayer_PlayCardsLoseAnimation_fc,
};
static const STATECONTROLLER *const M08_M08_Pokerplayer_virtual_states[] = {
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
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_HasActorFlagBit20_fc = { M08_M08_Pokerplayer_HasActorFlagBit20, sizeof(M08_M08_Pokerplayer_HasActorFlagBit20_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_SayPokerChatLine_fc = { M08_M08_Pokerplayer_SayPokerChatLine, sizeof(M08_M08_Pokerplayer_SayPokerChatLine_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_root_enter_fc = { M08_M08_Pokerplayer_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_RandomIntInRange_fc = { M08_M08_Pokerplayer_RandomIntInRange, sizeof(M08_M08_Pokerplayer_RandomIntInRange_Frame), SC_LOCALS_SIZE(M08_M08_Pokerplayer_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_PlayCardsLoseAnimation_fc = { M08_M08_Pokerplayer_PlayCardsLoseAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_DisableUpperBodyHoldAnimations_fc = { M08_M08_Pokerplayer_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_PlayGetCardAnimation_fc = { M08_M08_Pokerplayer_PlayGetCardAnimation, sizeof(M08_M08_Pokerplayer_PlayGetCardAnimation_Frame), SC_LOCALS_SIZE(M08_M08_Pokerplayer_PlayGetCardAnimation_Frame, attachResultFlags), 0 };
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_root_run_fc = { M08_M08_Pokerplayer_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Pokerplayer_PlaySeatedAnimation_fc = { M08_M08_Pokerplayer_PlaySeatedAnimation, sizeof(M08_M08_Pokerplayer_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M08_M08_Pokerplayer_PlaySeatedAnimation_Frame, frameFlags), 0 };
const STATECONTROLLER M08_M08_Pokerplayer_root = { &M08_M08_Pokerplayer_root_run_fc, &M08_M08_Pokerplayer_root_enter_fc, 0, 0, M08_M08_Pokerplayer_functions, 1, 5, &Alllevels_Civilian_root, 0 };
static const SCRIPTIMPORT M08_M08_Pokerplayer_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
extern u32 M08_M08_Pokerplayer_savedChatLineIndex;
static const SAVEGAMESTATICS M08_M08_Pokerplayer_statics[] = { { SGST_RAW, sizeof(M08_M08_Pokerplayer_savedChatLineIndex), &M08_M08_Pokerplayer_savedChatLineIndex }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_M08_Pokerplayer = {
    "M08_M08_Pokerplayer",
    sizeof(M08_M08_Pokerplayer_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M08_M08_Pokerplayer_root,
    &__ob_script_Alllevels_Civilian,
    M08_M08_Pokerplayer_virtual_states,
    0,
    M08_M08_Pokerplayer_Initialize,
    M08_M08_Pokerplayer_statics,
    M08_M08_Pokerplayer_Imports,
    M08_M08_Pokerplayer_StaticImports,
    M08_M08_Pokerplayer_UnpackResources,
    M08_M08_Pokerplayer_UnpackStaticResources,
    M08_M08_Pokerplayer_properties
};

f32 M08_M08_Pokerplayer_HasActorFlagBit20(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_M08_Pokerplayer_HasActorFlagBit20_Frame *frame;
    M08_M08_Pokerplayer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_M08_Pokerplayer_HasActorFlagBit20_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ((u32)pScriptVariables->actorFlags >> 0x14) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Pokerplayer_SayPokerChatLine(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const volatile M08_M08_Pokerplayer_SayPokerChatLine_Frame *chat = (const volatile M08_M08_Pokerplayer_SayPokerChatLine_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch (chat->line) {
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Dialogue/PokerChat1/M08_PC1_01CivGuestA");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Dialogue/PokerChat1/M08_PC1_02CivGuestB");
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Dialogue/PokerChat1/M08_PC1_03CivGuestA");
            break;
        case 4:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Dialogue/PokerChat1/M08_PC1_04CivGuestB");
            break;
        default:
            M08_M08_Pokerplayer_savedChatLineIndex = 0;
            break;
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Pokerplayer_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 flagWord;
    M08_M08_Pokerplayer_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        flagWord = (*(ScriptFlagWord *)&pScriptVariables->pokerFlags).word;
        (*(ScriptFlagWord *)&pScriptVariables->pokerFlags).word = (flagWord & ~1) | ((flagWord >> 3) & 1);
        pScriptVariables->cardsGetCardAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cards_GetCard");
        pScriptVariables->playCardAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cards_Bet");
        pScriptVariables->cardsLoseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cards_Lose");
        (*(ScriptFlagWord *)&pScriptVariables->pokerFlags).bits.b2 = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_M08_Pokerplayer_Imports(ScriptState *pSS) {
    u8 importedValue;
    M08_M08_Pokerplayer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->unknown298, sizeof(pScriptVariables->unknown298));
    SF.Input(&pScriptVariables->cardItem, sizeof(pScriptVariables->cardItem));
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag290_3 = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag290_1 = importedValue;
}

f32 M08_M08_Pokerplayer_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_M08_Pokerplayer_RandomIntInRange_Frame *frame;
    const volatile M08_M08_Pokerplayer_RandomIntInRange_Frame *vframe;
    s32 minVal2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_M08_Pokerplayer_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M08_M08_Pokerplayer_RandomIntInRange_Frame *)pFrame;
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

f32 M08_M08_Pokerplayer_PlayCardsLoseAnimation(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_M08_Pokerplayer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            next = pFrame->m_pNextVariables;
            {
                volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
                playback->clip = pScriptVariables->cardsLoseAnim;
                playback->mode = ANIMCON_StopMatching;
                playback->from = 0.0f;
                playback->to = 15.0f;
                playback->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->cardsLoseAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 16.0f;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_M08_Pokerplayer_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_M08_Pokerplayer_Variables *pScriptVariables;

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
        pScriptVariables->flag290_2 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DisableUpperBodyHoldAnimations_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M08_M08_Pokerplayer_PlayGetCardAnimation_Children;

f32 M08_M08_Pokerplayer_PlayGetCardAnimation(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    Alllevels_Human_AttachItemToRightHand_Frame *next3;
    LocalVarEntry *pFrame;
    M08_M08_Pokerplayer_PlayGetCardAnimation_Frame *frame;
    const volatile M08_M08_Pokerplayer_PlayGetCardAnimation_Frame *vframe;
    LocalVarEntry *child;
    M08_M08_Pokerplayer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_M08_Pokerplayer_PlayGetCardAnimation_Frame *)pFrame;
    vframe = (const volatile M08_M08_Pokerplayer_PlayGetCardAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_M08_Pokerplayer_PlayGetCardAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Pokerplayer_PlayGetCardAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            break;
        }
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->cardsGetCardAnim, eMeta_PICKUP);
        if (vframe->metakeyframenr == -1) {
            next2 = pFrame->m_pNextVariables;
            {
                volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
                playback->clip = pScriptVariables->cardsGetCardAnim;
                playback->mode = ANIMCON_StopMatching;
                playback->from = 0.0f;
                playback->to = (f32)vframe->metakeyframenr;
                playback->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
        next3 = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        next3->actor = pSS->m_rThis;
        next3->item = pScriptVariables->cardItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        frame->attachResultFlags = (frame->attachResultFlags & ~1) | (((Alllevels_Human_AttachItemToRightHand_Frame *)next)->frameFlags & 1);
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next;
            vargs->clip = pScriptVariables->cardsGetCardAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = (f32)(vframe->metakeyframenr + 1);
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_M08_Pokerplayer_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_M08_Pokerplayer_root_enter_fc);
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

void M08_M08_Pokerplayer_StaticImports(ScriptState *pSS) {
}

void M08_M08_Pokerplayer_Initialize(void) {
    M08_M08_Pokerplayer_savedChatLineIndex = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_SaveInterruptedState_Frame Alllevels_Human_SaveInterruptedState;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry header;
    M08_M08_Pokerplayer_PlayGetCardAnimation_Frame M08_M08_Pokerplayer_PlayGetCardAnimation;
    M08_M08_Pokerplayer_RandomIntInRange_Frame M08_M08_Pokerplayer_RandomIntInRange;
    M08_M08_Pokerplayer_SayPokerChatLine_Frame M08_M08_Pokerplayer_SayPokerChatLine;
    M08_M08_Pokerplayer_HasActorFlagBit20_Frame M08_M08_Pokerplayer_HasActorFlagBit20;
    ScriptStateTransitionFrame stateChange;
} M08_M08_Pokerplayer_PlaySeatedAnimation_Children;

f32 M08_M08_Pokerplayer_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PokerPlayerVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_M08_Pokerplayer_Variables, seatedClip)];
        anim sitIdleAnim;
        u8 pad_226[SC_MEMBER_OFFSET(M08_M08_Pokerplayer_Variables, pokerFlags) - SC_MEMBER_OFFSET(M08_M08_Pokerplayer_Variables, savedClip)];
        ScriptFlagWord pokerFlags;
        u8 pad_294[SC_MEMBER_OFFSET(M08_M08_Pokerplayer_Variables, playCardAnim) - SC_MEMBER_OFFSET(M08_M08_Pokerplayer_Variables, cardItem)];
        anim playCardAnim;
        u8 pad_29E[SC_MEMBER_OFFSET(M08_M08_Pokerplayer_Variables, partner2) - SC_MEMBER_OFFSET(M08_M08_Pokerplayer_Variables, cardsLoseAnim)];
        REF partner;
    };
    struct PokerPlayerFrame {
        LocalVarEntry header;
        u8 readyBits;
        u8 pad_15[3];
        s32 randChoice;
        s32 turnCount;
        f32 waitDeadline;
        REF partnerSS;
    };
    struct ReadyResultArgs {
        LocalVarEntry header;
        u8 isReady;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 loopCount;
        anim clip;
    };
    struct SetMoodAnimArgs {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    };
    struct FocusArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct SayLineArgs {
        LocalVarEntry header;
        u32 lineIndex;
    };
    struct RandomRangeArgs {
        LocalVarEntry header;
        s32 result;
        s32 minVal;
        s32 maxVal;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct PokerPlayerVars) == 0x2A8 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct PokerPlayerFrame) == 0x28 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PokerPlayerVars *vars = (struct PokerPlayerVars *)pSS->m_pScriptVariables;
    struct PokerPlayerFrame *frame = (struct PokerPlayerFrame *)pFrame;
    volatile struct PokerPlayerFrame *vframe = (volatile struct PokerPlayerFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_M08_Pokerplayer_PlaySeatedAnimation_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Pokerplayer_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->partnerSS = SF.FindScriptStateByRef(vars->partner, "m08.m08_pokerplayer");
        vframe->waitDeadline = ScriptImports.Engine__Gettime() + 50.0f;
        return __ob_rt_alien_call(pSS, vframe->partnerSS, pFrame, 2, &M08_M08_Pokerplayer_HasActorFlagBit20_fc);
    case 2:
        ((FlagBits8 *)&frame->readyBits)->b0 = ((FlagBits8 *)&((struct ReadyResultArgs *)pFrame->m_pNextVariables)->isReady)->b0;
        ((volatile FlagBits8 *)&frame->readyBits)->b2 = ((volatile FlagBits8 *)&frame->readyBits)->b0;
    case 3:
    case 4:
    case 8:
        if (!((volatile FlagBits8 *)&frame->readyBits)->b2 && !(vframe->waitDeadline <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5: {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->sitIdleAnim;
            animArgs->loopCount = 1;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        }
    case 9:
        if (((volatile FlagBits8 *)&frame->readyBits)->b2) {
            __ob_rt_call(pSS, pFrame, 10, &M08_M08_Pokerplayer_PlayGetCardAnimation_fc);
            return SC_CONTINUE;
        }
        break;
    case 6:
        return __ob_rt_alien_call(pSS, vframe->partnerSS, pFrame, 7, &M08_M08_Pokerplayer_HasActorFlagBit20_fc);
    case 7:
        ((FlagBits8 *)&frame->readyBits)->b1 = ((Alllevels_Human_SaveInterruptedState_Frame *)pFrame->m_pNextVariables)->interruptedState;
        ((volatile FlagBits8 *)&frame->readyBits)->b2 = ((volatile FlagBits8 *)&frame->readyBits)->b1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    case 10:
        vframe->turnCount = 0;
        vars->pokerFlags.bits.b2 = 0;
        if (vars->pokerFlags.bits.b0) {
            vars->pokerFlags.bits.b3 = 1;
        }
    case 11:
    case 12:
    case 25:
        if (!vars->pokerFlags.bits.b2) {
            if (__ob_rt_check_timeout(pSS, 13)) {
                return 0.0f;
            }
        case 13: {
            volatile struct SetMoodAnimArgs *animArgs = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->sitIdleAnim;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        }
    case 26:
        __ob_rt_call(pSS, pFrame, 27, &M08_M08_Pokerplayer_PlayCardsLoseAnimation_fc);
        return SC_CONTINUE;
    case 14:
    case 15:
        if (!vars->pokerFlags.bits.b3 && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 15;
            return SC_YIELD;
        }
        vars->pokerFlags.bits.b3 = 0;
        ((struct FocusArgs *)pFrame->m_pNextVariables)->target = vars->partner;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 16:
        ((struct SayLineArgs *)pFrame->m_pNextVariables)->lineIndex = M08_M08_Pokerplayer_savedChatLineIndex;
        __ob_rt_call(pSS, pFrame, 17, &M08_M08_Pokerplayer_SayPokerChatLine_fc);
        return SC_CONTINUE;
    case 17:
        pFrame->m_lFunctionIndex = 18;
        return 3.0f;
    case 18:
        ((volatile struct FocusArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 19: {
        volatile struct RandomRangeArgs *rng = (volatile struct RandomRangeArgs *)pFrame->m_pNextVariables;
        rng->minVal = 0;
        rng->maxVal = 3;
        __ob_rt_call(pSS, pFrame, 20, &M08_M08_Pokerplayer_RandomIntInRange_fc);
        return SC_CONTINUE;
    }
    case 20:
        vframe->randChoice = ((volatile struct RandomRangeArgs *)pFrame->m_pNextVariables)->result;
        if (vframe->randChoice == 0) {
            __ob_rt_call(pSS, pFrame, 21, &M08_M08_Pokerplayer_PlayCardsLoseAnimation_fc);
            return SC_CONTINUE;
        }
        pFrame->m_lFunctionIndex = 23;
        return 1.0f;
    case 21:
        __ob_rt_call(pSS, pFrame, 22, &M08_M08_Pokerplayer_PlayGetCardAnimation_fc);
        return SC_CONTINUE;
    case 22:
    case 24: {
        ScriptState *partnerState;
        M08_M08_Pokerplayer_savedChatLineIndex += 1;
        partnerState = SF.GetAlienScriptState(vframe->partnerSS);
        if (partnerState == NULL) {
            return SC_TERMINATE;
        }
        ((struct PokerPlayerVars *)partnerState->m_pScriptVariables)->pokerFlags.bits.b3 = 1;
        vframe->turnCount++;
        if (vframe->turnCount >= 8) {
            vframe->turnCount = 0;
            vars->pokerFlags.bits.b2 = 1;
        }
        __ob_rt_call(pSS, pFrame, 25, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    }
    case 23: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->playCardAnim;
        animArgs->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 24, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 27:
        ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 28, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 28:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_M08_Pokerplayer_UnpackResources(ScriptState *pSS) {
}

void M08_M08_Pokerplayer_UnpackStaticResources(ScriptState *pSS) {
}
