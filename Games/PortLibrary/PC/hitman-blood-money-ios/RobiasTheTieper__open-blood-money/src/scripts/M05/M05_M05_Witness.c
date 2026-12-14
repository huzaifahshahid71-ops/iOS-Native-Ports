#include "openblood/decompiled.h"
#include "Alllevels/Armed.h"

#define M05_M05_WITNESS_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        u32 witnessFlags; \
        struct { \
            u8 busy : 1; \
            u8 utilityBoxBroken : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 lastWaypoint; \
    s32 couchStartSeconds; \
    s32 lastCouchLineSeconds; \
    REF couch; \
    REF safeSpot; \
    REF phoneObject; \
    REF routePartner; \
    REF desk; \
    REF upstairsWaypoints; \
    REF externalWaypointList; \
    REF scriptCommandTarget; \
    REF cameraAnchor; \
    REF phoneRestSpot; \
    REF phoneStandPoint; \
    REF putDownSpot; \
    REF tvController; \
    const char *line1Speech; \
    const char *line1Voice; \
    const char *line2Speech; \
    const char *line2Voice; \
    const char *line3Speech; \
    const char *line3Voice; \
    const char *line4Speech; \
    const char *line4Voice; \
    const char *tvBreakdownLine1; \
    const char *tvBreakdownLine2; \
    const char *tvBreakdownLine3; \
    anim tableGetUpAnim; \
    anim sitDownFrontAnim; \
    anim tableSitDownAnim; \
    anim tvRemoteAnim; \
    anim tableLoopAnim; \
    anim phoneAnim; \
    anim shufflePapers; \
    anim watchTelevision; \
    REF phoneHandset; \
    REF phoneAudioSource; \
    REF heldItem;

typedef struct {
    M05_M05_WITNESS_VARIABLES
} M05_M05_Witness_Variables;
typedef char check_m05_m05_witness_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Witness_Variables) == 0x32c) ? 1 : -1];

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
    s16 clickFrame2;
    s16 clickFrame3;
    s16 clickFrame4;
    s16 clickFrame5;
    s16 clickFrame6;
    s16 pickupFrame;
    s16 putdownFrame;
    u8 unknown26[2];
    f32 channel1;
    f32 channel2;
    f32 channel3;
    f32 channel4;
    f32 channel5;
    f32 channel6;
    f32 sequenceRoll;
} M05_M05_Witness_ChangeTvChannel_Frame;
typedef char check_m05_m05_witness_changetvchannel_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witness_ChangeTvChannel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 unknown14;
    s32 unknown18;
    s32 unknown1C;
    f32 lineChoice;
} M05_M05_Witness_PlaySeatedAnimation_Frame;
typedef char check_m05_m05_witness_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witness_PlaySeatedAnimation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 scaredAnimHandle;
    s32 approachResult;
} M05_M05_Witness_RunToSafeSpotState_run_Frame;
typedef char check_m05_m05_witness_runtosafespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witness_RunToSafeSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 controller;
} M05_M05_Witness_FollowExternalPathState_run_Frame;
typedef char check_m05_m05_witness_followexternalpathstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witness_FollowExternalPathState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    s32 unknown18;
    s32 unknown1C;
    s32 unknown20;
    s32 unknown24;
    f32 lineChoice;
    REF partner;
    REF pathFollower;
} M05_M05_Witness_GoUpstairsState_run_Frame;
typedef char check_m05_m05_witness_goupstairsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witness_GoUpstairsState_run_Frame) == 0x34) ? 1 : -1];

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
    u8 unknown18[4];
} M05_M05_Witness_AnswerPhoneState_run_Frame;
typedef char check_m05_m05_witness_answerphonestate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witness_AnswerPhoneState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 satDown : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 unknown18;
    s32 unknown1C;
    f32 lineChoice;
    s32 approachResult;
} M05_M05_Witness_SitOnCouchState_run_Frame;
typedef char check_m05_m05_witness_sitoncouchstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witness_SitOnCouchState_run_Frame) == 0x28) ? 1 : -1];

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
    f32 lineChoice;
} M05_M05_Witness_ShufflePapersAtDeskState_run_Frame;
typedef char check_m05_m05_witness_shufflepapersatdeskstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witness_ShufflePapersAtDeskState_run_Frame) == 0x1c) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Armed_root_enter_fc;
extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armed;
extern const STATECONTROLLER Alllevels_Armed_root;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_DrawWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayScaredStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayTenseStandAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;

const FUNCTIONCONTROLLER M05_M05_Witness_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_OnStandUp_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_root_run_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_RunToSafeSpotState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_RunToSafeSpotState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_RunToSafeSpotState_run_fc;
const STATECONTROLLER M05_M05_Witness_RunToSafeSpotState;
const STATECONTROLLER M05_M05_Witness_root;
const FUNCTIONCONTROLLER M05_M05_Witness_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_ChangeTvChannel_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_StartHuntingTarget_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_DrawAndHolsterWeaponState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_DrawAndHolsterWeaponState_run_fc;
const STATECONTROLLER M05_M05_Witness_DrawAndHolsterWeaponState;
const FUNCTIONCONTROLLER M05_M05_Witness_ResumeIdleState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_FollowExternalPathState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_FollowExternalPathState_run_fc;
const STATECONTROLLER M05_M05_Witness_FollowExternalPathState;
const FUNCTIONCONTROLLER M05_M05_Witness_GoUpstairsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_GoUpstairsState_run_fc;
const STATECONTROLLER M05_M05_Witness_GoUpstairsState;
const FUNCTIONCONTROLLER M05_M05_Witness_AnswerPhoneState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_AnswerPhoneState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_AnswerPhoneState_run_fc;
const STATECONTROLLER M05_M05_Witness_AnswerPhoneState;
const FUNCTIONCONTROLLER M05_M05_Witness_ResumeIdleState_run_fc;
const STATECONTROLLER M05_M05_Witness_ResumeIdleState;
const FUNCTIONCONTROLLER M05_M05_Witness_SitOnCouchState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_SitOnCouchState_run_fc;
const STATECONTROLLER M05_M05_Witness_SitOnCouchState;
const FUNCTIONCONTROLLER M05_M05_Witness_ShufflePapersAtDeskState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witness_ShufflePapersAtDeskState_run_fc;
const STATECONTROLLER M05_M05_Witness_ShufflePapersAtDeskState;
f32 M05_M05_Witness_root_enter(ScriptState *pSS);
void M05_M05_Witness_Imports(ScriptState *pSS);
void M05_M05_Witness_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witness_on_m05_hmcallstimeout(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witness_on_m05_hmcallswitness(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witness_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witness_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Witness_OnFleeStarted(ScriptState *pSS);
f32 M05_M05_Witness_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M05_M05_Witness_OnStandUp(ScriptState *pSS);
f32 M05_M05_Witness_ReactToThreateningPerception(ScriptState *pSS);
void M05_M05_Witness_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Witness_root_run(ScriptState *pSS);
f32 M05_M05_Witness_RunToSafeSpotState_enter(ScriptState *pSS);
f32 M05_M05_Witness_RunToSafeSpotState_destroy(ScriptState *pSS);
f32 M05_M05_Witness_RunToSafeSpotState_run(ScriptState *pSS);
void M05_M05_Witness_StaticImports(ScriptState *pSS);
void M05_M05_Witness_Initialize(void);
f32 M05_M05_Witness_PlaySeatedAnimation(ScriptState *pSS);
f32 M05_M05_Witness_ChangeTvChannel(ScriptState *pSS);
f32 M05_M05_Witness_StartHuntingTarget(ScriptState *pSS);
void M05_M05_Witness_UnpackResources(ScriptState *pSS);
void M05_M05_Witness_UnpackStaticResources(ScriptState *pSS);
f32 M05_M05_Witness_DrawAndHolsterWeaponState_enter(ScriptState *pSS);
f32 M05_M05_Witness_DrawAndHolsterWeaponState_run(ScriptState *pSS);
f32 M05_M05_Witness_ResumeIdleState_enter(ScriptState *pSS);
f32 M05_M05_Witness_FollowExternalPathState_enter(ScriptState *pSS);
f32 M05_M05_Witness_FollowExternalPathState_run(ScriptState *pSS);
f32 M05_M05_Witness_GoUpstairsState_enter(ScriptState *pSS);
f32 M05_M05_Witness_GoUpstairsState_run(ScriptState *pSS);
f32 M05_M05_Witness_AnswerPhoneState_enter(ScriptState *pSS);
f32 M05_M05_Witness_AnswerPhoneState_destroy(ScriptState *pSS);
f32 M05_M05_Witness_AnswerPhoneState_run(ScriptState *pSS);
f32 M05_M05_Witness_ResumeIdleState_run(ScriptState *pSS);
f32 M05_M05_Witness_SitOnCouchState_enter(ScriptState *pSS);
f32 M05_M05_Witness_SitOnCouchState_run(ScriptState *pSS);
f32 M05_M05_Witness_ShufflePapersAtDeskState_enter(ScriptState *pSS);
f32 M05_M05_Witness_ShufflePapersAtDeskState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Witness_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &M05_M05_Witness_ReactToThreateningPerception_fc,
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
    &M05_M05_Witness_StartHuntingTarget_fc,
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
    &M05_M05_Witness_PlaySeatedAnimation_fc,
    &M05_M05_Witness_DisableUpperBodyHoldAnimations_fc,
    &M05_M05_Witness_OnStandUp_fc,
    &Alllevels_Human_SaveInterruptedState_fc,
    &Alllevels_Human_PressButton_fc,
    &Alllevels_Human_AskForHelp_fc,
    &M05_M05_Witness_OnFleeStarted_fc,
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
};
static const STATECONTROLLER *const M05_M05_Witness_virtual_states[] = {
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
    &M05_M05_Witness_RunToSafeSpotState,
};
typedef struct {
    LocalVarEntry header;
    u8 results;
    u8 unknown15[2];
    u8 unknown17;
} M05_M05_Witness_OnStandUp_Frame;
const FUNCTIONCONTROLLER M05_M05_Witness_root_enter_fc = { M05_M05_Witness_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_OnFleeStarted_fc = { M05_M05_Witness_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_DisableUpperBodyHoldAnimations_fc = { M05_M05_Witness_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_OnStandUp_fc = { M05_M05_Witness_OnStandUp, sizeof(M05_M05_Witness_OnStandUp_Frame), SC_LOCALS_SIZE(M05_M05_Witness_OnStandUp_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_ReactToThreateningPerception_fc = { M05_M05_Witness_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_root_run_fc = { M05_M05_Witness_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_RunToSafeSpotState_enter_fc = { M05_M05_Witness_RunToSafeSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_RunToSafeSpotState_destroy_fc = { M05_M05_Witness_RunToSafeSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_RunToSafeSpotState_run_fc = { M05_M05_Witness_RunToSafeSpotState_run, sizeof(M05_M05_Witness_RunToSafeSpotState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witness_RunToSafeSpotState_run_Frame, scaredAnimHandle), 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_PlaySeatedAnimation_fc = { M05_M05_Witness_PlaySeatedAnimation, sizeof(M05_M05_Witness_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M05_M05_Witness_PlaySeatedAnimation_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_ChangeTvChannel_fc = { M05_M05_Witness_ChangeTvChannel, sizeof(M05_M05_Witness_ChangeTvChannel_Frame), SC_LOCALS_SIZE(M05_M05_Witness_ChangeTvChannel_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_StartHuntingTarget_fc = { M05_M05_Witness_StartHuntingTarget, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_DrawAndHolsterWeaponState_enter_fc = { M05_M05_Witness_DrawAndHolsterWeaponState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_DrawAndHolsterWeaponState_run_fc = { M05_M05_Witness_DrawAndHolsterWeaponState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_ResumeIdleState_enter_fc = { M05_M05_Witness_ResumeIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_FollowExternalPathState_enter_fc = { M05_M05_Witness_FollowExternalPathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_FollowExternalPathState_run_fc = { M05_M05_Witness_FollowExternalPathState_run, sizeof(M05_M05_Witness_FollowExternalPathState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witness_FollowExternalPathState_run_Frame, controller), 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_GoUpstairsState_enter_fc = { M05_M05_Witness_GoUpstairsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_GoUpstairsState_run_fc = { M05_M05_Witness_GoUpstairsState_run, sizeof(M05_M05_Witness_GoUpstairsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witness_GoUpstairsState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_AnswerPhoneState_enter_fc = { M05_M05_Witness_AnswerPhoneState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_AnswerPhoneState_destroy_fc = { M05_M05_Witness_AnswerPhoneState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_AnswerPhoneState_run_fc = { M05_M05_Witness_AnswerPhoneState_run, sizeof(M05_M05_Witness_AnswerPhoneState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witness_AnswerPhoneState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_ResumeIdleState_run_fc = { M05_M05_Witness_ResumeIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_SitOnCouchState_enter_fc = { M05_M05_Witness_SitOnCouchState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_SitOnCouchState_run_fc = { M05_M05_Witness_SitOnCouchState_run, sizeof(M05_M05_Witness_SitOnCouchState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witness_SitOnCouchState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_ShufflePapersAtDeskState_enter_fc = { M05_M05_Witness_ShufflePapersAtDeskState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witness_ShufflePapersAtDeskState_run_fc = { M05_M05_Witness_ShufflePapersAtDeskState_run, sizeof(M05_M05_Witness_ShufflePapersAtDeskState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witness_ShufflePapersAtDeskState_run_Frame, frameFlags), 0 };
static unsigned short M05_M05_Witness_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M05_M05_Witness_Variables, line1Speech), SC_MEMBER_END(M05_M05_Witness_Variables, tvBreakdownLine3), FIXUP_END };
const STATECONTROLLER M05_M05_Witness_root = { &M05_M05_Witness_root_run_fc, &M05_M05_Witness_root_enter_fc, 0, 0, M05_M05_Witness_functions, 1, 6, &Alllevels_Armed_root, M05_M05_Witness_root_strings };
const STATECONTROLLER M05_M05_Witness_RunToSafeSpotState = { &M05_M05_Witness_RunToSafeSpotState_run_fc, &M05_M05_Witness_RunToSafeSpotState_enter_fc, &M05_M05_Witness_RunToSafeSpotState_destroy_fc, 0, M05_M05_Witness_functions, 2, 6, &M05_M05_Witness_root, 0 };
const STATECONTROLLER M05_M05_Witness_DrawAndHolsterWeaponState = { &M05_M05_Witness_DrawAndHolsterWeaponState_run_fc, &M05_M05_Witness_DrawAndHolsterWeaponState_enter_fc, 0, 0, M05_M05_Witness_functions, 3, 6, &M05_M05_Witness_ResumeIdleState, 0 };
const STATECONTROLLER M05_M05_Witness_FollowExternalPathState = { &M05_M05_Witness_FollowExternalPathState_run_fc, &M05_M05_Witness_FollowExternalPathState_enter_fc, 0, 0, M05_M05_Witness_functions, 3, 6, &M05_M05_Witness_ResumeIdleState, 0 };
const STATECONTROLLER M05_M05_Witness_GoUpstairsState = { &M05_M05_Witness_GoUpstairsState_run_fc, &M05_M05_Witness_GoUpstairsState_enter_fc, 0, 0, M05_M05_Witness_functions, 3, 6, &M05_M05_Witness_ResumeIdleState, 0 };
const STATECONTROLLER M05_M05_Witness_AnswerPhoneState = { &M05_M05_Witness_AnswerPhoneState_run_fc, &M05_M05_Witness_AnswerPhoneState_enter_fc, &M05_M05_Witness_AnswerPhoneState_destroy_fc, 0, M05_M05_Witness_functions, 3, 6, &M05_M05_Witness_ResumeIdleState, 0 };
const STATECONTROLLER M05_M05_Witness_ResumeIdleState = { &M05_M05_Witness_ResumeIdleState_run_fc, &M05_M05_Witness_ResumeIdleState_enter_fc, 0, 0, M05_M05_Witness_functions, 2, 6, &M05_M05_Witness_root, 0 };
const STATECONTROLLER M05_M05_Witness_SitOnCouchState = { &M05_M05_Witness_SitOnCouchState_run_fc, &M05_M05_Witness_SitOnCouchState_enter_fc, 0, 0, M05_M05_Witness_functions, 3, 6, &M05_M05_Witness_ResumeIdleState, 0 };
const STATECONTROLLER M05_M05_Witness_ShufflePapersAtDeskState = { &M05_M05_Witness_ShufflePapersAtDeskState_run_fc, &M05_M05_Witness_ShufflePapersAtDeskState_enter_fc, 0, 0, M05_M05_Witness_functions, 3, 6, &M05_M05_Witness_ResumeIdleState, 0 };
static const SCRIPTIMPORT M05_M05_Witness_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Witness_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Witness = {
    "M05_M05_Witness",
    sizeof(M05_M05_Witness_Variables),
    sizeof(Alllevels_Armed_StateVariables),
    &M05_M05_Witness_root,
    &__ob_script_Alllevels_Armed,
    M05_M05_Witness_virtual_states,
    M05_M05_Witness_ProcessMessage,
    M05_M05_Witness_Initialize,
    M05_M05_Witness_statics,
    M05_M05_Witness_Imports,
    M05_M05_Witness_StaticImports,
    M05_M05_Witness_UnpackResources,
    M05_M05_Witness_UnpackStaticResources,
    M05_M05_Witness_properties
};

f32 M05_M05_Witness_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witness_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->sitDownFrontAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitDownFront");
        pScriptVariables->tvRemoteAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TV_SwapChannel");
        pScriptVariables->watchTelevision = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TV_Watch");
        pScriptVariables->tableSitDownAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Table_SitDown");
        pScriptVariables->tableLoopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Table_Loop");
        pScriptVariables->tableGetUpAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Table_GetUp");
        pScriptVariables->shufflePapers = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Look_At_Paper");
        pScriptVariables->phoneAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Talk_FBI");
        pScriptVariables->busy = 0;
        pScriptVariables->utilityBoxBroken = 0;
        pScriptVariables->line1Speech = "/M05/Oneliners/WitnessPickUpPhone1/M05_WPUP1_01Witness";
        pScriptVariables->line2Speech = "/M05/Oneliners/WitnessPickUpPhone1/M05_WPUP1_02Witness";
        pScriptVariables->line3Speech = "/M05/Oneliners/WitnessPickUpPhone1/M05_WPUP1_03Witness";
        pScriptVariables->line4Speech = "/M05/Oneliners/WitnessPickUpPhone1/M05_WPUP1_04Witness";
        pScriptVariables->line1Voice = "/M05/Oneliners/WitnessPickUpPhone1/M05_WPUP1_01WitnessR";
        pScriptVariables->line2Voice = "/M05/Oneliners/WitnessPickUpPhone1/M05_WPUP1_02WitnessR";
        pScriptVariables->line3Voice = "/M05/Oneliners/WitnessPickUpPhone1/M05_WPUP1_03WitnessR";
        pScriptVariables->line4Voice = "/M05/Oneliners/WitnessPickUpPhone1/M05_WPUP1_04WitnessR";
        pScriptVariables->tvBreakdownLine1 = "/M05/Oneliners/TvBreakdown/M05_TVB_01Witness";
        pScriptVariables->tvBreakdownLine2 = "/M05/Oneliners/TvBreakdown/M05_TVB_02Witness";
        pScriptVariables->tvBreakdownLine3 = "/M05/Oneliners/TvBreakdown/M05_TVB_03Witness";
        pScriptVariables->idleState = &M05_M05_Witness_GoUpstairsState;
        SF.SendScriptCommand(pScriptVariables->scriptCommandTarget, MSG_m05_switchchannel, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pScriptVariables->seatedClip = pScriptVariables->watchTelevision;
        break;
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Witness_Imports(ScriptState *pSS) {
    M05_M05_Witness_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->couch, sizeof(pScriptVariables->couch));
    SF.Input(&pScriptVariables->desk, sizeof(pScriptVariables->desk));
    SF.Input(&pScriptVariables->upstairsWaypoints, sizeof(pScriptVariables->upstairsWaypoints));
    SF.Input(&pScriptVariables->externalWaypointList, sizeof(pScriptVariables->externalWaypointList));
    SF.Input(&pScriptVariables->routePartner, sizeof(pScriptVariables->routePartner));
    SF.Input(&pScriptVariables->phoneStandPoint, sizeof(pScriptVariables->phoneStandPoint));
    SF.Input(&pScriptVariables->heldItem, sizeof(pScriptVariables->heldItem));
    SF.Input(&pScriptVariables->putDownSpot, sizeof(pScriptVariables->putDownSpot));
    SF.Input(&pScriptVariables->phoneHandset, sizeof(pScriptVariables->phoneHandset));
    SF.Input(&pScriptVariables->phoneAudioSource, sizeof(pScriptVariables->phoneAudioSource));
    SF.Input(&pScriptVariables->phoneRestSpot, sizeof(pScriptVariables->phoneRestSpot));
    SF.Input(&pScriptVariables->cameraAnchor, sizeof(pScriptVariables->cameraAnchor));
    SF.Input(&pScriptVariables->scriptCommandTarget, sizeof(pScriptVariables->scriptCommandTarget));
    SF.Input(&pScriptVariables->tvController, sizeof(pScriptVariables->tvController));
    SF.Input(&pScriptVariables->phoneObject, sizeof(pScriptVariables->phoneObject));
    SF.Input(&pScriptVariables->safeSpot, sizeof(pScriptVariables->safeSpot));
}

void M05_M05_Witness_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Witness_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->utilityBoxBroken = 1;
}

void M05_M05_Witness_on_m05_hmcallstimeout(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->idleState = &M05_M05_Witness_FollowExternalPathState;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Witness_FollowExternalPathState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M05_M05_Witness_on_m05_hmcallswitness(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        s32 priority;
        f32 duration;
        REF cameraAnchor;
        REF target;
        eEventCameraPosition screenPosition;
    } PhoneCameraArguments;
    typedef union {
        LocalVarEntry header;
        volatile PhoneCameraArguments camera;
        ScriptStateChangeArguments change;
        ScriptStateTransitionFrame stateChange;
    } WitnessPhoneFrame;
    typedef char CheckPhoneFrameLayout[(sizeof(void *) != 4 ||
                                           (sizeof(WitnessPhoneFrame) == 0x28 &&
                                               SC_MEMBER_OFFSET(PhoneCameraArguments, cameraAnchor) == 0x1C &&
                                               SC_MEMBER_OFFSET(PhoneCameraArguments, target) == 0x20 &&
                                               SC_MEMBER_OFFSET(PhoneCameraArguments, screenPosition) == 0x24))
            ? 1
            : -1];
    enum { PhoneCameraBlocked = 1 << 15 };
    M05_M05_Witness_Variables *variables = pSS->m_pScriptVariables;
    WitnessPhoneFrame *frame = SF.Alloc(sizeof(*frame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!(variables->flags & PhoneCameraBlocked)) {
        ScriptImports.Hm3Gui__Displaypipinfo("/M05/Info/WittnessAnswersCellphone");
        {
            volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)frame;
            vargs->subject = variables->phoneHandset;
            vargs->lookAt = variables->cameraAnchor;
            vargs->priority = 50;
            vargs->duration = 10.0f;
            vargs->position = eEventCameraPosition_Bottom;
        }
        __ob_rt_call_any(pSS, &frame->header, 6, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
    }
    variables->idleState = &M05_M05_Witness_AnswerPhoneState;
    if (variables->perception.level == eInterestlevel_Neutral) {
        frame->change.target = &M05_M05_Witness_AnswerPhoneState;
        __ob_rt_call_state(pSS, &frame->header, 7, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M05_M05_Witness_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Witness_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->utilityBoxBroken = 0;
}

void M05_M05_Witness_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeWaypointIndex[4];
        s32 index;
    } WitnessWaypointEvent;
    typedef char CheckWaypointIndexOffset[(sizeof(void *) != 4 || (SC_MEMBER_OFFSET(WitnessWaypointEvent, index) == 4)) ? 1 : -1];
    M05_M05_Witness_Variables *variables = pSS->m_pScriptVariables;
    const WitnessWaypointEvent *event = pData;
    ScriptStateTransitionFrame *change = SF.Alloc(sizeof(*change));
    s32 waypoint;
    s8 followMessage;

    if (change == NULL) {
        ZDebugBreak();
    }
    waypoint = event->index;
    variables->lastWaypoint = waypoint;
    if (waypoint == 1) {
        const STATECONTROLLER *next = &M05_M05_Witness_ShufflePapersAtDeskState;
        variables->idleState = next;
        if (next != NULL) {
            change->target = next;
            __ob_rt_call_state(pSS, &change->header, 3, &__ob_rt_change_state);
        }
    } else if (waypoint == 2) {
        const STATECONTROLLER *next;

        SF.SendScriptCommand(variables->routePartner, MSG_m05_stopfollowdownstairs, NULL, pSS->m_rThis);
        next = &M05_M05_Witness_SitOnCouchState;
        variables->idleState = next;
        if (next != NULL) {
            change->target = next;
            __ob_rt_call_state(pSS, &change->header, 4, &__ob_rt_change_state);
        }
    } else if (waypoint == 3) {
        SF.SendScriptCommand(variables->routePartner, MSG_m05_stopfollowupstairs, NULL, pSS->m_rThis);
    } else if (waypoint == 4) {
        followMessage = 0;
        SF.SendScriptCommand(variables->routePartner, MSG_m05_followwitness, &followMessage, pSS->m_rThis);
    } else if (waypoint == 5) {
        change->target = &M05_M05_Witness_DrawAndHolsterWeaponState;
        __ob_rt_call_state(pSS, &change->header, 5, &__ob_rt_change_state);
    }
    SF.Free(change);
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witness_OnFleeStarted_Children;

f32 M05_M05_Witness_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witness_OnFleeStarted_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witness_OnFleeStarted_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((pScriptVariables->status & BASEFUNC_STATUS_IS_ARMED) && ScriptImports.Zhm3Actor__Ownsownweapon(pSS->m_rThis) != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witness_RunToSafeSpotState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witness_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 time;
    M05_M05_Witness_Variables *pScriptVariables;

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
        pScriptVariables->couchStartSeconds = (s32)ScriptImports.Engine__Gettime();
        time = (s32)ScriptImports.Engine__Gettime();
        pScriptVariables->savedClip = 0;
        pScriptVariables->busy = 1;
        pScriptVariables->lastCouchLineSeconds = time;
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
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    LocalVarEntry header;
} M05_M05_Witness_OnStandUp_Children;

f32 M05_M05_Witness_OnStandUp(ScriptState *pSS) {
    enum { ItemRemoved = 1 << 0 };
    typedef struct {
        LocalVarEntry header;
        u8 results;
        u8 reserved[3];
        REF actor;
        REF item;
    } RemoveItemArguments;
    typedef char check_remove_item_arguments[(sizeof(void *) != 4 || sizeof(RemoveItemArguments) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;
    M05_M05_Witness_OnStandUp_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    frame = (M05_M05_Witness_OnStandUp_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M05_M05_Witness_OnStandUp_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witness_OnStandUp_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            Alllevels_Human_DetachItemFromLeftHand_Frame *removeItem = (Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables;
            removeItem->actor = pSS->m_rThis;
            removeItem->item = pScriptVariables->heldItem;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
        goto finish;
    case 2:
        frame->results = (frame->results & ~ItemRemoved) | (((RemoveItemArguments *)pFrame->m_pNextVariables)->results & ItemRemoved);
        ScriptImports.Item__Setowner(0, pScriptVariables->heldItem);
        ScriptImports.Zgeom__Copyobjectposdir(pScriptVariables->heldItem, pScriptVariables->putDownSpot);
finish:
        pScriptVariables->busy = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witness_ReactToThreateningPerception(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Witness_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_utilboxrepaired:
        M05_M05_Witness_on_utilboxrepaired(pSS, msg, pData);
        return;
    case MSG_breakutilbox:
        M05_M05_Witness_on_breakutilbox(pSS, msg, pData);
        return;
    case MSG_m05_hmcallstimeout:
        M05_M05_Witness_on_m05_hmcallstimeout(pSS, msg, pData);
        return;
    case MSG_m05_hmcallswitness:
        M05_M05_Witness_on_m05_hmcallswitness(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M05_M05_Witness_on_waypointnotify(pSS, msg, pData);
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

f32 M05_M05_Witness_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Witness_root_enter_fc);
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

f32 M05_M05_Witness_RunToSafeSpotState_enter(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    M05_M05_Witness_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witness_RunToSafeSpotState;
        if ((pScriptVariables->status & BASEFUNC_STATUS_IS_ARMED) && ScriptImports.Zhm3Actor__Ownsownweapon(pSS->m_rThis) != 0) {
            pScriptVariables->perception.type = ePerceptionType_Sound_StartMarker;
        }
        messageData = 1;
        SF.SendScriptCommand(pScriptVariables->routePartner, MSG_m05_followwitness, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

f32 M05_M05_Witness_RunToSafeSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->routePartner, MSG_m05_stopfollowdownstairs, NULL, pSS->m_rThis);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
} M05_M05_Witness_RunToSafeSpotState_run_Children;

f32 M05_M05_Witness_RunToSafeSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 scaredAnimHandle;
        volatile s32 approachResult;
    } WitnessState1Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 drawWeapon : 1;
        u8 : 7;
    } HolsterWeaponArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;

    enum { CallFrameSize = sizeof(M05_M05_Witness_RunToSafeSpotState_run_Children),
        FlagArmed = 0x80 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Witness_Variables *vars = pSS->m_pScriptVariables;
    WitnessState1Frame *frame = (WitnessState1Frame *)pFrame;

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
    case 1:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->safeSpot) > 100.0f) {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->safeSpot;
            args->callback = NULL;
            args->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
check_weapon:
        if (!(vars->status & FlagArmed) ||
            ScriptImports.Zhm3Actor__Ownsownweapon(pSS->m_rThis) == 0) {
            {
                volatile AnimPlayArguments *args;
                vars->isArmed = 0;
                args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
                args->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        } else {
            ((volatile HolsterWeaponArguments *)pFrame->m_pNextVariables)->drawWeapon = 1;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 3.0f;
    case 5: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
        goto start_scared;
    case 7:
        goto start_scared_holster;
    case 2:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        goto check_weapon;
start_scared:
start_scared_holster:
        frame->scaredAnimHandle = ScriptImports.Zlink__Playanimsegment(
            pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2, ANIMCON_StopMatching | ANIMCON_Loop, 0.0f, -1.0f, 1.0f);
    case 8:
    case 9:
loop_scared:
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        if (ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, frame->scaredAnimHandle)) {
            pFrame->m_lFunctionIndex = 11;
            return 0.5f;
        case 11:
            goto loop_scared_next;
        } else {
            frame->scaredAnimHandle = ScriptImports.Zlink__Playanimsegment(
                pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2, ANIMCON_StopMatching | ANIMCON_Loop, 0.0f, -1.0f, 1.0f);
            pFrame->m_lFunctionIndex = 12;
            return 0.0f;
        case 12:
            goto loop_scared;
        }
loop_scared_next:
        goto loop_scared;
    case 13:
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

void M05_M05_Witness_StaticImports(ScriptState *pSS) {
}

void M05_M05_Witness_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    LocalVarEntry header;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M05_M05_Witness_ChangeTvChannel_Frame M05_M05_Witness_ChangeTvChannel;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witness_PlaySeatedAnimation_Children;

f32 M05_M05_Witness_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        s32 playbackMode;
        anim clip;
    } PlayAnimationArguments;
    typedef struct {
        LocalVarEntry header;
        s32 breakdownLineHandles[3];
        f32 lineChoice;
    } WitnessCouchFrame;
    typedef char CheckCouchFrameLayout[(sizeof(void *) != 4 ||
                                           (sizeof(WitnessCouchFrame) == 0x24 &&
                                               SC_MEMBER_OFFSET(WitnessCouchFrame, breakdownLineHandles) == 0x14 &&
                                               SC_MEMBER_OFFSET(WitnessCouchFrame, lineChoice) == 0x20))
            ? 1
            : -1];
    enum { ChildFrameSize = sizeof(M05_M05_Witness_PlaySeatedAnimation_Children),
        TelevisionBroken = 2,
        AmbientPlaybackMode = 5 };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    const char *breakdownLine;
    const char *couchLine;
    M05_M05_Witness_Variables *variables;
    WitnessCouchFrame *couch;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    couch = (WitnessCouchFrame *)pFrame;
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
        volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
        args->clip = variables->watchTelevision;
        args->playbackMode = AmbientPlaybackMode;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        if (variables->witnessFlags & TelevisionBroken) {
            __ob_rt_call(pSS, pFrame, 3, &M05_M05_Witness_ChangeTvChannel_fc);
            return SC_CONTINUE;
        }
        if (60.0f < (ScriptImports.Engine__Gettime() - (f32)variables->couchStartSeconds)) {
            variables->idleState = &M05_M05_Witness_GoUpstairsState;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witness_GoUpstairsState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 8:
        if (10.0f < (ScriptImports.Engine__Gettime() - (f32)variables->lastCouchLineSeconds)) {
            __ob_rt_call(pSS, pFrame, 9, &M05_M05_Witness_ChangeTvChannel_fc);
            return SC_CONTINUE;
        }
    case 7:
updateWitnessWife:
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlaySeatedAnimation_fc);
        return SC_CONTINUE;
    case 3:
        couch->lineChoice = ScriptImports.Engine__Random() * 3.0f;
        if (((volatile WitnessCouchFrame *)couch)->lineChoice < 2.0f) {
            if (((volatile WitnessCouchFrame *)couch)->lineChoice < 1.0f) {
                breakdownLine = variables->tvBreakdownLine1;
                ((SpeechArguments *)pFrame->m_pNextVariables)->line = breakdownLine;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            } else {
                breakdownLine = variables->tvBreakdownLine2;
                ((SpeechArguments *)pFrame->m_pNextVariables)->line = breakdownLine;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        } else {
            breakdownLine = variables->tvBreakdownLine3;
            ((SpeechArguments *)pFrame->m_pNextVariables)->line = breakdownLine;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 4:
        couch->breakdownLineHandles[0] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
resumeTelevision:
        {
            volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
            args->clip = variables->watchTelevision;
            args->playbackMode = AmbientPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile WitnessCouchFrame *)couch)->breakdownLineHandles[1] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto resumeTelevision;
    case 6:
        ((volatile WitnessCouchFrame *)couch)->breakdownLineHandles[2] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto resumeTelevision;
    case 9:
        couch->lineChoice = ScriptImports.Engine__Random() * 4.0f;
        if (((volatile WitnessCouchFrame *)couch)->lineChoice < 2.0f) {
            if (((volatile WitnessCouchFrame *)couch)->lineChoice < 1.0f) {
                couchLine = "/M05/Oneliners/WitnessSitInCouch/M05_WSIC_02Witness";
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, couchLine);
                {
                    volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
                    args->clip = variables->watchTelevision;
                    args->playbackMode = AmbientPlaybackMode;
                }
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
                return SC_CONTINUE;
            }
            couchLine = "/M05/Oneliners/WitnessSitInCouch/M05_WSIC_06Witness";
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, couchLine);
            {
                volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
                args->clip = variables->watchTelevision;
                args->playbackMode = AmbientPlaybackMode;
            }
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        } else {
            if (((volatile WitnessCouchFrame *)couch)->lineChoice < 3.0f) {
                couchLine = "/M05/Oneliners/WitnessSitInCouch/M05_WSIC_09Witness";
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, couchLine);
                {
                    volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
                    args->clip = variables->watchTelevision;
                    args->playbackMode = AmbientPlaybackMode;
                }
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
                return SC_CONTINUE;
            }
            couchLine = "/M05/Oneliners/WitnessSitInCouch/M05_WSIC_10Witness";
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, couchLine);
            {
                volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
                args->clip = variables->watchTelevision;
                args->playbackMode = AmbientPlaybackMode;
            }
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 10:
        variables->lastCouchLineSeconds = (s32)ScriptImports.Engine__Gettime();
        goto updateWitnessWife;
    case 11:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M05_M05_Witness_ChangeTvChannel_Children;

f32 M05_M05_Witness_ChangeTvChannel(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 itemFlags;
        volatile s8 channelOffset;
        volatile s16 clickFrame1;
        volatile s16 clickFrame2;
        volatile s16 clickFrame3;
        volatile s16 clickFrame4;
        volatile s16 clickFrame5;
        volatile s16 clickFrame6;
        volatile s16 pickupFrame;
        volatile s16 putdownFrame;
        u8 pad26[2];
        volatile f32 channel1;
        volatile f32 channel2;
        volatile f32 channel3;
        volatile f32 channel4;
        volatile f32 channel5;
        volatile f32 channel6;
        volatile f32 sequenceRoll;
    } WitnessTvFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } ItemHandArguments;

    enum { CallFrameSize = sizeof(M05_M05_Witness_ChangeTvChannel_Children),
        FlagSkipChannelSwitch = 0x2 };
    s32 channelId1, channelId2, channelId3, channelId4, channelId5, channelId6;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Witness_Variables *vars = pSS->m_pScriptVariables;
    WitnessTvFrame *frame = (WitnessTvFrame *)pFrame;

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
        volatile ScriptAnimationSegmentFrame *seg;
        frame->pickupFrame = 43;
        frame->putdownFrame = 163;
        frame->clickFrame1 = 72;
        frame->clickFrame2 = 92;
        frame->clickFrame3 = 106;
        frame->clickFrame4 = 119;
        frame->clickFrame5 = 130;
        frame->clickFrame6 = 141;
        frame->channelOffset = 0;
        frame->sequenceRoll = ScriptImports.Engine__Random() * 3.0f;
        if (frame->sequenceRoll < 2.0f) {
            if (frame->sequenceRoll < 1.0f) {
                frame->channelOffset = 0;
                frame->channel1 = 1.0f;
                frame->channel2 = 2.0f;
                frame->channel3 = 0.0f;
                frame->channel4 = 1.0f;
                frame->channel5 = 2.0f;
                frame->channel6 = 0.0f;
            } else {
                frame->channelOffset = 1;
                frame->channel1 = 2.0f;
                frame->channel2 = 0.0f;
                frame->channel3 = 1.0f;
                frame->channel4 = 2.0f;
                frame->channel5 = 0.0f;
                frame->channel6 = 1.0f;
            }
        } else {
            frame->channelOffset = 2;
            frame->channel1 = 0.0f;
            frame->channel2 = 1.0f;
            frame->channel3 = 2.0f;
            frame->channel4 = 0.0f;
            frame->channel5 = 1.0f;
            frame->channel6 = 2.0f;
        }
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->tvRemoteAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 1.0f;
        seg->to = frame->pickupFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->heldItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        frame->itemFlags.b1 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
        seg->clip = vars->tvRemoteAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->pickupFrame;
        seg->to = frame->clickFrame1;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        if (!(vars->witnessFlags & FlagSkipChannelSwitch)) {
            channelId1 = (s32)frame->channel1;
            SF.SendCommand(vars->tvController, MSG_tvcontroller_switchchannel, &channelId1, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 5: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->tvRemoteAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->clickFrame1;
        seg->to = frame->clickFrame2;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
        if (!(vars->witnessFlags & FlagSkipChannelSwitch)) {
            channelId2 = (s32)frame->channel2;
            SF.SendCommand(vars->tvController, MSG_tvcontroller_switchchannel, &channelId2, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        }
    case 7: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->tvRemoteAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->clickFrame2;
        seg->to = frame->clickFrame3;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        if (!(vars->witnessFlags & FlagSkipChannelSwitch)) {
            channelId3 = (s32)frame->channel3;
            SF.SendCommand(vars->tvController, MSG_tvcontroller_switchchannel, &channelId3, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        }
    case 9: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->tvRemoteAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->clickFrame3;
        seg->to = frame->clickFrame4;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
        if (!(vars->witnessFlags & FlagSkipChannelSwitch)) {
            channelId4 = (s32)frame->channel4;
            SF.SendCommand(vars->tvController, MSG_tvcontroller_switchchannel, &channelId4, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
        }
    case 11: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->tvRemoteAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->clickFrame4;
        seg->to = frame->clickFrame5;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
        if (!(vars->witnessFlags & FlagSkipChannelSwitch)) {
            channelId5 = (s32)frame->channel5;
            SF.SendCommand(vars->tvController, MSG_tvcontroller_switchchannel, &channelId5, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 13)) {
                return 0.0f;
            }
        }
    case 13: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->tvRemoteAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->clickFrame5;
        seg->to = frame->clickFrame6;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 14:
        if (!(vars->witnessFlags & FlagSkipChannelSwitch)) {
            channelId6 = (s32)frame->channel6;
            SF.SendCommand(vars->tvController, MSG_tvcontroller_switchchannel, &channelId6, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 15)) {
                return 0.0f;
            }
        }
    case 15: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->tvRemoteAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->clickFrame6;
        seg->to = frame->putdownFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 16: {
        volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->heldItem;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 17: {
        volatile ScriptAnimationSegmentFrame *seg;
        frame->itemFlags.b0 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Zgeom__Copyobjectposdir(vars->heldItem, vars->putDownSpot);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->tvRemoteAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->putdownFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 18:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witness_StartHuntingTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witness_RunToSafeSpotState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Witness_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Witness_UnpackStaticResources(ScriptState *pSS) {
}

f32 M05_M05_Witness_DrawAndHolsterWeaponState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witness_DrawAndHolsterWeaponState_run_Children;

f32 M05_M05_Witness_DrawAndHolsterWeaponState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;
    u8 flagsByte;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witness_DrawAndHolsterWeaponState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witness_DrawAndHolsterWeaponState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile u32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/WitnessSitInCouch/M05_WSIC_07Witness");
        pFrame->m_lFunctionIndex = 3;
        return 1.8f;
    case 3:
        flagsByte = *(u8 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode;
        *(s8 *)&((Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->frameFlags = flagsByte | 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 3.0f;
    case 5:
        flagsByte = *(u8 *)&((Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->frameFlags;
        *(s8 *)&((Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables)->frameFlags = flagsByte | 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

f32 M05_M05_Witness_ResumeIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witness_FollowExternalPathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witness_FollowExternalPathState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witness_FollowExternalPathState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witness_FollowExternalPathState_run_Frame *frame;
    const volatile M05_M05_Witness_FollowExternalPathState_run_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Witness_FollowExternalPathState_run_Frame *)pFrame;
    vframe = (const volatile M05_M05_Witness_FollowExternalPathState_run_Frame *)pFrame;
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
        frame->controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        ScriptImports.Pathfollower__Setexternalwaypointlist(vframe->controller, pScriptVariables->externalWaypointList);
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

f32 M05_M05_Witness_GoUpstairsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witness_GoUpstairsState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witness_GoUpstairsState_run_Children;

f32 M05_M05_Witness_GoUpstairsState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        s32 playbackMode;
        anim clip;
    } PlayAnimationArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
        s32 upstairsLineHandles[4];
        f32 lineChoice;
        REF partner;
        REF pathFollower;
    } WitnessUpstairsFrame;
    typedef char CheckUpstairsFrameLayout[(sizeof(void *) != 4 ||
                                              (sizeof(WitnessUpstairsFrame) == 0x34 &&
                                                  SC_MEMBER_OFFSET(WitnessUpstairsFrame, upstairsLineHandles) == 0x18 &&
                                                  SC_MEMBER_OFFSET(WitnessUpstairsFrame, lineChoice) == 0x28 &&
                                                  SC_MEMBER_OFFSET(WitnessUpstairsFrame, partner) == 0x2C))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turnResult;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef char CheckTurnArgumentsLayout[(sizeof(void *) != 4 ||
                                              (SC_MEMBER_OFFSET(TurnArguments, tolerance) == 0x18 &&
                                                  SC_MEMBER_OFFSET(TurnArguments, target) == 0x1C))
            ? 1
            : -1];
    enum { ChildFrameSize = sizeof(M05_M05_Witness_GoUpstairsState_run_Children),
        TurnSucceeded = 1,
        AmbientPlaybackMode = 5 };
    s8 followMessage;
    LocalVarEntry *pFrame;
    PlayAnimationArguments *animation;
    LocalVarEntry *nextFrame;
    s32 resumeIndex;
    M05_M05_Witness_Variables *variables;
    WitnessUpstairsFrame *upstairs;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    upstairs = (WitnessUpstairsFrame *)pFrame;

resume:
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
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
        upstairs->partner = variables->routePartner;
        if (!ScriptImports.Zactor__Isdead(((volatile WitnessUpstairsFrame *)upstairs)->partner)) {
            volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
            turn->target = variables->routePartner;
            turn->quickTurn = 0;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
setUpstairsPath:
        upstairs->pathFollower = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        ScriptImports.Pathfollower__Setexternalwaypointlist(((volatile WitnessUpstairsFrame *)upstairs)->pathFollower, variables->upstairsWaypoints);
        followMessage = 0;
        SF.SendScriptCommand(variables->routePartner, MSG_m05_followwitness, &followMessage, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        animation = (PlayAnimationArguments *)pFrame->m_pNextVariables;
        upstairs->turnFlags = (((volatile WitnessUpstairsFrame *)upstairs)->turnFlags & ~TurnSucceeded) |
            (((TurnArguments *)animation)->turnResult & TurnSucceeded);
        {
            volatile PlayAnimationArguments *vargs = (volatile PlayAnimationArguments *)animation;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = AmbientPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        upstairs->lineChoice = ScriptImports.Engine__Random() * 4.0f;
        if (((volatile WitnessUpstairsFrame *)upstairs)->lineChoice < 2.0f) {
            if (((volatile WitnessUpstairsFrame *)upstairs)->lineChoice < 1.0f) {
                ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M05/Oneliners/WitnessGoUpstairs/M05_WGU_01Witness";
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M05/Oneliners/WitnessGoUpstairs/M05_WGU_02Witness";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        } else {
            if (((volatile WitnessUpstairsFrame *)upstairs)->lineChoice < 3.0f) {
                ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M05/Oneliners/WitnessGoUpstairs/M05_WGU_03Witness";
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M05/Oneliners/WitnessGoUpstairs/M05_WGU_04Witness";
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 4:
        upstairs->upstairsLineHandles[0] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto setUpstairsPath;
    case 5:
        upstairs->upstairsLineHandles[1] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto setUpstairsPath;
    case 6:
        upstairs->upstairsLineHandles[2] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto setUpstairsPath;
    case 7:
        upstairs->upstairsLineHandles[3] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto setUpstairsPath;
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

f32 M05_M05_Witness_AnswerPhoneState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witness_AnswerPhoneState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witness_AnswerPhoneState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->phoneObject, MSG_m05_phonecanringagain, NULL, pSS->m_rThis);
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witness_AnswerPhoneState_run_Children;

f32 M05_M05_Witness_AnswerPhoneState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 itemFlags;
        u8 pad15[3];
        ScriptArgumentWord approachResult;
    } WitnessState6Frame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } ItemHandArguments;

    enum { CallFrameSize = sizeof(M05_M05_Witness_AnswerPhoneState_run_Children),
        AnimModePhone = 0x8001 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Witness_Variables *vars = pSS->m_pScriptVariables;
    WitnessState6Frame *frame = (WitnessState6Frame *)pFrame;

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
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->phoneStandPoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        SF.SendScriptCommand(vars->routePartner, MSG_m05_stopfollowdownstairs, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendScriptCommand(vars->phoneObject, MSG_m05_phonestopringing, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        if (ScriptImports.Item__Getowner(vars->phoneHandset) != pSS->m_rThis) {
            volatile ScriptAnimationSegmentFrame *seg =
                (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            seg->clip = vars->phoneAnim;
            seg->mode = AnimModePhone;
            seg->from = 0.0f;
            seg->to = 17.0f;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
answer_phone:
        {
            volatile ScriptAnimationSegmentFrame *seg =
                (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            seg->clip = vars->phoneAnim;
            seg->mode = AnimModePhone;
            seg->from = 17.0f;
            seg->to = 90.0f;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 5: {
        volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->phoneHandset;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6:
        frame->itemFlags.b1 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
        goto answer_phone;
    case 7: {
        volatile ScriptAnimationSegmentFrame *seg;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, vars->line1Speech);
        ScriptImports.Audio__Playsound3D(
            ScriptImports.Zhm3Actor__Getlocalesoundresource(pSS->m_rThis, vars->line1Voice),
            vars->phoneAudioSource);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->phoneAnim;
        seg->mode = AnimModePhone;
        seg->from = 91.0f;
        seg->to = 185.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile ScriptAnimationSegmentFrame *seg;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, vars->line2Speech);
        ScriptImports.Audio__Playsound3D(
            ScriptImports.Zhm3Actor__Getlocalesoundresource(pSS->m_rThis, vars->line2Voice),
            vars->phoneAudioSource);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->phoneAnim;
        seg->mode = AnimModePhone;
        seg->from = 120.0f;
        seg->to = 185.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile ScriptAnimationSegmentFrame *seg;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, vars->line3Speech);
        ScriptImports.Audio__Playsound3D(
            ScriptImports.Zhm3Actor__Getlocalesoundresource(pSS->m_rThis, vars->line3Voice),
            vars->phoneAudioSource);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->phoneAnim;
        seg->mode = AnimModePhone;
        seg->from = 120.0f;
        seg->to = 185.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile ScriptAnimationSegmentFrame *seg;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, vars->line4Speech);
        ScriptImports.Audio__Playsound3D(
            ScriptImports.Zhm3Actor__Getlocalesoundresource(pSS->m_rThis, vars->line4Voice),
            vars->phoneAudioSource);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->phoneAnim;
        seg->mode = AnimModePhone;
        seg->from = 120.0f;
        seg->to = 185.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->phoneAnim;
        seg->mode = AnimModePhone;
        seg->from = 185.0f;
        seg->to = 235.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 12: {
        volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->phoneHandset;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 13: {
        volatile ScriptAnimationSegmentFrame *seg;
        frame->itemFlags.b0 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Zgeom__Copyobjectposdir(vars->phoneHandset, vars->phoneRestSpot);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->phoneAnim;
        seg->mode = AnimModePhone;
        seg->from = 235.0f;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 14:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witness_SitOnCouchState;
        __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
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

f32 M05_M05_Witness_ResumeIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    M05_M05_Witness_Variables *pScriptVariables;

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
        nextState = pScriptVariables->idleState;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

f32 M05_M05_Witness_SitOnCouchState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witness_GoUpstairsState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M05_M05_Witness_SitOnCouchState_run_Children;

f32 M05_M05_Witness_SitOnCouchState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 satDown : 1;
        u8 : 7;
        u8 padding[3];
        s32 lineHandles[2];
        f32 lineChoice;
        s32 approachResult;
    } WitnessSitFrame;
    typedef char check_witness_sit_frame[(sizeof(void *) != 4 || sizeof(WitnessSitFrame) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } WalkArguments;
    typedef char check_walk_arguments[(sizeof(void *) != 4 || sizeof(WalkArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        u8 staySeated : 1;
        u8 : 7;
        u8 padding[2];
        s32 bodyPosition;
        s32 durationSeconds;
    } BodyPositionArguments;
    typedef char check_body_position_arguments[(sizeof(void *) != 4 ||
                                                   sizeof(BodyPositionArguments) == 0x20)
            ? 1
            : -1];
    enum { ChildFrameSize = sizeof(M05_M05_Witness_SitOnCouchState_run_Children),
        StandingBodyPosition = 0 };
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    volatile WitnessSitFrame *vframe = (volatile WitnessSitFrame *)pFrame;
    WitnessSitFrame *frame = (WitnessSitFrame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->lineChoice = 2.0f * ScriptImports.Engine__Random();
        if (vframe->lineChoice < 1.0f) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M05/Oneliners/WitnessSitInCouch/M05_WSIC_03Witness";
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M05/Oneliners/WitnessSitInCouch/M05_WSIC_08Witness";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 2:
        vframe->lineHandles[0] = ((SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
walkToCouch:
        {
            volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
            args->target = pScriptVariables->couch;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        vframe->lineHandles[1] = ((SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        goto walkToCouch;
    case 4:
        frame->approachResult = ((WalkArguments *)pFrame->m_pNextVariables)->result;
        {
            volatile BodyPositionArguments *args = (volatile BodyPositionArguments *)pFrame->m_pNextVariables;
            args->durationSeconds = 0;
            args->bodyPosition = StandingBodyPosition;
            args->staySeated = 0;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    case 5:
        vframe->satDown = ((BodyPositionArguments *)pFrame->m_pNextVariables)->succeeded;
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

f32 M05_M05_Witness_ShufflePapersAtDeskState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witness_FollowExternalPathState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witness_ShufflePapersAtDeskState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 padding[3];
        f32 lineChoice;
    } WitnessOfficeFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF waypoint;
    } TurnArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimationArguments;
    enum { TurnToWaypointSlot = 50,
        LoopAnimation = 1 };
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    LocalVarEntry *pFrame;
    M05_M05_Witness_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    volatile WitnessOfficeFrame *vframe = (volatile WitnessOfficeFrame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee;
        u16 turnSize = SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot)->m_lInputSize;
        if (frameSize < turnSize) {
            frameSize = turnSize;
        }
        pCallee = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        LocalVarEntry *pCallee = pFrame->m_pNextVariables;
        {
            volatile TurnArguments *vargs = (volatile TurnArguments *)pCallee;
            vargs->waypoint = pScriptVariables->desk;
            vargs->quickTurn = 0;
        }
        ((TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot));
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *pCallee = pFrame->m_pNextVariables;
        vframe->turned = ((TurnArguments *)pCallee)->turned;
        {
            volatile PlayAnimationArguments *vargs = (volatile PlayAnimationArguments *)pCallee;
            vargs->clip = pScriptVariables->shufflePapers;
            vargs->mode = LoopAnimation;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((WitnessOfficeFrame *)pFrame)->lineChoice = ScriptImports.Engine__Random() * 3.0f;
        if (vframe->lineChoice < 2.0f) {
            if (vframe->lineChoice < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/WitnessOfficeShufflingPapers/M05_WOSP_01Witness");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/WitnessOfficeShufflingPapers/M05_WOSP_02Witness");
            }
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/WitnessOfficeShufflingPapers/M05_WOSP_03Witness");
        }
        {
            volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->shufflePapers;
            args->mode = LoopAnimation;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witness_FollowExternalPathState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}
