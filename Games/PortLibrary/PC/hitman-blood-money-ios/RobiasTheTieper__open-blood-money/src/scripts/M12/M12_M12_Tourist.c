#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M12_M12_TOURIST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 touristStateFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 insideArea : 1; \
            u8 wasDamaged : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF importedRef294; \
    REF queueWaypoint; \
    REF entranceController; \
    REF detourWaypoint; \
    REF entranceWaitWaypoint; \
    REF tourWaypoint; \
    REF arrivalWaypoint; \
    REF faceTarget; \
    REF target3; \
    anim animMid; \
    anim pose02Anim; \
    anim pose02StartAnim; \
    anim pose02StopAnim; \
    anim takePictureAnim; \
    u16 lookAtThingsAnim; \
    anim animHigh; \
    anim anim; \
    anim animLow; \
    anim standRelaxedAnim; \
    s32 touristType;

typedef struct {
    M12_M12_TOURIST_VARIABLES
} M12_M12_Tourist_Variables;
typedef char check_m12_m12_tourist_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_Variables) == 0x2d0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_HANDLEWEAPONPICKUP_ARGUMENTS
} M12_M12_Tourist_HandleWeaponPickup_Frame;
typedef char check_m12_m12_tourist_handleweaponpickup_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_HandleWeaponPickup_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M12_M12_Tourist_SpeakIfSilent_Frame;
typedef char check_m12_m12_tourist_speakifsilent_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_SpeakIfSilent_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 time;
} M12_M12_Tourist_WaitAtTourWaypointState_run_Frame;
typedef char check_m12_m12_tourist_waitattourwaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_WaitAtTourWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 halfRoll;
} M12_M12_Tourist_ChooseActivityState_run_Frame;
typedef char check_m12_m12_tourist_chooseactivitystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_ChooseActivityState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 walkResult;
} M12_M12_Tourist_WaitAtEntranceState_run_Frame;
typedef char check_m12_m12_tourist_waitatentrancestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_WaitAtEntranceState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[8];
} M12_M12_Tourist_QueueForEntranceState_run_Frame;
typedef char check_m12_m12_tourist_queueforentrancestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_QueueForEntranceState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    f32 timeoutSeconds;
    ScriptArgumentWord moveResult;
} M12_M12_Tourist_WalkToTourPointState_run_Frame;
typedef char check_m12_m12_tourist_walktotourpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_WalkToTourPointState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M12_M12_Tourist_NoteSecurityState_run_Frame;
typedef char check_m12_m12_tourist_notesecuritystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_NoteSecurityState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 count;
    s32 maxCount;
    f32 roll;
} M12_M12_Tourist_ReactToAlarmState_run_Frame;
typedef char check_m12_m12_tourist_reacttoalarmstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_ReactToAlarmState_run_Frame) == 0x20) ? 1 : -1];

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
} M12_M12_Tourist_TouristActivityState_run_Frame;
typedef char check_m12_m12_tourist_touristactivitystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_TouristActivityState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M12_M12_Tourist_WalkToTourWaypointState_run_Frame;
typedef char check_m12_m12_tourist_walktotourwaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_WalkToTourWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s16 pickupFrame;
    u8 unknown16[2];
} M12_M12_Tourist_WaitForTourState_run_Frame;
typedef char check_m12_m12_tourist_waitfortourstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_WaitForTourState_run_Frame) == 0x18) ? 1 : -1];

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
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M12_M12_Tourist_savedRemarkPlayed;
extern u32 M12_M12_Tourist_savedCompletedActivities;

const FUNCTIONCONTROLLER M12_M12_Tourist_LookAroundState_run_fc;
const STATECONTROLLER M12_M12_Tourist_LookAroundState;
const FUNCTIONCONTROLLER M12_M12_Tourist_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_NoteSecurityState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_NoteSecurityState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_NoteSecurityState_run_fc;
const STATECONTROLLER M12_M12_Tourist_NoteSecurityState;
const FUNCTIONCONTROLLER M12_M12_Tourist_HandleWeaponPickup_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_ReactToAlarmState_run_fc;
const STATECONTROLLER M12_M12_Tourist_ReactToAlarmState;
const FUNCTIONCONTROLLER M12_M12_Tourist_PlayExitAnimationState_run_fc;
const STATECONTROLLER M12_M12_Tourist_PlayExitAnimationState;
const FUNCTIONCONTROLLER M12_M12_Tourist_TouristActivityState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_PlayStartAnimationState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_PlayStartAnimationState_run_fc;
const STATECONTROLLER M12_M12_Tourist_PlayStartAnimationState;
const FUNCTIONCONTROLLER M12_M12_Tourist_WalkToTourWaypointState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_WalkToTourWaypointState_run_fc;
const STATECONTROLLER M12_M12_Tourist_WalkToTourWaypointState;
const FUNCTIONCONTROLLER M12_M12_Tourist_TouristActivityState_run_fc;
const STATECONTROLLER M12_M12_Tourist_TouristActivityState;
const FUNCTIONCONTROLLER M12_M12_Tourist_PlayAmbientAnimationState_run_fc;
const STATECONTROLLER M12_M12_Tourist_PlayAmbientAnimationState;
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitForTourState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitForTourState_run_fc;
const STATECONTROLLER M12_M12_Tourist_WaitForTourState;
const FUNCTIONCONTROLLER M12_M12_Tourist_SpeakIfSilent_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitThenChangeState_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitAtTourWaypointState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitAtTourWaypointState_run_fc;
const STATECONTROLLER M12_M12_Tourist_WaitAtTourWaypointState;
const FUNCTIONCONTROLLER M12_M12_Tourist_root_run_fc;
const STATECONTROLLER M12_M12_Tourist_root;
const FUNCTIONCONTROLLER M12_M12_Tourist_ChooseActivityState_run_fc;
const STATECONTROLLER M12_M12_Tourist_ChooseActivityState;
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitAtEntranceState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitAtEntranceState_run_fc;
const STATECONTROLLER M12_M12_Tourist_WaitAtEntranceState;
const FUNCTIONCONTROLLER M12_M12_Tourist_QueueForEntranceState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_QueueForEntranceState_run_fc;
const STATECONTROLLER M12_M12_Tourist_QueueForEntranceState;
const FUNCTIONCONTROLLER M12_M12_Tourist_WalkToTourPointState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourist_WalkToTourPointState_run_fc;
const STATECONTROLLER M12_M12_Tourist_WalkToTourPointState;
f32 M12_M12_Tourist_LookAroundState_run(ScriptState *pSS);
f32 M12_M12_Tourist_root_enter(ScriptState *pSS);
f32 M12_M12_Tourist_NoteSecurityState_enter(ScriptState *pSS);
f32 M12_M12_Tourist_NoteSecurityState_destroy(ScriptState *pSS);
f32 M12_M12_Tourist_NoteSecurityState_run(ScriptState *pSS);
f32 M12_M12_Tourist_HandleWeaponPickup(ScriptState *pSS);
void M12_M12_Tourist_Imports(ScriptState *pSS);
f32 M12_M12_Tourist_ReactToAlarmState_run(ScriptState *pSS);
void M12_M12_Tourist_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourist_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourist_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourist_on_m12_montrealarm(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourist_on_m12_waitfortour(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourist_on_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Tourist_PlayExitAnimationState_run(ScriptState *pSS);
f32 M12_M12_Tourist_TouristActivityState_enter(ScriptState *pSS);
f32 M12_M12_Tourist_PlayStartAnimationState_destroy(ScriptState *pSS);
f32 M12_M12_Tourist_PlayStartAnimationState_run(ScriptState *pSS);
f32 M12_M12_Tourist_WalkToTourWaypointState_destroy(ScriptState *pSS);
f32 M12_M12_Tourist_WalkToTourWaypointState_run(ScriptState *pSS);
f32 M12_M12_Tourist_TouristActivityState_run(ScriptState *pSS);
f32 M12_M12_Tourist_PlayAmbientAnimationState_run(ScriptState *pSS);
f32 M12_M12_Tourist_WaitForTourState_destroy(ScriptState *pSS);
f32 M12_M12_Tourist_WaitForTourState_run(ScriptState *pSS);
f32 M12_M12_Tourist_SpeakIfSilent(ScriptState *pSS);
f32 M12_M12_Tourist_WaitThenChangeState(ScriptState *pSS);
f32 M12_M12_Tourist_WaitAtTourWaypointState_destroy(ScriptState *pSS);
f32 M12_M12_Tourist_WaitAtTourWaypointState_run(ScriptState *pSS);
f32 M12_M12_Tourist_root_run(ScriptState *pSS);
void M12_M12_Tourist_StaticImports(ScriptState *pSS);
void M12_M12_Tourist_Initialize(void);
f32 M12_M12_Tourist_ChooseActivityState_run(ScriptState *pSS);
void M12_M12_Tourist_UnpackResources(ScriptState *pSS);
void M12_M12_Tourist_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Tourist_WaitAtEntranceState_enter(ScriptState *pSS);
f32 M12_M12_Tourist_WaitAtEntranceState_run(ScriptState *pSS);
f32 M12_M12_Tourist_QueueForEntranceState_enter(ScriptState *pSS);
void M12_M12_Tourist_QueueForEntranceState_on_m12_iwanttoenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourist_QueueForEntranceState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Tourist_QueueForEntranceState_run(ScriptState *pSS);
f32 M12_M12_Tourist_WalkToTourPointState_enter(ScriptState *pSS);
f32 M12_M12_Tourist_WalkToTourPointState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Tourist_functions[] = {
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
    &M12_M12_Tourist_HandleWeaponPickup_fc,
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
};
static const STATECONTROLLER *const M12_M12_Tourist_virtual_states[] = {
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
    &M12_M12_Tourist_TouristActivityState,
    &M12_M12_Tourist_NoteSecurityState,
    &M12_M12_Tourist_WalkToTourPointState,
    &M12_M12_Tourist_ReactToAlarmState,
};
const FUNCTIONCONTROLLER M12_M12_Tourist_LookAroundState_run_fc = { M12_M12_Tourist_LookAroundState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_root_enter_fc = { M12_M12_Tourist_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_NoteSecurityState_enter_fc = { M12_M12_Tourist_NoteSecurityState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_NoteSecurityState_destroy_fc = { M12_M12_Tourist_NoteSecurityState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_NoteSecurityState_run_fc = { M12_M12_Tourist_NoteSecurityState_run, sizeof(M12_M12_Tourist_NoteSecurityState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_NoteSecurityState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_HandleWeaponPickup_fc = { M12_M12_Tourist_HandleWeaponPickup, sizeof(M12_M12_Tourist_HandleWeaponPickup_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_ReactToAlarmState_run_fc = { M12_M12_Tourist_ReactToAlarmState_run, sizeof(M12_M12_Tourist_ReactToAlarmState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_ReactToAlarmState_run_Frame, count), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_PlayExitAnimationState_run_fc = { M12_M12_Tourist_PlayExitAnimationState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_TouristActivityState_enter_fc = { M12_M12_Tourist_TouristActivityState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_PlayStartAnimationState_destroy_fc = { M12_M12_Tourist_PlayStartAnimationState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_PlayStartAnimationState_run_fc = { M12_M12_Tourist_PlayStartAnimationState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_WalkToTourWaypointState_destroy_fc = { M12_M12_Tourist_WalkToTourWaypointState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_WalkToTourWaypointState_run_fc = { M12_M12_Tourist_WalkToTourWaypointState_run, sizeof(M12_M12_Tourist_WalkToTourWaypointState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_WalkToTourWaypointState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_TouristActivityState_run_fc = { M12_M12_Tourist_TouristActivityState_run, sizeof(M12_M12_Tourist_TouristActivityState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_TouristActivityState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_PlayAmbientAnimationState_run_fc = { M12_M12_Tourist_PlayAmbientAnimationState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitForTourState_destroy_fc = { M12_M12_Tourist_WaitForTourState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitForTourState_run_fc = { M12_M12_Tourist_WaitForTourState_run, sizeof(M12_M12_Tourist_WaitForTourState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_WaitForTourState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_SpeakIfSilent_fc = { M12_M12_Tourist_SpeakIfSilent, sizeof(M12_M12_Tourist_SpeakIfSilent_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_SpeakIfSilent_Frame, roll), 0 };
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
    s32 stopId;
    f32 duration;
    const STATECONTROLLER *nextState;
    f32 time;
    sptr nextState2;
} M12_M12_Tourist_WaitThenChangeState_Frame;
typedef char check_m12_m12_tourist_waitthenchangestate_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_WaitThenChangeState_Frame) == 0x2c) ? 1 : -1];
static unsigned short M12_M12_Tourist_WaitThenChangeState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M12_M12_Tourist_WaitThenChangeState_Frame, nextState), SC_MEMBER_END(M12_M12_Tourist_WaitThenChangeState_Frame, nextState), FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M12_M12_Tourist_WaitThenChangeState_Frame, nextState2), SC_MEMBER_END(M12_M12_Tourist_WaitThenChangeState_Frame, nextState2), FIXUP_END };

const FUNCTIONCONTROLLER M12_M12_Tourist_WaitThenChangeState_fc = { M12_M12_Tourist_WaitThenChangeState, sizeof(M12_M12_Tourist_WaitThenChangeState_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_WaitThenChangeState_Frame, time), M12_M12_Tourist_WaitThenChangeState_fc_strings };
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitAtTourWaypointState_destroy_fc = { M12_M12_Tourist_WaitAtTourWaypointState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitAtTourWaypointState_run_fc = { M12_M12_Tourist_WaitAtTourWaypointState_run, sizeof(M12_M12_Tourist_WaitAtTourWaypointState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_WaitAtTourWaypointState_run_Frame, time), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_root_run_fc = { M12_M12_Tourist_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_ChooseActivityState_run_fc = { M12_M12_Tourist_ChooseActivityState_run, sizeof(M12_M12_Tourist_ChooseActivityState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_ChooseActivityState_run_Frame, halfRoll), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitAtEntranceState_enter_fc = { M12_M12_Tourist_WaitAtEntranceState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_WaitAtEntranceState_run_fc = { M12_M12_Tourist_WaitAtEntranceState_run, sizeof(M12_M12_Tourist_WaitAtEntranceState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_WaitAtEntranceState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_QueueForEntranceState_enter_fc = { M12_M12_Tourist_QueueForEntranceState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_QueueForEntranceState_run_fc = { M12_M12_Tourist_QueueForEntranceState_run, sizeof(M12_M12_Tourist_QueueForEntranceState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_QueueForEntranceState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_WalkToTourPointState_enter_fc = { M12_M12_Tourist_WalkToTourPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourist_WalkToTourPointState_run_fc = { M12_M12_Tourist_WalkToTourPointState_run, sizeof(M12_M12_Tourist_WalkToTourPointState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourist_WalkToTourPointState_run_Frame, turnResult), 0 };
const STATECONTROLLER M12_M12_Tourist_root = { &M12_M12_Tourist_root_run_fc, &M12_M12_Tourist_root_enter_fc, 0, 0, M12_M12_Tourist_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M12_M12_Tourist_LookAroundState = { &M12_M12_Tourist_LookAroundState_run_fc, 0, 0, 0, M12_M12_Tourist_functions, 2, 5, &M12_M12_Tourist_root, 0 };
const STATECONTROLLER M12_M12_Tourist_NoteSecurityState = { &M12_M12_Tourist_NoteSecurityState_run_fc, &M12_M12_Tourist_NoteSecurityState_enter_fc, &M12_M12_Tourist_NoteSecurityState_destroy_fc, 0, M12_M12_Tourist_functions, 2, 5, &M12_M12_Tourist_root, 0 };
const STATECONTROLLER M12_M12_Tourist_ReactToAlarmState = { &M12_M12_Tourist_ReactToAlarmState_run_fc, 0, 0, 0, M12_M12_Tourist_functions, 2, 5, &M12_M12_Tourist_root, 0 };
const STATECONTROLLER M12_M12_Tourist_PlayExitAnimationState = { &M12_M12_Tourist_PlayExitAnimationState_run_fc, 0, 0, 0, M12_M12_Tourist_functions, 3, 5, &M12_M12_Tourist_TouristActivityState, 0 };
const STATECONTROLLER M12_M12_Tourist_PlayStartAnimationState = { &M12_M12_Tourist_PlayStartAnimationState_run_fc, 0, &M12_M12_Tourist_PlayStartAnimationState_destroy_fc, 0, M12_M12_Tourist_functions, 3, 5, &M12_M12_Tourist_TouristActivityState, 0 };
const STATECONTROLLER M12_M12_Tourist_WalkToTourWaypointState = { &M12_M12_Tourist_WalkToTourWaypointState_run_fc, 0, &M12_M12_Tourist_WalkToTourWaypointState_destroy_fc, 0, M12_M12_Tourist_functions, 3, 5, &M12_M12_Tourist_TouristActivityState, 0 };
const STATECONTROLLER M12_M12_Tourist_TouristActivityState = { &M12_M12_Tourist_TouristActivityState_run_fc, &M12_M12_Tourist_TouristActivityState_enter_fc, 0, 0, M12_M12_Tourist_functions, 2, 5, &M12_M12_Tourist_root, 0 };
const STATECONTROLLER M12_M12_Tourist_PlayAmbientAnimationState = { &M12_M12_Tourist_PlayAmbientAnimationState_run_fc, 0, 0, 0, M12_M12_Tourist_functions, 3, 5, &M12_M12_Tourist_TouristActivityState, 0 };
const STATECONTROLLER M12_M12_Tourist_WaitForTourState = { &M12_M12_Tourist_WaitForTourState_run_fc, 0, &M12_M12_Tourist_WaitForTourState_destroy_fc, 0, M12_M12_Tourist_functions, 3, 5, &M12_M12_Tourist_TouristActivityState, 0 };
const STATECONTROLLER M12_M12_Tourist_WaitAtTourWaypointState = { &M12_M12_Tourist_WaitAtTourWaypointState_run_fc, 0, &M12_M12_Tourist_WaitAtTourWaypointState_destroy_fc, 0, M12_M12_Tourist_functions, 3, 5, &M12_M12_Tourist_TouristActivityState, 0 };
const STATECONTROLLER M12_M12_Tourist_ChooseActivityState = { &M12_M12_Tourist_ChooseActivityState_run_fc, 0, 0, 0, M12_M12_Tourist_functions, 2, 5, &M12_M12_Tourist_root, 0 };
const STATECONTROLLER M12_M12_Tourist_WaitAtEntranceState = { &M12_M12_Tourist_WaitAtEntranceState_run_fc, &M12_M12_Tourist_WaitAtEntranceState_enter_fc, 0, 0, M12_M12_Tourist_functions, 2, 5, &M12_M12_Tourist_root, 0 };
const STATECONTROLLER M12_M12_Tourist_QueueForEntranceState = { &M12_M12_Tourist_QueueForEntranceState_run_fc, &M12_M12_Tourist_QueueForEntranceState_enter_fc, 0, M12_M12_Tourist_QueueForEntranceState_messages, M12_M12_Tourist_functions, 2, 5, &M12_M12_Tourist_root, 0 };
const STATECONTROLLER M12_M12_Tourist_WalkToTourPointState = { &M12_M12_Tourist_WalkToTourPointState_run_fc, &M12_M12_Tourist_WalkToTourPointState_enter_fc, 0, 0, M12_M12_Tourist_functions, 2, 5, &M12_M12_Tourist_root, 0 };
static const SCRIPTIMPORT M12_M12_Tourist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 M12_M12_Tourist_savedRemarkPlayed;
extern u32 M12_M12_Tourist_savedCompletedActivities;
static const SAVEGAMESTATICS M12_M12_Tourist_statics[] = { { SGST_RAW, sizeof(M12_M12_Tourist_savedRemarkPlayed), &M12_M12_Tourist_savedRemarkPlayed }, { SGST_RAW, sizeof(M12_M12_Tourist_savedCompletedActivities), &M12_M12_Tourist_savedCompletedActivities }, { SGST_END, 0, 0 } };
typedef struct {
    u8 unknown0[4];
    anim exitAnim;
    u8 unknown6[54];
} M12_M12_Tourist_PlayExitAnimationState_Variables;
typedef char check_m12_m12_tourist_playexitanimationstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_PlayExitAnimationState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    anim startClip;
    u8 unknown2[58];
} M12_M12_Tourist_PlayStartAnimationState_Variables;
typedef char check_m12_m12_tourist_playstartanimationstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_PlayStartAnimationState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    anim enterAnim;
    anim idleAnim;
    anim exitAnim;
    u8 unknown6[54];
} M12_M12_Tourist_TouristActivityState_Variables;
typedef char check_m12_m12_tourist_touristactivitystate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_TouristActivityState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[2];
    anim idleAnim;
    u8 unknown4[56];
} M12_M12_Tourist_WaitForTourState_Variables;
typedef char check_m12_m12_tourist_waitfortourstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Tourist_WaitForTourState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M12_M12_Tourist_PlayExitAnimationState_Variables playExitAnimationState;
    M12_M12_Tourist_PlayStartAnimationState_Variables playStartAnimationState;
    M12_M12_Tourist_TouristActivityState_Variables touristActivityState;
    M12_M12_Tourist_WaitForTourState_Variables waitForTourState;
    Alllevels_Civilian_StateVariables inherited;
} M12_M12_Tourist_StateVariables;

const SCRIPTCREATOR __ob_script_M12_M12_Tourist = {
    "M12_M12_Tourist",
    sizeof(M12_M12_Tourist_Variables),
    sizeof(M12_M12_Tourist_StateVariables),
    &M12_M12_Tourist_root,
    &__ob_script_Alllevels_Civilian,
    M12_M12_Tourist_virtual_states,
    M12_M12_Tourist_ProcessMessage,
    M12_M12_Tourist_Initialize,
    M12_M12_Tourist_statics,
    M12_M12_Tourist_Imports,
    M12_M12_Tourist_StaticImports,
    M12_M12_Tourist_UnpackResources,
    M12_M12_Tourist_UnpackStaticResources,
    M12_M12_Tourist_properties
};



typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M12_M12_Tourist_LookAroundState_run_Children;

f32 M12_M12_Tourist_LookAroundState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Tourist_LookAroundState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_LookAroundState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Engine__Random() < 0.13f) {
            next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            next->playbackMode = ANIMCON_StopMatching;
            next->clip = pScriptVariables->lookAtThingsAnim;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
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

f32 M12_M12_Tourist_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s8 *panicAnimName;
    M12_M12_Tourist_Variables *pScriptVariables;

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
        panicAnimName = "/UpperBody/Panic";
        pScriptVariables->flag290_0 = 0;
        pScriptVariables->animHigh = ScriptImports.Zlink__Getanim(pSS->m_rThis, panicAnimName);
        pScriptVariables->animMid = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Cross_Arms");
        pScriptVariables->animLow = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        pScriptVariables->anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, panicAnimName);
        pScriptVariables->lookAtThingsAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/LookAtThings");
        pScriptVariables->standRelaxedAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Relaxed");
        pScriptVariables->pose02StartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02_Start");
        pScriptVariables->pose02Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02");
        pScriptVariables->pose02StopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02_Stop");
        pScriptVariables->takePictureAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TakePicture");
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->insideArea = 0;
        pScriptVariables->wasDamaged = 0;
        pScriptVariables->idleState = &M12_M12_Tourist_ChooseActivityState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourist_NoteSecurityState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        M12_M12_Tourist_Variables *variables = pScriptVariables;
        variables->idleState = pSS->m_pStateController;
        variables->touristStateFlags |= 1;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourist_NoteSecurityState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->entranceController, MSG_m12_imin, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pScriptVariables->flag290_0 = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourist_NoteSecurityState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry entry;
        ScriptArgumentWord result;
    } TouristFrame;
    typedef struct {
        LocalVarEntry entry;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *callback;
        u8 followLocals[0x10];
    } FollowFrame;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    TouristFrame *frame;
    M12_M12_Tourist_Variables *variables;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *follow;
    ScriptStateChangeArguments *change;
    ScriptBool *remarkPlayed = (ScriptBool *)&M12_M12_Tourist_savedRemarkPlayed;

    pFrame = __ob_rt_frame(pSS);
    frame = (TouristFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(FollowFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(FollowFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 800.0f && !*remarkPlayed) {
            *remarkPlayed = 1;
            if (0.5f < ScriptImports.Engine__Random()) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/TouristsNoteSecurity/M12_TNS_01Tourist");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/TouristsNoteSecurity/M12_TNS_02Tourist");
            }
        }
        follow = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        follow->target = variables->arrivalWaypoint;
        follow->followUp = NULL;
        follow->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        change = (ScriptStateChangeArguments *)pFrame->m_pNextVariables;
        change->target = &M12_M12_Tourist_WaitAtEntranceState;
        frame->result = ((const FollowFrame *)change)->result;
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
    Alllevels_Human_HandleWeaponPickup_Frame Alllevels_Human_HandleWeaponPickup;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourist_HandleWeaponPickup_Children;

f32 M12_M12_Tourist_HandleWeaponPickup(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourist_HandleWeaponPickup_Frame *frame;
    volatile M12_M12_Tourist_HandleWeaponPickup_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Tourist_HandleWeaponPickup_Frame *)pFrame;
    vframe = (volatile M12_M12_Tourist_HandleWeaponPickup_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Tourist_HandleWeaponPickup_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_HandleWeaponPickup_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->touristStateFlags & 4)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        {
            volatile Alllevels_Human_HandleWeaponPickup_Frame *args = (volatile Alllevels_Human_HandleWeaponPickup_Frame *)pFrame->m_pNextVariables;
            args->weapon = vframe->weapon;
            args->flag = *(volatile u8 *)&frame->frameFlags;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_HandleWeaponPickup_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Tourist_Imports(ScriptState *pSS) {
    M12_M12_Tourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->faceTarget, sizeof(pScriptVariables->faceTarget));
    SF.Input(&pScriptVariables->entranceWaitWaypoint, sizeof(pScriptVariables->entranceWaitWaypoint));
    SF.Input(&pScriptVariables->arrivalWaypoint, sizeof(pScriptVariables->arrivalWaypoint));
    SF.Input(&pScriptVariables->entranceController, sizeof(pScriptVariables->entranceController));
    SF.Input(&pScriptVariables->detourWaypoint, sizeof(pScriptVariables->detourWaypoint));
    SF.Input(&pScriptVariables->queueWaypoint, sizeof(pScriptVariables->queueWaypoint));
    SF.Input(&pScriptVariables->importedRef294, sizeof(pScriptVariables->importedRef294));
    SF.Input(&pScriptVariables->touristType, sizeof(pScriptVariables->touristType));
    SF.Input(&pScriptVariables->tourWaypoint, sizeof(pScriptVariables->tourWaypoint));
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourist_ReactToAlarmState_run_Children;

f32 M12_M12_Tourist_ReactToAlarmState_run(ScriptState *pSS) {
    struct TouristVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *returnState;
        u8 pad_02C[0x28C];
        anim animMid;
        u8 pad_2BA[0xA];
        anim animHigh;
        u8 pad_2C6[2];
        anim animLow;
    };
    struct State3Frame {
        LocalVarEntry header;
        s32 count;
        s32 maxCount;
        f32 roll;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct PlayUbArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct TouristVars) == 0x2CC ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Tourist_Variables *vars = pSS->m_pScriptVariables;
    M12_M12_Tourist_ReactToAlarmState_run_Frame *frame = (M12_M12_Tourist_ReactToAlarmState_run_Frame *)pFrame;
    volatile M12_M12_Tourist_ReactToAlarmState_run_Frame *vframe = (volatile M12_M12_Tourist_ReactToAlarmState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Tourist_ReactToAlarmState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_ReactToAlarmState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vframe->maxCount = (s32)(2.0f * ScriptImports.Engine__Random() + 1.0f);
        vframe->count = 0;
    case 2:
    case 10:
wave_loop:
        if (vframe->count < vframe->maxCount) {
            ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 3:
            frame->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.666f) {
                if (vframe->roll < 0.333f) {
                    volatile struct PlayUbArgs *ub = (volatile struct PlayUbArgs *)pFrame->m_pNextVariables;
                    ub->clip = vars->animLow;
                    ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)ub)->rightHand = 0;
                    __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                    return SC_CONTINUE;
                } else {
                    volatile struct PlayUbArgs *ub = (volatile struct PlayUbArgs *)pFrame->m_pNextVariables;
                    ub->clip = vars->animMid;
                    ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)ub)->rightHand = 0;
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                    return SC_CONTINUE;
                }
            } else {
                volatile struct PlayUbArgs *ub = (volatile struct PlayUbArgs *)pFrame->m_pNextVariables;
                ub->clip = vars->animHigh;
                ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)ub)->rightHand = 0;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            }
        case 4:
            goto after_ub4;
        case 5:
            goto after_ub5;
        case 6:
after_ub4:
after_ub5:
            ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 7:
            pFrame->m_lFunctionIndex = 8;
            return ScriptImports.Engine__Random() * 0.2f;
        case 8:
        case 9:
            frame->count = vframe->count + 1;
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
            goto wave_loop;
        }
    case 11:
        if (vars->idleState != NULL) {
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = vars->idleState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 12:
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

void M12_M12_Tourist_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Tourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->wasDamaged = 1;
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

void M12_M12_Tourist_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Tourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->touristType == 3) {
        pScriptVariables->insideArea = 1;
    }
}

void M12_M12_Tourist_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Tourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->touristType == 3) {
        pScriptVariables->insideArea = 0;
    }
}

void M12_M12_Tourist_on_m12_montrealarm(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Tourist_ReactToAlarmState;
    __ob_rt_call_state(pSS, stateFrame, 0xF, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Tourist_on_m12_waitfortour(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Tourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Tourist_WaitAtEntranceState;
        __ob_rt_call_state(pSS, stateFrame, 0xE, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M12_M12_Tourist_on_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_nexttourpoint_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M12_M12_Tourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->target3 = payload->target3;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Tourist_WalkToTourPointState;
    __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Tourist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M12_M12_Tourist_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M12_M12_Tourist_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m12_montrealarm:
        M12_M12_Tourist_on_m12_montrealarm(pSS, msg, pData);
        return;
    case MSG_m12_waitfortour:
        M12_M12_Tourist_on_m12_waitfortour(pSS, msg, pData);
        return;
    case MSG_nexttourpoint:
        M12_M12_Tourist_on_nexttourpoint(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M12_M12_Tourist_on_actordamage(pSS, msg, pData);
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
} M12_M12_Tourist_PlayExitAnimationState_run_Children;

f32 M12_M12_Tourist_PlayExitAnimationState_run(ScriptState *pSS) {
    struct TouristStateVars {
        anim enterAnim;
        anim idleAnim;
        anim exitAnim;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Tourist_PlayExitAnimationState_Variables *state = pSS->m_pStateVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Tourist_PlayExitAnimationState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_PlayExitAnimationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (state->exitAnim != 0) {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animArgs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            animArgs->clip = state->exitAnim;
            animArgs->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return ScriptImports.Engine__Random() * 0.3f;
    case 3:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Tourist_QueueForEntranceState;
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

f32 M12_M12_Tourist_TouristActivityState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourist_TouristActivityState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->enterAnim = 0;
        pStateVariables->idleAnim = 0;
        pStateVariables->exitAnim = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourist_PlayStartAnimationState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        u32 *const completedActivities = &M12_M12_Tourist_savedCompletedActivities;
        ++*completedActivities;
    }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourist_PlayStartAnimationState_run_Children;

f32 M12_M12_Tourist_PlayStartAnimationState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M12_M12_Tourist_PlayStartAnimationState_run_Children) };
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame;
    M12_M12_Tourist_Variables *variables;
    M12_M12_Tourist_PlayStartAnimationState_Variables *pose;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animation;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    pose = pSS->m_pStateVariables;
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
        variables->idleState = &M12_M12_Tourist_PlayExitAnimationState;
        pFrame->m_lFunctionIndex = 2;
        return ScriptImports.Engine__Random() * 0.3f;
    case 2:
        if (pose->startClip != 0) {
            animation = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            animation->clip = pose->startClip;
            animation->playbackMode = PlayOnce;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Tourist_WaitForTourState;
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

f32 M12_M12_Tourist_WalkToTourWaypointState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        u32 *const completedActivities = &M12_M12_Tourist_savedCompletedActivities;
        ++*completedActivities;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourist_WalkToTourWaypointState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry entry;
        ScriptArgumentWord result;
    } TouristFrame;
    typedef struct {
        LocalVarEntry entry;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *callback;
        u8 followLocals[0x10];
    } FollowFrame;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    TouristFrame *frame;
    M12_M12_Tourist_Variables *variables;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *follow;
    ScriptStateChangeArguments *change;

    pFrame = __ob_rt_frame(pSS);
    frame = (TouristFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(FollowFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(FollowFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        follow = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        variables->idleState = pSS->m_pStateController;
        follow->target = variables->tourWaypoint;
        follow->followUp = NULL;
        follow->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        change = (ScriptStateChangeArguments *)pFrame->m_pNextVariables;
        change->target = &M12_M12_Tourist_WaitAtTourWaypointState;
        frame->result = ((const FollowFrame *)change)->result;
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
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourist_TouristActivityState_run_Children;

f32 M12_M12_Tourist_TouristActivityState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct TouristVars {
        u8 pad_000[SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, importedRef294) - SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, approachSource)];
        REF cameraObj;
        u8 pad_298[SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, pose02Anim) - SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, queueWaypoint)];
        anim animIdle1;
        anim animEnter1;
        anim animExit1;
        anim animCamIdle;
        u8 pad_2C2[SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, standRelaxedAnim) - SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, lookAtThingsAnim)];
        anim animIdle2;
        s32 touristType;
    };
    struct TouristStateVars {
        anim enterAnim;
        anim idleAnim;
        anim exitAnim;
    };
    struct State4Frame {
        LocalVarEntry header;
        u8 flags;
    };
    struct AttachArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct TouristVars) == 0x2D0 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct TouristVars *vars = (struct TouristVars *)pSS->m_pScriptVariables;
    M12_M12_Tourist_TouristActivityState_Variables *state = pSS->m_pStateVariables;
    struct State4Frame *frame = (struct State4Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Tourist_TouristActivityState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_TouristActivityState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vars->returnState = pSS->m_pStateController;
        switch ((u32)vars->touristType) {
        case 1:
            state->enterAnim = vars->animEnter1;
            state->idleAnim = vars->animIdle1;
            state->exitAnim = vars->animExit1;
            break;
        case 2:
            state->idleAnim = vars->animIdle2;
            break;
        case 3:
            state->idleAnim = vars->animCamIdle;
            if (vars->cameraObj != 0U) {
                struct AttachArgs *att = (struct AttachArgs *)pFrame->m_pNextVariables;
                att->actor = pSS->m_rThis;
                att->item = vars->cameraObj;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AttachItemToRightHand_fc);
                return SC_CONTINUE;
            }
            break;
        }
after_attach:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Tourist_WalkToTourWaypointState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        ((volatile FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&((struct AttachArgs *)pFrame->m_pNextVariables)->result)->b0;
        goto after_attach;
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourist_PlayAmbientAnimationState_run_Children;

f32 M12_M12_Tourist_PlayAmbientAnimationState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Tourist_PlayAmbientAnimationState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_PlayAmbientAnimationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->animLow;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Tourist_QueueForEntranceState;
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

f32 M12_M12_Tourist_WaitForTourState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        u32 *const completedActivities = &M12_M12_Tourist_savedCompletedActivities;
        ++*completedActivities;
    }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M12_M12_Tourist_SpeakIfSilent_Frame M12_M12_Tourist_SpeakIfSilent;
    M12_M12_Tourist_WaitThenChangeState_Frame M12_M12_Tourist_WaitThenChangeState;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourist_WaitForTourState_run_Children;

f32 M12_M12_Tourist_WaitForTourState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct TouristVars {
        u8 pad_000[SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, touristStateFlags) - SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, approachSource)];
        ScriptFlagWord touristFlags;
        REF cameraObj;
        u8 pad_298[SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, takePictureAnim) - SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, queueWaypoint)];
        anim cameraAnim;
        u8 pad_2C2[SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, standRelaxedAnim) - SC_MEMBER_OFFSET(M12_M12_Tourist_Variables, lookAtThingsAnim)];
        anim idleAnim2;
        s32 touristType;
    };
    struct TouristStateVars {
        anim enterAnim;
        anim idleAnim;
        anim exitAnim;
    };
    struct State9Frame {
        LocalVarEntry header;
        s16 pickupFrame;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct WaitTourArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 stopId;
        f32 duration;
        const STATECONTROLLER *nextState;
    };
    struct AnimSegArgs {
        LocalVarEntry header;
        s32 mode;
        f32 fromFrame;
        f32 speed;
        f32 toFrame;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct TouristVars) == 0x2D0 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct TouristVars *vars = (struct TouristVars *)pSS->m_pScriptVariables;
    M12_M12_Tourist_WaitForTourState_Variables *state = pSS->m_pStateVariables;
    M12_M12_Tourist_WaitForTourState_run_Frame *frame = (M12_M12_Tourist_WaitForTourState_run_Frame *)pFrame;
    volatile M12_M12_Tourist_WaitForTourState_run_Frame *vframe = (volatile M12_M12_Tourist_WaitForTourState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Tourist_WaitForTourState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_WaitForTourState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->touristType != 3) {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = state->idleAnim;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        case 2: {
            volatile struct WaitTourArgs *wt = (volatile struct WaitTourArgs *)pFrame->m_pNextVariables;
            wt->stopId = 10;
            vars->returnState = &M12_M12_Tourist_PlayExitAnimationState;
            wt->duration = 10.0f;
            wt->nextState = &M12_M12_Tourist_PlayExitAnimationState;
            ((volatile FlagBits8 *)&wt->flags)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &M12_M12_Tourist_WaitThenChangeState_fc);
            return SC_CONTINUE;
        }
        } else {
            volatile struct PlayAnimArgs *animArgs;
            vars->returnState = &M12_M12_Tourist_PlayExitAnimationState;
            animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->idleAnim2;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        case 4: {
            volatile struct WaitTourArgs *wt = (volatile struct WaitTourArgs *)pFrame->m_pNextVariables;
            wt->stopId = 9;
            wt->duration = 5.0f;
            wt->nextState = &M12_M12_Tourist_PlayAmbientAnimationState;
            ((volatile FlagBits8 *)&wt->flags)->b0 = 0;
            __ob_rt_call(pSS, pFrame, 5, &M12_M12_Tourist_WaitThenChangeState_fc);
            return SC_CONTINUE;
        }
        case 5:
            if (vars->touristFlags.bits.b1) {
                __ob_rt_call(pSS, pFrame, 6, &M12_M12_Tourist_SpeakIfSilent_fc);
                return SC_CONTINUE;
            }
        case 6:
            if (!vars->touristFlags.bits.b1) {
                volatile struct AnimSegArgs *seg;
                frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->cameraAnim, eMeta_PICKUP);
                ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
                seg = (volatile struct AnimSegArgs *)pFrame->m_pNextVariables;
                seg->clip = vars->cameraAnim;
                seg->mode = ANIMCON_StopMatching;
                seg->fromFrame = 0.0f;
                seg->toFrame = vframe->pickupFrame;
                seg->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                return SC_CONTINUE;
            case 7: {
                REF cam = vars->cameraObj;
                SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m12_sendacticaterecursive, &cam, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 8)) {
                    return 0.0f;
                }
            }
            case 8:
                pFrame->m_lFunctionIndex = 9;
                return 0.3f;
            case 9: {
                volatile struct AnimSegArgs *seg = (volatile struct AnimSegArgs *)pFrame->m_pNextVariables;
                seg->clip = vars->cameraAnim;
                seg->mode = ANIMCON_StopMatching;
                seg->fromFrame = vframe->pickupFrame;
                seg->toFrame = -1.0f;
                seg->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                return SC_CONTINUE;
            }
            case 10:
                ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
            }
            if (M12_M12_Tourist_savedCompletedActivities != 9) {
                ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Tourist_PlayAmbientAnimationState;
                __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 3:
    case 11:
        ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Tourist_PlayExitAnimationState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 12:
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

f32 M12_M12_Tourist_SpeakIfSilent(ScriptState *pSS) {
    struct SpeechFrame {
        LocalVarEntry header;
        f32 roll;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Tourist_SpeakIfSilent_Frame *frame = (M12_M12_Tourist_SpeakIfSilent_Frame *)pFrame;
    volatile M12_M12_Tourist_SpeakIfSilent_Frame *vframe = (volatile M12_M12_Tourist_SpeakIfSilent_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 2:
            frame->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.5f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/AllLevels/Oneliners/Generic/Female/WhenPushed/All_G_C_WP_01CF");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/AllLevels/Oneliners/Generic/Female/WhenPushed/All_G_C_WP_03CF");
            }
        }
    case 3:
    case 4:
    case 6:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.3f;
        }
    case 7:
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourist_WaitThenChangeState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourist_WaitThenChangeState_Frame *frame;
    volatile M12_M12_Tourist_WaitThenChangeState_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Tourist_WaitThenChangeState_Frame *)pFrame;
    vframe = (volatile M12_M12_Tourist_WaitThenChangeState_Frame *)pFrame;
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
        vframe->time = ScriptImports.Engine__Gettime();
        if (*(volatile u8 *)&frame->frameFlags & 1) {
            vframe->time = (f32)(vframe->time - (ScriptImports.Engine__Random() * 0.3f));
        }
    case 2:
    case 3:
    case 6:
check_completed_activities:
        if (((s32)M12_M12_Tourist_savedCompletedActivities) >= vframe->stopId) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.3f;
    case 5:
        if (vframe->duration < (ScriptImports.Engine__Gettime() - vframe->time)) {
            vframe->nextState2 = (sptr)vframe->nextState;
            if (vframe->nextState2 != 0) {
                *(volatile sptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = (sptr)vframe->nextState2;
                __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
                return SC_CONTINUE;
            } else {
                goto check_completed_activities;
            }
        }
        goto check_completed_activities;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourist_WaitAtTourWaypointState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        u32 *const completedActivities = &M12_M12_Tourist_savedCompletedActivities;
        ++*completedActivities;
    }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M12_M12_Tourist_WaitThenChangeState_Frame M12_M12_Tourist_WaitThenChangeState;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourist_WaitAtTourWaypointState_run_Children;

f32 M12_M12_Tourist_WaitAtTourWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M12_M12_Tourist_WaitAtTourWaypointState_run_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Tourist_WaitAtTourWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Tourist_WaitAtTourWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_WaitAtTourWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Tourist_QueueForEntranceState;
        vframe->time = ScriptImports.Engine__Gettime();
        {
            volatile M12_M12_Tourist_WaitThenChangeState_Frame *args = (volatile M12_M12_Tourist_WaitThenChangeState_Frame *)pFrame->m_pNextVariables;
            args->stopId = 3;
            args->duration = 8.0f;
            args->nextState = &M12_M12_Tourist_QueueForEntranceState;
            args->flag14_0 = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Tourist_WaitThenChangeState_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Tourist_PlayStartAnimationState;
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

f32 M12_M12_Tourist_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Tourist_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Tourist_ChooseActivityState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Tourist_StaticImports(ScriptState *pSS) {
}

void M12_M12_Tourist_Initialize(void) {
    (M12_M12_Tourist_savedRemarkPlayed) = 0;
    M12_M12_Tourist_savedCompletedActivities = 0;
}

f32 M12_M12_Tourist_ChooseActivityState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourist_ChooseActivityState_run_Frame *frame;
    const volatile M12_M12_Tourist_ChooseActivityState_run_Frame *vframe;
    LocalVarEntry *child;
    f32 roll;
    f32 halfRoll2;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Tourist_ChooseActivityState_run_Frame *)pFrame;
    vframe = (const volatile M12_M12_Tourist_ChooseActivityState_run_Frame *)pFrame;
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
        if (pScriptVariables->touristType != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Tourist_TouristActivityState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        roll = ScriptImports.Engine__Random();
        pFrame->m_lFunctionIndex = 3;
        frame->halfRoll = (f32)(roll * 0.5f);
        halfRoll2 = vframe->halfRoll;
        return halfRoll2;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Tourist_QueueForEntranceState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        halfRoll2 = 0.0f;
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

void M12_M12_Tourist_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Tourist_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Tourist_WaitAtEntranceState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Tourist_WaitAtEntranceState;
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, pScriptVariables->faceTarget);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M12_M12_Tourist_WaitAtEntranceState_run_Children;

f32 M12_M12_Tourist_WaitAtEntranceState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourist_WaitAtEntranceState_run_Frame *frame;
    volatile M12_M12_Tourist_WaitAtEntranceState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    volatile Alllevels_Human_TurnToFaceObject_Frame *next2;
    Alllevels_Human_TurnToFaceObject_Frame *next3;
    LocalVarEntry *child;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Tourist_WaitAtEntranceState_run_Frame *)pFrame;
    vframe = (volatile M12_M12_Tourist_WaitAtEntranceState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Tourist_WaitAtEntranceState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_WaitAtEntranceState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->entranceWaitWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 7:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        next2 = (volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        next2->target = (s32)pScriptVariables->faceTarget;
        next2->quickTurnByte &= 0xFE;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        next3 = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)next3->frameFlags & 1);
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next3)->duration = 0;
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

f32 M12_M12_Tourist_QueueForEntranceState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Tourist_QueueForEntranceState_on_m12_iwanttoenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Tourist_NoteSecurityState;
    __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Tourist_QueueForEntranceState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_iwanttoenter:
        M12_M12_Tourist_QueueForEntranceState_on_m12_iwanttoenter(pSS, msg, pData);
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

f32 M12_M12_Tourist_QueueForEntranceState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord detourResult;
        ScriptArgumentWord queueResult;
    } QueueFrame;
    typedef char check_queue_frame[(sizeof(void *) != 4 || sizeof(QueueFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 followPath : 1;
        u8 : 7;
        uptr path;
        const FUNCTIONCONTROLLER *arrivalCallback;
    } FollowPathArguments;
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    const M12_M12_Tourist_Variables *variables;
    QueueFrame *queue;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *followPath;
    REF entering;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    queue = (QueueFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->detourWaypoint != 0) {
            followPath = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            followPath->target = variables->detourWaypoint;
            followPath->followUp = NULL;
            followPath->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            ((volatile QueueFrame *)queue)->detourResult = ((volatile FollowPathArguments *)pFrame->m_pNextVariables)->result;
        }
        followPath = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        followPath->target = variables->queueWaypoint;
        followPath->followUp = NULL;
        followPath->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        queue->queueResult = ((volatile FollowPathArguments *)pFrame->m_pNextVariables)->result;
    case 4:
    case 5:
    case 8:
askToEnter:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
    case 7:
        entering = pSS->m_rThis;
        SF.SendScriptCommand(variables->entranceController, MSG_m12_iwanttoenter, &entering, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 8)) {
            goto askToEnter;
        }
        return 0.0f;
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

f32 M12_M12_Tourist_WalkToTourPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Tourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M12_M12_Tourist_WalkToTourPointState;
        ((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourist_WalkToTourPointState_run_Children;

f32 M12_M12_Tourist_WalkToTourPointState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    M12_M12_Tourist_WalkToTourPointState_run_Frame *frame;
    volatile M12_M12_Tourist_WalkToTourPointState_run_Frame *vframe;
    LocalVarEntry *child;
    f32 delay;
    f32 timeoutSeconds;
    s32 resume2;
    u32 self;
    M12_M12_Tourist_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Tourist_WalkToTourPointState_run_Frame *)pFrame;
    vframe = (volatile M12_M12_Tourist_WalkToTourPointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Tourist_WalkToTourPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourist_WalkToTourPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        delay = 2.0f * ScriptImports.Engine__Random();
        pFrame->m_lFunctionIndex = 2;
        vframe->timeoutSeconds = delay;
        timeoutSeconds = vframe->timeoutSeconds;
        return timeoutSeconds;
    case 2: {
        const M12_M12_Tourist_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->target3;
        arguments->followUp = NULL;
        arguments->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->faceTarget;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 4:
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = pScriptVariables->faceTarget;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 5:
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->faceTarget, MSG_m12_attourpoint, &messageData, self);
        timeoutSeconds = 0.0f;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Tourist_LookAroundState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        timeoutSeconds = 0.0f;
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
