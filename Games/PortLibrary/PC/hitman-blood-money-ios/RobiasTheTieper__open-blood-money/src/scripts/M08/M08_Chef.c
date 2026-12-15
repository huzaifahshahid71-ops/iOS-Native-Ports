#include "openblood/decompiled.h"
#include "M08_Basewaiter.h"
#include "M08_Foodcyclecontroller.h"
#include "module-support.h"
#include "Alllevels/Civilian.h"

#define M08_CHEF_VARIABLES \
    M08_BASEWAITER_VARIABLES \
    union { \
        s32 chefFlags; \
        struct { \
            u8 mealSlipped : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF burgerTray; \
    REF counter; \
    REF foodController; \
    REF ovenObject; \
    REF importedRef2A8; \
    REF importedRef2AC; \
    REF importedRef2B0; \
    REF microwave; \
    REF importedRef2B8; \
    REF mealSpot; \
    REF ovenPoint; \
    REF pickupPoint; \
    REF microwaveWaypoint; \
    REF importedRef2CC; \
    REF importedRef2D0; \
    REF importedRef2D4; \
    REF importedRef2D8; \
    REF foodControllerSS; \
    anim burgerInMicroAnim; \
    anim removeBurger; \
    anim putDownClip; \
    anim burgerPlateUpAnim; \
    anim burgerWalkAnim; \
    anim cookAnim; \
    anim scratchHeadAnim; \
    anim leftAnim; \
    anim holdAnim; \
    u8 unknown2F2[2];

typedef struct {
    M08_CHEF_VARIABLES
} M08_Chef_Variables;
typedef char check_m08_chef_variables[(sizeof(void *) != 4 || sizeof(M08_Chef_Variables) == 0x2f4) ? 1 : -1];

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
} M08_Chef_PlayScriptUpperBodyAnimation_Frame;
typedef char check_m08_chef_playscriptupperbodyanimation_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_PlayScriptUpperBodyAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF preparedPlate;
    s32 portions;
    REF plate;
    REF food;
    u8 unknown24[12];
} M08_Chef_PreparePlate_Frame;
typedef char check_m08_chef_prepareplate_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_PreparePlate_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF item;
    REF spot;
    REF standPoint;
    u8 resultFlags;
    u8 unknown21[3];
    s32 putDownFrame;
    REF placedItem;
    REF facingPoint;
    v3 direction;
    v3 position;
} M08_Chef_PutDownItem_Frame;
typedef char check_m08_chef_putdownitem_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_PutDownItem_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 outcome;
    u8 unknown15[7];
} M08_Chef_PickUpBurgerTrayState_run_Frame;
typedef char check_m08_chef_pickupburgertraystate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_PickUpBurgerTrayState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pathResult;
} M08_Chef_ServeMealAtCounterState_run_Frame;
typedef char check_m08_chef_servemealatcounterstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_ServeMealAtCounterState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 unknown18;
    s32 unknown1C;
    s32 unknown20;
    REF createdTray;
    u8 unknown28[4];
} M08_Chef_PreparePlateState_run_Frame;
typedef char check_m08_chef_prepareplatestate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_PreparePlateState_run_Frame) == 0x2c) ? 1 : -1];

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
    u8 unknown18[4];
    f32 chaseDeadline;
    u8 unknown20[4];
} M08_Chef_ChaseHitmanState_run_Frame;
typedef char check_m08_chef_chasehitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_ChaseHitmanState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[12];
} M08_Chef_IdleAtCounterState_run_Frame;
typedef char check_m08_chef_idleatcounterstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_IdleAtCounterState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[12];
} M08_Chef_ShowBurgerTrayState_run_Frame;
typedef char check_m08_chef_showburgertraystate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_ShowBurgerTrayState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 count;
    s32 lastInterestSource;
} M08_Chef_DecideNextOrderState_enter_Frame;
typedef char check_m08_chef_decidenextorderstate_enter_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_DecideNextOrderState_enter_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 outcome;
    u8 unknown15[3];
    s32 pickupFrame;
    s32 startFrame;
    u8 unknown20[4];
    REF waypoint;
    v3 direction;
    v3 position;
} M08_Chef_FetchMealState_run_Frame;
typedef char check_m08_chef_fetchmealstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_FetchMealState_run_Frame) == 0x40) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M08_Basewaiter_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M08_Basewaiter;
extern const STATECONTROLLER M08_Basewaiter_root;
extern const FUNCTIONCONTROLLER M08_SetTrackedItem_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M08_Basewaiter_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_02;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M08_Chef_PlayScriptUpperBodyAnimation_fc;
const FUNCTIONCONTROLLER M08_Chef_state1_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_PreparePlateState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_PreparePlateState_run_fc;
const STATECONTROLLER M08_Chef_PreparePlateState;
const FUNCTIONCONTROLLER M08_Chef_ChaseHitmanState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_ChaseHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M08_Chef_ChaseHitmanState_run_fc;
const STATECONTROLLER M08_Chef_ChaseHitmanState;
const FUNCTIONCONTROLLER M08_Chef_IdleAtCounterState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_IdleAtCounterState_run_fc;
const STATECONTROLLER M08_Chef_IdleAtCounterState;
const FUNCTIONCONTROLLER M08_Chef_ShowBurgerTray_fc;
const FUNCTIONCONTROLLER M08_Chef_ShowBurgerTrayState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_ShowBurgerTrayState_run_fc;
const STATECONTROLLER M08_Chef_ShowBurgerTrayState;
const FUNCTIONCONTROLLER M08_Chef_DecideNextOrderState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_DecideNextOrderState_run_fc;
const STATECONTROLLER M08_Chef_DecideNextOrderState;
const FUNCTIONCONTROLLER M08_Chef_HeatMealInMicrowaveState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_HeatMealInMicrowaveState_run_fc;
const STATECONTROLLER M08_Chef_HeatMealInMicrowaveState;
const FUNCTIONCONTROLLER M08_Chef_FetchMealState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_FetchMealState_run_fc;
const STATECONTROLLER M08_Chef_FetchMealState;
const FUNCTIONCONTROLLER M08_Chef_StartFetchMealState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_StartFetchMealState_run_fc;
const STATECONTROLLER M08_Chef_StartFetchMealState;
const FUNCTIONCONTROLLER M08_Chef_PickUpBurgerTrayState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_PickUpBurgerTrayState_run_fc;
const STATECONTROLLER M08_Chef_PickUpBurgerTrayState;
const FUNCTIONCONTROLLER M08_Chef_ServeMealAtCounterState_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_ServeMealAtCounterState_destroy_fc;
const FUNCTIONCONTROLLER M08_Chef_ServeMealAtCounterState_run_fc;
const STATECONTROLLER M08_Chef_ServeMealAtCounterState;
const STATECONTROLLER M08_Chef_state1;
const FUNCTIONCONTROLLER M08_Chef_root_enter_fc;
const FUNCTIONCONTROLLER M08_Chef_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M08_Chef_EnterIdle_fc;
const FUNCTIONCONTROLLER M08_Chef_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M08_Chef_PutDownItem_fc;
const FUNCTIONCONTROLLER M08_Chef_root_run_fc;
const STATECONTROLLER M08_Chef_root;
const FUNCTIONCONTROLLER M08_Chef_CountItems_fc;
const FUNCTIONCONTROLLER M08_Chef_PreparePlate_fc;
const FUNCTIONCONTROLLER M08_Chef_GetLastInterestSource_fc;
f32 M08_Chef_PlayScriptUpperBodyAnimation(ScriptState *pSS);
f32 M08_Chef_state1_enter(ScriptState *pSS);
f32 M08_Chef_PreparePlateState_enter(ScriptState *pSS);
f32 M08_Chef_PreparePlateState_run(ScriptState *pSS);
f32 M08_Chef_ChaseHitmanState_enter(ScriptState *pSS);
f32 M08_Chef_ChaseHitmanState_destroy(ScriptState *pSS);
f32 M08_Chef_ChaseHitmanState_run(ScriptState *pSS);
f32 M08_Chef_IdleAtCounterState_enter(ScriptState *pSS);
f32 M08_Chef_IdleAtCounterState_run(ScriptState *pSS);
f32 M08_Chef_ShowBurgerTray(ScriptState *pSS);
f32 M08_Chef_ShowBurgerTrayState_enter(ScriptState *pSS);
void M08_Chef_ShowBurgerTrayState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Chef_ShowBurgerTrayState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Chef_ShowBurgerTrayState_run(ScriptState *pSS);
f32 M08_Chef_DecideNextOrderState_enter(ScriptState *pSS);
f32 M08_Chef_DecideNextOrderState_run(ScriptState *pSS);
f32 M08_Chef_HeatMealInMicrowaveState_enter(ScriptState *pSS);
f32 M08_Chef_HeatMealInMicrowaveState_run(ScriptState *pSS);
f32 M08_Chef_FetchMealState_enter(ScriptState *pSS);
f32 M08_Chef_FetchMealState_run(ScriptState *pSS);
f32 M08_Chef_StartFetchMealState_enter(ScriptState *pSS);
f32 M08_Chef_StartFetchMealState_run(ScriptState *pSS);
f32 M08_Chef_PickUpBurgerTrayState_enter(ScriptState *pSS);
f32 M08_Chef_PickUpBurgerTrayState_run(ScriptState *pSS);
f32 M08_Chef_ServeMealAtCounterState_enter(ScriptState *pSS);
f32 M08_Chef_ServeMealAtCounterState_destroy(ScriptState *pSS);
f32 M08_Chef_ServeMealAtCounterState_run(ScriptState *pSS);
f32 M08_Chef_root_enter(ScriptState *pSS);
void M08_Chef_Imports(ScriptState *pSS);
f32 M08_Chef_OnFleeStarted(ScriptState *pSS);
f32 M08_Chef_EnterIdle(ScriptState *pSS);
f32 M08_Chef_ReactToThreateningPerception(ScriptState *pSS);
f32 M08_Chef_PutDownItem(ScriptState *pSS);
f32 M08_Chef_root_run(ScriptState *pSS);
void M08_Chef_StaticImports(ScriptState *pSS);
void M08_Chef_Initialize(void);
void M08_Chef_UnpackResources(ScriptState *pSS);
void M08_Chef_UnpackStaticResources(ScriptState *pSS);
f32 M08_Chef_CountItems(ScriptState *pSS);
f32 M08_Chef_PreparePlate(ScriptState *pSS);
f32 M08_Chef_GetLastInterestSource(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_Chef_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M08_Chef_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &M08_Chef_ReactToThreateningPerception_fc,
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
    &M08_Chef_OnFleeStarted_fc,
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
enum {
    VSlot_SetAlertLevel = 0
};
static const STATECONTROLLER *const M08_Chef_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M08_Chef_PlayScriptUpperBodyAnimation_fc = { M08_Chef_PlayScriptUpperBodyAnimation, sizeof(M08_Chef_PlayScriptUpperBodyAnimation_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_state1_enter_fc = { M08_Chef_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_PreparePlateState_enter_fc = { M08_Chef_PreparePlateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_PreparePlateState_run_fc = { M08_Chef_PreparePlateState_run, sizeof(M08_Chef_PreparePlateState_run_Frame), SC_LOCALS_SIZE(M08_Chef_PreparePlateState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_Chef_ChaseHitmanState_enter_fc = { M08_Chef_ChaseHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_ChaseHitmanState_destroy_fc = { M08_Chef_ChaseHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_ChaseHitmanState_run_fc = { M08_Chef_ChaseHitmanState_run, sizeof(M08_Chef_ChaseHitmanState_run_Frame), SC_LOCALS_SIZE(M08_Chef_ChaseHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_Chef_IdleAtCounterState_enter_fc = { M08_Chef_IdleAtCounterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_IdleAtCounterState_run_fc = { M08_Chef_IdleAtCounterState_run, sizeof(M08_Chef_IdleAtCounterState_run_Frame), SC_LOCALS_SIZE(M08_Chef_IdleAtCounterState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M08_Chef_ShowBurgerTray_fc = { M08_Chef_ShowBurgerTray, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_ShowBurgerTrayState_enter_fc = { M08_Chef_ShowBurgerTrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_ShowBurgerTrayState_run_fc = { M08_Chef_ShowBurgerTrayState_run, sizeof(M08_Chef_ShowBurgerTrayState_run_Frame), SC_LOCALS_SIZE(M08_Chef_ShowBurgerTrayState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M08_Chef_DecideNextOrderState_enter_fc = { M08_Chef_DecideNextOrderState_enter, sizeof(M08_Chef_DecideNextOrderState_enter_Frame), SC_LOCALS_SIZE(M08_Chef_DecideNextOrderState_enter_Frame, count), 0 };
const FUNCTIONCONTROLLER M08_Chef_DecideNextOrderState_run_fc = { M08_Chef_DecideNextOrderState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_HeatMealInMicrowaveState_enter_fc = { M08_Chef_HeatMealInMicrowaveState_enter, sizeof(LocalVarEntry), 0, 0 };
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
    s32 rigidBodyFrame;
    s32 putDownFrame;
    s32 startFrame;
    REF levelControl;
    sptr timerResult;
    s16 timerMsg;
    u8 unknown2E[2];
    s32 timerExtra;
    u8 unknown34[4];
    REF standPointRef;
    REF trayRef;
    u32 unknown40;
    f32 y;
    u32 unknown48;
    u32 unknown4C;
    u32 unknown50;
    u32 unknown54;
} M08_Chef_HeatMealInMicrowaveState_run_Frame;
typedef char check_m08_chef_heatmealinmicrowavestate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_HeatMealInMicrowaveState_run_Frame) == 0x58) ? 1 : -1];
static unsigned short M08_Chef_HeatMealInMicrowaveState_run_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M08_Chef_HeatMealInMicrowaveState_run_Frame, timerResult), SC_MEMBER_END(M08_Chef_HeatMealInMicrowaveState_run_Frame, timerResult), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M08_Chef_HeatMealInMicrowaveState_run_Frame, timerMsg), SC_MEMBER_END(M08_Chef_HeatMealInMicrowaveState_run_Frame, timerExtra), FIXUP_END };
const FUNCTIONCONTROLLER M08_Chef_HeatMealInMicrowaveState_run_fc = { M08_Chef_HeatMealInMicrowaveState_run, sizeof(M08_Chef_HeatMealInMicrowaveState_run_Frame), SC_LOCALS_SIZE(M08_Chef_HeatMealInMicrowaveState_run_Frame, frameFlags), M08_Chef_HeatMealInMicrowaveState_run_fc_strings };
const FUNCTIONCONTROLLER M08_Chef_FetchMealState_enter_fc = { M08_Chef_FetchMealState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_FetchMealState_run_fc = { M08_Chef_FetchMealState_run, sizeof(M08_Chef_FetchMealState_run_Frame), SC_LOCALS_SIZE(M08_Chef_FetchMealState_run_Frame, outcome), 0 };
const FUNCTIONCONTROLLER M08_Chef_StartFetchMealState_enter_fc = { M08_Chef_StartFetchMealState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_StartFetchMealState_run_fc = { M08_Chef_StartFetchMealState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_PickUpBurgerTrayState_enter_fc = { M08_Chef_PickUpBurgerTrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_PickUpBurgerTrayState_run_fc = { M08_Chef_PickUpBurgerTrayState_run, sizeof(M08_Chef_PickUpBurgerTrayState_run_Frame), SC_LOCALS_SIZE(M08_Chef_PickUpBurgerTrayState_run_Frame, outcome), 0 };
const FUNCTIONCONTROLLER M08_Chef_ServeMealAtCounterState_enter_fc = { M08_Chef_ServeMealAtCounterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_ServeMealAtCounterState_destroy_fc = { M08_Chef_ServeMealAtCounterState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_ServeMealAtCounterState_run_fc = { M08_Chef_ServeMealAtCounterState_run, sizeof(M08_Chef_ServeMealAtCounterState_run_Frame), SC_LOCALS_SIZE(M08_Chef_ServeMealAtCounterState_run_Frame, pathResult), 0 };
const FUNCTIONCONTROLLER M08_Chef_root_enter_fc = { M08_Chef_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_OnFleeStarted_fc = { M08_Chef_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_EnterIdle_fc = { M08_Chef_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_ReactToThreateningPerception_fc = { M08_Chef_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_PutDownItem_fc = { M08_Chef_PutDownItem, sizeof(M08_Chef_PutDownItem_Frame), SC_LOCALS_SIZE(M08_Chef_PutDownItem_Frame, resultFlags), 0 };
const FUNCTIONCONTROLLER M08_Chef_root_run_fc = { M08_Chef_root_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    sptr count;
} M08_Chef_CountItems_Frame;
typedef char check_m08_chef_countitems_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_CountItems_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 lastInterestSource;
} M08_Chef_GetLastInterestSource_Frame;
typedef char check_m08_chef_getlastinterestsource_frame[(sizeof(void *) != 4 || sizeof(M08_Chef_GetLastInterestSource_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER M08_Chef_CountItems_fc = { M08_Chef_CountItems, sizeof(M08_Chef_CountItems_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_Chef_PreparePlate_fc = { M08_Chef_PreparePlate, sizeof(M08_Chef_PreparePlate_Frame), SC_LOCALS_SIZE(M08_Chef_PreparePlate_Frame, portions), 0 };
const FUNCTIONCONTROLLER M08_Chef_GetLastInterestSource_fc = { M08_Chef_GetLastInterestSource, sizeof(M08_Chef_GetLastInterestSource_Frame), 0, 0 };
const STATECONTROLLER M08_Chef_root = { &M08_Chef_root_run_fc, &M08_Chef_root_enter_fc, 0, 0, M08_Chef_functions, 1, 6, &M08_Basewaiter_root, 0 };
const STATECONTROLLER M08_Chef_PreparePlateState = { &M08_Chef_PreparePlateState_run_fc, &M08_Chef_PreparePlateState_enter_fc, 0, 0, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_ChaseHitmanState = { &M08_Chef_ChaseHitmanState_run_fc, &M08_Chef_ChaseHitmanState_enter_fc, &M08_Chef_ChaseHitmanState_destroy_fc, 0, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_IdleAtCounterState = { &M08_Chef_IdleAtCounterState_run_fc, &M08_Chef_IdleAtCounterState_enter_fc, 0, 0, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_ShowBurgerTrayState = { &M08_Chef_ShowBurgerTrayState_run_fc, &M08_Chef_ShowBurgerTrayState_enter_fc, 0, M08_Chef_ShowBurgerTrayState_messages, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_DecideNextOrderState = { &M08_Chef_DecideNextOrderState_run_fc, &M08_Chef_DecideNextOrderState_enter_fc, 0, 0, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_HeatMealInMicrowaveState = { &M08_Chef_HeatMealInMicrowaveState_run_fc, &M08_Chef_HeatMealInMicrowaveState_enter_fc, 0, 0, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_FetchMealState = { &M08_Chef_FetchMealState_run_fc, &M08_Chef_FetchMealState_enter_fc, 0, 0, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_StartFetchMealState = { &M08_Chef_StartFetchMealState_run_fc, &M08_Chef_StartFetchMealState_enter_fc, 0, 0, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_PickUpBurgerTrayState = { &M08_Chef_PickUpBurgerTrayState_run_fc, &M08_Chef_PickUpBurgerTrayState_enter_fc, 0, 0, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_ServeMealAtCounterState = { &M08_Chef_ServeMealAtCounterState_run_fc, &M08_Chef_ServeMealAtCounterState_enter_fc, &M08_Chef_ServeMealAtCounterState_destroy_fc, 0, M08_Chef_functions, 3, 6, &M08_Chef_state1, 0 };
const STATECONTROLLER M08_Chef_state1 = { &SuspendState_run_fc, &M08_Chef_state1_enter_fc, 0, 0, M08_Chef_functions, 2, 6, &M08_Chef_root, 0 };
static const SCRIPTIMPORT M08_Chef_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M08_Chef_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 stationIndex;
    u8 unknown4[56];
} M08_Chef_IdleAtCounterState_Variables;
typedef char check_m08_chef_idleatcounterstate_variables[(sizeof(void *) != 4 || sizeof(M08_Chef_IdleAtCounterState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 stationIndex;
    u8 unknown4[56];
} M08_Chef_state1_Variables;
typedef char check_m08_chef_state1_variables[(sizeof(void *) != 4 || sizeof(M08_Chef_state1_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M08_Chef_IdleAtCounterState_Variables idleAtCounterState;
    M08_Chef_state1_Variables state1;
    Alllevels_Civilian_StateVariables inherited;
} M08_Chef_StateVariables;

const SCRIPTCREATOR __ob_script_M08_Chef = {
    "M08_Chef",
    sizeof(M08_Chef_Variables),
    sizeof(M08_Chef_StateVariables),
    &M08_Chef_root,
    &__ob_script_M08_Basewaiter,
    M08_Chef_virtual_states,
    0,
    M08_Chef_Initialize,
    M08_Chef_statics,
    M08_Chef_Imports,
    M08_Chef_StaticImports,
    M08_Chef_UnpackResources,
    M08_Chef_UnpackStaticResources,
    M08_Chef_properties
};



f32 M08_Chef_PlayScriptUpperBodyAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Chef_PlayScriptUpperBodyAnimation_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Chef_PlayScriptUpperBodyAnimation_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        if (ScriptImports.Zhm3Actor__Setscriptubanim(pSS->m_rThis, (s16)((volatile u16 *)&frame->frameFlags)[1]) != 0) {
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
            *(s8 *)&frame->frameFlags = 1;
            break;
        }
        *(s8 *)&frame->frameFlags = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Chef_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Chef_state1_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->stationIndex = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Chef_PreparePlateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Chef_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M08_Chef_PreparePlateState;
        if (ScriptImports.Item__Getowner(pScriptVariables->burgerTray) != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_HeatMealInMicrowaveState;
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    M08_Chef_PlayScriptUpperBodyAnimation_Frame M08_Chef_PlayScriptUpperBodyAnimation;
    M08_Chef_PreparePlate_Frame M08_Chef_PreparePlate;
    ScriptStateTransitionFrame stateChange;
} M08_Chef_PreparePlateState_run_Children;

f32 M08_Chef_PreparePlateState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { ChefMoveNone } ChefMoveResult;
    struct ChefVars {
        u8 pad_00[0x298];
        REF burgerTray;
        u8 pad_29C[8];
        REF ovenObject;
        u8 pad_2A8[0x18];
        REF ovenPoint;
        u8 pad_2C4[0x18];
        REF foodControllerSS;
        u8 pad_2E0[0xA];
        anim cookAnim;
        u8 pad_2EC[4];
        anim holdAnim;
    };
    struct ChefState2Frame {
        LocalVarEntry header;
        u8 statusBits;
        u8 pad_15[3];
        s32 frame2;
        s32 frame3;
        s32 frame1;
        REF createdTray;
        ChefMoveResult moveResult;
    };
    struct MoveArgs {
        LocalVarEntry header;
        ChefMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct PlayAnimSegmentArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    };
    struct SpawnTrayArgs {
        LocalVarEntry header;
        REF tray;
    };
    struct AttachItemArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    struct HoldAnimArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        u8 result;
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
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct ChefVars) == 0x2F4 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct ChefState2Frame) == 0x2C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Chef_Variables *vars = pSS->m_pScriptVariables;
    struct ChefState2Frame *frame = (struct ChefState2Frame *)pFrame;
    volatile struct ChefState2Frame *vframe = (volatile struct ChefState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Chef_PreparePlateState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Chef_PreparePlateState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        move->target = vars->ovenPoint;
        move->followUp = NULL;
        ((volatile FlagBits8 *)&move->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlayAnimSegmentArgs *animArgs;
        vframe->moveResult = ((struct MoveArgs *)pFrame->m_pNextVariables)->result;
        vframe->frame1 = 25;
        vframe->frame2 = 74;
        vframe->frame3 = 115;
        animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->cookAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = 1.0f;
        animArgs->endFrame = (f32)vframe->frame1;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        SF.SendCommand(vars->ovenObject, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4: {
        volatile struct PlayAnimSegmentArgs *animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->cookAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = (f32)vframe->frame1;
        animArgs->endFrame = (f32)vframe->frame2;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        return __ob_rt_alien_call(pSS, vars->foodControllerSS, pFrame, 6, &M08_Chef_PreparePlate_fc);
    case 6: {
        struct AttachItemArgs *attach = (struct AttachItemArgs *)pFrame->m_pNextVariables;
        vframe->createdTray = *(REF *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)attach)->frameFlags;
        vars->burgerTray = vframe->createdTray;
        attach->actor = pSS->m_rThis;
        attach->item = vars->burgerTray;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct PlayAnimSegmentArgs *animArgs;
        ((FlagBits8 *)&frame->statusBits)->b1 = ((FlagBits8 *)&((struct AttachItemArgs *)pFrame->m_pNextVariables)->result)->b0;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->cookAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = (f32)vframe->frame2;
        animArgs->endFrame = (f32)vframe->frame3;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct PlayAnimSegmentArgs *animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->cookAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = (f32)vframe->frame3;
        animArgs->endFrame = -1.0f;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 9:
        ((volatile struct HoldAnimArgs *)pFrame->m_pNextVariables)->clip = vars->holdAnim;
        __ob_rt_call(pSS, pFrame, 10, &M08_Chef_PlayScriptUpperBodyAnimation_fc);
        return SC_CONTINUE;
    case 10:
        ((FlagBits8 *)&frame->statusBits)->b0 = ((FlagBits8 *)&((struct StateChangeArgs *)pFrame->m_pNextVariables)->result)->b0;
        ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Chef_HeatMealInMicrowaveState;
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

f32 M08_Chef_ChaseHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume;
    u16 frameSize = sizeof(M08_SetAlertLevel_Frame);
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 2:
        ((M08_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = resume;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Chef_ChaseHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M08_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} M08_Chef_ChaseHitmanState_run_Children;

f32 M08_Chef_ChaseHitmanState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { ChefMoveNone } ChefMoveResult;
    struct ChefVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Chef_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_2C[SC_MEMBER_OFFSET(M08_Chef_Variables, chefFlags) - SC_MEMBER_OFFSET(M08_Chef_Variables, approachSource)];
        ScriptFlagWord chefFlags;
        REF burgerTray;
    };
    struct ChefState3Frame {
        LocalVarEntry header;
        u8 stateBits;
        u8 pad_15[3];
        ChefMoveResult chaseResult;
        f32 chaseDeadline;
        ChefMoveResult pickupMoveResult;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtIfNotAlreadyArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct FocusArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct SetAlertLevelArgs {
        LocalVarEntry header;
        REF target;
    };
    struct ChaseArgs {
        LocalVarEntry header;
        ChefMoveResult result;
        f32 speedOrDist;
        f32 stopDist;
        REF target;
        const void *followUp;
    };
    struct ReportArgs {
        LocalVarEntry header;
        REF target;
        f32 duration;
        u32 priority;
        u32 reason;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        u32 loopCount;
        anim clip;
    };
    struct MoveArgs {
        LocalVarEntry header;
        ChefMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        uptr item;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF item;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct ChefVars) == 0x29C ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct ChefState3Frame) == 0x24 ? 1 : -1];

    u16 frameSize = sizeof(M08_Chef_ChaseHitmanState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct ChefVars *vars = (struct ChefVars *)pSS->m_pScriptVariables;
    struct ChefState3Frame *frame = (struct ChefState3Frame *)pFrame;
    volatile struct ChefState3Frame *vframe = (volatile struct ChefState3Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 need = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (frameSize < need) {
            frameSize = need;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile FlagBits8 *)&turn->options)->b0 = 1;
        ((struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((FlagBits8 *)&frame->stateBits)->b1 = ((FlagBits8 *)&((struct LookAtIfNotAlreadyArgs *)pFrame->m_pNextVariables)->result)->b0;
        ((struct FocusArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis,
                "/AllLevels/Oneliners/Generic/Civilians/Audios/Suspicious/All_G_C_A_Sus_01C");
        }
        frame->chaseDeadline = ScriptImports.Engine__Gettime() + 10.0f;
    case 4:
    case 5:
chase_loop:
        if (ScriptImports.Item__Getowner(vars->burgerTray) != Alllevels_Perceptionconverter_savedHitman) {
            goto finish_chase;
        }
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        if (300.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
            volatile struct ChaseArgs *chase = (volatile struct ChaseArgs *)pFrame->m_pNextVariables;
            chase->target = Alllevels_Perceptionconverter_savedHitman;
            chase->stopDist = -150.0f;
            chase->followUp = NULL;
            chase->speedOrDist = 20.0f;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        case 7:
            frame->chaseResult = ((volatile struct ChaseArgs *)pFrame->m_pNextVariables)->result;
        }
        if (vframe->chaseDeadline < ScriptImports.Engine__Gettime()) {
            volatile struct ReportArgs *report = (volatile struct ReportArgs *)pFrame->m_pNextVariables;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            vars->returnState = &M08_Chef_ShowBurgerTrayState;
            report->reason = 15;
            report->priority = 4;
            report->target = Alllevels_Perceptionconverter_savedHitman;
            report->duration = 0.0f;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_StorePerception_fc);
            return SC_CONTINUE;
        case 8:
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Human_HideFromThreatState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 9:
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            goto chase_loop;
        }
        if (((volatile FlagBits8 *)&frame->stateBits)->b2) {
            volatile struct PlayAnimArgs *args;
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis,
                "/AllLevels/Oneliners/Generic/Civilians/Audios/Suspicious/All_G_C_A_Sus_01C");
            args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
            args->loopCount = 1;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 10:
            goto toggle_b2_a;
        } else {
            volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_AI_Deny_Access_02;
            args->loopCount = 1;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 11:
            goto toggle_b2_b;
        }
toggle_b2_a:
toggle_b2_b:
        ((volatile FlagBits8 *)&frame->stateBits)->b2 = (((volatile struct ChefState3Frame *)pFrame)->stateBits >> 2) ^ 1;
        goto chase_loop;
    case 12:
finish_chase:
        ((struct SetAlertLevelArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 13:
        if (vars->chefFlags.bits.b0) {
            volatile struct MoveArgs *move;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
            move->target = vars->burgerTray;
            move->followUp = NULL;
            ((volatile FlagBits8 *)&move->flags)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 14:
            vframe->pickupMoveResult = ((volatile struct MoveArgs *)pFrame->m_pNextVariables)->result;
            ((volatile struct PickupItemArgs *)pFrame->m_pNextVariables)->item = vars->burgerTray;
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        case 15:
            ((FlagBits8 *)&frame->stateBits)->b0 = ((FlagBits8 *)&((struct StateChangeArgs *)pFrame->m_pNextVariables)->result)->b0;
            if (((volatile FlagBits8 *)&frame->stateBits)->b0) {
                vars->chefFlags.bits.b0 = 0;
            }
        }
        if (vars->returnState != NULL) {
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = vars->returnState;
            __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

f32 M08_Chef_IdleAtCounterState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M08_Chef_IdleAtCounterState_run_Children;

f32 M08_Chef_IdleAtCounterState_run(ScriptState *pSS) {
    typedef enum { ChefMoveNone } ChefMoveResult;
    struct ChefVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Chef_Variables, importedRef2A8)];
        REF stationPoint0;
        REF stationPoint1;
        REF stationPoint2;
    };
    struct ChefState4Vars {
        s32 stationIndex;
    };
    struct ChefState4Frame {
        LocalVarEntry header;
        ChefMoveResult moveResult1;
        ChefMoveResult moveResult0;
        ChefMoveResult moveResult2;
    };
    struct MoveArgs {
        LocalVarEntry header;
        ChefMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct WaitArgs {
        LocalVarEntry header;
        s32 duration;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct ChefVars) == 0x2B4 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct ChefState4Frame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct ChefVars *vars = (const struct ChefVars *)pSS->m_pScriptVariables;
    M08_Chef_IdleAtCounterState_Variables *state = pSS->m_pStateVariables;
    volatile struct ChefState4Frame *vframe = (volatile struct ChefState4Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Chef_IdleAtCounterState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Chef_IdleAtCounterState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch (state->stationIndex) {
        case 0: {
            volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)move)->target = vars->stationPoint0;
            move->followUp = NULL;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)move)->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        case 1: {
            volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
            ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)move)->waypoint = vars->stationPoint1;
            move->followUp = NULL;
            ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)move)->faceWaypoint = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
            return SC_CONTINUE;
        }
        case 2: {
            volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)move)->target = vars->stationPoint2;
            move->followUp = NULL;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)move)->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        }
advance_station:
        if (state->stationIndex >= 3) {
            state->stationIndex = 0;
        } else {
            state->stationIndex++;
        }
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 10;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        vframe->moveResult0 = ((ChefMoveResult)((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        goto advance_station;
    case 3:
        vframe->moveResult1 = ((ChefMoveResult)((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result);
        goto advance_station;
    case 4:
        vframe->moveResult2 = ((ChefMoveResult)((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        goto advance_station;
    case 5:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Chef_DecideNextOrderState;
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

f32 M08_Chef_ShowBurgerTray(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Chef_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Makeitemvisible(pSS->m_rThis, pScriptVariables->burgerTray);
        pFrame->m_lFunctionIndex = 2;
        return 2.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Chef_ShowBurgerTrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Chef_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Chef_ShowBurgerTrayState;
    }
    return __ob_rt_return(pSS);
}

void M08_Chef_ShowBurgerTrayState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    struct ChefVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Chef_Variables, chefFlags)];
        ScriptFlagWord chefFlags;
        REF burgerTray;
        u8 pad_29C[SC_MEMBER_OFFSET(M08_Chef_Variables, importedRef2CC) - SC_MEMBER_OFFSET(M08_Chef_Variables, counter)];
        REF waiterSuit1;
        REF waiterSuit2;
        REF waiterSuit3;
        REF waiterSuit4;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct ChefVars) == 0x2DC ? 1 : -1];

    struct ChefVars *vars = (struct ChefVars *)pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (*(const REF *)pData == Alllevels_Perceptionconverter_savedHitman && ScriptImports.Item__Getowner(vars->burgerTray) == Alllevels_Perceptionconverter_savedHitman) {
        if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == vars->waiterSuit1 || ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == vars->waiterSuit2 || ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == vars->waiterSuit3 || ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == vars->waiterSuit4) {
            vars->chefFlags.bits.b0 = 0;
            ((struct ChangeStateArgs *)frame)->state = &M08_Chef_DecideNextOrderState;
            __ob_rt_call_state(pSS, frame, 14, &__ob_rt_change_state);
        } else {
            ((struct ChangeStateArgs *)frame)->state = &M08_Chef_ChaseHitmanState;
            __ob_rt_call_state(pSS, frame, 15, &__ob_rt_change_state);
        }
    } else if (*(const REF *)pData == vars->burgerTray) {
        ((struct ChangeStateArgs *)frame)->state = &M08_Chef_PickUpBurgerTrayState;
        __ob_rt_call_state(pSS, frame, 16, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
            pSS->m_pMessageHandler = handler->m_pParentCreator;
            if (handler->ProcessMessage != NULL) {
                handler->ProcessMessage(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M08_Chef_ShowBurgerTrayState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M08_Chef_ShowBurgerTrayState_on_objectvisible(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
} M08_Chef_ShowBurgerTrayState_run_Children;

f32 M08_Chef_ShowBurgerTrayState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { ChefMoveNone } ChefMoveResult;
    struct ChefVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Chef_Variables, importedRef2A8)];
        REF stationPoint0;
        REF stationPoint1;
        REF stationPoint2;
        u8 pad_2B4[SC_MEMBER_OFFSET(M08_Chef_Variables, scratchHeadAnim) - SC_MEMBER_OFFSET(M08_Chef_Variables, microwave)];
        anim workAnim;
    };
    struct ChefState5Frame {
        LocalVarEntry header;
        ChefMoveResult moveResult2;
        ChefMoveResult moveResult0;
        ChefMoveResult moveResult1;
    };
    struct MoveArgs {
        LocalVarEntry header;
        ChefMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct SetMoodAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct UpperAnimArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct ChefVars) == 0x2F0 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct ChefState5Frame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct ChefVars *vars = (const struct ChefVars *)pSS->m_pScriptVariables;
    volatile struct ChefState5Frame *vframe = (volatile struct ChefState5Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Chef_ShowBurgerTrayState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Chef_ShowBurgerTrayState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        move->target = vars->stationPoint0;
        move->followUp = &M08_Chef_ShowBurgerTray_fc;
        ((volatile FlagBits8 *)&move->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct SetMoodAnimArgs *args;
        vframe->moveResult0 = ((volatile struct MoveArgs *)pFrame->m_pNextVariables)->result;
        args = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct UpperAnimArgs *args = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->workAnim;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 15.0f;
    case 5: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        move->target = vars->stationPoint1;
        move->followUp = &M08_Chef_ShowBurgerTray_fc;
        ((volatile FlagBits8 *)&move->flags)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile struct SetMoodAnimArgs *args;
        vframe->moveResult1 = ((volatile struct MoveArgs *)pFrame->m_pNextVariables)->result;
        args = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct UpperAnimArgs *args = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->workAnim;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 5.0f;
    case 9: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        move->target = vars->stationPoint2;
        move->followUp = &M08_Chef_ShowBurgerTray_fc;
        ((volatile FlagBits8 *)&move->flags)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile struct SetMoodAnimArgs *args;
        vframe->moveResult2 = ((volatile struct MoveArgs *)pFrame->m_pNextVariables)->result;
        args = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile struct UpperAnimArgs *args = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->workAnim;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
        pFrame->m_lFunctionIndex = 13;
        return 5.0f;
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

typedef union {
    M08_Chef_CountItems_Frame M08_Chef_CountItems;
    M08_Chef_GetLastInterestSource_Frame M08_Chef_GetLastInterestSource;
    ScriptStateTransitionFrame stateChange;
} M08_Chef_DecideNextOrderState_enter_Children;

f32 M08_Chef_DecideNextOrderState_enter(ScriptState *pSS) {
    M08_Chef_CountItems_Frame *next;
    LocalVarEntry *pFrame;
    volatile M08_Chef_DecideNextOrderState_enter_Frame *vframe;
    LocalVarEntry *child;
    M08_Chef_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M08_Chef_DecideNextOrderState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_Chef_DecideNextOrderState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Chef_DecideNextOrderState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Chef_DecideNextOrderState;
        return __ob_rt_alien_call(pSS, pScriptVariables->foodControllerSS, pFrame, 2, &M08_Chef_GetLastInterestSource_fc);
    case 2:
        vframe->lastInterestSource = ((volatile M08_Chef_GetLastInterestSource_Frame *)pFrame->m_pNextVariables)->lastInterestSource;
        return __ob_rt_alien_call(pSS, pScriptVariables->foodControllerSS, pFrame, 3, &M08_Chef_CountItems_fc);
    case 3:
        next = (M08_Chef_CountItems_Frame *)pFrame->m_pNextVariables;
        vframe->count = (s32)next->count;
        if (vframe->lastInterestSource != 0 || vframe->count == 0) {
            ((ScriptStateChangeArguments *)next)->target = &M08_Chef_IdleAtCounterState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Chef_DecideNextOrderState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_PreparePlateState;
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

f32 M08_Chef_HeatMealInMicrowaveState_enter(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Chef_Variables *variables = pSS->m_pScriptVariables;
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
        variables->idleState = &M08_Chef_HeatMealInMicrowaveState;
        if (pSS->m_rThis == (ScriptImports.Item__Getowner(variables->burgerTray) == 0 ? 1U : 0U)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_PreparePlateState;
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    LocalVarEntry header;
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame Alllevels_Basefunc_SendDelayedMessageInFork;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M08_Chef_HeatMealInMicrowaveState_run_Children;

f32 M08_Chef_HeatMealInMicrowaveState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { ChefMoveNone } ChefMoveResult;
    struct ChefVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Chef_Variables, burgerTray)];
        REF burgerTray;
        u8 pad_29C[SC_MEMBER_OFFSET(M08_Chef_Variables, microwave) - SC_MEMBER_OFFSET(M08_Chef_Variables, counter)];
        REF microDoor;
        u8 pad_2B8[SC_MEMBER_OFFSET(M08_Chef_Variables, pickupPoint) - SC_MEMBER_OFFSET(M08_Chef_Variables, importedRef2B8)];
        REF microTraySlot;
        REF microStandPoint;
        u8 pad_2CC[SC_MEMBER_OFFSET(M08_Chef_Variables, burgerInMicroAnim) - SC_MEMBER_OFFSET(M08_Chef_Variables, importedRef2CC)];
        anim microAnim;
    };
    struct ChefState7Frame {
        LocalVarEntry header;
        u8 statusBits;
        u8 pad_15[3];
        s32 rigidBodyFrame;
        s32 putDownFrame;
        s32 startFrame;
        REF levelControl;
        sptr timerResult;
        s16 timerMsg;
        u8 pad_2E[2];
        s32 timerExtra;
        ChefMoveResult moveResult;
        REF standPointRef;
        REF trayRef;
        v3 standDir;
        v3 standPos;
    };
    struct MoveArgs {
        LocalVarEntry header;
        ChefMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct AlignAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 blendTime;
        f32 speed;
        u32 flags;
        sptr extra;
        anim clip;
        u8 pad_2E[2];
        u32 dirWords[3];
        u32 posWords[3];
    };
    struct PlayAnimSegmentArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    };
    struct DetachItemArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    struct DelayedMsgArgs {
        LocalVarEntry header;
        sptr result;
        f32 delay;
        REF target;
        s32 msgId;
        sptr extra;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct ChefVars) == 0x2E4 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct ChefState7Frame) == 0x58 ? 1 : -1];
    typedef char CheckAlign[sizeof(void *) != 4 || sizeof(struct AlignAnimArgs) == 0x48 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct ChefVars *vars = (const struct ChefVars *)pSS->m_pScriptVariables;
    struct ChefState7Frame *frame = (struct ChefState7Frame *)pFrame;
    volatile struct ChefState7Frame *vframe = (volatile struct ChefState7Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Chef_HeatMealInMicrowaveState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Chef_HeatMealInMicrowaveState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        move->target = vars->microStandPoint;
        move->followUp = NULL;
        ((volatile FlagBits8 *)&move->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        s32 startFrameVal = 0xB0;
        vframe->moveResult = ((volatile struct MoveArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(vars->microDoor, MSG_framestart, &startFrameVal, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    }
    case 3: {
        s32 endFrameVal = 0xDC;
        SF.SendCommand(vars->microDoor, MSG_frameend, &endFrameVal, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    }
    case 4: {
        volatile struct TurnArgs *turn;
        vframe->standPointRef = vars->microStandPoint;
        ScriptImports.Zgeom__Getposdir(vframe->standPointRef, &frame->standPos, &frame->standDir);
        ScriptImports.Math__Vneg(&frame->standDir);
        vframe->standDir.y = 0.0f;
        vframe->startFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->microAnim, eMeta_START);
        vframe->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->microAnim, eMeta_PUT_DOWN);
        vframe->rigidBodyFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->microAnim, eMeta_STARTRIGIDBODY);
        turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = vars->microTraySlot;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((FlagBits8 *)&frame->statusBits)->b1 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 6: {
        struct FrameVecWords {
            u8 pad_00[SC_MEMBER_OFFSET(M08_Chef_HeatMealInMicrowaveState_run_Frame, unknown40)];
            u32 dirWords[3];
            u32 posWords[3];
        };
        volatile struct AlignAnimArgs *align;
        const volatile struct FrameVecWords *wframe = (const volatile struct FrameVecWords *)pFrame;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        align = (volatile struct AlignAnimArgs *)pFrame->m_pNextVariables;
        align->clip = vars->microAnim;
        align->posWords[0] = wframe->posWords[0];
        align->posWords[1] = wframe->posWords[1];
        align->posWords[2] = wframe->posWords[2];
        align->dirWords[0] = wframe->dirWords[0];
        align->dirWords[1] = wframe->dirWords[1];
        align->dirWords[2] = wframe->dirWords[2];
        align->blendTime = 5.0f;
        align->flags = 0;
        align->startFrame = (f32)vframe->startFrame;
        align->speed = 1.0f;
        align->mode = ANIMCON_StopMatching;
        align->extra = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        SF.SendCommand(vars->microDoor, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8: {
        volatile struct PlayAnimSegmentArgs *animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->microAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = (f32)vframe->startFrame;
        animArgs->endFrame = (f32)vframe->putDownFrame;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 9:
        SF.SendCommand(vars->microDoor, MSG_forcestopanim, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10: {
        struct DetachItemArgs *detach = (struct DetachItemArgs *)pFrame->m_pNextVariables;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        detach->actor = pSS->m_rThis;
        detach->item = vars->burgerTray;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 11: {
        s32 startFrameVal;
        ((FlagBits8 *)&frame->statusBits)->b0 = ((FlagBits8 *)&((struct DetachItemArgs *)pFrame->m_pNextVariables)->result)->b0;
        vframe->trayRef = vars->burgerTray;
        ScriptImports.Zgeom__Copyobjectposdir(vframe->trayRef, vars->microTraySlot);
        startFrameVal = 0xDC;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        SF.SendCommand(vars->microDoor, MSG_framestart, &startFrameVal, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    }
    case 12: {
        s32 endFrameVal = 0x117;
        SF.SendCommand(vars->microDoor, MSG_frameend, &endFrameVal, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
    }
    case 13:
        SF.SendCommand(vars->microDoor, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 14)) {
            return 0.0f;
        }
    case 14: {
        volatile struct PlayAnimSegmentArgs *animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->microAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = (f32)vframe->putDownFrame;
        animArgs->endFrame = (f32)vframe->rigidBodyFrame;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 15: {
        volatile struct PlayAnimSegmentArgs *animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->microAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = (f32)vframe->rigidBodyFrame;
        animArgs->endFrame = -1.0f;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 16: {
        volatile struct DelayedMsgArgs *msgArgs;
        vframe->levelControl = ScriptImports.Silevelcontrol__Getlevelcontrol();
        pSS->m_Flags |= SC_KEEP_RUNNING;
        SF.SendCommand(vframe->levelControl, MSG_m08_startmicro, NULL, pSS->m_rThis);
        vframe->timerExtra = 0;
        vframe->timerMsg = MSG_m08_stopmicro;
        msgArgs = (volatile struct DelayedMsgArgs *)pFrame->m_pNextVariables;
        msgArgs->target = vframe->levelControl;
        msgArgs->msgId = *(const volatile s32 *)&frame->timerMsg;
        msgArgs->extra = vframe->timerExtra;
        msgArgs->delay = 10.0f;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    }
    case 17:
        vframe->timerResult = ((struct DelayedMsgArgs *)pFrame->m_pNextVariables)->result;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Chef_StartFetchMealState;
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

f32 M08_Chef_FetchMealState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Chef_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M08_Chef_StartFetchMealState;
        if (ScriptImports.Item__Getowner(pScriptVariables->burgerTray) == pSS->m_rThis) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_ServeMealAtCounterState;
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

f32 M08_Chef_FetchMealState_run(ScriptState *pSS) {
    enum {
        PlayAnimation = 1,
        AcquiredMeal = 1,
        HoldingPlate = 2,
        ApproachSucceeded = 4
    };
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        u8 outcome;
        s32 pickupFrame;
        s32 startFrame;
        ApproachResult pathResult;
        REF waypoint;
        v3 direction;
        v3 position;
    } MicrowaveFrame;
    typedef struct {
        LocalVarEntry header;
        ApproachResult result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } PathArguments;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        u8 : 7;
        f32 radius;
        uptr target;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end;
        f32 landing;
        f32 speed;
        f32 start;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        v3 direction;
        v3 position;
    } PositionAnimation;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        REF recipient;
        REF meal;
    } TransferArguments;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        anim clip;
    } UpperBodyArguments;
    enum { ChildFrameSize = sizeof(PositionAnimation) };

    s32 microwaveStart, microwaveEnd, pickupStart, pickupEnd;
    LocalVarEntry *pFrame;
    MicrowaveFrame *frame;
    volatile MicrowaveFrame *live;
    LocalVarEntry *child;
    M08_Chef_Variables *chef;
    volatile PathArguments *path;
    volatile ApproachArguments *approach;
    volatile PositionAnimation *positioned;

    volatile ScriptAnimationSegmentFrame *firstSegment;
    volatile ScriptAnimationSegmentFrame *pickupSegment;
    volatile TransferArguments *transfer;
    volatile UpperBodyArguments *upperBody;
    v3 *direction;
    s32 resumeIndex;

    pFrame = __ob_rt_frame(pSS);
    chef = pSS->m_pScriptVariables;
    frame = (MicrowaveFrame *)pFrame;
    live = frame;
resume:
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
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
        path = (volatile PathArguments *)pFrame->m_pNextVariables;
        path->waypoint = chef->microwaveWaypoint;
        path->followUp = NULL;
        path->faceWaypoint = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        live->pathResult = ((PathArguments *)pFrame->m_pNextVariables)->result;
        approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = chef->pickupPoint;
        approach->waitForArrival = 0;
        ((volatile ApproachArguments *)((volatile LocalVarEntry *)pFrame)->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->outcome = (frame->outcome & ~ApproachSucceeded) |
            (((volatile ApproachArguments *)pFrame->m_pNextVariables)->succeeded * ApproachSucceeded);
        live->startFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, chef->removeBurger, eMeta_START);
        live->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, chef->removeBurger, eMeta_PICKUP);
        microwaveStart = 0xb0;
        SF.SendCommand(chef->microwave, MSG_framestart, &microwaveStart, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        microwaveEnd = 0xdc;
        SF.SendCommand(chef->microwave, MSG_frameend, &microwaveEnd, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        direction = &frame->direction;
        live->waypoint = chef->microwaveWaypoint;
        ScriptImports.Zgeom__Getposdir(live->waypoint, &frame->position, direction);
        ScriptImports.Math__Vneg(direction);
        live->direction.y = 0.0f;
        positioned = (volatile PositionAnimation *)pFrame->m_pNextVariables;
        positioned->clip = chef->removeBurger;
        positioned->position = live->position;
        positioned->direction = live->direction;
        positioned->landing = 5.0f;
        positioned->start = 0.0f;
        positioned->end = live->startFrame;
        positioned->speed = 1.0f;
        positioned->mode = PlayAnimation;
        positioned->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 6:
        SF.SendCommand(chef->microwave, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        firstSegment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        firstSegment->clip = chef->removeBurger;
        firstSegment->mode = PlayAnimation;
        firstSegment->from = live->startFrame;
        firstSegment->to = live->pickupFrame;
        firstSegment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 8:
        pickupStart = 0xdc;
        SF.SendCommand(chef->microwave, MSG_framestart, &pickupStart, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        pickupEnd = 0x117;
        SF.SendCommand(chef->microwave, MSG_frameend, &pickupEnd, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        SF.SendCommand(chef->microwave, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        transfer = (volatile TransferArguments *)pFrame->m_pNextVariables;
        transfer->recipient = pSS->m_rThis;
        transfer->meal = chef->burgerTray;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 12:
        frame->outcome = (live->outcome & ~AcquiredMeal) |
            ((TransferArguments *)pFrame->m_pNextVariables)->succeeded;
        pickupSegment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pickupSegment->clip = chef->removeBurger;
        pickupSegment->mode = PlayAnimation;
        pickupSegment->from = live->pickupFrame;
        pickupSegment->to = -1.0f;
        pickupSegment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 13:
        upperBody = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        upperBody->clip = chef->holdAnim;
        __ob_rt_call(pSS, pFrame, 14, &M08_Chef_PlayScriptUpperBodyAnimation_fc);
        return SC_CONTINUE;
    case 14:
        frame->outcome = (live->outcome & ~HoldingPlate) |
            (((UpperBodyArguments *)pFrame->m_pNextVariables)->succeeded * HoldingPlate);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_ServeMealAtCounterState;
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

f32 M08_Chef_StartFetchMealState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Chef_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Chef_StartFetchMealState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M08_Chef_StartFetchMealState_run_Children;

f32 M08_Chef_StartFetchMealState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_Chef_StartFetchMealState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Chef_StartFetchMealState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 10.0f;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_FetchMealState;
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

f32 M08_Chef_PickUpBurgerTrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Chef_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Chef_PickUpBurgerTrayState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M08_Chef_PickUpBurgerTrayState_run_Children;

f32 M08_Chef_PickUpBurgerTrayState_run(ScriptState *pSS) {
    enum {
        ChildFrameSize = sizeof(M08_Chef_PickUpBurgerTrayState_run_Children),
        PlayAnimation = 1,
        ApproachSucceeded = 1,
        PickupSucceeded = 2
    };
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        u8 outcome;
        ApproachResult pathResult;
    } ChefFrame;
    typedef struct {
        LocalVarEntry header;
        ApproachResult result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } PathArguments;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        u8 : 7;
        f32 radius;
        uptr target;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        u8 beforeItem[3];
        uptr meal;
    } PickupArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ChefFrame *frame = (ChefFrame *)pFrame;
    volatile ChefFrame *live = frame;
    M08_Chef_Variables *chef = pSS->m_pScriptVariables;
    LocalVarEntry *child;
    volatile ApproachArguments *approach;
    PickupArguments *pickup;

resume:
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
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
        {
            volatile PathArguments *args = (volatile PathArguments *)pFrame->m_pNextVariables;
            args->waypoint = chef->burgerTray;
            args->followUp = NULL;
            args->faceWaypoint = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        live->pathResult = ((PathArguments *)pFrame->m_pNextVariables)->result;
        approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = chef->burgerTray;
        approach->waitForArrival = 0;
        ((volatile ApproachArguments *)((volatile LocalVarEntry *)pFrame)->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->outcome = (frame->outcome & ~ApproachSucceeded) |
            ((volatile ApproachArguments *)pFrame->m_pNextVariables)->succeeded;
        if (ScriptImports.Item__Getowner(chef->burgerTray) != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_ShowBurgerTrayState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        ((volatile PickupArguments *)pFrame->m_pNextVariables)->meal = chef->burgerTray;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 4:
    case 6:
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 5:
        pickup = (PickupArguments *)pFrame->m_pNextVariables;
        frame->outcome = (live->outcome & ~PickupSucceeded) | (pickup->succeeded * PickupSucceeded);
        if (live->outcome & PickupSucceeded) {
            chef->mealSlipped = 0;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_HeatMealInMicrowaveState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        {
            volatile AnimationArguments *vargs = (volatile AnimationArguments *)pickup;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->mode = PlayAnimation;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 7:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_ShowBurgerTrayState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M08_Chef_ServeMealAtCounterState_enter(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Chef_Variables *variables = pSS->m_pScriptVariables;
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
        variables->idleState = &M08_Chef_ServeMealAtCounterState;
        if (pSS->m_rThis == (ScriptImports.Item__Getowner(variables->burgerTray) == 0 ? 1U : 0U)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_IdleAtCounterState;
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

f32 M08_Chef_ServeMealAtCounterState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Chef_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_SetTrackedItem_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_SetTrackedItem_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->burgerTray) == 0) {
            ((M08_SetTrackedItem_Frame *)pFrame->m_pNextVariables)->trackedItem = pScriptVariables->burgerTray;
            return __ob_rt_alien_call(pSS, pScriptVariables->foodControllerSS, pFrame, 2U, &M08_SetTrackedItem_fc);
        }
cleanup_next_frame:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    case 2:
        pScriptVariables->burgerTray = 0;
        goto cleanup_next_frame;
    }
    goto cleanup_next_frame;
}

typedef union {
    LocalVarEntry header;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M08_Chef_PutDownItem_Frame M08_Chef_PutDownItem;
    ScriptStateTransitionFrame stateChange;
} M08_Chef_ServeMealAtCounterState_run_Children;

f32 M08_Chef_ServeMealAtCounterState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M08_Chef_ServeMealAtCounterState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M08_Chef_Variables *variables = pSS->m_pScriptVariables;
    volatile M08_Chef_ServeMealAtCounterState_run_Frame *frame = (volatile M08_Chef_ServeMealAtCounterState_run_Frame *)pFrame;
    LocalVarEntry *child;

resume:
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
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *path = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        path->target = variables->counter;
        path->followUp = NULL;
        path->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        Alllevels_Basefunc_WalkToWaypoint_Frame *walk = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        REF meal = variables->burgerTray;
        frame->pathResult = walk->result;
        if (meal != 0) {
            volatile M08_Chef_PutDownItem_Frame *putDown = (volatile M08_Chef_PutDownItem_Frame *)walk;
            putDown->item = meal;
            putDown->spot = variables->mealSpot;
            putDown->standPoint = variables->counter;
            __ob_rt_call(pSS, pFrame, 3, &M08_Chef_PutDownItem_fc);
            return SC_CONTINUE;
        }
    }
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Chef_IdleAtCounterState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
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

f32 M08_Chef_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 result;
    u32 scriptState;
    M08_Chef_Variables *pScriptVariables;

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
        pScriptVariables->leftAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/Left");
        pScriptVariables->cookAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Burger_Fridge");
        pScriptVariables->burgerInMicroAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Burger_In_Micro");
        pScriptVariables->removeBurger = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Burger_Out_Micro");
        pScriptVariables->putDownClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Burger_Plade_Down");
        pScriptVariables->burgerPlateUpAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Burger_Plate_Up");
        pScriptVariables->burgerWalkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Burger_Walk");
        pScriptVariables->holdAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Burger_Plate");
        pScriptVariables->scratchHeadAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        pScriptVariables->foodControllerSS = 0;
        pScriptVariables->mealSlipped = 0;
        pScriptVariables->idleState = &M08_Chef_DecideNextOrderState;
        scriptState = SF.FindScriptStateByRef(pScriptVariables->foodController, "m08.foodcyclecontroller");
        pScriptVariables->foodControllerSS = scriptState;
        if (scriptState == 0) {
            result = 9.999999e+07f;
            pFrame->m_lFunctionIndex = 3;
            return result;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_Chef_Imports(ScriptState *pSS) {
    M08_Chef_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M08_Basewaiter_Imports(pSS);
    SF.Input(&pScriptVariables->ovenPoint, sizeof(pScriptVariables->ovenPoint));
    SF.Input(&pScriptVariables->microwaveWaypoint, sizeof(pScriptVariables->microwaveWaypoint));
    SF.Input(&pScriptVariables->pickupPoint, sizeof(pScriptVariables->pickupPoint));
    SF.Input(&pScriptVariables->ovenObject, sizeof(pScriptVariables->ovenObject));
    SF.Input(&pScriptVariables->microwave, sizeof(pScriptVariables->microwave));
    SF.Input(&pScriptVariables->foodController, sizeof(pScriptVariables->foodController));
    SF.Input(&pScriptVariables->importedRef2CC, sizeof(pScriptVariables->importedRef2CC));
    SF.Input(&pScriptVariables->importedRef2D0, sizeof(pScriptVariables->importedRef2D0));
    SF.Input(&pScriptVariables->importedRef2D4, sizeof(pScriptVariables->importedRef2D4));
    SF.Input(&pScriptVariables->importedRef2D8, sizeof(pScriptVariables->importedRef2D8));
    SF.Input(&pScriptVariables->importedRef2A8, sizeof(pScriptVariables->importedRef2A8));
    SF.Input(&pScriptVariables->importedRef2AC, sizeof(pScriptVariables->importedRef2AC));
    SF.Input(&pScriptVariables->importedRef2B0, sizeof(pScriptVariables->importedRef2B0));
    SF.Input(&pScriptVariables->importedRef2B8, sizeof(pScriptVariables->importedRef2B8));
    SF.Input(&pScriptVariables->counter, sizeof(pScriptVariables->counter));
    SF.Input(&pScriptVariables->mealSpot, sizeof(pScriptVariables->mealSpot));
}

f32 M08_Chef_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Chef_Variables *pScriptVariables;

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
        if (ScriptImports.Item__Getowner(pScriptVariables->burgerTray) != pSS->m_rThis) {
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnFleeStarted_fc);
            return SC_CONTINUE;
        }
        pScriptVariables->mealSlipped = 1;
        ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Chef_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Chef_Variables *pScriptVariables;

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
        if (pScriptVariables->chefFlags & 1) {
            pScriptVariables->idleState = &M08_Chef_ShowBurgerTrayState;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_EnterIdle_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Chef_ReactToThreateningPerception(ScriptState *pSS) {

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Chef_Variables *chef = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(LocalVarEntry));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(chef->burgerTray) == pSS->m_rThis) {
            chef->mealSlipped = 1;
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
            return SC_CONTINUE;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }

    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    LocalVarEntry header;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M08_Chef_PutDownItem_Children;

f32 M08_Chef_PutDownItem(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        REF actor;
        REF item;
    } TransferItemArguments;
    enum { ChildFrameSize = sizeof(M08_Chef_PutDownItem_Children),
        UpperBodySegment = 1,
        ItemTransferred = 1,
        Unlock = 0,
        Lock = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M08_Chef_Variables *variables = pSS->m_pScriptVariables;
    M08_Chef_PutDownItem_Frame *frame = (M08_Chef_PutDownItem_Frame *)pFrame;
    volatile M08_Chef_PutDownItem_Frame *live = (volatile M08_Chef_PutDownItem_Frame *)pFrame;
    LocalVarEntry *child;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = 5;
    case 1: {
        v3 *direction = &frame->direction;
        volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *animation;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, Unlock);
        live->facingPoint = live->standPoint;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(live->facingPoint, &frame->position, direction);
        ScriptImports.Math__Vneg(direction);
        live->direction.y = 0.0f;
        live->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->putDownClip, eMeta_PUT_DOWN);
        animation = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        animation->clip = variables->putDownClip;
        animation->pos = live->position;
        animation->dir = live->direction;
        animation->blendOut = 5.0f;
        animation->start = 0.0f;
        animation->blendIn = live->putDownFrame;
        animation->blendInFrames = 1.0f;
        animation->flags = UpperBodySegment;
        animation->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 2: {
        TransferItemArguments *transfer = (TransferItemArguments *)pFrame->m_pNextVariables;
        {
            Alllevels_Human_DetachItemFromLeftHand_Frame *args = (Alllevels_Human_DetachItemFromLeftHand_Frame *)transfer;
            args->actor = pSS->m_rThis;
            args->item = live->item;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *segment;
        LocalVarEntry *transfer = pFrame->m_pNextVariables;
        live->resultFlags = (frame->resultFlags & ~ItemTransferred) |
            (((const volatile TransferItemArguments *)transfer)->result & ItemTransferred);
        live->placedItem = live->item;
        ScriptImports.Zgeom__Copyobjectposdir(live->placedItem, live->spot);
        segment = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
        segment->clip = variables->putDownClip;
        segment->playbackMode = UpperBodySegment;
        segment->from = live->putDownFrame;
        segment->to = -1.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Chef_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_Chef_root_enter_fc);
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

void M08_Chef_StaticImports(ScriptState *pSS) {
}

void M08_Chef_Initialize(void) {
}

void M08_Chef_UnpackResources(ScriptState *pSS) {
}

void M08_Chef_UnpackStaticResources(ScriptState *pSS) {
}

f32 M08_Chef_CountItems(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Chef_CountItems_Frame *frame;
    M08_Foodcyclecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Chef_CountItems_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        frame->count = ScriptImports.Zlist__Getcount(pScriptVariables->itemList);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Chef_PreparePlate(ScriptState *pSS) {
    typedef struct {
        u8 beforeStock[SC_MEMBER_OFFSET(M08_Foodcyclecontroller_Variables, objectList)];
        REF foodStock;
        REF plateStock;
    } FoodCycleVariables;
    typedef struct {
        LocalVarEntry header;
        REF preparedPlate;
        s32 portions;
        REF plate;
        REF food;
        v3 edibleResetPosition;
    } PreparePlateFrame;
    enum { ServingPortions = 3 };

    PreparePlateFrame *frame = (PreparePlateFrame *)__ob_rt_frame(pSS);
    const FoodCycleVariables *stock = pSS->m_pScriptVariables;
    volatile PreparePlateFrame *live = frame;

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (ScriptImports.Zlist__Getcount(stock->plateStock) > 0 &&
            ScriptImports.Zlist__Getcount(stock->foodStock) >= ServingPortions) {
            live->plate = ScriptImports.Zlist__Getref(stock->plateStock, 0);
            ScriptImports.Zlist__Remove(stock->plateStock, live->plate);
            live->portions = 0;
            for (;;) {
                if (live->portions >= ServingPortions) {
                    break;
                }
                live->food = ScriptImports.Zlist__Getref(stock->foodStock, 0);
                ScriptImports.Zlist__Remove(stock->foodStock, live->food);
                ScriptImports.Item__Resetedibleitem(live->food, &frame->edibleResetPosition);
                ScriptImports.Item__Showitem(live->food);
                ScriptImports.Item__Insertitemincontainer(live->food, live->plate);
                ++live->portions;
            }
            frame->preparedPlate = live->plate;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        } else {
            frame->preparedPlate = 0;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M08_Chef_GetLastInterestSource(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Chef_GetLastInterestSource_Frame *frame;
    M08_Foodcyclecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Chef_GetLastInterestSource_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->lastInterestSource = pScriptVariables->trackedItem;
        pSS->m_Flags = (pSS->m_Flags | SC_KEEP_RUNNING) & ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}
