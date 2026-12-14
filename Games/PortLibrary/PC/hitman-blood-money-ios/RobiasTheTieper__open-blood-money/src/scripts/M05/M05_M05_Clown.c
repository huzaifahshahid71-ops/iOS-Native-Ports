#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M05_M05_CLOWN_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 clownFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 flag290_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 inflateFrame3; \
    s32 inflateFrame4; \
    s32 balloonIndex; \
    s32 inflateFrame2; \
    s32 balloonCount; \
    s32 inflateFrame0; \
    s32 tieFrame; \
    s32 inflateFrame1; \
    REF inventoryProp; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    walkToDrinkWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    entertainSpectatorsWaypoint; \
    REF importedRef2C0; \
    REF firstSpectator; \
    REF secondSpectator; \
    REF balloonItem; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state3Waypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    balloonTrickWaypoint; \
    REF handProp; \
    const char *doneSpeech; \
    REF balloons; \
    u16 mourningAnim; \
    u16 drinkAnim; \
    anim trickAnimation; \
    anim balloonAnim;

typedef struct {
    M05_M05_CLOWN_VARIABLES
} M05_M05_Clown_Variables;
typedef char check_m05_m05_clown_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_Variables) == 0x2ec) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 turnResultFlagsPad;
    u8 unknown16;
    u8 unknown17;
} M05_M05_Clown_NoticeHitmanNearby_Frame;
typedef char check_m05_m05_clown_noticehitmannearby_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_NoticeHitmanNearby_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s16 pickupFrame;
    s16 endFrame;
} M05_M05_Clown_PlayTrickAnimation_Frame;
typedef char check_m05_m05_clown_playtrickanimation_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_PlayTrickAnimation_Frame) == 0x18) ? 1 : -1];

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
    s32 speechResult;
    REF spawnedBalloon;
} M05_M05_Clown_PullBalloonFromPocket_Frame;
typedef char check_m05_m05_clown_pullballoonfrompocket_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_PullBalloonFromPocket_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF spawnedItem;
    REF ref;
} M05_M05_Clown_SelectNextBalloon_Frame;
typedef char check_m05_m05_clown_selectnextballoon_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_SelectNextBalloon_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M05_M05_Clown_WalkToDrinkState_run_Frame;
typedef char check_m05_m05_clown_walktodrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_WalkToDrinkState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
    s32 walkResult;
} M05_M05_Clown_EntertainSpectatorsState_run_Frame;
typedef char check_m05_m05_clown_entertainspectatorsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_EntertainSpectatorsState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M05_M05_Clown_PerformDrinkOrMourningState_run_Frame;
typedef char check_m05_m05_clown_performdrinkormourningstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_PerformDrinkOrMourningState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M05_M05_Clown_BalloonTrickState_run_Frame;
typedef char check_m05_m05_clown_balloontrickstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_BalloonTrickState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M05_M05_Clown_WalkToBalloonTrickSpotState_run_Frame;
typedef char check_m05_m05_clown_walktoballoontrickspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Clown_WalkToBalloonTrickSpotState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_RegisterRadioChannel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_LoadWeaponSettings_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAnxiousMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDown_fc;
extern const STATECONTROLLER Alllevels_Human_SitState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySeatedAnimation_fc;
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
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M05_M05_Clown_NoticeHitmanNearby_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_PullBalloonFromPocket_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_PlayDrinkAnimation_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_PlayTrickAnimation_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_PlayMourningAnimation_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_WalkToDrinkState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_WalkToDrinkState_run_fc;
const STATECONTROLLER M05_M05_Clown_WalkToDrinkState;
const FUNCTIONCONTROLLER M05_M05_Clown_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_EntertainSpectatorsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_EntertainSpectatorsState_run_fc;
const STATECONTROLLER M05_M05_Clown_EntertainSpectatorsState;
const FUNCTIONCONTROLLER M05_M05_Clown_SelectNextBalloon_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_PerformDrinkOrMourningState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_PerformDrinkOrMourningState_run_fc;
const STATECONTROLLER M05_M05_Clown_PerformDrinkOrMourningState;
const FUNCTIONCONTROLLER M05_M05_Clown_BalloonTrickState_run_fc;
const STATECONTROLLER M05_M05_Clown_BalloonTrickState;
const FUNCTIONCONTROLLER M05_M05_Clown_root_run_fc;
const STATECONTROLLER M05_M05_Clown_root;
const FUNCTIONCONTROLLER M05_M05_Clown_WalkToBalloonTrickSpotState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Clown_WalkToBalloonTrickSpotState_run_fc;
const STATECONTROLLER M05_M05_Clown_WalkToBalloonTrickSpotState;
f32 M05_M05_Clown_NoticeHitmanNearby(ScriptState *pSS);
f32 M05_M05_Clown_PullBalloonFromPocket(ScriptState *pSS);
f32 M05_M05_Clown_PlayDrinkAnimation(ScriptState *pSS);
f32 M05_M05_Clown_PlayTrickAnimation(ScriptState *pSS);
f32 M05_M05_Clown_PlayMourningAnimation(ScriptState *pSS);
f32 M05_M05_Clown_WalkToDrinkState_enter(ScriptState *pSS);
f32 M05_M05_Clown_WalkToDrinkState_run(ScriptState *pSS);
f32 M05_M05_Clown_root_enter(ScriptState *pSS);
f32 M05_M05_Clown_EntertainSpectatorsState_enter(ScriptState *pSS);
f32 M05_M05_Clown_EntertainSpectatorsState_run(ScriptState *pSS);
f32 M05_M05_Clown_SelectNextBalloon(ScriptState *pSS);
f32 M05_M05_Clown_PerformDrinkOrMourningState_enter(ScriptState *pSS);
f32 M05_M05_Clown_PerformDrinkOrMourningState_run(ScriptState *pSS);
void M05_M05_Clown_Imports(ScriptState *pSS);
void M05_M05_Clown_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Clown_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Clown_BalloonTrickState_run(ScriptState *pSS);
f32 M05_M05_Clown_root_run(ScriptState *pSS);
void M05_M05_Clown_StaticImports(ScriptState *pSS);
void M05_M05_Clown_Initialize(void);
void M05_M05_Clown_UnpackResources(ScriptState *pSS);
void M05_M05_Clown_UnpackStaticResources(ScriptState *pSS);
f32 M05_M05_Clown_WalkToBalloonTrickSpotState_enter(ScriptState *pSS);
f32 M05_M05_Clown_WalkToBalloonTrickSpotState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Clown_functions[] = {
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
    &M05_M05_Clown_SelectNextBalloon_fc,
    &M05_M05_Clown_PlayMourningAnimation_fc,
    &M05_M05_Clown_PullBalloonFromPocket_fc,
};
static const STATECONTROLLER *const M05_M05_Clown_virtual_states[] = {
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
    &M05_M05_Clown_BalloonTrickState,
    &M05_M05_Clown_EntertainSpectatorsState,
};
const FUNCTIONCONTROLLER M05_M05_Clown_NoticeHitmanNearby_fc = { M05_M05_Clown_NoticeHitmanNearby, sizeof(M05_M05_Clown_NoticeHitmanNearby_Frame), SC_LOCALS_SIZE(M05_M05_Clown_NoticeHitmanNearby_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_PullBalloonFromPocket_fc = { M05_M05_Clown_PullBalloonFromPocket, sizeof(M05_M05_Clown_PullBalloonFromPocket_Frame), SC_LOCALS_SIZE(M05_M05_Clown_PullBalloonFromPocket_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_PlayDrinkAnimation_fc = { M05_M05_Clown_PlayDrinkAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_PlayTrickAnimation_fc = { M05_M05_Clown_PlayTrickAnimation, sizeof(M05_M05_Clown_PlayTrickAnimation_Frame), SC_LOCALS_SIZE(M05_M05_Clown_PlayTrickAnimation_Frame, pickupFrame), 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_PlayMourningAnimation_fc = { M05_M05_Clown_PlayMourningAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_WalkToDrinkState_enter_fc = { M05_M05_Clown_WalkToDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_WalkToDrinkState_run_fc = { M05_M05_Clown_WalkToDrinkState_run, sizeof(M05_M05_Clown_WalkToDrinkState_run_Frame), SC_LOCALS_SIZE(M05_M05_Clown_WalkToDrinkState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_root_enter_fc = { M05_M05_Clown_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_EntertainSpectatorsState_enter_fc = { M05_M05_Clown_EntertainSpectatorsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_EntertainSpectatorsState_run_fc = { M05_M05_Clown_EntertainSpectatorsState_run, sizeof(M05_M05_Clown_EntertainSpectatorsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Clown_EntertainSpectatorsState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_SelectNextBalloon_fc = { M05_M05_Clown_SelectNextBalloon, sizeof(M05_M05_Clown_SelectNextBalloon_Frame), SC_LOCALS_SIZE(M05_M05_Clown_SelectNextBalloon_Frame, ref), 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_PerformDrinkOrMourningState_enter_fc = { M05_M05_Clown_PerformDrinkOrMourningState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_PerformDrinkOrMourningState_run_fc = { M05_M05_Clown_PerformDrinkOrMourningState_run, sizeof(M05_M05_Clown_PerformDrinkOrMourningState_run_Frame), SC_LOCALS_SIZE(M05_M05_Clown_PerformDrinkOrMourningState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_BalloonTrickState_run_fc = { M05_M05_Clown_BalloonTrickState_run, sizeof(M05_M05_Clown_BalloonTrickState_run_Frame), SC_LOCALS_SIZE(M05_M05_Clown_BalloonTrickState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_root_run_fc = { M05_M05_Clown_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_WalkToBalloonTrickSpotState_enter_fc = { M05_M05_Clown_WalkToBalloonTrickSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Clown_WalkToBalloonTrickSpotState_run_fc = { M05_M05_Clown_WalkToBalloonTrickSpotState_run, sizeof(M05_M05_Clown_WalkToBalloonTrickSpotState_run_Frame), SC_LOCALS_SIZE(M05_M05_Clown_WalkToBalloonTrickSpotState_run_Frame, result), 0 };
static unsigned short M05_M05_Clown_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M05_M05_Clown_Variables, doneSpeech), SC_MEMBER_END(M05_M05_Clown_Variables, doneSpeech), FIXUP_END };
const STATECONTROLLER M05_M05_Clown_root = { &M05_M05_Clown_root_run_fc, &M05_M05_Clown_root_enter_fc, 0, 0, M05_M05_Clown_functions, 1, 5, &Alllevels_Civilian_root, M05_M05_Clown_root_strings };
const STATECONTROLLER M05_M05_Clown_WalkToDrinkState = { &M05_M05_Clown_WalkToDrinkState_run_fc, &M05_M05_Clown_WalkToDrinkState_enter_fc, 0, 0, M05_M05_Clown_functions, 2, 5, &M05_M05_Clown_root, 0 };
const STATECONTROLLER M05_M05_Clown_EntertainSpectatorsState = { &M05_M05_Clown_EntertainSpectatorsState_run_fc, &M05_M05_Clown_EntertainSpectatorsState_enter_fc, 0, 0, M05_M05_Clown_functions, 2, 5, &M05_M05_Clown_root, 0 };
const STATECONTROLLER M05_M05_Clown_PerformDrinkOrMourningState = { &M05_M05_Clown_PerformDrinkOrMourningState_run_fc, &M05_M05_Clown_PerformDrinkOrMourningState_enter_fc, 0, 0, M05_M05_Clown_functions, 2, 5, &M05_M05_Clown_root, 0 };
const STATECONTROLLER M05_M05_Clown_BalloonTrickState = { &M05_M05_Clown_BalloonTrickState_run_fc, 0, 0, 0, M05_M05_Clown_functions, 2, 5, &M05_M05_Clown_root, 0 };
const STATECONTROLLER M05_M05_Clown_WalkToBalloonTrickSpotState = { &M05_M05_Clown_WalkToBalloonTrickSpotState_run_fc, &M05_M05_Clown_WalkToBalloonTrickSpotState_enter_fc, 0, 0, M05_M05_Clown_functions, 2, 5, &M05_M05_Clown_root, 0 };
static const SCRIPTIMPORT M05_M05_Clown_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Clown_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Clown = {
    "M05_M05_Clown",
    sizeof(M05_M05_Clown_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M05_M05_Clown_root,
    &__ob_script_Alllevels_Civilian,
    M05_M05_Clown_virtual_states,
    M05_M05_Clown_ProcessMessage,
    M05_M05_Clown_Initialize,
    M05_M05_Clown_statics,
    M05_M05_Clown_Imports,
    M05_M05_Clown_StaticImports,
    M05_M05_Clown_UnpackResources,
    M05_M05_Clown_UnpackStaticResources,
    M05_M05_Clown_properties
};

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    M05_M05_Clown_PlayTrickAnimation_Frame M05_M05_Clown_PlayTrickAnimation;
} M05_M05_Clown_NoticeHitmanNearby_Children;

f32 M05_M05_Clown_NoticeHitmanNearby(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Clown_NoticeHitmanNearby_Frame *frame;
    LocalVarEntry *child;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Clown_NoticeHitmanNearby_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Clown_NoticeHitmanNearby_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Clown_NoticeHitmanNearby_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->clownFlags & 1) || !(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 250.0f)) {
            break;
        }
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        frame->turnResultFlags = (frame->turnResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        if (pScriptVariables->clownFlags & 2) {
            __ob_rt_call(pSS, pFrame, 3, &M05_M05_Clown_PlayMourningAnimation_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 4, &M05_M05_Clown_PlayTrickAnimation_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
        pScriptVariables->flag290_0 = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M05_M05_Clown_SelectNextBalloon_Frame M05_M05_Clown_SelectNextBalloon;
} M05_M05_Clown_PullBalloonFromPocket_Children;

f32 M05_M05_Clown_PullBalloonFromPocket(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 itemFlags;
        u8 pad15[3];
        s32 speechResult;
        volatile REF spawnedBalloon;
    } ClownBalloonFrame;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        REF spawnedItem;
    } SpawnBalloonResult;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } ItemHandArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speechResource;
    } SpeechArguments;

    enum { CallFrameSize = sizeof(M05_M05_Clown_PullBalloonFromPocket_Children),
        ExitCleanupIndex = 17 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Clown_Variables *vars = pSS->m_pScriptVariables;
    ClownBalloonFrame *frame = (ClownBalloonFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = ExitCleanupIndex;
    }
    case 1:
        vars->lookAtEnabled = 0;
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Clown_SelectNextBalloon_fc);
        return SC_CONTINUE;
    case 3: {
        volatile ScriptAnimationSegmentFrame *seg;
        REF balloon;
        frame->spawnedBalloon = ((const volatile SpawnBalloonResult *)pFrame->m_pNextVariables)->spawnedItem;
        balloon = frame->spawnedBalloon;
        vars->balloonItem = balloon;
        ScriptImports.Item__Setscale(balloon, 0.2f);
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->balloonAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 0.0f;
        seg->to = (f32)vars->inflateFrame0;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile ScriptAnimationSegmentFrame *seg;
        ScriptImports.Zhm3Actor__Pullitemfromrightpocket(pSS->m_rThis, vars->balloonItem);
        ScriptImports.Item__Showitem(vars->balloonItem);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->balloonAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = (f32)vars->inflateFrame0;
        seg->to = (f32)vars->inflateFrame1;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile ScriptAnimationSegmentFrame *seg;
        ScriptImports.Item__Setscale(vars->balloonItem, 0.6f);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->balloonAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = (f32)vars->inflateFrame1;
        seg->to = (f32)vars->inflateFrame2;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile ScriptAnimationSegmentFrame *seg;
        ScriptImports.Item__Setscale(vars->balloonItem, 0.8f);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->balloonAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = (f32)vars->inflateFrame2;
        seg->to = (f32)vars->inflateFrame3;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile ScriptAnimationSegmentFrame *seg;
        ScriptImports.Item__Setscale(vars->balloonItem, 0.99f);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->balloonAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = (f32)vars->inflateFrame3;
        seg->to = (f32)vars->inflateFrame4;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->balloonItem;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
        frame->itemFlags.b2 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
        args->actor = pSS->m_rThis;
        args->item = vars->balloonItem;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        frame->itemFlags.b0 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
        seg->clip = vars->balloonAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = (f32)vars->inflateFrame4;
        seg->to = (f32)vars->tieFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->balloonItem;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 12:
        frame->itemFlags.b1 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
        SF.SendCommand(vars->balloonItem, MSG_objectmoveractivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
    case 13: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->balloonAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = (f32)vars->tieFrame;
        seg->to = 357.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 14: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 15:
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource = vars->doneSpeech;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 16:
        frame->speechResult = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->result;
        if (__ob_rt_check_timeout(pSS, ExitCleanupIndex)) {
            return 0.0f;
        }
    case ExitCleanupIndex:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        vars->lookAtEnabled = 1;
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Item__Detachrhand(pSS->m_rThis, vars->balloonItem);
            SF.SendCommand(vars->balloonItem, MSG_objectmoveractivate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 18)) {
                return 0.0f;
            }
        }
        break;
    case 18:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M05_M05_Clown_PlayDrinkAnimation_Children;

f32 M05_M05_Clown_PlayDrinkAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    LocalVarEntry *next;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Clown_PlayDrinkAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Clown_PlayDrinkAnimation_Children);
        pFrame->m_lExitFunctionIndex = 6;
    case 1:
        pScriptVariables->lookAtEnabled = 0;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->drinkAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = 112.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zhm3Actor__Removeitemfrominventory(pSS->m_rThis, pScriptVariables->inventoryProp);
        ScriptImports.Item__Attachlhand(pSS->m_rThis, pScriptVariables->inventoryProp);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->drinkAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 112.0f;
            playback->to = 270.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ScriptImports.Item__Detachlhand(pSS->m_rThis, pScriptVariables->inventoryProp);
        ScriptImports.Zhm3Actor__Additemtoinventory(pSS->m_rThis, pScriptVariables->inventoryProp);
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->drinkAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 270.0f;
            playback->to = 300.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pScriptVariables->lookAtEnabled = 1;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Item__Detachlhand(pSS->m_rThis, pScriptVariables->inventoryProp);
            ScriptImports.Zhm3Actor__Additemtoinventory(pSS->m_rThis, pScriptVariables->inventoryProp);
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Clown_PlayTrickAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s16 pickupFrame, endFrame;
    } ClownTrickFrame;
    enum { LoopAnimation = 1,
        AnimationExit = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ClownTrickFrame *trick = (ClownTrickFrame *)pFrame;
    const M05_M05_Clown_Variables *variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(ScriptAnimationSegmentFrame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptAnimationSegmentFrame);
        pFrame->m_lExitFunctionIndex = AnimationExit;
    }
    case 1:
        trick->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->trickAnimation, eMeta_PICKUP);
        trick->endFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->trickAnimation, eMeta_END);
        {
            volatile ScriptAnimationSegmentFrame *segment =
                (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->trickAnimation;
            segment->mode = LoopAnimation;
            segment->from = 0.0f;
            segment->to = trick->pickupFrame;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Removeitemfrominventory(pSS->m_rThis, variables->inventoryProp);
        ScriptImports.Item__Attachrhand(pSS->m_rThis, variables->handProp);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        {
            volatile ScriptAnimationSegmentFrame *segment =
                (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->trickAnimation;
            segment->mode = LoopAnimation;
            segment->from = trick->pickupFrame;
            segment->to = trick->endFrame;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Item__Detachrhand(pSS->m_rThis, variables->handProp);
        ScriptImports.Zhm3Actor__Additemtoinventory(pSS->m_rThis, variables->handProp);
        {
            volatile ScriptAnimationSegmentFrame *segment =
                (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->trickAnimation;
            segment->mode = LoopAnimation;
            segment->from = trick->endFrame;
            segment->to = -1.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, variables->doneSpeech);
        if (__ob_rt_check_timeout(pSS, AnimationExit)) {
            return 0.0f;
        }
    case AnimationExit:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Item__Detachrhand(pSS->m_rThis, variables->handProp);
            ScriptImports.Zhm3Actor__Additemtoinventory(pSS->m_rThis, variables->handProp);
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M05_M05_Clown_PlayMourningAnimation_Children;

f32 M05_M05_Clown_PlayMourningAnimation(ScriptState *pSS) {
    LocalVarEntry *next;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next2;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Clown_PlayMourningAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Clown_PlayMourningAnimation_Children);
        pFrame->m_lExitFunctionIndex = 5;
    case 1:
        pScriptVariables->lookAtEnabled = 0;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next2->clip = (u16)Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&next2->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)next)->clip = pScriptVariables->mourningAnim;
        *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)next)->mirror = (u8) * (volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)next)->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 4:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pScriptVariables->lookAtEnabled = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Clown_WalkToDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Clown_WalkToDrinkState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M05_M05_Clown_NoticeHitmanNearby_Frame M05_M05_Clown_NoticeHitmanNearby;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Clown_WalkToDrinkState_run_Children;

f32 M05_M05_Clown_WalkToDrinkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Clown_WalkToDrinkState_run_Frame *frame;
    LocalVarEntry *child;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Clown_WalkToDrinkState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Clown_WalkToDrinkState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Clown_WalkToDrinkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->walkToDrinkWaypoint;
        args->followUp = &M05_M05_Clown_NoticeHitmanNearby_fc;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Clown_PlayDrinkAnimation_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Clown_EntertainSpectatorsState;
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

f32 M05_M05_Clown_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Clown_Variables *pScriptVariables;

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
        pScriptVariables->balloonAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Balloon");
        pScriptVariables->trickAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Trick");
        pScriptVariables->drinkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Drink");
        pScriptVariables->mourningAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Mourning");
        pScriptVariables->balloonIndex = 0;
        pScriptVariables->flag290_0 = 1;
        pScriptVariables->flag290_1 = 0;
        pScriptVariables->doneSpeech = "/M05/ActorSounds/ClownLaugh";
        pScriptVariables->idleState = &M05_M05_Clown_BalloonTrickState;
        pScriptVariables->balloonCount = ScriptImports.Zlist__Getcount(pScriptVariables->balloons);
        ScriptImports.Zhm3Actor__Additemtoinventory(pSS->m_rThis, pScriptVariables->inventoryProp);
        pScriptVariables->inflateFrame0 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->balloonAnim, eMeta_PICKUP);
        pScriptVariables->inflateFrame1 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->balloonAnim, eMeta_START);
        pScriptVariables->inflateFrame2 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->balloonAnim, eMeta_CONTACT);
        pScriptVariables->inflateFrame3 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->balloonAnim, eMeta_END);
        pScriptVariables->inflateFrame4 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->balloonAnim, eMeta_LEFT_HAND);
        pScriptVariables->tieFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->balloonAnim, eMeta_PUT_DOWN);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Clown_EntertainSpectatorsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Clown_EntertainSpectatorsState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M05_M05_Clown_NoticeHitmanNearby_Frame M05_M05_Clown_NoticeHitmanNearby;
    LocalVarEntry header;
    M05_M05_Clown_PlayTrickAnimation_Frame M05_M05_Clown_PlayTrickAnimation;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Clown_EntertainSpectatorsState_run_Children;

f32 M05_M05_Clown_EntertainSpectatorsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Clown_EntertainSpectatorsState_run_Frame *frame;
    Alllevels_Human_PlaySpeechLine_Frame *next;
    LocalVarEntry *child;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Clown_EntertainSpectatorsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Clown_EntertainSpectatorsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Clown_EntertainSpectatorsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->entertainSpectatorsWaypoint;
        args->followUp = &M05_M05_Clown_NoticeHitmanNearby_fc;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        if (pScriptVariables->clownFlags & 2) {
            __ob_rt_call(pSS, pFrame, 3, &M05_M05_Clown_PlayMourningAnimation_fc);
            return SC_CONTINUE;
        }
        *(uptr *)&next->line = (sptr)pScriptVariables->doneSpeech;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M05_M05_Clown_PlayDrinkAnimation_fc);
        return SC_CONTINUE;
    case 4:
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Clown_PerformDrinkOrMourningState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        frame->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->firstSpectator, MSG_m05_clownentertaining, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        SF.SendCommand(pScriptVariables->secondSpectator, MSG_m05_clownentertaining, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M05_M05_Clown_PlayTrickAnimation_fc);
        return SC_CONTINUE;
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

f32 M05_M05_Clown_SelectNextBalloon(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF result;
        volatile REF selected;
    } BalloonFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Clown_Variables *variables = pSS->m_pScriptVariables;
    BalloonFrame *selection = (BalloonFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->balloonIndex < variables->balloonCount - 1) {
            ++variables->balloonIndex;
        } else {
            variables->balloonIndex = 0;
        }
        selection->selected = ScriptImports.Zlist__Getref(variables->balloons, variables->balloonIndex);
        ScriptImports.Zgeom__Makeactive(selection->selected);
        ScriptImports.Item__Hideitem(selection->selected);
        selection->result = selection->selected;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Clown_PerformDrinkOrMourningState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Clown_PerformDrinkOrMourningState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Clown_PerformDrinkOrMourningState_run_Children;

f32 M05_M05_Clown_PerformDrinkOrMourningState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M05_M05_Clown_PerformDrinkOrMourningState_run_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Clown_PerformDrinkOrMourningState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Clown_PerformDrinkOrMourningState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Clown_PerformDrinkOrMourningState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state3Waypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 3.0f;
    case 4:
        if (pScriptVariables->clownFlags & 2) {
            __ob_rt_call(pSS, pFrame, 5, &M05_M05_Clown_PlayMourningAnimation_fc);
            return SC_CONTINUE;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M05_M05_Clown_PlayDrinkAnimation_fc);
        return SC_CONTINUE;
    case 6: {
        volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
    }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 3.0f;
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Clown_WalkToBalloonTrickSpotState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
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

void M05_M05_Clown_Imports(ScriptState *pSS) {
    M05_M05_Clown_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->balloonTrickWaypoint, sizeof(pScriptVariables->balloonTrickWaypoint));
    SF.Input(&pScriptVariables->state3Waypoint, sizeof(pScriptVariables->state3Waypoint));
    SF.Input(&pScriptVariables->entertainSpectatorsWaypoint, sizeof(pScriptVariables->entertainSpectatorsWaypoint));
    SF.Input(&pScriptVariables->importedRef2C0, sizeof(pScriptVariables->importedRef2C0));
    SF.Input(&pScriptVariables->firstSpectator, sizeof(pScriptVariables->firstSpectator));
    SF.Input(&pScriptVariables->secondSpectator, sizeof(pScriptVariables->secondSpectator));
    SF.Input(&pScriptVariables->walkToDrinkWaypoint, sizeof(pScriptVariables->walkToDrinkWaypoint));
    SF.Input(&pScriptVariables->inventoryProp, sizeof(pScriptVariables->inventoryProp));
    SF.Input(&pScriptVariables->handProp, sizeof(pScriptVariables->handProp));
    SF.Input(&pScriptVariables->balloons, sizeof(pScriptVariables->balloons));
}

void M05_M05_Clown_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    M05_M05_Clown_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->type == ePerceptionType_CorpseVisible) {
        pScriptVariables->flag290_1 = 1;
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

void M05_M05_Clown_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M05_M05_Clown_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M05_M05_Clown_NoticeHitmanNearby_Frame M05_M05_Clown_NoticeHitmanNearby;
    LocalVarEntry header;
    M05_M05_Clown_PullBalloonFromPocket_Frame M05_M05_Clown_PullBalloonFromPocket;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Clown_BalloonTrickState_run_Children;

f32 M05_M05_Clown_BalloonTrickState_run(ScriptState *pSS) {
    enum { SawCorpse = 1 << 1,
        ChildFrameSize = sizeof(M05_M05_Clown_BalloonTrickState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Clown_BalloonTrickState_run_Frame *frame = (M05_M05_Clown_BalloonTrickState_run_Frame *)pFrame;
    const M05_M05_Clown_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = ((uptr)variables->balloonTrickWaypoint);
        args->followUp = &M05_M05_Clown_NoticeHitmanNearby_fc;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult =
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (variables->clownFlags & SawCorpse) {
            __ob_rt_call(pSS, pFrame, 3, &M05_M05_Clown_PlayMourningAnimation_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 5, &M05_M05_Clown_PullBalloonFromPocket_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M05_M05_Clown_PlayDrinkAnimation_fc);
        return SC_CONTINUE;
    case 4:
        goto returnToPatrol;
    case 5:
returnToPatrol:
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Clown_WalkToDrinkState;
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

f32 M05_M05_Clown_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Clown_root_enter_fc);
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

void M05_M05_Clown_StaticImports(ScriptState *pSS) {
}

void M05_M05_Clown_Initialize(void) {
}

void M05_M05_Clown_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Clown_UnpackStaticResources(ScriptState *pSS) {
}

f32 M05_M05_Clown_WalkToBalloonTrickSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Clown_WalkToBalloonTrickSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Clown_WalkToBalloonTrickSpotState_run_Children;

f32 M05_M05_Clown_WalkToBalloonTrickSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Clown_WalkToBalloonTrickSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M05_M05_Clown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Clown_WalkToBalloonTrickSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Clown_WalkToBalloonTrickSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Clown_WalkToBalloonTrickSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag290_0 = 1;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)pScriptVariables->balloonTrickWaypoint;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M05_M05_Clown_BalloonTrickState;
        frame->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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
