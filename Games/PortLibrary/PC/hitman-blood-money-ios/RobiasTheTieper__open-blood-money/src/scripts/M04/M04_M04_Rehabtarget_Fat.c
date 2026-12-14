#include "openblood/decompiled.h"
#include "M04_M04_Rehabtargetbase.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "M04_M04_Rehabtarget_Fat.h"

#define M04_M04_REHABTARGET_FAT_VARIABLES \
    M04_M04_REHABTARGETBASE_VARIABLES \
    union { \
        u32 gymFlags; \
        struct { \
            u8 weightDropped : 1; \
            u8 sessionStarted : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    u8 unknown314[24]; \
    REF weightObj; \
    REF importedRef330; \
    REF weightBench; \
    REF benchSeat; \
    REF benchAnimMarker; \
    REF benchApproachMarker; \
    v3 seatDirection; \
    v3 seatPosition;

typedef struct {
    M04_M04_REHABTARGET_FAT_VARIABLES
} M04_M04_Rehabtarget_Fat_Variables;
typedef char check_m04_m04_rehabtarget_fat_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Fat_Variables) == 0x35c) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    u8 unknown14[8];
} M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run_Frame;
typedef char check_m04_m04_rehabtarget_fat_drinksecretfloorstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run_Frame) == 0x1c) ? 1 : -1];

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
    u8 unknown18[4];
} M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run_Frame;
typedef char check_m04_m04_rehabtarget_fat_walktowaypointandactivatestate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[2];
    u8 unknown17;
} M04_M04_Rehabtarget_Fat_LiftWeightState_destroy_Frame;
typedef char check_m04_m04_rehabtarget_fat_liftweightstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Fat_LiftWeightState_destroy_Frame) == 0x18) ? 1 : -1];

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
    u8 unknown18[8];
    v3 benchDir;
    f32 x;
    f32 y;
    f32 z;
    v3 benchPos;
    u8 unknown44[12];
} M04_M04_Rehabtarget_Fat_LiftWeightState_run_Frame;
typedef char check_m04_m04_rehabtarget_fat_liftweightstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Fat_LiftWeightState_run_Frame) == 0x50) ? 1 : -1];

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
    u8 unknown18[4];
} M04_M04_Rehabtarget_Fat_RandomIdleState_run_Frame;
typedef char check_m04_m04_rehabtarget_fat_randomidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Fat_RandomIdleState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_root_enter_fc;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_CheckAtTherapist_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_fc;
extern const SCRIPTCREATOR __ob_script_M04_M04_Rehabtargetbase;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_root;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlaySeatedAnimation_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_F181_fc;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_SitDownState;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_WaitToMoveState;
void M04_M04_Rehabtargetbase_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DroppedWeightState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DroppedWeightState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DroppedWeightState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Fat_DroppedWeightState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Fat_DrinkSecretFloorState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_LiftWeightState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_LiftWeightState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_LiftWeightState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Fat_LiftWeightState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_RandomIdleState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_RandomIdleState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_RandomIdleState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Fat_RandomIdleState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_root_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Fat_root;
f32 M04_M04_Rehabtarget_Fat_DroppedWeightState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_DroppedWeightState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_DroppedWeightState_run(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_root_enter(ScriptState *pSS);
void M04_M04_Rehabtarget_Fat_Imports(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_LiftWeightState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_LiftWeightState_destroy(ScriptState *pSS);
void M04_M04_Rehabtarget_Fat_LiftWeightState_on_m04_dropweight(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtarget_Fat_LiftWeightState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Rehabtarget_Fat_LiftWeightState_run(ScriptState *pSS);
void M04_M04_Rehabtarget_Fat_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtarget_Fat_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Rehabtarget_Fat_RandomIdleState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_RandomIdleState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_RandomIdleState_run(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_root_run(ScriptState *pSS);
void M04_M04_Rehabtarget_Fat_StaticImports(ScriptState *pSS);
void M04_M04_Rehabtarget_Fat_Initialize(void);
void M04_M04_Rehabtarget_Fat_UnpackResources(ScriptState *pSS);
void M04_M04_Rehabtarget_Fat_UnpackStaticResources(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Rehabtarget_Fat_functions[] = {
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
    &M04_M04_Rehabtargetbase_ReactToDamageStatus_fc,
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
    &M04_M04_Rehabtargetbase_PlaySeatedAnimation_fc,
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
    &M04_M04_Rehabtargetbase_F181_fc,
    &M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc,
    &M04_M04_Rehabtargetbase_CheckAtTherapist_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_CopyActorToReference = 50
};
static const STATECONTROLLER *const M04_M04_Rehabtarget_Fat_virtual_states[] = {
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
    &M04_M04_Rehabtargetbase_SeekTherapistState,
    &M04_M04_Rehabtargetbase_SitDownState,
    &M04_M04_Rehabtarget_Fat_DroppedWeightState,
    &M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState,
};
enum {
    VState_DeadState = 3
};
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DroppedWeightState_enter_fc = { M04_M04_Rehabtarget_Fat_DroppedWeightState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DroppedWeightState_destroy_fc = { M04_M04_Rehabtarget_Fat_DroppedWeightState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DroppedWeightState_run_fc = { M04_M04_Rehabtarget_Fat_DroppedWeightState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_root_enter_fc = { M04_M04_Rehabtarget_Fat_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_enter_fc = { M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_destroy_fc = { M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run_fc = { M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run, sizeof(M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_enter_fc = { M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_destroy_fc = { M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run_fc = { M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run, sizeof(M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_LiftWeightState_enter_fc = { M04_M04_Rehabtarget_Fat_LiftWeightState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_LiftWeightState_destroy_fc = { M04_M04_Rehabtarget_Fat_LiftWeightState_destroy, sizeof(M04_M04_Rehabtarget_Fat_LiftWeightState_destroy_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Fat_LiftWeightState_destroy_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_LiftWeightState_run_fc = { M04_M04_Rehabtarget_Fat_LiftWeightState_run, sizeof(M04_M04_Rehabtarget_Fat_LiftWeightState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Fat_LiftWeightState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_RandomIdleState_enter_fc = { M04_M04_Rehabtarget_Fat_RandomIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_RandomIdleState_destroy_fc = { M04_M04_Rehabtarget_Fat_RandomIdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_RandomIdleState_run_fc = { M04_M04_Rehabtarget_Fat_RandomIdleState_run, sizeof(M04_M04_Rehabtarget_Fat_RandomIdleState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Fat_RandomIdleState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_root_run_fc = { M04_M04_Rehabtarget_Fat_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Fat_root = { &M04_M04_Rehabtarget_Fat_root_run_fc, &M04_M04_Rehabtarget_Fat_root_enter_fc, 0, 0, M04_M04_Rehabtarget_Fat_functions, 1, 6, &M04_M04_Rehabtargetbase_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Fat_DroppedWeightState = { &M04_M04_Rehabtarget_Fat_DroppedWeightState_run_fc, &M04_M04_Rehabtarget_Fat_DroppedWeightState_enter_fc, &M04_M04_Rehabtarget_Fat_DroppedWeightState_destroy_fc, 0, M04_M04_Rehabtarget_Fat_functions, 2, 6, &M04_M04_Rehabtarget_Fat_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Fat_DrinkSecretFloorState = { &M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run_fc, &M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_enter_fc, &M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_destroy_fc, 0, M04_M04_Rehabtarget_Fat_functions, 2, 6, &M04_M04_Rehabtarget_Fat_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState = { &M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run_fc, &M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_enter_fc, &M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_destroy_fc, 0, M04_M04_Rehabtarget_Fat_functions, 2, 6, &M04_M04_Rehabtarget_Fat_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Fat_LiftWeightState = { &M04_M04_Rehabtarget_Fat_LiftWeightState_run_fc, &M04_M04_Rehabtarget_Fat_LiftWeightState_enter_fc, &M04_M04_Rehabtarget_Fat_LiftWeightState_destroy_fc, M04_M04_Rehabtarget_Fat_LiftWeightState_messages, M04_M04_Rehabtarget_Fat_functions, 2, 6, &M04_M04_Rehabtarget_Fat_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Fat_RandomIdleState = { &M04_M04_Rehabtarget_Fat_RandomIdleState_run_fc, &M04_M04_Rehabtarget_Fat_RandomIdleState_enter_fc, &M04_M04_Rehabtarget_Fat_RandomIdleState_destroy_fc, 0, M04_M04_Rehabtarget_Fat_functions, 2, 6, &M04_M04_Rehabtarget_Fat_root, 0 };
static const SCRIPTIMPORT M04_M04_Rehabtarget_Fat_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Rehabtarget_Fat_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Rehabtarget_Fat = {
    "M04_M04_Rehabtarget_Fat",
    sizeof(M04_M04_Rehabtarget_Fat_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M04_M04_Rehabtarget_Fat_root,
    &__ob_script_M04_M04_Rehabtargetbase,
    M04_M04_Rehabtarget_Fat_virtual_states,
    M04_M04_Rehabtarget_Fat_ProcessMessage,
    M04_M04_Rehabtarget_Fat_Initialize,
    M04_M04_Rehabtarget_Fat_statics,
    M04_M04_Rehabtarget_Fat_Imports,
    M04_M04_Rehabtarget_Fat_StaticImports,
    M04_M04_Rehabtarget_Fat_UnpackResources,
    M04_M04_Rehabtarget_Fat_UnpackStaticResources,
    M04_M04_Rehabtarget_Fat_properties
};

f32 M04_M04_Rehabtarget_Fat_DroppedWeightState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Fat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->visionSuppressed = 1;
        pScriptVariables->hearingSuppressed = 1;
        pScriptVariables->upperBodyLocked = 1;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Fat_DroppedWeightState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Incaccidentkill(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Rehabtarget_Fat_DroppedWeightState_run_Children;

f32 M04_M04_Rehabtarget_Fat_DroppedWeightState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M04_M04_Rehabtarget_Fat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Rehabtarget_Fat_DroppedWeightState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Rehabtarget_Fat_DroppedWeightState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Disableragdollanddieanim(pSS->m_rThis);
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->animWeightDrop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Setleavebloodtrail(pSS->m_rThis, 0);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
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

f32 M04_M04_Rehabtarget_Fat_root_enter(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(LocalVarEntry) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Rehabtarget_Fat_Variables *variables = pSS->m_pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M04_M04_Rehabtargetbase_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->seekingTherapist = "M04/Oneliners/TargetToHMSeekingTherapist/M04_TTHMST_01RehabTargOne";
        variables->therapistGreeting = "M04/Oneliners/TargetToHMAsTherapist/M04_TTHMAT_01RehabTargOne";
        variables->monologue = "M04/Oneliners/TherapyMonologues/M04_TM_01RehabTargOne";
        variables->dissatisfaction = "M04/Oneliners/TherapyDissatisfaction/M04_TD_01RehabTargOne";
        variables->identification = "M04/Oneliners/TherapyHMIdentification/M04_THMID_01RehabTargOne";
        variables->weightDropped = 0;
        variables->sessionStarted = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Rehabtarget_Fat_Imports(ScriptState *pSS) {
    M04_M04_Rehabtarget_Fat_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M04_M04_Rehabtargetbase_Imports(pSS);
    SF.Input(&pScriptVariables->weightBench, sizeof(pScriptVariables->weightBench));
    SF.Input(&pScriptVariables->benchSeat, sizeof(pScriptVariables->benchSeat));
    SF.Input(&pScriptVariables->benchApproachMarker, sizeof(pScriptVariables->benchApproachMarker));
    SF.Input(&pScriptVariables->benchAnimMarker, sizeof(pScriptVariables->benchAnimMarker));
    SF.Input(&pScriptVariables->importedRef330, sizeof(pScriptVariables->importedRef330));
    SF.Input(&pScriptVariables->weightObj, sizeof(pScriptVariables->weightObj));
}

f32 M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_enter(ScriptState *pSS) {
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

f32 M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation;
} M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run_Children;

f32 M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run(ScriptState *pSS) {
    typedef volatile struct {
        LocalVarEntry header;
        u8 unknown[4];
        u8 runFollowUp : 1;
        u8 unknown2[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_layout[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
    } InteractionResult;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord benchApproachResult;
        ScriptArgumentWord returnApproachResult;
    } WorkoutFrame;
    typedef char check_workout_frame_layout[(sizeof(void *) != 4 || sizeof(WorkoutFrame) == 0x1C) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M04_M04_Rehabtarget_Fat_DrinkSecretFloorState_run_Children) };
    LocalVarEntry *pFrame;
    u16 frameSize = ChildFrameSize;
    const M04_M04_Rehabtarget_Fat_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    volatile WorkoutFrame *vframe = (volatile WorkoutFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->benchSeat;
        arguments->callback = NULL;
        arguments->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframe->benchApproachResult =
            ((const InteractionResult *)pFrame->m_pNextVariables)->result;
        {
            volatile M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame *args = (volatile M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame *)pFrame->m_pNextVariables;
            args->item = variables->weightBench;
            args->seat = variables->benchSeat;
            args->position = variables->seatPosition;
            args->direction = variables->seatDirection;
        }
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc);
        return SC_CONTINUE;
    case 3: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->currentWaypoint;
        arguments->callback = NULL;
        arguments->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        vframe->returnApproachResult =
            ((const InteractionResult *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pSS->m_rThis, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        } else {
            goto resume;
        }
    }
    return 0.0f;
}

f32 M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run_Children;

f32 M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct RehabFatVars {
        u8 pad_000[0x12C];
        REF currentWaypoint;
        u8 pad_130[0x1B4];
        anim lookMirrorAnim;
    };
    struct RehabFatState3Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        enum MoveResult moveResult;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 flag : 1;
        f32 tolerance;
        REF target;
    };
    struct AnimCallArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RehabFatVars) == 0x2E8 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RehabFatState3Frame) == 0x1C ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Rehabtarget_Fat_Variables *vars = pSS->m_pScriptVariables;
    struct RehabFatState3Frame *frame = (struct RehabFatState3Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->currentWaypoint;
        move->followUp = NULL;
        move->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((volatile struct RehabFatState3Frame *)pFrame)->moveResult = ((struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->target = vars->currentWaypoint;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->flag = 0;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    case 3: {
        struct TurnArgs *prev = (struct TurnArgs *)pFrame->m_pNextVariables;
        volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)prev;
        ((FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&prev->result)->b0;
        args->clip = vars->lookMirrorAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        REF self = pSS->m_rThis;
        SF.SendCommand(self, MSG_activate, NULL, self);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M04_M04_Rehabtarget_Fat_LiftWeightState_enter(ScriptState *pSS) {
    typedef struct {
        u8 beforeSessionFlags[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, rehabFlags)];
        u32 inSession : 1;
        u32 : 31;
        u8 beforeWeightPlacement[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, unknown314) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, lastTherapistCheck)];
        v3 weightDirection;
        v3 weightPosition;
        REF dropWeight;
    } FatTargetVariables;
    typedef char check_fat_target_layout[(sizeof(void *) != 4 || sizeof(FatTargetVariables) == 0x330) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    FatTargetVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->inSession = 1;
        SF.SendCommand(pSS->m_rThis, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
        case 2:
            SF.SendCommand(pSS->m_rThis, MSG_m04_protectwintergarden, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
            ScriptImports.Zgeom__Getposdir(variables->dropWeight, &variables->weightPosition, &variables->weightDirection);
            break;
        }
        return 0.0f;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Fat_LiftWeightState_destroy(ScriptState *pSS) {
    struct RehabFatDestroyVars {
        u32 baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, rehabFlags) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, lastVisualFlags)];
        u32 targetFlags;
        u8 pad_294[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, gymFlags) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, lastTherapistCheck)];
        u32 gymFlags;
        v3 weightDir;
        v3 weightPos;
        REF weightObj;
    };
    struct DestroyFrame {
        LocalVarEntry header;
        u8 flags;
    };
    struct DetachItemArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RehabFatDestroyVars) == 0x330 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct RehabFatDestroyVars *vars = (struct RehabFatDestroyVars *)pSS->m_pScriptVariables;
    volatile M04_M04_Rehabtarget_Fat_LiftWeightState_destroy_Frame *vframe = (volatile M04_M04_Rehabtarget_Fat_LiftWeightState_destroy_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(Alllevels_Human_DetachItemFromRightHand_Frame));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_DetachItemFromRightHand_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        REF owner;
        ScriptImports.Zhm3Actor__Setinterruptable(pSS->m_rThis, 1);
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 1);
        owner = ScriptImports.Item__Getowner(vars->weightObj);
        if (owner == pSS->m_rThis) {
            Alllevels_Human_DetachItemFromRightHand_Frame *detach = (Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables;
            detach->actor = owner;
            detach->item = vars->weightObj;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DetachItemFromRightHand_fc);
            return SC_CONTINUE;
        case 2:
            vframe->flags = (vframe->flags & 0xFEU) | (((struct DetachItemArgs *)pFrame->m_pNextVariables)->result & 1U);
        }
        if (!(vars->gymFlags & 1U)) {
            ScriptImports.Zgeom__Setposdir(vars->weightObj, &vars->weightPos, &vars->weightDir);
            SF.SendCommand(vars->weightObj, MSG_m04_hidedropweightaction, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
            ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
            vars->baseFlags &= ~0x10U;
        }
        vars->targetFlags &= ~1U;
        break;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Rehabtarget_Fat_LiftWeightState_on_m04_dropweight(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M04_M04_Rehabtarget_Fat_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->weightDropped = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Fat_DroppedWeightState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M04_M04_Rehabtarget_Fat_LiftWeightState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m04_dropweight:
        M04_M04_Rehabtarget_Fat_LiftWeightState_on_m04_dropweight(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
} M04_M04_Rehabtarget_Fat_LiftWeightState_run_Children;

f32 M04_M04_Rehabtarget_Fat_LiftWeightState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct RehabFatBenchVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, currentWaypoint) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, lastVisualFlags)];
        REF currentWaypoint;
        uptr pad_130;
        u8 pad_130Tail[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, animGetUpFront) - SC_MEMBER_END(M04_M04_Rehabtarget_Fat_Variables, infectionThread)];
        anim getUpAnim;
        u8 pad_2D4[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, liftWeightAnim) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, grumbleAnim)];
        anim liftWeightAnim;
        u8 pad_2D8[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, animSitDownFront) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, lookWatchAnim)];
        anim sitDownAnim;
        u8 pad_2EE[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, lieAnim) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, animListen01)];
        anim lieAnim;
        anim lieDownAnim;
        anim stopAnim;
        u8 pad_2FE[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, gymFlags) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, yawnAnim)];
        ScriptFlagWord gymFlags;
        v3 weightDir;
        v3 weightPos;
        REF weightObj;
        u8 pad_330[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, benchAnimMarker) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Fat_Variables, importedRef330)];
        REF benchAnimMarker;
        REF benchApproachMarker;
    };
    struct RehabFatBenchFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        enum MoveResult leaveMoveResult;
        enum MoveResult approachMoveResult;
        v3 benchDir;
        v3 approachDir;
        v3 benchPos;
        v3 approachPos;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct AnimCallArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct EventCamArgs {
        LocalVarEntry header;
        s32 type;
        f32 duration;
        REF subject;
        REF lookAt;
        s32 priority;
    };
    struct InterpAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 toFrame;
        f32 fromFrame;
        f32 speed;
        s32 startTime;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        u8 pad_2E[2];
        v3 dir;
        v3 pos;
    };
    struct ItemAttachArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RehabFatBenchVars) == 0x344 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RehabFatBenchFrame) == 0x50 ? 1 : -1];
    typedef char CheckInterp[sizeof(void *) != 4 || sizeof(struct InterpAnimArgs) == 0x48 ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Rehabtarget_Fat_LiftWeightState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct RehabFatBenchVars *vars = (struct RehabFatBenchVars *)pSS->m_pScriptVariables;
    struct RehabFatBenchFrame *frame = (struct RehabFatBenchFrame *)pFrame;
    volatile struct RehabFatBenchFrame *vframe = (volatile struct RehabFatBenchFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveObjArgs *move;
        ScriptImports.Zgeom__Getposdir(vars->benchAnimMarker, &frame->benchPos, &frame->benchDir);
        ScriptImports.Zgeom__Getposdir(vars->benchApproachMarker, &frame->approachPos, &frame->approachDir);
        vframe->approachDir.x = -vframe->approachDir.x;
        vframe->approachDir.y = -vframe->approachDir.y;
        vframe->approachDir.z = -vframe->approachDir.z;
        move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->benchApproachMarker;
        move->followUp = NULL;
        move->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct AnimCallArgs *args;
        frame->approachMoveResult = ((struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zhm3Actor__Setinterruptable(pSS->m_rThis, 0);
        vars->baseFlags.bits.b4 = 1;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 0);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, &frame->approachPos, &frame->approachDir);
        args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->sitDownAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->lieDownAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        if (!(vars->baseFlags.signedWord & 0x8000) && !(vars->gymFlags.signedWord & 2)) {
            volatile struct EventCamArgs *cam = (volatile struct EventCamArgs *)pFrame->m_pNextVariables;
            cam->lookAt = pSS->m_rThis;
            cam->priority = 3;
            cam->type = 1;
            cam->duration = 10.0f;
            cam->subject = pSS->m_rThis;
            __ob_rt_call_any(pSS, pFrame, 5, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
start_lift:
        {
            volatile struct InterpAnimArgs *interp = (volatile struct InterpAnimArgs *)pFrame->m_pNextVariables;
            interp->clip = vars->liftWeightAnim;
            interp->pos = vframe->benchPos;
            interp->dir = vframe->benchDir;
            interp->fromFrame = 46.0f;
            interp->startTime = 0;
            interp->toFrame = 46.0f;
            interp->speed = 1.0f;
            interp->mode = ANIMCON_StopMatching;
            interp->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 5:
        vars->gymFlags.bits.b1 = 1;
        goto start_lift;
    case 6: {
        volatile struct ItemAttachArgs *attach = (volatile struct ItemAttachArgs *)pFrame->m_pNextVariables;
        attach->actor = pSS->m_rThis;
        attach->item = vars->weightObj;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 7: {
        struct ItemAttachArgs *prev = (struct ItemAttachArgs *)pFrame->m_pNextVariables;
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)prev;
        ((FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&prev->result)->b0;
        playback->clip = vars->liftWeightAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 46.0f;
        playback->to = 675.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct ItemAttachArgs *detach = (volatile struct ItemAttachArgs *)pFrame->m_pNextVariables;
        detach->actor = pSS->m_rThis;
        detach->item = vars->weightObj;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 9:
        ((FlagBits8 *)&frame->flags)->b1 =
            ((volatile FlagBits8 *)&((struct ItemAttachArgs *)pFrame->m_pNextVariables)->result)->b0;
        ScriptImports.Zgeom__Setposdir(vars->weightObj, &vars->weightPos, &vars->weightDir);
        SF.SendCommand(vars->weightObj, MSG_m04_showdropweightaction, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->liftWeightAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 675.0f;
        playback->to = 741.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->lieAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 12: {
        volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->lieAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 13: {
        volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->lieAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 14: {
        volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->lieAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 15:
        SF.SendCommand(vars->weightObj, MSG_m04_hidedropweightaction, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 16)) {
            return 0.0f;
        }
    case 16: {
        volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->stopAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 17: {
        volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->getUpAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 18: {
        volatile struct MoveObjArgs *move;
        ScriptImports.Zhm3Actor__Setinterruptable(pSS->m_rThis, 1);
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
        vars->baseFlags.bits.b4 = 0;
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 1);
        move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->currentWaypoint;
        move->followUp = NULL;
        move->faceTarget = 0;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 19:
        vframe->leaveMoveResult = ((struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pSS->m_rThis, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 20)) {
            return 0.0f;
        }
    case 20:
        __ob_rt_call(pSS, pFrame, 21, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 21:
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

void M04_M04_Rehabtarget_Fat_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Fat_LiftWeightState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    if (payload->event == 2) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Fat_WalkToWaypointAndActivateState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    if (payload->event == 3) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Fat_DrinkSecretFloorState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    if (payload->event == 4) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Fat_RandomIdleState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_11:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_11;
        }
    }
    SF.Free(stateFrame);
}

void M04_M04_Rehabtarget_Fat_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M04_M04_Rehabtarget_Fat_on_waypointnotify(pSS, msg, pData);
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

f32 M04_M04_Rehabtarget_Fat_RandomIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Fat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->inSession = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Fat_RandomIdleState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Fat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->inSession = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_Frame M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation;
} M04_M04_Rehabtarget_Fat_RandomIdleState_run_Children;

f32 M04_M04_Rehabtarget_Fat_RandomIdleState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct RehabFatState5Vars {
        u8 pad_000[0x12C];
        REF currentWaypoint;
    };
    struct RehabFatState5Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        enum MoveResult moveResult;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 flag : 1;
        f32 tolerance;
        REF target;
    };
    struct WaitIdleArgs {
        LocalVarEntry header;
        f32 duration;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RehabFatState5Vars) == 0x130 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RehabFatState5Frame) == 0x1C ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Rehabtarget_Fat_RandomIdleState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Rehabtarget_Fat_Variables *vars = pSS->m_pScriptVariables;
    struct RehabFatState5Frame *frame = (struct RehabFatState5Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->currentWaypoint;
        move->followUp = NULL;
        move->faceTarget = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((volatile struct RehabFatState5Frame *)pFrame)->moveResult = ((struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->target = vars->currentWaypoint;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->flag = 0;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    case 3: {
        struct TurnArgs *prev = (struct TurnArgs *)pFrame->m_pNextVariables;
        struct WaitIdleArgs *wait = (struct WaitIdleArgs *)prev;
        ((FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&prev->result)->b0;
        wait->duration = 15.0f;
        __ob_rt_call(pSS, pFrame, 4, &M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_fc);
        return SC_CONTINUE;
    }
    case 4: {
        REF self = pSS->m_rThis;
        SF.SendCommand(self, MSG_activate, NULL, self);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M04_M04_Rehabtarget_Fat_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Rehabtarget_Fat_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Rehabtargetbase_WaitToMoveState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Rehabtarget_Fat_StaticImports(ScriptState *pSS) {
}

void M04_M04_Rehabtarget_Fat_Initialize(void) {
}

void M04_M04_Rehabtarget_Fat_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Rehabtarget_Fat_UnpackStaticResources(ScriptState *pSS) {
}

f32 M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation(ScriptState *pSS) {
    struct RehabFatIdleVars {
        u8 pad_000[0x2D4];
        anim grumbleAnim;
        u8 pad_2D6[0x2];
        anim lookWatchAnim;
        u8 pad_2DA[0x24];
        anim yawnAnim;
    };
    struct IdleLoopFrame {
        LocalVarEntry header;
        f32 duration;
        f32 startTime;
        f32 roll;
    };
    struct AnimCallArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RehabFatIdleVars) == 0x300 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct IdleLoopFrame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Rehabtarget_Fat_Variables *vars = pSS->m_pScriptVariables;
    M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_Frame *frame = (M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_Frame *)pFrame;
    volatile M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_Frame *vframe = (volatile M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = 10;
    }
    case 1:
        frame->startTime = ScriptImports.Engine__Gettime();
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
        if (!(ScriptImports.Engine__Gettime() >= vframe->startTime + vframe->duration)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            frame->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.1f) {
                if (vframe->roll < 0.1f) {
                    volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
                    args->clip = vars->grumbleAnim;
                    args->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                } else {
                    volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
                    args->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
            } else {
                if (vframe->roll < 0.3f) {
                    volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
                    args->clip = vars->yawnAnim;
                    args->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                } else {
                    volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
                    args->clip = vars->lookWatchAnim;
                    args->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
            }
        }
    case 9:
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        frame->startTime = 0.0f;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
