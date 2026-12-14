#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M06_M06_BOOKSHOPCLERK_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 clerkFlags; \
        struct { \
            u8 greeting : 1; \
            u8 insideRoom : 1; \
            u8 delayedMessageSent : 1; \
            u8 onStaircase : 1; \
            u8 upstairs : 1; \
            u8 warning : 1; \
            u8 : 2; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 shelf; \
    s32 staircaseWarnings; \
    REF firstBook; \
    REF secondBook; \
    REF thirdBook; \
    REF shelveBook1; \
    REF shelveBook2; \
    REF shelveBook3; \
    REF shelveBook4; \
    REF shelveBook5; \
    REF commandTarget; \
    REF postWarningWaypoint; \
    REF exitArea; \
    REF staircaseArea; \
    REF upstairsArea; \
    anim sortingBooks; \
    u8 unknown2D2[2];

typedef struct {
    M06_M06_BOOKSHOPCLERK_VARIABLES
} M06_M06_Bookshopclerk_Variables;
typedef char check_m06_m06_bookshopclerk_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_Variables) == 0x2d4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_Frame;
typedef char check_m06_m06_bookshopclerk_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_Frame;
typedef char check_m06_m06_bookshopclerk_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sptr sendResult;
    s16 message;
    u8 unknown1A[2];
    s32 messageData;
} M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame;
typedef char check_m06_m06_bookshopclerk_senddelayedmessagestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 delay;
    REF target;
    u8 turnFlags;
    u8 unknown1D[3];
    s32 followResult;
    f32 waitUntil;
} M06_M06_Bookshopclerk_WatchTargetForDuration_Frame;
typedef char check_m06_m06_bookshopclerk_watchtargetforduration_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_WatchTargetForDuration_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF matchingBook;
    REF item;
    REF candidate;
} M06_M06_Bookshopclerk_FindMatchingBook_Frame;
typedef char check_m06_m06_bookshopclerk_findmatchingbook_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_FindMatchingBook_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF book;
    union {
        u32 callFlags;
        struct {
            u8 turnedToShelfBook : 1;
            u8 lookedAtShelfBook : 1;
            u8 turnedToBook : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF matchingBook;
    REF shelfBook;
    REF heldItem;
} M06_M06_Bookshopclerk_ShelveBook_Frame;
typedef char check_m06_m06_bookshopclerk_shelvebook_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_ShelveBook_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M06_M06_Bookshopclerk_WalkToHitmanState_run_Frame;
typedef char check_m06_m06_bookshopclerk_walktohitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_WalkToHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M06_M06_Bookshopclerk_WelcomeHitmanState_run_Frame;
typedef char check_m06_m06_bookshopclerk_welcomehitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_WelcomeHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
    s32 warningResult;
    s32 repeatedWarningResult;
} M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_Frame;
typedef char check_m06_m06_bookshopclerk_warnaboutstaircasestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_Frame;
typedef char check_m06_m06_bookshopclerk_runtowaypointafterwarningstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WatchTargetForDuration_fc;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_FindMatchingBook_fc;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WelcomeHitmanState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WelcomeHitmanState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_WelcomeHitmanState;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_SpeakFirstIdleLineState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_SpeakFirstIdleLineState;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_SpeakSecondIdleLineState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_SpeakSecondIdleLineState;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_SpeakThirdIdleLineState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_SpeakThirdIdleLineState;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_SendDelayedMessageState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_SendDelayedMessageState;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_ShelveBooksState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_ShelveBooksState;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_ShelveBook_fc;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_root_run_fc;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_RunToWaypointAfterWarningState;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_StandIdleState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_StandIdleState;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_WarnAboutStaircaseState;
const STATECONTROLLER M06_M06_Bookshopclerk_root;
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WalkToHitmanState_run_fc;
const STATECONTROLLER M06_M06_Bookshopclerk_WalkToHitmanState;
f32 M06_M06_Bookshopclerk_root_enter(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_WatchTargetForDuration(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_FindMatchingBook(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_WelcomeHitmanState_enter(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_WelcomeHitmanState_run(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_SpeakFirstIdleLineState_run(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_SpeakSecondIdleLineState_run(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_SpeakThirdIdleLineState_run(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_SendDelayedMessageState_run(ScriptState *pSS);
void M06_M06_Bookshopclerk_Imports(ScriptState *pSS);
void M06_M06_Bookshopclerk_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Bookshopclerk_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Bookshopclerk_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Bookshopclerk_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Bookshopclerk_on_m06_bookshopclerk_hitmanisgone(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Bookshopclerk_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Bookshopclerk_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M06_M06_Bookshopclerk_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Bookshopclerk_ShelveBooksState_run(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_ShelveBook(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_root_run(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_StandIdleState_run(ScriptState *pSS);
f32 M06_M06_Bookshopclerk_WarnAboutStaircaseState_run(ScriptState *pSS);
void M06_M06_Bookshopclerk_StaticImports(ScriptState *pSS);
void M06_M06_Bookshopclerk_Initialize(void);
f32 M06_M06_Bookshopclerk_WalkToHitmanState_run(ScriptState *pSS);
void M06_M06_Bookshopclerk_UnpackResources(ScriptState *pSS);
void M06_M06_Bookshopclerk_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Bookshopclerk_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_fc,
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
    &M06_M06_Bookshopclerk_FindMatchingBook_fc,
};
static const STATECONTROLLER *const M06_M06_Bookshopclerk_virtual_states[] = {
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
    &M06_M06_Bookshopclerk_WelcomeHitmanState,
    &M06_M06_Bookshopclerk_WarnAboutStaircaseState,
};
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_root_enter_fc = { M06_M06_Bookshopclerk_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WatchTargetForDuration_fc = { M06_M06_Bookshopclerk_WatchTargetForDuration, sizeof(M06_M06_Bookshopclerk_WatchTargetForDuration_Frame), SC_LOCALS_SIZE(M06_M06_Bookshopclerk_WatchTargetForDuration_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_FindMatchingBook_fc = { M06_M06_Bookshopclerk_FindMatchingBook, sizeof(M06_M06_Bookshopclerk_FindMatchingBook_Frame), SC_LOCALS_SIZE(M06_M06_Bookshopclerk_FindMatchingBook_Frame, candidate), 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WelcomeHitmanState_enter_fc = { M06_M06_Bookshopclerk_WelcomeHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WelcomeHitmanState_run_fc = { M06_M06_Bookshopclerk_WelcomeHitmanState_run, sizeof(M06_M06_Bookshopclerk_WelcomeHitmanState_run_Frame), SC_LOCALS_SIZE(M06_M06_Bookshopclerk_WelcomeHitmanState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_SpeakFirstIdleLineState_run_fc = { M06_M06_Bookshopclerk_SpeakFirstIdleLineState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_SpeakSecondIdleLineState_run_fc = { M06_M06_Bookshopclerk_SpeakSecondIdleLineState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_SpeakThirdIdleLineState_run_fc = { M06_M06_Bookshopclerk_SpeakThirdIdleLineState_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M06_M06_Bookshopclerk_SendDelayedMessageState_run_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame, sendResult), SC_MEMBER_END(M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame, sendResult), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame, message), SC_MEMBER_END(M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame, messageData), FIXUP_END };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_SendDelayedMessageState_run_fc = { M06_M06_Bookshopclerk_SendDelayedMessageState_run, sizeof(M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame), SC_LOCALS_SIZE(M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame, sendResult), M06_M06_Bookshopclerk_SendDelayedMessageState_run_fc_strings };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_fc = { M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel, sizeof(M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_fc = { M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel, sizeof(M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_ShelveBooksState_run_fc = { M06_M06_Bookshopclerk_ShelveBooksState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_ShelveBook_fc = { M06_M06_Bookshopclerk_ShelveBook, sizeof(M06_M06_Bookshopclerk_ShelveBook_Frame), SC_LOCALS_SIZE(M06_M06_Bookshopclerk_ShelveBook_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_root_run_fc = { M06_M06_Bookshopclerk_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_fc = { M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run, sizeof(M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_Frame), SC_LOCALS_SIZE(M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_StandIdleState_run_fc = { M06_M06_Bookshopclerk_StandIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_fc = { M06_M06_Bookshopclerk_WarnAboutStaircaseState_run, sizeof(M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_Frame), SC_LOCALS_SIZE(M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Bookshopclerk_WalkToHitmanState_run_fc = { M06_M06_Bookshopclerk_WalkToHitmanState_run, sizeof(M06_M06_Bookshopclerk_WalkToHitmanState_run_Frame), SC_LOCALS_SIZE(M06_M06_Bookshopclerk_WalkToHitmanState_run_Frame, walkResult), 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_root = { &M06_M06_Bookshopclerk_root_run_fc, &M06_M06_Bookshopclerk_root_enter_fc, 0, 0, M06_M06_Bookshopclerk_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_WelcomeHitmanState = { &M06_M06_Bookshopclerk_WelcomeHitmanState_run_fc, &M06_M06_Bookshopclerk_WelcomeHitmanState_enter_fc, 0, 0, M06_M06_Bookshopclerk_functions, 2, 5, &M06_M06_Bookshopclerk_root, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_SpeakFirstIdleLineState = { &M06_M06_Bookshopclerk_SpeakFirstIdleLineState_run_fc, 0, 0, 0, M06_M06_Bookshopclerk_functions, 3, 5, &M06_M06_Bookshopclerk_WelcomeHitmanState, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_SpeakSecondIdleLineState = { &M06_M06_Bookshopclerk_SpeakSecondIdleLineState_run_fc, 0, 0, 0, M06_M06_Bookshopclerk_functions, 3, 5, &M06_M06_Bookshopclerk_WelcomeHitmanState, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_SpeakThirdIdleLineState = { &M06_M06_Bookshopclerk_SpeakThirdIdleLineState_run_fc, 0, 0, 0, M06_M06_Bookshopclerk_functions, 3, 5, &M06_M06_Bookshopclerk_WelcomeHitmanState, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_SendDelayedMessageState = { &M06_M06_Bookshopclerk_SendDelayedMessageState_run_fc, 0, 0, 0, M06_M06_Bookshopclerk_functions, 2, 5, &M06_M06_Bookshopclerk_root, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_ShelveBooksState = { &M06_M06_Bookshopclerk_ShelveBooksState_run_fc, 0, 0, 0, M06_M06_Bookshopclerk_functions, 2, 5, &M06_M06_Bookshopclerk_root, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_RunToWaypointAfterWarningState = { &M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_fc, 0, 0, 0, M06_M06_Bookshopclerk_functions, 3, 5, &M06_M06_Bookshopclerk_WarnAboutStaircaseState, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_StandIdleState = { &M06_M06_Bookshopclerk_StandIdleState_run_fc, 0, 0, 0, M06_M06_Bookshopclerk_functions, 4, 5, &M06_M06_Bookshopclerk_RunToWaypointAfterWarningState, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_WarnAboutStaircaseState = { &M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_fc, 0, 0, 0, M06_M06_Bookshopclerk_functions, 2, 5, &M06_M06_Bookshopclerk_root, 0 };
const STATECONTROLLER M06_M06_Bookshopclerk_WalkToHitmanState = { &M06_M06_Bookshopclerk_WalkToHitmanState_run_fc, 0, 0, 0, M06_M06_Bookshopclerk_functions, 2, 5, &M06_M06_Bookshopclerk_root, 0 };
static const SCRIPTIMPORT M06_M06_Bookshopclerk_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M06_M06_Bookshopclerk_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Bookshopclerk = {
    "M06_M06_Bookshopclerk",
    sizeof(M06_M06_Bookshopclerk_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M06_M06_Bookshopclerk_root,
    &__ob_script_Alllevels_Civilian,
    M06_M06_Bookshopclerk_virtual_states,
    M06_M06_Bookshopclerk_ProcessMessage,
    M06_M06_Bookshopclerk_Initialize,
    M06_M06_Bookshopclerk_statics,
    M06_M06_Bookshopclerk_Imports,
    M06_M06_Bookshopclerk_StaticImports,
    M06_M06_Bookshopclerk_UnpackResources,
    M06_M06_Bookshopclerk_UnpackStaticResources,
    M06_M06_Bookshopclerk_properties
};

f32 M06_M06_Bookshopclerk_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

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
        pScriptVariables->sortingBooks = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/SortingBooks");
        pScriptVariables->staircaseWarnings = 0;
        pScriptVariables->greeting = 0;
        pScriptVariables->onStaircase = 0;
        pScriptVariables->upstairs = 0;
        pScriptVariables->warning = 0;
        pScriptVariables->delayedMessageSent = 0;
        pScriptVariables->insideRoom = 0;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M06_M06_Bookshopclerk_WatchTargetForDuration_Children;

f32 M06_M06_Bookshopclerk_WatchTargetForDuration(ScriptState *pSS) {
    volatile Alllevels_Human_TurnToFaceObject_Frame *next;
    Alllevels_Basefunc_FollowObjectWalking_Frame *next2;
    LocalVarEntry *pFrame;
    M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *frame;
    volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *vframe;
    LocalVarEntry *child;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *)pFrame;
    vframe = (volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Bookshopclerk_WatchTargetForDuration_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Bookshopclerk_WatchTargetForDuration_Children);
        pFrame->m_lExitFunctionIndex = 9;
    case 1:
        pScriptVariables->upperBodyLocked = 1;
        frame->waitUntil = ScriptImports.Engine__Gettime() + vframe->delay;
    case 2:
    case 3:
    case 7:
        if (!(vframe->waitUntil <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            if (200.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vframe->target)) {
                next2 = (Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables;
                {
                    volatile Alllevels_Basefunc_FollowObjectWalking_Frame *vargs = (volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)next2;
                    vargs->target = vframe->target;
                    vargs->stopDistance = -150.0f;
                }
                *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_FollowObjectWalking_fc);
                return SC_CONTINUE;
            }
            next = (volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
            next->target = vframe->target;
            next->quickTurnByte &= 0xFE;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        } else {
        case 8:
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
            pScriptVariables->upperBodyLocked = 0;
            break;
        }
        return 0.0f;
    case 5:
        frame->followResult = ((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->result;
wait_before_checking_target:
        pFrame->m_lFunctionIndex = 7;
        return 0.5f;
    case 6:
        vframe->turnFlags = (frame->turnFlags & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        goto wait_before_checking_target;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Bookshopclerk_FindMatchingBook(ScriptState *pSS) {
    enum {
        Greeting = 1 << 0,
        InsideRoom = 1 << 1,
        WaitingForDeparture = 1 << 2,
        OnStaircase = 1 << 3,
        Upstairs = 1 << 4,
        Warning = 1 << 5
    };
    typedef struct {
        LocalVarEntry header;
        REF matchingBook;
        volatile REF item;
        volatile REF candidate;
    } BookMatchFrame;
    typedef char check_book_match_frame[(sizeof(void *) != 4 || sizeof(BookMatchFrame) == 0x20) ? 1 : -1];
    BookMatchFrame *pFrame = (BookMatchFrame *)__ob_rt_frame(pSS);
    const M06_M06_Bookshopclerk_Variables *clerk = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->candidate = pFrame->item;
        if (ScriptImports.Zgeom__Getdistancetoitem(pFrame->candidate, clerk->firstBook) == 0.0f) {
            pFrame->matchingBook = clerk->firstBook;
        } else if (ScriptImports.Zgeom__Getdistancetoitem(pFrame->candidate, clerk->secondBook) == 0.0f) {
            pFrame->matchingBook = clerk->secondBook;
        } else if (ScriptImports.Zgeom__Getdistancetoitem(pFrame->candidate, clerk->thirdBook) == 0.0f) {
            pFrame->matchingBook = clerk->thirdBook;
        } else {
            pFrame->matchingBook = 0;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Bookshopclerk_WelcomeHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Bookshopclerk_WelcomeHitmanState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    M06_M06_Bookshopclerk_WatchTargetForDuration_Frame M06_M06_Bookshopclerk_WatchTargetForDuration;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Bookshopclerk_WelcomeHitmanState_run_Children;

f32 M06_M06_Bookshopclerk_WelcomeHitmanState_run(ScriptState *pSS) {
    enum {
        Greeting = 1 << 0,
        InsideRoom = 1 << 1,
        WaitingForDeparture = 1 << 2,
        OnStaircase = 1 << 3,
        Upstairs = 1 << 4,
        Warning = 1 << 5
    };
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 distance;
        REF target;
        sptr mode;
    } ApproachArguments;
    typedef char check_approach_arguments[(sizeof(void *) != 4 || sizeof(ApproachArguments) == 0x24) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Bookshopclerk_WelcomeHitmanState_run_Frame *frame = (M06_M06_Bookshopclerk_WelcomeHitmanState_run_Frame *)pFrame;
    M06_M06_Bookshopclerk_Variables *clerk = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M06_M06_Bookshopclerk_WelcomeHitmanState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Bookshopclerk_WelcomeHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        ApproachArguments *approach = (ApproachArguments *)pFrame->m_pNextVariables;
        {
            Alllevels_Basefunc_FollowObjectWalking_Frame *args = (Alllevels_Basefunc_FollowObjectWalking_Frame *)approach;
            args->stopDistance = -150.0f;
            args->target = Alllevels_Perceptionconverter_savedHitman;
        }
        approach->mode = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectWalking_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *wait;
        frame->approachResult = ((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/BookshopClerkWelcomesHM/M06_BCWHM_01BookClerk");
        wait = (volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *)pFrame->m_pNextVariables;
        clerk->idleState = &M06_M06_Bookshopclerk_SpeakFirstIdleLineState;
        wait->target = Alllevels_Perceptionconverter_savedHitman;
        wait->delay = 20.0f;
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Bookshopclerk_WatchTargetForDuration_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (clerk->idleState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = clerk->idleState;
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

typedef union {
    M06_M06_Bookshopclerk_WatchTargetForDuration_Frame M06_M06_Bookshopclerk_WatchTargetForDuration;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Bookshopclerk_SpeakFirstIdleLineState_run_Children;

f32 M06_M06_Bookshopclerk_SpeakFirstIdleLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *idleState2;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Bookshopclerk_SpeakFirstIdleLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Bookshopclerk_SpeakFirstIdleLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/BookShopClerkIdles/M06_BSCI_01BookClerk");
        {
            M06_M06_Bookshopclerk_Variables *clerk = pScriptVariables;
            volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *arguments = (volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *)pFrame->m_pNextVariables;
            clerk->idleState = &M06_M06_Bookshopclerk_SpeakSecondIdleLineState;
            arguments->target = Alllevels_Perceptionconverter_savedHitman;
            arguments->delay = 20.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Bookshopclerk_WatchTargetForDuration_fc);
        return SC_CONTINUE;
    case 2:
        idleState2 = pScriptVariables->idleState;
        if (idleState2 != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState2;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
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
    M06_M06_Bookshopclerk_WatchTargetForDuration_Frame M06_M06_Bookshopclerk_WatchTargetForDuration;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Bookshopclerk_SpeakSecondIdleLineState_run_Children;

f32 M06_M06_Bookshopclerk_SpeakSecondIdleLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *idleState2;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Bookshopclerk_SpeakSecondIdleLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Bookshopclerk_SpeakSecondIdleLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/BookShopClerkIdles/M06_BSCI_02BookClerk");
        {
            M06_M06_Bookshopclerk_Variables *clerk = pScriptVariables;
            volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *arguments = (volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *)pFrame->m_pNextVariables;
            clerk->idleState = &M06_M06_Bookshopclerk_SpeakThirdIdleLineState;
            arguments->target = Alllevels_Perceptionconverter_savedHitman;
            arguments->delay = 20.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Bookshopclerk_WatchTargetForDuration_fc);
        return SC_CONTINUE;
    case 2:
        idleState2 = pScriptVariables->idleState;
        if (idleState2 != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState2;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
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
    M06_M06_Bookshopclerk_WatchTargetForDuration_Frame M06_M06_Bookshopclerk_WatchTargetForDuration;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Bookshopclerk_SpeakThirdIdleLineState_run_Children;

f32 M06_M06_Bookshopclerk_SpeakThirdIdleLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *idleState2;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Bookshopclerk_SpeakThirdIdleLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Bookshopclerk_SpeakThirdIdleLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/BookShopClerkIdles/M06_BSCI_03BookClerk");
        {
            M06_M06_Bookshopclerk_Variables *clerk = pScriptVariables;
            volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *arguments = (volatile M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *)pFrame->m_pNextVariables;
            clerk->idleState = &Alllevels_Basefunc_FollowPathState;
            arguments->target = Alllevels_Perceptionconverter_savedHitman;
            arguments->delay = 20.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Bookshopclerk_WatchTargetForDuration_fc);
        return SC_CONTINUE;
    case 2:
        idleState2 = pScriptVariables->idleState;
        if (idleState2 != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState2;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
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
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame Alllevels_Basefunc_SendDelayedMessageInFork;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Bookshopclerk_SendDelayedMessageState_run_Children;

f32 M06_M06_Bookshopclerk_SendDelayedMessageState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame *frame;
    volatile M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame *vframe;
    LocalVarEntry *next;
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame *next2;
    LocalVarEntry *child;
    const STATECONTROLLER *idleState2;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame *)pFrame;
    vframe = (volatile M06_M06_Bookshopclerk_SendDelayedMessageState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Bookshopclerk_SendDelayedMessageState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Bookshopclerk_SendDelayedMessageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->delayedMessageSent = 1;
        pScriptVariables->greeting = 0;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        vframe->messageData = 0;
        next2 = (Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables;
        vframe->message = MSG_m06_bookshopclerk_hitmanisgone;
        ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next2)->target = pSS->m_rThis;
        *(volatile s32 *)&next2->event.zmsg = *(volatile s32 *)&frame->message;
        *(volatile sptr *)&next2->event.pData = (sptr)vframe->messageData;
        ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next2)->delay = 5.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        idleState2 = pScriptVariables->idleState;
        vframe->sendResult = (sptr)((Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next)->result;
        if (idleState2 != NULL) {
            *(uptr *)&((ScriptStateChangeArguments *)next)->target = (uptr)idleState2;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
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

void M06_M06_Bookshopclerk_Imports(ScriptState *pSS) {
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->firstBook, sizeof(pScriptVariables->firstBook));
    SF.Input(&pScriptVariables->secondBook, sizeof(pScriptVariables->secondBook));
    SF.Input(&pScriptVariables->thirdBook, sizeof(pScriptVariables->thirdBook));
    SF.Input(&pScriptVariables->shelveBook1, sizeof(pScriptVariables->shelveBook1));
    SF.Input(&pScriptVariables->shelveBook2, sizeof(pScriptVariables->shelveBook2));
    SF.Input(&pScriptVariables->shelveBook3, sizeof(pScriptVariables->shelveBook3));
    SF.Input(&pScriptVariables->shelveBook4, sizeof(pScriptVariables->shelveBook4));
    SF.Input(&pScriptVariables->shelveBook5, sizeof(pScriptVariables->shelveBook5));
    SF.Input(&pScriptVariables->staircaseArea, sizeof(pScriptVariables->staircaseArea));
    SF.Input(&pScriptVariables->upstairsArea, sizeof(pScriptVariables->upstairsArea));
    SF.Input(&pScriptVariables->exitArea, sizeof(pScriptVariables->exitArea));
    SF.Input(&pScriptVariables->postWarningWaypoint, sizeof(pScriptVariables->postWarningWaypoint));
    SF.Input(&pScriptVariables->commandTarget, sizeof(pScriptVariables->commandTarget));
}

void M06_M06_Bookshopclerk_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { REF area; } AreaEvent;
    enum {
        Greeting = 1 << 0,
        InsideRoom = 1 << 1,
        WaitingForDeparture = 1 << 2,
        OnStaircase = 1 << 3,
        Upstairs = 1 << 4,
        Warning = 1 << 5
    };
    M06_M06_Bookshopclerk_Variables *clerk = pSS->m_pScriptVariables;
    const AreaEvent *event = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (event->area == clerk->staircaseArea) {
        clerk->onStaircase = 1;
    } else if (event->area == clerk->upstairsArea) {
        clerk->upstairs = 1;
    } else if (event->area == clerk->exitArea && (clerk->clerkFlags & Greeting)) {
        ((ScriptStateChangeArguments *)frame)->target = &M06_M06_Bookshopclerk_SendDelayedMessageState;
        __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M06_M06_Bookshopclerk_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { REF area; } AreaEvent;
    enum {
        Greeting = 1 << 0,
        InsideRoom = 1 << 1,
        WaitingForDeparture = 1 << 2,
        OnStaircase = 1 << 3,
        Upstairs = 1 << 4,
        Warning = 1 << 5
    };
    M06_M06_Bookshopclerk_Variables *clerk = pSS->m_pScriptVariables;
    const AreaEvent *event = pData;

    if (event->area == clerk->staircaseArea) {
        if (!(clerk->clerkFlags & Upstairs)) {
            clerk->onStaircase = 0;
        }
    } else if (event->area == clerk->upstairsArea) {
        clerk->upstairs = 0;
    }
}

void M06_M06_Bookshopclerk_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideRoom = 1;
}

void M06_M06_Bookshopclerk_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideRoom = 0;
}

void M06_M06_Bookshopclerk_on_m06_bookshopclerk_hitmanisgone(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->delayedMessageSent = 0;
}

void M06_M06_Bookshopclerk_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    enum {
        Greeting = 1 << 0,
        InsideRoom = 1 << 1,
        WaitingForDeparture = 1 << 2,
        OnStaircase = 1 << 3,
        Upstairs = 1 << 4,
        Warning = 1 << 5
    };
    M06_M06_Bookshopclerk_Variables *clerk = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_HitmanVisible && !(clerk->clerkFlags & WaitingForDeparture)) {
        if (!(clerk->clerkFlags & Greeting) && (clerk->clerkFlags & InsideRoom)) {
            clerk->greeting = 1;
            ((ScriptStateChangeArguments *)frame)->target = &M06_M06_Bookshopclerk_WelcomeHitmanState;
            __ob_rt_call_state(pSS, frame, 5, &__ob_rt_change_state);
        }
        if ((clerk->clerkFlags & OnStaircase) && !(clerk->clerkFlags & Warning)) {
            ((ScriptStateChangeArguments *)frame)->target = &M06_M06_Bookshopclerk_WarnAboutStaircaseState;
            __ob_rt_call_state(pSS, frame, 6, &__ob_rt_change_state);
        } else if (ScriptImports.Item__Getowner(clerk->firstBook) == Alllevels_Perceptionconverter_savedHitman ||
            ScriptImports.Item__Getowner(clerk->secondBook) == Alllevels_Perceptionconverter_savedHitman ||
            ScriptImports.Item__Getowner(clerk->thirdBook) == Alllevels_Perceptionconverter_savedHitman) {
            ((ScriptStateChangeArguments *)frame)->target = &M06_M06_Bookshopclerk_WalkToHitmanState;
            __ob_rt_call_state(pSS, frame, 7, &__ob_rt_change_state);
        }
    } else {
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
    SF.Free(frame);
}

void M06_M06_Bookshopclerk_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->shelf = payload->event;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Bookshopclerk_ShelveBooksState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

f32 M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_Frame *frame;
    const volatile M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_Frame *vframe;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M06_M06_Bookshopclerk_AdjustSoundPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.source == Alllevels_Perceptionconverter_savedHitman && (pScriptVariables->clerkFlags & 4)) {
            frame->result = 0;
            break;
        }
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_Frame *vframe;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M06_M06_Bookshopclerk_AdjustFinalPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.source == Alllevels_Perceptionconverter_savedHitman && (pScriptVariables->clerkFlags & 4)) {
            frame->result = 0;
            break;
        }
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

void M06_M06_Bookshopclerk_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M06_M06_Bookshopclerk_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_checkinsideroomenter:
        M06_M06_Bookshopclerk_on_checkinsideroomenter(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M06_M06_Bookshopclerk_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_perception:
        M06_M06_Bookshopclerk_on_perception(pSS, msg, pData);
        return;
    case MSG_m06_bookshopclerk_hitmanisgone:
        M06_M06_Bookshopclerk_on_m06_bookshopclerk_hitmanisgone(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M06_M06_Bookshopclerk_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_checkinsideroomleave:
        M06_M06_Bookshopclerk_on_checkinsideroomleave(pSS, msg, pData);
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
    M06_M06_Bookshopclerk_ShelveBook_Frame M06_M06_Bookshopclerk_ShelveBook;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Bookshopclerk_ShelveBooksState_run_Children;

f32 M06_M06_Bookshopclerk_ShelveBooksState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M06_M06_Bookshopclerk_ShelveBooksState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Bookshopclerk_Variables *clerk = pSS->m_pScriptVariables;
    const STATECONTROLLER *nextState;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        switch (clerk->shelf) {
        case 1:
            ((M06_M06_Bookshopclerk_ShelveBook_Frame *)pFrame->m_pNextVariables)->book = clerk->shelveBook1;
            __ob_rt_call(pSS, pFrame, 2, &M06_M06_Bookshopclerk_ShelveBook_fc);
            return SC_CONTINUE;
        case 2:
            ((M06_M06_Bookshopclerk_ShelveBook_Frame *)pFrame->m_pNextVariables)->book = clerk->shelveBook2;
            __ob_rt_call(pSS, pFrame, 3, &M06_M06_Bookshopclerk_ShelveBook_fc);
            return SC_CONTINUE;
        case 3:
            ((M06_M06_Bookshopclerk_ShelveBook_Frame *)pFrame->m_pNextVariables)->book = clerk->shelveBook3;
            __ob_rt_call(pSS, pFrame, 4, &M06_M06_Bookshopclerk_ShelveBook_fc);
            return SC_CONTINUE;
        case 4:
            ((M06_M06_Bookshopclerk_ShelveBook_Frame *)pFrame->m_pNextVariables)->book = clerk->shelveBook4;
            __ob_rt_call(pSS, pFrame, 5, &M06_M06_Bookshopclerk_ShelveBook_fc);
            return SC_CONTINUE;
        case 5:
            ((M06_M06_Bookshopclerk_ShelveBook_Frame *)pFrame->m_pNextVariables)->book = clerk->shelveBook5;
            __ob_rt_call(pSS, pFrame, 6, &M06_M06_Bookshopclerk_ShelveBook_fc);
            return SC_CONTINUE;
        }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        nextState = clerk->idleState;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M06_M06_Bookshopclerk_FindMatchingBook_Frame M06_M06_Bookshopclerk_FindMatchingBook;
} M06_M06_Bookshopclerk_ShelveBook_Children;

f32 M06_M06_Bookshopclerk_ShelveBook(ScriptState *pSS) {
    enum {
        Greeting = 1 << 0,
        InsideRoom = 1 << 1,
        WaitingForDeparture = 1 << 2,
        OnStaircase = 1 << 3,
        Upstairs = 1 << 4,
        Warning = 1 << 5
    };
    typedef struct {
        LocalVarEntry header;
        REF book;
        u8 turnedToShelfBook : 1;
        u8 lookedAtShelfBook : 1;
        u8 turnedToBook : 1;
        u8 : 5;
        REF matchingBook;
        REF shelfBook;
        REF heldItem;
    } ShelveFrame;
    typedef struct {
        LocalVarEntry header;
        u8 result : 1;
        u8 : 7;
    } ResultFrame;
    typedef struct {
        LocalVarEntry header;
        REF matchingBook;
        REF item;
    } BookMatchArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 waitForTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        uptr object;
    } LookArguments;
    typedef struct {
        LocalVarEntry header;
        u8 copyDirection : 1;
        u8 : 7;
        REF object;
        REF destination;
    } PlaceArguments;
    typedef char check_shelve_frame[(sizeof(void *) != 4 || sizeof(ShelveFrame) == 0x28) ? 1 : -1];
    typedef char check_place_arguments[(sizeof(void *) != 4 || sizeof(PlaceArguments) == 0x20) ? 1 : -1];
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile ShelveFrame *shelve = (volatile ShelveFrame *)pFrame;
    const M06_M06_Bookshopclerk_Variables *clerk = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M06_M06_Bookshopclerk_ShelveBook_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Bookshopclerk_ShelveBook_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((BookMatchArguments *)pFrame->m_pNextVariables)->item = shelve->book;
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Bookshopclerk_FindMatchingBook_fc);
        return SC_CONTINUE;
    case 2:
        shelve->matchingBook = ((volatile BookMatchArguments *)pFrame->m_pNextVariables)->matchingBook;
        shelve->shelfBook = shelve->matchingBook;
        shelve->heldItem = ScriptImports.Item__Getlhanditem(pSS->m_rThis);
        if (shelve->shelfBook != 0) {
            if (shelve->heldItem == 0) {
                ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = shelve->shelfBook;
                ((volatile TurnArguments *)pFrame->m_pNextVariables)->waitForTurn = 0;
                ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
        } else if (shelve->heldItem != 0) {
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = shelve->book;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->waitForTurn = 0;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        shelve->turnedToShelfBook = ((ResultFrame *)pFrame->m_pNextVariables)->result;
        ((volatile AnimationArguments *)pFrame->m_pNextVariables)->clip = clerk->sortingBooks;
        ((volatile AnimationArguments *)pFrame->m_pNextVariables)->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((LookArguments *)pFrame->m_pNextVariables)->object = shelve->shelfBook;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 5:
        shelve->lookedAtShelfBook = ((ResultFrame *)pFrame->m_pNextVariables)->result;
        break;
    case 6:
        shelve->turnedToBook = ((ResultFrame *)pFrame->m_pNextVariables)->result;
        ((volatile AnimationArguments *)pFrame->m_pNextVariables)->clip = clerk->sortingBooks;
        ((volatile AnimationArguments *)pFrame->m_pNextVariables)->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7: {
        volatile PlaceArguments *place = (volatile PlaceArguments *)pFrame->m_pNextVariables;
        place->object = shelve->heldItem;
        place->destination = shelve->book;
        place->copyDirection = 1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Bookshopclerk_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Bookshopclerk_root_enter_fc);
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

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_Children;

f32 M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_Frame *frame;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *child;
    M06_M06_Bookshopclerk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Bookshopclerk_RunToWaypointAfterWarningState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->postWarningWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(pScriptVariables->commandTarget, MSG_m06_bookshopclerk_gethelp, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Bookshopclerk_StandIdleState;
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

f32 M06_M06_Bookshopclerk_StandIdleState_run(ScriptState *pSS) {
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
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M06_M06_Bookshopclerk_WatchTargetForDuration_Frame M06_M06_Bookshopclerk_WatchTargetForDuration;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_Children;

f32 M06_M06_Bookshopclerk_WarnAboutStaircaseState_run(ScriptState *pSS) {
    enum { OnStaircase = 1 << 3,
        ChildFrameSize = sizeof(M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_Children),
        RepeatedWarning = 2 };
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        f32 timeLimit;
        f32 distance;
        REF target;
        sptr mode;
    } TimedApproachArguments;
    typedef char check_timed_approach_arguments[(sizeof(void *) != 4 || sizeof(TimedApproachArguments) == 0x28) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_Frame *frame = (M06_M06_Bookshopclerk_WarnAboutStaircaseState_run_Frame *)pFrame;
    M06_M06_Bookshopclerk_Variables *clerk = pSS->m_pScriptVariables;
    const STATECONTROLLER *nextState;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        TimedApproachArguments *approach;
        clerk->warning = 1;
        clerk->staircaseWarnings++;
        approach = (TimedApproachArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_FollowObjectRunning_Frame *vargs = (volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)approach;
            vargs->target = Alllevels_Perceptionconverter_savedHitman;
            vargs->stopDistance = -150.0f;
        }
        approach->mode = 0;
        ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)approach)->angleTol = 20.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->approachResult = ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)child)->result;
        if (clerk->staircaseWarnings < RepeatedWarning) {
            M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *wait;
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/BookshopClerkWarnsStaircase/M06_BCWS_01BookClerk");
            wait = (M06_M06_Bookshopclerk_WatchTargetForDuration_Frame *)pFrame->m_pNextVariables;
            wait->target = Alllevels_Perceptionconverter_savedHitman;
            wait->delay = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, &M06_M06_Bookshopclerk_WatchTargetForDuration_fc);
            return SC_CONTINUE;
        }
        ((Alllevels_Human_PlaySpeechLine_Frame *)child)->line = "/M06/Oneliners/BookshopClerkWarnsStaircase/M06_BCWS_02BookClerk";
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (clerk->clerkFlags & OnStaircase) {
            ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M06/Oneliners/BookshopClerkWarnsStaircase/M06_BCWS_02BookClerk";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 5:
        nextState = clerk->idleState;
        clerk->warning = 0;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 6:
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)child)->target = &M06_M06_Bookshopclerk_RunToWaypointAfterWarningState;
        frame->warningResult = ((Alllevels_Human_PlaySpeechLine_Frame *)child)->result;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 7: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)child)->target = &M06_M06_Bookshopclerk_RunToWaypointAfterWarningState;
        frame->repeatedWarningResult = ((Alllevels_Human_PlaySpeechLine_Frame *)child)->result;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M06_M06_Bookshopclerk_StaticImports(ScriptState *pSS) {
}

void M06_M06_Bookshopclerk_Initialize(void) {
}

f32 M06_M06_Bookshopclerk_WalkToHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Bookshopclerk_WalkToHitmanState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Bookshopclerk_WalkToHitmanState_run_Frame *)pFrame;
resume:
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
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->target = (s32)Alllevels_Perceptionconverter_savedHitman;
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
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

void M06_M06_Bookshopclerk_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Bookshopclerk_UnpackStaticResources(ScriptState *pSS) {
}
