#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M03_M03_OPERAWORKERLIGHTTECH_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 techFlags; \
        struct { \
            u8 swipeItemPickedUp : 1; \
            u8 flag290_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF itemDestination; \
    REF workPoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state1NextState; \
    REF carpenter; \
    REF swipeItem; \
    REF swipeWaypoint; \
    s32 techArea; \
    REF lightItem; \
    anim repairClip; \
    anim scratchHead; \
    anim swipeKeyCard; \
    u8 unknown2BA[2];

typedef struct {
    M03_M03_OPERAWORKERLIGHTTECH_VARIABLES
} M03_M03_Operaworkerlighttech_Variables;
typedef char check_m03_m03_operaworkerlighttech_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Operaworkerlighttech_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M03_M03_Operaworkerlighttech_SayToiletProblemComplaint_Frame;
typedef char check_m03_m03_operaworkerlighttech_saytoiletproblemcomplaint_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaworkerlighttech_SayToiletProblemComplaint_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 pickUpResult;
    u8 unknown15[3];
    ScriptArgumentWord moveResult;
    u32 swipeItem;
    u32 itemDestination;
} M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Frame;
typedef char check_m03_m03_operaworkerlighttech_pickupswipeitemstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 flag14_1 : 1;
            u16 : 14;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M03_M03_Operaworkerlighttech_PutItemInPocketState_run_Frame;
typedef char check_m03_m03_operaworkerlighttech_putiteminpocketstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaworkerlighttech_PutItemInPocketState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facingCarpenter : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[8];
} M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_Frame;
typedef char check_m03_m03_operaworkerlighttech_chatwithcarpenterstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    REF waypoint;
    v3 direction;
    v3 position;
} M03_M03_Operaworkerlighttech_SwipeKeyCardState_run_Frame;
typedef char check_m03_m03_operaworkerlighttech_swipekeycardstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaworkerlighttech_SwipeKeyCardState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    REF pointCopy;
    v3 unknown1C;
    v3 unknown28;
} M03_M03_Operaworkerlighttech_ToiletProblemState_run_Frame;
typedef char check_m03_m03_operaworkerlighttech_toiletproblemstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaworkerlighttech_ToiletProblemState_run_Frame) == 0x34) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PickUpSwipeItemState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_fc;
const STATECONTROLLER M03_M03_Operaworkerlighttech_PickUpSwipeItemState;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_IdleState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_IdleState_run_fc;
const STATECONTROLLER M03_M03_Operaworkerlighttech_IdleState;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PutItemInPocketState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PutItemInPocketState_run_fc;
const STATECONTROLLER M03_M03_Operaworkerlighttech_PutItemInPocketState;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PutHeldItemsInPocket_fc;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_root_run_fc;
const STATECONTROLLER M03_M03_Operaworkerlighttech_root;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_ChatWithCarpenterState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_fc;
const STATECONTROLLER M03_M03_Operaworkerlighttech_ChatWithCarpenterState;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_SwipeKeyCardState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_SwipeKeyCardState_run_fc;
const STATECONTROLLER M03_M03_Operaworkerlighttech_SwipeKeyCardState;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_ToiletProblemState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_SayToiletProblemComplaint_fc;
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_ToiletProblemState_run_fc;
const STATECONTROLLER M03_M03_Operaworkerlighttech_ToiletProblemState;
f32 M03_M03_Operaworkerlighttech_root_enter(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_PickUpSwipeItemState_enter(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run(ScriptState *pSS);
void M03_M03_Operaworkerlighttech_Imports(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_IdleState_enter(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_IdleState_run(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_PutItemInPocketState_enter(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_PutItemInPocketState_run(ScriptState *pSS);
void M03_M03_Operaworkerlighttech_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaworkerlighttech_on_evm03_operaworkerlightguardpanic(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaworkerlighttech_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaworkerlighttech_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operaworkerlighttech_PutHeldItemsInPocket(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_root_run(ScriptState *pSS);
void M03_M03_Operaworkerlighttech_StaticImports(ScriptState *pSS);
void M03_M03_Operaworkerlighttech_Initialize(void);
f32 M03_M03_Operaworkerlighttech_ChatWithCarpenterState_enter(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run(ScriptState *pSS);
void M03_M03_Operaworkerlighttech_UnpackResources(ScriptState *pSS);
void M03_M03_Operaworkerlighttech_UnpackStaticResources(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_SwipeKeyCardState_enter(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_SwipeKeyCardState_run(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_ToiletProblemState_enter(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_SayToiletProblemComplaint(ScriptState *pSS);
f32 M03_M03_Operaworkerlighttech_ToiletProblemState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Operaworkerlighttech_functions[] = {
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
};
static const STATECONTROLLER *const M03_M03_Operaworkerlighttech_virtual_states[] = {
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
    &M03_M03_Operaworkerlighttech_IdleState,
    &M03_M03_Operaworkerlighttech_ToiletProblemState,
    &M03_M03_Operaworkerlighttech_SwipeKeyCardState,
};
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_root_enter_fc = { M03_M03_Operaworkerlighttech_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PickUpSwipeItemState_enter_fc = { M03_M03_Operaworkerlighttech_PickUpSwipeItemState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_fc = { M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run, sizeof(M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Frame, pickUpResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_IdleState_enter_fc = { M03_M03_Operaworkerlighttech_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_IdleState_run_fc = { M03_M03_Operaworkerlighttech_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PutItemInPocketState_enter_fc = { M03_M03_Operaworkerlighttech_PutItemInPocketState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PutItemInPocketState_run_fc = { M03_M03_Operaworkerlighttech_PutItemInPocketState_run, sizeof(M03_M03_Operaworkerlighttech_PutItemInPocketState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaworkerlighttech_PutItemInPocketState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_PutHeldItemsInPocket_fc = { M03_M03_Operaworkerlighttech_PutHeldItemsInPocket, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_root_run_fc = { M03_M03_Operaworkerlighttech_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_ChatWithCarpenterState_enter_fc = { M03_M03_Operaworkerlighttech_ChatWithCarpenterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_fc = { M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run, sizeof(M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_SwipeKeyCardState_enter_fc = { M03_M03_Operaworkerlighttech_SwipeKeyCardState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_SwipeKeyCardState_run_fc = { M03_M03_Operaworkerlighttech_SwipeKeyCardState_run, sizeof(M03_M03_Operaworkerlighttech_SwipeKeyCardState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaworkerlighttech_SwipeKeyCardState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_ToiletProblemState_enter_fc = { M03_M03_Operaworkerlighttech_ToiletProblemState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_SayToiletProblemComplaint_fc = { M03_M03_Operaworkerlighttech_SayToiletProblemComplaint, sizeof(M03_M03_Operaworkerlighttech_SayToiletProblemComplaint_Frame), SC_LOCALS_SIZE(M03_M03_Operaworkerlighttech_SayToiletProblemComplaint_Frame, roll), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaworkerlighttech_ToiletProblemState_run_fc = { M03_M03_Operaworkerlighttech_ToiletProblemState_run, sizeof(M03_M03_Operaworkerlighttech_ToiletProblemState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaworkerlighttech_ToiletProblemState_run_Frame, unknown14), 0 };
const STATECONTROLLER M03_M03_Operaworkerlighttech_root = { &M03_M03_Operaworkerlighttech_root_run_fc, &M03_M03_Operaworkerlighttech_root_enter_fc, 0, 0, M03_M03_Operaworkerlighttech_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Operaworkerlighttech_PickUpSwipeItemState = { &M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_fc, &M03_M03_Operaworkerlighttech_PickUpSwipeItemState_enter_fc, 0, 0, M03_M03_Operaworkerlighttech_functions, 2, 5, &M03_M03_Operaworkerlighttech_root, 0 };
const STATECONTROLLER M03_M03_Operaworkerlighttech_IdleState = { &M03_M03_Operaworkerlighttech_IdleState_run_fc, &M03_M03_Operaworkerlighttech_IdleState_enter_fc, 0, 0, M03_M03_Operaworkerlighttech_functions, 2, 5, &M03_M03_Operaworkerlighttech_root, 0 };
const STATECONTROLLER M03_M03_Operaworkerlighttech_PutItemInPocketState = { &M03_M03_Operaworkerlighttech_PutItemInPocketState_run_fc, &M03_M03_Operaworkerlighttech_PutItemInPocketState_enter_fc, 0, 0, M03_M03_Operaworkerlighttech_functions, 2, 5, &M03_M03_Operaworkerlighttech_root, 0 };
const STATECONTROLLER M03_M03_Operaworkerlighttech_ChatWithCarpenterState = { &M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_fc, &M03_M03_Operaworkerlighttech_ChatWithCarpenterState_enter_fc, 0, 0, M03_M03_Operaworkerlighttech_functions, 2, 5, &M03_M03_Operaworkerlighttech_root, 0 };
const STATECONTROLLER M03_M03_Operaworkerlighttech_SwipeKeyCardState = { &M03_M03_Operaworkerlighttech_SwipeKeyCardState_run_fc, &M03_M03_Operaworkerlighttech_SwipeKeyCardState_enter_fc, 0, 0, M03_M03_Operaworkerlighttech_functions, 2, 5, &M03_M03_Operaworkerlighttech_root, 0 };
const STATECONTROLLER M03_M03_Operaworkerlighttech_ToiletProblemState = { &M03_M03_Operaworkerlighttech_ToiletProblemState_run_fc, &M03_M03_Operaworkerlighttech_ToiletProblemState_enter_fc, 0, 0, M03_M03_Operaworkerlighttech_functions, 2, 5, &M03_M03_Operaworkerlighttech_root, 0 };
static const SCRIPTIMPORT M03_M03_Operaworkerlighttech_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Operaworkerlighttech_statics[] = { { SGST_END, 0, 0 } };
const f32 M03_M03_Operaworkerlighttech_constLightingStepDelay = 1.1f;
const SCRIPTCREATOR __ob_script_M03_M03_Operaworkerlighttech = {
    "M03_M03_Operaworkerlighttech",
    sizeof(M03_M03_Operaworkerlighttech_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Operaworkerlighttech_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Operaworkerlighttech_virtual_states,
    M03_M03_Operaworkerlighttech_ProcessMessage,
    M03_M03_Operaworkerlighttech_Initialize,
    M03_M03_Operaworkerlighttech_statics,
    M03_M03_Operaworkerlighttech_Imports,
    M03_M03_Operaworkerlighttech_StaticImports,
    M03_M03_Operaworkerlighttech_UnpackResources,
    M03_M03_Operaworkerlighttech_UnpackStaticResources,
    M03_M03_Operaworkerlighttech_properties
};

f32 M03_M03_Operaworkerlighttech_root_enter(ScriptState *pSS) {
    typedef union {
        u32 flags;
        struct {
            u32 itemSequenceComplete : 1;
            u32 enablePanicResponse : 1;
        } bits;
    } LightTechControl;
    typedef struct {
        u32 inheritedFlags;
        u8 beforeRememberedState[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, idleState) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, lastVisualFlags)];
        const STATECONTROLLER *rememberedState;
        u8 beforeInheritedActionFlags[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, civFlags) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, approachSource)];
        u32 inheritedActionFlags;
        u8 beforeLocalControl[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, techFlags) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, warnedDress)];
        LightTechControl control;
        u8 beforeSwipeItem[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, swipeItem) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, itemDestination)];
        REF swipeItem;
        REF swipeWaypoint;
        u8 beforeTelecomItem[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, lightItem) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, techArea)];
        REF telecomItem;
        anim fixTelecom;
        anim scratchHead;
        anim swipeKeyCard;
        u8 tailPadding[sizeof(M03_M03_Operaworkerlighttech_Variables) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, unknown2BA)];
    } LightTechVariables;
    typedef char check_light_tech_variables[(sizeof(void *) != 4 ||
                                                sizeof(LightTechVariables) == 0x2bc)
            ? 1
            : -1];
    enum { InheritedCivilianFlag9 = 1 << 9,
        InheritedActionFlag2 = 1 << 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    LightTechVariables *variables = (LightTechVariables *)pSS->m_pScriptVariables;
    LocalVarEntry *child;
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
        variables->control.bits.enablePanicResponse = 1;
        variables->swipeKeyCard = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Hero_Generic/Swipe_KeyCard");
        variables->scratchHead = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        variables->fixTelecom = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Fix_Telecom");
        variables->inheritedFlags &= ~InheritedCivilianFlag9;
        variables->inheritedActionFlags |= InheritedActionFlag2;
        variables->control.bits.itemSequenceComplete = 0;
        variables->rememberedState = &M03_M03_Operaworkerlighttech_PutItemInPocketState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
f32 M03_M03_Operaworkerlighttech_PickUpSwipeItemState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operaworkerlighttech_PickUpSwipeItemState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame Alllevels_Human_WalkToAndPickUpItemWithRightHand;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Children;

f32 M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Frame *frame;
    volatile M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operaworkerlighttech_PickUpSwipeItemState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state1NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Item__Getowner(pScriptVariables->swipeItem) == pSS->m_rThis) {
            frame->swipeItem = pScriptVariables->swipeItem;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            frame->itemDestination = pScriptVariables->itemDestination;
            ScriptImports.Item__Setowner(0, pScriptVariables->swipeItem);
            ScriptImports.Zgeom__Copyobjectpos(vframe->swipeItem, vframe->itemDestination);
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
        ((volatile Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->swipeItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    case 3:
        vframe->pickUpResult = (frame->pickUpResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        __ob_rt_call(pSS, pFrame, 4, &M03_M03_Operaworkerlighttech_PutHeldItemsInPocket_fc);
        return SC_CONTINUE;
    case 4:
        pScriptVariables->swipeItemPickedUp = 1;
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operaworkerlighttech_SwipeKeyCardState;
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

void M03_M03_Operaworkerlighttech_Imports(ScriptState *pSS) {
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->carpenter, sizeof(pScriptVariables->carpenter));
    SF.Input(&pScriptVariables->techArea, sizeof(pScriptVariables->techArea));
    SF.Input(&pScriptVariables->workPoint, sizeof(pScriptVariables->workPoint));
    SF.Input(&pScriptVariables->state1NextState, sizeof(pScriptVariables->state1NextState));
    SF.Input(&pScriptVariables->swipeWaypoint, sizeof(pScriptVariables->swipeWaypoint));
    SF.Input(&pScriptVariables->swipeItem, sizeof(pScriptVariables->swipeItem));
    SF.Input(&pScriptVariables->itemDestination, sizeof(pScriptVariables->itemDestination));
    SF.Input(&pScriptVariables->lightItem, sizeof(pScriptVariables->lightItem));
}

f32 M03_M03_Operaworkerlighttech_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operaworkerlighttech_IdleState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operaworkerlighttech_IdleState_run(ScriptState *pSS) {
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

f32 M03_M03_Operaworkerlighttech_PutItemInPocketState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operaworkerlighttech_PutItemInPocketState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operaworkerlighttech_PutItemInPocketState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 results;
    } LightTechState3Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } EquipItemArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Operaworkerlighttech_Variables *vars = pSS->m_pScriptVariables;
    LightTechState3Frame *frame = (LightTechState3Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->swipeItem != 0) {
            volatile EquipItemArguments *equip = (volatile EquipItemArguments *)pFrame->m_pNextVariables;
            equip->actor = pSS->m_rThis;
            equip->item = vars->swipeItem;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        case 2:
            frame->results.b0 = ((const EquipItemArguments *)pFrame->m_pNextVariables)->result.b0;
            ScriptImports.Zhm3Actor__Putiteminrightpocket(pSS->m_rThis, vars->swipeItem);
            pFrame->m_lFunctionIndex = 3;
            return 2.0f;
        }
    case 3:
        if (vars->lightItem != 0) {
            volatile EquipItemArguments *equip = (volatile EquipItemArguments *)pFrame->m_pNextVariables;
            equip->actor = pSS->m_rThis;
            equip->item = vars->lightItem;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        case 4:
            frame->results.b1 = ((const EquipItemArguments *)pFrame->m_pNextVariables)->result.b0;
            ScriptImports.Zhm3Actor__Putiteminrightpocket(pSS->m_rThis, vars->lightItem);
            pFrame->m_lFunctionIndex = 5;
            return 2.0f;
        }
    case 5:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operaworkerlighttech_IdleState;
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

void M03_M03_Operaworkerlighttech_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->area == pScriptVariables->techArea) && (pScriptVariables->perception.level == eInterestlevel_Neutral) && (pScriptVariables->techFlags & 2)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operaworkerlighttech_ChatWithCarpenterState;
        __ob_rt_call_state(pSS, stateFrame, 0x16, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operaworkerlighttech_on_evm03_operaworkerlightguardpanic(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, stateFrame, 0x15, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operaworkerlighttech_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { SwipeKeyCardStatus = 1,
        RepairTelecomStatus = 2 };
    typedef struct {
        s32 waypoint;
        s32 status;
    } WaypointNotification;
    typedef char check_waypoint_notification[(sizeof(void *) != 4 || sizeof(WaypointNotification) == 8) ? 1 : -1];
    const WaypointNotification *notification = (const WaypointNotification *)pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    s32 status;
    ScriptStateChangeArguments *change;

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    status = notification->status;
    change = (ScriptStateChangeArguments *)pFrame;
    if (status == SwipeKeyCardStatus) {
        change->target = &M03_M03_Operaworkerlighttech_SwipeKeyCardState;
        __ob_rt_call_state(pSS, pFrame, 19, &__ob_rt_change_state);
    } else if (status == RepairTelecomStatus) {
        change->target = &M03_M03_Operaworkerlighttech_ToiletProblemState;
        __ob_rt_call_state(pSS, pFrame, 20, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}
void M03_M03_Operaworkerlighttech_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M03_M03_Operaworkerlighttech_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_evm03_operaworkerlightguardpanic:
        M03_M03_Operaworkerlighttech_on_evm03_operaworkerlightguardpanic(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M03_M03_Operaworkerlighttech_on_waypointnotify(pSS, msg, pData);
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

f32 M03_M03_Operaworkerlighttech_PutHeldItemsInPocket(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operaworkerlighttech_Variables *variables = pSS->m_pScriptVariables;
    REF item;
    REF owner;
    REF heldItem;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        item = variables->swipeItem;
        if (item != 0) {
            owner = ScriptImports.Item__Getowner(item);
            if (owner == pSS->m_rThis) {
                heldItem = ScriptImports.Item__Getrhanditem(owner);
                if (heldItem == variables->swipeItem) {
                    ScriptImports.Zhm3Actor__Putiteminrightpocket(pSS->m_rThis, heldItem);
                    pFrame->m_lFunctionIndex = 2;
                    return 1.0f;
                }
            }
        }
    case 2:
        item = variables->lightItem;
        if (item != 0) {
            owner = ScriptImports.Item__Getowner(item);
            if (owner == pSS->m_rThis) {
                heldItem = ScriptImports.Item__Getrhanditem(owner);
                if (heldItem == variables->lightItem) {
                    ScriptImports.Zhm3Actor__Putiteminrightpocket(pSS->m_rThis, heldItem);
                    pFrame->m_lFunctionIndex = 3;
                    return 1.0f;
                }
            }
        }
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}
f32 M03_M03_Operaworkerlighttech_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operaworkerlighttech_root_enter_fc);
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

void M03_M03_Operaworkerlighttech_StaticImports(ScriptState *pSS) {
}

void M03_M03_Operaworkerlighttech_Initialize(void) {
}

f32 M03_M03_Operaworkerlighttech_ChatWithCarpenterState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        pScriptVariables->flag290_1 = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_Children;

f32 M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 facingCarpenter : 1;
        u8 : 7;
        u8 padding[3];
        ScriptArgumentWord firstLineResult;
        ScriptArgumentWord secondLineResult;
    } LightTechChatFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 instant : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnToObjectArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } IdleArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        const char *line;
    } OneLinerArguments;
    enum { RelaxedIdleMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile LightTechChatFrame *chat = (volatile LightTechChatFrame *)pFrame;
    const M03_M03_Operaworkerlighttech_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operaworkerlighttech_ChatWithCarpenterState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile IdleArguments *idle = (volatile IdleArguments *)pFrame->m_pNextVariables;
        idle->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        idle->mode = RelaxedIdleMode;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 1.5f;
    case 3: {
        volatile TurnToObjectArguments *turn = (volatile TurnToObjectArguments *)pFrame->m_pNextVariables;
        turn->target = variables->carpenter;
        turn->instant = 0;
        ((volatile TurnToObjectArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 4: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        chat->facingCarpenter = ((TurnToObjectArguments *)child)->turned;
        {
            volatile IdleArguments *vargs = (volatile IdleArguments *)child;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->mode = RelaxedIdleMode;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/LightTechnicianRandomIdles/M03_LTRI_01Carpenter";
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 6:
        pFrame->m_lFunctionIndex = 7;
        chat->firstLineResult =
            ((const volatile OneLinerArguments *)pFrame->m_pNextVariables)->result;
        return 1.2f;
    case 7:
        ((OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/LightTechnicianRandomIdles/M03_LTRI_02Carpenter";
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 8:
        pFrame->m_lFunctionIndex = 9;
        chat->secondLineResult =
            ((const volatile OneLinerArguments *)pFrame->m_pNextVariables)->result;
        return 1.0f;
    case 9:
        SF.SendScriptCommand(variables->carpenter, MSG_evm03_operaworkerlighttechdialogover, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M03_M03_Operaworkerlighttech_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Operaworkerlighttech_UnpackStaticResources(ScriptState *pSS) {
}

f32 M03_M03_Operaworkerlighttech_SwipeKeyCardState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operaworkerlighttech_SwipeKeyCardState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operaworkerlighttech_SwipeKeyCardState_run(ScriptState *pSS) {
    typedef union {
        u32 flags;
        struct {
            u32 itemSequenceComplete : 1;
            u32 enablePanicResponse : 1;
        } bits;
    } LightTechControl;
    typedef struct {
        u32 inheritedFlags;
        u8 beforeRememberedState[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, idleState) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, lastVisualFlags)];
        const STATECONTROLLER *rememberedState;
        u8 beforeInheritedActionFlags[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, civFlags) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, approachSource)];
        u32 inheritedActionFlags;
        u8 beforeLocalControl[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, techFlags) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, warnedDress)];
        LightTechControl control;
        u8 beforeSwipeItem[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, swipeItem) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, itemDestination)];
        REF swipeItem;
        REF swipeWaypoint;
        u8 beforeTelecomItem[SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, lightItem) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, techArea)];
        REF telecomItem;
        anim fixTelecom;
        anim scratchHead;
        anim swipeKeyCard;
        u8 tailPadding[sizeof(M03_M03_Operaworkerlighttech_Variables) - SC_MEMBER_OFFSET(M03_M03_Operaworkerlighttech_Variables, unknown2BA)];
    } LightTechVariables;
    typedef char check_light_tech_variables[(sizeof(void *) != 4 ||
                                                sizeof(LightTechVariables) == 0x2bc)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        volatile REF waypoint;
        v3 direction;
        v3 position;
    } LightTechRunFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *callback;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 fromFrame;
        f32 landingFrame;
        f32 speed;
        f32 toFrame;
        const FUNCTIONCONTROLLER *afterPlayback;
        anim clip;
        u8 padding[2];
        v3 direction;
        v3 position;
    } SwipeAnimationArguments;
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
    typedef char check_light_tech_frames[(sizeof(void *) != 4 ||
                                             (sizeof(LightTechRunFrame) == 0x34 && sizeof(WaypointArguments) == 0x24 &&
                                                 sizeof(SwipeAnimationArguments) == 0x48 && sizeof(IdleArguments) == 0x1c &&
                                                 sizeof(UpperBodyArguments) == 0x18))
            ? 1
            : -1];
    enum { ItemSequenceComplete = 1,
        SwipePlaybackMode = 1,
        RelaxedIdleMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile LightTechRunFrame *vframe = (volatile LightTechRunFrame *)pFrame;
    LightTechVariables *variables = (LightTechVariables *)pSS->m_pScriptVariables;
    LightTechRunFrame *run = (LightTechRunFrame *)pFrame;
    LocalVarEntry *child;
    REF item;
    v3 *direction;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(SwipeAnimationArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SwipeAnimationArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operaworkerlighttech_PutHeldItemsInPocket_fc);
        return SC_CONTINUE;
    case 2: {
        volatile WaypointArguments *arguments = (volatile WaypointArguments *)pFrame->m_pNextVariables;
        arguments->waypoint = variables->swipeWaypoint;
        arguments->callback = NULL;
        arguments->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        direction = &run->direction;
        vframe->result =
            ((const volatile WaypointArguments *)pFrame->m_pNextVariables)->result;
        run->waypoint = variables->swipeWaypoint;
        ScriptImports.Zgeom__Getposdir(run->waypoint, &run->position, direction);
        ScriptImports.Math__Vneg(direction);
        vframe->direction.y = 0.0f;
        item = variables->swipeItem;
        if (item != 0 && ScriptImports.Item__Getowner(item) == pSS->m_rThis) {
        case 4:
        case 5:
        case 7:
            if (ScriptImports.Zhm3Actor__Pullitemfromrightpocket(pSS->m_rThis, variables->swipeItem) == 0) {
                if (__ob_rt_check_timeout(pSS, 6)) {
                    return 0.0f;
                }
            case 6:
                pFrame->m_lFunctionIndex = 7;
                return 0.2f;
            }
        }
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 1.1f;
    case 9: {
        volatile SwipeAnimationArguments *arguments = (volatile SwipeAnimationArguments *)pFrame->m_pNextVariables;
        arguments->clip = variables->swipeKeyCard;
        arguments->position = vframe->position;
        arguments->direction = vframe->direction;
        arguments->landingFrame = 6.0f;
        arguments->toFrame = 15.0f;
        arguments->fromFrame = 30.0f;
        arguments->speed = 1.0f;
        arguments->mode = SwipePlaybackMode;
        arguments->afterPlayback = NULL;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile IdleArguments *arguments = (volatile IdleArguments *)pFrame->m_pNextVariables;
        arguments->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        arguments->mode = RelaxedIdleMode;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 11:
        pFrame->m_lFunctionIndex = 12;
        return 1.0f;
    case 12: {
        volatile UpperBodyArguments *arguments = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        arguments->clip = variables->scratchHead;
        arguments->mirror = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 13:
        __ob_rt_call(pSS, pFrame, 14, &M03_M03_Operaworkerlighttech_PutHeldItemsInPocket_fc);
        return SC_CONTINUE;
    case 14: {
        volatile IdleArguments *arguments = (volatile IdleArguments *)pFrame->m_pNextVariables;
        arguments->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        arguments->mode = RelaxedIdleMode;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 15:
        pFrame->m_lFunctionIndex = 16;
        return 2.0f;
    case 16:
        if (!(variables->control.flags & ItemSequenceComplete)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target =
                &M03_M03_Operaworkerlighttech_PickUpSwipeItemState;
            __ob_rt_call_state(pSS, pFrame, 17, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 17:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 18, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 18:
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
f32 M03_M03_Operaworkerlighttech_ToiletProblemState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaworkerlighttech_Variables *pScriptVariables;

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

f32 M03_M03_Operaworkerlighttech_SayToiletProblemComplaint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Operaworkerlighttech_SayToiletProblemComplaint_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operaworkerlighttech_SayToiletProblemComplaint_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            vframe->roll = 2.0f * ScriptImports.Engine__Random();
            if (vframe->roll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/LightTechnicianToiletProblem/M03_LTTP_01Carpenter");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/LightTechnicianToiletProblem/M03_LTTP_01Carpenter");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operaworkerlighttech_ToiletProblemState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile ScriptArgumentWord moveResult;
        volatile REF pointCopy;
        v3 workDir;
        v3 workPos;
    } LightTechState6Frame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        FlagBits8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 blendIn;
        f32 blendOut;
        f32 speed;
        f32 startTime;
        sptr extra;
        anim clip;
        u8 pad2e[2];
        v3 direction;
        v3 position;
    } AlignedAnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15;
        anim clip;
    } UpperAnimArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Operaworkerlighttech_Variables *vars = pSS->m_pScriptVariables;
    LightTechState6Frame *frame = (LightTechState6Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operaworkerlighttech_PutHeldItemsInPocket_fc);
        return SC_CONTINUE;
    case 2: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->workPoint;
        move->callback = NULL;
        move->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->moveResult = ((const volatile MoveArguments *)pFrame->m_pNextVariables)->result;
        frame->pointCopy = vars->workPoint;
        ScriptImports.Zgeom__Getposdir(frame->pointCopy, &frame->workPos, &frame->workDir);
        ScriptImports.Math__Vneg(&frame->workDir);
        if (vars->lightItem != 0) {
            REF owner = ScriptImports.Item__Getowner(vars->lightItem);
            if (owner == pSS->m_rThis && ScriptImports.Item__Getrhanditem(owner) != vars->lightItem) {
            case 4:
            case 5:
            case 7:
                if (ScriptImports.Zhm3Actor__Pullitemfromrightpocket(pSS->m_rThis, vars->lightItem) != 0) {
                    goto play_repair;
                }
                if (__ob_rt_check_timeout(pSS, 6)) {
                    return 0.0f;
                }
            case 6:
                pFrame->m_lFunctionIndex = 7;
                return 0.2f;
            }
        }
    case 8:
play_repair:
        {
            volatile AlignedAnimArguments *args = (volatile AlignedAnimArguments *)pFrame->m_pNextVariables;
            args->clip = vars->repairClip;
            args->position = *(const volatile v3 *)&frame->workPos;
            args->direction = *(const volatile v3 *)&frame->workDir;
            args->blendOut = -1.0f;
            args->startTime = 0.0f;
            args->blendIn = -1.0f;
            args->speed = 1.0f;
            args->mode = ANIMCON_StopMatching;
            args->extra = 0;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M03_M03_Operaworkerlighttech_SayToiletProblemComplaint_fc);
        return SC_CONTINUE;
    case 10: {
        volatile PlayAnimArguments *args = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        args->clip = vars->repairClip;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile PlayAnimArguments *args = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        args->clip = vars->repairClip;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 12: {
        volatile PlayAnimArguments *args = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        args->clip = vars->repairClip;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 13:
        __ob_rt_call(pSS, pFrame, 14, &M03_M03_Operaworkerlighttech_PutHeldItemsInPocket_fc);
        return SC_CONTINUE;
    case 14: {
        volatile PlayAnimArguments *args = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        args->clip = *(const u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 15:
        pFrame->m_lFunctionIndex = 16;
        return 1.0f;
    case 16: {
        volatile UpperAnimArguments *args = (volatile UpperAnimArguments *)pFrame->m_pNextVariables;
        args->clip = vars->scratchHead;
        args->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 17:
        pFrame->m_lFunctionIndex = 18;
        return 2.0f;
    case 18:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 19, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 19:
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
