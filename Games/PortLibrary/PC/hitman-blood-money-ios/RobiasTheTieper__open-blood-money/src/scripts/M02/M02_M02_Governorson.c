#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M02_M02_GOVERNORSON_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 sonFlags; \
        struct { \
            u8 lapDanceFinishPending : 1; \
            u8 aphroDrinkAnnounced : 1; \
            u8 isStanding : 1; \
            u8 sonInRoom : 1; \
            u8 hitmanInRoom : 1; \
            u8 drankAphrodisiac : 1; \
            u8 jacuzziCrashed : 1; \
            u8 lapDanceRequested : 1; \
            u8 grothoCalled : 1; \
            u8 lapDanceActive : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF bunnyCaller; \
    REF lapDanceSeat; \
    REF bunny; \
    REF drinkGlass; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    walkToTargetWaypoint; \
    REF jacuzziController; \
    REF returnLookTarget; \
    REF importedRef2B0; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    respondToCallWaypoint; \
    REF sitSpot; \
    REF seatTarget; \
    REF bartender; \
    anim drinkClip; \
    anim sitIdleClip; \
    anim sitLoopClip; \
    anim grottoClip; \
    anim jacuzziIdleClip; \
    anim declineClip; \
    anim smokingAnim; \
    u8 unknown2D2[2];

typedef struct {
    M02_M02_GOVERNORSON_VARIABLES
} M02_M02_Governorson_Variables;
typedef char check_m02_m02_governorson_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_Variables) == 0x2d4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
    sptr timerResult;
    ZSC_EVENT resetEvent;
} M02_M02_Governorson_RespondToGrothoCall_Frame;
typedef char check_m02_m02_governorson_respondtogrothocall_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_RespondToGrothoCall_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF item;
} M02_M02_Governorson_CheckItemInfection_Frame;
typedef char check_m02_m02_governorson_checkiteminfection_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_CheckItemInfection_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 stageIndex;
} M02_M02_Governorson_PlayOrgyRoomComment_Frame;
typedef char check_m02_m02_governorson_playorgyroomcomment_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_PlayOrgyRoomComment_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult1;
    s32 speechResult2;
    s32 speechResult3;
    s32 speechResult4;
    s32 speechResult5;
    f32 speechRoll;
} M02_M02_Governorson_PlayRandomIdleSpeech_Frame;
typedef char check_m02_m02_governorson_playrandomidlespeech_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_PlayRandomIdleSpeech_Frame) == 0x2c) ? 1 : -1];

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
    s32 idleCycles;
    u8 unknown1C[12];
    REF glassRef;
    u8 unknown2C[12];
} M02_M02_Governorson_PlaySeatedAnimation_Frame;
typedef char check_m02_m02_governorson_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_PlaySeatedAnimation_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
    f32 idleRoll;
} M02_M02_Governorson_SpeakIdleLineOrCallForDrink_Frame;
typedef char check_m02_m02_governorson_speakidlelineorcallfordrink_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_SpeakIdleLineOrCallForDrink_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M02_M02_Governorson_WalkToTargetState_run_Frame;
typedef char check_m02_m02_governorson_walktotargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_WalkToTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M02_M02_Governorson_RespondToCallState_run_Frame;
typedef char check_m02_m02_governorson_respondtocallstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_RespondToCallState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M02_M02_Governorson_SitDownState_run_Frame;
typedef char check_m02_m02_governorson_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_SitDownState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    REF seat;
    u8 unknown1C[12];
    v3 approachPosition;
} M02_M02_Governorson_LapDanceState_run_Frame;
typedef char check_m02_m02_governorson_lapdancestate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Governorson_LapDanceState_run_Frame) == 0x34) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_BeginInfectionCountdown_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SetSitAnimations_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_RegisterRadioChannel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_LoadWeaponSettings_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAnxiousMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDownWithAnimations_fc;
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
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M02_M02_Governorson_CheckItemInfection_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_RespondToGrothoCall_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_SpeakIdleLineOrCallForDrink_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_WalkToTargetState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_WalkToTargetState_run_fc;
const STATECONTROLLER M02_M02_Governorson_WalkToTargetState;
const FUNCTIONCONTROLLER M02_M02_Governorson_RespondToCallState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_RespondToCallState_run_fc;
const STATECONTROLLER M02_M02_Governorson_RespondToCallState;
const FUNCTIONCONTROLLER M02_M02_Governorson_SitDownState_run_fc;
const STATECONTROLLER M02_M02_Governorson_SitDownState;
const FUNCTIONCONTROLLER M02_M02_Governorson_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_OnStandUp_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_PlayOrgyRoomComment_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_PlayRandomIdleSpeech_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_LapDanceState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_LapDanceState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Governorson_LapDanceState_run_fc;
const STATECONTROLLER M02_M02_Governorson_LapDanceState;
const FUNCTIONCONTROLLER M02_M02_Governorson_root_run_fc;
const STATECONTROLLER M02_M02_Governorson_root;
const FUNCTIONCONTROLLER M02_M02_Governorson_PlaySeatedAnimation_fc;
f32 M02_M02_Governorson_CheckItemInfection(ScriptState *pSS);
f32 M02_M02_Governorson_RespondToGrothoCall(ScriptState *pSS);
f32 M02_M02_Governorson_SpeakIdleLineOrCallForDrink(ScriptState *pSS);
f32 M02_M02_Governorson_root_enter(ScriptState *pSS);
f32 M02_M02_Governorson_WalkToTargetState_enter(ScriptState *pSS);
f32 M02_M02_Governorson_WalkToTargetState_run(ScriptState *pSS);
f32 M02_M02_Governorson_RespondToCallState_enter(ScriptState *pSS);
f32 M02_M02_Governorson_RespondToCallState_run(ScriptState *pSS);
f32 M02_M02_Governorson_SitDownState_run(ScriptState *pSS);
void M02_M02_Governorson_Imports(ScriptState *pSS);
void M02_M02_Governorson_on_evm02_cometogrotho(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_evm02_drinkserved(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_evm11_abortlapdance(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_evm11_lapdancenow(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_m02_drinkaphro(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_m02_govsoninroom(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_m02_govsonoutroom(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_m02_hminroom(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_m02_hmoutroom(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_m02_jacuzzicrash(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_m02_sayidle(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Governorson_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Governorson_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M02_M02_Governorson_OnStandUp(ScriptState *pSS);
void M02_M02_Governorson_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Governorson_PlayOrgyRoomComment(ScriptState *pSS);
f32 M02_M02_Governorson_PlayRandomIdleSpeech(ScriptState *pSS);
f32 M02_M02_Governorson_LapDanceState_enter(ScriptState *pSS);
f32 M02_M02_Governorson_LapDanceState_destroy(ScriptState *pSS);
f32 M02_M02_Governorson_LapDanceState_run(ScriptState *pSS);
f32 M02_M02_Governorson_root_run(ScriptState *pSS);
void M02_M02_Governorson_StaticImports(ScriptState *pSS);
void M02_M02_Governorson_Initialize(void);
f32 M02_M02_Governorson_PlaySeatedAnimation(ScriptState *pSS);
void M02_M02_Governorson_UnpackResources(ScriptState *pSS);
void M02_M02_Governorson_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Governorson_functions[] = {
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
    &M02_M02_Governorson_PlaySeatedAnimation_fc,
    &M02_M02_Governorson_DisableUpperBodyHoldAnimations_fc,
    &M02_M02_Governorson_OnStandUp_fc,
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
    &M02_M02_Governorson_SpeakIdleLineOrCallForDrink_fc,
    &M02_M02_Governorson_RespondToGrothoCall_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M02_M02_Governorson_virtual_states[] = {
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
    &M02_M02_Governorson_RespondToCallState,
    &M02_M02_Governorson_WalkToTargetState,
};
const FUNCTIONCONTROLLER M02_M02_Governorson_CheckItemInfection_fc = { M02_M02_Governorson_CheckItemInfection, sizeof(M02_M02_Governorson_CheckItemInfection_Frame), 0, 0 };
static unsigned short M02_M02_Governorson_RespondToGrothoCall_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M02_M02_Governorson_RespondToGrothoCall_Frame, timerResult), SC_MEMBER_END(M02_M02_Governorson_RespondToGrothoCall_Frame, timerResult), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M02_M02_Governorson_RespondToGrothoCall_Frame, resetEvent), SC_MEMBER_END(M02_M02_Governorson_RespondToGrothoCall_Frame, resetEvent.pData), FIXUP_END };
const FUNCTIONCONTROLLER M02_M02_Governorson_RespondToGrothoCall_fc = { M02_M02_Governorson_RespondToGrothoCall, sizeof(M02_M02_Governorson_RespondToGrothoCall_Frame), SC_LOCALS_SIZE(M02_M02_Governorson_RespondToGrothoCall_Frame, speechResult), M02_M02_Governorson_RespondToGrothoCall_fc_strings };
const FUNCTIONCONTROLLER M02_M02_Governorson_SpeakIdleLineOrCallForDrink_fc = { M02_M02_Governorson_SpeakIdleLineOrCallForDrink, sizeof(M02_M02_Governorson_SpeakIdleLineOrCallForDrink_Frame), SC_LOCALS_SIZE(M02_M02_Governorson_SpeakIdleLineOrCallForDrink_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_root_enter_fc = { M02_M02_Governorson_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_WalkToTargetState_enter_fc = { M02_M02_Governorson_WalkToTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_WalkToTargetState_run_fc = { M02_M02_Governorson_WalkToTargetState_run, sizeof(M02_M02_Governorson_WalkToTargetState_run_Frame), SC_LOCALS_SIZE(M02_M02_Governorson_WalkToTargetState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_RespondToCallState_enter_fc = { M02_M02_Governorson_RespondToCallState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_RespondToCallState_run_fc = { M02_M02_Governorson_RespondToCallState_run, sizeof(M02_M02_Governorson_RespondToCallState_run_Frame), SC_LOCALS_SIZE(M02_M02_Governorson_RespondToCallState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_SitDownState_run_fc = { M02_M02_Governorson_SitDownState_run, sizeof(M02_M02_Governorson_SitDownState_run_Frame), SC_LOCALS_SIZE(M02_M02_Governorson_SitDownState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_DisableUpperBodyHoldAnimations_fc = { M02_M02_Governorson_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_OnStandUp_fc = { M02_M02_Governorson_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_PlayOrgyRoomComment_fc = { M02_M02_Governorson_PlayOrgyRoomComment, sizeof(M02_M02_Governorson_PlayOrgyRoomComment_Frame), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_PlayRandomIdleSpeech_fc = { M02_M02_Governorson_PlayRandomIdleSpeech, sizeof(M02_M02_Governorson_PlayRandomIdleSpeech_Frame), SC_LOCALS_SIZE(M02_M02_Governorson_PlayRandomIdleSpeech_Frame, speechResult1), 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_LapDanceState_enter_fc = { M02_M02_Governorson_LapDanceState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_LapDanceState_destroy_fc = { M02_M02_Governorson_LapDanceState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_LapDanceState_run_fc = { M02_M02_Governorson_LapDanceState_run, sizeof(M02_M02_Governorson_LapDanceState_run_Frame), SC_LOCALS_SIZE(M02_M02_Governorson_LapDanceState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_root_run_fc = { M02_M02_Governorson_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Governorson_PlaySeatedAnimation_fc = { M02_M02_Governorson_PlaySeatedAnimation, sizeof(M02_M02_Governorson_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M02_M02_Governorson_PlaySeatedAnimation_Frame, frameFlags), 0 };
const STATECONTROLLER M02_M02_Governorson_root = { &M02_M02_Governorson_root_run_fc, &M02_M02_Governorson_root_enter_fc, 0, 0, M02_M02_Governorson_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M02_M02_Governorson_WalkToTargetState = { &M02_M02_Governorson_WalkToTargetState_run_fc, &M02_M02_Governorson_WalkToTargetState_enter_fc, 0, 0, M02_M02_Governorson_functions, 2, 5, &M02_M02_Governorson_root, 0 };
const STATECONTROLLER M02_M02_Governorson_RespondToCallState = { &M02_M02_Governorson_RespondToCallState_run_fc, &M02_M02_Governorson_RespondToCallState_enter_fc, 0, 0, M02_M02_Governorson_functions, 2, 5, &M02_M02_Governorson_root, 0 };
const STATECONTROLLER M02_M02_Governorson_SitDownState = { &M02_M02_Governorson_SitDownState_run_fc, 0, 0, 0, M02_M02_Governorson_functions, 2, 5, &M02_M02_Governorson_root, 0 };
const STATECONTROLLER M02_M02_Governorson_LapDanceState = { &M02_M02_Governorson_LapDanceState_run_fc, &M02_M02_Governorson_LapDanceState_enter_fc, &M02_M02_Governorson_LapDanceState_destroy_fc, 0, M02_M02_Governorson_functions, 2, 5, &M02_M02_Governorson_root, 0 };
static const SCRIPTIMPORT M02_M02_Governorson_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Governorson_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M02_M02_Governorson = {
    "M02_M02_Governorson",
    sizeof(M02_M02_Governorson_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M02_M02_Governorson_root,
    &__ob_script_Alllevels_Civilian,
    M02_M02_Governorson_virtual_states,
    M02_M02_Governorson_ProcessMessage,
    M02_M02_Governorson_Initialize,
    M02_M02_Governorson_statics,
    M02_M02_Governorson_Imports,
    M02_M02_Governorson_StaticImports,
    M02_M02_Governorson_UnpackResources,
    M02_M02_Governorson_UnpackStaticResources,
    M02_M02_Governorson_properties
};

f32 M02_M02_Governorson_CheckItemInfection(ScriptState *pSS) {
    typedef struct {
        u32 : 5;
        u32 drankAphrodisiac : 1;
        u32 : 26;
    } GovernorSonFlags;
    typedef struct {
        u8 beforeInfectionType[SC_MEMBER_OFFSET(M02_M02_Governorson_Variables, status) + 3];
        s8 infectionType;
        u8 beforeFlags[SC_MEMBER_OFFSET(M02_M02_Governorson_Variables, sonFlags) - SC_MEMBER_OFFSET(M02_M02_Governorson_Variables, secondsUntilDizzy)];
        GovernorSonFlags flags;
    } GovernorSonVariables;
    typedef struct {
        LocalVarEntry header;
        s32 secondsUntilDizzy;
    } InfectionArguments;
    enum { InfectionPoison = 13,
        InfectionSedative = 14,
        InfectionAphrodisiac = 17 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const volatile M02_M02_Governorson_CheckItemInfection_Frame *vframe = (const volatile M02_M02_Governorson_CheckItemInfection_Frame *)pFrame;
    GovernorSonVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(InfectionArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(InfectionArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->infectionType = ScriptImports.Zhm3Actor__Getiteminfectiontype(
            pSS->m_rThis, vframe->item);
        if (variables->infectionType == InfectionPoison) {
            ((InfectionArguments *)pFrame->m_pNextVariables)->secondsUntilDizzy = 3;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
            return SC_CONTINUE;
        }
        if (variables->infectionType == InfectionSedative) {
            ((InfectionArguments *)pFrame->m_pNextVariables)->secondsUntilDizzy = 10;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
            return SC_CONTINUE;
        }
        if (variables->infectionType == InfectionAphrodisiac) {
            variables->flags.drankAphrodisiac = 1;
        }
        break;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame Alllevels_Basefunc_SendDelayedMessageInFork;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Governorson_RespondToGrothoCall_Children;

f32 M02_M02_Governorson_RespondToGrothoCall(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 speechResult;
        volatile sptr timerResult;
        volatile ZSC_EVENT resetEvent;
    } GovernorSonF182Frame;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localePath;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        sptr threadResult;
        f32 delay;
        REF target;
        ZSC_EVENT event;
    } DelayedEventArguments;
    enum { CallFrameSize = sizeof(M02_M02_Governorson_RespondToGrothoCall_Children),
        FlagAcceptCall = 0x20,
        MsgResetCall = MSG_m02_sayidle };
    u8 responseDeclined[1];
    u8 responseAccepted[1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Governorson_Variables *vars = pSS->m_pScriptVariables;
    GovernorSonF182Frame *frame = (GovernorSonF182Frame *)pFrame;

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
        REF caller = vars->bunnyCaller;
        if (caller != 0) {
            if (!(vars->sonFlags & FlagAcceptCall)) {
                responseDeclined[0] = 0;
                SF.SendCommand(caller, MSG_evm02_grothocallresponse, responseDeclined, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 2)) {
                    return 0.0f;
                }
            case 2: {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animArgs;
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M02/Dialogue/SweetheartSwimAndGovSon2/M02_SSAGS2_02GovSon");
                animArgs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                animArgs->clip = vars->declineClip;
                animArgs->playbackMode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
            } else {
                responseAccepted[0] = 1;
                SF.SendCommand(caller, MSG_evm02_grothocallresponse, responseAccepted, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                ((volatile SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Dialogue/SweetHeartSwimAndGovSon1/M02_SSAGS1_02GovSon";
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        } else {
            if (vars->drinkGlass != 0) {
                vars->grothoCalled = 1;
            }
            break;
        }
    }
    case 3: {
        volatile DelayedEventArguments *ev = (volatile DelayedEventArguments *)pFrame->m_pNextVariables;
        frame->resetEvent.pData = NULL;
        vars->bunnyCaller = 0;
        frame->resetEvent.zmsg = MsgResetCall;
        ev->target = pSS->m_rThis;
        ev->event = frame->resetEvent;
        ev->delay = 15.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->timerResult = ((const volatile DelayedEventArguments *)pFrame->m_pNextVariables)->threadResult;
        break;
    case 6:
        frame->speechResult = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Governorson_RespondToCallState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M02_M02_Governorson_PlayRandomIdleSpeech_Frame M02_M02_Governorson_PlayRandomIdleSpeech;
} M02_M02_Governorson_SpeakIdleLineOrCallForDrink_Children;

f32 M02_M02_Governorson_SpeakIdleLineOrCallForDrink(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 speechResult;
        volatile f32 idleRoll;
    } GovernorSonF181Frame;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localePath;
    } SpeechArguments;
    enum { CallFrameSize = sizeof(M02_M02_Governorson_SpeakIdleLineOrCallForDrink_Children) };
    REF messageSender;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Governorson_Variables *vars = pSS->m_pScriptVariables;
    GovernorSonF181Frame *frame = (GovernorSonF181Frame *)pFrame;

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
        if (vars->drinkGlass != 0) {
            break;
        }
        frame->idleRoll = ScriptImports.Engine__Random();
        if (frame->idleRoll < 0.3f) {
            if (frame->idleRoll < 0.15f) {
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Oneliners/GovernorsSonIdles/M02_GSI_04GovSon";
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        } else {
            __ob_rt_call(pSS, pFrame, 3, &M02_M02_Governorson_PlayRandomIdleSpeech_fc);
            return SC_CONTINUE;
        }
    case 3:
request_drink:
        messageSender = pSS->m_rThis;
        SF.SendCommand(vars->bartender, MSG_evm02_servedrink, &messageSender, messageSender);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
        break;
    case 2:
        frame->speechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto request_drink;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Governorson_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Governorson_Variables *pScriptVariables;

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
        pScriptVariables->sitIdleClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Jacuzzi_GetIn");
        pScriptVariables->sitLoopClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Jacuzzi_GetOut");
        pScriptVariables->jacuzziIdleClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Jacuzzi_Sit");
        pScriptVariables->drinkClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Jacuzzi_Drink");
        pScriptVariables->declineClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Slap_Bunny");
        pScriptVariables->smokingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/Smoking");
        pScriptVariables->grottoClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/LapDance");
        pScriptVariables->drinkGlass = 0;
        pScriptVariables->bunnyCaller = 0;
        pScriptVariables->drankAphrodisiac = 0;
        pScriptVariables->grothoCalled = 0;
        pScriptVariables->jacuzziCrashed = 0;
        pScriptVariables->aphroDrinkAnnounced = 0;
        pScriptVariables->sonInRoom = 0;
        pScriptVariables->hitmanInRoom = 0;
        pScriptVariables->lapDanceActive = 0;
        pScriptVariables->isStanding = 1;
        pScriptVariables->lapDanceFinishPending = 0;
        pScriptVariables->lapDanceRequested = 0;
        pScriptVariables->idleState = &M02_M02_Governorson_SitDownState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Governorson_WalkToTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Governorson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Governorson_WalkToTargetState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Governorson_WalkToTargetState_run_Children;

f32 M02_M02_Governorson_WalkToTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Governorson_WalkToTargetState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M02_M02_Governorson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Governorson_WalkToTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Governorson_WalkToTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Governorson_WalkToTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        args->waypoint = (uptr)pScriptVariables->walkToTargetWaypoint;
        args->followUp = NULL;
        args->faceWaypoint = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M02_M02_Governorson_SitDownState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)next)->result;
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

f32 M02_M02_Governorson_RespondToCallState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Governorson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Governorson_RespondToCallState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Governorson_RespondToCallState_run_Children;

f32 M02_M02_Governorson_RespondToCallState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Governorson_RespondToCallState_run_Frame *frame;
    M02_MoveToTarget_Frame *next;
    LocalVarEntry *child;
    M02_M02_Governorson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Governorson_RespondToCallState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Governorson_RespondToCallState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Governorson_RespondToCallState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->respondToCallWaypoint;
        args->followCallback = NULL;
        args->flag18_0 = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M02_M02_Governorson_LapDanceState;
        frame->callResult = next->result;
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

typedef union {
    Alllevels_Human_SetSitAnimations_Frame Alllevels_Human_SetSitAnimations;
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
} M02_M02_Governorson_SitDownState_run_Children;

f32 M02_M02_Governorson_SitDownState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        u8 options;
        u8 pad15[3];
        u32 postureMode;
        s32 reserved;
        REF seat;
    } SitExecuteArguments;
    enum { CallFrameSize = sizeof(M02_M02_Governorson_SitDownState_run_Children),
        FlagSkipSitting = 0x40 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Governorson_SitDownState_run_Frame *frame = (M02_M02_Governorson_SitDownState_run_Frame *)pFrame;
    const M02_M02_Governorson_Variables *vars = pSS->m_pScriptVariables;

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
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->sitSpot;
        move->callback = NULL;
        move->moveFlags |= 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        MoveArguments *prev = (MoveArguments *)pFrame->m_pNextVariables;
        frame->moveResult = prev->moveResult;
        if (!(vars->sonFlags & FlagSkipSitting)) {
            volatile Alllevels_Human_SetSitAnimations_Frame *setup = (volatile Alllevels_Human_SetSitAnimations_Frame *)prev;
            setup->sitDown = vars->sitIdleClip;
            setup->getUp = vars->sitLoopClip;
            setup->getUpFast = vars->sitLoopClip;
            setup->afterSitDown = 0;
            setup->optionalClipA = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SetSitAnimations_fc);
            return SC_CONTINUE;
        }
        pFrame->m_lFunctionIndex = 5;
        return SC_SUSPEND;
    }
    case 3: {
        volatile SitExecuteArguments *sit = (volatile SitExecuteArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Human_SitDownWithAnimations_Frame *vargs = (volatile Alllevels_Human_SitDownWithAnimations_Frame *)sit;
            vargs->duration = 0;
            vargs->usePoint = vars->seatTarget;
            vargs->bodyPosition = 3;
        }
        sit->options &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_SitDownWithAnimations_fc);
        return SC_CONTINUE;
    }
    case 4:
        goto restart_loop;
    case 5:
    default:
restart_loop:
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

void M02_M02_Governorson_Imports(ScriptState *pSS) {
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->bartender, sizeof(pScriptVariables->bartender));
    SF.Input(&pScriptVariables->importedRef2B0, sizeof(pScriptVariables->importedRef2B0));
    SF.Input(&pScriptVariables->seatTarget, sizeof(pScriptVariables->seatTarget));
    SF.Input(&pScriptVariables->respondToCallWaypoint, sizeof(pScriptVariables->respondToCallWaypoint));
    SF.Input(&pScriptVariables->walkToTargetWaypoint, sizeof(pScriptVariables->walkToTargetWaypoint));
    SF.Input(&pScriptVariables->jacuzziController, sizeof(pScriptVariables->jacuzziController));
    SF.Input(&pScriptVariables->sitSpot, sizeof(pScriptVariables->sitSpot));
    SF.Input(&pScriptVariables->returnLookTarget, sizeof(pScriptVariables->returnLookTarget));
    SF.Input(&pScriptVariables->lapDanceSeat, sizeof(pScriptVariables->lapDanceSeat));
    SF.Input(&pScriptVariables->bunny, sizeof(pScriptVariables->bunny));
}

void M02_M02_Governorson_on_evm02_cometogrotho(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_cometogrotho_Payload *payload = pData;
    ((M02_M02_Governorson_Variables *)pSS->m_pScriptVariables)->bunnyCaller = payload->bunnyCaller;
}

void M02_M02_Governorson_on_evm02_drinkserved(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_drinkserved_Payload *payload = pData;
    ((M02_M02_Governorson_Variables *)pSS->m_pScriptVariables)->drinkGlass = payload->drinkGlass;
}

void M02_M02_Governorson_on_evm11_abortlapdance(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    if ((pScriptVariables->actorFlags & HUMAN_FLAG_IGNORES_RESERVATIONS) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        __ob_rt_call(pSS, frame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M02_M02_Governorson_on_evm11_lapdancenow(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->lapDanceRequested = 1;
}

void M02_M02_Governorson_on_m02_drinkaphro(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->aphroDrinkAnnounced = 1;
}

void M02_M02_Governorson_on_m02_govsoninroom(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->sonInRoom = 1;
}

void M02_M02_Governorson_on_m02_govsonoutroom(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->sonInRoom = 0;
}

void M02_M02_Governorson_on_m02_hminroom(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInRoom = 1;
}

void M02_M02_Governorson_on_m02_hmoutroom(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInRoom = 0;
}

void M02_M02_Governorson_on_m02_jacuzzicrash(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->jacuzziCrashed = 1;
}

void M02_M02_Governorson_on_m02_sayidle(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M02_M02_Governorson_PlayRandomIdleSpeech_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->actorFlags & HUMAN_FLAG_IGNORES_RESERVATIONS) && !(pScriptVariables->sonFlags & 0x200) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        __ob_rt_call(pSS, callFrame, 8, &M02_M02_Governorson_PlayRandomIdleSpeech_fc);
    }
    SF.Free(callFrame);
}

void M02_M02_Governorson_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Governorson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->subject == Alllevels_Perceptionconverter_savedHitman) && (pScriptVariables->sonFlags & 0x200)) {
        SF.SendScriptCommand(pScriptVariables->bunny, MSG_evm11_abortlapdance, NULL, pSS->m_rThis);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Governorson_WalkToTargetState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M02_M02_Governorson_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 result;
    s32 resume;
    M02_M02_Governorson_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DisableUpperBodyHoldAnimations_fc);
        return SC_CONTINUE;
    case 2:
        if (pScriptVariables->sonFlags & 0x200) {
            break;
        }
        messageData = 1;
        SF.SendCommand(pScriptVariables->jacuzziController, MSG_evm02_govsoninjacuzzi, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pScriptVariables->grothoCalled = 0;
        break;
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M02_M02_Governorson_OnStandUp(ScriptState *pSS) {
    enum { CallFrameSize = sizeof(LocalVarEntry),
        FlagInGrotto = 0x200,
        MsgEndGrottoScene = MSG_evm11_abortlapdance };
    ScriptBool inJacuzzi;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Governorson_Variables *vars = pSS->m_pScriptVariables;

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
        if (vars->sonFlags & FlagInGrotto) {
            vars->isStanding = 1;
            vars->lapDanceActive = 0;
            if (!vars->lapDanceFinishPending) {
                SF.SendScriptCommand(vars->bunny, MsgEndGrottoScene, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 2)) {
                    return 0.0f;
                }
            } else {
                vars->lapDanceFinishPending = 0;
            }
        } else {
            inJacuzzi = 0;
            SF.SendCommand(vars->jacuzziController, MSG_evm02_govsoninjacuzzi, &inJacuzzi, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 2:
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Governorson_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m02_jacuzzicrash:
        M02_M02_Governorson_on_m02_jacuzzicrash(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        M02_M02_Governorson_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_evm11_abortlapdance:
        M02_M02_Governorson_on_evm11_abortlapdance(pSS, msg, pData);
        return;
    case MSG_evm11_lapdancenow:
        M02_M02_Governorson_on_evm11_lapdancenow(pSS, msg, pData);
        return;
    case MSG_m02_drinkaphro:
        M02_M02_Governorson_on_m02_drinkaphro(pSS, msg, pData);
        return;
    case MSG_m02_govsoninroom:
        M02_M02_Governorson_on_m02_govsoninroom(pSS, msg, pData);
        return;
    case MSG_m02_sayidle:
        M02_M02_Governorson_on_m02_sayidle(pSS, msg, pData);
        return;
    case MSG_evm02_cometogrotho:
        M02_M02_Governorson_on_evm02_cometogrotho(pSS, msg, pData);
        return;
    case MSG_m02_hminroom:
        M02_M02_Governorson_on_m02_hminroom(pSS, msg, pData);
        return;
    case MSG_m02_hmoutroom:
        M02_M02_Governorson_on_m02_hmoutroom(pSS, msg, pData);
        return;
    case MSG_m02_govsonoutroom:
        M02_M02_Governorson_on_m02_govsonoutroom(pSS, msg, pData);
        return;
    case MSG_evm02_drinkserved:
        M02_M02_Governorson_on_evm02_drinkserved(pSS, msg, pData);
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

f32 M02_M02_Governorson_PlayOrgyRoomComment(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 comment;
    } NumberedCommentFrame;
    typedef char check_numbered_comment_frame[(sizeof(void *) != 4 || sizeof(NumberedCommentFrame) == 0x18) ? 1 : -1];
    NumberedCommentFrame *frame = (NumberedCommentFrame *)__ob_rt_frame(pSS);

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            switch (frame->comment) {
            case 1:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/OrgyRoomComments/M11_ORC_01GMC");
                break;
            case 2:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/OrgyRoomComments/M11_ORC_02GMC");
                break;
            case 3:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/OrgyRoomComments/M11_ORC_03GMC");
                break;
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Governorson_PlayRandomIdleSpeech(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 speechResult1;
        s32 speechResult2;
        s32 speechResult3;
        s32 speechResult4;
        s32 speechResult5;
        volatile f32 speechRoll;
    } GovernorSonIdleFrame;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localePath;
    } SpeechArguments;
    typedef char check_governorson_idle_layout[(sizeof(void *) != 4 || (sizeof(GovernorSonIdleFrame) == 0x2c && sizeof(SpeechArguments) == 0x1c)) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    GovernorSonIdleFrame *frame = (GovernorSonIdleFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(SpeechArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SpeechArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->speechRoll = ScriptImports.Engine__Random();
        if (frame->speechRoll < 0.6f) {
            if (frame->speechRoll < 0.4f) {
                if (frame->speechRoll < 0.2f) {
                    ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                        "/M02/Oneliners/GovernorsSonIdles/M02_GSI_01GovSon";
                    __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
                    return SC_CONTINUE;
                }
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Oneliners/GovernorsSonIdles/M02_GSI_02GovSon";
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Oneliners/GovernorsSonIdles/M02_GSI_03GovSon";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        } else {
            if (frame->speechRoll < 0.8f) {
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Oneliners/GovernorsSonIdles/M02_GSI_05GovSon";
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Oneliners/GovernorsSonIdles/M02_GSI_06GovSon";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 2:
        frame->speechResult1 = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 3:
        frame->speechResult2 = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 4:
        frame->speechResult3 = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 5:
        frame->speechResult4 = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 6:
        frame->speechResult5 = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Governorson_LapDanceState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Governorson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Governorson_LapDanceState;
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Governorson_LapDanceState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
} M02_M02_Governorson_LapDanceState_run_Children;

f32 M02_M02_Governorson_LapDanceState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord approachResult;
        REF seat;
        v3 seatDirection;
        v3 approachPosition;
    } LapDanceFrame;
    typedef char check_lap_dance_frame[(sizeof(void *) != 4 || sizeof(LapDanceFrame) == 0x34) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        const FUNCTIONCONTROLLER *followUp;
        v3 destination;
    } MoveArguments;
    typedef char check_move_arguments[(sizeof(void *) != 4 || sizeof(MoveArguments) == 0x28) ? 1 : -1];
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    M02_M02_Governorson_Variables *variables;
    LapDanceFrame *lapDance;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    lapDance = (LapDanceFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M02_M02_Governorson_LapDanceState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Governorson_LapDanceState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        lapDance->seat = variables->lapDanceSeat;
        ScriptImports.Zgeom__Getposdir(((volatile LapDanceFrame *)lapDance)->seat, &lapDance->approachPosition, &lapDance->seatDirection);
        ScriptImports.Math__Vscalar(&lapDance->seatDirection, &lapDance->seatDirection, -130.0f);
        ScriptImports.Math__Vadd(&lapDance->approachPosition, &lapDance->approachPosition, &lapDance->seatDirection);
        {
            volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *args = (volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables;
            args->destination = ((volatile LapDanceFrame *)lapDance)->approachPosition;
            args->followUp = NULL;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        lapDance->approachResult = ((MoveArguments *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(variables->bunny, MSG_evm11_comeandlapdancewoman, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        variables->idleState = &M02_M02_Governorson_WalkToTargetState;
        variables->lapDanceFinishPending = 0;
        variables->lapDanceActive = 1;
        {
            volatile Alllevels_Human_SitDownWithAnimations_Frame *args = (volatile Alllevels_Human_SitDownWithAnimations_Frame *)pFrame->m_pNextVariables;
            args->duration = 0;
            args->usePoint = variables->lapDanceSeat;
            args->bodyPosition = 0;
            args->staySeated = 0;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_SitDownWithAnimations_fc);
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

f32 M02_M02_Governorson_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Governorson_root_enter_fc);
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

void M02_M02_Governorson_StaticImports(ScriptState *pSS) {
}

void M02_M02_Governorson_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_SaveInterruptedState_Frame Alllevels_Human_SaveInterruptedState;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M02_M02_Governorson_CheckItemInfection_Frame M02_M02_Governorson_CheckItemInfection;
    M02_M02_Governorson_PlayOrgyRoomComment_Frame M02_M02_Governorson_PlayOrgyRoomComment;
    M02_M02_Governorson_RespondToGrothoCall_Frame M02_M02_Governorson_RespondToGrothoCall;
    M02_M02_Governorson_SpeakIdleLineOrCallForDrink_Frame M02_M02_Governorson_SpeakIdleLineOrCallForDrink;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Governorson_PlaySeatedAnimation_Children;

f32 M02_M02_Governorson_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 grabFlags;
        u8 pad15[3];
        volatile s32 idleCycles;
        v3 glassDir;
        volatile REF glassRef;
        v3 glassPos;
    } GovernorSonF144Frame;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
    } CheckItemInfectionArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 stageIndex;
    } StageNotifyArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 succeeded;
        u8 pad15[3];
        REF actor;
        REF item;
    } ItemAttachArguments;
    enum {
        BaseCallFrameSize = sizeof(M02_M02_Governorson_PlaySeatedAnimation_Children),
        SlotFinishPriority = 3,
        FlagDrinkingMode = 0x200,
        FlagHasGlass = 0x100,
        FlagBunnyArrived = 0x80,
        FlagNeedWaitMask = 0x84,
        FlagSwitchToGrotto = 0x10,
        FlagHasReturnedGlass = 2,
        FlagGrottoDone = 0x20,
        MsgEndGrottoScene = MSG_evm11_abortlapdance
    };
    u16 callFrameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Governorson_Variables *vars = pSS->m_pScriptVariables;
    GovernorSonF144Frame *frame = (GovernorSonF144Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinishPriority)->m_lInputSize;
        if (callFrameSize < slotSize) {
            callFrameSize = slotSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(callFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = callFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->sonFlags & FlagDrinkingMode) {
            if ((vars->sonFlags & FlagNeedWaitMask) != FlagBunnyArrived) {
                vars->isStanding = 0;
                ((volatile LookArguments *)pFrame->m_pNextVariables)->target = 0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                return SC_CONTINUE;
            }
after_wait:
            if (vars->sonFlags & FlagSwitchToGrotto) {
                SF.SendScriptCommand(vars->bunny, MsgEndGrottoScene, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
                    &M02_M02_Governorson_WalkToTargetState;
                __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 6:
            ((LookArguments *)pFrame->m_pNextVariables)->target = vars->bunnyCaller;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        } else {
            frame->idleCycles = 0;
        case 18:
        case 23:
idle_loop:
            if (frame->idleCycles < 5) {
                AnimArguments *animArgs = (AnimArguments *)pFrame->m_pNextVariables;
                animArgs->mode = ANIMCON_StopMatching;
                animArgs->clip = vars->jacuzziIdleClip;
                __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        case 24:
            __ob_rt_call(pSS, pFrame, 25, &M02_M02_Governorson_SpeakIdleLineOrCallForDrink_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 4:
        if (!(vars->sonFlags & FlagBunnyArrived) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 4;
            return SC_YIELD;
        }
        goto after_wait;
    case 7: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->grottoClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 0.0f;
        seg->to = 500.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        ((volatile StageNotifyArguments *)pFrame->m_pNextVariables)->stageIndex = 1;
        __ob_rt_call(pSS, pFrame, 9, &M02_M02_Governorson_PlayOrgyRoomComment_fc);
        return SC_CONTINUE;
    case 9: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->grottoClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 501.0f;
        seg->to = 700.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
        ((volatile StageNotifyArguments *)pFrame->m_pNextVariables)->stageIndex = 2;
        __ob_rt_call(pSS, pFrame, 11, &M02_M02_Governorson_PlayOrgyRoomComment_fc);
        return SC_CONTINUE;
    case 11: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->grottoClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 701.0f;
        seg->to = 900.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
        ((volatile StageNotifyArguments *)pFrame->m_pNextVariables)->stageIndex = 3;
        __ob_rt_call(pSS, pFrame, 13, &M02_M02_Governorson_PlayOrgyRoomComment_fc);
        return SC_CONTINUE;
    case 13: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->grottoClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 901.0f;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 14: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 15: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 16:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        vars->lapDanceFinishPending = 1;
        __ob_rt_call(pSS, pFrame, 17, SC_VIRTUAL_FUNCTION(pSS, SlotFinishPriority));
        return SC_CONTINUE;
    case 17:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
    case 31:
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        break;
    case 19:
        __ob_rt_call(pSS, pFrame, 20, &M02_M02_Governorson_RespondToGrothoCall_fc);
        return SC_CONTINUE;
    case 20:
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    case 21:
    case 22:
        frame->idleCycles++;
        if (__ob_rt_check_timeout(pSS, 23)) {
            return 0.0f;
        }
        goto idle_loop;
    case 25:
        if (vars->sonFlags & FlagHasGlass) {
            volatile ScriptAnimationSegmentFrame *seg;
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
            vars->grothoCalled = 0;
            frame->glassRef = vars->drinkGlass;
            ScriptImports.Zgeom__Getposdir(frame->glassRef, &frame->glassPos, &frame->glassDir);
            seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            seg->clip = vars->drinkClip;
            seg->mode = ANIMCON_StopMatching;
            seg->from = 0.0f;
            seg->to = 25.0f;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 26, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        break;
    case 26: {
        volatile ItemAttachArguments *attach = (volatile ItemAttachArguments *)pFrame->m_pNextVariables;
        attach->actor = pSS->m_rThis;
        attach->item = vars->drinkGlass;
        __ob_rt_call(pSS, pFrame, 27, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 27: {
        ItemAttachArguments *prev = (ItemAttachArguments *)pFrame->m_pNextVariables;
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)prev;
        frame->grabFlags.b0 = prev->succeeded.b0;
        seg->clip = vars->drinkClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 25.0f;
        seg->to = 119.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 28, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 28: {
        volatile ItemAttachArguments *detach = (volatile ItemAttachArguments *)pFrame->m_pNextVariables;
        detach->actor = pSS->m_rThis;
        detach->item = vars->drinkGlass;
        __ob_rt_call(pSS, pFrame, 29, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 29: {
        volatile ScriptAnimationSegmentFrame *seg;
        frame->grabFlags.b1 = ((const ItemAttachArguments *)pFrame->m_pNextVariables)->succeeded.b0;
        ScriptImports.Zgeom__Setposdir(frame->glassRef, &frame->glassPos, &frame->glassDir);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->drinkClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 119.0f;
        seg->to = 150.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 30, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 30:
        vars->drinkGlass = 0;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        SF.SendCommand(vars->bartender, MSG_evm02_returnglass, NULL, pSS->m_rThis);
        if (vars->sonFlags & FlagHasReturnedGlass) {
            vars->sonFlags |= FlagGrottoDone;
        }
        ((CheckItemInfectionArgs *)pFrame->m_pNextVariables)->target = vars->returnLookTarget;
        __ob_rt_call(pSS, pFrame, 31, &M02_M02_Governorson_CheckItemInfection_fc);
        return SC_CONTINUE;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Governorson_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Governorson_UnpackStaticResources(ScriptState *pSS) {
}
