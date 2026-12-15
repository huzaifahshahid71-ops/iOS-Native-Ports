#include "openblood/decompiled.h"
#include "Alllevels/Armed.h"
#include "payloads.h"
#include "module-support.h"

#define M12_M12_ALBINOASSASSIN_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        s32 flags2; \
        struct { \
            u8 weaponDrawn2 : 1; \
            u8 lowCover : 1; \
            u8 wasDamaged : 1; \
            u8 showdownDialogStarted : 1; \
            u8 areaTriggersEnabled : 1; \
            u8 : 3; \
            s8 impactCount; \
            s8 lastEscapePoint; \
            s8 routeWaypoint; \
        }; \
    }; \
    f32 time2; \
    f32 importedFloat2A8; \
    REF levelControlRef; \
    REF alternateTrigger; \
    REF alternateWaypoint; \
    REF primaryWaypoint; \
    s32 firstWatchedArea; \
    s32 secondWatchedArea; \
    REF alternatePositionWaypoint; \
    REF importedRef2C8; \
    REF greetingTarget; \
    s32 thirdWatchedArea; \
    REF showdownPoint; \
    REF pos; \
    s32 patrolWaypoints; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    greetingNextState; \
    REF carriedItem; \
    REF primaryTrigger; \
    REF target3; \
    REF listedItems; \
    REF escapePoints; \
    REF escapeRoute; \
    REF currentRoute; \
    const STATECONTROLLER *stateAfterRoute; \
    REF listedObjects; \
    anim uBGreeting05Anim; \
    anim drawAnim;

typedef struct {
    M12_M12_ALBINOASSASSIN_VARIABLES
} M12_M12_Albinoassassin_Variables;
typedef char check_m12_m12_albinoassassin_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_Variables) == 0x30c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 result;
    s8 point;
    s8 bestPoint;
    u8 unknown22[2];
    f32 ownDistance;
    f32 sideDistance;
    f32 alignment;
    f32 score;
    f32 bestDistance;
    f32 hitmanDistance;
    f32 bestScore;
    REF candidate;
    REF hitman;
    REF points;
    u8 unknown4C[4];
    f32 y;
    u8 unknown54[16];
    v3 destination;
    u8 unknown70[36];
} M12_M12_Albinoassassin_ChooseEscapePoint_Frame;
typedef char check_m12_m12_albinoassassin_chooseescapepoint_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_ChooseEscapePoint_Frame) == 0x94) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[3];
    f32 distancetoobject;
    f32 distancebetweenobjects;
    u32 ref;
} M12_M12_Albinoassassin_DetonateNearbyBombs_Frame;
typedef char check_m12_m12_albinoassassin_detonatenearbybombs_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_DetonateNearbyBombs_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 waitSeconds;
    v3 destination;
    union {
        u32 optionFlags;
        struct {
            u8 flag24_0 : 1;
            u8 flag24_1 : 1;
            u8 : 1;
            u8 flag24_3 : 1;
            u8 flag24_4 : 1;
            u8 flag24_5 : 1;
            u8 flag24_6 : 1;
            u8 : 1;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distToHitman;
    f32 firstSeenTime;
    s32 moveResult;
} M12_M12_Albinoassassin_FightFromCover_Frame;
typedef char check_m12_m12_albinoassassin_fightfromcover_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_FightFromCover_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_GETAIMDELAY_ARGUMENTS
} M12_M12_Albinoassassin_GetAimDelay_Frame;
typedef char check_m12_m12_albinoassassin_getaimdelay_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_GetAimDelay_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 dist;
    REF origin;
    u8 unknown1C[24];
    f32 x;
    u8 unknown38[4];
    f32 z;
    REF target;
} M12_M12_Albinoassassin_PickSpreadTargetPosition_Frame;
typedef char check_m12_m12_albinoassassin_pickspreadtargetposition_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_PickSpreadTargetPosition_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 attachResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 attachResultPad;
    u8 unknown16;
    u8 unknown17;
} M12_M12_Albinoassassin_root_enter_Frame;
typedef char check_m12_m12_albinoassassin_root_enter_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M12_M12_Albinoassassin_RunToPositionState_run_Frame;
typedef char check_m12_m12_albinoassassin_runtopositionstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_RunToPositionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M12_M12_Albinoassassin_RunToAlternatePositionState_run_Frame;
typedef char check_m12_m12_albinoassassin_runtoalternatepositionstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_RunToAlternatePositionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
    u32 showdownPointRef;
} M12_M12_Albinoassassin_ShowdownDialogState_enter_Frame;
typedef char check_m12_m12_albinoassassin_showdowndialogstate_enter_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_ShowdownDialogState_enter_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 placement;
    v3 destination;
} M12_M12_Albinoassassin_FightFromCoverState_run_Frame;
typedef char check_m12_m12_albinoassassin_fightfromcoverstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_FightFromCoverState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[3];
    s32 moveResult;
} M12_M12_Albinoassassin_AttackHitmanState_run_Frame;
typedef char check_m12_m12_albinoassassin_attackhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_AttackHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[3];
    s32 secondCallResult;
} M12_M12_Albinoassassin_PickUpItemState_run_Frame;
typedef char check_m12_m12_albinoassassin_pickupitemstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_PickUpItemState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[3];
    s32 walkResult;
} M12_M12_Albinoassassin_AimAndFireState_run_Frame;
typedef char check_m12_m12_albinoassassin_aimandfirestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_AimAndFireState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M12_M12_Albinoassassin_GreetingState_run_Frame;
typedef char check_m12_m12_albinoassassin_greetingstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_GreetingState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 waypointCount;
    u8 unknown15[3];
    REF waypoint;
    s32 walkResult;
    REF destination;
    REF route;
} M12_M12_Albinoassassin_RunAlongRouteState_run_Frame;
typedef char check_m12_m12_albinoassassin_runalongroutestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_RunAlongRouteState_run_Frame) == 0x28) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationRange_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationWithHandTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectRunning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowWaypointListOnce_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern u32 Alllevels_Perceptionconverter_savedDifficultyLevel;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M12_M12_Albinoassassin_PatrolWaypointsState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_PatrolWaypointsState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_PatrolWaypointsState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ShowdownDialogState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ShowdownDialogState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ShowdownDialogState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_ShowdownDialogState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ChooseEscapePoint_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_GetAimDelay_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_AttackHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_AttackHitmanState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_AttackHitmanState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_PickUpItemState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_PickUpItemState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_FightFromCoverState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_FightFromCoverState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_FightFromCoverState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_AimAndFireState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_AimAndFireState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_AimAndFireState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DeactivateListedItems_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ActivateListedItems_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_GreetingState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_GreetingState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_GreetingState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_root_run_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunAlongRouteState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunAlongRouteState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunAlongRouteState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_RunAlongRouteState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DrawWeaponState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DrawWeaponState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_DrawWeaponState;
const STATECONTROLLER M12_M12_Albinoassassin_root;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DetonateNearbyBombs_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_FightFromCover_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_PickSpreadTargetPosition_fc;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunToPositionState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_RunToPositionState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunToAlternatePositionState_run_fc;
const STATECONTROLLER M12_M12_Albinoassassin_RunToAlternatePositionState;
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_fc;
f32 M12_M12_Albinoassassin_PatrolWaypointsState_enter(ScriptState *pSS);
f32 M12_M12_Albinoassassin_PatrolWaypointsState_run(ScriptState *pSS);
f32 M12_M12_Albinoassassin_ShowdownDialogState_enter(ScriptState *pSS);
f32 M12_M12_Albinoassassin_ShowdownDialogState_destroy(ScriptState *pSS);
void M12_M12_Albinoassassin_ShowdownDialogState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_ShowdownDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Albinoassassin_ShowdownDialogState_run(ScriptState *pSS);
f32 M12_M12_Albinoassassin_root_enter(ScriptState *pSS);
f32 M12_M12_Albinoassassin_ChooseEscapePoint(ScriptState *pSS);
f32 M12_M12_Albinoassassin_GetAimDelay(ScriptState *pSS);
f32 M12_M12_Albinoassassin_AttackHitmanState_destroy(ScriptState *pSS);
f32 M12_M12_Albinoassassin_AttackHitmanState_run(ScriptState *pSS);
f32 M12_M12_Albinoassassin_PickUpItemState_run(ScriptState *pSS);
f32 M12_M12_Albinoassassin_FightFromCoverState_enter(ScriptState *pSS);
void M12_M12_Albinoassassin_AttackHitmanState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_AttackHitmanState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_AttackHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_AttackHitmanState_on_hitmanisdead(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_AttackHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_AttackHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Albinoassassin_FightFromCoverState_run(ScriptState *pSS);
f32 M12_M12_Albinoassassin_AimAndFireState_destroy(ScriptState *pSS);
f32 M12_M12_Albinoassassin_AimAndFireState_run(ScriptState *pSS);
void M12_M12_Albinoassassin_Imports(ScriptState *pSS);
f32 M12_M12_Albinoassassin_DeactivateListedItems(ScriptState *pSS);
void M12_M12_Albinoassassin_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_on_firealarm(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_on_hm3explodebomb(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_on_m12_startshowdown(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Albinoassassin_ActivateListedItems(ScriptState *pSS);
f32 M12_M12_Albinoassassin_GreetingState_enter(ScriptState *pSS);
f32 M12_M12_Albinoassassin_GreetingState_run(ScriptState *pSS);
void M12_M12_Albinoassassin_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Albinoassassin_root_run(ScriptState *pSS);
f32 M12_M12_Albinoassassin_RunAlongRouteState_enter(ScriptState *pSS);
f32 M12_M12_Albinoassassin_RunAlongRouteState_destroy(ScriptState *pSS);
void M12_M12_Albinoassassin_RunAlongRouteState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_RunAlongRouteState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Albinoassassin_RunAlongRouteState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Albinoassassin_RunAlongRouteState_run(ScriptState *pSS);
f32 M12_M12_Albinoassassin_DrawWeaponState_enter(ScriptState *pSS);
f32 M12_M12_Albinoassassin_DrawWeaponState_run(ScriptState *pSS);
void M12_M12_Albinoassassin_StaticImports(ScriptState *pSS);
void M12_M12_Albinoassassin_Initialize(void);
f32 M12_M12_Albinoassassin_DetonateNearbyBombs(ScriptState *pSS);
f32 M12_M12_Albinoassassin_FightFromCover(ScriptState *pSS);
void M12_M12_Albinoassassin_UnpackResources(ScriptState *pSS);
void M12_M12_Albinoassassin_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Albinoassassin_PickSpreadTargetPosition(ScriptState *pSS);
f32 M12_M12_Albinoassassin_RunToPositionState_run(ScriptState *pSS);
f32 M12_M12_Albinoassassin_RunToAlternatePositionState_run(ScriptState *pSS);
f32 M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Albinoassassin_functions[] = {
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
    &M12_M12_Albinoassassin_GetAimDelay_fc,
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
    &M12_M12_Albinoassassin_ActivateListedItems_fc,
    &M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_fc,
    &M12_M12_Albinoassassin_PickSpreadTargetPosition_fc,
};
static const STATECONTROLLER *const M12_M12_Albinoassassin_virtual_states[] = {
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
    &M12_M12_Albinoassassin_RunToPositionState,
    &M12_M12_Albinoassassin_GreetingState,
    &M12_M12_Albinoassassin_FightFromCoverState,
    &M12_M12_Albinoassassin_DrawWeaponState,
};
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_PatrolWaypointsState_enter_fc = { M12_M12_Albinoassassin_PatrolWaypointsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_PatrolWaypointsState_run_fc = { M12_M12_Albinoassassin_PatrolWaypointsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ShowdownDialogState_enter_fc = { M12_M12_Albinoassassin_ShowdownDialogState_enter, sizeof(M12_M12_Albinoassassin_ShowdownDialogState_enter_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_ShowdownDialogState_enter_Frame, direction), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ShowdownDialogState_destroy_fc = { M12_M12_Albinoassassin_ShowdownDialogState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ShowdownDialogState_run_fc = { M12_M12_Albinoassassin_ShowdownDialogState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_root_enter_fc = { M12_M12_Albinoassassin_root_enter, sizeof(M12_M12_Albinoassassin_root_enter_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ChooseEscapePoint_fc = { M12_M12_Albinoassassin_ChooseEscapePoint, sizeof(M12_M12_Albinoassassin_ChooseEscapePoint_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_ChooseEscapePoint_Frame, point), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_GetAimDelay_fc = { M12_M12_Albinoassassin_GetAimDelay, sizeof(M12_M12_Albinoassassin_GetAimDelay_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_AttackHitmanState_destroy_fc = { M12_M12_Albinoassassin_AttackHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_AttackHitmanState_run_fc = { M12_M12_Albinoassassin_AttackHitmanState_run, sizeof(M12_M12_Albinoassassin_AttackHitmanState_run_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_AttackHitmanState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_PickUpItemState_run_fc = { M12_M12_Albinoassassin_PickUpItemState_run, sizeof(M12_M12_Albinoassassin_PickUpItemState_run_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_PickUpItemState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_FightFromCoverState_enter_fc = { M12_M12_Albinoassassin_FightFromCoverState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_FightFromCoverState_run_fc = { M12_M12_Albinoassassin_FightFromCoverState_run, sizeof(M12_M12_Albinoassassin_FightFromCoverState_run_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_FightFromCoverState_run_Frame, placement), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_AimAndFireState_destroy_fc = { M12_M12_Albinoassassin_AimAndFireState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_AimAndFireState_run_fc = { M12_M12_Albinoassassin_AimAndFireState_run, sizeof(M12_M12_Albinoassassin_AimAndFireState_run_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_AimAndFireState_run_Frame, resultFlags), 0 };
typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[3];
    u32 ref;
    u32 list;
} M12_M12_Albinoassassin_ActivateListedItems_Frame;
typedef char check_m12_m12_albinoassassin_activatelisteditems_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_ActivateListedItems_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[3];
    u32 list;
} M12_M12_Albinoassassin_DeactivateListedItems_Frame;
typedef char check_m12_m12_albinoassassin_deactivatelisteditems_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_DeactivateListedItems_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 aimed;
    u8 unknown15[3];
    u8 callResult;
    u8 unknown19[3];
    f32 distancetoobject;
} M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame;
typedef char check_m12_m12_albinoassassin_drawweaponandaimathitman_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame) == 0x20) ? 1 : -1];

const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DeactivateListedItems_fc = { M12_M12_Albinoassassin_DeactivateListedItems, sizeof(M12_M12_Albinoassassin_DeactivateListedItems_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_DeactivateListedItems_Frame, nr), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_ActivateListedItems_fc = { M12_M12_Albinoassassin_ActivateListedItems, sizeof(M12_M12_Albinoassassin_ActivateListedItems_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_ActivateListedItems_Frame, nr), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_GreetingState_enter_fc = { M12_M12_Albinoassassin_GreetingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_GreetingState_run_fc = { M12_M12_Albinoassassin_GreetingState_run, sizeof(M12_M12_Albinoassassin_GreetingState_run_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_GreetingState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_root_run_fc = { M12_M12_Albinoassassin_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunAlongRouteState_enter_fc = { M12_M12_Albinoassassin_RunAlongRouteState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunAlongRouteState_destroy_fc = { M12_M12_Albinoassassin_RunAlongRouteState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunAlongRouteState_run_fc = { M12_M12_Albinoassassin_RunAlongRouteState_run, sizeof(M12_M12_Albinoassassin_RunAlongRouteState_run_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_RunAlongRouteState_run_Frame, waypointCount), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DrawWeaponState_enter_fc = { M12_M12_Albinoassassin_DrawWeaponState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DrawWeaponState_run_fc = { M12_M12_Albinoassassin_DrawWeaponState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DetonateNearbyBombs_fc = { M12_M12_Albinoassassin_DetonateNearbyBombs, sizeof(M12_M12_Albinoassassin_DetonateNearbyBombs_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_DetonateNearbyBombs_Frame, nr), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_FightFromCover_fc = { M12_M12_Albinoassassin_FightFromCover, sizeof(M12_M12_Albinoassassin_FightFromCover_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_FightFromCover_Frame, optionFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_PickSpreadTargetPosition_fc = { M12_M12_Albinoassassin_PickSpreadTargetPosition, sizeof(M12_M12_Albinoassassin_PickSpreadTargetPosition_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_PickSpreadTargetPosition_Frame, origin), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunToPositionState_run_fc = { M12_M12_Albinoassassin_RunToPositionState_run, sizeof(M12_M12_Albinoassassin_RunToPositionState_run_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_RunToPositionState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_RunToAlternatePositionState_run_fc = { M12_M12_Albinoassassin_RunToAlternatePositionState_run, sizeof(M12_M12_Albinoassassin_RunToAlternatePositionState_run_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_RunToAlternatePositionState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_fc = { M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman, sizeof(M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame), SC_LOCALS_SIZE(M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame, callResult), 0 };
static unsigned short M12_M12_Albinoassassin_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, stateAfterRoute), SC_MEMBER_END(M12_M12_Albinoassassin_Variables, stateAfterRoute), FIXUP_END };
const STATECONTROLLER M12_M12_Albinoassassin_root = { &M12_M12_Albinoassassin_root_run_fc, &M12_M12_Albinoassassin_root_enter_fc, 0, 0, M12_M12_Albinoassassin_functions, 1, 6, &Alllevels_Armed_root, M12_M12_Albinoassassin_root_strings };
const STATECONTROLLER M12_M12_Albinoassassin_PatrolWaypointsState = { &M12_M12_Albinoassassin_PatrolWaypointsState_run_fc, &M12_M12_Albinoassassin_PatrolWaypointsState_enter_fc, 0, 0, M12_M12_Albinoassassin_functions, 2, 6, &M12_M12_Albinoassassin_root, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_ShowdownDialogState = { &M12_M12_Albinoassassin_ShowdownDialogState_run_fc, &M12_M12_Albinoassassin_ShowdownDialogState_enter_fc, &M12_M12_Albinoassassin_ShowdownDialogState_destroy_fc, M12_M12_Albinoassassin_ShowdownDialogState_messages, M12_M12_Albinoassassin_functions, 2, 6, &M12_M12_Albinoassassin_root, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_AttackHitmanState = { &M12_M12_Albinoassassin_AttackHitmanState_run_fc, 0, &M12_M12_Albinoassassin_AttackHitmanState_destroy_fc, M12_M12_Albinoassassin_AttackHitmanState_messages, M12_M12_Albinoassassin_functions, 3, 6, &M12_M12_Albinoassassin_FightFromCoverState, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_PickUpItemState = { &M12_M12_Albinoassassin_PickUpItemState_run_fc, 0, 0, M12_M12_Albinoassassin_AttackHitmanState_messages, M12_M12_Albinoassassin_functions, 3, 6, &M12_M12_Albinoassassin_FightFromCoverState, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_FightFromCoverState = { &M12_M12_Albinoassassin_FightFromCoverState_run_fc, &M12_M12_Albinoassassin_FightFromCoverState_enter_fc, 0, M12_M12_Albinoassassin_AttackHitmanState_messages, M12_M12_Albinoassassin_functions, 2, 6, &M12_M12_Albinoassassin_root, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_AimAndFireState = { &M12_M12_Albinoassassin_AimAndFireState_run_fc, 0, &M12_M12_Albinoassassin_AimAndFireState_destroy_fc, M12_M12_Albinoassassin_AttackHitmanState_messages, M12_M12_Albinoassassin_functions, 3, 6, &M12_M12_Albinoassassin_FightFromCoverState, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_GreetingState = { &M12_M12_Albinoassassin_GreetingState_run_fc, &M12_M12_Albinoassassin_GreetingState_enter_fc, 0, 0, M12_M12_Albinoassassin_functions, 2, 6, &M12_M12_Albinoassassin_root, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_RunAlongRouteState = { &M12_M12_Albinoassassin_RunAlongRouteState_run_fc, &M12_M12_Albinoassassin_RunAlongRouteState_enter_fc, &M12_M12_Albinoassassin_RunAlongRouteState_destroy_fc, M12_M12_Albinoassassin_RunAlongRouteState_messages, M12_M12_Albinoassassin_functions, 2, 6, &M12_M12_Albinoassassin_root, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_DrawWeaponState = { &M12_M12_Albinoassassin_DrawWeaponState_run_fc, &M12_M12_Albinoassassin_DrawWeaponState_enter_fc, 0, 0, M12_M12_Albinoassassin_functions, 2, 6, &M12_M12_Albinoassassin_root, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_RunToPositionState = { &M12_M12_Albinoassassin_RunToPositionState_run_fc, 0, 0, 0, M12_M12_Albinoassassin_functions, 2, 6, &M12_M12_Albinoassassin_root, 0 };
const STATECONTROLLER M12_M12_Albinoassassin_RunToAlternatePositionState = { &M12_M12_Albinoassassin_RunToAlternatePositionState_run_fc, 0, 0, 0, M12_M12_Albinoassassin_functions, 2, 6, &M12_M12_Albinoassassin_root, 0 };
static const SCRIPTIMPORT M12_M12_Albinoassassin_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_FLOAT, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Albinoassassin_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    REF destination;
    REF remoteBomb;
    u8 unknown8[52];
} M12_M12_Albinoassassin_AttackHitmanState_Variables;
typedef char check_m12_m12_albinoassassin_attackhitmanstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_AttackHitmanState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[4];
    const STATECONTROLLER *item;
    u8 unknown8[52];
} M12_M12_Albinoassassin_PickUpItemState_Variables;
typedef char check_m12_m12_albinoassassin_pickupitemstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_PickUpItemState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 destination;
    s32 remoteBomb;
    u8 unknown8[52];
} M12_M12_Albinoassassin_FightFromCoverState_Variables;
typedef char check_m12_m12_albinoassassin_fightfromcoverstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_FightFromCoverState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    REF destination;
    u8 unknown4[56];
} M12_M12_Albinoassassin_AimAndFireState_Variables;
typedef char check_m12_m12_albinoassassin_aimandfirestate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Albinoassassin_AimAndFireState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M12_M12_Albinoassassin_AttackHitmanState_Variables attackHitmanState;
    M12_M12_Albinoassassin_PickUpItemState_Variables pickUpItemState;
    M12_M12_Albinoassassin_FightFromCoverState_Variables fightFromCoverState;
    M12_M12_Albinoassassin_AimAndFireState_Variables aimAndFireState;
    Alllevels_Armed_StateVariables inherited;
} M12_M12_Albinoassassin_StateVariables;

const SCRIPTCREATOR __ob_script_M12_M12_Albinoassassin = {
    "M12_M12_Albinoassassin",
    sizeof(M12_M12_Albinoassassin_Variables),
    sizeof(M12_M12_Albinoassassin_StateVariables),
    &M12_M12_Albinoassassin_root,
    &__ob_script_Alllevels_Armed,
    M12_M12_Albinoassassin_virtual_states,
    M12_M12_Albinoassassin_ProcessMessage,
    M12_M12_Albinoassassin_Initialize,
    M12_M12_Albinoassassin_statics,
    M12_M12_Albinoassassin_Imports,
    M12_M12_Albinoassassin_StaticImports,
    M12_M12_Albinoassassin_UnpackResources,
    M12_M12_Albinoassassin_UnpackStaticResources,
    M12_M12_Albinoassassin_properties
};



f32 M12_M12_Albinoassassin_PatrolWaypointsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SetPriority(pSS, 5);
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->areaTriggersEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Albinoassassin_PatrolWaypointsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        {
            volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *args = (volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
            args->waypoints = pScriptVariables->patrolWaypoints;
            args->nextState = &M12_M12_Albinoassassin_PatrolWaypointsState;
        }
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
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

f32 M12_M12_Albinoassassin_ShowdownDialogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_ShowdownDialogState_enter_Frame *frame;
    const volatile M12_M12_Albinoassassin_ShowdownDialogState_enter_Frame *vframe;
    v3 *position;
    v3 *direction;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_ShowdownDialogState_enter_Frame *)pFrame;
    vframe = (const volatile M12_M12_Albinoassassin_ShowdownDialogState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    position = &frame->position;
    direction = &frame->direction;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        ScriptImports.Silevelcontrol__Copyhmtoref(pScriptVariables->pos);
        ScriptImports.M12Levelcontrol__Disablehitmancontrols(1);
        frame->showdownPointRef = pScriptVariables->showdownPoint;
        ScriptImports.Zgeom__Getposdir(vframe->showdownPointRef, position, direction);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, position, direction);
        ScriptImports.Pathfinder__Teleportboid(pSS->m_rThis, position);
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Albinoassassin_ShowdownDialogState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.M12Levelcontrol__Disablehitmancontrols(0);
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Albinoassassin_ShowdownDialogState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M12_M12_Albinoassassin_ShowdownDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M12_M12_Albinoassassin_ShowdownDialogState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayIdleAnimationRange_Frame Alllevels_Basefunc_PlayIdleAnimationRange;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Albinoassassin_ShowdownDialogState_run_Children;

f32 M12_M12_Albinoassassin_ShowdownDialogState_run(ScriptState *pSS) {
    struct AlbinoVars {
        u8 pad_000[0x2A0];
        ScriptFlagWord assassinFlags;
        u8 pad_2A4[8];
        REF levelControlRef;
        u8 pad_2B0[0x5A];
        anim drawAnim;
    };
    struct AimArgs {
        LocalVarEntry header;
        f32 aimTime;
        REF target;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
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
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct AlbinoVars) == 0x30C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Albinoassassin_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Albinoassassin_ShowdownDialogState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_ShowdownDialogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Human_AimWeaponAtObject_Frame *aim = (volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
        aim->target = 0;
        aim->duration = 0.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((volatile struct LookAtArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Dialog__Setdialogskipable(0);
        ScriptImports.Dialog__Startdialog(Alllevels_Perceptionconverter_savedHitman, pSS->m_rThis, "/M12/Dialogue/HighNoon/M12_HN_", "HM", "AssAlbino");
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
        }
    case 8: {
        volatile struct AnimSegArgs *animArgs;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        vars->showdownDialogStarted = 1;
        animArgs = (volatile struct AnimSegArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)animArgs;
            vargs->clip = vars->drawAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 0.0f;
            vargs->to = 10.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile struct AnimSegArgs *animArgs;
        SF.SendScriptCommand(vars->levelControlRef, MSG_activate, NULL, pSS->m_rThis);
        animArgs = (volatile struct AnimSegArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)animArgs;
            vargs->clip = vars->drawAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 10.0f;
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
        return SC_CONTINUE;
    }
    case 10:
        ((volatile struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 11:
        ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Albinoassassin_DrawWeaponState;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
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

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    M12_M12_Albinoassassin_DeactivateListedItems_Frame M12_M12_Albinoassassin_DeactivateListedItems;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Albinoassassin_root_enter_Children;

f32 M12_M12_Albinoassassin_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_root_enter_Frame *frame;
    LocalVarEntry *child;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->uBGreeting05Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/UB_Greeting_05");
        pScriptVariables->drawAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Use_Bomb");
        pScriptVariables->time2 = 0.0f;
        pScriptVariables->stateAfterRoute = 0;
        pScriptVariables->showdownDialogStarted = 0;
        pScriptVariables->areaTriggersEnabled = 1;
        pScriptVariables->weaponDrawn2 = 0;
        pScriptVariables->lowCover = 0;
        pScriptVariables->impactCount = 0;
        pScriptVariables->lastEscapePoint = -1;
        pScriptVariables->wasDamaged = 0;
        pScriptVariables->routeWaypoint = 0;
        ScriptImports.Zhm3Actor__Initializehitpoints(pSS->m_rThis, (s32)(ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis) * 4.0f));
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 2.0f * Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, 270.0f, 2.0f * Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, 270.0f);
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->carriedItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->attachResult = (frame->attachResult & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        __ob_rt_call(pSS, pFrame, 4, &M12_M12_Albinoassassin_DeactivateListedItems_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Albinoassassin_PatrolWaypointsState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Albinoassassin_ChooseEscapePoint(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, flags2)];
        u8 : 1;
        u8 lowCover : 1;
        u8 : 6;
        s8 impactCount;
        s8 lastEscapePoint;
        u8 beforeEscapePoints[SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, escapePoints) - (SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, flags2) + 0x3)];
        REF escapePoints;
    } AlbinoEscapeVariables;
    typedef char check_escape_variables[(sizeof(void *) != 4 ||
                                            sizeof(AlbinoEscapeVariables) == 0x2F8)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        v3 result;
        s8 point;
        s8 bestPoint;
        u8 pad22[2];
        f32 ownDistance;
        f32 sideDistance;
        f32 alignment;
        f32 score;
        f32 bestDistance;
        f32 hitmanDistance;
        f32 bestScore;
        REF candidate;
        REF hitman;
        REF points;
        v3 size;
        v3 bestDirection;
        v3 destination;
        v3 direction;
        v3 awayFromHitman;
        v3 hitmanPosition;
    } AlbinoEscapeFrame;
    typedef char check_escape_frame[(sizeof(void *) != 4 ||
                                        sizeof(AlbinoEscapeFrame) == 0x94)
            ? 1
            : -1];
    enum { NoEscapePoint = -1 };
    v3 position;
    LocalVarEntry *pFrame;
    AlbinoEscapeFrame *frame;
    volatile M12_M12_Albinoassassin_ChooseEscapePoint_Frame *escape;
    AlbinoEscapeVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (AlbinoEscapeFrame *)pFrame;
    escape = (volatile M12_M12_Albinoassassin_ChooseEscapePoint_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        escape->hitman = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposition(&frame->hitmanPosition, escape->hitman);
        ScriptImports.Zgeom__Getposition(&position, pSS->m_rThis);
        ScriptImports.Math__Vsub(&frame->awayFromHitman, &position, &frame->hitmanPosition);
        ScriptImports.Math__Vnorm(&frame->awayFromHitman);
        escape->bestPoint = NoEscapePoint;
        escape->bestScore = -1000000.0f;
        escape->bestDistance = 0.0f;
        escape->points = variables->escapePoints;
        escape->point = 0;
        for (;;) {
        case 2:
        case 4:
            if (escape->point >= ScriptImports.Zlist__Getcount(escape->points)) {
                break;
            }
            if (escape->point != variables->lastEscapePoint) {
                escape->candidate = ScriptImports.Zlist__Getref(escape->points, escape->point);
                ScriptImports.Zgeom__Getposition(&position, escape->candidate);
                ScriptImports.Math__Vsub(&frame->direction, &position, &frame->hitmanPosition);
                ScriptImports.Math__Vnorm(&frame->direction);
                escape->hitmanDistance = ScriptImports.Scene__Getdistancebetweenobjects(Alllevels_Perceptionconverter_savedHitman, ScriptImports.Zlist__Getref(escape->points, escape->point));
                escape->ownDistance = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, ScriptImports.Zlist__Getref(escape->points, escape->point));
                escape->alignment = ScriptImports.Math__Vdot(&frame->direction, &frame->awayFromHitman);
                escape->alignment = escape->alignment >= 0.0f ? escape->alignment : -escape->alignment;
                escape->sideDistance = escape->hitmanDistance * (1.0f - escape->alignment);
                escape->score = escape->hitmanDistance - escape->ownDistance + escape->sideDistance;
                if (escape->score > escape->bestScore) {
                    escape->bestPoint = escape->point;
                    escape->bestScore = escape->score;
                    escape->bestDistance = escape->hitmanDistance;
                    ScriptImports.Math__Vcpy(&frame->bestDirection, &frame->direction);
                    ScriptImports.Zgeom__Getsize(&frame->size, escape->candidate);
                    variables->lowCover = escape->y < 50.0f;
                }
            }
        case 3:
            escape->point++;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        variables->lastEscapePoint = escape->bestPoint;
        ScriptImports.Math__Vaddscalar(&frame->destination, &frame->hitmanPosition, &frame->bestDirection, escape->bestDistance + 100.0f);
        frame->result = escape->destination;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Albinoassassin_GetAimDelay(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_GetAimDelay_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_GetAimDelay_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->precision = 0.6f;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M12_M12_Albinoassassin_AttackHitmanState_destroy_Children;

f32 M12_M12_Albinoassassin_AttackHitmanState_destroy(ScriptState *pSS) {
    Alllevels_Human_AimWeaponAtObject_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_AttackHitmanState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_AttackHitmanState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
        next->duration = 0;
        next->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M12_M12_Albinoassassin_AttackHitmanState_run_Children;

f32 M12_M12_Albinoassassin_AttackHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_AttackHitmanState_run_Frame *frame;
    volatile M12_M12_Albinoassassin_AttackHitmanState_run_Frame *vframe;
    LocalVarEntry *child;
    f32 timeoutSeconds;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_AttackHitmanState_run_Frame *)pFrame;
    vframe = (volatile M12_M12_Albinoassassin_AttackHitmanState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_AttackHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_AttackHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(volatile sptr *)&((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = (sptr)(Alllevels_Perceptionconverter_savedHitman);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile sptr *)&((Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = 0;
        *(volatile s32 *)&((Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 3:
        *(volatile s32 *)&((Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        *(volatile f32 *)&((Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->stopDistance = -150.0f;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        *(volatile f32 *)&((Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->angleTol = 20.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    case 4:
        frame->moveResult = ((Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->result;
        *(volatile sptr *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (sptr)(Alllevels_Perceptionconverter_savedHitman);
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        *(volatile f32 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        frame->callResult = (vframe->callResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        *(volatile sptr *)&((Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = (sptr)(Alllevels_Perceptionconverter_savedHitman);
        *(volatile s32 *)&((Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 0.5f;
    case 7:
        *(volatile u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = (u16)Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 8:
    case 9:
    case 10:
    case 12:
        timeoutSeconds = 0.0f;
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        ScriptImports.Zhm3Actor__M12_Albinofireweapon(pSS->m_rThis, 1, 0.01f, 1);
        pFrame->m_lFunctionIndex = 12;
        timeoutSeconds = (ScriptImports.Engine__Random() * 0.3f) + 0.3f;
        return timeoutSeconds;
    case 13:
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

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Albinoassassin_PickUpItemState_run_Children;

f32 M12_M12_Albinoassassin_PickUpItemState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_PickUpItemState_run_Frame *frame;
    volatile M12_M12_Albinoassassin_PickUpItemState_run_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Albinoassassin_PickUpItemState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_PickUpItemState_run_Frame *)pFrame;
    vframe = (volatile M12_M12_Albinoassassin_PickUpItemState_run_Frame *)pFrame;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_PickUpItemState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_PickUpItemState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pStateVariables->item;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->secondCallResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            ((volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = ((ScriptReference)(uptr)pStateVariables->item);
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->callResult = (vframe->callResult & 0xFE) | (((Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Albinoassassin_FightFromCoverState;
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

f32 M12_M12_Albinoassassin_FightFromCoverState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_FightFromCoverState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->destination = 0;
        pStateVariables->remoteBomb = 0;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Albinoassassin_AttackHitmanState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Albinoassassin_Variables *pScriptVariables;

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

void M12_M12_Albinoassassin_AttackHitmanState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const M12_M12_Albinoassassin_Variables *variables = pSS->m_pScriptVariables;
    M12_M12_Albinoassassin_AttackHitmanState_Variables *state = pSS->m_pStateVariables;
    const REF *enteredVolume = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    REF volume = *enteredVolume;
    if (volume == variables->primaryTrigger) {
        ((ScriptStateTransitionFrame *)frame)->target = &M12_M12_Albinoassassin_AimAndFireState;
        state->destination = variables->primaryWaypoint;
        __ob_rt_call_state(pSS, frame, 6, &__ob_rt_change_state);
    } else if (volume == variables->alternateTrigger) {
        ((ScriptStateTransitionFrame *)frame)->target = &M12_M12_Albinoassassin_AimAndFireState;
        state->destination = variables->alternateWaypoint;
        __ob_rt_call_state(pSS, frame, 7, &__ob_rt_change_state);
    } else {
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
    }
    SF.Free(frame);
}

void M12_M12_Albinoassassin_AttackHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Albinoassassin_FightFromCoverState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Albinoassassin_AttackHitmanState_on_hitmanisdead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Albinoassassin_AttackHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Albinoassassin_AttackHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef union {
        u32 flags;
        struct {
            u8 behaviorFlags;
            s8 count;
            u8 reserved[2];
        } impacts;
    } AlbinoImpactStatus;
    typedef struct {
        u8 beforeStatus[SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, flags2)];
        AlbinoImpactStatus impactStatus;
    } AlbinoImpactVariables;
    enum { ImpactAlert = 1 << 2,
        MaximumImpacts = 4 };
    AlbinoImpactVariables *variables = pSS->m_pScriptVariables;
    M12_M12_Albinoassassin_AttackHitmanState_Variables *state = pSS->m_pStateVariables;
    const ScriptPerception *perception = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type != ePerceptionType_WeaponVisible) {
        if (perception->type == ePerceptionType_Sound_Impact && perception->distance < 200.0f) {
            if (++variables->impactStatus.impacts.count >= MaximumImpacts) {
                variables->impactStatus.flags |= ImpactAlert;
                variables->impactStatus.impacts.count = 0;
            }
        }
    } else {
        state->remoteBomb = 0;
        if (ScriptImports.M12Levelcontrol__Isweaponremotebomb(perception->source)) {
            ((ScriptStateTransitionFrame *)frame)->target = &M12_M12_Albinoassassin_PickUpItemState;
            state->remoteBomb = perception->source;
            __ob_rt_call_state(pSS, frame, 5, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M12_M12_Albinoassassin_AttackHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M12_M12_Albinoassassin_AttackHitmanState_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_hitmanisdead:
        M12_M12_Albinoassassin_AttackHitmanState_on_hitmanisdead(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M12_M12_Albinoassassin_AttackHitmanState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_perception:
        M12_M12_Albinoassassin_AttackHitmanState_on_perception(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M12_M12_Albinoassassin_AttackHitmanState_on_checkinsideleave(pSS, msg, pData);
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
    M12_M12_Albinoassassin_ChooseEscapePoint_Frame M12_M12_Albinoassassin_ChooseEscapePoint;
    M12_M12_Albinoassassin_FightFromCover_Frame M12_M12_Albinoassassin_FightFromCover;
} M12_M12_Albinoassassin_FightFromCoverState_run_Children;

f32 M12_M12_Albinoassassin_FightFromCoverState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        v3 position;
    } PlacementResult;
    typedef struct {
        LocalVarEntry header;
        v3 placement;
        v3 destination;
    } WanderFrame;
    typedef char check_wander_frame[(sizeof(void *) != 4 || sizeof(WanderFrame) == 0x2C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        f32 waitSeconds;
        v3 destination;
    } ApproachArguments;
    typedef char check_approach_arguments[(sizeof(void *) != 4 || sizeof(ApproachArguments) == 0x24) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile WanderFrame *frame = (volatile WanderFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M12_M12_Albinoassassin_FightFromCoverState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_FightFromCoverState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Albinoassassin_ChooseEscapePoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->placement = ((PlacementResult *)pFrame->m_pNextVariables)->position;
        frame->destination = frame->placement;
        {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->destination = frame->destination;
            args->waitSeconds = ScriptImports.Engine__Random() * 10.0f + 5.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Albinoassassin_FightFromCover_fc);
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
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M12_M12_Albinoassassin_AimAndFireState_destroy_Children;

f32 M12_M12_Albinoassassin_AimAndFireState_destroy(ScriptState *pSS) {
    Alllevels_Human_AimWeaponAtObject_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_AimAndFireState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_AimAndFireState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
        next->duration = 0;
        next->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M12_M12_Albinoassassin_AimAndFireState_run_Children;

f32 M12_M12_Albinoassassin_AimAndFireState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        s32 walkResult;
    } AlbinoAmbushFrame;
    enum { Turned = 1,
        Fired = 2,
        ChildFrameSize = sizeof(M12_M12_Albinoassassin_AimAndFireState_run_Children) };
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WalkArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookArguments;
    typedef struct {
        LocalVarEntry header;
        f32 delay;
        uptr target;
    } AimArguments;
    typedef struct {
        LocalVarEntry header;
        u8 fired : 1;
        u8 : 7;
        u8 skipAimCheck : 1;
        u8 turnTowardTarget : 1;
        u8 : 6;
        f32 maxAimAngle;
        uptr target;
    } FireArguments;
    LocalVarEntry *pFrame;
    LocalVarEntry *next;
    AlbinoAmbushFrame *ambush;
    const M12_M12_Albinoassassin_AimAndFireState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    ambush = (AlbinoAmbushFrame *)pFrame;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile WalkArguments *)pFrame->m_pNextVariables)->waypoint = state->destination;
        ((volatile WalkArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile WalkArguments *)pFrame->m_pNextVariables)->faceWaypoint = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ambush->walkResult = ((const WalkArguments *)pFrame->m_pNextVariables)->result;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        ambush->resultFlags = (ambush->resultFlags & ~Turned) |
            (((const TurnArguments *)pFrame->m_pNextVariables)->turned & Turned);
        ((volatile LookArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile AimArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile AimArguments *)pFrame->m_pNextVariables)->delay = 0.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 5:
    case 6:
    case 7:
    case 11:
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            ((volatile FireArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile FireArguments *)pFrame->m_pNextVariables)->maxAimAngle = 0.0f;
            ((volatile FireArguments *)pFrame->m_pNextVariables)->skipAimCheck = 0;
            ((volatile FireArguments *)pFrame->m_pNextVariables)->turnTowardTarget = 1;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_AimAtTargetOrPosition_fc);
            return SC_CONTINUE;
        }
    case 10:
waitForTarget:
        pFrame->m_lFunctionIndex = 11;
        return 0.1f;
    case 9:
        ambush->resultFlags = (ambush->resultFlags & ~Fired) |
            (((const volatile FireArguments *)pFrame->m_pNextVariables)->fired * Fired);
        if (0.3f < ScriptImports.Engine__Random()) {
            SF.SendCommand(Alllevels_Perceptionconverter_savedHitman, MSG_forcedie, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        }
        goto waitForTarget;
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

void M12_M12_Albinoassassin_Imports(ScriptState *pSS) {
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->patrolWaypoints, sizeof(pScriptVariables->patrolWaypoints));
    SF.Input(&pScriptVariables->greetingNextState, sizeof(pScriptVariables->greetingNextState));
    SF.Input(&pScriptVariables->greetingTarget, sizeof(pScriptVariables->greetingTarget));
    SF.Input(&pScriptVariables->thirdWatchedArea, sizeof(pScriptVariables->thirdWatchedArea));
    SF.Input(&pScriptVariables->pos, sizeof(pScriptVariables->pos));
    SF.Input(&pScriptVariables->showdownPoint, sizeof(pScriptVariables->showdownPoint));
    SF.Input(&pScriptVariables->firstWatchedArea, sizeof(pScriptVariables->firstWatchedArea));
    SF.Input(&pScriptVariables->secondWatchedArea, sizeof(pScriptVariables->secondWatchedArea));
    SF.Input(&pScriptVariables->alternatePositionWaypoint, sizeof(pScriptVariables->alternatePositionWaypoint));
    SF.Input(&pScriptVariables->importedRef2C8, sizeof(pScriptVariables->importedRef2C8));
    SF.Input(&pScriptVariables->carriedItem, sizeof(pScriptVariables->carriedItem));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->escapePoints, sizeof(pScriptVariables->escapePoints));
    SF.Input(&pScriptVariables->escapeRoute, sizeof(pScriptVariables->escapeRoute));
    SF.Input(&pScriptVariables->importedFloat2A8, sizeof(pScriptVariables->importedFloat2A8));
    SF.Input(&pScriptVariables->listedItems, sizeof(pScriptVariables->listedItems));
    SF.Input(&pScriptVariables->listedObjects, sizeof(pScriptVariables->listedObjects));
    SF.Input(&pScriptVariables->primaryTrigger, sizeof(pScriptVariables->primaryTrigger));
    SF.Input(&pScriptVariables->primaryWaypoint, sizeof(pScriptVariables->primaryWaypoint));
    SF.Input(&pScriptVariables->alternateTrigger, sizeof(pScriptVariables->alternateTrigger));
    SF.Input(&pScriptVariables->alternateWaypoint, sizeof(pScriptVariables->alternateWaypoint));
    SF.Input(&pScriptVariables->levelControlRef, sizeof(pScriptVariables->levelControlRef));
}

f32 M12_M12_Albinoassassin_DeactivateListedItems(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_DeactivateListedItems_Frame *frame;
    const volatile M12_M12_Albinoassassin_DeactivateListedItems_Frame *vframe;
    s8 nr2;
    u32 itemList;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_DeactivateListedItems_Frame *)pFrame;
    vframe = (const volatile M12_M12_Albinoassassin_DeactivateListedItems_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        itemList = pScriptVariables->listedItems;
        if (itemList == 0) {
            break;
        }
        frame->list = itemList;
        frame->nr = 0;
        for (;;) {
        case 2:
        case 4:
            nr2 = (s8)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(vframe->list)) {
                return __ob_rt_return(pSS);
            }
            ScriptImports.Item__Setvisibletonpcs(ScriptImports.Zlist__Getref(vframe->list, (s32)(s8)vframe->nr), 0);
            ScriptImports.Item__Setitemstate(ScriptImports.Zlist__Getref(vframe->list, (s32)(s8)vframe->nr), 2);
        case 3:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        break;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Albinoassassin_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    const M12_M12_Albinoassassin_Variables *variables = pSS->m_pScriptVariables;
    REF carriedItem = variables->carriedItem;
    ScriptImports.Zgeom__Setposition(carriedItem, 0.0f, 0.0f, 0.0f);
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *parent = creator->m_pParentCreator;
        void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (handler != NULL) {
            handler(pSS, msg, pData);
            return;
        }
    }
}

void M12_M12_Albinoassassin_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 flagWord;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    flagWord = (*(ScriptFlagWord *)&pScriptVariables->flags2).signedWord;
    if (!(flagWord & 8)) {
        if (payload->area == pScriptVariables->firstWatchedArea) {
            (*(ScriptFlagWord *)&pScriptVariables->flags2).signedWord = flagWord & ~0x10;
            ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Albinoassassin_RunToPositionState;
            __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
        }
        if (payload->area == pScriptVariables->secondWatchedArea) {
            (*(ScriptFlagWord *)&pScriptVariables->flags2).bits.b4 = 0;
            ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Albinoassassin_RunToAlternatePositionState;
            __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
        }
        if ((payload->area == pScriptVariables->thirdWatchedArea) && ((*(ScriptFlagWord *)&pScriptVariables->flags2).signedWord & 0x10)) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Albinoassassin_GreetingState;
            __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

void M12_M12_Albinoassassin_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 triggerArea;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->flags2 & 8) && ((triggerArea = payload->area, (triggerArea == pScriptVariables->firstWatchedArea)) || (triggerArea == pScriptVariables->secondWatchedArea))) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Albinoassassin_PatrolWaypointsState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M12_M12_Albinoassassin_on_firealarm(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M12_M12_Albinoassassin_on_hm3explodebomb(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M12_M12_Albinoassassin_on_m12_startshowdown(ScriptState *pSS, ZMSG msg, void *pData) {
    const f32 calmTension = 20.0f;
    M12_M12_Albinoassassin_Variables *variables = pSS->m_pScriptVariables;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    SF.SetPriority(pSS, 0);
    variables->areaTriggersEnabled = 0;
    if (ScriptImports.Zhm3Actor__Gettension(pSS->m_rThis) <= calmTension) {
        transition->target = &M12_M12_Albinoassassin_ShowdownDialogState;
        __ob_rt_call_state(pSS, &transition->header, 4, &__ob_rt_change_state);
    } else {
        transition->target = &M12_M12_Albinoassassin_DrawWeaponState;
        __ob_rt_call_state(pSS, &transition->header, 5, &__ob_rt_change_state);
    }
    SF.Free(transition);
}

void M12_M12_Albinoassassin_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

f32 M12_M12_Albinoassassin_ActivateListedItems(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_ActivateListedItems_Frame *frame;
    const volatile M12_M12_Albinoassassin_ActivateListedItems_Frame *vframe;
    s8 nr2;
    u32 itemList;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_ActivateListedItems_Frame *)pFrame;
    vframe = (const volatile M12_M12_Albinoassassin_ActivateListedItems_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        itemList = pScriptVariables->listedItems;
        if (itemList == 0) {
            break;
        }
        frame->list = itemList;
        frame->nr = 0;
        for (;;) {
        case 2:
        case 4:
            nr2 = (s8)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(vframe->list)) {
                return __ob_rt_return(pSS);
            }
            frame->ref = ScriptImports.Zlist__Getref(vframe->list, (s32)(s8)vframe->nr);
            ScriptImports.Item__Setitemstate(vframe->ref, 1);
            ScriptImports.Zlist__Add(pScriptVariables->listedObjects, vframe->ref);
        case 3:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Albinoassassin_GreetingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Dangerous;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Albinoassassin_GreetingState_run_Children;

f32 M12_M12_Albinoassassin_GreetingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_GreetingState_run_Frame *frame;
    LocalVarEntry *child;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_GreetingState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_GreetingState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_GreetingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->greetingNextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(pScriptVariables->greetingTarget, MSG_m12_mrxalbinonod, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3: {
        volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->uBGreeting05Anim;
        args->rightHand = 0;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Albinoassassin_PatrolWaypointsState;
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

void M12_M12_Albinoassassin_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hm3explodebomb:
        M12_M12_Albinoassassin_on_hm3explodebomb(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M12_M12_Albinoassassin_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M12_M12_Albinoassassin_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_perception:
        M12_M12_Albinoassassin_on_perception(pSS, msg, pData);
        return;
    case MSG_m12_startshowdown:
        M12_M12_Albinoassassin_on_m12_startshowdown(pSS, msg, pData);
        return;
    case MSG_actordead:
        M12_M12_Albinoassassin_on_actordead(pSS, msg, pData);
        return;
    case MSG_firealarm:
        M12_M12_Albinoassassin_on_firealarm(pSS, msg, pData);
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

f32 M12_M12_Albinoassassin_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M12_M12_Albinoassassin_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Albinoassassin_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Albinoassassin_PatrolWaypointsState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 M12_M12_Albinoassassin_RunAlongRouteState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Dangerous;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        ScriptImports.Zactor__Setmovespeedmultiplier((*(ScriptReference *)&pSS->m_rThis), 2.5f);
        pScriptVariables->routeWaypoint = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Albinoassassin_RunAlongRouteState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setmovespeedmultiplier(pSS->m_rThis, 1.0f);
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Albinoassassin_RunAlongRouteState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Albinoassassin_Variables *pScriptVariables;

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

void M12_M12_Albinoassassin_RunAlongRouteState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->type == ePerceptionType_Sound_Impact) {
        if (payload->distance < 200.0f) {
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
    }
}

void M12_M12_Albinoassassin_RunAlongRouteState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M12_M12_Albinoassassin_RunAlongRouteState_on_perception(pSS, MSG_perception, pData);
        return;
    case MSG_actordamage:
        M12_M12_Albinoassassin_RunAlongRouteState_on_actordamage(pSS, MSG_actordamage, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman;
    M12_M12_Albinoassassin_FightFromCover_Frame M12_M12_Albinoassassin_FightFromCover;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Albinoassassin_RunAlongRouteState_run_Children;

f32 M12_M12_Albinoassassin_RunAlongRouteState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeRouteWaypoint[SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, flags2) + 0x3];
        s8 routeWaypoint;
        u8 beforeEscapeRoute[SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, escapeRoute) - SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, time2)];
        REF escapeRoute;
        REF currentRoute;
        const STATECONTROLLER *stateAfterRoute;
    } AlbinoRouteVariables;
    typedef char check_route_variables[(sizeof(void *) != 4 || sizeof(AlbinoRouteVariables) == 0x304) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        f32 waitSeconds;
        v3 destination;
    } ApproachArguments;
    typedef char check_approach_arguments[(sizeof(void *) != 4 || sizeof(ApproachArguments) == 0x24) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M12_M12_Albinoassassin_RunAlongRouteState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *next;
    volatile M12_M12_Albinoassassin_RunAlongRouteState_run_Frame *frame;
    AlbinoRouteVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile M12_M12_Albinoassassin_RunAlongRouteState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->route = variables->currentRoute;
        frame->waypointCount = ScriptImports.Zlist__Getcount(frame->route);
        if (variables->routeWaypoint < frame->waypointCount) {
            frame->waypoint = ScriptImports.Zlist__Getref(frame->route, variables->routeWaypoint);
            frame->destination = frame->waypoint;
            variables->routeWaypoint++;
            if (variables->currentRoute == variables->escapeRoute) {
                {
                    volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
                    args->target = frame->waypoint;
                    args->followUp = &M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_fc;
                    args->runFollowUp = 0;
                }
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
                return SC_CONTINUE;
            }
            ScriptImports.Zgeom__Getposition(&((ApproachArguments *)pFrame->m_pNextVariables)->destination, frame->destination);
            ((volatile M12_M12_Albinoassassin_FightFromCover_Frame *)pFrame->m_pNextVariables)->waitSeconds = ScriptImports.Engine__Random() * 10.0f + 5.0f;
            __ob_rt_call(pSS, pFrame, 3, &M12_M12_Albinoassassin_FightFromCover_fc);
            return SC_CONTINUE;
        case 3:;
        } else if (variables->stateAfterRoute != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->stateAfterRoute;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:;
        }
    default:
nextWaypoint:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 2:
        frame->walkResult = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        goto nextWaypoint;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M12_M12_Albinoassassin_DrawWeaponState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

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

typedef union {
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Albinoassassin_DrawWeaponState_run_Children;

f32 M12_M12_Albinoassassin_DrawWeaponState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Human_DrawWeapon_Frame *next;
    LocalVarEntry *child;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_DrawWeaponState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_DrawWeaponState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables;
        next->waitForLinkAction = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        pScriptVariables->currentRoute = pScriptVariables->escapeRoute;
        pScriptVariables->stateAfterRoute = &M12_M12_Albinoassassin_FightFromCoverState;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Albinoassassin_RunAlongRouteState;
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

void M12_M12_Albinoassassin_StaticImports(ScriptState *pSS) {
}

void M12_M12_Albinoassassin_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M12_M12_Albinoassassin_DetonateNearbyBombs_Children;

f32 M12_M12_Albinoassassin_DetonateNearbyBombs(ScriptState *pSS) {
    Alllevels_Human_AimWeaponAtObject_Frame *next;
    LocalVarEntry *pFrame;
    volatile M12_M12_Albinoassassin_DetonateNearbyBombs_Frame *vframe;
    LocalVarEntry *child;
    s8 nr2;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Albinoassassin_DetonateNearbyBombs_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_DetonateNearbyBombs_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_DetonateNearbyBombs_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->nr = 0;
    case 2:
    case 9:
check_next_bomb:
        nr2 = (s8)vframe->nr;
        if (nr2 >= ScriptImports.Zlist__Getcount(pScriptVariables->listedObjects)) {
            break;
        }
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->listedObjects, (s32)(s8)vframe->nr);
        vframe->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vframe->ref);
        vframe->distancebetweenobjects = ScriptImports.Scene__Getdistancebetweenobjects(vframe->ref, Alllevels_Perceptionconverter_savedHitman);
        if (500.0f < vframe->distancetoobject && vframe->distancebetweenobjects < 300.0f) {
            next = (Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
            next->duration = 0;
            next->target = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
            return SC_CONTINUE;
        }
    case 8:
resume_case_8:
        vframe->nr = vframe->nr + 1;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto check_next_bomb;
    case 3:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4: {
        volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->drawAnim;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 6:
        SF.SendCommand(vframe->ref, MSG_hm3explodebomb, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 7)) {
        case 7:
            ScriptImports.Zlist__Remove(pScriptVariables->listedObjects, vframe->ref);
            goto resume_case_8;
        }
        return 0.0f;
    case 10:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M12_M12_Albinoassassin_DetonateNearbyBombs_Frame M12_M12_Albinoassassin_DetonateNearbyBombs;
    M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman;
    M12_M12_Albinoassassin_PickSpreadTargetPosition_Frame M12_M12_Albinoassassin_PickSpreadTargetPosition;
} M12_M12_Albinoassassin_FightFromCover_Children;

f32 M12_M12_Albinoassassin_FightFromCover(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AlbinoVars {
        u8 pad_000[SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, flags2)];
        ScriptFlagWord assassinFlags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, importedFloat2A8) - SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, time2)];
        f32 minDist;
        u8 pad_2AC[SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, target3) - SC_MEMBER_OFFSET(M12_M12_Albinoassassin_Variables, levelControlRef)];
        REF decoyTarget;
    };
    struct CoverFightFrame {
        LocalVarEntry header;
        f32 maxWaitTime;
        v3 coverPos;
        u8 flags;
        u8 pad_25[3];
        f32 distToHitman;
        f32 firstSeenTime;
        s32 moveResult;
    };
    struct MovePosArgs {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *onTick;
        v3 pos;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct AimWeaponAtObjectTurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct AimArgs {
        LocalVarEntry header;
        f32 aimTime;
        uptr target;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct DistArgs {
        LocalVarEntry header;
        f32 dist;
    };
    struct FireArgs {
        LocalVarEntry header;
        u8 result;
        u8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct AimWeaponAtObjectArgs {
        LocalVarEntry header;
        u8 result;
        u8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct CoverFightFrame) == 0x34 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct AlbinoVars *vars = (struct AlbinoVars *)pSS->m_pScriptVariables;
    struct CoverFightFrame *frame = (struct CoverFightFrame *)pFrame;
    volatile struct CoverFightFrame *vframe = (volatile struct CoverFightFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Albinoassassin_FightFromCover_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_FightFromCover_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MovePosArgs *move = (volatile struct MovePosArgs *)pFrame->m_pNextVariables;
        move->pos = vframe->coverPos;
        move->onTick = &M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_fc;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct TurnArgs *turn;
        frame->moveResult = ((volatile struct MovePosArgs *)pFrame->m_pNextVariables)->result;
        turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile FlagBits8 *)&turn->options)->b0 = 1;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct AimWeaponAtObjectTurnArgs *prev = (volatile struct AimWeaponAtObjectTurnArgs *)pFrame->m_pNextVariables;
        volatile struct AimArgs *aim = (volatile struct AimArgs *)prev;
        ((FlagBits8 *)&frame->flags)->b3 = ((volatile FlagBits8 *)&prev->result)->b0;
        aim->target = Alllevels_Perceptionconverter_savedHitman;
        aim->aimTime = 0.3f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 4:
        ((volatile struct LookAtArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 5:
        ((FlagBits8 *)&frame->flags)->b4 = 0;
        if (((volatile FlagBits8 *)&frame->flags)->b4 || vars->assassinFlags.bits.b1) {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 6: {
            volatile struct PlayAnimArgs *loopAnim = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            loopAnim->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
            loopAnim->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        }
    case 7:
        frame->distToHitman = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        vars->assassinFlags.bits.b2 = 0;
        vframe->firstSeenTime = -999.0f;
        ((volatile FlagBits8 *)&frame->flags)->b5 = 0;
    case 8:
    case 9:
fight_loop:
        if (!vars->assassinFlags.bits.b2 && !(vframe->distToHitman <= vars->minDist)) {
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        case 10:
            __ob_rt_call(pSS, pFrame, 11, &M12_M12_Albinoassassin_DetonateNearbyBombs_fc);
            return SC_CONTINUE;
        case 11:
            if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
                if (!((volatile FlagBits8 *)&frame->flags)->b5) {
                    vframe->firstSeenTime = ScriptImports.Engine__Gettime();
                    ((volatile FlagBits8 *)&frame->flags)->b5 = 1;
                }
                {
                    volatile struct AimArgs *aim = (volatile struct AimArgs *)pFrame->m_pNextVariables;
                    aim->target = Alllevels_Perceptionconverter_savedHitman;
                    aim->aimTime = 0.3f;
                    __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_AimWeaponAtObject_fc);
                    return SC_CONTINUE;
                }
            case 12:
                ((volatile struct LookAtArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
                __ob_rt_call(pSS, pFrame, 13, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                return SC_CONTINUE;
            case 13: {
                volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
                turn->target = Alllevels_Perceptionconverter_savedHitman;
                ((volatile FlagBits8 *)&turn->options)->b0 = 1;
                ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
                __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
            case 14: {
                volatile struct FireArgs *fire = (volatile struct FireArgs *)pFrame->m_pNextVariables;
                ((FlagBits8 *)&frame->flags)->b0 = ((volatile FlagBits8 *)&fire->result)->b0;
                fire->target = Alllevels_Perceptionconverter_savedHitman;
                fire->duration = 0.01f;
                ((volatile FlagBits8 *)&fire->flags)->b0 = 1;
                ((volatile FlagBits8 *)&((volatile struct FireArgs *)pFrame->m_pNextVariables)->flags)->b1 = 1;
                __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_AimAtTargetOrPosition_fc);
                return SC_CONTINUE;
            }
            case 15:
                ((volatile FlagBits8 *)&frame->flags)->b1 = ((FlagBits8 *)&((struct FireArgs *)pFrame->m_pNextVariables)->result)->b0;
                if (vframe->distToHitman < 800.0f) {
                    SF.SendCommand(Alllevels_Perceptionconverter_savedHitman, MSG_forcedie, NULL, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 16)) {
                        return 0.0f;
                    }
                }
            case 16:
                if (vframe->distToHitman < 2000.0f && (u32)Alllevels_Perceptionconverter_savedDifficultyLevel >= 2U) {
                    ScriptImports.Zhm3Actor__Setammoinweapon(pSS->m_rThis, 7);
                }
            } else {
                ((volatile struct DistArgs *)pFrame->m_pNextVariables)->dist = vframe->distToHitman;
                __ob_rt_call(pSS, pFrame, 17, &M12_M12_Albinoassassin_PickSpreadTargetPosition_fc);
                return SC_CONTINUE;
            case 17: {
                volatile struct AimArgs *aim = (volatile struct AimArgs *)pFrame->m_pNextVariables;
                aim->target = vars->decoyTarget;
                aim->aimTime = 1.0f;
                __ob_rt_call(pSS, pFrame, 18, &Alllevels_Human_AimWeaponAtObject_fc);
                return SC_CONTINUE;
            }
            case 18:
                if (vframe->distToHitman < 3000.0f && ScriptImports.M12Levelcontrol__Sihighnoonsilenced() != 0) {
                    volatile struct FireArgs *fire = (volatile struct FireArgs *)pFrame->m_pNextVariables;
                    fire->target = vars->decoyTarget;
                    fire->duration = 0.01f;
                    ((volatile FlagBits8 *)&fire->flags)->b0 = 1;
                    ((volatile FlagBits8 *)&((volatile struct AimWeaponAtObjectArgs *)pFrame->m_pNextVariables)->flags)->b1 = 1;
                    __ob_rt_call(pSS, pFrame, 19, &Alllevels_Human_AimAtTargetOrPosition_fc);
                    return SC_CONTINUE;
                case 19:
                    frame->flags = (frame->flags & 0xFBU) | ((((struct FireArgs *)pFrame->m_pNextVariables)->result & 1U) << 2);
                    pFrame->m_lFunctionIndex = 20;
                    return ScriptImports.Engine__Random() * 0.5f + 0.1f;
                } else {
                    pFrame->m_lFunctionIndex = 21;
                    return 0.5f;
                }
            }
        case 20:
        case 21:
            frame->distToHitman = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
            ((FlagBits8 *)&frame->flags)->b6 = (vframe->maxWaitTime < ScriptImports.Engine__Gettime() - vframe->firstSeenTime) ? 1 : 0;
            if (((volatile FlagBits8 *)&frame->flags)->b5 && ((volatile FlagBits8 *)&frame->flags)->b6) {
                vars->assassinFlags.bits.b2 = 1;
            }
            goto fight_loop;
        }
    case 22:
        ((volatile struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 23, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 23: {
        volatile struct AimArgs *aim = (volatile struct AimArgs *)pFrame->m_pNextVariables;
        aim->target = 0;
        aim->aimTime = 0.0f;
        __ob_rt_call(pSS, pFrame, 24, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 24:
        if (((volatile FlagBits8 *)&frame->flags)->b4 || vars->assassinFlags.bits.b1) {
            volatile struct PlayAnimArgs *upAnim = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            upAnim->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
            upAnim->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 25, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 25:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Albinoassassin_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Albinoassassin_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Albinoassassin_PickSpreadTargetPosition(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 spread;
        REF origin;
        u8 unknown[12];
        v3 direction, position;
        REF target;
    } PositionFrame;
    LocalVarEntry *pFrame;
    PositionFrame *positionFrame;
    volatile PositionFrame *saved;
    f32 halfOffset;
    f32 spreadScale;
    const M12_M12_Albinoassassin_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    positionFrame = (PositionFrame *)pFrame;
    saved = positionFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        halfOffset = 0.5f;
        spreadScale = 0.3333333f;
        saved->origin = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Math__Vreset(&positionFrame->position);
        ScriptImports.Zgeom__Getposdir(saved->origin, &positionFrame->position, &positionFrame->direction);
        saved->target = variables->target3;
        saved->position.x = (f32)(saved->position.x + ((ScriptImports.Engine__Random() - halfOffset) * saved->spread * spreadScale));
        saved->position.z = (f32)(saved->position.z + ((ScriptImports.Engine__Random() - halfOffset) * saved->spread * spreadScale));
        ScriptImports.Zgeom__Setposdir(saved->target, &positionFrame->position, &positionFrame->direction);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M12_M12_Albinoassassin_RunToPositionState_run_Children;

f32 M12_M12_Albinoassassin_RunToPositionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_RunToPositionState_run_Frame *frame;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *child;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_RunToPositionState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_RunToPositionState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_RunToPositionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->showdownPoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M12_M12_Albinoassassin_RunToAlternatePositionState_run_Children;

f32 M12_M12_Albinoassassin_RunToAlternatePositionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_RunToAlternatePositionState_run_Frame *frame;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *child;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_RunToAlternatePositionState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_RunToAlternatePositionState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_RunToAlternatePositionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->alternatePositionWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

typedef union {
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M12_M12_Albinoassassin_ActivateListedItems_Frame M12_M12_Albinoassassin_ActivateListedItems;
    M12_M12_Albinoassassin_PickSpreadTargetPosition_Frame M12_M12_Albinoassassin_PickSpreadTargetPosition;
} M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Children;

f32 M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame *frame;
    volatile M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame *vframe;
    LocalVarEntry *child;
    f32 distancetoobject2;
    M12_M12_Albinoassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame *)pFrame;
    vframe = (volatile M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Albinoassassin_DrawWeaponAndAimAtHitman_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->flags2 & 1)) {
            __ob_rt_call(pSS, pFrame, 2, &M12_M12_Albinoassassin_ActivateListedItems_fc);
            return SC_CONTINUE;
        }
draw_weapon:
        ((volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->waitForLinkAction = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->weaponDrawn2 = 1;
        goto draw_weapon;
    case 3:
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 0.5f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AimWeaponAtObject_fc);
            return SC_CONTINUE;
        }
        if (2.0f < (ScriptImports.Engine__Gettime() - pScriptVariables->time2)) {
            frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
            distancetoobject2 = vframe->distancetoobject;
            ((volatile M12_M12_Albinoassassin_PickSpreadTargetPosition_Frame *)pFrame->m_pNextVariables)->dist = distancetoobject2;
            __ob_rt_call(pSS, pFrame, 7, &M12_M12_Albinoassassin_PickSpreadTargetPosition_fc);
            return SC_CONTINUE;
        }
look_at_target:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = (s32)pScriptVariables->target3;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->aimTolerance = 999.0f;
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->skipAimCheck = 0;
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->turnToTarget = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    case 6:
        vframe->callResult = (frame->callResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    case 9:
        frame->aimed = 1;
        break;
    case 7:
        pScriptVariables->time2 = ScriptImports.Engine__Gettime();
        goto look_at_target;
    case 8:
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->target3;
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
