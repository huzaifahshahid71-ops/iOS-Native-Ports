#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M03_M03_CHOREOGRAPHER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 choreographerFlags; \
        struct { \
            u8 assistantDialogStarted : 1; \
            u8 hitmanInSight : 1; \
            u8 flag290_2 : 1; \
            u8 lookForLastActor : 1; \
            u8 shootingLegal : 1; \
            u8 flag290_5 : 1; \
            u8 : 2; \
            s8 dialogLineIndex; \
            s8 maxLines; \
            s8 moveEnabled; \
        }; \
    }; \
    REF assistant; \
    REF importedRef298; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state5NextState; \
    s32 moveTarget; \
    REF target3; \
    REF stageController; \
    REF importedRef2AC; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    comeToStageWaypoint; \
    anim pointAnim; \
    anim shoot; \
    anim sitListen; \
    anim sitTalk; \
    anim talkClip1; \
    anim talkClip2; \
    anim talkClip3; \
    u8 unknown2C2[2];

typedef struct {
    M03_M03_CHOREOGRAPHER_VARIABLES
} M03_M03_Choreographer_Variables;
typedef char check_m03_m03_choreographer_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_Variables) == 0x2c4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M03_M03_Choreographer_AdjustFinalPerceptionLevel_Frame;
typedef char check_m03_m03_choreographer_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 dialogId;
    u8 unknown15[3];
    s8 waitTicks;
    u8 unknown19[3];
    s32 line1BResult;
    s32 line2AResult;
    s32 line2BResult;
    s32 line3AResult;
    s32 line3BResult;
    s32 line1AResult;
    f32 clipRoll;
    anim chosenClip;
    u8 unknown3A[2];
} M03_M03_Choreographer_HoldDialogueWithAssistant_Frame;
typedef char check_m03_m03_choreographer_holddialoguewithassistant_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_HoldDialogueWithAssistant_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWalkResult;
    s32 secondWalkResult;
    s32 thirdWalkResult;
    s32 fourthWalkResult;
    s32 fifthWalkResult;
} M03_M03_Choreographer_MoveToTargetIfEnabled_Frame;
typedef char check_m03_m03_choreographer_movetotargetifenabled_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_MoveToTargetIfEnabled_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M03_M03_Choreographer_PlaySeatedAnimation_Frame;
typedef char check_m03_m03_choreographer_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_PlaySeatedAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 requestNumber;
    u8 unknown15[3];
    f32 roll;
} M03_M03_Choreographer_SayAskActors_Frame;
typedef char check_m03_m03_choreographer_sayaskactors_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_SayAskActors_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M03_M03_Choreographer_SayCallFive_Frame;
typedef char check_m03_m03_choreographer_saycallfive_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_SayCallFive_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M03_M03_Choreographer_SaySilenceToHitman_Frame;
typedef char check_m03_m03_choreographer_saysilencetohitman_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_SaySilenceToHitman_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M03_M03_Choreographer_SayWantsQuiet_Frame;
typedef char check_m03_m03_choreographer_saywantsquiet_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_SayWantsQuiet_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M03_M03_Choreographer_ComeToStageState_run_Frame;
typedef char check_m03_m03_choreographer_cometostagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_ComeToStageState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad[3];
    s32 walkResult;
} M03_M03_Choreographer_SitDownState_run_Frame;
typedef char check_m03_m03_choreographer_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_SitDownState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 counter;
    u8 unknown16[2];
} M03_M03_Choreographer_TurnAndWaitState_run_Frame;
typedef char check_m03_m03_choreographer_turnandwaitstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_TurnAndWaitState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 line1Result;
    s32 line3Result;
    s32 line5Result;
    s32 moveResult;
} M03_M03_Choreographer_FreakoutDialogState_run_Frame;
typedef char check_m03_m03_choreographer_freakoutdialogstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_FreakoutDialogState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitResult;
    u8 unknown15[3];
    s32 walkResult;
} M03_M03_Choreographer_RehearsalState_run_Frame;
typedef char check_m03_m03_choreographer_rehearsalstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_RehearsalState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 waitCount;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Choreographer_WaitForLastActorState_run_Frame;
typedef char check_m03_m03_choreographer_waitforlastactorstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographer_WaitForLastActorState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M03_M03_Choreographer_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_HoldDialogueWithAssistant_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_ComeToStageState_run_fc;
const STATECONTROLLER M03_M03_Choreographer_ComeToStageState;
const STATECONTROLLER M03_M03_Choreographer_state2;
const FUNCTIONCONTROLLER M03_M03_Choreographer_SitDownState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_SitDownState_run_fc;
const STATECONTROLLER M03_M03_Choreographer_SitDownState;
const FUNCTIONCONTROLLER M03_M03_Choreographer_LeaveStageState_run_fc;
const STATECONTROLLER M03_M03_Choreographer_LeaveStageState;
const FUNCTIONCONTROLLER M03_M03_Choreographer_SayAskActors_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_SayCallFive_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_SaySilenceToHitman_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_SayWantsQuiet_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_OnStandUp_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_TurnAndWaitState_run_fc;
const STATECONTROLLER M03_M03_Choreographer_TurnAndWaitState;
const FUNCTIONCONTROLLER M03_M03_Choreographer_FreakoutDialogState_run_fc;
const STATECONTROLLER M03_M03_Choreographer_FreakoutDialogState;
const FUNCTIONCONTROLLER M03_M03_Choreographer_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_ReactAndHideState_run_fc;
const STATECONTROLLER M03_M03_Choreographer_ReactAndHideState;
const FUNCTIONCONTROLLER M03_M03_Choreographer_root_run_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_RehearsalState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_RehearsalState_run_fc;
const STATECONTROLLER M03_M03_Choreographer_RehearsalState;
const FUNCTIONCONTROLLER M03_M03_Choreographer_MoveToTargetIfEnabled_fc;
const STATECONTROLLER M03_M03_Choreographer_root;
const FUNCTIONCONTROLLER M03_M03_Choreographer_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographer_WaitForLastActorState_run_fc;
const STATECONTROLLER M03_M03_Choreographer_WaitForLastActorState;
f32 M03_M03_Choreographer_root_enter(ScriptState *pSS);
f32 M03_M03_Choreographer_HoldDialogueWithAssistant(ScriptState *pSS);
f32 M03_M03_Choreographer_ComeToStageState_run(ScriptState *pSS);
void M03_M03_Choreographer_Imports(ScriptState *pSS);
f32 M03_M03_Choreographer_SitDownState_enter(ScriptState *pSS);
f32 M03_M03_Choreographer_SitDownState_run(ScriptState *pSS);
f32 M03_M03_Choreographer_LeaveStageState_run(ScriptState *pSS);
void M03_M03_Choreographer_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_choreographerareyouinneutralstate(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_choreographerasksactors(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_choreographercallsfive(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_choreographerwantsquiet(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_dialogchoreactor(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_dialogchoreassis(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_legalforhmtoshootnow(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Choreographer_SayAskActors(ScriptState *pSS);
f32 M03_M03_Choreographer_SayCallFive(ScriptState *pSS);
f32 M03_M03_Choreographer_SaySilenceToHitman(ScriptState *pSS);
f32 M03_M03_Choreographer_SayWantsQuiet(ScriptState *pSS);
f32 M03_M03_Choreographer_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M03_M03_Choreographer_OnStandUp(ScriptState *pSS);
void M03_M03_Choreographer_TurnAndWaitState_on_evm03_dialogchoreactor(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_TurnAndWaitState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Choreographer_TurnAndWaitState_run(ScriptState *pSS);
f32 M03_M03_Choreographer_FreakoutDialogState_run(ScriptState *pSS);
f32 M03_M03_Choreographer_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M03_M03_Choreographer_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Choreographer_ReactAndHideState_run(ScriptState *pSS);
f32 M03_M03_Choreographer_root_run(ScriptState *pSS);
f32 M03_M03_Choreographer_RehearsalState_enter(ScriptState *pSS);
f32 M03_M03_Choreographer_RehearsalState_run(ScriptState *pSS);
f32 M03_M03_Choreographer_MoveToTargetIfEnabled(ScriptState *pSS);
void M03_M03_Choreographer_StaticImports(ScriptState *pSS);
void M03_M03_Choreographer_Initialize(void);
f32 M03_M03_Choreographer_PlaySeatedAnimation(ScriptState *pSS);
void M03_M03_Choreographer_WaitForLastActorState_on_evm03_lookforlastactor(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographer_WaitForLastActorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Choreographer_WaitForLastActorState_run(ScriptState *pSS);
void M03_M03_Choreographer_UnpackResources(ScriptState *pSS);
void M03_M03_Choreographer_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Choreographer_functions[] = {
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
    &M03_M03_Choreographer_AdjustFinalPerceptionLevel_fc,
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
    &M03_M03_Choreographer_PlaySeatedAnimation_fc,
    &M03_M03_Choreographer_DisableUpperBodyHoldAnimations_fc,
    &M03_M03_Choreographer_OnStandUp_fc,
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
    &M03_M03_Choreographer_SaySilenceToHitman_fc,
    &M03_M03_Choreographer_SayCallFive_fc,
    &M03_M03_Choreographer_HoldDialogueWithAssistant_fc,
};
static const STATECONTROLLER *const M03_M03_Choreographer_virtual_states[] = {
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
    &M03_M03_Choreographer_RehearsalState,
    &M03_M03_Choreographer_WaitForLastActorState,
    &M03_M03_Choreographer_TurnAndWaitState,
};
const FUNCTIONCONTROLLER M03_M03_Choreographer_root_enter_fc = { M03_M03_Choreographer_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_HoldDialogueWithAssistant_fc = { M03_M03_Choreographer_HoldDialogueWithAssistant, sizeof(M03_M03_Choreographer_HoldDialogueWithAssistant_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_HoldDialogueWithAssistant_Frame, waitTicks), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_ComeToStageState_run_fc = { M03_M03_Choreographer_ComeToStageState_run, sizeof(M03_M03_Choreographer_ComeToStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_ComeToStageState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_SitDownState_enter_fc = { M03_M03_Choreographer_SitDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_SitDownState_run_fc = { M03_M03_Choreographer_SitDownState_run, sizeof(M03_M03_Choreographer_SitDownState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_SitDownState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_LeaveStageState_run_fc = { M03_M03_Choreographer_LeaveStageState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_SayAskActors_fc = { M03_M03_Choreographer_SayAskActors, sizeof(M03_M03_Choreographer_SayAskActors_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_SayAskActors_Frame, roll), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_SayCallFive_fc = { M03_M03_Choreographer_SayCallFive, sizeof(M03_M03_Choreographer_SayCallFive_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_SayCallFive_Frame, roll), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_SaySilenceToHitman_fc = { M03_M03_Choreographer_SaySilenceToHitman, sizeof(M03_M03_Choreographer_SaySilenceToHitman_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_SaySilenceToHitman_Frame, roll), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_SayWantsQuiet_fc = { M03_M03_Choreographer_SayWantsQuiet, sizeof(M03_M03_Choreographer_SayWantsQuiet_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_SayWantsQuiet_Frame, roll), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_DisableUpperBodyHoldAnimations_fc = { M03_M03_Choreographer_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_OnStandUp_fc = { M03_M03_Choreographer_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_TurnAndWaitState_run_fc = { M03_M03_Choreographer_TurnAndWaitState_run, sizeof(M03_M03_Choreographer_TurnAndWaitState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_TurnAndWaitState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_FreakoutDialogState_run_fc = { M03_M03_Choreographer_FreakoutDialogState_run, sizeof(M03_M03_Choreographer_FreakoutDialogState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_FreakoutDialogState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_AdjustFinalPerceptionLevel_fc = { M03_M03_Choreographer_AdjustFinalPerceptionLevel, sizeof(M03_M03_Choreographer_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_ReactAndHideState_run_fc = { M03_M03_Choreographer_ReactAndHideState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_root_run_fc = { M03_M03_Choreographer_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_RehearsalState_enter_fc = { M03_M03_Choreographer_RehearsalState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_RehearsalState_run_fc = { M03_M03_Choreographer_RehearsalState_run, sizeof(M03_M03_Choreographer_RehearsalState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_RehearsalState_run_Frame, sitResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_MoveToTargetIfEnabled_fc = { M03_M03_Choreographer_MoveToTargetIfEnabled, sizeof(M03_M03_Choreographer_MoveToTargetIfEnabled_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_MoveToTargetIfEnabled_Frame, firstWalkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_PlaySeatedAnimation_fc = { M03_M03_Choreographer_PlaySeatedAnimation, sizeof(M03_M03_Choreographer_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_PlaySeatedAnimation_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographer_WaitForLastActorState_run_fc = { M03_M03_Choreographer_WaitForLastActorState_run, sizeof(M03_M03_Choreographer_WaitForLastActorState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographer_WaitForLastActorState_run_Frame, unknown17), 0 };
const STATECONTROLLER M03_M03_Choreographer_root = { &M03_M03_Choreographer_root_run_fc, &M03_M03_Choreographer_root_enter_fc, 0, 0, M03_M03_Choreographer_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Choreographer_ComeToStageState = { &M03_M03_Choreographer_ComeToStageState_run_fc, 0, 0, 0, M03_M03_Choreographer_functions, 2, 5, &M03_M03_Choreographer_root, 0 };
const STATECONTROLLER M03_M03_Choreographer_state2 = { &SuspendState_run_fc, 0, 0, 0, M03_M03_Choreographer_functions, 2, 5, &M03_M03_Choreographer_root, 0 };
const STATECONTROLLER M03_M03_Choreographer_SitDownState = { &M03_M03_Choreographer_SitDownState_run_fc, &M03_M03_Choreographer_SitDownState_enter_fc, 0, 0, M03_M03_Choreographer_functions, 3, 5, &M03_M03_Choreographer_state2, 0 };
const STATECONTROLLER M03_M03_Choreographer_LeaveStageState = { &M03_M03_Choreographer_LeaveStageState_run_fc, 0, 0, 0, M03_M03_Choreographer_functions, 2, 5, &M03_M03_Choreographer_root, 0 };
const STATECONTROLLER M03_M03_Choreographer_TurnAndWaitState = { &M03_M03_Choreographer_TurnAndWaitState_run_fc, 0, 0, M03_M03_Choreographer_TurnAndWaitState_messages, M03_M03_Choreographer_functions, 2, 5, &M03_M03_Choreographer_root, 0 };
const STATECONTROLLER M03_M03_Choreographer_FreakoutDialogState = { &M03_M03_Choreographer_FreakoutDialogState_run_fc, 0, 0, M03_M03_Choreographer_TurnAndWaitState_messages, M03_M03_Choreographer_functions, 3, 5, &M03_M03_Choreographer_TurnAndWaitState, 0 };
const STATECONTROLLER M03_M03_Choreographer_ReactAndHideState = { &M03_M03_Choreographer_ReactAndHideState_run_fc, 0, 0, 0, M03_M03_Choreographer_functions, 2, 5, &M03_M03_Choreographer_root, 0 };
const STATECONTROLLER M03_M03_Choreographer_RehearsalState = { &M03_M03_Choreographer_RehearsalState_run_fc, &M03_M03_Choreographer_RehearsalState_enter_fc, 0, 0, M03_M03_Choreographer_functions, 2, 5, &M03_M03_Choreographer_root, 0 };
const STATECONTROLLER M03_M03_Choreographer_WaitForLastActorState = { &M03_M03_Choreographer_WaitForLastActorState_run_fc, 0, 0, M03_M03_Choreographer_WaitForLastActorState_messages, M03_M03_Choreographer_functions, 2, 5, &M03_M03_Choreographer_root, 0 };
static const SCRIPTIMPORT M03_M03_Choreographer_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Choreographer_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Choreographer = {
    "M03_M03_Choreographer",
    sizeof(M03_M03_Choreographer_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Choreographer_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Choreographer_virtual_states,
    M03_M03_Choreographer_ProcessMessage,
    M03_M03_Choreographer_Initialize,
    M03_M03_Choreographer_statics,
    M03_M03_Choreographer_Imports,
    M03_M03_Choreographer_StaticImports,
    M03_M03_Choreographer_UnpackResources,
    M03_M03_Choreographer_UnpackStaticResources,
    M03_M03_Choreographer_properties
};

f32 M03_M03_Choreographer_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M03_M03_Choreographer_Variables *pScriptVariables;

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
        pScriptVariables->sitListen = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/SitListen");
        pScriptVariables->sitTalk = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/SitTalk");
        pScriptVariables->talkClip1 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Talk_01");
        pScriptVariables->talkClip2 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Talk_02");
        pScriptVariables->talkClip3 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Talk_03");
        pScriptVariables->pointAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Point");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Shoot");
        pScriptVariables->shoot = anim;
        pScriptVariables->moveEnabled = 1;
        pScriptVariables->assistantDialogStarted = 0;
        pScriptVariables->maxLines = 1;
        pScriptVariables->dialogLineIndex = 1;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 0;
        pScriptVariables->hitmanInSight = 0;
        pScriptVariables->flag290_2 = 1;
        pScriptVariables->shootingLegal = 0;
        pScriptVariables->lookForLastActor = 0;
        pScriptVariables->flag290_5 = 0;
        pScriptVariables->idleState = &M03_M03_Choreographer_SitDownState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame Alllevels_Basefunc_PlayScriptUbAnimation;
    LocalVarEntry header;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M03_M03_Choreographer_HoldDialogueWithAssistant_Children;

f32 M03_M03_Choreographer_HoldDialogueWithAssistant(ScriptState *pSS) {
    struct ChoreographerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Choreographer_Variables, choreographerFlags)];
        union {
            ScriptFlagWord flags;
            struct {
                u8 flagsByte;
                s8 lineIndex;
                s8 maxLines;
            } fields;
        } dialog;
        REF assistant;
        u8 pad_298[SC_MEMBER_OFFSET(M03_M03_Choreographer_Variables, talkClip1) - SC_MEMBER_OFFSET(M03_M03_Choreographer_Variables, importedRef298)];
        anim talkClip1;
        anim talkClip2;
        anim talkClip3;
    };
    struct DialogCueFrame {
        LocalVarEntry header;
        volatile s8 dialogId;
        u8 pad_15[3];
        volatile s8 waitTicks;
        u8 pad_19[3];
        s32 line1BResult;
        s32 line2AResult;
        s32 line2BResult;
        s32 line3AResult;
        s32 line3BResult;
        s32 line1AResult;
        volatile f32 clipRoll;
        volatile anim chosenClip;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct UpperBodyArgs {
        LocalVarEntry header;
        u8 rightHand : 1;
        u8 : 7;
        u8 pad_15;
        anim clip;
    };
    struct SpeechArgs {
        LocalVarEntry header;
        volatile s32 result;
        const char *speechPath;
    };
    struct DialogCueMessage {
        s8 dialogId;
        s8 lineIndex;
        s8 maxLines;
    };
    typedef char CheckChoreographerVars[sizeof(void *) != 4 || sizeof(struct ChoreographerVars) == 0x2C4 ? 1 : -1];
    typedef char CheckDialogCueFrame[sizeof(void *) != 4 || sizeof(struct DialogCueFrame) == 0x3C ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Choreographer_HoldDialogueWithAssistant_Children),
        ExitCase = 34 };

    struct DialogCueMessage cueMessage;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct ChoreographerVars *vars = (struct ChoreographerVars *)pSS->m_pScriptVariables;
    struct DialogCueFrame *frame = (struct DialogCueFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = ExitCase;
    }
    case 1:
        vars->dialog.flags.bits.b0 = 1;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = vars->assistant;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendScriptCommand(vars->assistant, MSG_evm03_choreographerassistantgototalk, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pSS->m_Flags &= (u16)~SC_DEFER_ASYNC_CALLS;
        vars->dialog.fields.maxLines = 1;
        vars->dialog.fields.lineIndex = 1;
    case 4:
    case 5:
    case 32:
dialog_loop:
        if (vars->dialog.fields.lineIndex <= vars->dialog.fields.maxLines) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.1f;
        }
    case 33:
        if (__ob_rt_check_timeout(pSS, ExitCase)) {
            return 0.0f;
        }
    case ExitCase:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        vars->dialog.fields.lineIndex = vars->dialog.fields.maxLines + 1;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 35, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 7: {
        frame->clipRoll = ScriptImports.Engine__Random() * 3.0f;
        if (frame->clipRoll < 2.0f) {
            if (frame->clipRoll < 1.0f) {
                frame->chosenClip = vars->talkClip1;
            } else {
                frame->chosenClip = vars->talkClip2;
            }
        } else {
            frame->chosenClip = vars->talkClip3;
        }
        if (vars->dialog.flags.bits.b0 && frame->dialogId == 1) {
            vars->dialog.fields.maxLines = 4;
            if (vars->dialog.fields.lineIndex == 1) {
                volatile struct UpperBodyArgs *ub = (volatile struct UpperBodyArgs *)pFrame->m_pNextVariables;
                ub->clip = frame->chosenClip;
                ub->rightHand = 0;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                return SC_CONTINUE;
            } else if (vars->dialog.fields.lineIndex == 3) {
                volatile struct UpperBodyArgs *ub = (volatile struct UpperBodyArgs *)pFrame->m_pNextVariables;
                ub->clip = frame->chosenClip;
                ub->rightHand = 0;
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                return SC_CONTINUE;
            }
        } else if (vars->dialog.flags.bits.b0 && frame->dialogId == 2) {
            vars->dialog.fields.maxLines = 3;
            if (vars->dialog.fields.lineIndex == 1) {
                volatile struct UpperBodyArgs *ub = (volatile struct UpperBodyArgs *)pFrame->m_pNextVariables;
                ub->clip = frame->chosenClip;
                ub->rightHand = 0;
                __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                return SC_CONTINUE;
            } else if (vars->dialog.fields.lineIndex == 3) {
                volatile struct UpperBodyArgs *ub = (volatile struct UpperBodyArgs *)pFrame->m_pNextVariables;
                ub->clip = frame->chosenClip;
                ub->rightHand = 0;
                __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                return SC_CONTINUE;
            }
        } else if (vars->dialog.flags.bits.b0 && frame->dialogId == 3) {
            vars->dialog.fields.maxLines = 3;
            if (vars->dialog.fields.lineIndex == 1) {
                volatile struct UpperBodyArgs *ub = (volatile struct UpperBodyArgs *)pFrame->m_pNextVariables;
                ub->clip = frame->chosenClip;
                ub->rightHand = 0;
                __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                return SC_CONTINUE;
            } else if (vars->dialog.fields.lineIndex == 3) {
                volatile struct UpperBodyArgs *ub = (volatile struct UpperBodyArgs *)pFrame->m_pNextVariables;
                ub->clip = frame->chosenClip;
                ub->rightHand = 0;
                __ob_rt_call(pSS, pFrame, 23, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                return SC_CONTINUE;
            }
        }
    }
    case 10:
    case 13:
    case 16:
    case 19:
    case 22:
    case 25: {
        REF assistant = vars->assistant;
        vars->dialog.fields.lineIndex++;
        cueMessage.dialogId = frame->dialogId;
        cueMessage.lineIndex = vars->dialog.fields.lineIndex;
        cueMessage.maxLines = vars->dialog.fields.maxLines;
        SF.SendScriptCommand(assistant, MSG_evm03_dialogchoreassis, &cueMessage, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 26)) {
            return 0.0f;
        }
    }
    case 26:
        vars->dialog.flags.bits.b0 = 0;
        if (vars->dialog.fields.lineIndex <= vars->dialog.fields.maxLines) {
            frame->waitTicks = 0;
        case 27:
        case 30:
wait_assistant:
            if (frame->waitTicks < 30) {
                pFrame->m_lFunctionIndex = 28;
                return 0.5f;
            }
        case 31:
after_wait:
            if (!vars->dialog.flags.bits.b0) {
                REF assistant = vars->assistant;
                vars->dialog.fields.lineIndex = vars->dialog.fields.maxLines + 1;
                cueMessage.dialogId = frame->dialogId;
                cueMessage.lineIndex = vars->dialog.fields.lineIndex;
                cueMessage.maxLines = vars->dialog.fields.maxLines;
                SF.SendScriptCommand(assistant, MSG_evm03_dialogchoreassis, &cueMessage, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 32)) {
                    return 0.0f;
                }
            }
        }
        goto dialog_loop;
    case 8:
        ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
            "/M03/Dialogue/ChoreographerToAssistant1/M03_CTA1_01ChoFe";
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 9:
        frame->line1AResult = ((struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 11:
        ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
            "/M03/Dialogue/ChoreographerToAssistant1/M03_CTA1_03ChoFe";
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 12:
        frame->line1BResult = ((struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 14:
        ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
            "/M03/Dialogue/ChoreographerToAssistant2/M03_CTA2_01ChoFe";
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 15:
        frame->line2AResult = ((struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 17:
        ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
            "/M03/Dialogue/ChoreographerToAssistant2/M03_CTA2_03ChoFe";
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 18:
        frame->line2BResult = ((struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 20:
        ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
            "/M03/Dialogue/ChoreographerToAssistant3/M03_CTA3_01ChoFe";
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 21:
        frame->line3AResult = ((struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 23:
        ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
            "/M03/Dialogue/ChoreographerToAssistant3/M03_CTA3_03ChoFe";
        __ob_rt_call(pSS, pFrame, 24, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 24:
        frame->line3BResult = ((struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 25, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 28:
        if (vars->dialog.flags.bits.b0) {
            goto after_wait;
        }
    case 29:
        frame->waitTicks++;
        if (__ob_rt_check_timeout(pSS, 30)) {
            return 0.0f;
        }
        goto wait_assistant;
    case 35:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Choreographer_ComeToStageState_run_Children;

f32 M03_M03_Choreographer_ComeToStageState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    M03_M03_Choreographer_ComeToStageState_run_Frame *frame;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M03_M03_Choreographer_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographer_ComeToStageState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographer_ComeToStageState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographer_ComeToStageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)(const STATECONTROLLER *)*(const STATECONTROLLER **)&pScriptVariables->comeToStageWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        self = pSS->m_rThis;
        messageData = self;
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(*(u32 *)&pScriptVariables->stageController, MSG_evm03_actorarrived, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 0.0f;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Choreographer_WaitForLastActorState;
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

void M03_M03_Choreographer_Imports(ScriptState *pSS) {
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->assistant, sizeof(pScriptVariables->assistant));
    SF.Input(&pScriptVariables->importedRef298, sizeof(pScriptVariables->importedRef298));
    SF.Input(&pScriptVariables->state5NextState, sizeof(pScriptVariables->state5NextState));
    SF.Input(&pScriptVariables->moveTarget, sizeof(pScriptVariables->moveTarget));
    SF.Input(&pScriptVariables->comeToStageWaypoint, sizeof(pScriptVariables->comeToStageWaypoint));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->stageController, sizeof(pScriptVariables->stageController));
    SF.Input(&pScriptVariables->importedRef2AC, sizeof(pScriptVariables->importedRef2AC));
}

f32 M03_M03_Choreographer_SitDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Choreographer_SitDownState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M03_M03_Choreographer_SitDownState_run_Children;

f32 M03_M03_Choreographer_SitDownState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *calleeController;
    LocalVarEntry *pFrame;
    M03_M03_Choreographer_SitDownState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    volatile Alllevels_Human_SitDown_Frame *next2;
    LocalVarEntry *child;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographer_SitDownState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographer_SitDownState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographer_SitDownState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->target3);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        calleeController = &Alllevels_Human_SitDown_fc;
        frame->walkResult = (s32) * (volatile u32 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        pScriptVariables->flag290_2 = 1;
        next2 = (volatile Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
        next2->duration = 0;
        next2->postureArg = 0;
        next2->staySeatedByte &= 0xFE;
        __ob_rt_call(pSS, pFrame, 3, calleeController);
        return SC_CONTINUE;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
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

f32 M03_M03_Choreographer_LeaveStageState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M03_M03_Choreographer_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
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
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_tellalltoleavestage, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Choreographer_SitDownState;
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

void M03_M03_Choreographer_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographer_LeaveStageState;
        __ob_rt_call_state(pSS, stateFrame, 0x26, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Choreographer_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographer_LeaveStageState;
        __ob_rt_call_state(pSS, stateFrame, 0x27, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Choreographer_on_evm03_choreographerareyouinneutralstate(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        if (!(pScriptVariables->choreographerFlags & 0x20)) {
            SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_choreographeriaminneutralstate, NULL, pSS->m_rThis);
        }
    }
}

void M03_M03_Choreographer_on_evm03_choreographerasksactors(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_choreographerasksactors_Payload *payload = pData;
    M03_M03_Choreographer_SayAskActors_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M03_M03_Choreographer_SayAskActors_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M03_M03_Choreographer_SayAskActors_Frame *)callFrame)->requestNumber = payload->requestNumber;
    __ob_rt_call(pSS, &callFrame->header, 0x29, &M03_M03_Choreographer_SayAskActors_fc);
    SF.Free(callFrame);
}

void M03_M03_Choreographer_on_evm03_choreographercallsfive(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(M03_M03_Choreographer_SayCallFive_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 0x2A, &M03_M03_Choreographer_SayCallFive_fc);
    SF.Free(callFrame);
}

void M03_M03_Choreographer_on_evm03_choreographerwantsquiet(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(M03_M03_Choreographer_SayWantsQuiet_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 0x2B, &M03_M03_Choreographer_SayWantsQuiet_fc);
    SF.Free(callFrame);
}

void M03_M03_Choreographer_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographer_ComeToStageState;
        __ob_rt_call_state(pSS, stateFrame, 0x24, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Choreographer_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographer_ComeToStageState;
        __ob_rt_call_state(pSS, stateFrame, 0x25, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Choreographer_on_evm03_dialogchoreactor(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->actorFlags & HUMAN_FLAG_IGNORES_RESERVATIONS) {
        pScriptVariables->dialogLineIndex = 1;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographer_FreakoutDialogState;
        __ob_rt_call_state(pSS, stateFrame, 0x28, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Choreographer_on_evm03_dialogchoreassis(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_dialogchoreassis_Payload *payload = pData;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->dialogLineIndex = payload->lineIndex;
    pScriptVariables->assistantDialogStarted = 1;
}

void M03_M03_Choreographer_on_evm03_legalforhmtoshootnow(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->shootingLegal = 1;
    ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
}

void M03_M03_Choreographer_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_rehearsal_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->moveEnabled = payload->moveEnabled;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographer_RehearsalState;
    __ob_rt_call_state(pSS, stateFrame, 0x2C, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Choreographer_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF visible;
        u32 flags;
        u32 attackFlags;
    } ObjectVisibleMessage;
    enum { HUMAN_IgnoresReservations = 1 << 20 };
    M03_M03_Choreographer_Variables *variables = pSS->m_pScriptVariables;
    const ObjectVisibleMessage *visibility = pData;

    if (visibility->visible == Alllevels_Perceptionconverter_savedHitman &&
        (variables->actorFlags & HUMAN_IgnoresReservations)) {
        variables->hitmanInSight = 1;
    } else {
        variables->hitmanInSight = 0;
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
}

void M03_M03_Choreographer_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    u32 messageData;
    u32 self;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (((u32)payload->level >= eInterestlevel_Strange) && (pScriptVariables->actorFlags & HUMAN_FLAG_IGNORES_RESERVATIONS) && !(pScriptVariables->choreographerFlags & 4)) {
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_tellalltoleavestage, &messageData, self);
    }
    if ((payload->type == ePerceptionType_CorpseVisible) && (payload->source == ((sptr)pScriptVariables->state5NextState))) {
        pScriptVariables->flag290_5 = 1;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            return;
        }
    }
}

f32 M03_M03_Choreographer_SayAskActors(ScriptState *pSS) {
    enum { FirstRequest = 1 };
    LocalVarEntry *pFrame;
    volatile M03_M03_Choreographer_SayAskActors_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Choreographer_SayAskActors_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            break;
        }
        if (((s8)vframe->requestNumber) == FirstRequest) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerAsksActors/M03_CAA_01ChoFe");
        } else {
            vframe->roll = 2.0f * ScriptImports.Engine__Random();
            if (vframe->roll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerAsksActors/M03_CAA_02ChoFe");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerAsksActors/M03_CAA_03ChoFe");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Choreographer_SayCallFive(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Choreographer_SayCallFive_Frame *frame = (M03_M03_Choreographer_SayCallFive_Frame *)pFrame;
    const volatile M03_M03_Choreographer_SayCallFive_Frame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 3.0f;
            if (saved->roll < 2.0f) {
                if (saved->roll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerCallsFive/M03_CCF_01ChoFe");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerCallsFive/M03_CCF_02ChoFe");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerCallsFive/M03_CCF_03ChoFe");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Choreographer_SaySilenceToHitman(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Choreographer_SaySilenceToHitman_Frame *frame = (M03_M03_Choreographer_SaySilenceToHitman_Frame *)pFrame;
    const volatile M03_M03_Choreographer_SaySilenceToHitman_Frame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 3.0f;
            if (saved->roll < 2.0f) {
                if (saved->roll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerSilenceHM/M03_CSHM_01ChoFe");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerSilenceHM/M03_CSHM_02ChoFe");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerSilenceHM/M03_CSHM_03ChoFe");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Choreographer_SayWantsQuiet(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Choreographer_SayWantsQuiet_Frame *frame = (M03_M03_Choreographer_SayWantsQuiet_Frame *)pFrame;
    const volatile M03_M03_Choreographer_SayWantsQuiet_Frame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 6.0f;
            if (saved->roll < 2.0f) {
                if (saved->roll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerWantsQuiet/M03_CWQ_01ChoFe");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerWantsQuiet/M03_CWQ_02ChoFe");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/ChoreographerWantsQuiet/M03_CWQ_03ChoFe");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Choreographer_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->choreographerFlags & 4)) {
            pScriptVariables->perception.type = ePerceptionType_Sound_FootStep;
            pScriptVariables->perception.level = eInterestlevel_Interesting;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Choreographer_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 choreographerFlags2;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        choreographerFlags2 = pScriptVariables->choreographerFlags;
        if (!(choreographerFlags2 & 4)) {
            if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
                pScriptVariables->perception.level = eInterestlevel_Neutral;
                pScriptVariables->perception.type = ePerceptionType_InterestPoint;
            }
            pScriptVariables->choreographerFlags = choreographerFlags2 & ~2;
        }
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Choreographer_TurnAndWaitState_on_evm03_dialogchoreactor(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_dialogchoreactor_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->dialogLineIndex = payload->dialogState;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographer_FreakoutDialogState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Choreographer_TurnAndWaitState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_dialogchoreactor:
        M03_M03_Choreographer_TurnAndWaitState_on_evm03_dialogchoreactor(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Choreographer_TurnAndWaitState_run_Children;

f32 M03_M03_Choreographer_TurnAndWaitState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographer_TurnAndWaitState_run_Frame *frame;
    volatile M03_M03_Choreographer_TurnAndWaitState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographer_TurnAndWaitState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Choreographer_TurnAndWaitState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographer_TurnAndWaitState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographer_TurnAndWaitState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)pScriptVariables->state5NextState;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        vframe->turnResult = (frame->turnResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        vframe->counter = 0;
    case 3:
    case 6:
loop_check:
        if ((s8)vframe->counter < 6) {
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Choreographer_LeaveStageState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    case 5:
        vframe->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto loop_check;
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Choreographer_FreakoutDialogState_run_Children;

f32 M03_M03_Choreographer_FreakoutDialogState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ChoreographerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Choreographer_Variables, choreographerFlags) + 1];
        s8 dialogLineIndex;
        u8 pad_292[SC_MEMBER_OFFSET(M03_M03_Choreographer_Variables, importedRef298) - (SC_MEMBER_OFFSET(M03_M03_Choreographer_Variables, choreographerFlags) + 2)];
        REF freakoutPartner;
        REF stageTarget;
        u8 pad_2A0[SC_MEMBER_OFFSET(M03_M03_Choreographer_Variables, importedRef2AC) - SC_MEMBER_OFFSET(M03_M03_Choreographer_Variables, moveTarget)];
        REF freakoutPoint;
    };
    struct FreakoutFrame {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad_15[3];
        volatile s32 line1Result;
        volatile s32 line3Result;
        volatile s32 line5Result;
        s32 moveResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct TurnToArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        uptr target;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct SetStanceArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct SpeechArgs {
        LocalVarEntry header;
        volatile s32 result;
        const char *speechPath;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckChoreographerVars[sizeof(void *) != 4 || sizeof(struct ChoreographerVars) == 0x2B0 ? 1 : -1];
    typedef char CheckFreakoutFrame[sizeof(void *) != 4 || sizeof(struct FreakoutFrame) == 0x28 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Choreographer_FreakoutDialogState_run_Children) };

    s8 lineMessage;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct ChoreographerVars *vars = (struct ChoreographerVars *)pSS->m_pScriptVariables;
    struct FreakoutFrame *frame = (struct FreakoutFrame *)pFrame;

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
    case 1: {
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        args->target = vars->freakoutPoint;
        args->callback = NULL;
        args->moveFlags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct TurnToArgs *args = (struct TurnToArgs *)pFrame->m_pNextVariables;
        REF stageTarget = vars->stageTarget;
        frame->moveResult = ((const struct MoveToArgs *)args)->result;
        ((volatile struct TurnToArgs *)args)->target = stageTarget;
        ((volatile struct TurnToArgs *)args)->turnFlags.b0 = 0;
        ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct LookAtArgs *look = (struct LookAtArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b0 = ((const struct TurnToArgs *)look)->finished.b0;
        look->target = vars->freakoutPartner;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct SetStanceArgs *args = (volatile struct SetStanceArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
        switch (vars->dialogLineIndex) {
        case 1:
            ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M03/Dialogue/DeadOperaSingerFreakout/M03_DOSF_01ChoFe";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 3:
            ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M03/Dialogue/DeadOperaSingerFreakout/M03_DOSF_03ChoFe";
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 5:
            ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M03/Dialogue/DeadOperaSingerFreakout/M03_DOSF_05ChoFe";
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        default:
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Choreographer_TurnAndWaitState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 6:
        frame->line1Result = ((const struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        goto after_speech;
    case 7:
        frame->line3Result = ((const struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        goto after_speech;
    case 8:
        frame->line5Result = ((const struct SpeechArgs *)pFrame->m_pNextVariables)->result;
    case 9:
after_speech:
        vars->dialogLineIndex++;
        lineMessage = vars->dialogLineIndex;
        SF.SendScriptCommand(vars->freakoutPartner, MSG_evm03_dialogchoreactor, &lineMessage, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        if (vars->dialogLineIndex >= 6) {
            ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 11:
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Choreographer_ReactAndHideState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 12:;
        }
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = vars->stageTarget;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 13:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Choreographer_TurnAndWaitState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 14:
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

f32 M03_M03_Choreographer_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographer_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M03_M03_Choreographer_AdjustFinalPerceptionLevel_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographer_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M03_M03_Choreographer_AdjustFinalPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographer_SaySilenceToHitman_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographer_SaySilenceToHitman_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((vframe->flagsLo & 0x20000) && (pScriptVariables->choreographerFlags & 2)) {
            if (pScriptVariables->actorFlags & HUMAN_FLAG_IGNORES_RESERVATIONS) {
                __ob_rt_call(pSS, pFrame, 2, &M03_M03_Choreographer_SaySilenceToHitman_fc);
                return SC_CONTINUE;
            }
        }
        frame->result = vframe->level;
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Choreographer_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Choreographer_on_perception(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        M03_M03_Choreographer_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_evm03_dialogchoreassis:
        M03_M03_Choreographer_on_evm03_dialogchoreassis(pSS, msg, pData);
        return;
    case MSG_evm03_choreographercallsfive:
        M03_M03_Choreographer_on_evm03_choreographercallsfive(pSS, msg, pData);
        return;
    case MSG_evm03_choreographerwantsquiet:
        M03_M03_Choreographer_on_evm03_choreographerwantsquiet(pSS, msg, pData);
        return;
    case MSG_evm03_choreographerasksactors:
        M03_M03_Choreographer_on_evm03_choreographerasksactors(pSS, msg, pData);
        return;
    case MSG_evm03_legalforhmtoshootnow:
        M03_M03_Choreographer_on_evm03_legalforhmtoshootnow(pSS, msg, pData);
        return;
    case MSG_evm03_cometostageagain:
        M03_M03_Choreographer_on_evm03_cometostageagain(pSS, msg, pData);
        return;
    case MSG_evm03_cometostage:
        M03_M03_Choreographer_on_evm03_cometostage(pSS, msg, pData);
        return;
    case MSG_evm03_choreographerareyouinneutralstate:
        M03_M03_Choreographer_on_evm03_choreographerareyouinneutralstate(pSS, msg, pData);
        return;
    case MSG_evm03_rehearsal:
        M03_M03_Choreographer_on_evm03_rehearsal(pSS, msg, pData);
        return;
    case MSG_evm03_actorgobackyouarelate:
        M03_M03_Choreographer_on_evm03_actorgobackyouarelate(pSS, msg, pData);
        return;
    case MSG_evm03_actorleavestage:
        M03_M03_Choreographer_on_evm03_actorleavestage(pSS, msg, pData);
        return;
    case MSG_evm03_dialogchoreactor:
        M03_M03_Choreographer_on_evm03_dialogchoreactor(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Choreographer_ReactAndHideState_run_Children;

f32 M03_M03_Choreographer_ReactAndHideState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographer_ReactAndHideState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographer_ReactAndHideState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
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

f32 M03_M03_Choreographer_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Choreographer_root_enter_fc);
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

f32 M03_M03_Choreographer_RehearsalState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Choreographer_LeaveStageState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
    M03_M03_Choreographer_MoveToTargetIfEnabled_Frame M03_M03_Choreographer_MoveToTargetIfEnabled;
} M03_M03_Choreographer_RehearsalState_run_Children;

f32 M03_M03_Choreographer_RehearsalState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *calleeController;
    LocalVarEntry *pFrame;
    M03_M03_Choreographer_RehearsalState_run_Frame *frame;
    volatile M03_M03_Choreographer_RehearsalState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographer_RehearsalState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Choreographer_RehearsalState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographer_RehearsalState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographer_RehearsalState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Choreographer_MoveToTargetIfEnabled_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->pointAnim;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3: {
        const M03_M03_Choreographer_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->target3;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        calleeController = &Alllevels_Human_SitDown_fc;
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        pScriptVariables->flag290_2 = 0;
        pScriptVariables->shootingLegal = 0;
        {
            {
                volatile Alllevels_Human_SitDown_Frame *args = (volatile Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
                args->duration = 0;
                args->postureArg = 0;
                args->staySeated = 0;
            }
        }
        __ob_rt_call(pSS, pFrame, 5, calleeController);
        return SC_CONTINUE;
    case 5:
        vframe->sitResult = (frame->sitResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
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

f32 M03_M03_Choreographer_MoveToTargetIfEnabled(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Choreographer_MoveToTargetIfEnabled_Frame *vframe;
    LocalVarEntry *child;
    s8 moveEnabled;
    M03_M03_Choreographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Choreographer_MoveToTargetIfEnabled_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        moveEnabled = pScriptVariables->moveEnabled;
        if (moveEnabled == 1) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 2) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 3) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 4) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->firstWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 3:
        vframe->secondWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        vframe->thirdWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 5:
        vframe->fourthWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 6:
        vframe->fifthWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Choreographer_StaticImports(ScriptState *pSS) {
}

void M03_M03_Choreographer_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M03_M03_Choreographer_HoldDialogueWithAssistant_Frame M03_M03_Choreographer_HoldDialogueWithAssistant;
} M03_M03_Choreographer_PlaySeatedAnimation_Children;

f32 M03_M03_Choreographer_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 lineRoll;
    } IdleFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } IdleArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 padding;
        anim clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef struct {
        LocalVarEntry header;
        u8 line;
    } DialogueArguments;
    enum { Seated = 1 << 2,
        ShootRequested = 1 << 4 };
    enum { SeatedIdleMode = 5,
        PlayOnce = 1 };
    const f32 longestPause = 60.0f;
    const f32 lineCount = 3.0f;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    IdleFrame *frame;
    M03_M03_Choreographer_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (IdleFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographer_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographer_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->choreographerFlags & Seated) {
            {
                volatile IdleArguments *args = (volatile IdleArguments *)pFrame->m_pNextVariables;
                args->clip = variables->sitListen;
                args->mode = SeatedIdleMode;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        if (variables->choreographerFlags & ShootRequested) {
            {
                volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
                args->clip = variables->shoot;
                args->mirror = 0;
            }
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
listen:
        {
            volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
            args->clip = variables->sitListen;
            args->mode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return ScriptImports.Engine__Random() * longestPause;
    case 3: {
        volatile IdleArguments *args = (volatile IdleArguments *)pFrame->m_pNextVariables;
        args->clip = variables->sitTalk;
        args->mode = SeatedIdleMode;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
        frame->lineRoll = ScriptImports.Engine__Random() * lineCount;
        if (frame->lineRoll < 2.0f) {
            if (frame->lineRoll < 1.0f) {
                ((volatile DialogueArguments *)pFrame->m_pNextVariables)->line = 1;
                __ob_rt_call(pSS, pFrame, 5, &M03_M03_Choreographer_HoldDialogueWithAssistant_fc);
                return SC_CONTINUE;
            }
            ((volatile DialogueArguments *)pFrame->m_pNextVariables)->line = 2;
            __ob_rt_call(pSS, pFrame, 6, &M03_M03_Choreographer_HoldDialogueWithAssistant_fc);
            return SC_CONTINUE;
        }
        ((volatile DialogueArguments *)pFrame->m_pNextVariables)->line = 3;
        __ob_rt_call(pSS, pFrame, 7, &M03_M03_Choreographer_HoldDialogueWithAssistant_fc);
        return SC_CONTINUE;
    case 8:
        variables->choreographerFlags &= ~ShootRequested;
        goto listen;
    case 5:
    case 6:
    case 7:
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Choreographer_WaitForLastActorState_on_evm03_lookforlastactor(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Choreographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->lookForLastActor = 1;
}

void M03_M03_Choreographer_WaitForLastActorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_lookforlastactor:
        M03_M03_Choreographer_WaitForLastActorState_on_evm03_lookforlastactor(pSS, msg, pData);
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

f32 M03_M03_Choreographer_WaitForLastActorState_run(ScriptState *pSS) {
    typedef struct {
        u8 : 3;
        u8 lookForLastActor : 1;
        u8 : 4;
        u8 unused[3];
    } LookoutFlags;
    typedef struct {
        u32 beforeFlags[SC_MEMBER_OFFSET(M03_M03_Choreographer_Variables, choreographerFlags) / sizeof(u32)];
        LookoutFlags flags;
    } LookoutVariables;
    typedef char check_lookout_variables[(sizeof(void *) != 4 || sizeof(LookoutVariables) == 0x294) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 rightHand : 1;
        u8 : 7;
        u8 padding;
        anim clip;
    } UpperBodyArguments;
    enum { MaximumWaits = 20 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M03_M03_Choreographer_WaitForLastActorState_run_Frame *wait = (volatile M03_M03_Choreographer_WaitForLastActorState_run_Frame *)pFrame;
    LookoutVariables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        wait->waitCount = 0;
    case 2:
    case 9:
checkWaits:
        if (wait->waitCount >= MaximumWaits) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Choreographer_LeaveStageState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (variables->flags.lookForLastActor) {
            variables->flags.lookForLastActor = 0;
            {
                volatile UpperBodyArguments *animation = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
                animation->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)animation)->rightHand = 0;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 6:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3: {
        volatile UpperBodyArguments *animation = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        animation->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)animation)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile UpperBodyArguments *animation = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        animation->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)animation)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile UpperBodyArguments *animation = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        animation->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)animation)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
    case 8:
        wait->waitCount++;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto checkWaits;
    case 10:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Choreographer_LeaveStageState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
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

void M03_M03_Choreographer_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Choreographer_UnpackStaticResources(ScriptState *pSS) {
}
