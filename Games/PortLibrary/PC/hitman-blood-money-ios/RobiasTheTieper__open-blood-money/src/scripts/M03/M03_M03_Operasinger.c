#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M03_M03_OPERASINGER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 singerFlags; \
        struct { \
            u8 reacting : 1; \
            u8 flag290_1 : 1; \
            u8 flag290_2 : 1; \
            u8 flag290_3 : 1; \
            u8 hitmanInside : 1; \
            u8 flag290_5 : 1; \
            u8 hitmanPlayingActor : 1; \
            u8 hitmanPlayingMauser : 1; \
            u8 shootingLegal : 1; \
            u8 flag290_9 : 1; \
            u8 lookForLastActor : 1; \
            u8 runToStage : 1; \
            u8 : 4; \
            s8 warningCount; \
            s8 moveEnabled; \
        }; \
    }; \
    s32 speechHandle; \
    REF lookTarget; \
    REF rehearsalController; \
    REF stageTarget; \
    REF bodyguard; \
    s32 lookAt; \
    REF secondWatchedArea; \
    REF firstWatchedArea; \
    REF thirdWatchedArea; \
    REF accidentNotifyTarget; \
    REF propGun; \
    REF stageController; \
    REF stageMark; \
    s32 speechResource; \
    anim reactClipA; \
    anim reactClipB; \
    anim boundAmbientAnim; \
    anim theatricalDeathDieAnim; \
    anim theatricalDeathGetUpAnim; \
    anim theatricalDeathLoopAnim; \
    anim dieOnKneeAnim; \
    anim denyAccess; \
    anim singGetIn01Anim; \
    anim singGetIn02Anim; \
    anim singGetOut01Anim; \
    anim singGetOut02Anim; \
    anim singLoop01Anim; \
    anim singLoop02Anim; \
    anim scaredIdle; \
    anim lookLeftRightAnim;

typedef struct {
    M03_M03_OPERASINGER_VARIABLES
} M03_M03_Operasinger_Variables;
typedef char check_m03_m03_operasinger_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_Variables) == 0x2ec) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M03_M03_Operasinger_AdjustFinalPerceptionLevel_Frame;
typedef char check_m03_m03_operasinger_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
    ePerceptionType type;
    f32 unknown20;
    u8 unknown24[12];
    REF unknown30;
    eInterestlevel level;
    ScriptReference dress;
    f32 time;
    ePerceptionInfo info;
} M03_M03_Operasinger_ReportHitmanState_run_Frame;
typedef char check_m03_m03_operasinger_reporthitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_ReportHitmanState_run_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF weapon;
} M03_M03_Operasinger_HandleShot_Frame;
typedef char check_m03_m03_operasinger_handleshot_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_HandleShot_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWalkResult;
    s32 secondWalkResult;
    s32 thirdWalkResult;
    s32 fourthWalkResult;
    s32 fifthWalkResult;
} M03_M03_Operasinger_MoveToTargetIfEnabled_Frame;
typedef char check_m03_m03_operasinger_movetotargetifenabled_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_MoveToTargetIfEnabled_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 duration;
    f32 endTime;
} M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame;
typedef char check_m03_m03_operasinger_playambientanimationforduration_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 repetitions;
    f32 duration;
    s32 repetitionIndex;
    f32 endTime;
} M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame;
typedef char check_m03_m03_operasinger_playsinginganimationforduration_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstLineAudio;
    s32 secondLineAudio;
    s32 thirdLineAudio;
    s32 fourthLineAudio;
    f32 roll;
} M03_M03_Operasinger_SayAngryLine_Frame;
typedef char check_m03_m03_operasinger_sayangryline_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_SayAngryLine_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstLineAudio;
    s32 secondLineAudio;
    s32 thirdLineAudio;
    f32 roll;
} M03_M03_Operasinger_SayComplaint_Frame;
typedef char check_m03_m03_operasinger_saycomplaint_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_SayComplaint_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M03_M03_Operasinger_SayDressingRoomComplaint_Frame;
typedef char check_m03_m03_operasinger_saydressingroomcomplaint_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_SayDressingRoomComplaint_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M03_M03_Operasinger_SayWarningToHitman_Frame;
typedef char check_m03_m03_operasinger_saywarningtohitman_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_SayWarningToHitman_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Operasinger_ActBoysState_run_Frame;
typedef char check_m03_m03_operasinger_actboysstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_ActBoysState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
    s32 runResult;
    s32 walkResult;
} M03_M03_Operasinger_ReturnToStageState_run_Frame;
typedef char check_m03_m03_operasinger_returntostagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_ReturnToStageState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 waitCount;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Operasinger_LookForLastActorState_run_Frame;
typedef char check_m03_m03_operasinger_lookforlastactorstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_LookForLastActorState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 repetitions;
    f32 duration;
    s32 repetitionIndex;
    f32 endTime;
} M03_M03_Operasinger_ReportHitmanState_F184_Frame;
typedef char check_m03_m03_operasinger_reporthitmanstate_f184_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_ReportHitmanState_F184_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 level;
    s32 soundType;
    u8 unknown20[36];
} M03_M03_Operasinger_ReportHitmanState_F9_Frame;
typedef char check_m03_m03_operasinger_reporthitmanstate_f9_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_ReportHitmanState_F9_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
    u8 unknown18[4];
} M03_M03_Operasinger_ComeToStageState_run_Frame;
typedef char check_m03_m03_operasinger_cometostagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_ComeToStageState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M03_M03_Operasinger_WarnHitmanState_run_Frame;
typedef char check_m03_m03_operasinger_warnhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_WarnHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Operasinger_SingRehearsalState_run_Frame;
typedef char check_m03_m03_operasinger_singrehearsalstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_SingRehearsalState_run_Frame) == 0x18) ? 1 : -1];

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
    f32 animRoll;
} M03_M03_Operasinger_AngryAtHitmanState_run_Frame;
typedef char check_m03_m03_operasinger_angryathitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operasinger_AngryAtHitmanState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetScriptPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M03_ClearPriorityOverride_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M03_M03_Operasinger_ReportHitmanState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReportHitmanState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_ReportHitmanState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ComeToStageState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ComeToStageState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ComeToStageState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_ComeToStageState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_DressingRoomComplaintState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_DressingRoomComplaintState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_DressingRoomComplaintState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_StartFollowPathState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_WarnHitmanState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_WarnHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_WarnHitmanState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_WarnHitmanState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_StartFollowPathState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_StartFollowPathState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_SayComplaint_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_SayDressingRoomComplaint_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_SayAngryLine_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_SayWarningToHitman_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_root_run_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_PlayAmbientAnimationForDuration_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_SingRehearsalState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReportHitmanState_F9_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_SingRehearsalState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_SingRehearsalState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReportHitmanState_F184_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_PlaySingingAnimationForDuration_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_AngryAtHitmanState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_AngryAtHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_AngryAtHitmanState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_AngryAtHitmanState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ActBoysState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ActBoysState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_ActBoysState;
const STATECONTROLLER M03_M03_Operasinger_state7;
const FUNCTIONCONTROLLER M03_M03_Operasinger_HandleShot_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_LeaveStagePerceptionState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_LeaveStagePerceptionState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReturnToStageState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReturnToStageState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_ReturnToStageState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_LeaveStageState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_LeaveStageState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_LeaveStageState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_FinishDeathReturnToIdleState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_FinishDeathReturnToIdleState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_TheatricalDeathState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_TheatricalDeathState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_TheatricalDeathState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_AccidentKillNotifyState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_AccidentKillNotifyState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_AccidentKillNotifyState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_StageControllerStandState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_StageControllerStandState;
const STATECONTROLLER M03_M03_Operasinger_LeaveStagePerceptionState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_LookForLastActorState_run_fc;
const STATECONTROLLER M03_M03_Operasinger_LookForLastActorState;
const FUNCTIONCONTROLLER M03_M03_Operasinger_MoveToTargetIfEnabled_fc;
const STATECONTROLLER M03_M03_Operasinger_root;
const FUNCTIONCONTROLLER M03_M03_Operasinger_PlayPausableSpeech_fc;
const FUNCTIONCONTROLLER M03_M03_Operasinger_StopSpeech_fc;
f32 M03_M03_Operasinger_ReportHitmanState_enter(ScriptState *pSS);
f32 M03_M03_Operasinger_ReportHitmanState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_root_enter(ScriptState *pSS);
f32 M03_M03_Operasinger_ComeToStageState_enter(ScriptState *pSS);
f32 M03_M03_Operasinger_ComeToStageState_destroy(ScriptState *pSS);
f32 M03_M03_Operasinger_ComeToStageState_run(ScriptState *pSS);
void M03_M03_Operasinger_Imports(ScriptState *pSS);
f32 M03_M03_Operasinger_DressingRoomComplaintState_enter(ScriptState *pSS);
f32 M03_M03_Operasinger_DressingRoomComplaintState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_StartFollowPathState_enter(ScriptState *pSS);
f32 M03_M03_Operasinger_WarnHitmanState_enter(ScriptState *pSS);
f32 M03_M03_Operasinger_WarnHitmanState_destroy(ScriptState *pSS);
f32 M03_M03_Operasinger_WarnHitmanState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_StartFollowPathState_run(ScriptState *pSS);
void M03_M03_Operasinger_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_evm03_hmplayingmauseractor(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_evm03_hmplayingoneoftheactors(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_evm03_legalforhmtoshootnow(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_SayComplaint(ScriptState *pSS);
f32 M03_M03_Operasinger_SayDressingRoomComplaint(ScriptState *pSS);
f32 M03_M03_Operasinger_SayAngryLine(ScriptState *pSS);
f32 M03_M03_Operasinger_SayWarningToHitman(ScriptState *pSS);
f32 M03_M03_Operasinger_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M03_M03_Operasinger_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_root_run(ScriptState *pSS);
f32 M03_M03_Operasinger_PlayAmbientAnimationForDuration(ScriptState *pSS);
f32 M03_M03_Operasinger_SingRehearsalState_enter(ScriptState *pSS);
void M03_M03_Operasinger_SingRehearsalState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_SingRehearsalState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_ReportHitmanState_F9(ScriptState *pSS);
void M03_M03_Operasinger_SingRehearsalState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_SingRehearsalState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_ReportHitmanState_F184(ScriptState *pSS);
f32 M03_M03_Operasinger_PlaySingingAnimationForDuration(ScriptState *pSS);
f32 M03_M03_Operasinger_AngryAtHitmanState_enter(ScriptState *pSS);
f32 M03_M03_Operasinger_AngryAtHitmanState_destroy(ScriptState *pSS);
f32 M03_M03_Operasinger_AngryAtHitmanState_run(ScriptState *pSS);
void M03_M03_Operasinger_AngryAtHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_AngryAtHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_ActBoysState_enter(ScriptState *pSS);
void M03_M03_Operasinger_ActBoysState_on_evm03_actboys(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_ActBoysState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_ActBoysState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_HandleShot(ScriptState *pSS);
f32 M03_M03_Operasinger_LeaveStagePerceptionState_enter(ScriptState *pSS);
f32 M03_M03_Operasinger_LeaveStagePerceptionState_destroy(ScriptState *pSS);
f32 M03_M03_Operasinger_ReturnToStageState_destroy(ScriptState *pSS);
f32 M03_M03_Operasinger_ReturnToStageState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_LeaveStageState_enter(ScriptState *pSS);
f32 M03_M03_Operasinger_LeaveStageState_run(ScriptState *pSS);
void M03_M03_Operasinger_ReturnToStageState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_ReturnToStageState_on_evm03_actorshotsinger(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_ReturnToStageState_on_evm03_hmshouldhavefiredshootnow(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_ReturnToStageState_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_ReturnToStageState_on_evm03_singerstartrehearsalcamera(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_ReturnToStageState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_ReturnToStageState_messages(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_FinishDeathReturnToIdleState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_FinishDeathReturnToIdleState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_FinishDeathReturnToIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_FinishDeathReturnToIdleState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_TheatricalDeathState_enter(ScriptState *pSS);
void M03_M03_Operasinger_TheatricalDeathState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_TheatricalDeathState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_TheatricalDeathState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_TheatricalDeathState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_AccidentKillNotifyState_enter(ScriptState *pSS);
void M03_M03_Operasinger_AccidentKillNotifyState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_AccidentKillNotifyState_on_evm03_guardrunningdead(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_AccidentKillNotifyState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_AccidentKillNotifyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_AccidentKillNotifyState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_StageControllerStandState_run(ScriptState *pSS);
void M03_M03_Operasinger_LookForLastActorState_on_evm03_lookforlastactor(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operasinger_LookForLastActorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operasinger_LookForLastActorState_run(ScriptState *pSS);
f32 M03_M03_Operasinger_MoveToTargetIfEnabled(ScriptState *pSS);
void M03_M03_Operasinger_StaticImports(ScriptState *pSS);
void M03_M03_Operasinger_Initialize(void);
f32 M03_M03_Operasinger_PlayPausableSpeech(ScriptState *pSS);
f32 M03_M03_Operasinger_StopSpeech(ScriptState *pSS);
void M03_M03_Operasinger_UnpackResources(ScriptState *pSS);
void M03_M03_Operasinger_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Operasinger_functions[] = {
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
    &M03_M03_Operasinger_AdjustFinalPerceptionLevel_fc,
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
    &M03_M03_Operasinger_StopSpeech_fc,
    &M03_M03_Operasinger_SayComplaint_fc,
    &M03_M03_Operasinger_SayAngryLine_fc,
};
static const FUNCTIONCONTROLLER *const M03_M03_Operasinger_ReportHitmanState_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M03_M03_Operasinger_ReportHitmanState_F9_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M03_M03_Operasinger_AdjustFinalPerceptionLevel_fc,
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
    &M03_M03_Operasinger_StopSpeech_fc,
    &M03_M03_Operasinger_SayComplaint_fc,
    &M03_M03_Operasinger_SayAngryLine_fc,
    &M03_M03_Operasinger_ReportHitmanState_F184_fc,
};
static const STATECONTROLLER *const M03_M03_Operasinger_virtual_states[] = {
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
    &M03_M03_Operasinger_ComeToStageState,
    &M03_M03_Operasinger_ReportHitmanState,
};
enum {
    VState_DeadState = 3
};
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReportHitmanState_enter_fc = { M03_M03_Operasinger_ReportHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M03_M03_Operasinger_ReportHitmanState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M03_M03_Operasinger_ReportHitmanState_run_Frame, event), SC_MEMBER_END(M03_M03_Operasinger_ReportHitmanState_run_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReportHitmanState_run_fc = { M03_M03_Operasinger_ReportHitmanState_run, sizeof(M03_M03_Operasinger_ReportHitmanState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_ReportHitmanState_run_Frame, event), M03_M03_Operasinger_ReportHitmanState_run_fc_strings };
const FUNCTIONCONTROLLER M03_M03_Operasinger_root_enter_fc = { M03_M03_Operasinger_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ComeToStageState_enter_fc = { M03_M03_Operasinger_ComeToStageState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ComeToStageState_destroy_fc = { M03_M03_Operasinger_ComeToStageState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ComeToStageState_run_fc = { M03_M03_Operasinger_ComeToStageState_run, sizeof(M03_M03_Operasinger_ComeToStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_ComeToStageState_run_Frame, speechRoll), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_DressingRoomComplaintState_enter_fc = { M03_M03_Operasinger_DressingRoomComplaintState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_DressingRoomComplaintState_run_fc = { M03_M03_Operasinger_DressingRoomComplaintState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_StartFollowPathState_enter_fc = { M03_M03_Operasinger_StartFollowPathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_WarnHitmanState_enter_fc = { M03_M03_Operasinger_WarnHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_WarnHitmanState_destroy_fc = { M03_M03_Operasinger_WarnHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_WarnHitmanState_run_fc = { M03_M03_Operasinger_WarnHitmanState_run, sizeof(M03_M03_Operasinger_WarnHitmanState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_WarnHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_StartFollowPathState_run_fc = { M03_M03_Operasinger_StartFollowPathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_SayComplaint_fc = { M03_M03_Operasinger_SayComplaint, sizeof(M03_M03_Operasinger_SayComplaint_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_SayComplaint_Frame, firstLineAudio), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_SayDressingRoomComplaint_fc = { M03_M03_Operasinger_SayDressingRoomComplaint, sizeof(M03_M03_Operasinger_SayDressingRoomComplaint_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_SayDressingRoomComplaint_Frame, roll), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_SayAngryLine_fc = { M03_M03_Operasinger_SayAngryLine, sizeof(M03_M03_Operasinger_SayAngryLine_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_SayAngryLine_Frame, firstLineAudio), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_SayWarningToHitman_fc = { M03_M03_Operasinger_SayWarningToHitman, sizeof(M03_M03_Operasinger_SayWarningToHitman_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_SayWarningToHitman_Frame, roll), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_AdjustFinalPerceptionLevel_fc = { M03_M03_Operasinger_AdjustFinalPerceptionLevel, sizeof(M03_M03_Operasinger_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_root_run_fc = { M03_M03_Operasinger_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_PlayAmbientAnimationForDuration_fc = { M03_M03_Operasinger_PlayAmbientAnimationForDuration, sizeof(M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame, endTime), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_SingRehearsalState_enter_fc = { M03_M03_Operasinger_SingRehearsalState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReportHitmanState_F9_fc = { M03_M03_Operasinger_ReportHitmanState_F9, sizeof(M03_M03_Operasinger_ReportHitmanState_F9_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_SingRehearsalState_run_fc = { M03_M03_Operasinger_SingRehearsalState_run, sizeof(M03_M03_Operasinger_SingRehearsalState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_SingRehearsalState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReportHitmanState_F184_fc = { M03_M03_Operasinger_ReportHitmanState_F184, sizeof(M03_M03_Operasinger_ReportHitmanState_F184_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_ReportHitmanState_F184_Frame, repetitionIndex), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_PlaySingingAnimationForDuration_fc = { M03_M03_Operasinger_PlaySingingAnimationForDuration, sizeof(M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame, repetitionIndex), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_AngryAtHitmanState_enter_fc = { M03_M03_Operasinger_AngryAtHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_AngryAtHitmanState_destroy_fc = { M03_M03_Operasinger_AngryAtHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_AngryAtHitmanState_run_fc = { M03_M03_Operasinger_AngryAtHitmanState_run, sizeof(M03_M03_Operasinger_AngryAtHitmanState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_AngryAtHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ActBoysState_enter_fc = { M03_M03_Operasinger_ActBoysState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ActBoysState_run_fc = { M03_M03_Operasinger_ActBoysState_run, sizeof(M03_M03_Operasinger_ActBoysState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_ActBoysState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_HandleShot_fc = { M03_M03_Operasinger_HandleShot, sizeof(M03_M03_Operasinger_HandleShot_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_LeaveStagePerceptionState_enter_fc = { M03_M03_Operasinger_LeaveStagePerceptionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_LeaveStagePerceptionState_destroy_fc = { M03_M03_Operasinger_LeaveStagePerceptionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReturnToStageState_destroy_fc = { M03_M03_Operasinger_ReturnToStageState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_ReturnToStageState_run_fc = { M03_M03_Operasinger_ReturnToStageState_run, sizeof(M03_M03_Operasinger_ReturnToStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_ReturnToStageState_run_Frame, speechRoll), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_LeaveStageState_enter_fc = { M03_M03_Operasinger_LeaveStageState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_LeaveStageState_run_fc = { M03_M03_Operasinger_LeaveStageState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_FinishDeathReturnToIdleState_run_fc = { M03_M03_Operasinger_FinishDeathReturnToIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_TheatricalDeathState_enter_fc = { M03_M03_Operasinger_TheatricalDeathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_TheatricalDeathState_run_fc = { M03_M03_Operasinger_TheatricalDeathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_AccidentKillNotifyState_enter_fc = { M03_M03_Operasinger_AccidentKillNotifyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_AccidentKillNotifyState_run_fc = { M03_M03_Operasinger_AccidentKillNotifyState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_StageControllerStandState_run_fc = { M03_M03_Operasinger_StageControllerStandState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_LookForLastActorState_run_fc = { M03_M03_Operasinger_LookForLastActorState_run, sizeof(M03_M03_Operasinger_LookForLastActorState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_LookForLastActorState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_MoveToTargetIfEnabled_fc = { M03_M03_Operasinger_MoveToTargetIfEnabled, sizeof(M03_M03_Operasinger_MoveToTargetIfEnabled_Frame), SC_LOCALS_SIZE(M03_M03_Operasinger_MoveToTargetIfEnabled_Frame, firstWalkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_PlayPausableSpeech_fc = { M03_M03_Operasinger_PlayPausableSpeech, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operasinger_StopSpeech_fc = { M03_M03_Operasinger_StopSpeech, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M03_M03_Operasinger_root = { &M03_M03_Operasinger_root_run_fc, &M03_M03_Operasinger_root_enter_fc, 0, 0, M03_M03_Operasinger_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Operasinger_ReportHitmanState = { &M03_M03_Operasinger_ReportHitmanState_run_fc, &M03_M03_Operasinger_ReportHitmanState_enter_fc, 0, 0, M03_M03_Operasinger_ReportHitmanState_functions, 2, 5, &M03_M03_Operasinger_root, 0 };
const STATECONTROLLER M03_M03_Operasinger_ComeToStageState = { &M03_M03_Operasinger_ComeToStageState_run_fc, &M03_M03_Operasinger_ComeToStageState_enter_fc, &M03_M03_Operasinger_ComeToStageState_destroy_fc, 0, M03_M03_Operasinger_functions, 2, 5, &M03_M03_Operasinger_root, 0 };
const STATECONTROLLER M03_M03_Operasinger_DressingRoomComplaintState = { &M03_M03_Operasinger_DressingRoomComplaintState_run_fc, &M03_M03_Operasinger_DressingRoomComplaintState_enter_fc, 0, 0, M03_M03_Operasinger_functions, 3, 5, &M03_M03_Operasinger_StartFollowPathState, 0 };
const STATECONTROLLER M03_M03_Operasinger_WarnHitmanState = { &M03_M03_Operasinger_WarnHitmanState_run_fc, &M03_M03_Operasinger_WarnHitmanState_enter_fc, &M03_M03_Operasinger_WarnHitmanState_destroy_fc, 0, M03_M03_Operasinger_functions, 3, 5, &M03_M03_Operasinger_StartFollowPathState, 0 };
const STATECONTROLLER M03_M03_Operasinger_StartFollowPathState = { &M03_M03_Operasinger_StartFollowPathState_run_fc, &M03_M03_Operasinger_StartFollowPathState_enter_fc, 0, 0, M03_M03_Operasinger_functions, 2, 5, &M03_M03_Operasinger_root, 0 };
const STATECONTROLLER M03_M03_Operasinger_SingRehearsalState = { &M03_M03_Operasinger_SingRehearsalState_run_fc, &M03_M03_Operasinger_SingRehearsalState_enter_fc, 0, M03_M03_Operasinger_SingRehearsalState_messages, M03_M03_Operasinger_ReportHitmanState_functions, 4, 5, &M03_M03_Operasinger_state7, 0 };
const STATECONTROLLER M03_M03_Operasinger_AngryAtHitmanState = { &M03_M03_Operasinger_AngryAtHitmanState_run_fc, &M03_M03_Operasinger_AngryAtHitmanState_enter_fc, &M03_M03_Operasinger_AngryAtHitmanState_destroy_fc, M03_M03_Operasinger_AngryAtHitmanState_messages, M03_M03_Operasinger_ReportHitmanState_functions, 4, 5, &M03_M03_Operasinger_state7, 0 };
const STATECONTROLLER M03_M03_Operasinger_ActBoysState = { &M03_M03_Operasinger_ActBoysState_run_fc, &M03_M03_Operasinger_ActBoysState_enter_fc, 0, M03_M03_Operasinger_ActBoysState_messages, M03_M03_Operasinger_ReportHitmanState_functions, 4, 5, &M03_M03_Operasinger_state7, 0 };
const STATECONTROLLER M03_M03_Operasinger_state7 = { &SuspendState_run_fc, 0, 0, M03_M03_Operasinger_AngryAtHitmanState_messages, M03_M03_Operasinger_functions, 3, 5, &M03_M03_Operasinger_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Operasinger_ReturnToStageState = { &M03_M03_Operasinger_ReturnToStageState_run_fc, 0, &M03_M03_Operasinger_ReturnToStageState_destroy_fc, M03_M03_Operasinger_ReturnToStageState_messages, M03_M03_Operasinger_functions, 3, 5, &M03_M03_Operasinger_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Operasinger_LeaveStageState = { &M03_M03_Operasinger_LeaveStageState_run_fc, &M03_M03_Operasinger_LeaveStageState_enter_fc, 0, M03_M03_Operasinger_ReturnToStageState_messages, M03_M03_Operasinger_functions, 3, 5, &M03_M03_Operasinger_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Operasinger_FinishDeathReturnToIdleState = { &M03_M03_Operasinger_FinishDeathReturnToIdleState_run_fc, 0, 0, M03_M03_Operasinger_FinishDeathReturnToIdleState_messages, M03_M03_Operasinger_ReportHitmanState_functions, 4, 5, &M03_M03_Operasinger_TheatricalDeathState, 0 };
const STATECONTROLLER M03_M03_Operasinger_TheatricalDeathState = { &M03_M03_Operasinger_TheatricalDeathState_run_fc, &M03_M03_Operasinger_TheatricalDeathState_enter_fc, 0, M03_M03_Operasinger_TheatricalDeathState_messages, M03_M03_Operasinger_ReportHitmanState_functions, 3, 5, &M03_M03_Operasinger_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Operasinger_AccidentKillNotifyState = { &M03_M03_Operasinger_AccidentKillNotifyState_run_fc, &M03_M03_Operasinger_AccidentKillNotifyState_enter_fc, 0, M03_M03_Operasinger_AccidentKillNotifyState_messages, M03_M03_Operasinger_ReportHitmanState_functions, 4, 5, &M03_M03_Operasinger_TheatricalDeathState, 0 };
const STATECONTROLLER M03_M03_Operasinger_StageControllerStandState = { &M03_M03_Operasinger_StageControllerStandState_run_fc, 0, 0, M03_M03_Operasinger_ReturnToStageState_messages, M03_M03_Operasinger_ReportHitmanState_functions, 3, 5, &M03_M03_Operasinger_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Operasinger_LeaveStagePerceptionState = { &SuspendState_run_fc, &M03_M03_Operasinger_LeaveStagePerceptionState_enter_fc, &M03_M03_Operasinger_LeaveStagePerceptionState_destroy_fc, M03_M03_Operasinger_ReturnToStageState_messages, M03_M03_Operasinger_functions, 2, 5, &M03_M03_Operasinger_root, 0 };
const STATECONTROLLER M03_M03_Operasinger_LookForLastActorState = { &M03_M03_Operasinger_LookForLastActorState_run_fc, 0, 0, M03_M03_Operasinger_LookForLastActorState_messages, M03_M03_Operasinger_ReportHitmanState_functions, 3, 5, &M03_M03_Operasinger_LeaveStagePerceptionState, 0 };
static const SCRIPTIMPORT M03_M03_Operasinger_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Operasinger_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Operasinger = {
    "M03_M03_Operasinger",
    sizeof(M03_M03_Operasinger_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Operasinger_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Operasinger_virtual_states,
    M03_M03_Operasinger_ProcessMessage,
    M03_M03_Operasinger_Initialize,
    M03_M03_Operasinger_statics,
    M03_M03_Operasinger_Imports,
    M03_M03_Operasinger_StaticImports,
    M03_M03_Operasinger_UnpackResources,
    M03_M03_Operasinger_UnpackStaticResources,
    M03_M03_Operasinger_properties
};

f32 M03_M03_Operasinger_ReportHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operasinger_StartFollowPathState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_ReportHitmanState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT event;
        ScriptPerception perception;
    } ReportFrame;
    typedef struct {
        LocalVarEntry header;
        volatile s32 mode;
        volatile anim clip;
    } PlayArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Operasinger_Variables *variables = pSS->m_pScriptVariables;
    ReportFrame *frame = (ReportFrame *)pFrame;
    volatile ReportFrame *vframe = (volatile ReportFrame *)pFrame;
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
    case 1: {
        vframe->perception.type = ePerceptionType_Radio_TargetLost;
        REF hitman = Alllevels_Perceptionconverter_savedHitman;
        v3 *position = &frame->perception.pos;
        vframe->perception.distance = 0.0f;
        ScriptImports.Scene__Getobjectposition(position, hitman);
        REF subject = *(const volatile REF *)&Alllevels_Perceptionconverter_savedHitman;
        frame->perception.source = subject;
        vframe->perception.level = eInterestlevel_Strange;
        frame->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        vframe->perception.time = ScriptImports.Engine__Gettime();
        vframe->perception.info = ePerceptionInfo_NONE;
        void (*const *sendRadioMessage)(REF, int, ScriptEventArgument) =
            &ScriptImports.Actorcommunication__Sendradiomessage_with_event;
        REF sender = ((const volatile ScriptState *)pSS)->m_rThis;
        frame->event.pData = &frame->perception;
        frame->event.zmsg = MSG_perception;
        (*sendRadioMessage)(sender, 3, frame->event);

        Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *play = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)play;
            vargs->clip = variables->scaredIdle;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 2: {
        Alllevels_Perceptionconverter_StorePerception_Frame *perception = (Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
        volatile Alllevels_Perceptionconverter_StorePerception_Frame *arguments = perception;
        arguments->type = ePerceptionType_HitmanVisible;
        perception->level = eInterestlevel_Threatening;
        arguments->target = Alllevels_Perceptionconverter_savedHitman;
        arguments->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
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

f32 M03_M03_Operasinger_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M03_M03_Operasinger_Variables *pScriptVariables;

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
        pScriptVariables->reactClipA = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Angry_01");
        pScriptVariables->reactClipB = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Angry_02");
        pScriptVariables->boundAmbientAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/BoundAmbient");
        pScriptVariables->singGetIn01Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sing_GetIn_01");
        pScriptVariables->singGetIn02Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sing_GetIn_02");
        pScriptVariables->singGetOut01Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sing_GetOut_01");
        pScriptVariables->singGetOut02Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sing_GetOut_02");
        pScriptVariables->singLoop01Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sing_Loop_01");
        pScriptVariables->singLoop02Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sing_Loop_02");
        pScriptVariables->theatricalDeathGetUpAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TheatricalDeath_GetUp");
        pScriptVariables->theatricalDeathDieAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TheatricalDeath_Die");
        pScriptVariables->theatricalDeathLoopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TheatricalDeath_Loop");
        pScriptVariables->dieOnKneeAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Die_On_Knee");
        pScriptVariables->denyAccess = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Deny_Access_01");
        pScriptVariables->lookLeftRightAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookLeftRight");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Scared");
        pScriptVariables->speechHandle = 0;
        pScriptVariables->scaredIdle = anim;
        pScriptVariables->armedResponse = 0;
        pScriptVariables->flag290_1 = 0;
        pScriptVariables->flag290_3 = 0;
        pScriptVariables->hitmanInside = 0;
        pScriptVariables->warningCount = 0;
        pScriptVariables->moveEnabled = 0;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->ignoreNotoriety = 1;
        pScriptVariables->idleState = &M03_M03_Operasinger_StartFollowPathState;
        pScriptVariables->shootingLegal = 0;
        pScriptVariables->hitmanPlayingMauser = 0;
        pScriptVariables->hitmanPlayingActor = 0;
        pScriptVariables->flag290_5 = 0;
        pScriptVariables->reacting = 0;
        pScriptVariables->flag290_2 = 0;
        pScriptVariables->runToStage = 0;
        pScriptVariables->flag290_9 = 1;
        pScriptVariables->lookForLastActor = 0;
        ScriptImports.Zhm3Actor__Setmaybebodybagged(pSS->m_rThis, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_ComeToStageState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operasinger_ComeToStageState;
        pScriptVariables->flag290_9 = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_ComeToStageState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag290_9 = 0;
        pScriptVariables->upperBodyLocked = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operasinger_ComeToStageState_run_Children;

f32 M03_M03_Operasinger_ComeToStageState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum {
        MoveResultNone = 0
    } MoveResult;
    typedef struct {
        LocalVarEntry header;
        volatile f32 speechRoll;
        volatile MoveResult walkResult;
    } SingerState2Frame;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        FlagBits8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        REF actor;
    } ArrivedActorMessage;
    enum { CallFrameSize = sizeof(M03_M03_Operasinger_ComeToStageState_run_Children) };

    ArrivedActorMessage arrivedActor;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operasinger_Variables *vars = pSS->m_pScriptVariables;
    SingerState2Frame *frame = (SingerState2Frame *)pFrame;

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
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->speechRoll = ScriptImports.Engine__Random() * 4.0f;
            if (frame->speechRoll < 2.0f) {
                if (frame->speechRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/OperaSingerReadyToRehearse/M03_OSRTR_01OpSing");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/OperaSingerReadyToRehearse/M03_OSRTR_02OpSing");
                }
            } else {
                if (frame->speechRoll < 3.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/OperaSingerReadyToRehearse/M03_OSRTR_03OpSing");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/OperaSingerReadyToRehearse/M03_OSRTR_04OpSing");
                }
            }
        }
        SF.SendScriptCommand(vars->bodyguard, MSG_evm03_bodyguardfollowme, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        volatile MoveArguments *move;
        vars->upperBodyLocked = 1;
        move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->stageMark;
        move->callback = NULL;
        move->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3: {
        REF self = pSS->m_rThis;
        arrivedActor.actor = self;
        frame->walkResult = ((const MoveArguments *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(vars->stageController, MSG_evm03_actorarrived, &arrivedActor, self);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    }
    case 4:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = vars->lookTarget;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 0.0f;
    case 6:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_LookForLastActorState;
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

void M03_M03_Operasinger_Imports(ScriptState *pSS) {
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->stageTarget, sizeof(pScriptVariables->stageTarget));
    SF.Input(&pScriptVariables->lookTarget, sizeof(pScriptVariables->lookTarget));
    SF.Input(&pScriptVariables->rehearsalController, sizeof(pScriptVariables->rehearsalController));
    SF.Input(&pScriptVariables->speechResource, sizeof(pScriptVariables->speechResource));
    SF.Input(&pScriptVariables->stageController, sizeof(pScriptVariables->stageController));
    SF.Input(&pScriptVariables->stageMark, sizeof(pScriptVariables->stageMark));
    SF.Input(&pScriptVariables->firstWatchedArea, sizeof(pScriptVariables->firstWatchedArea));
    SF.Input(&pScriptVariables->secondWatchedArea, sizeof(pScriptVariables->secondWatchedArea));
    SF.Input(&pScriptVariables->thirdWatchedArea, sizeof(pScriptVariables->thirdWatchedArea));
    SF.Input(&pScriptVariables->propGun, sizeof(pScriptVariables->propGun));
    SF.Input(&pScriptVariables->lookAt, sizeof(pScriptVariables->lookAt));
    SF.Input(&pScriptVariables->bodyguard, sizeof(pScriptVariables->bodyguard));
    SF.Input(&pScriptVariables->accidentNotifyTarget, sizeof(pScriptVariables->accidentNotifyTarget));
}

f32 M03_M03_Operasinger_DressingRoomComplaintState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operasinger_StartFollowPathState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M03_M03_Operasinger_SayDressingRoomComplaint_Frame M03_M03_Operasinger_SayDressingRoomComplaint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operasinger_DressingRoomComplaintState_run_Children;

f32 M03_M03_Operasinger_DressingRoomComplaintState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operasinger_DressingRoomComplaintState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operasinger_DressingRoomComplaintState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operasinger_SayDressingRoomComplaint_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

f32 M03_M03_Operasinger_StartFollowPathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operasinger_StartFollowPathState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_WarnHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operasinger_StartFollowPathState;
        pScriptVariables->reacting = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_WarnHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->reacting = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M03_M03_Operasinger_SayWarningToHitman_Frame M03_M03_Operasinger_SayWarningToHitman;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operasinger_WarnHitmanState_run_Children;

f32 M03_M03_Operasinger_WarnHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeDenials[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, singerFlags) + 0x2];
        s8 denials;
        u8 beforeDenyAccess[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, denyAccess) - (SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, singerFlags) + 0x3)];
        anim denyAccess;
    } SingerVariables;
    typedef char check_singer_variables[(sizeof(void *) != 4 || sizeof(SingerVariables) == 0x2DC) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
    } SingerFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turnResult;
        u8 quickTurn : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 playbackMode;
        anim clip;
    } PlayAnimationArguments;
    typedef char check_play_animation_arguments[(sizeof(void *) != 4 || sizeof(PlayAnimationArguments) == 0x1C) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M03_M03_Operasinger_WarnHitmanState_run_Children),
        MaximumDenials = 3,
        OncePlaybackMode = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    SingerVariables *variables;
    volatile SingerFrame *singer;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    singer = (volatile SingerFrame *)pFrame;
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
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = Alllevels_Perceptionconverter_savedHitman;
        turn->quickTurn = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        singer->turned = ((TurnArguments *)pFrame->m_pNextVariables)->turnResult & 1;
        variables->denials++;
        if (variables->denials >= MaximumDenials) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_ReportHitmanState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M03_M03_Operasinger_SayWarningToHitman_fc);
        return SC_CONTINUE;
    case 4: {
        volatile PlayAnimationArguments *animation = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = variables->denyAccess;
        animation->playbackMode = OncePlaybackMode;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_StartFollowPathState;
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

f32 M03_M03_Operasinger_StartFollowPathState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M03_M03_Operasinger_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    s32 singerFlags;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    singerFlags = pScriptVariables->singerFlags;
    if (!(singerFlags & 2)) {
        if (payload->area == pScriptVariables->secondWatchedArea) {
            pScriptVariables->singerFlags = singerFlags | 8;
        }
        if (payload->area == pScriptVariables->thirdWatchedArea) {
            pScriptVariables->hitmanInside = 1;
        }
    }
}

void M03_M03_Operasinger_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    s32 singerFlags;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    singerFlags = pScriptVariables->singerFlags;
    if (!(singerFlags & 2)) {
        if (payload->area == pScriptVariables->secondWatchedArea) {
            pScriptVariables->singerFlags = singerFlags & ~8;
        }
        if (payload->area == pScriptVariables->thirdWatchedArea) {
            pScriptVariables->hitmanInside = 0;
        }
    }
}

void M03_M03_Operasinger_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { STAGE_CUE_BLOCKED = 1 << 1 };
    M03_M03_Operasinger_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!(variables->singerFlags & STAGE_CUE_BLOCKED) && (variables->perception.level) < 2u) {
        variables->hitmanPlayingMauser = 0;
        variables->hitmanPlayingActor = 0;
        ((ScriptStateChangeArguments *)frame)->target = &M03_M03_Operasinger_LeaveStageState;
        __ob_rt_call_state(pSS, frame, 6, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M03_M03_Operasinger_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { STAGE_CUE_BLOCKED = 1 << 1 };
    M03_M03_Operasinger_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!(variables->singerFlags & STAGE_CUE_BLOCKED) && (variables->perception.level) < 2u) {
        variables->hitmanPlayingMauser = 0;
        variables->hitmanPlayingActor = 0;
        ((ScriptStateChangeArguments *)frame)->target = &M03_M03_Operasinger_LeaveStageState;
        __ob_rt_call_state(pSS, frame, 5, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M03_M03_Operasinger_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { STAGE_CUE_BLOCKED = 1 << 1 };
    typedef struct {
        u8 run : 1;
        u8 : 7;
    } ComeToStageMessage;
    M03_M03_Operasinger_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!(variables->singerFlags & STAGE_CUE_BLOCKED) && (variables->perception.level) < 2u) {
        variables->runToStage = ((const ComeToStageMessage *)pData)->run;
        ((ScriptStateChangeArguments *)frame)->target = &M03_M03_Operasinger_ComeToStageState;
        __ob_rt_call_state(pSS, frame, 3, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M03_M03_Operasinger_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->singerFlags & 2) && ((u32)pScriptVariables->perception.level < eInterestlevel_Strange)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operasinger_ReturnToStageState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operasinger_on_evm03_hmplayingmauseractor(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_hmplayingmauseractor_Payload *payload = pData;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanPlayingMauser = payload->hitmanPlayingMauser;
}

void M03_M03_Operasinger_on_evm03_hmplayingoneoftheactors(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_hmplayingoneoftheactors_Payload *payload = pData;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanPlayingActor = payload->hitmanPlayingActor;
}

void M03_M03_Operasinger_on_evm03_legalforhmtoshootnow(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_legalforhmtoshootnow_Payload *payload = pData;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->shootingLegal = payload->shootingLegal;
    ScriptImports.Zhm3Actor__Wantbloodstain(pSS->m_rThis, payload->shootingLegal == 0);
    ScriptImports.Zhm3Actor__Setwantbloodonhit(pSS->m_rThis, payload->shootingLegal == 0);
}

void M03_M03_Operasinger_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeWarningCount[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, singerFlags) + 2];
        s8 warningCount;
    } OperaSingerCountView;

    const M03_M03_Operasinger_Variables *flagVars = pSS->m_pScriptVariables;
    const OperaSingerCountView *countVars = (const OperaSingerCountView *)pSS->m_pScriptVariables;
    const ScriptPerception *perception = (const ScriptPerception *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->source == Alllevels_Perceptionconverter_savedHitman &&
        (u32)perception->level < eInterestlevel_Strange &&
        !(flagVars->singerFlags & 0x203U) &&
        countVars->warningCount < 3) {
        f32 distance = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, perception->source);
        if (distance < 300.0f && 100.0f <= distance) {
            ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Operasinger_WarnHitmanState;
            __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
        } else if (distance < 100.0f) {
            ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Operasinger_ReportHitmanState;
            __ob_rt_call_state(pSS, frame, 9, &__ob_rt_change_state);
        } else {
            sc_forward_message(pSS, msg, pData);
        }
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

void M03_M03_Operasinger_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (payload->event == 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operasinger_DressingRoomComplaintState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M03_M03_Operasinger_SayComplaint(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operasinger_SayComplaint_Frame *frame = (M03_M03_Operasinger_SayComplaint_Frame *)pFrame;
    const volatile M03_M03_Operasinger_SayComplaint_Frame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(SpeechArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SpeechArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            break;
        }
        frame->roll = ScriptImports.Engine__Random() * 3.0f;
        if (saved->roll < 2.0f) {
            if (saved->roll < 1.0f) {
                ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/OperaSingerComplains/M03_OSC_01OpSing";
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/OperaSingerComplains/M03_OSC_02OpSing";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/OperaSingerComplains/M03_OSC_03OpSing";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 2:
        frame->firstLineAudio = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 3:
        frame->secondLineAudio = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        frame->thirdLineAudio = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_SayDressingRoomComplaint(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operasinger_SayDressingRoomComplaint_Frame *frame = (M03_M03_Operasinger_SayDressingRoomComplaint_Frame *)pFrame;
    const volatile M03_M03_Operasinger_SayDressingRoomComplaint_Frame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 3.0f;
            if (saved->roll < 2.0f) {
                if (saved->roll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/OperaSingerComplainsDressingRoom/M03_OSCDR_01OpSing");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/OperaSingerComplainsDressingRoom/M03_OSCDR_02OpSing");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/OperaSingerComplainsDressingRoom/M03_OSCDR_03OpSing");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_SayAngryLine(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operasinger_SayAngryLine_Frame *frame = (M03_M03_Operasinger_SayAngryLine_Frame *)pFrame;
    const volatile M03_M03_Operasinger_SayAngryLine_Frame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(SpeechArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SpeechArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->roll = ScriptImports.Engine__Random() * 4.0f;
        if (saved->roll < 2.0f) {
            if (saved->roll < 1.0f) {
                ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/OperaSingerGetsMad/M03_OSGM_01OpSing";
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/OperaSingerGetsMad/M03_OSGM_02OpSing";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        } else {
            if (saved->roll < 3.0f) {
                ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/OperaSingerGetsMad/M03_OSGM_03OpSing";
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/OperaSingerGetsMad/M03_OSGM_04OpSing";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 2:
        frame->firstLineAudio = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 3:
        frame->secondLineAudio = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        frame->thirdLineAudio = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 5:
        frame->fourthLineAudio = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_SayWarningToHitman(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Operasinger_SayWarningToHitman_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operasinger_SayWarningToHitman_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->roll = ScriptImports.Engine__Random() * 3.0f;
        if (vframe->roll < 2.0f) {
            if (vframe->roll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/OperaSingerWarnsHM/M03_OSWHM_01OpSing");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/OperaSingerWarnsHM/M03_OSWHM_02OpSing");
            }
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/OperaSingerWarnsHM/M03_OSWHM_03OpSing");
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M03_M03_Operasinger_AdjustFinalPerceptionLevel_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operasinger_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M03_M03_Operasinger_AdjustFinalPerceptionLevel_Frame *)pFrame;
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
        if ((vframe->flagsLo & 0x20000) && (pScriptVariables->singerFlags & 0x81) == 0x80) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_AngryAtHitmanState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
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

void M03_M03_Operasinger_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M03_M03_Operasinger_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M03_M03_Operasinger_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_evm03_legalforhmtoshootnow:
        M03_M03_Operasinger_on_evm03_legalforhmtoshootnow(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M03_M03_Operasinger_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_perception:
        M03_M03_Operasinger_on_perception(pSS, msg, pData);
        return;
    case MSG_evm03_cometostage:
        M03_M03_Operasinger_on_evm03_cometostage(pSS, msg, pData);
        return;
    case MSG_evm03_hmplayingoneoftheactors:
        M03_M03_Operasinger_on_evm03_hmplayingoneoftheactors(pSS, msg, pData);
        return;
    case MSG_evm03_actorgobackyouarelate:
        M03_M03_Operasinger_on_evm03_actorgobackyouarelate(pSS, msg, pData);
        return;
    case MSG_evm03_actorleavestage:
        M03_M03_Operasinger_on_evm03_actorleavestage(pSS, msg, pData);
        return;
    case MSG_evm03_cometostageagain:
        M03_M03_Operasinger_on_evm03_cometostageagain(pSS, msg, pData);
        return;
    case MSG_evm03_hmplayingmauseractor:
        M03_M03_Operasinger_on_evm03_hmplayingmauseractor(pSS, msg, pData);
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

f32 M03_M03_Operasinger_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operasinger_root_enter_fc);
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

f32 M03_M03_Operasinger_PlayAmbientAnimationForDuration(ScriptState *pSS) {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame *frame;
    const volatile M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame *)pFrame;
    vframe = (const volatile M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame *)pFrame;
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
        frame->endTime = ScriptImports.Engine__Gettime() + vframe->duration;
    case 2:
    case 3:
    case 5:
        if (vframe->endTime <= ScriptImports.Engine__Gettime()) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->boundAmbientAnim;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_SingRehearsalState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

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
        if ((pScriptVariables->singerFlags & 0x88) == 0x80) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_AngryAtHitmanState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
check_angry_state:
        if ((pScriptVariables->singerFlags & 0x50) == 0x50) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_AngryAtHitmanState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    case 2:
        goto check_angry_state;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Operasinger_SingRehearsalState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { STAGE_CUE_BLOCKED = 1 << 1 };
    typedef struct { REF area; } AreaEvent;
    M03_M03_Operasinger_Variables *variables = pSS->m_pScriptVariables;
    const AreaEvent *event = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!(variables->singerFlags & STAGE_CUE_BLOCKED)) {
        if (!variables->reacting && event->area == variables->thirdWatchedArea) {
            ((ScriptStateChangeArguments *)frame)->target = &M03_M03_Operasinger_AngryAtHitmanState;
            __ob_rt_call_state(pSS, frame, 0x10, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M03_M03_Operasinger_SingRehearsalState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { STAGE_CUE_BLOCKED = 1 << 1 };
    typedef struct { REF area; } AreaEvent;
    M03_M03_Operasinger_Variables *variables = pSS->m_pScriptVariables;
    const AreaEvent *event = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!(variables->singerFlags & STAGE_CUE_BLOCKED)) {
        if (!variables->reacting && event->area == variables->secondWatchedArea) {
            ((ScriptStateChangeArguments *)frame)->target = &M03_M03_Operasinger_AngryAtHitmanState;
            __ob_rt_call_state(pSS, frame, 0xF, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

f32 M03_M03_Operasinger_ReportHitmanState_F9(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_ReportHitmanState_F9_Frame *frame;
    const volatile M03_M03_Operasinger_ReportHitmanState_F9_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operasinger_ReportHitmanState_F9_Frame *)pFrame;
    vframe = (const volatile M03_M03_Operasinger_ReportHitmanState_F9_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->soundType != 0x16) {
            frame->result = vframe->level;
        }
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Operasinger_SingRehearsalState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M03_M03_Operasinger_SingRehearsalState_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M03_M03_Operasinger_SingRehearsalState_on_checkinsideenter(pSS, msg, pData);
        return;
    }
    M03_M03_Operasinger_AngryAtHitmanState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame M03_M03_Operasinger_PlayAmbientAnimationForDuration;
    M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame M03_M03_Operasinger_PlaySingingAnimationForDuration;
    M03_M03_Operasinger_ReportHitmanState_F184_Frame M03_M03_Operasinger_ReportHitmanState_F184;
} M03_M03_Operasinger_SingRehearsalState_run_Children;

f32 M03_M03_Operasinger_SingRehearsalState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeRehearsal[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, singerFlags) + 3];
        s8 rehearsal;
        u8 beforeStageTarget[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, stageTarget) - SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, speechHandle)];
        REF stageTarget;
    } SingerVariables;
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
    } SingingFrame;
    enum { FaceTarget = 50,
        Turned = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const SingerVariables *variables = pSS->m_pScriptVariables;
    M03_M03_Operasinger_SingRehearsalState_run_Frame *frame = (M03_M03_Operasinger_SingRehearsalState_run_Frame *)pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M03_M03_Operasinger_SingRehearsalState_run_Children);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 faceSize = SC_VIRTUAL_FUNCTION(pSS, FaceTarget)->m_lInputSize;
        if (frameSize < faceSize) {
            frameSize = faceSize;
        }
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
    case 2:
    case 3:
    case 13:
wait_for_cue:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4: {
        volatile Alllevels_Basefunc_CopyActorToReference_Frame *turn = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
        turn->target = variables->stageTarget;
        turn->quickTurn = 0;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, FaceTarget));
        return SC_CONTINUE;
    }
    case 5:
        child = pFrame->m_pNextVariables;
        frame->turnFlags = (frame->turnFlags & ~Turned) |
            (((const SingingFrame *)child)->turnFlags & Turned);
        if (variables->rehearsal == 1) {
            ((M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame *)child)->duration = 3.0f;
            __ob_rt_call(pSS, pFrame, 6, &M03_M03_Operasinger_PlayAmbientAnimationForDuration_fc);
            return SC_CONTINUE;
        }
        ((M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame *)child)->duration = 100.0f;
        __ob_rt_call(pSS, pFrame, 13, &M03_M03_Operasinger_PlayAmbientAnimationForDuration_fc);
        return SC_CONTINUE;
    case 6: {
        volatile M03_M03_Operasinger_ReportHitmanState_F184_Frame *args = (volatile M03_M03_Operasinger_ReportHitmanState_F184_Frame *)pFrame->m_pNextVariables;
        args->duration = 8.0f;
        args->repetitions = 2;
    }
        __ob_rt_call(pSS, pFrame, 7, &M03_M03_Operasinger_ReportHitmanState_F184_fc);
        return SC_CONTINUE;
    case 7: {
        volatile M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame *args = (volatile M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame *)pFrame->m_pNextVariables;
        args->duration = 3.0f;
        args->repetitions = 2;
    }
        __ob_rt_call(pSS, pFrame, 8, &M03_M03_Operasinger_PlaySingingAnimationForDuration_fc);
        return SC_CONTINUE;
    case 8: {
        volatile M03_M03_Operasinger_ReportHitmanState_F184_Frame *args = (volatile M03_M03_Operasinger_ReportHitmanState_F184_Frame *)pFrame->m_pNextVariables;
        args->duration = 17.0f;
        args->repetitions = 2;
    }
        __ob_rt_call(pSS, pFrame, 9, &M03_M03_Operasinger_ReportHitmanState_F184_fc);
        return SC_CONTINUE;
    case 9:
        ((volatile M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame *)pFrame->m_pNextVariables)->duration = 25.0f;
        __ob_rt_call(pSS, pFrame, 10, &M03_M03_Operasinger_PlayAmbientAnimationForDuration_fc);
        return SC_CONTINUE;
    case 10: {
        volatile M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame *args = (volatile M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame *)pFrame->m_pNextVariables;
        args->duration = 3.0f;
        args->repetitions = 2;
    }
        __ob_rt_call(pSS, pFrame, 11, &M03_M03_Operasinger_PlaySingingAnimationForDuration_fc);
        return SC_CONTINUE;
    case 11:
        ((volatile M03_M03_Operasinger_PlayAmbientAnimationForDuration_Frame *)pFrame->m_pNextVariables)->duration = 200.0f;
        __ob_rt_call(pSS, pFrame, 12, &M03_M03_Operasinger_PlayAmbientAnimationForDuration_fc);
        return SC_CONTINUE;
    case 14:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case 12:
        goto wait_for_cue;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M03_M03_Operasinger_ReportHitmanState_F184(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Operasinger_ReportHitmanState_F184_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operasinger_ReportHitmanState_F184_Frame *)pFrame;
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
        vframe->endTime = ScriptImports.Engine__Gettime() + vframe->duration;
    case 2:
    case 3:
    case 11:
        if (vframe->endTime <= ScriptImports.Engine__Gettime()) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        animationClip = pScriptVariables->singGetIn01Anim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        vframe->repetitionIndex = 0;
    case 6:
    case 9:
check_report_repetitions:
        if (vframe->repetitionIndex < vframe->repetitions) {
            animationClip = pScriptVariables->singLoop01Anim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 10:
        animationClip = pScriptVariables->singGetOut01Anim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
    case 8:
        vframe->repetitionIndex++;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto check_report_repetitions;
    case 12:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_PlaySingingAnimationForDuration(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operasinger_PlaySingingAnimationForDuration_Frame *)pFrame;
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
        vframe->endTime = ScriptImports.Engine__Gettime() + vframe->duration;
    case 2:
    case 3:
    case 11:
        if (vframe->endTime <= ScriptImports.Engine__Gettime()) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        animationClip = pScriptVariables->singGetIn02Anim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        vframe->repetitionIndex = 0;
    case 6:
    case 9:
check_singing_repetitions:
        if (vframe->repetitionIndex < vframe->repetitions) {
            animationClip = pScriptVariables->singLoop02Anim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 10:
        animationClip = pScriptVariables->singGetOut02Anim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
    case 8:
        vframe->repetitionIndex++;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto check_singing_repetitions;
    case 12:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_AngryAtHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->reacting = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_AngryAtHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag290_2 = 1;
        pScriptVariables->reacting = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M03_M03_Operasinger_SayAngryLine_Frame M03_M03_Operasinger_SayAngryLine;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operasinger_AngryAtHitmanState_run_Children;

f32 M03_M03_Operasinger_AngryAtHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforeWarningCount[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, singerFlags) + 2];
        s8 warningCount;
        s8 locationState;
        u8 beforeClips[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, reactClipA) - SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, speechHandle)];
        anim reactClipA;
        anim reactClipB;
    } OperaSingerVariables;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepResults;
        u8 pad15[3];
        volatile f32 animRoll;
    } SingerState9Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } SetAnimArguments;
    typedef char check_singer_s9_layout[(sizeof(void *) != 4 || (sizeof(OperaSingerVariables) == 0x2d0 && sizeof(SingerState9Frame) == 0x1c && sizeof(TurnToArguments) == 0x20 && sizeof(SetAnimArguments) == 0x1c)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Operasinger_AngryAtHitmanState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    OperaSingerVariables *vars = (OperaSingerVariables *)pSS->m_pScriptVariables;
    SingerState9Frame *frame = (SingerState9Frame *)pFrame;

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
    case 1:
        vars->warningCount++;
        if (vars->locationState == 1) {
            __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operasinger_StopSpeech_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile TurnToArguments *turn = (volatile TurnToArguments *)pFrame->m_pNextVariables;
        turn->target = Alllevels_Perceptionconverter_savedHitman;
        turn->options.quickTurn = 1;
        ((volatile TurnToArguments *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->stepResults.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        if (vars->warningCount >= 3) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_ReportHitmanState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4:
        frame->animRoll = ScriptImports.Engine__Random() * 2.0f;
        if (frame->animRoll < 1.0f) {
            volatile SetAnimArguments *animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = vars->reactClipA;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        } else {
            volatile SetAnimArguments *animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = vars->reactClipB;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 7, &M03_M03_Operasinger_SayAngryLine_fc);
        return SC_CONTINUE;
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M03_M03_Operasinger_SayAngryLine_fc);
        return SC_CONTINUE;
    case 7:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_StageControllerStandState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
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

void M03_M03_Operasinger_AngryAtHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { STAGE_CUE_BLOCKED = 1 << 1 };
    typedef struct { REF area; } AreaEvent;
    M03_M03_Operasinger_Variables *variables = pSS->m_pScriptVariables;
    const AreaEvent *event = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!(variables->singerFlags & STAGE_CUE_BLOCKED)) {
        if (!variables->reacting && event->area == variables->firstWatchedArea) {
            variables->warningCount = 3;
            ((ScriptStateChangeArguments *)frame)->target = &M03_M03_Operasinger_AngryAtHitmanState;
            __ob_rt_call_state(pSS, frame, 2, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M03_M03_Operasinger_AngryAtHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M03_M03_Operasinger_AngryAtHitmanState_on_checkinsideleave(pSS, msg, pData);
        return;
    }
    M03_M03_Operasinger_ReturnToStageState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M03_M03_Operasinger_ActBoysState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag290_5 = 0;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Operasinger_ActBoysState_on_evm03_actboys(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operasinger_SingRehearsalState;
    __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Operasinger_ActBoysState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_actboys:
        M03_M03_Operasinger_ActBoysState_on_evm03_actboys(pSS, msg, pData);
        return;
    }
    M03_M03_Operasinger_AngryAtHitmanState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M03_M03_Operasinger_MoveToTargetIfEnabled_Frame M03_M03_Operasinger_MoveToTargetIfEnabled;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operasinger_ActBoysState_run_Children;

f32 M03_M03_Operasinger_ActBoysState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_ActBoysState_run_Frame *frame;
    const volatile M03_M03_Operasinger_ActBoysState_run_Frame *vframe;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operasinger_ActBoysState_run_Frame *)pFrame;
    vframe = (const volatile M03_M03_Operasinger_ActBoysState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operasinger_ActBoysState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operasinger_ActBoysState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 2.0f;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M03_M03_Operasinger_MoveToTargetIfEnabled_fc);
        return SC_CONTINUE;
    case 4:
        frame->counter = 0;
    case 5:
    case 8:
loop_check:
        if ((s8)vframe->counter < 0xA) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 9:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_LeaveStageState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
    case 7:
        frame->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
        goto loop_check;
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

f32 M03_M03_Operasinger_HandleShot(ScriptState *pSS) {
    enum {
        FlagStageGuardActive = 1 << 0,
        FlagShotByRealGun = 1 << 1,
        FlagShotByPropGun = 1 << 5,
        FlagInRehearsal = 1 << 7,
        FlagOnStage = 1 << 8,
        VirtualStateDead = 3
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operasinger_HandleShot_Frame *frame = (M03_M03_Operasinger_HandleShot_Frame *)pFrame;
    M03_M03_Operasinger_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (frame->weapon == vars->propGun) {
            if (vars->singerFlags & FlagInRehearsal) {
                vars->singerFlags |= FlagShotByPropGun;
                if (vars->singerFlags & FlagOnStage) {
                    vars->singerFlags &= ~FlagShotByRealGun;
                    ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_TheatricalDeathState;
                    __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                    return SC_CONTINUE;
                } else if (!(vars->singerFlags & FlagStageGuardActive)) {
                    ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_AngryAtHitmanState;
                    __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                    return SC_CONTINUE;
                }
            }
        } else if (vars->singerFlags & FlagInRehearsal) {
            if (vars->singerFlags & FlagOnStage) {
                vars->singerFlags |= FlagShotByRealGun;
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_TheatricalDeathState;
                __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
                return SC_CONTINUE;
            } else {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
                    SC_VIRTUAL_STATE(pSS, VirtualStateDead);
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        } else if (vars->singerFlags & FlagOnStage) {
            vars->singerFlags |= FlagShotByRealGun;
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
                SC_VIRTUAL_STATE(pSS, VirtualStateDead);
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 3: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 4: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 5: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 6: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_LeaveStagePerceptionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_SetScriptPriority_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_SetScriptPriority_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_SetScriptPriority_Frame *)pFrame->m_pNextVariables)->priority = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetScriptPriority_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M03_M03_Operasinger_LeaveStageState;
        pScriptVariables->warningCount = 0;
        pScriptVariables->perception.type = ePerceptionType_Sound_FootStep;
        pScriptVariables->perception.level = eInterestlevel_Interesting;
        pScriptVariables->singerFlags = (pScriptVariables->singerFlags & ~2) | 0x200;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_LeaveStagePerceptionState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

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
        pScriptVariables->flag290_9 = 0;
        pScriptVariables->warningCount = 0;
        if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
            pScriptVariables->perception.level = eInterestlevel_Neutral;
            pScriptVariables->perception.type = ePerceptionType_InterestPoint;
            __ob_rt_call(pSS, pFrame, 2, &M03_ClearPriorityOverride_fc);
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

f32 M03_M03_Operasinger_ReturnToStageState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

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
        pScriptVariables->flag290_2 = 0;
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operasinger_ReturnToStageState_run_Children;

f32 M03_M03_Operasinger_ReturnToStageState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, singerFlags)];
        ScriptFlagWord singerFlags;
        u8 pad294[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, lookTarget) - SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, speechHandle)];
        REF lookTarget;
        u8 beforeStageController[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, stageController) - SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, rehearsalController)];
        REF stageController;
        REF stageMark;
    } OperaSingerVariables;
    typedef struct {
        LocalVarEntry header;
        volatile f32 speechRoll;
        volatile s32 runResult;
        volatile s32 walkResult;
    } SingerState11Frame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        struct { u8 runFollowUp : 1; } flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef char check_singer_s11_layout[(sizeof(void *) != 4 || (sizeof(OperaSingerVariables) == 0x2c8 && sizeof(SingerState11Frame) == 0x20 && sizeof(MoveArguments) == 0x24)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Operasinger_ReturnToStageState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const OperaSingerVariables *vars = (const OperaSingerVariables *)pSS->m_pScriptVariables;
    SingerState11Frame *frame = (SingerState11Frame *)pFrame;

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
    case 1:
        if (!vars->singerFlags.bits.b2 && ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0) {
            frame->speechRoll = ScriptImports.Engine__Random() * 4.0f;
            if (frame->speechRoll < 2.0f) {
                if (frame->speechRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/OperaSingerReadyToRehearse/M03_OSRTR_01OpSing");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/OperaSingerReadyToRehearse/M03_OSRTR_02OpSing");
                }
            } else {
                if (frame->speechRoll < 3.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/OperaSingerReadyToRehearse/M03_OSRTR_03OpSing");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/OperaSingerReadyToRehearse/M03_OSRTR_04OpSing");
                }
            }
        }
        if (vars->singerFlags.bits.b11 &&
            500.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->stageMark)) {
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->stageMark;
            move->callback = NULL;
            move->flags.runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        } else {
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->stageMark;
            move->callback = NULL;
            move->flags.runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 2:
        frame->runResult = ((const MoveArguments *)pFrame->m_pNextVariables)->result;
        goto notify_arrived;
    case 3:
        frame->walkResult = ((const MoveArguments *)pFrame->m_pNextVariables)->result;
notify_arrived:
        {
            REF arrivedActor = pSS->m_rThis;
            SF.SendScriptCommand(vars->stageController, MSG_evm03_actorarrived, &arrivedActor, arrivedActor);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 4:
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = vars->lookTarget;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 0.0f;
    case 6:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_LookForLastActorState;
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

f32 M03_M03_Operasinger_LeaveStageState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->runToStage = 0;
        SF.SendScriptCommand(pScriptVariables->bodyguard, MSG_evm03_bodyguardfollowme, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M03_M03_Operasinger_SayComplaint_Frame M03_M03_Operasinger_SayComplaint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operasinger_LeaveStageState_run_Children;

f32 M03_M03_Operasinger_LeaveStageState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M03_M03_Operasinger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operasinger_LeaveStageState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operasinger_LeaveStageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_tellalltoleavestage, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operasinger_SayComplaint_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_StartFollowPathState;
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

void M03_M03_Operasinger_ReturnToStageState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    enum {
        FlagStageGuardActive = 1 << 0,
        FlagShotByRealGun = 1 << 1,
        FlagShotByPropGun = 1 << 5,
        FlagInRehearsal = 1 << 7,
        FlagOnStage = 1 << 8,
        VirtualStateDead = 3
    };

    M03_M03_Operasinger_Variables *vars = pSS->m_pScriptVariables;
    const ScriptActorDamage *damage = (const ScriptActorDamage *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    pSS->m_Flags |= SC_NO_MESSAGES;
    if (!(vars->singerFlags & FlagShotByRealGun) &&
        damage->idamagetype == 1 &&
        damage->rowner == Alllevels_Perceptionconverter_savedHitman) {
        if (damage->rweapon == vars->propGun) {
            if (vars->singerFlags & FlagInRehearsal) {
                vars->singerFlags |= FlagShotByPropGun;
                if (vars->singerFlags & FlagOnStage) {
                    vars->singerFlags &= ~FlagShotByRealGun;
                    ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Operasinger_TheatricalDeathState;
                    __ob_rt_call_state(pSS, frame, 7, &__ob_rt_change_state);
                } else if (!(vars->singerFlags & FlagStageGuardActive)) {
                    ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Operasinger_AngryAtHitmanState;
                    __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
                }
            }
        } else if (vars->singerFlags & FlagInRehearsal) {
            if (vars->singerFlags & FlagOnStage) {
                vars->singerFlags |= FlagShotByRealGun;
                ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Operasinger_TheatricalDeathState;
                __ob_rt_call_state(pSS, frame, 9, &__ob_rt_change_state);
            } else {
                ((ScriptStateTransitionFrame *)frame)->target =
                    SC_VIRTUAL_STATE(pSS, VirtualStateDead);
                __ob_rt_call_state(pSS, frame, 10, &__ob_rt_change_state);
            }
        } else if (vars->singerFlags & FlagOnStage) {
            vars->singerFlags |= FlagShotByRealGun;
        } else {
            ((ScriptStateTransitionFrame *)frame)->target =
                SC_VIRTUAL_STATE(pSS, VirtualStateDead);
            __ob_rt_call_state(pSS, frame, 11, &__ob_rt_change_state);
        }
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    pSS->m_Flags &= (u16)~SC_NO_MESSAGES;
    SF.Free(frame);
}

void M03_M03_Operasinger_ReturnToStageState_on_evm03_actorshotsinger(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_actorshotsinger_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 singerFlags;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    singerFlags = pScriptVariables->singerFlags;
    if (!(singerFlags & 2)) {
        pScriptVariables->singerFlags = (singerFlags & ~2) | ((payload->isShot & 1) * 2);
    }
    if ((pScriptVariables->singerFlags & 3) == 3) {
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operasinger_TheatricalDeathState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Operasinger_ReturnToStageState_on_evm03_hmshouldhavefiredshootnow(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->singerFlags & 0xA3) == 0x80) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operasinger_AngryAtHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operasinger_ReturnToStageState_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_rehearsal_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->singerFlags & 2)) {
        pScriptVariables->moveEnabled = payload->moveEnabled;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operasinger_ActBoysState;
        __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operasinger_ReturnToStageState_on_evm03_singerstartrehearsalcamera(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame *callFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_StartEventCameraWithPosition_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    {
        volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)callFrame;
        vargs->subject = pSS->m_rThis;
        vargs->lookAt = pScriptVariables->lookAt;
        vargs->priority = 1;
        vargs->duration = 9.0f;
        vargs->position = eEventCameraPosition_DefaultPosition;
    }
    __ob_rt_call_any(pSS, &callFrame->header, 6, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
    SF.Free(callFrame);
}

void M03_M03_Operasinger_ReturnToStageState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    M03_M03_Operasinger_Variables *pScriptVariables = pSS->m_pScriptVariables;
    u32 messageData;
    u32 self;

    if ((u32)payload->level >= eInterestlevel_Strange) {
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_tellalltoleavestage, &messageData, self);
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

void M03_M03_Operasinger_ReturnToStageState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordamage:
        M03_M03_Operasinger_ReturnToStageState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_perception:
        M03_M03_Operasinger_ReturnToStageState_on_perception(pSS, msg, pData);
        return;
    case MSG_evm03_hmshouldhavefiredshootnow:
        M03_M03_Operasinger_ReturnToStageState_on_evm03_hmshouldhavefiredshootnow(pSS, msg, pData);
        return;
    case MSG_evm03_rehearsal:
        M03_M03_Operasinger_ReturnToStageState_on_evm03_rehearsal(pSS, msg, pData);
        return;
    case MSG_evm03_singerstartrehearsalcamera:
        M03_M03_Operasinger_ReturnToStageState_on_evm03_singerstartrehearsalcamera(pSS, msg, pData);
        return;
    case MSG_evm03_actorshotsinger:
        M03_M03_Operasinger_ReturnToStageState_on_evm03_actorshotsinger(pSS, msg, pData);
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

void M03_M03_Operasinger_FinishDeathReturnToIdleState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M03_M03_Operasinger_FinishDeathReturnToIdleState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M03_M03_Operasinger_FinishDeathReturnToIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Operasinger_FinishDeathReturnToIdleState_on_perception(pSS, MSG_perception, pData);
        return;
    case MSG_actordamage:
        M03_M03_Operasinger_FinishDeathReturnToIdleState_on_actordamage(pSS, MSG_actordamage, pData);
        return;
    }
    M03_M03_Operasinger_TheatricalDeathState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M03_M03_Operasinger_FinishDeathReturnToIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        pFrame->m_lFunctionIndex = 2;
        return 1.0f;
    case 2:
        SF.SendScriptCommand(pScriptVariables->rehearsalController, MSG_evm03_singerdead, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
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

f32 M03_M03_Operasinger_TheatricalDeathState_enter(ScriptState *pSS) {
    Alllevels_Perceptionconverter_StorePerception_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_StorePerception_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_StorePerception_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->singerFlags & 2) {
            next = (Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
            *(s32 *)&next->type = ePerceptionType_HitmanVisible;
            *(s32 *)&next->level = eInterestlevel_Dangerous;
            *(volatile s32 *)&next->target = *(s32 *)&Alllevels_Perceptionconverter_savedHitman;
            *(volatile s32 *)&next->info = ePerceptionInfo_NONE;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_operasingerisdead, NULL, pSS->m_rThis);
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

void M03_M03_Operasinger_TheatricalDeathState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    if (!(((s32)((M03_M03_Operasinger_Variables *)pSS->m_pScriptVariables)->singerFlags) & 2)) {
        M03_M03_Operasinger_ReturnToStageState_messages(pSS, msg, pData);
    }
}

void M03_M03_Operasinger_TheatricalDeathState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    if (!(((s32)((M03_M03_Operasinger_Variables *)pSS->m_pScriptVariables)->singerFlags) & 2)) {
        M03_M03_Operasinger_ReturnToStageState_messages(pSS, msg, pData);
    }
}

void M03_M03_Operasinger_TheatricalDeathState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Operasinger_TheatricalDeathState_on_perception(pSS, MSG_perception, pData);
        return;
    case MSG_actordamage:
        M03_M03_Operasinger_TheatricalDeathState_on_actordamage(pSS, MSG_actordamage, pData);
        return;
    }
    M03_M03_Operasinger_ReturnToStageState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operasinger_TheatricalDeathState_run_Children;

f32 M03_M03_Operasinger_TheatricalDeathState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;
    u16 clip;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operasinger_TheatricalDeathState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operasinger_TheatricalDeathState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        clip = pScriptVariables->theatricalDeathDieAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        if (pScriptVariables->singerFlags & 2) {
            clip = pScriptVariables->dieOnKneeAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = clip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = pScriptVariables->theatricalDeathLoopAnim;
        *(volatile s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_AccidentKillNotifyState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    case 9:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_StageControllerStandState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 6.0f;
    case 6:
        clip = pScriptVariables->theatricalDeathGetUpAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        SF.SendScriptCommand(pScriptVariables->rehearsalController, MSG_evm03_secretaryapplaudactor, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        pFrame->m_lFunctionIndex = 9;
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

f32 M03_M03_Operasinger_AccidentKillNotifyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Incaccidentkillignoredamage(pSS->m_rThis);
        SF.SendScriptCommand(pScriptVariables->accidentNotifyTarget, MSG_evm03_singerdead, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Operasinger_AccidentKillNotifyState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M03_M03_Operasinger_AccidentKillNotifyState_on_evm03_guardrunningdead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operasinger_FinishDeathReturnToIdleState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Operasinger_AccidentKillNotifyState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M03_M03_Operasinger_AccidentKillNotifyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Operasinger_AccidentKillNotifyState_on_perception(pSS, msg, pData);
        return;
    case MSG_evm03_guardrunningdead:
        M03_M03_Operasinger_AccidentKillNotifyState_on_evm03_guardrunningdead(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M03_M03_Operasinger_AccidentKillNotifyState_on_actordamage(pSS, msg, pData);
        return;
    }
    M03_M03_Operasinger_TheatricalDeathState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M03_M03_Operasinger_AccidentKillNotifyState_run(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    M03_M03_Operasinger_Variables *pScriptVariables;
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
        pFrame->m_lFunctionIndex = 2;
        return 5.0f;
    case 2:
        messageData = 1;
        SF.SendScriptCommand(pScriptVariables->lookTarget, MSG_evm03_dialogchoreactor, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        if (!(pScriptVariables->singerFlags & 0x80)) {
            pFrame->m_lFunctionIndex = 4;
            return 45.0f;
        }
    case 4:
        SF.SendScriptCommand(pScriptVariables->rehearsalController, MSG_evm03_singerdead, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
        return 0.0f;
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

f32 M03_M03_Operasinger_StageControllerStandState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_rehersalover, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M03_M03_Operasinger_LookForLastActorState_on_evm03_lookforlastactor(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Operasinger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->lookForLastActor = 1;
}

void M03_M03_Operasinger_LookForLastActorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_lookforlastactor:
        M03_M03_Operasinger_LookForLastActorState_on_evm03_lookforlastactor(pSS, msg, pData);
        return;
    }
    M03_M03_Operasinger_ReturnToStageState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M03_M03_Operasinger_LookForLastActorState_run(ScriptState *pSS) {
    typedef struct {
        u8 otherFlags;
        u8 : 2;
        u8 lookForLastActor : 1;
        u8 : 5;
        u8 unused[2];
    } LookoutFlags;
    typedef struct {
        u32 beforeFlags[SC_MEMBER_OFFSET(M03_M03_Operasinger_Variables, singerFlags) / sizeof(u32)];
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
    volatile M03_M03_Operasinger_LookForLastActorState_run_Frame *wait = (volatile M03_M03_Operasinger_LookForLastActorState_run_Frame *)pFrame;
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
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_LeaveStageState;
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
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operasinger_LeaveStageState;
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

f32 M03_M03_Operasinger_MoveToTargetIfEnabled(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Operasinger_MoveToTargetIfEnabled_Frame *vframe;
    LocalVarEntry *child;
    s8 moveEnabled;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operasinger_MoveToTargetIfEnabled_Frame *)pFrame;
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
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->stageTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 2) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->stageTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 3) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->stageTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 4) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->stageTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->stageTarget;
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

void M03_M03_Operasinger_StaticImports(ScriptState *pSS) {
}

void M03_M03_Operasinger_Initialize(void) {
}

f32 M03_M03_Operasinger_PlayPausableSpeech(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 playbackId;
    M03_M03_Operasinger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        playbackId = ScriptImports.Zhm3Actor__Playresourceasspeech(pSS->m_rThis, pScriptVariables->speechResource);
        pScriptVariables->speechHandle = playbackId;
        ScriptImports.Silevelcontrol__Audioaddpauseobject((u32)playbackId);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operasinger_StopSpeech(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Operasinger_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Operasinger_UnpackStaticResources(ScriptState *pSS) {
}
