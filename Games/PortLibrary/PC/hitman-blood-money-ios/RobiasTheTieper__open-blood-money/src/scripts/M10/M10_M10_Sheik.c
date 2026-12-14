#include "openblood/decompiled.h"
#include "M10_M10_Levelcontrol.h"
#include "Alllevels/Civilian.h"

#define M10_M10_SHEIK_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 sheikFlags; \
        struct { \
            u8 africanDialogStarted : 1; \
            u8 flag290_1 : 1; \
            u8 hitmanEnteredArea : 1; \
            u8 isSeated : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 ringSound; \
    s32 firstSuit; \
    REF cameraAnchor; \
    s32 lookAt; \
    REF importedRef2A4; \
    REF cameraTarget; \
    REF phoneItem; \
    s32 secondSuit; \
    REF levelControl; \
    REF target3; \
    s32 suitcaseItem; \
    REF unpickableItem; \
    REF firstWaypoint; \
    REF importedRef2C8; \
    REF importedRef2CC; \
    REF talkPos; \
    REF importedRef2D4; \
    REF meetingWaypoint; \
    REF seat; \
    s32 seatAnchor; \
    REF ringTemplate; \
    const STATECONTROLLER *nextState2; \
    REF levelControl2; \
    REF afrikaaner; \
    REF firstBodyguard; \
    REF secondBodyguard; \
    REF thirdBodyguard; \
    REF dialogTarget; \
    u16 clapAnim; \
    anim putPhoneAnim; \
    anim pullPhoneAnim; \
    anim idlePhoneAnim; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    bodyguard; \
    REF positionSource;

typedef struct {
    M10_M10_SHEIK_VARIABLES
} M10_M10_Sheik_Variables;
typedef char check_m10_m10_sheik_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_Variables) == 0x314) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 actorPosition;
} M10_M10_Sheik_HitmanAsAfricanDialogState_run_Frame;
typedef char check_m10_m10_sheik_hitmanasafricandialogstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_HitmanAsAfricanDialogState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 landing;
    anim clip;
    u8 unknown1E[2];
    REF anchor;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame;
typedef char check_m10_m10_sheik_playinterpolatedanimationfromanchor_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *state;
} M10_M10_Sheik_SetIdleState_Frame;
typedef char check_m10_m10_sheik_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_SetIdleState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[3];
    ScriptArgumentWord moveResult;
} M10_M10_Sheik_WalkToSeatAndSitDown_Frame;
typedef char check_m10_m10_sheik_walktoseatandsitdown_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_WalkToSeatAndSitDown_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZMSG zmsg;
    u8 unknown16[2];
    void *pData;
    ePerceptionType type;
    f32 unknown20;
    u8 unknown24[12];
    REF unknown30;
    eInterestlevel level;
    ScriptReference dress;
    f32 time;
    ePerceptionInfo info;
} M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_Frame;
typedef char check_m10_m10_sheik_warnhitmannotwelcomestate_enter_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 currenthitmansuit;
    u32 suitcaseinhitmanshand;
} M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame;
typedef char check_m10_m10_sheik_checkhitmanenteredwithsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Sheik_IsObjectInsideBox_Frame;
typedef char check_m10_m10_sheik_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Sheik_RandomIntInRange_Frame;
typedef char check_m10_m10_sheik_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Sheik_MeetingInProgressDialogueState_run_Frame;
typedef char check_m10_m10_sheik_meetinginprogressdialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_MeetingInProgressDialogueState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnRes : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 endTime;
} M10_M10_Sheik_StandUpAndTurnToHitmanState_run_Frame;
typedef char check_m10_m10_sheik_standupandturntohitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_StandUpAndTurnToHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
    s32 secondCallResult;
} M10_M10_Sheik_SpeakMeetingLinesState_run_Frame;
typedef char check_m10_m10_sheik_speakmeetinglinesstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_SpeakMeetingLinesState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *callResult;
} M10_M10_Sheik_SpeakToBodyguardState_run_Frame;
typedef char check_m10_m10_sheik_speaktobodyguardstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_SpeakToBodyguardState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 unequipRes : 1;
            u8 equipRes : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 speech2Res;
    s32 speech1Res;
    u8 unknown20[4];
} M10_M10_Sheik_AnswerPhoneCallState_run_Frame;
typedef char check_m10_m10_sheik_answerphonecallstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_AnswerPhoneCallState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *callResult;
} M10_M10_Sheik_WalkToFirstWaypointState_run_Frame;
typedef char check_m10_m10_sheik_walktofirstwaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_WalkToFirstWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *callResult;
} M10_M10_Sheik_ArriveAtMeetingState_run_Frame;
typedef char check_m10_m10_sheik_arriveatmeetingstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_ArriveAtMeetingState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Sheik_MeetAfrikaanerState_run_Frame;
typedef char check_m10_m10_sheik_meetafrikaanerstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_MeetAfrikaanerState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const STATECONTROLLER Alllevels_Civilian_TurnToFaceDisturbanceState;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_FindSitDownPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_FireWeaponWithPrecision_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AimAtTargetOrPosition_fc;
extern const STATECONTROLLER Alllevels_Human_FleeFromThreatState;
extern const FUNCTIONCONTROLLER Alllevels_Human_GetAimDelay_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartWalkingToCar_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ExitCar_fc;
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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Sit_GetUpFront;
extern anim Alllevels_Human_savedAnim_Sit_SitDownFront;
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_WarnHitmanNotWelcomeState_run_fc;
const STATECONTROLLER M10_M10_Sheik_WarnHitmanNotWelcomeState;
const FUNCTIONCONTROLLER M10_M10_Sheik_WalkToFirstWaypointState_run_fc;
const STATECONTROLLER M10_M10_Sheik_WalkToFirstWaypointState;
const FUNCTIONCONTROLLER M10_M10_Sheik_ArriveAtMeetingState_run_fc;
const STATECONTROLLER M10_M10_Sheik_ArriveAtMeetingState;
const FUNCTIONCONTROLLER M10_M10_Sheik_StartIdleState_run_fc;
const STATECONTROLLER M10_M10_Sheik_StartIdleState;
const FUNCTIONCONTROLLER M10_M10_Sheik_EnterCarState_run_fc;
const STATECONTROLLER M10_M10_Sheik_EnterCarState;
const FUNCTIONCONTROLLER M10_M10_Sheik_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_ReportDnaOkState_run_fc;
const STATECONTROLLER M10_M10_Sheik_ReportDnaOkState;
const FUNCTIONCONTROLLER M10_M10_Sheik_MeetAfrikaanerState_run_fc;
const STATECONTROLLER M10_M10_Sheik_MeetAfrikaanerState;
const STATECONTROLLER M10_M10_Sheik_state7;
const FUNCTIONCONTROLLER M10_M10_Sheik_GoToSeatsState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_GoToSeatsState_run_fc;
const STATECONTROLLER M10_M10_Sheik_GoToSeatsState;
const FUNCTIONCONTROLLER M10_M10_Sheik_MeetingInProgressDialogueState_run_fc;
const STATECONTROLLER M10_M10_Sheik_MeetingInProgressDialogueState;
const FUNCTIONCONTROLLER M10_M10_Sheik_SeatedWaitingState_run_fc;
const STATECONTROLLER M10_M10_Sheik_SeatedWaitingState;
const FUNCTIONCONTROLLER M10_M10_Sheik_HitmanAsAfricanDialogState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_HitmanAsAfricanDialogState_run_fc;
const STATECONTROLLER M10_M10_Sheik_HitmanAsAfricanDialogState;
const FUNCTIONCONTROLLER M10_M10_Sheik_ReceiveHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_ThreatResponseState_run_fc;
const STATECONTROLLER M10_M10_Sheik_ThreatResponseState;
const FUNCTIONCONTROLLER M10_M10_Sheik_StandUpAndTurnToHitmanState_run_fc;
const STATECONTROLLER M10_M10_Sheik_StandUpAndTurnToHitmanState;
const FUNCTIONCONTROLLER M10_M10_Sheik_ReceiveHitmanState_run_fc;
const STATECONTROLLER M10_M10_Sheik_ReceiveHitmanState;
const FUNCTIONCONTROLLER M10_M10_Sheik_MeetingWithHitmanDialogState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_MeetingWithHitmanDialogState_run_fc;
const STATECONTROLLER M10_M10_Sheik_MeetingWithHitmanDialogState;
const FUNCTIONCONTROLLER M10_M10_Sheik_SpeakMeetingLinesState_run_fc;
const STATECONTROLLER M10_M10_Sheik_SpeakMeetingLinesState;
const FUNCTIONCONTROLLER M10_M10_Sheik_CourierOnHisWayState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_CourierOnHisWayState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_CourierOnHisWayState_run_fc;
const STATECONTROLLER M10_M10_Sheik_CourierOnHisWayState;
const FUNCTIONCONTROLLER M10_M10_Sheik_SpeakToBodyguardState_run_fc;
const STATECONTROLLER M10_M10_Sheik_SpeakToBodyguardState;
const FUNCTIONCONTROLLER M10_M10_Sheik_SetCourierIdleState_run_fc;
const STATECONTROLLER M10_M10_Sheik_SetCourierIdleState;
const FUNCTIONCONTROLLER M10_M10_Sheik_HandleDeath_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_root_run_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_AnswerPhoneCallState_run_fc;
const STATECONTROLLER M10_M10_Sheik_AnswerPhoneCallState;
const FUNCTIONCONTROLLER M10_M10_Sheik_TriggerFakeCall_fc;
const STATECONTROLLER M10_M10_Sheik_root;
const FUNCTIONCONTROLLER M10_M10_Sheik_SetIdleState_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_WalkToSeatAndSitDown_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_RideInCarState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_RideInCarState_run_fc;
const STATECONTROLLER M10_M10_Sheik_RideInCarState;
const FUNCTIONCONTROLLER M10_M10_Sheik_PassengerArrivedState_run_fc;
const STATECONTROLLER M10_M10_Sheik_PassengerArrivedState;
const FUNCTIONCONTROLLER M10_M10_Sheik_StandUpFromSeat_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_IdleAfterDnaOkState_run_fc;
const STATECONTROLLER M10_M10_Sheik_IdleAfterDnaOkState;
const FUNCTIONCONTROLLER M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Sheik_WatchForHitmanWithSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Sheik_WatchForHitmanWithSuitcaseState;
f32 M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor(ScriptState *pSS);
f32 M10_M10_Sheik_root_enter(ScriptState *pSS);
f32 M10_M10_Sheik_WarnHitmanNotWelcomeState_enter(ScriptState *pSS);
f32 M10_M10_Sheik_WarnHitmanNotWelcomeState_run(ScriptState *pSS);
void M10_M10_Sheik_WalkToFirstWaypointState_on_m10_dialogbegins(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_WalkToFirstWaypointState_run(ScriptState *pSS);
f32 M10_M10_Sheik_ArriveAtMeetingState_run(ScriptState *pSS);
void M10_M10_Sheik_WalkToFirstWaypointState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_StartIdleState_run(ScriptState *pSS);
void M10_M10_Sheik_Imports(ScriptState *pSS);
void M10_M10_Sheik_EnterCarState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_EnterCarState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_EnterCarState_run(ScriptState *pSS);
f32 M10_M10_Sheik_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Sheik_IsObjectInsideBox(ScriptState *pSS);
void M10_M10_Sheik_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_ReportDnaOkState_run(ScriptState *pSS);
f32 M10_M10_Sheik_MeetAfrikaanerState_run(ScriptState *pSS);
f32 M10_M10_Sheik_GoToSeatsState_enter(ScriptState *pSS);
f32 M10_M10_Sheik_GoToSeatsState_run(ScriptState *pSS);
f32 M10_M10_Sheik_MeetingInProgressDialogueState_run(ScriptState *pSS);
void M10_M10_Sheik_SeatedWaitingState_on_m10_fakecall(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_SeatedWaitingState_on_m10_suitcase_dna_checked(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_SeatedWaitingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_SeatedWaitingState_run(ScriptState *pSS);
f32 M10_M10_Sheik_HitmanAsAfricanDialogState_destroy(ScriptState *pSS);
f32 M10_M10_Sheik_HitmanAsAfricanDialogState_run(ScriptState *pSS);
f32 M10_M10_Sheik_ReceiveHitmanState_destroy(ScriptState *pSS);
f32 M10_M10_Sheik_ThreatResponseState_run(ScriptState *pSS);
f32 M10_M10_Sheik_StandUpAndTurnToHitmanState_run(ScriptState *pSS);
void M10_M10_Sheik_HitmanAsAfricanDialogState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_HitmanAsAfricanDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_ReceiveHitmanState_run(ScriptState *pSS);
f32 M10_M10_Sheik_MeetingWithHitmanDialogState_destroy(ScriptState *pSS);
f32 M10_M10_Sheik_MeetingWithHitmanDialogState_run(ScriptState *pSS);
f32 M10_M10_Sheik_SpeakMeetingLinesState_run(ScriptState *pSS);
f32 M10_M10_Sheik_CourierOnHisWayState_enter(ScriptState *pSS);
f32 M10_M10_Sheik_CourierOnHisWayState_destroy(ScriptState *pSS);
f32 M10_M10_Sheik_CourierOnHisWayState_run(ScriptState *pSS);
f32 M10_M10_Sheik_SpeakToBodyguardState_run(ScriptState *pSS);
void M10_M10_Sheik_SpeakMeetingLinesState_on_m10_courierarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_SpeakMeetingLinesState_on_m10_fakecall(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_SpeakMeetingLinesState_on_m10_suitcase_dna_checked(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_SpeakMeetingLinesState_on_m10_suitcase_dna_checked_bad(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_SpeakMeetingLinesState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_SetCourierIdleState_run(ScriptState *pSS);
f32 M10_M10_Sheik_HandleDeath(ScriptState *pSS);
void M10_M10_Sheik_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_root_run(ScriptState *pSS);
f32 M10_M10_Sheik_AnswerPhoneCallState_run(ScriptState *pSS);
f32 M10_M10_Sheik_TriggerFakeCall(ScriptState *pSS);
void M10_M10_Sheik_StaticImports(ScriptState *pSS);
void M10_M10_Sheik_Initialize(void);
f32 M10_M10_Sheik_SetIdleState(ScriptState *pSS);
f32 M10_M10_Sheik_WalkToSeatAndSitDown(ScriptState *pSS);
f32 M10_M10_Sheik_RideInCarState_enter(ScriptState *pSS);
void M10_M10_Sheik_RideInCarState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_RideInCarState_on_evm10_showeventcam(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_RideInCarState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_RideInCarState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_RideInCarState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_RideInCarState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_RideInCarState_run(ScriptState *pSS);
f32 M10_M10_Sheik_PassengerArrivedState_run(ScriptState *pSS);
f32 M10_M10_Sheik_StandUpFromSeat(ScriptState *pSS);
void M10_M10_Sheik_UnpackResources(ScriptState *pSS);
void M10_M10_Sheik_UnpackStaticResources(ScriptState *pSS);
f32 M10_M10_Sheik_IdleAfterDnaOkState_run(ScriptState *pSS);
f32 M10_M10_Sheik_CheckHitmanEnteredWithSuitcase(ScriptState *pSS);
void M10_M10_Sheik_WatchForHitmanWithSuitcaseState_on_evm10_afrikaanerarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_WatchForHitmanWithSuitcaseState_on_m10_fakecall(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Sheik_WatchForHitmanWithSuitcaseState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Sheik_WatchForHitmanWithSuitcaseState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Sheik_functions[] = {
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
    &M10_M10_Sheik_HandleDeath_fc,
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
    &M10_M10_Sheik_IsObjectInsideBox_fc,
    &M10_M10_Sheik_WalkToSeatAndSitDown_fc,
    &M10_M10_Sheik_TriggerFakeCall_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_ReactToThreateningPerception = 7
};
static const STATECONTROLLER *const M10_M10_Sheik_virtual_states[] = {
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
    &M10_M10_Sheik_RideInCarState,
    &M10_M10_Sheik_StartIdleState,
    &M10_M10_Sheik_state7,
    &M10_M10_Sheik_AnswerPhoneCallState,
    &M10_M10_Sheik_IdleAfterDnaOkState,
};
const FUNCTIONCONTROLLER M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_fc = { M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor, sizeof(M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame, directionX), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_root_enter_fc = { M10_M10_Sheik_root_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_Frame, zmsg), SC_MEMBER_END(M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_fc = { M10_M10_Sheik_WarnHitmanNotWelcomeState_enter, sizeof(M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_Frame, zmsg), M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Sheik_WarnHitmanNotWelcomeState_run_fc = { M10_M10_Sheik_WarnHitmanNotWelcomeState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_WalkToFirstWaypointState_run_fc = { M10_M10_Sheik_WalkToFirstWaypointState_run, sizeof(M10_M10_Sheik_WalkToFirstWaypointState_run_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_WalkToFirstWaypointState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_ArriveAtMeetingState_run_fc = { M10_M10_Sheik_ArriveAtMeetingState_run, sizeof(M10_M10_Sheik_ArriveAtMeetingState_run_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_ArriveAtMeetingState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_StartIdleState_run_fc = { M10_M10_Sheik_StartIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_EnterCarState_run_fc = { M10_M10_Sheik_EnterCarState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_RandomIntInRange_fc = { M10_M10_Sheik_RandomIntInRange, sizeof(M10_M10_Sheik_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_IsObjectInsideBox_fc = { M10_M10_Sheik_IsObjectInsideBox, sizeof(M10_M10_Sheik_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_ReportDnaOkState_run_fc = { M10_M10_Sheik_ReportDnaOkState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_MeetAfrikaanerState_run_fc = { M10_M10_Sheik_MeetAfrikaanerState_run, sizeof(M10_M10_Sheik_MeetAfrikaanerState_run_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_MeetAfrikaanerState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_GoToSeatsState_enter_fc = { M10_M10_Sheik_GoToSeatsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_GoToSeatsState_run_fc = { M10_M10_Sheik_GoToSeatsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_MeetingInProgressDialogueState_run_fc = { M10_M10_Sheik_MeetingInProgressDialogueState_run, sizeof(M10_M10_Sheik_MeetingInProgressDialogueState_run_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_MeetingInProgressDialogueState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_SeatedWaitingState_run_fc = { M10_M10_Sheik_SeatedWaitingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_HitmanAsAfricanDialogState_destroy_fc = { M10_M10_Sheik_HitmanAsAfricanDialogState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_HitmanAsAfricanDialogState_run_fc = { M10_M10_Sheik_HitmanAsAfricanDialogState_run, sizeof(M10_M10_Sheik_HitmanAsAfricanDialogState_run_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_HitmanAsAfricanDialogState_run_Frame, actorPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_ReceiveHitmanState_destroy_fc = { M10_M10_Sheik_ReceiveHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_ThreatResponseState_run_fc = { M10_M10_Sheik_ThreatResponseState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_StandUpAndTurnToHitmanState_run_fc = { M10_M10_Sheik_StandUpAndTurnToHitmanState_run, sizeof(M10_M10_Sheik_StandUpAndTurnToHitmanState_run_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_StandUpAndTurnToHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_ReceiveHitmanState_run_fc = { M10_M10_Sheik_ReceiveHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_MeetingWithHitmanDialogState_destroy_fc = { M10_M10_Sheik_MeetingWithHitmanDialogState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_MeetingWithHitmanDialogState_run_fc = { M10_M10_Sheik_MeetingWithHitmanDialogState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_SpeakMeetingLinesState_run_fc = { M10_M10_Sheik_SpeakMeetingLinesState_run, sizeof(M10_M10_Sheik_SpeakMeetingLinesState_run_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_SpeakMeetingLinesState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_CourierOnHisWayState_enter_fc = { M10_M10_Sheik_CourierOnHisWayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_CourierOnHisWayState_destroy_fc = { M10_M10_Sheik_CourierOnHisWayState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_CourierOnHisWayState_run_fc = { M10_M10_Sheik_CourierOnHisWayState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_SpeakToBodyguardState_run_fc = { M10_M10_Sheik_SpeakToBodyguardState_run, sizeof(M10_M10_Sheik_SpeakToBodyguardState_run_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_SpeakToBodyguardState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_SetCourierIdleState_run_fc = { M10_M10_Sheik_SetCourierIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_HandleDeath_fc = { M10_M10_Sheik_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_root_run_fc = { M10_M10_Sheik_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_AnswerPhoneCallState_run_fc = { M10_M10_Sheik_AnswerPhoneCallState_run, sizeof(M10_M10_Sheik_AnswerPhoneCallState_run_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_AnswerPhoneCallState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_TriggerFakeCall_fc = { M10_M10_Sheik_TriggerFakeCall, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Sheik_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Sheik_SetIdleState_Frame, state), SC_MEMBER_END(M10_M10_Sheik_SetIdleState_Frame, state), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Sheik_SetIdleState_fc = { M10_M10_Sheik_SetIdleState, sizeof(M10_M10_Sheik_SetIdleState_Frame), 0, M10_M10_Sheik_SetIdleState_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Sheik_WalkToSeatAndSitDown_fc = { M10_M10_Sheik_WalkToSeatAndSitDown, sizeof(M10_M10_Sheik_WalkToSeatAndSitDown_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_WalkToSeatAndSitDown_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_RideInCarState_enter_fc = { M10_M10_Sheik_RideInCarState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_RideInCarState_run_fc = { M10_M10_Sheik_RideInCarState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_PassengerArrivedState_run_fc = { M10_M10_Sheik_PassengerArrivedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_StandUpFromSeat_fc = { M10_M10_Sheik_StandUpFromSeat, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_IdleAfterDnaOkState_run_fc = { M10_M10_Sheik_IdleAfterDnaOkState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_fc = { M10_M10_Sheik_CheckHitmanEnteredWithSuitcase, sizeof(M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame, currenthitmansuit), 0 };
const FUNCTIONCONTROLLER M10_M10_Sheik_WatchForHitmanWithSuitcaseState_run_fc = { M10_M10_Sheik_WatchForHitmanWithSuitcaseState_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Sheik_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Sheik_Variables, nextState2), SC_MEMBER_END(M10_M10_Sheik_Variables, nextState2), FIXUP_END };
const STATECONTROLLER M10_M10_Sheik_root = { &M10_M10_Sheik_root_run_fc, &M10_M10_Sheik_root_enter_fc, 0, 0, M10_M10_Sheik_functions, 1, 5, &Alllevels_Civilian_root, M10_M10_Sheik_root_strings };
const STATECONTROLLER M10_M10_Sheik_WarnHitmanNotWelcomeState = { &M10_M10_Sheik_WarnHitmanNotWelcomeState_run_fc, &M10_M10_Sheik_WarnHitmanNotWelcomeState_enter_fc, 0, 0, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_WalkToFirstWaypointState = { &M10_M10_Sheik_WalkToFirstWaypointState_run_fc, 0, 0, M10_M10_Sheik_WalkToFirstWaypointState_messages, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_StartIdleState, 0 };
const STATECONTROLLER M10_M10_Sheik_ArriveAtMeetingState = { &M10_M10_Sheik_ArriveAtMeetingState_run_fc, 0, 0, M10_M10_Sheik_WalkToFirstWaypointState_messages, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_StartIdleState, 0 };
const STATECONTROLLER M10_M10_Sheik_StartIdleState = { &M10_M10_Sheik_StartIdleState_run_fc, 0, 0, M10_M10_Sheik_WalkToFirstWaypointState_messages, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_EnterCarState = { &M10_M10_Sheik_EnterCarState_run_fc, 0, 0, M10_M10_Sheik_EnterCarState_messages, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_ReportDnaOkState = { &M10_M10_Sheik_ReportDnaOkState_run_fc, 0, 0, 0, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_MeetAfrikaanerState = { &M10_M10_Sheik_MeetAfrikaanerState_run_fc, 0, 0, 0, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_state7, 0 };
const STATECONTROLLER M10_M10_Sheik_state7 = { &SuspendState_run_fc, 0, 0, 0, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_GoToSeatsState = { &M10_M10_Sheik_GoToSeatsState_run_fc, &M10_M10_Sheik_GoToSeatsState_enter_fc, 0, 0, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_state7, 0 };
const STATECONTROLLER M10_M10_Sheik_MeetingInProgressDialogueState = { &M10_M10_Sheik_MeetingInProgressDialogueState_run_fc, 0, 0, 0, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_state7, 0 };
const STATECONTROLLER M10_M10_Sheik_SeatedWaitingState = { &M10_M10_Sheik_SeatedWaitingState_run_fc, 0, 0, M10_M10_Sheik_SeatedWaitingState_messages, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_state7, 0 };
const STATECONTROLLER M10_M10_Sheik_HitmanAsAfricanDialogState = { &M10_M10_Sheik_HitmanAsAfricanDialogState_run_fc, 0, &M10_M10_Sheik_HitmanAsAfricanDialogState_destroy_fc, M10_M10_Sheik_HitmanAsAfricanDialogState_messages, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_ReceiveHitmanState, 0 };
const STATECONTROLLER M10_M10_Sheik_ThreatResponseState = { &M10_M10_Sheik_ThreatResponseState_run_fc, 0, 0, M10_M10_Sheik_HitmanAsAfricanDialogState_messages, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_ReceiveHitmanState, 0 };
const STATECONTROLLER M10_M10_Sheik_StandUpAndTurnToHitmanState = { &M10_M10_Sheik_StandUpAndTurnToHitmanState_run_fc, 0, 0, M10_M10_Sheik_HitmanAsAfricanDialogState_messages, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_ReceiveHitmanState, 0 };
const STATECONTROLLER M10_M10_Sheik_ReceiveHitmanState = { &M10_M10_Sheik_ReceiveHitmanState_run_fc, 0, &M10_M10_Sheik_ReceiveHitmanState_destroy_fc, M10_M10_Sheik_HitmanAsAfricanDialogState_messages, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_MeetingWithHitmanDialogState = { &M10_M10_Sheik_MeetingWithHitmanDialogState_run_fc, 0, &M10_M10_Sheik_MeetingWithHitmanDialogState_destroy_fc, M10_M10_Sheik_HitmanAsAfricanDialogState_messages, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_ReceiveHitmanState, 0 };
const STATECONTROLLER M10_M10_Sheik_SpeakMeetingLinesState = { &M10_M10_Sheik_SpeakMeetingLinesState_run_fc, 0, 0, M10_M10_Sheik_SpeakMeetingLinesState_messages, M10_M10_Sheik_functions, 4, 5, &M10_M10_Sheik_SetCourierIdleState, 0 };
const STATECONTROLLER M10_M10_Sheik_CourierOnHisWayState = { &M10_M10_Sheik_CourierOnHisWayState_run_fc, &M10_M10_Sheik_CourierOnHisWayState_enter_fc, &M10_M10_Sheik_CourierOnHisWayState_destroy_fc, M10_M10_Sheik_SpeakMeetingLinesState_messages, M10_M10_Sheik_functions, 4, 5, &M10_M10_Sheik_SetCourierIdleState, 0 };
const STATECONTROLLER M10_M10_Sheik_SpeakToBodyguardState = { &M10_M10_Sheik_SpeakToBodyguardState_run_fc, 0, 0, M10_M10_Sheik_SpeakMeetingLinesState_messages, M10_M10_Sheik_functions, 4, 5, &M10_M10_Sheik_SetCourierIdleState, 0 };
const STATECONTROLLER M10_M10_Sheik_SetCourierIdleState = { &M10_M10_Sheik_SetCourierIdleState_run_fc, 0, 0, M10_M10_Sheik_SpeakMeetingLinesState_messages, M10_M10_Sheik_functions, 3, 5, &M10_M10_Sheik_ReceiveHitmanState, 0 };
const STATECONTROLLER M10_M10_Sheik_AnswerPhoneCallState = { &M10_M10_Sheik_AnswerPhoneCallState_run_fc, 0, 0, 0, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_RideInCarState = { &M10_M10_Sheik_RideInCarState_run_fc, &M10_M10_Sheik_RideInCarState_enter_fc, 0, M10_M10_Sheik_RideInCarState_messages, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_PassengerArrivedState = { &M10_M10_Sheik_PassengerArrivedState_run_fc, 0, 0, 0, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_IdleAfterDnaOkState = { &M10_M10_Sheik_IdleAfterDnaOkState_run_fc, 0, 0, 0, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
const STATECONTROLLER M10_M10_Sheik_WatchForHitmanWithSuitcaseState = { &M10_M10_Sheik_WatchForHitmanWithSuitcaseState_run_fc, 0, 0, M10_M10_Sheik_WatchForHitmanWithSuitcaseState_messages, M10_M10_Sheik_functions, 2, 5, &M10_M10_Sheik_root, 0 };
static const SCRIPTIMPORT M10_M10_Sheik_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Sheik_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u8 rideFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
        };
    };
    u8 rideFlagsPad[3];
    u8 unknown4[56];
} M10_M10_Sheik_RideInCarState_Variables;
typedef char check_m10_m10_sheik_rideincarstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Sheik_RideInCarState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M10_M10_Sheik_RideInCarState_Variables rideInCarState;
    Alllevels_Civilian_StateVariables inherited;
} M10_M10_Sheik_StateVariables;

const SCRIPTCREATOR __ob_script_M10_M10_Sheik = {
    "M10_M10_Sheik",
    sizeof(M10_M10_Sheik_Variables),
    sizeof(M10_M10_Sheik_StateVariables),
    &M10_M10_Sheik_root,
    &__ob_script_Alllevels_Civilian,
    M10_M10_Sheik_virtual_states,
    M10_M10_Sheik_ProcessMessage,
    M10_M10_Sheik_Initialize,
    M10_M10_Sheik_statics,
    M10_M10_Sheik_Imports,
    M10_M10_Sheik_StaticImports,
    M10_M10_Sheik_UnpackResources,
    M10_M10_Sheik_UnpackStaticResources,
    M10_M10_Sheik_properties
};


f32 M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor(ScriptState *pSS) {
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *pFrame;
    M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *frame;
    const volatile M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *vframe;
    LocalVarEntry *child;
    v3 *direction;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *)pFrame;
    vframe = (const volatile M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *)pFrame;
    direction = (v3 *)&frame->directionX;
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
        ScriptImports.Zgeom__Getposdir(vframe->anchor, (v3 *)&frame->positionX, direction);
        ScriptImports.Math__Vneg(direction);
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->clip = vframe->clip;
        *(volatile s32 *)&next->pos.x = vframe->positionX;
        *(volatile s32 *)&next->pos.y = vframe->positionY;
        *(volatile s32 *)&next->pos.z = vframe->positionZ;
        *(volatile s32 *)&next->dir.x = vframe->directionX;
        *(volatile s32 *)&next->dir.y = vframe->directionY;
        *(volatile s32 *)&next->dir.z = vframe->directionZ;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->blendOut = vframe->landing;
        *(volatile s32 *)&next->start = 0;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = vframe->playbackMode;
        }
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M10_M10_Sheik_SetIdleState_Frame M10_M10_Sheik_SetIdleState;
} M10_M10_Sheik_root_enter_Children;

f32 M10_M10_Sheik_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 levelcontrol;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->levelControl = 0;
        pScriptVariables->levelControl2 = 0;
        pScriptVariables->flag290_1 = 1;
        pScriptVariables->clapAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Clap");
        pScriptVariables->pullPhoneAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Take_Out");
        pScriptVariables->idlePhoneAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Talk");
        pScriptVariables->putPhoneAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Put_Away");
        pScriptVariables->ringSound = 0;
        pScriptVariables->nextState2 = 0;
        pScriptVariables->hitmanEnteredArea = 0;
        pScriptVariables->isSeated = 0;
        ScriptImports.Item__Enablepickup(pScriptVariables->phoneItem, 0);
        ScriptImports.Item__Hideitem(pScriptVariables->phoneItem);
        pScriptVariables->africanDialogStarted = 0;
        levelcontrol = ScriptImports.Silevelcontrol__Getlevelcontrol();
        pScriptVariables->levelControl = levelcontrol;
        pScriptVariables->levelControl2 = SF.FindScriptStateByRef(levelcontrol, "m10.m10_levelcontrol");
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->carExitClips[0] = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Car_Out_Front_Left");
        pScriptVariables->carExitClips[2] = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Car_Out_Back_Left");
        pScriptVariables->seatedAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Car_SitPose_LeftFront");
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_EnterCarState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_SetIdleState_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Sheik_WarnHitmanNotWelcomeState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ZSC_EVENT report;
        ScriptPerception perception;
    } HitmanReportFrame;
    typedef char check_hitman_report_frame[(sizeof(void *) != 4 || sizeof(HitmanReportFrame) == 0x44) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Sheik_Variables *variables = pSS->m_pScriptVariables;
    volatile HitmanReportFrame *frame = (volatile HitmanReportFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->perception.type = ePerceptionType_HitmanVisible;
        frame->perception.distance = 0.0f;
        variables->perception.level = eInterestlevel_Dangerous;
        ScriptImports.Scene__Getobjectposition((v3 *)&frame->perception.pos, Alllevels_Perceptionconverter_savedHitman);
        frame->perception.source = Alllevels_Perceptionconverter_savedHitman;
        frame->perception.level = eInterestlevel_Threatening;
        frame->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        frame->perception.time = ScriptImports.Engine__Gettime();
        frame->perception.info = ePerceptionInfo_NONE;
        frame->report.pData = (void *)&frame->perception;
        frame->report.zmsg = MSG_perception;
        SF.SendCommand(variables->thirdBodyguard, frame->report.zmsg, frame->report.pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        SF.SendCommand(variables->firstBodyguard, frame->report.zmsg, frame->report.pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(variables->secondBodyguard, frame->report.zmsg, frame->report.pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M10/Oneliners/HMNotWelcome/M10_HMNW_02BGSheik");
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Sheik_WarnHitmanNotWelcomeState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToThreateningPerception)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToThreateningPerception));
        return SC_CONTINUE;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M10_M10_Sheik_WalkToFirstWaypointState_on_m10_dialogbegins(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF speaker;
    } DialogBeginsMessage;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 waitForArrival : 1;
        u8 : 7;
        f32 radius;
        REF target;
    } ApproachPointArguments;
    typedef char check_dialog_approach_layout[(sizeof(void *) != 4 ||
                                                  sizeof(ApproachPointArguments) == 0x20)
            ? 1
            : -1];
    M10_M10_Sheik_Variables *variables = pSS->m_pScriptVariables;
    const DialogBeginsMessage *message = pData;
    volatile ApproachPointArguments *approach = SF.Alloc(sizeof(Alllevels_Human_TurnToFaceObject_Frame));
    volatile u8 approachResult;

    if (approach == NULL) {
        ZDebugBreak();
    }
    variables->idleState = pSS->m_pStateController;
    {
        volatile Alllevels_Human_TurnToFaceObject_Frame *vargs = (volatile Alllevels_Human_TurnToFaceObject_Frame *)approach;
        vargs->target = message->speaker;
        vargs->quickTurn = 0;
        vargs->angleTolerance = 10.0f;
    }
    __ob_rt_call(pSS, (LocalVarEntry *)approach, 9, &Alllevels_Human_TurnToFaceObject_fc);
    approachResult = approach->resultFlags;
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *parent = creator->m_pParentCreator;
        void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (handler != NULL) {
            handler(pSS, msg, pData);
            break;
        }
    }
    SF.Free((void *)approach);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Sheik_SetIdleState_Frame M10_M10_Sheik_SetIdleState;
} M10_M10_Sheik_WalkToFirstWaypointState_run_Children;

f32 M10_M10_Sheik_WalkToFirstWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_WalkToFirstWaypointState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_WalkToFirstWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_WalkToFirstWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_WalkToFirstWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->firstWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->callResult = (const STATECONTROLLER *)((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((M10_M10_Sheik_SetIdleState_Frame *)next2)->state = &M10_M10_Sheik_ArriveAtMeetingState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Sheik_SetIdleState_Frame M10_M10_Sheik_SetIdleState;
    M10_M10_Sheik_WalkToSeatAndSitDown_Frame M10_M10_Sheik_WalkToSeatAndSitDown;
} M10_M10_Sheik_ArriveAtMeetingState_run_Children;

f32 M10_M10_Sheik_ArriveAtMeetingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_ArriveAtMeetingState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_ArriveAtMeetingState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_ArriveAtMeetingState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_ArriveAtMeetingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->meetingWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = (const STATECONTROLLER *)((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->thirdBodyguard, MSG_m10_stopfollow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(pScriptVariables->firstBodyguard, MSG_m10_stopfollow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        SF.SendCommand(pScriptVariables->secondBodyguard, MSG_m10_stopfollow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Sheik_WalkToSeatAndSitDown_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 6:
        SF.SendCommand(pScriptVariables->afrikaaner, MSG_evm10_sheikarrived, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_WatchForHitmanWithSuitcaseState;
        __ob_rt_call(pSS, pFrame, 8, &M10_M10_Sheik_SetIdleState_fc);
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

void M10_M10_Sheik_WalkToFirstWaypointState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_dialogbegins:
        M10_M10_Sheik_WalkToFirstWaypointState_on_m10_dialogbegins(pSS, msg, pData);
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

f32 M10_M10_Sheik_StartIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_WalkToFirstWaypointState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Sheik_SetIdleState_fc);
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

void M10_M10_Sheik_Imports(ScriptState *pSS) {
    M10_M10_Sheik_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->phoneItem, sizeof(pScriptVariables->phoneItem));
    SF.Input(&pScriptVariables->importedRef2CC, sizeof(pScriptVariables->importedRef2CC));
    SF.Input(&pScriptVariables->firstWaypoint, sizeof(pScriptVariables->firstWaypoint));
    SF.Input(&pScriptVariables->importedRef2D4, sizeof(pScriptVariables->importedRef2D4));
    SF.Input(&pScriptVariables->meetingWaypoint, sizeof(pScriptVariables->meetingWaypoint));
    SF.Input(&pScriptVariables->seat, sizeof(pScriptVariables->seat));
    SF.Input(&pScriptVariables->seatAnchor, sizeof(pScriptVariables->seatAnchor));
    SF.Input(&pScriptVariables->talkPos, sizeof(pScriptVariables->talkPos));
    SF.Input(&pScriptVariables->importedRef2C8, sizeof(pScriptVariables->importedRef2C8));
    SF.Input(&pScriptVariables->positionSource, sizeof(pScriptVariables->positionSource));
    SF.Input(&pScriptVariables->thirdBodyguard, sizeof(pScriptVariables->thirdBodyguard));
    SF.Input(&pScriptVariables->firstBodyguard, sizeof(pScriptVariables->firstBodyguard));
    SF.Input(&pScriptVariables->secondBodyguard, sizeof(pScriptVariables->secondBodyguard));
    SF.Input(&pScriptVariables->bodyguard, sizeof(pScriptVariables->bodyguard));
    SF.Input(&pScriptVariables->afrikaaner, sizeof(pScriptVariables->afrikaaner));
    SF.Input(&pScriptVariables->dialogTarget, sizeof(pScriptVariables->dialogTarget));
    SF.Input(&pScriptVariables->ringTemplate, sizeof(pScriptVariables->ringTemplate));
    SF.Input(&pScriptVariables->firstSuit, sizeof(pScriptVariables->firstSuit));
    SF.Input(&pScriptVariables->secondSuit, sizeof(pScriptVariables->secondSuit));
    SF.Input(&pScriptVariables->suitcaseItem, sizeof(pScriptVariables->suitcaseItem));
    SF.Input(&pScriptVariables->unpickableItem, sizeof(pScriptVariables->unpickableItem));
    SF.Input(&pScriptVariables->lookAt, sizeof(pScriptVariables->lookAt));
    SF.Input(&pScriptVariables->importedRef2A4, sizeof(pScriptVariables->importedRef2A4));
    SF.Input(&pScriptVariables->cameraAnchor, sizeof(pScriptVariables->cameraAnchor));
    SF.Input(&pScriptVariables->cameraTarget, sizeof(pScriptVariables->cameraTarget));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
}

void M10_M10_Sheik_EnterCarState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Sheik_EnterCarState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_getoutofcar:
        M10_M10_Sheik_EnterCarState_on_m10_getoutofcar(pSS, msg, pData);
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

f32 M10_M10_Sheik_EnterCarState_run(ScriptState *pSS) {
    enum { SHEIK_CAR_SEAT = 3 };
    typedef struct {
        u8 beforeCar[SC_MEMBER_OFFSET(M10_M10_Levelcontrol_Variables, thirdCar)];
        REF car;
    } LevelVariables;
    typedef struct {
        LocalVarEntry header;
        s32 seat;
        REF car;
    } CarArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Sheik_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *child;
    f32 result;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(CarArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(CarArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        ScriptState *levelControl = SF.GetAlienScriptState(variables->levelControl2);
        result = SC_TERMINATE;
        if (levelControl == NULL) {
            return result;
        }
        const LevelVariables *level = levelControl->m_pScriptVariables;
        Alllevels_Human_EnterCarSeat_Frame *arguments = (Alllevels_Human_EnterCarSeat_Frame *)pFrame->m_pNextVariables;
        REF car = level->car;
        arguments->seatIndex = SHEIK_CAR_SEAT;
        arguments->vehicle = car;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_EnterCarSeat_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((volatile M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_RideInCarState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_SetIdleState_fc);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        result = 0.0f;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return result;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Sheik_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Sheik_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Sheik_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minSec2 = vframe->minSec;
        frame->randomValue = (s32)((f32)minSec2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxSec - vframe->minSec) + 1)));
        if (vframe->randomValue > vframe->maxSec) {
            frame->randomValue = vframe->maxSec;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Sheik_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Sheik_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Sheik_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->result = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Sheik_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Sheik_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanEnteredArea = 1;
}

void M10_M10_Sheik_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Sheik_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanEnteredArea = 0;
}

f32 M10_M10_Sheik_ReportDnaOkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->afrikaaner, MSG_evm10_dna_ok, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_IdleAfterDnaOkState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame Alllevels_Basefunc_StartEventCameraWithPosition;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    LocalVarEntry header;
} M10_M10_Sheik_MeetAfrikaanerState_run_Children;

f32 M10_M10_Sheik_MeetAfrikaanerState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 dialogueOption : 1;
        u8 : 7;
        const char *prefix;
        const char *speakerPostfix, *partnerPostfix;
        REF partner;
    } DialogueArguments;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
    } MeetingFrame;
    enum { ChildFrameSize = sizeof(M10_M10_Sheik_MeetAfrikaanerState_run_Children),
        MeetingCameraPriority = 42,
        DialogueSucceeded = 1 };
    LocalVarEntry *pFrame;
    M10_M10_Sheik_MeetAfrikaanerState_run_Frame *frame;
    volatile M10_M10_Sheik_MeetAfrikaanerState_run_Frame *vframe;
    LocalVarEntry *nextFrame;
    M10_M10_Sheik_Variables *variables;
    DialogueArguments *dialogue, *nextDialogue;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_MeetAfrikaanerState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Sheik_MeetAfrikaanerState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *camera = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables;
        camera->subject = variables->cameraTarget;
        camera->lookAt = variables->cameraAnchor;
        camera->priority = MeetingCameraPriority;
        camera->duration = 10.0f;
        camera->position = eEventCameraPosition_Bottom;
        __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
        return SC_CONTINUE;
    }
    case 2:
        ScriptImports.Hm3Gui__Displaypipinfo("M10/Info/MeetingStarts");
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_StandUpFromSeat_fc);
        return SC_CONTINUE;
    case 3:
        dialogue = (DialogueArguments *)pFrame->m_pNextVariables;
        variables->idleState = &M10_M10_Sheik_MeetingInProgressDialogueState;
        dialogue->prefix = "M10/Dialogue/AfrikaanerMeetsSheik/M10_AMS_";
        dialogue->partner = SF.FindScriptStateByRef(variables->afrikaaner, "alllevels.human");
        nextDialogue = (DialogueArguments *)pFrame->m_pNextVariables;
        nextDialogue->speakerPostfix = "Sheik";
        nextDialogue->partnerPostfix = "Afrikaner";
        nextDialogue->dialogueOption = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    case 4:
        vframe->resultFlags =
            (frame->resultFlags & ~DialogueSucceeded) |
            (((const volatile MeetingFrame *)pFrame->m_pNextVariables)->resultFlags & DialogueSucceeded);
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

f32 M10_M10_Sheik_GoToSeatsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->afrikaaner, MSG_evm10_gotoseat, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
        case 2:
            SF.SendCommand(pScriptVariables->thirdBodyguard, MSG_m10_kemalout, NULL, pSS->m_rThis);
            if (!__ob_rt_check_timeout(pSS, 3)) {
            case 3:
                SF.SendCommand((REF)pScriptVariables->bodyguard, MSG_evm10_fetchdiamonds, NULL, pSS->m_rThis);
                if (!__ob_rt_check_timeout(pSS, 4)) {
                    break;
                }
            }
        }
        return 0.0f;
    case 4:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M10_M10_Sheik_SetIdleState_Frame M10_M10_Sheik_SetIdleState;
    M10_M10_Sheik_WalkToSeatAndSitDown_Frame M10_M10_Sheik_WalkToSeatAndSitDown;
} M10_M10_Sheik_GoToSeatsState_run_Children;

f32 M10_M10_Sheik_GoToSeatsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_GoToSeatsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_GoToSeatsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Sheik_WalkToSeatAndSitDown_fc);
        return SC_CONTINUE;
    case 2:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_SeatedWaitingState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_SetIdleState_fc);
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

f32 M10_M10_Sheik_MeetingInProgressDialogueState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 dialogueOption : 1;
        u8 : 7;
        const char *prefix;
        const char *speakerPostfix, *partnerPostfix;
        REF partner;
    } DialogueArguments;
    typedef char CheckDialogueArgumentsLayout[(sizeof(void *) != 4 || sizeof(DialogueArguments) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
    } MeetingFrame;
    enum { ChildFrameSize = sizeof(Alllevels_Human_StartDialogue_Frame),
        DialogueSucceeded = 1 };
    LocalVarEntry *pFrame;
    M10_M10_Sheik_MeetingInProgressDialogueState_run_Frame *frame;
    volatile M10_M10_Sheik_MeetingInProgressDialogueState_run_Frame *vframe;
    LocalVarEntry *nextFrame;
    M10_M10_Sheik_Variables *variables;
    DialogueArguments *dialogue, *nextDialogue;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_MeetingInProgressDialogueState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Sheik_MeetingInProgressDialogueState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
        dialogue = (DialogueArguments *)pFrame->m_pNextVariables;
        variables->idleState = &M10_M10_Sheik_GoToSeatsState;
        dialogue->prefix = "/M10/Dialogue/SheikAfrikanerMeetingInProgress/M10_SAMIP_";
        dialogue->partner = SF.FindScriptStateByRef(variables->afrikaaner, "alllevels.human");
        nextDialogue = (DialogueArguments *)pFrame->m_pNextVariables;
        nextDialogue->speakerPostfix = "Sheik";
        nextDialogue->partnerPostfix = "Afrikaner";
        nextDialogue->dialogueOption = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    case 3:
        vframe->resultFlags =
            (frame->resultFlags & ~DialogueSucceeded) |
            (((const volatile MeetingFrame *)pFrame->m_pNextVariables)->resultFlags & DialogueSucceeded);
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

void M10_M10_Sheik_SeatedWaitingState_on_m10_fakecall(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 5, &M10_M10_Sheik_TriggerFakeCall_fc);
    SF.Free(callFrame);
}

void M10_M10_Sheik_SeatedWaitingState_on_m10_suitcase_dna_checked(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Sheik_SetIdleState_Frame *callFrame;
    M10_M10_Sheik_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->nextState2 = &M10_M10_Sheik_ReportDnaOkState;
    callFrame->state = &M10_M10_Sheik_AnswerPhoneCallState;
    __ob_rt_call(pSS, &callFrame->header, 4, &M10_M10_Sheik_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Sheik_SeatedWaitingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_suitcase_dna_checked:
        M10_M10_Sheik_SeatedWaitingState_on_m10_suitcase_dna_checked(pSS, msg, pData);
        return;
    case MSG_m10_fakecall:
        M10_M10_Sheik_SeatedWaitingState_on_m10_fakecall(pSS, msg, pData);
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

f32 M10_M10_Sheik_SeatedWaitingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->afrikaaner, MSG_evm10_gotoseat, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 2.0f;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Sheik_HitmanAsAfricanDialogState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->sheikFlags & 1) {
            ScriptImports.Dialog__Stopdialog();
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M10_M10_Sheik_SetIdleState_Frame M10_M10_Sheik_SetIdleState;
    LocalVarEntry header;
} M10_M10_Sheik_HitmanAsAfricanDialogState_run_Children;

f32 M10_M10_Sheik_HitmanAsAfricanDialogState_run(ScriptState *pSS) {
    v3 *actorPosition;
    LocalVarEntry *pFrame;
    M10_M10_Sheik_HitmanAsAfricanDialogState_run_Frame *frame;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_HitmanAsAfricanDialogState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_HitmanAsAfricanDialogState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_HitmanAsAfricanDialogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Sheik_StandUpFromSeat_fc);
        return SC_CONTINUE;
    case 2:
        actorPosition = &frame->actorPosition;
        pScriptVariables->africanDialogStarted = 0;
        ScriptImports.Zgeom__Getposition(actorPosition, pScriptVariables->positionSource);
        ScriptImports.Dialog__Sethmposbeforedialog(actorPosition);
        ScriptImports.Dialog__Startdialog(pSS->m_rThis, pScriptVariables->dialogTarget, "/M10/Dialogue/HMAsAfricanToSheik/M10_HAATS_", "Sheik", "Hitman");
        pScriptVariables->africanDialogStarted = 1;
    case 3:
    case 4:
    case 6:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.2f;
        }
    case 7:
        pScriptVariables->africanDialogStarted = 0;
        ScriptImports.Item__Setforceunpickablebyhm(pScriptVariables->unpickableItem, 1);
        SF.SendCommand(pScriptVariables->levelControl, MSG_evm10_hmputdownsuitcase, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        SF.SendCommand(pScriptVariables->thirdBodyguard, MSG_m10_kemalout, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_MeetingWithHitmanDialogState;
        __ob_rt_call(pSS, pFrame, 10, &M10_M10_Sheik_SetIdleState_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 10:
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

f32 M10_M10_Sheik_ReceiveHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->respondToThreat = &Alllevels_Civilian_ThreatReactionState;
        pScriptVariables->objectInteraction = &Alllevels_Civilian_TurnToFaceDisturbanceState;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Sheik_ThreatResponseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_WarnHitmanNotWelcomeState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M10_M10_Sheik_SetIdleState_Frame M10_M10_Sheik_SetIdleState;
    LocalVarEntry header;
    M10_M10_Sheik_WalkToSeatAndSitDown_Frame M10_M10_Sheik_WalkToSeatAndSitDown;
} M10_M10_Sheik_StandUpAndTurnToHitmanState_run_Children;

f32 M10_M10_Sheik_StandUpAndTurnToHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 turnRes : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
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
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } ChangeStateArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Sheik_StandUpAndTurnToHitmanState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Sheik_Variables *variables = pSS->m_pScriptVariables;
    volatile M10_M10_Sheik_StandUpAndTurnToHitmanState_run_Frame *vframe = (volatile M10_M10_Sheik_StandUpAndTurnToHitmanState_run_Frame *)pFrame;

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
        ((volatile LookAtArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M10/Oneliners/InappropriateBehaviorAtMeeting/M10_IBAM_01Sheik");
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_StandUpFromSeat_fc);
        return SC_CONTINUE;
    case 3:
        vframe->endTime = ScriptImports.Engine__Gettime() + 10.0f;
        {
            volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 4:
    case 5:
    case 6:
    case 9:
        if (!(vframe->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7: {
            volatile TurnArgs *args = (volatile TurnArgs *)pFrame->m_pNextVariables;
            args->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile TurnFlagView *)args)->quickTurn = 0;
            ((volatile TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 8:
            ((volatile FrameBitFlags *)pFrame)->turnRes = ((const TurnArgs *)pFrame->m_pNextVariables)->status.result;
            pFrame->m_lFunctionIndex = 9;
            return 1.0f;
        }
    case 10:
        if (variables->sheikFlags & 4) {
            __ob_rt_call(pSS, pFrame, 11, &M10_M10_Sheik_WalkToSeatAndSitDown_fc);
            return SC_CONTINUE;
        case 11:
            ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_SetCourierIdleState;
            __ob_rt_call(pSS, pFrame, 12, &M10_M10_Sheik_SetIdleState_fc);
            return SC_CONTINUE;
        } else {
            ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_WarnHitmanNotWelcomeState;
            __ob_rt_call(pSS, pFrame, 13, &M10_M10_Sheik_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 12:
        goto done12;
    case 13:
        goto done13;
done12:
done13:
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

void M10_M10_Sheik_HitmanAsAfricanDialogState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Sheik_SetIdleState_Frame *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    const STATECONTROLLER *idleState;
    void (*process)(ScriptState *, u16, void *);
    M10_M10_Sheik_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (pSS->m_pMessageHandler != NULL) {
        for (;;) {
            handler = pSS->m_pMessageHandler;
            parent = handler->m_pParentCreator;
            process = handler->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (process == NULL) {
                if (parent == NULL) {
                    break;
                }
                continue;
            } else {
                process(pSS, msg, pData);
                break;
            }
        }
    }
    idleState = pScriptVariables->idleState;
    if (!(idleState != &M10_M10_Sheik_SetCourierIdleState && idleState != &M10_M10_Sheik_MeetingWithHitmanDialogState)) {
        callFrame->state = &M10_M10_Sheik_StandUpAndTurnToHitmanState;
        __ob_rt_call(pSS, &callFrame->header, 2, &M10_M10_Sheik_SetIdleState_fc);
        SF.Free(callFrame);
        return;
    }
    callFrame->state = &M10_M10_Sheik_WarnHitmanNotWelcomeState;
    __ob_rt_call(pSS, &callFrame->header, 3, &M10_M10_Sheik_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Sheik_HitmanAsAfricanDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M10_M10_Sheik_HitmanAsAfricanDialogState_on_checkinsideleave(pSS, msg, pData);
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

f32 M10_M10_Sheik_ReceiveHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->respondToThreat = &M10_M10_Sheik_ThreatResponseState;
        pScriptVariables->objectInteraction = &M10_M10_Sheik_ThreatResponseState;
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_HitmanAsAfricanDialogState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Sheik_SetIdleState_fc);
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

f32 M10_M10_Sheik_MeetingWithHitmanDialogState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->sheikFlags & 1) {
            ScriptImports.Dialog__Stopdialog();
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M10_M10_Sheik_SetIdleState_Frame M10_M10_Sheik_SetIdleState;
    M10_M10_Sheik_WalkToSeatAndSitDown_Frame M10_M10_Sheik_WalkToSeatAndSitDown;
} M10_M10_Sheik_MeetingWithHitmanDialogState_run_Children;

f32 M10_M10_Sheik_MeetingWithHitmanDialogState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_MeetingWithHitmanDialogState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_MeetingWithHitmanDialogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->africanDialogStarted = 0;
        *(const STATECONTROLLER **)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = (const STATECONTROLLER *)1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendScriptCommand(pScriptVariables->target3, MSG_m10_bellydancergetoverhere, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ScriptImports.Dialog__Startdialog(pSS->m_rThis, pScriptVariables->dialogTarget, "/M10/Dialogue/SheikHMMeetingInProgress/M10_SHMMIP_", "Sheik", "HM");
        pScriptVariables->africanDialogStarted = 1;
    case 4:
    case 5:
    case 7:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.2f;
        } else {
        case 8:
            pScriptVariables->africanDialogStarted = 0;
            SF.SendCommand((REF)pScriptVariables->bodyguard, MSG_evm10_fetchdiamonds, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            __ob_rt_call(pSS, pFrame, 10, &M10_M10_Sheik_WalkToSeatAndSitDown_fc);
            return SC_CONTINUE;
        }
        return 0.0f;
    case 10:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_SetCourierIdleState;
        __ob_rt_call(pSS, pFrame, 11, &M10_M10_Sheik_SetIdleState_fc);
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

f32 M10_M10_Sheik_SpeakMeetingLinesState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M10_M10_Sheik_SpeakMeetingLinesState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Sheik_SpeakMeetingLinesState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlaySpeechLine_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlaySpeechLine_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 8.0f;
    case 2:
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M10/Dialogue/SheikAfrikanerMeetingInProgress/M10_SAMIP_01Sheik";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        vframe->callResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        return 8.0f;
    case 4:
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M10/Dialogue/SheikAfrikanerMeetingInProgress/M10_SAMIP_05Sheik";
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 5:
        vframe->secondCallResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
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

f32 M10_M10_Sheik_CourierOnHisWayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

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
        ScriptImports.Hm3Gui__Displayinfo("/M10/Info/CourierOnHisWay");
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->target3;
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
    LocalVarEntry header;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M10_M10_Sheik_CourierOnHisWayState_destroy_Children;

f32 M10_M10_Sheik_CourierOnHisWayState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_CourierOnHisWayState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_CourierOnHisWayState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        SF.SendScriptCommand(pScriptVariables->target3, MSG_m10_bellydancerstopdancing, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 4)) {
            break;
        }
        return 0.0f;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Sheik_CourierOnHisWayState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *next;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->target3) <= 400.0f) {
            next = (Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables;
            *(volatile u16 *)&next->clip = pScriptVariables->clapAnim;
            *(volatile u8 *)&next->frameFlags = *(volatile u8 *)&next->frameFlags & 0xFE;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
            return SC_CONTINUE;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 1.0f;
    case 6:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->clapAnim;
        *(volatile u8 *)&next->frameFlags = *(volatile u8 *)&next->frameFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return SC_SUSPEND;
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
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M10_M10_Sheik_SetIdleState_Frame M10_M10_Sheik_SetIdleState;
} M10_M10_Sheik_SpeakToBodyguardState_run_Children;

f32 M10_M10_Sheik_SpeakToBodyguardState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_SpeakToBodyguardState_run_Frame *frame;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *next;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_SpeakToBodyguardState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_SpeakToBodyguardState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_SpeakToBodyguardState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(const STATECONTROLLER **)&((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (const STATECONTROLLER *)pScriptVariables->bodyguard;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M10/Oneliners/SheikToBodyguard/M10_STB_01Sheik";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables;
        frame->callResult = (const STATECONTROLLER *)((Alllevels_Human_PlaySpeechLine_Frame *)next)->result;
        *(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&next->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_SpeakMeetingLinesState;
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Sheik_SetIdleState_fc);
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

void M10_M10_Sheik_SpeakMeetingLinesState_on_m10_courierarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Sheik_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->state = &M10_M10_Sheik_SpeakToBodyguardState;
    __ob_rt_call(pSS, &callFrame->header, 6, &M10_M10_Sheik_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Sheik_SpeakMeetingLinesState_on_m10_fakecall(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 9, &M10_M10_Sheik_TriggerFakeCall_fc);
    SF.Free(callFrame);
}

void M10_M10_Sheik_SpeakMeetingLinesState_on_m10_suitcase_dna_checked(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Sheik_SetIdleState_Frame *callFrame;
    M10_M10_Sheik_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->nextState2 = &M10_M10_Sheik_ReportDnaOkState;
    callFrame->state = &M10_M10_Sheik_AnswerPhoneCallState;
    __ob_rt_call(pSS, &callFrame->header, 7, &M10_M10_Sheik_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Sheik_SpeakMeetingLinesState_on_m10_suitcase_dna_checked_bad(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Sheik_SetIdleState_Frame *callFrame;
    M10_M10_Sheik_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->nextState2 = &M10_M10_Sheik_WarnHitmanNotWelcomeState;
    callFrame->state = &M10_M10_Sheik_AnswerPhoneCallState;
    __ob_rt_call(pSS, &callFrame->header, 8, &M10_M10_Sheik_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Sheik_SpeakMeetingLinesState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_fakecall:
        M10_M10_Sheik_SpeakMeetingLinesState_on_m10_fakecall(pSS, msg, pData);
        return;
    case MSG_m10_courierarrived:
        M10_M10_Sheik_SpeakMeetingLinesState_on_m10_courierarrived(pSS, msg, pData);
        return;
    case MSG_m10_suitcase_dna_checked_bad:
        M10_M10_Sheik_SpeakMeetingLinesState_on_m10_suitcase_dna_checked_bad(pSS, msg, pData);
        return;
    case MSG_m10_suitcase_dna_checked:
        M10_M10_Sheik_SpeakMeetingLinesState_on_m10_suitcase_dna_checked(pSS, msg, pData);
        return;
    }
    M10_M10_Sheik_HitmanAsAfricanDialogState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M10_M10_Sheik_SetCourierIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_CourierOnHisWayState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Sheik_SetIdleState_fc);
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

f32 M10_M10_Sheik_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_deactivate, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Sheik_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M10_M10_Sheik_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M10_M10_Sheik_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M10_M10_Sheik_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_root_enter_fc);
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M10_M10_Sheik_SetIdleState_Frame M10_M10_Sheik_SetIdleState;
    LocalVarEntry header;
    M10_M10_Sheik_WalkToSeatAndSitDown_Frame M10_M10_Sheik_WalkToSeatAndSitDown;
} M10_M10_Sheik_AnswerPhoneCallState_run_Children;

f32 M10_M10_Sheik_AnswerPhoneCallState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 unequipRes : 1;
        u8 equipRes : 1;
        u8 : 6;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15;
        s16 keyframe;
        s32 speech2Res;
        s32 speech1Res;
        MoveResult moveRes;
    } Sheik21Frame;
    typedef char check_s21_frame[(sizeof(void *) != 4 ||
                                     (SC_MEMBER_OFFSET(Sheik21Frame, keyframe) == 0x16 &&
                                         SC_MEMBER_OFFSET(Sheik21Frame, speech2Res) == 0x18 &&
                                         SC_MEMBER_OFFSET(Sheik21Frame, speech1Res) == 0x1C &&
                                         SC_MEMBER_OFFSET(Sheik21Frame, moveRes) == 0x20))
            ? 1
            : -1];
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
        s32 result;
        const char *speech;
    } SpeechArgs;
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
        const STATECONTROLLER *state;
    } ChangeStateArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Sheik_AnswerPhoneCallState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    M10_M10_Sheik_Variables *variables = pSS->m_pScriptVariables;
    Sheik21Frame *frame = (Sheik21Frame *)pFrame;
    volatile Sheik21Frame *vframe = (volatile Sheik21Frame *)pFrame;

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
        if (variables->ringSound == 0) {
            variables->ringSound = ScriptImports.Audio__Playsound3D(variables->ringTemplate, pSS->m_rThis);
        }
        pFrame->m_lFunctionIndex = 2;
        return 1.0f;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_StandUpFromSeat_fc);
        return SC_CONTINUE;
    case 3:
        frame->keyframe = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->pullPhoneAnim, eMeta_PICKUP);
        {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->pullPhoneAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 0.0f;
            args->to = vframe->keyframe;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 4: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->phoneItem;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 5:
        vframeBits->equipRes = ((const EquipItemArgs *)pFrame->m_pNextVariables)->status.result;
        ScriptImports.Item__Showitem(variables->phoneItem);
        {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->pullPhoneAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = vframe->keyframe;
            args->to = -1.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 6:
        ScriptImports.Audio__Stopsound(variables->ringSound);
        ((volatile SpeechArgs *)pFrame->m_pNextVariables)->speech = "M10/Dialogue/ScientistCallsSheik/M10_SCS_01Sheik";
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 7: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        frame->speech1Res = ((const volatile SpeechArgs *)args)->result;
        args->target = variables->talkPos;
        args->followUp = NULL;
        ((volatile MoveBitView *)args)->run = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        vframe->moveRes = ((const MoveTargetArgs *)args)->result;
        args->clip = variables->idlePhoneAnim;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 9:
        ((volatile SpeechArgs *)pFrame->m_pNextVariables)->speech = "M10/Dialogue/ScientistCallsSheik/M10_SCS_02Sheik";
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 10:
        vframe->speech2Res = ((const volatile SpeechArgs *)pFrame->m_pNextVariables)->result;
        pFrame->m_lFunctionIndex = 11;
        return 3.0f;
    case 11:
        frame->keyframe = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->putPhoneAnim, eMeta_END);
        {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->putPhoneAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 0.0f;
            args->to = vframe->keyframe;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 12:
        ScriptImports.Item__Hideitem(variables->phoneItem);
        {
            volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
            args->actor = pSS->m_rThis;
            args->item = variables->phoneItem;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_DetachItemFromRightHand_fc);
            return SC_CONTINUE;
        }
    case 13: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        vframeBits->unequipRes = ((const EquipItemArgs *)args)->status.result;
        args->clip = variables->putPhoneAnim;
        args->mode = ANIMCON_StopMatching;
        args->from = vframe->keyframe;
        args->to = -1.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 14:
        __ob_rt_call(pSS, pFrame, 15, &M10_M10_Sheik_WalkToSeatAndSitDown_fc);
        return SC_CONTINUE;
    case 15:
        ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = variables->nextState2;
        __ob_rt_call(pSS, pFrame, 16, &M10_M10_Sheik_SetIdleState_fc);
        return SC_CONTINUE;
    case 16:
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

f32 M10_M10_Sheik_TriggerFakeCall(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 priority;
        f32 duration;
        REF cameraAnchor;
        REF target;
        eEventCameraPosition screenPosition;
    } EventCameraArguments;
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    M10_M10_Sheik_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(EventCameraArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(EventCameraArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(variables->levelControl, MSG_m10_fakecall, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *args = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables;
        args->subject = variables->cameraTarget;
        args->lookAt = variables->cameraAnchor;
        args->priority = 42;
        args->duration = 10.0f;
        args->position = eEventCameraPosition_Bottom;
    }
        __ob_rt_call_any(pSS, pFrame, 3, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Hm3Gui__Displaypipinfo("M10/Info/SheikhFakeCall");
        variables->nextState2 = pSS->m_pStateController;
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_AnswerPhoneCallState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Sheik_SetIdleState_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Sheik_StaticImports(ScriptState *pSS) {
}

void M10_M10_Sheik_Initialize(void) {
}

f32 M10_M10_Sheik_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Sheik_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Sheik_SetIdleState_Frame *)pFrame;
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor;
} M10_M10_Sheik_WalkToSeatAndSitDown_Children;

f32 M10_M10_Sheik_WalkToSeatAndSitDown(ScriptState *pSS) {
    LocalVarEntry *next;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    LocalVarEntry *next3;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next4;
    LocalVarEntry *pFrame;
    M10_M10_Sheik_WalkToSeatAndSitDown_Frame *frame;
    volatile M10_M10_Sheik_WalkToSeatAndSitDown_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_WalkToSeatAndSitDown_Frame *)pFrame;
    vframe = (volatile M10_M10_Sheik_WalkToSeatAndSitDown_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_WalkToSeatAndSitDown_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_WalkToSeatAndSitDown_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->sheikFlags & 8)) {
            next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            *(volatile SC_ARGUMENT_SLOT *)&next2->target = SC_ARGUMENT_WORD(pScriptVariables->seat);
            *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
            *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user & 0xFE;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        pScriptVariables->isSeated = 1;
        next3 = pFrame->m_pNextVariables;
        *(volatile sptr *)&((Alllevels_Human_TurnToFaceObject_Frame *)next3)->target = (sptr)pScriptVariables->seatAnchor;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next3)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next3)->quickTurnByte & 0xFE;
        *(volatile f32 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        frame->callResult = (vframe->callResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)next)->frameFlags & 1);
        *(volatile u16 *)&((M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *)next)->clip = (u16)Alllevels_Human_savedAnim_Sit_SitDownFront;
        *(volatile s32 *)&((M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *)next)->anchor = pScriptVariables->seatAnchor;
        *(volatile f32 *)&((M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *)next)->landing = -1.0f;
        *(volatile s32 *)&((M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *)next)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_fc);
        return SC_CONTINUE;
    case 4:
        next4 = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next4->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
        *(volatile s32 *)&next4->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Sheik_RideInCarState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_RideInCarState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->rideFlags &= 0xFE;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Sheik_RideInCarState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Sheik_RideInCarState_on_evm10_showeventcam(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame *callFrame;
    ScriptState *alien;
    M10_M10_Sheik_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_StartEventCameraWithPosition_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    alien = SF.GetAlienScriptState(pScriptVariables->levelControl2);
    if (alien == NULL) {
        SF.Sleep(-2.0f);
    } else {
        {
            volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)callFrame;
            vargs->subject = ((M10_M10_Levelcontrol_Variables *)alien->m_pScriptVariables)->thirdCar;
            vargs->lookAt = pScriptVariables->lookAt;
            vargs->priority = 0x2A;
            vargs->duration = 15.0f;
            vargs->position = eEventCameraPosition_Bottom;
        }
        __ob_rt_call_any(pSS, &callFrame->header, 5, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
        ScriptImports.Hm3Gui__Displaypipinfo("M10/Info/SheikhArrives");
        SF.Free(callFrame);
    }
}

void M10_M10_Sheik_RideInCarState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M10_M10_Sheik_RideInCarState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Sheik_RideInCarState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->rideFlags |= 1;
}

void M10_M10_Sheik_RideInCarState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M10_M10_Sheik_RideInCarState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        M10_M10_Sheik_RideInCarState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_evm10_showeventcam:
        M10_M10_Sheik_RideInCarState_on_evm10_showeventcam(pSS, msg, pData);
        return;
    case MSG_m10_getoutofcar:
        M10_M10_Sheik_RideInCarState_on_m10_getoutofcar(pSS, msg, pData);
        return;
    case MSG_scriptlnkubanimend:
        M10_M10_Sheik_RideInCarState_on_scriptlnkubanimend(pSS, msg, pData);
        return;
    }
    M10_M10_Sheik_RideInCarState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M10_M10_Sheik_RideInCarState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Sheik_RideInCarState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_ExitCar_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_ExitCar_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
        if (!(pStateVariables->rideFlags & 1) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        pFrame->m_lFunctionIndex = 3;
        return 5.0f;
    case 3:
        ((Alllevels_Human_ExitCar_Frame *)pFrame->m_pNextVariables)->returnState = &M10_M10_Sheik_PassengerArrivedState;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_ExitCar_fc);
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

f32 M10_M10_Sheik_PassengerArrivedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->levelControl, MSG_m10_passengerarrived, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        self = pSS->m_rThis;
        pScriptVariables->pathNotifyDist = -30.0f;
        SF.SendCommand(self, MSG_activate, NULL, self);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_StartIdleState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Sheik_SetIdleState_fc);
        return SC_CONTINUE;
        return 0.0f;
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

f32 M10_M10_Sheik_StandUpFromSeat(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M10_M10_Sheik_Variables, sheikFlags)];
        u8 : 3;
        u8 seated : 1;
        u8 : 4;
        u8 beforeSeat[SC_MEMBER_OFFSET(M10_M10_Sheik_Variables, seat) - (SC_MEMBER_OFFSET(M10_M10_Sheik_Variables, sheikFlags) + 0x1)];
        REF seat;
    } SheikVariables;
    enum { StandUpPlaybackMode = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    SheikVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->seated) {
            variables->seated = 0;
            {
                volatile M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *args = (volatile M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_Frame *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_Sit_GetUpFront;
                args->anchor = variables->seat;
                args->landing = -1.0f;
                args->playbackMode = StandUpPlaybackMode;
            }
            __ob_rt_call(pSS, pFrame, 2, &M10_M10_Sheik_PlayInterpolatedAnimationFromAnchor_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Sheik_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Sheik_UnpackStaticResources(ScriptState *pSS) {
}

f32 M10_M10_Sheik_IdleAfterDnaOkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 10.0f;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Sheik_CheckHitmanEnteredWithSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame *frame;
    const volatile M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame *)pFrame;
    vframe = (const volatile M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->hitmanEnteredArea = 1;
        frame->suitcaseinhitmanshand = ScriptImports.Silevelcontrol__Getsuitcaseinhitmanshand();
        frame->currenthitmansuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        if (vframe->suitcaseinhitmanshand == pScriptVariables->suitcaseItem) {
            ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_WarnHitmanNotWelcomeState;
            __ob_rt_call(pSS, pFrame, 2, &M10_M10_Sheik_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 2:
        if (vframe->suitcaseinhitmanshand != 0 && (vframe->currenthitmansuit == pScriptVariables->firstSuit || vframe->currenthitmansuit == pScriptVariables->secondSuit)) {
            ((M10_M10_Sheik_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Sheik_ReceiveHitmanState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_SetIdleState_fc);
            return SC_CONTINUE;
        }
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Sheik_WatchForHitmanWithSuitcaseState_on_evm10_afrikaanerarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Sheik_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Sheik_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->state = &M10_M10_Sheik_MeetAfrikaanerState;
    __ob_rt_call(pSS, &callFrame->header, 4, &M10_M10_Sheik_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Sheik_WatchForHitmanWithSuitcaseState_on_m10_fakecall(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 5, &M10_M10_Sheik_TriggerFakeCall_fc);
    SF.Free(callFrame);
}

void M10_M10_Sheik_WatchForHitmanWithSuitcaseState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_afrikaanerarrived:
        M10_M10_Sheik_WatchForHitmanWithSuitcaseState_on_evm10_afrikaanerarrived(pSS, msg, pData);
        return;
    case MSG_m10_fakecall:
        M10_M10_Sheik_WatchForHitmanWithSuitcaseState_on_m10_fakecall(pSS, msg, pData);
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

f32 M10_M10_Sheik_WatchForHitmanWithSuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Sheik_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
        if (!(pScriptVariables->sheikFlags & 4) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Sheik_CheckHitmanEnteredWithSuitcase_fc);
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
