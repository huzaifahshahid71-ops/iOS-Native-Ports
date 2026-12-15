#include "openblood/decompiled.h"
#include "M08_Basewaiter.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "M08_Foodcyclecontroller.h"
#include "module-support.h"

#define M08_M08_BUFFETWAITER_VARIABLES \
    M08_BASEWAITER_VARIABLES \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    destinationWaypoint; \
    REF serviceAction; \
    REF platePickupPoint; \
    REF replacementPickupPoint; \
    REF plate; \
    REF foodController; \
    REF importedRef2AC; \
    REF importedRef2B0; \
    REF foodCycle; \
    anim pickUpClip; \
    anim burgerPlateUpAnim;

typedef struct {
    M08_M08_BUFFETWAITER_VARIABLES
} M08_M08_Buffetwaiter_Variables;
typedef char check_m08_m08_buffetwaiter_variables[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF item;
    REF claimedItem;
} M08_M08_Buffetwaiter_ClaimLastInterestItem_Frame;
typedef char check_m08_m08_buffetwaiter_claimlastinterestitem_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_ClaimLastInterestItem_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)requestedState;
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)returnState;
} M08_M08_Buffetwaiter_HideActionForRequestedState_Frame;
typedef char check_m08_m08_buffetwaiter_hideactionforrequestedstate_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_HideActionForRequestedState_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 end;
    f32 land;
    f32 speed;
    f32 start;
    s32 pickupPoint;
    u16 burgerPlateUpAnim;
    u8 unknown2E[2];
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    u32 positionSource;
    v3 position;
} M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame;
typedef char check_m08_m08_buffetwaiter_playanimationalignedtotarget_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 action;
} M08_M08_Buffetwaiter_ShowActionForState_Frame;
typedef char check_m08_m08_buffetwaiter_showactionforstate_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_ShowActionForState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF plate;
    REF pickupPoint;
    u8 attachFlags;
    u8 unknown1D[3];
    s32 metakeyframenr;
} M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame;
typedef char check_m08_m08_buffetwaiter_pickupburgerplate_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 existingTray;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF plate;
    REF placePoint;
    u8 results;
    u8 unknown21[3];
    REF placedPlate;
} M08_M08_Buffetwaiter_PlacePlate_Frame;
typedef char check_m08_m08_buffetwaiter_placeplate_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_PlacePlate_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF tray;
    REF burger;
} M08_M08_Buffetwaiter_RecycleBurgerTray_Frame;
typedef char check_m08_m08_buffetwaiter_recycleburgertray_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_RecycleBurgerTray_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF burger;
    REF plate;
    u8 unknown1C[4];
} M08_M08_Buffetwaiter_WalkToBuffetState_run_Frame;
typedef char check_m08_m08_buffetwaiter_walktobuffetstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_WalkToBuffetState_run_Frame) == 0x20) ? 1 : -1];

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
    REF existingTray;
    u8 unknown1C[4];
} M08_M08_Buffetwaiter_PlacePlateState_run_Frame;
typedef char check_m08_m08_buffetwaiter_placeplatestate_run_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_PlacePlateState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M08_M08_Buffetwaiter_ReturnToBuffetState_run_Frame;
typedef char check_m08_m08_buffetwaiter_returntobuffetstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_ReturnToBuffetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF plate;
    u8 unknown18[4];
} M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_Frame;
typedef char check_m08_m08_buffetwaiter_pickupburgerplatestate_run_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF plate;
    REF replacementPlate;
    u8 unknown1C[4];
} M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_Frame;
typedef char check_m08_m08_buffetwaiter_pickupreplacementplatestate_run_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_Frame;
typedef char check_m08_m08_buffetwaiter_recycleburgertraystate_run_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M08_Basewaiter_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M08_Basewaiter;
extern const STATECONTROLLER M08_Basewaiter_root;
extern const FUNCTIONCONTROLLER M08_ReturnFoodItemToStock_fc;
extern const FUNCTIONCONTROLLER M08_GetBurgerInElevatorSlot_fc;
extern const FUNCTIONCONTROLLER M08_GetElevatorContainer_fc;
extern const FUNCTIONCONTROLLER M08_SetTrackedItem_fc;
void M08_Basewaiter_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTray_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_ClaimLastInterestItem_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_HideActionForRequestedState_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_ShowActionForState_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_WalkToBuffetState_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_WalkToBuffetState_run_fc;
const STATECONTROLLER M08_M08_Buffetwaiter_WalkToBuffetState;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PlacePlateState_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PlacePlateState_run_fc;
const STATECONTROLLER M08_M08_Buffetwaiter_PlacePlateState;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_root_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_ReturnToBuffetState_run_fc;
const STATECONTROLLER M08_M08_Buffetwaiter_ReturnToBuffetState;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlateState_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlateState_destroy_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_fc;
const STATECONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlateState;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpReplacementPlateState_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpReplacementPlateState_destroy_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_fc;
const STATECONTROLLER M08_M08_Buffetwaiter_PickUpReplacementPlateState;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlate_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PlacePlate_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_root_run_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTrayState_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTrayState_destroy_fc;
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_fc;
const STATECONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTrayState;
const STATECONTROLLER M08_M08_Buffetwaiter_root;
f32 M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_RecycleBurgerTray(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_ClaimLastInterestItem(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_HideActionForRequestedState(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_ShowActionForState(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_WalkToBuffetState_enter(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_WalkToBuffetState_run(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_PlacePlateState_enter(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_PlacePlateState_run(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_root_enter(ScriptState *pSS);
void M08_M08_Buffetwaiter_Imports(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_ReturnToBuffetState_run(ScriptState *pSS);
void M08_M08_Buffetwaiter_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Buffetwaiter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_M08_Buffetwaiter_PickUpBurgerPlateState_enter(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_PickUpBurgerPlateState_destroy(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_PickUpBurgerPlateState_run(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_PickUpReplacementPlateState_enter(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_PickUpReplacementPlateState_destroy(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_PickUpReplacementPlateState_run(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_PickUpBurgerPlate(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_PlacePlate(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_root_run(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_RecycleBurgerTrayState_enter(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_RecycleBurgerTrayState_destroy(ScriptState *pSS);
f32 M08_M08_Buffetwaiter_RecycleBurgerTrayState_run(ScriptState *pSS);
void M08_M08_Buffetwaiter_StaticImports(ScriptState *pSS);
void M08_M08_Buffetwaiter_Initialize(void);
void M08_M08_Buffetwaiter_UnpackResources(ScriptState *pSS);
void M08_M08_Buffetwaiter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_M08_Buffetwaiter_functions[] = {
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
    &M08_M08_Buffetwaiter_PickUpBurgerPlate_fc,
};
static const STATECONTROLLER *const M08_M08_Buffetwaiter_virtual_states[] = {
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
    &M08_M08_Buffetwaiter_PickUpReplacementPlateState,
    &M08_M08_Buffetwaiter_WalkToBuffetState,
    &M08_M08_Buffetwaiter_RecycleBurgerTrayState,
};
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_fc = { M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget, sizeof(M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame, directionX), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTray_fc = { M08_M08_Buffetwaiter_RecycleBurgerTray, sizeof(M08_M08_Buffetwaiter_RecycleBurgerTray_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_RecycleBurgerTray_Frame, burger), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_ClaimLastInterestItem_fc = { M08_M08_Buffetwaiter_ClaimLastInterestItem, sizeof(M08_M08_Buffetwaiter_ClaimLastInterestItem_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_ClaimLastInterestItem_Frame, claimedItem), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_HideActionForRequestedState_fc = { M08_M08_Buffetwaiter_HideActionForRequestedState, sizeof(M08_M08_Buffetwaiter_HideActionForRequestedState_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_ShowActionForState_fc = { M08_M08_Buffetwaiter_ShowActionForState, sizeof(M08_M08_Buffetwaiter_ShowActionForState_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_WalkToBuffetState_enter_fc = { M08_M08_Buffetwaiter_WalkToBuffetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_WalkToBuffetState_run_fc = { M08_M08_Buffetwaiter_WalkToBuffetState_run, sizeof(M08_M08_Buffetwaiter_WalkToBuffetState_run_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_WalkToBuffetState_run_Frame, burger), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PlacePlateState_enter_fc = { M08_M08_Buffetwaiter_PlacePlateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PlacePlateState_run_fc = { M08_M08_Buffetwaiter_PlacePlateState_run, sizeof(M08_M08_Buffetwaiter_PlacePlateState_run_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_PlacePlateState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_root_enter_fc = { M08_M08_Buffetwaiter_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_ReturnToBuffetState_run_fc = { M08_M08_Buffetwaiter_ReturnToBuffetState_run, sizeof(M08_M08_Buffetwaiter_ReturnToBuffetState_run_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_ReturnToBuffetState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlateState_enter_fc = { M08_M08_Buffetwaiter_PickUpBurgerPlateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlateState_destroy_fc = { M08_M08_Buffetwaiter_PickUpBurgerPlateState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_fc = { M08_M08_Buffetwaiter_PickUpBurgerPlateState_run, sizeof(M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_Frame, plate), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpReplacementPlateState_enter_fc = { M08_M08_Buffetwaiter_PickUpReplacementPlateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpReplacementPlateState_destroy_fc = { M08_M08_Buffetwaiter_PickUpReplacementPlateState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_fc = { M08_M08_Buffetwaiter_PickUpReplacementPlateState_run, sizeof(M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_Frame, plate), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlate_fc = { M08_M08_Buffetwaiter_PickUpBurgerPlate, sizeof(M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame, attachFlags), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_PlacePlate_fc = { M08_M08_Buffetwaiter_PlacePlate, sizeof(M08_M08_Buffetwaiter_PlacePlate_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_PlacePlate_Frame, results), 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_root_run_fc = { M08_M08_Buffetwaiter_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTrayState_enter_fc = { M08_M08_Buffetwaiter_RecycleBurgerTrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTrayState_destroy_fc = { M08_M08_Buffetwaiter_RecycleBurgerTrayState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_fc = { M08_M08_Buffetwaiter_RecycleBurgerTrayState_run, sizeof(M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_Frame), SC_LOCALS_SIZE(M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_Frame, unknown14), 0 };
const STATECONTROLLER M08_M08_Buffetwaiter_root = { &M08_M08_Buffetwaiter_root_run_fc, &M08_M08_Buffetwaiter_root_enter_fc, 0, 0, M08_M08_Buffetwaiter_functions, 1, 6, &M08_Basewaiter_root, 0 };
const STATECONTROLLER M08_M08_Buffetwaiter_WalkToBuffetState = { &M08_M08_Buffetwaiter_WalkToBuffetState_run_fc, &M08_M08_Buffetwaiter_WalkToBuffetState_enter_fc, 0, 0, M08_M08_Buffetwaiter_functions, 2, 6, &M08_M08_Buffetwaiter_root, 0 };
const STATECONTROLLER M08_M08_Buffetwaiter_PlacePlateState = { &M08_M08_Buffetwaiter_PlacePlateState_run_fc, &M08_M08_Buffetwaiter_PlacePlateState_enter_fc, 0, 0, M08_M08_Buffetwaiter_functions, 2, 6, &M08_M08_Buffetwaiter_root, 0 };
const STATECONTROLLER M08_M08_Buffetwaiter_ReturnToBuffetState = { &M08_M08_Buffetwaiter_ReturnToBuffetState_run_fc, 0, 0, 0, M08_M08_Buffetwaiter_functions, 2, 6, &M08_M08_Buffetwaiter_root, 0 };
const STATECONTROLLER M08_M08_Buffetwaiter_PickUpBurgerPlateState = { &M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_fc, &M08_M08_Buffetwaiter_PickUpBurgerPlateState_enter_fc, &M08_M08_Buffetwaiter_PickUpBurgerPlateState_destroy_fc, 0, M08_M08_Buffetwaiter_functions, 2, 6, &M08_M08_Buffetwaiter_root, 0 };
const STATECONTROLLER M08_M08_Buffetwaiter_PickUpReplacementPlateState = { &M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_fc, &M08_M08_Buffetwaiter_PickUpReplacementPlateState_enter_fc, &M08_M08_Buffetwaiter_PickUpReplacementPlateState_destroy_fc, 0, M08_M08_Buffetwaiter_functions, 2, 6, &M08_M08_Buffetwaiter_root, 0 };
const STATECONTROLLER M08_M08_Buffetwaiter_RecycleBurgerTrayState = { &M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_fc, &M08_M08_Buffetwaiter_RecycleBurgerTrayState_enter_fc, &M08_M08_Buffetwaiter_RecycleBurgerTrayState_destroy_fc, 0, M08_M08_Buffetwaiter_functions, 2, 6, &M08_M08_Buffetwaiter_root, 0 };
static const SCRIPTIMPORT M08_M08_Buffetwaiter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M08_M08_Buffetwaiter_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_M08_Buffetwaiter = {
    "M08_M08_Buffetwaiter",
    sizeof(M08_M08_Buffetwaiter_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M08_M08_Buffetwaiter_root,
    &__ob_script_M08_Basewaiter,
    M08_M08_Buffetwaiter_virtual_states,
    M08_M08_Buffetwaiter_ProcessMessage,
    M08_M08_Buffetwaiter_Initialize,
    M08_M08_Buffetwaiter_statics,
    M08_M08_Buffetwaiter_Imports,
    M08_M08_Buffetwaiter_StaticImports,
    M08_M08_Buffetwaiter_UnpackResources,
    M08_M08_Buffetwaiter_UnpackStaticResources,
    M08_M08_Buffetwaiter_properties
};

f32 M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *frame;
    volatile M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *vframe;
    s32 playbackId;
    u16 flags;
    v3 *position;
    v3 *direction;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *)pFrame;
    vframe = (volatile M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        position = &frame->position;
        direction = (v3 *)&frame->directionX;
        vframe->positionSource = vframe->pickupPoint;
        ScriptImports.Zgeom__Getposdir(vframe->positionSource, position, direction);
        pScriptVariables->playback = 0;
        vframe->directionX = -vframe->directionX;
        vframe->directionY = -vframe->directionY;
        vframe->directionZ = -vframe->directionZ;
        pScriptVariables->animationFinished = 0;
        playbackId = ScriptImports.Zlink__Playaniminterpolated(pSS->m_rThis, vframe->burgerPlateUpAnim, position, direction, vframe->land, vframe->start, vframe->end, vframe->speed, vframe->playbackMode);
        pScriptVariables->playback = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->status & BASEFUNC_STATUS_ANIMATION_FINISHED)) {
                flags = pSS->m_Flags;
                if (!(flags & SC_NO_MESSAGES)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 2;
                        return SC_YIELD;
                    }
                }
            }
        }
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Buffetwaiter_RecycleBurgerTray(ScriptState *pSS) {
    struct FoodCycleVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Foodcyclecontroller_Variables, itemList)];
        REF trayList;
    };
    struct RecycleTrayFrame {
        LocalVarEntry header;
        REF tray;
        REF burger;
    };
    struct RecycleBurgerArgs {
        LocalVarEntry header;
        REF burger;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct FoodCycleVars) == 0x2C ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RecycleTrayFrame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M08_M08_Buffetwaiter_Variables *vars = pSS->m_pScriptVariables;
    M08_M08_Buffetwaiter_RecycleBurgerTray_Frame *frame = (M08_M08_Buffetwaiter_RecycleBurgerTray_Frame *)pFrame;
    volatile M08_M08_Buffetwaiter_RecycleBurgerTray_Frame *vframe = (volatile M08_M08_Buffetwaiter_RecycleBurgerTray_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_ReturnFoodItemToStock_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_ReturnFoodItemToStock_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
    case 2:
        if (ScriptImports.Item__Getitemincontainer(frame->tray, "Food_Burger_01") != 0) {
            frame->burger = ScriptImports.Item__Getitemincontainer(frame->tray, "Food_Burger_01");
            ScriptImports.Item__Removeitemfromcontainer(vframe->burger, frame->tray);
            ((struct RecycleBurgerArgs *)pFrame->m_pNextVariables)->burger = vframe->burger;
            __ob_rt_call(pSS, pFrame, 2, &M08_ReturnFoodItemToStock_fc);
            return SC_CONTINUE;
        }
        ScriptImports.Zlist__Add(((const struct FoodCycleVars *)vars)->trayList, vframe->tray);
        ScriptImports.Item__Hideitem(frame->tray);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_M08_Buffetwaiter_ClaimLastInterestItem(ScriptState *pSS) {
#if __GNUC__ == 3
#define BUFFET_MEMBER_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define BUFFET_MEMBER_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
#undef BUFFET_MEMBER_OFFSET

    LocalVarEntry *pFrame;
    M08_M08_Buffetwaiter_Variables *variables;
    M08_M08_Buffetwaiter_ClaimLastInterestItem_Frame *result;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    result = (M08_M08_Buffetwaiter_ClaimLastInterestItem_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        REF item;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        item = variables->lastInterestSource;
        if (item != 0) {
            result->claimedItem = item;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            variables->lastInterestSource = 0;
            result->item = result->claimedItem;
            break;
        }
        result->item = 0;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Buffetwaiter_HideActionForRequestedState(ScriptState *pSS) {
    typedef struct {
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *)requestedState;
        REF action;
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *)returnState;
    } BuffetAction;
    typedef struct {
        u8 beforeActions[SC_MEMBER_OFFSET(M08_Foodcyclecontroller_Variables, firstPickupKey)];
        BuffetAction first;
        BuffetAction second;
    } BuffetVariables;
    typedef struct {
        LocalVarEntry header;
        u8 handled;
        u8 padding[3];
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *volatile) requestedState;
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *)returnState;
    } ActionFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BuffetVariables *variables = pSS->m_pScriptVariables;
    ActionFrame *arguments = (ActionFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (arguments->requestedState == variables->first.requestedState) {
            SF.SendCommand(variables->first.action, MSG_actionhide, NULL, pSS->m_rThis);
            variables->first.returnState = arguments->returnState;
            arguments->handled = 1;
        } else {
            SC_POINTER_TYPED_WORD(const STATECONTROLLER *)secondState = variables->second.requestedState;
            if (arguments->requestedState == secondState) {
                SF.SendCommand(variables->second.action, MSG_actionhide, NULL, pSS->m_rThis);
                variables->second.returnState = arguments->returnState;
                arguments->handled = 1;
            } else {
                arguments->handled = 0;
            }
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}
f32 M08_M08_Buffetwaiter_ShowActionForState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M08_M08_Buffetwaiter_ShowActionForState_Frame *vframe;
    u32 commandTarget;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M08_M08_Buffetwaiter_ShowActionForState_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (vframe->action == pScriptVariables->lastVisualFlags) {
            *(s32 *)&pScriptVariables->moveSpeedMultiplier = 0;
            if (ScriptImports.Silevelcontrol__Isitemtemplateinhminventory((REF)pScriptVariables->objectInteraction)) {
                commandTarget = pScriptVariables->lastVisualKind;
show_action_prompt:
                SF.SendCommand(commandTarget, MSG_actionshow, NULL, pSS->m_rThis);
            }
        } else {
            if (vframe->action == *(s32 *)&pScriptVariables->lastHitmanSeen) {
                pScriptVariables->dress = 0;
                if (ScriptImports.Silevelcontrol__Isitemtemplateinhminventory((REF)pScriptVariables->objectInteraction)) {
                    commandTarget = *(u32 *)&pScriptVariables->lastInterestTime;
                    goto show_action_prompt;
                }
            }
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Buffetwaiter_WalkToBuffetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_M08_Buffetwaiter_WalkToBuffetState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M08_GetBurgerInElevatorSlot_Frame M08_GetBurgerInElevatorSlot;
    M08_GetElevatorContainer_Frame M08_GetElevatorContainer;
    ScriptStateTransitionFrame stateChange;
} M08_M08_Buffetwaiter_WalkToBuffetState_run_Children;

f32 M08_M08_Buffetwaiter_WalkToBuffetState_run(ScriptState *pSS) {
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        REF burger;
        REF plate;
        ApproachResult approachResult;
    } BuffetWaiterFrame;
    typedef struct {
        LocalVarEntry header;
        union {
            uptr plate;
            uptr burger;
            sptr tensionUpdateSeconds;
            ApproachResult approachResult;
        } result;
        union {
            REF serviceAction;
            REF pickupPoint;
            struct {
                u8 faceWaypoint : 1;
            } path;
        } request;
        union {
            uptr waypoint;
            const STATECONTROLLER *state;
        } destination;
        const FUNCTIONCONTROLLER *followUp;
    } BuffetWaiterArguments;
    typedef struct {
        LocalVarEntry header;
        union {
            REF plate;
            REF burger;
            s32 tensionUpdateSeconds;
            ApproachResult approachResult;
        } result;
        union {
            REF serviceAction;
            REF pickupPoint;
            struct {
                u8 faceWaypoint : 1;
            } path;
        } request;
        union {
            REF waypoint;
            const STATECONTROLLER *state;
        } destination;
        const FUNCTIONCONTROLLER *followUp;
    } GetBurgerInElevatorSlotArgs;

#if __GNUC__ == 3
#define BUFFET_MEMBER_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define BUFFET_MEMBER_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef char CheckArguments[(sizeof(void *) != 4 ||
                                    (BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, result) == 0x14 &&
                                        BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, request) == 0x18 &&
                                        BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, destination) == 0x1c &&
                                        BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, followUp) == 0x20))
            ? 1
            : -1];
    typedef char CheckFrame[(sizeof(void *) != 4 ||
                                (BUFFET_MEMBER_OFFSET(BuffetWaiterFrame, burger) == 0x14 &&
                                    BUFFET_MEMBER_OFFSET(BuffetWaiterFrame, plate) == 0x18 &&
                                    BUFFET_MEMBER_OFFSET(BuffetWaiterFrame, approachResult) == 0x1c))
            ? 1
            : -1];
#undef BUFFET_MEMBER_OFFSET

    LocalVarEntry *pFrame;
    BuffetWaiterFrame *runFrame;
    GetBurgerInElevatorSlotArgs *arguments;
    BuffetWaiterArguments *plateResult;
    LocalVarEntry *nextFrame;
    M08_M08_Buffetwaiter_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    runFrame = (BuffetWaiterFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(M08_M08_Buffetwaiter_WalkToBuffetState_run_Children));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Buffetwaiter_WalkToBuffetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)call;
            vargs->target = ((uptr)variables->destinationWaypoint);
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        BuffetWaiterArguments *call = (BuffetWaiterArguments *)pFrame->m_pNextVariables;
        runFrame->approachResult = ((ApproachResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)call)->result);
        ((volatile GetBurgerInElevatorSlotArgs *)call)->request.serviceAction = variables->serviceAction;
    }
        return __ob_rt_alien_call(pSS, variables->foodCycle, pFrame, 3, &M08_GetBurgerInElevatorSlot_fc);
    case 3:
        arguments = (GetBurgerInElevatorSlotArgs *)pFrame->m_pNextVariables;
        runFrame->burger = ((REF)((Alllevels_Basefunc_WalkToWaypoint_Frame *)arguments)->result);
        if (((volatile BuffetWaiterFrame *)runFrame)->burger == 0) {
            arguments->request.serviceAction = variables->serviceAction;
            return __ob_rt_alien_call(pSS, variables->foodCycle, pFrame, 4, &M08_GetElevatorContainer_fc);
        }
    case 5: {
        volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)call)->duration = 0;
    }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6: {
        volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)call)->duration = 0;
    }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        plateResult = (BuffetWaiterArguments *)pFrame->m_pNextVariables;
        runFrame->plate = ((REF)((Alllevels_Human_PlayStandAnimationByTension_Frame *)plateResult)->duration);
        if (((volatile BuffetWaiterFrame *)runFrame)->plate != 0) {
            plateResult->destination.state = &M08_M08_Buffetwaiter_PickUpBurgerPlateState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        plateResult->destination.state = &M08_M08_Buffetwaiter_PickUpReplacementPlateState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        ((BuffetWaiterArguments *)pFrame->m_pNextVariables)->destination.state = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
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

f32 M08_M08_Buffetwaiter_PlacePlateState_enter(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_M08_Buffetwaiter_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *child;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(variables->plate) == pSS->m_rThis) {
            variables->idleState = &M08_M08_Buffetwaiter_PlacePlateState;
        } else {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_M08_Buffetwaiter_ReturnToBuffetState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M08_GetElevatorContainer_Frame M08_GetElevatorContainer;
    M08_M08_Buffetwaiter_HideActionForRequestedState_Frame M08_M08_Buffetwaiter_HideActionForRequestedState;
    M08_M08_Buffetwaiter_PlacePlate_Frame M08_M08_Buffetwaiter_PlacePlate;
    ScriptStateTransitionFrame stateChange;
} M08_M08_Buffetwaiter_PlacePlateState_run_Children;

f32 M08_M08_Buffetwaiter_PlacePlateState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { WaiterMoveNone } WaiterMoveResult;
    struct BuffetWaiterVars {
        u8 pad_00[0x28];
        const STATECONTROLLER *returnState;
        u8 pad_2C[0x298 - 0x2C];
        REF buffetSlot;
        REF buffetPoint;
        u8 pad_2A0[4];
        REF tray;
        u8 pad_2A8[0xC];
        REF foodControllerSS;
    };
    struct BuffetWaiterState2Frame {
        LocalVarEntry header;
        u8 registerResult;
        u8 pad_15[3];
        REF existingTray;
        WaiterMoveResult moveResult;
    };
    struct MoveArgs {
        LocalVarEntry header;
        WaiterMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct ElevatorQueryArgs {
        LocalVarEntry header;
        REF result;
        REF slot;
    };
    struct PutDownTrayArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        REF tray;
        REF slot;
    };
    struct RegisterTrayArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF slot;
        REF tray;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BuffetWaiterVars) == 0x2B8 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BuffetWaiterState2Frame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_M08_Buffetwaiter_Variables *vars = pSS->m_pScriptVariables;
    struct BuffetWaiterState2Frame *frame = (struct BuffetWaiterState2Frame *)pFrame;
    volatile struct BuffetWaiterState2Frame *vframe = (volatile struct BuffetWaiterState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_M08_Buffetwaiter_PlacePlateState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Buffetwaiter_PlacePlateState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        move->target = vars->platePickupPoint;
        move->followUp = NULL;
        ((volatile FlagBits8 *)&move->flags)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF slot = vars->serviceAction;
        vframe->moveResult = ((struct MoveArgs *)pFrame->m_pNextVariables)->result;
        ((volatile struct ElevatorQueryArgs *)pFrame->m_pNextVariables)->slot = slot;
        return __ob_rt_alien_call(pSS, vars->foodCycle, pFrame, 3, &M08_GetElevatorContainer_fc);
    }
    case 3:
        frame->existingTray = *(REF *)&((M08_M08_Buffetwaiter_PlacePlate_Frame *)pFrame->m_pNextVariables)->existingTray;
        if (vframe->existingTray == 0) {
            volatile struct PutDownTrayArgs *put = (volatile struct PutDownTrayArgs *)pFrame->m_pNextVariables;
            put->tray = vars->plate;
            put->slot = vars->serviceAction;
            ((volatile FlagBits8 *)&put->flags)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &M08_M08_Buffetwaiter_PlacePlate_fc);
            return SC_CONTINUE;
        case 4: {
            volatile struct RegisterTrayArgs *reg = (volatile struct RegisterTrayArgs *)pFrame->m_pNextVariables;
            reg->slot = vars->serviceAction;
            reg->tray = vars->plate;
            return __ob_rt_alien_call(pSS, vars->foodCycle, pFrame, 5, &M08_M08_Buffetwaiter_HideActionForRequestedState_fc);
        }
        case 5:
            ((FlagBits8 *)&frame->registerResult)->b0 = ((M08_M08_Buffetwaiter_HideActionForRequestedState_Frame *)pFrame->m_pNextVariables)->result;
            vars->idleState = &Alllevels_Basefunc_FollowPathState;
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 6:
            goto done_placed;
        } else {
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_M08_Buffetwaiter_RecycleBurgerTrayState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 7:
            goto done_occupied;
        }
done_placed:
done_occupied:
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

f32 M08_M08_Buffetwaiter_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M08_Basewaiter_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->pickUpClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Burger_Plade_Down");
        pScriptVariables->burgerPlateUpAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Burger_Plate_Up");
        pScriptVariables->foodCycle = SF.FindScriptStateByRef(pScriptVariables->foodController, "m08.foodcyclecontroller");
        pScriptVariables->idleState = &M08_M08_Buffetwaiter_ReturnToBuffetState;
        pScriptVariables->plate = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_M08_Buffetwaiter_Imports(ScriptState *pSS) {
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M08_Basewaiter_Imports(pSS);
    SF.Input(&pScriptVariables->replacementPickupPoint, sizeof(pScriptVariables->replacementPickupPoint));
    SF.Input(&pScriptVariables->platePickupPoint, sizeof(pScriptVariables->platePickupPoint));
    SF.Input(&pScriptVariables->foodController, sizeof(pScriptVariables->foodController));
    SF.Input(&pScriptVariables->serviceAction, sizeof(pScriptVariables->serviceAction));
    SF.Input(&pScriptVariables->destinationWaypoint, sizeof(pScriptVariables->destinationWaypoint));
    SF.Input(&pScriptVariables->importedRef2AC, sizeof(pScriptVariables->importedRef2AC));
    SF.Input(&pScriptVariables->importedRef2B0, sizeof(pScriptVariables->importedRef2B0));
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M08_M08_Buffetwaiter_ReturnToBuffetState_run_Children;

f32 M08_M08_Buffetwaiter_ReturnToBuffetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_M08_Buffetwaiter_ReturnToBuffetState_run_Frame *frame;
    LocalVarEntry *child;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_M08_Buffetwaiter_ReturnToBuffetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_M08_Buffetwaiter_ReturnToBuffetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Buffetwaiter_ReturnToBuffetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->destinationWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_M08_Buffetwaiter_WalkToBuffetState;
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

void M08_M08_Buffetwaiter_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 0x2A) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M08_M08_Buffetwaiter_PickUpReplacementPlateState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    if (payload->event == 0x2B) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M08_M08_Buffetwaiter_WalkToBuffetState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M08_M08_Buffetwaiter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M08_M08_Buffetwaiter_on_waypointnotify(pSS, msg, pData);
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

f32 M08_M08_Buffetwaiter_PickUpBurgerPlateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_M08_Buffetwaiter_RecycleBurgerTrayState;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Buffetwaiter_PickUpBurgerPlateState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_M08_Buffetwaiter_ShowActionForState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Buffetwaiter_ShowActionForState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->plate) == pSS->m_rThis) {
            ((M08_M08_Buffetwaiter_ShowActionForState_Frame *)pFrame->m_pNextVariables)->action = pScriptVariables->serviceAction;
            return __ob_rt_alien_call(pSS, pScriptVariables->foodCycle, pFrame, 2U, &M08_M08_Buffetwaiter_ShowActionForState_fc);
        }
        break;
    case 2:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M08_GetElevatorContainer_Frame M08_GetElevatorContainer;
    M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame M08_M08_Buffetwaiter_PickUpBurgerPlate;
    ScriptStateTransitionFrame stateChange;
} M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_Children;

f32 M08_M08_Buffetwaiter_PickUpBurgerPlateState_run(ScriptState *pSS) {
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        REF plate;
        ApproachResult approachResult;
    } BuffetWaiterFrame;
    typedef struct {
        LocalVarEntry header;
        union {
            uptr plate;
            uptr burger;
            sptr tensionUpdateSeconds;
            ApproachResult approachResult;
        } result;
        union {
            REF serviceAction;
            REF pickupPoint;
            struct {
                u8 faceWaypoint : 1;
            } path;
        } request;
        union {
            uptr waypoint;
            const STATECONTROLLER *state;
        } destination;
        const FUNCTIONCONTROLLER *followUp;
    } BuffetWaiterArguments;

#if __GNUC__ == 3
#define BUFFET_MEMBER_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define BUFFET_MEMBER_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef char CheckArguments[(sizeof(void *) != 4 ||
                                    (BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, result) == 0x14 &&
                                        BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, request) == 0x18 &&
                                        BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, destination) == 0x1c &&
                                        BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, followUp) == 0x20))
            ? 1
            : -1];
    typedef char CheckFrame[(sizeof(void *) != 4 ||
                                (BUFFET_MEMBER_OFFSET(BuffetWaiterFrame, plate) == 0x14 &&
                                    BUFFET_MEMBER_OFFSET(BuffetWaiterFrame, approachResult) == 0x18))
            ? 1
            : -1];
#undef BUFFET_MEMBER_OFFSET

    LocalVarEntry *pFrame;
    volatile BuffetWaiterFrame *runFrame;
    BuffetWaiterArguments *arguments;
    LocalVarEntry *nextFrame;
    REF plate;
    M08_M08_Buffetwaiter_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    runFrame = (volatile BuffetWaiterFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_Children));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Buffetwaiter_PickUpBurgerPlateState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)call;
            vargs->target = variables->platePickupPoint;
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        runFrame->approachResult = ((ApproachResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        {
            volatile BuffetWaiterArguments *call = (BuffetWaiterArguments *)pFrame->m_pNextVariables;
            ((volatile M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame *)call)->pickupPoint = variables->serviceAction;
        }
        return __ob_rt_alien_call(pSS, variables->foodCycle, pFrame, 3U, &M08_GetElevatorContainer_fc);
    case 3:
        arguments = (BuffetWaiterArguments *)pFrame->m_pNextVariables;
        runFrame->plate = ((REF)((Alllevels_Basefunc_WalkToWaypoint_Frame *)arguments)->result);
        plate = runFrame->plate;
        variables->plate = plate;
        if (plate != 0) {
            {
                volatile M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame *vargs = (volatile M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame *)arguments;
                vargs->pickupPoint = variables->platePickupPoint;
                vargs->plate = variables->plate;
            }
            __ob_rt_call(pSS, pFrame, 4, &M08_M08_Buffetwaiter_PickUpBurgerPlate_fc);
            return SC_CONTINUE;
        }
    case 4: {
        volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
        call->destination.state = &M08_M08_Buffetwaiter_RecycleBurgerTrayState;
    }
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

f32 M08_M08_Buffetwaiter_PickUpReplacementPlateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_M08_Buffetwaiter_PickUpReplacementPlateState;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Buffetwaiter_PickUpReplacementPlateState_destroy(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF item;
    } ItemArguments;
    enum { ChildFrameSize = sizeof(M08_SetTrackedItem_Frame),
        Lock = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M08_M08_Buffetwaiter_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *child;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        REF owner = ScriptImports.Item__Getowner(variables->plate);
        if (owner != pSS->m_rThis) {
            ((ItemArguments *)pFrame->m_pNextVariables)->item = variables->plate;
            return __ob_rt_alien_call(pSS, variables->foodCycle, pFrame, 2, &M08_SetTrackedItem_fc);
        }
        ScriptImports.Zhm3Actor__Lockubanim(owner, Lock);
    }
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M08_M08_Buffetwaiter_ClaimLastInterestItem_Frame M08_M08_Buffetwaiter_ClaimLastInterestItem;
    M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame M08_M08_Buffetwaiter_PickUpBurgerPlate;
    ScriptStateTransitionFrame stateChange;
} M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_Children;

f32 M08_M08_Buffetwaiter_PickUpReplacementPlateState_run(ScriptState *pSS) {
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        REF plate;
        REF replacementPlate;
        ApproachResult approachResult;
    } BuffetWaiterFrame;
    typedef struct {
        LocalVarEntry header;
        union {
            uptr plate;
            uptr burger;
            sptr tensionUpdateSeconds;
            ApproachResult approachResult;
        } result;
        union {
            REF serviceAction;
            REF pickupPoint;
            struct {
                u8 faceWaypoint : 1;
            } path;
        } request;
        union {
            uptr waypoint;
            const STATECONTROLLER *state;
        } destination;
        const FUNCTIONCONTROLLER *followUp;
    } BuffetWaiterArguments;

#if __GNUC__ == 3
#define BUFFET_MEMBER_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define BUFFET_MEMBER_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef char CheckArguments[(sizeof(void *) != 4 ||
                                    (BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, result) == 0x14 &&
                                        BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, request) == 0x18 &&
                                        BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, destination) == 0x1c &&
                                        BUFFET_MEMBER_OFFSET(BuffetWaiterArguments, followUp) == 0x20))
            ? 1
            : -1];
    typedef char CheckFrame[(sizeof(void *) != 4 ||
                                (BUFFET_MEMBER_OFFSET(BuffetWaiterFrame, plate) == 0x14 &&
                                    BUFFET_MEMBER_OFFSET(BuffetWaiterFrame, replacementPlate) == 0x18 &&
                                    BUFFET_MEMBER_OFFSET(BuffetWaiterFrame, approachResult) == 0x1c))
            ? 1
            : -1];
#undef BUFFET_MEMBER_OFFSET

    LocalVarEntry *pFrame;
    BuffetWaiterFrame *runFrame;
    BuffetWaiterArguments *arguments;
    LocalVarEntry *nextFrame;
    REF plate;
    M08_M08_Buffetwaiter_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    runFrame = (BuffetWaiterFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_Children));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Buffetwaiter_PickUpReplacementPlateState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)call;
            vargs->target = variables->replacementPickupPoint;
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((volatile BuffetWaiterFrame *)runFrame)->approachResult = ((ApproachResult)((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        return __ob_rt_alien_call(pSS, variables->foodCycle, pFrame, 3, &M08_M08_Buffetwaiter_ClaimLastInterestItem_fc);
    case 3:
        arguments = (BuffetWaiterArguments *)pFrame->m_pNextVariables;
        runFrame->plate = ((REF)((Alllevels_Basefunc_WalkToWaypoint_Frame *)arguments)->result);
        plate = ((volatile BuffetWaiterFrame *)runFrame)->plate;
        variables->plate = plate;
        if (plate == 0) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)arguments)->duration = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
finish_pickup:
        if (variables->plate != 0) {
            {
                volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
                {
                    volatile M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame *vargs = (volatile M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame *)call;
                    vargs->pickupPoint = variables->replacementPickupPoint;
                    vargs->plate = variables->plate;
                }
            }
            __ob_rt_call(pSS, pFrame, 7, &M08_M08_Buffetwaiter_PickUpBurgerPlate_fc);
            return SC_CONTINUE;
        }
        {
            volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
            call->destination.state = &M08_M08_Buffetwaiter_ReturnToBuffetState;
        }
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4: {
        volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)call)->duration = 0;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        return __ob_rt_alien_call(pSS, variables->foodCycle, pFrame, 6, &M08_M08_Buffetwaiter_ClaimLastInterestItem_fc);
    case 6:
        ((volatile BuffetWaiterFrame *)runFrame)->replacementPlate = ((REF)((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration);
        variables->plate = ((volatile BuffetWaiterFrame *)runFrame)->replacementPlate;
        goto finish_pickup;
    case 7: {
        volatile BuffetWaiterArguments *call = (volatile BuffetWaiterArguments *)pFrame->m_pNextVariables;
        call->destination.state = &M08_M08_Buffetwaiter_PlacePlateState;
    }
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 9:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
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
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget;
} M08_M08_Buffetwaiter_PickUpBurgerPlate_Children;

f32 M08_M08_Buffetwaiter_PickUpBurgerPlate(ScriptState *pSS) {
    LocalVarEntry *next;
    M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *next2;
    volatile Alllevels_Human_AttachItemToLeftHand_Frame *next3;
    LocalVarEntry *pFrame;
    M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame *frame;
    const volatile M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame *vframe;
    LocalVarEntry *child;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame *)pFrame;
    vframe = (const volatile M08_M08_Buffetwaiter_PickUpBurgerPlate_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_M08_Buffetwaiter_PickUpBurgerPlate_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Buffetwaiter_PickUpBurgerPlate_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->burgerPlateUpAnim, eMeta_PICKUP);
        if (vframe->metakeyframenr == -1) {
            frame->metakeyframenr = 0xE;
        }
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        next2 = (M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *)pFrame->m_pNextVariables;
        {
            volatile M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *vargs = (volatile M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *)next2;
            vargs->burgerPlateUpAnim = (u16)pScriptVariables->burgerPlateUpAnim;
            vargs->pickupPoint = vframe->pickupPoint;
            vargs->land = 5.0f;
        }
        *(volatile s32 *)&next2->start = 0;
        {
            volatile M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *vargs = (volatile M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *)next2;
            vargs->end = (f32)vframe->metakeyframenr;
            vargs->speed = 1.0f;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 2, &M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_fc);
        return SC_CONTINUE;
    case 2:
        next3 = (volatile Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next3->actor = pSS->m_rThis;
        next3->item = vframe->plate;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        frame->attachFlags = (vframe->attachFlags & 0xFE) | (((Alllevels_Human_AttachItemToLeftHand_Frame *)next)->frameFlags & 1);
        {
            volatile M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *vargs = (volatile M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_Frame *)next;
            vargs->burgerPlateUpAnim = pScriptVariables->burgerPlateUpAnim;
            vargs->pickupPoint = vframe->pickupPoint;
            vargs->land = 0;
            vargs->start = (f32)vframe->metakeyframenr;
            vargs->end = -1.0f;
            vargs->speed = 1.0f;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &M08_M08_Buffetwaiter_PlayAnimationAlignedToTarget_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M08_M08_Buffetwaiter_PlacePlate_Children;

f32 M08_M08_Buffetwaiter_PlacePlate(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile u8 copyDirection : 1;
        volatile u8 : 7;
        volatile REF plate;
        volatile REF placePoint;
        u8 results;
        volatile REF placedPlate;
    } PlacePlateFrame;
    typedef char check_place_plate_frame[(sizeof(void *) != 4 || sizeof(PlacePlateFrame) == 0x28) ? 1 : -1];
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
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef struct {
        LocalVarEntry header;
        u8 attached : 1;
        u8 : 7;
        REF actor;
        REF item;
    } AttachArguments;
    enum { Turned = 1,
        Attached = 2 };
    enum { PlayOnce = 1 };
    enum { ChildFrameSize = sizeof(M08_M08_Buffetwaiter_PlacePlate_Children),
        CleanUp = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M08_M08_Buffetwaiter_Variables *variables = pSS->m_pScriptVariables;
    PlacePlateFrame *frame = (PlacePlateFrame *)pFrame;
    volatile PlacePlateFrame *vframe = (volatile PlacePlateFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = CleanUp;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = frame->placePoint;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2: {
        volatile AnimationArguments *animation;
        frame->results = (frame->results & ~Turned) |
            ((const volatile TurnArguments *)pFrame->m_pNextVariables)->turned;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        animation = (volatile AnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = variables->pickUpClip;
        animation->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile AttachArguments *attach = (volatile AttachArguments *)pFrame->m_pNextVariables;
        attach->actor = pSS->m_rThis;
        attach->item = frame->plate;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 4:
        vframe->results = (frame->results & ~Attached) |
            (((const volatile AttachArguments *)pFrame->m_pNextVariables)->attached * Attached);
        frame->placedPlate = frame->plate;
        if (frame->copyDirection) {
            ScriptImports.Zgeom__Copyobjectposdir(frame->placedPlate, frame->placePoint);
        } else {
            ScriptImports.Zgeom__Copyobjectpos(frame->placedPlate, frame->placePoint);
        }
        if (__ob_rt_check_timeout(pSS, CleanUp)) {
            return 0.0f;
        }
    case CleanUp:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_M08_Buffetwaiter_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_M08_Buffetwaiter_root_enter_fc);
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

f32 M08_M08_Buffetwaiter_RecycleBurgerTrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_M08_Buffetwaiter_RecycleBurgerTrayState;
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Buffetwaiter_RecycleBurgerTrayState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_M08_Buffetwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_M08_Buffetwaiter_RecycleBurgerTray_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Buffetwaiter_RecycleBurgerTray_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->plate) == 0) {
            ((M08_M08_Buffetwaiter_RecycleBurgerTray_Frame *)pFrame->m_pNextVariables)->tray = pScriptVariables->plate;
            return __ob_rt_alien_call(pSS, pScriptVariables->foodCycle, pFrame, 2U, &M08_M08_Buffetwaiter_RecycleBurgerTray_fc);
        }
cleanup_next_frame:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    case 2:
        pScriptVariables->plate = 0;
        goto cleanup_next_frame;
    }
    goto cleanup_next_frame;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    ScriptStateTransitionFrame stateChange;
} M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_Children;

f32 M08_M08_Buffetwaiter_RecycleBurgerTrayState_run(ScriptState *pSS) {
    typedef enum { WaiterMoveNone } WaiterMoveResult;
    struct BuffetWaiterVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_M08_Buffetwaiter_Variables, plate)];
        REF tray;
        u8 pad_2A8[SC_MEMBER_OFFSET(M08_M08_Buffetwaiter_Variables, importedRef2AC) - SC_MEMBER_OFFSET(M08_M08_Buffetwaiter_Variables, foodController)];
        REF dropSpot;
        REF kitchenPoint;
    };
    struct BuffetWaiterState6Frame {
        LocalVarEntry header;
        WaiterMoveResult moveResult;
    };
    struct MoveArgs {
        LocalVarEntry header;
        WaiterMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct DropTrayArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        REF item;
        REF destination;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BuffetWaiterVars) == 0x2B4 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BuffetWaiterState6Frame) == 0x18 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BuffetWaiterVars *vars = (const struct BuffetWaiterVars *)pSS->m_pScriptVariables;
    struct BuffetWaiterState6Frame *frame = (struct BuffetWaiterState6Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Buffetwaiter_RecycleBurgerTrayState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)move)->target = vars->kitchenPoint;
        move->followUp = NULL;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)move)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((WaiterMoveResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        if (ScriptImports.Item__Getowner(vars->tray) == pSS->m_rThis) {
            volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *drop = (volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *)pFrame->m_pNextVariables;
            drop->item = vars->tray;
            drop->destination = vars->dropSpot;
            drop->copyDirection = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
            return SC_CONTINUE;
        }
    case 3:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_M08_Buffetwaiter_PickUpReplacementPlateState;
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

void M08_M08_Buffetwaiter_StaticImports(ScriptState *pSS) {
}

void M08_M08_Buffetwaiter_Initialize(void) {
}

void M08_M08_Buffetwaiter_UnpackResources(ScriptState *pSS) {
}

void M08_M08_Buffetwaiter_UnpackStaticResources(ScriptState *pSS) {
}
