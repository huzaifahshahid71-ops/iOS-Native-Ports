#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M11_M11_CHEF_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 chefFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF stovePoint; \
    REF importedRef298; \
    REF dishItem; \
    REF tray; \
    REF meat; \
    anim stirAnim; \
    anim pickupAnim; \
    anim putdownAnim; \
    s16 animation; \
    REF dishSpot; \
    REF trayStartRef;

typedef struct {
    M11_M11_CHEF_VARIABLES
} M11_M11_Chef_Variables;
typedef char check_m11_m11_chef_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Chef_Variables) == 0x2b8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M11_M11_Chef_PlayBathroomComment_Frame;
typedef char check_m11_m11_chef_playbathroomcomment_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Chef_PlayBathroomComment_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M11_M11_Chef_PlayKitchenComment_Frame;
typedef char check_m11_m11_chef_playkitchencomment_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Chef_PlayKitchenComment_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 detachResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 detachResultPad[3];
    u32 owner;
} M11_M11_Chef_PutMeatOnTray_Frame;
typedef char check_m11_m11_chef_putmeatontray_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Chef_PutMeatOnTray_Frame) == 0x1c) ? 1 : -1];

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
    u16 pickupFrame;
    u16 putdownFrame;
    SC_POINTER_TYPED_WORD(void *)moveResult;
    REF pointRef;
    REF itemRef;
    s32 unknown28;
    f32 y;
    s32 unknown30;
    s32 unknown34;
    s32 unknown38;
    s32 unknown3C;
} M11_M11_Chef_CookState_run_Frame;
typedef char check_m11_m11_chef_cookstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Chef_CookState_run_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 meatDetached : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M11_M11_Chef_ServeMeatState_destroy_Frame;
typedef char check_m11_m11_chef_servemeatstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Chef_ServeMeatState_destroy_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 flag14_3 : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u16 putdownFrame;
    u8 unknown1A[2];
    SC_POINTER_TYPED_WORD(void *)moveResult;
    REF pointRef;
    REF itemRef;
    s32 unknown28;
    f32 y;
    s32 unknown30;
    s32 unknown34;
    s32 unknown38;
    s32 unknown3C;
} M11_M11_Chef_ServeMeatState_run_Frame;
typedef char check_m11_m11_chef_servemeatstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Chef_ServeMeatState_run_Frame) == 0x40) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M11_M11_Chef_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_CookState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_CookState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_CookState_run_fc;
const STATECONTROLLER M11_M11_Chef_CookState;
const FUNCTIONCONTROLLER M11_M11_Chef_PutMeatOnTray_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_ServeMeatState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_ServeMeatState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_ServeMeatState_run_fc;
const STATECONTROLLER M11_M11_Chef_ServeMeatState;
const FUNCTIONCONTROLLER M11_M11_Chef_state1_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_ReturnToCookingState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_ReturnToCookingState_run_fc;
const STATECONTROLLER M11_M11_Chef_ReturnToCookingState;
const STATECONTROLLER M11_M11_Chef_state1;
const FUNCTIONCONTROLLER M11_M11_Chef_PlayKitchenComment_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_PlayBathroomComment_fc;
const FUNCTIONCONTROLLER M11_M11_Chef_root_run_fc;
const STATECONTROLLER M11_M11_Chef_root;
f32 M11_M11_Chef_root_enter(ScriptState *pSS);
void M11_M11_Chef_Imports(ScriptState *pSS);
void M11_M11_Chef_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Chef_CookState_enter(ScriptState *pSS);
f32 M11_M11_Chef_CookState_destroy(ScriptState *pSS);
f32 M11_M11_Chef_CookState_run(ScriptState *pSS);
f32 M11_M11_Chef_PutMeatOnTray(ScriptState *pSS);
f32 M11_M11_Chef_ServeMeatState_enter(ScriptState *pSS);
f32 M11_M11_Chef_ServeMeatState_destroy(ScriptState *pSS);
f32 M11_M11_Chef_ServeMeatState_run(ScriptState *pSS);
f32 M11_M11_Chef_state1_enter(ScriptState *pSS);
f32 M11_M11_Chef_ReturnToCookingState_enter(ScriptState *pSS);
f32 M11_M11_Chef_ReturnToCookingState_run(ScriptState *pSS);
f32 M11_M11_Chef_PlayKitchenComment(ScriptState *pSS);
f32 M11_M11_Chef_PlayBathroomComment(ScriptState *pSS);
void M11_M11_Chef_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Chef_root_run(ScriptState *pSS);
void M11_M11_Chef_StaticImports(ScriptState *pSS);
void M11_M11_Chef_Initialize(void);
void M11_M11_Chef_UnpackResources(ScriptState *pSS);
void M11_M11_Chef_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Chef_functions[] = {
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
    &M11_M11_Chef_PlayBathroomComment_fc,
};
static const STATECONTROLLER *const M11_M11_Chef_virtual_states[] = {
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
const FUNCTIONCONTROLLER M11_M11_Chef_root_enter_fc = { M11_M11_Chef_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_CookState_enter_fc = { M11_M11_Chef_CookState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_CookState_destroy_fc = { M11_M11_Chef_CookState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_CookState_run_fc = { M11_M11_Chef_CookState_run, sizeof(M11_M11_Chef_CookState_run_Frame), SC_LOCALS_SIZE(M11_M11_Chef_CookState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_PutMeatOnTray_fc = { M11_M11_Chef_PutMeatOnTray, sizeof(M11_M11_Chef_PutMeatOnTray_Frame), SC_LOCALS_SIZE(M11_M11_Chef_PutMeatOnTray_Frame, detachResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_ServeMeatState_enter_fc = { M11_M11_Chef_ServeMeatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_ServeMeatState_destroy_fc = { M11_M11_Chef_ServeMeatState_destroy, sizeof(M11_M11_Chef_ServeMeatState_destroy_Frame), SC_LOCALS_SIZE(M11_M11_Chef_ServeMeatState_destroy_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_ServeMeatState_run_fc = { M11_M11_Chef_ServeMeatState_run, sizeof(M11_M11_Chef_ServeMeatState_run_Frame), SC_LOCALS_SIZE(M11_M11_Chef_ServeMeatState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_state1_enter_fc = { M11_M11_Chef_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_ReturnToCookingState_enter_fc = { M11_M11_Chef_ReturnToCookingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_ReturnToCookingState_run_fc = { M11_M11_Chef_ReturnToCookingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_PlayKitchenComment_fc = { M11_M11_Chef_PlayKitchenComment, sizeof(M11_M11_Chef_PlayKitchenComment_Frame), SC_LOCALS_SIZE(M11_M11_Chef_PlayKitchenComment_Frame, roll), 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_PlayBathroomComment_fc = { M11_M11_Chef_PlayBathroomComment, sizeof(M11_M11_Chef_PlayBathroomComment_Frame), SC_LOCALS_SIZE(M11_M11_Chef_PlayBathroomComment_Frame, roll), 0 };
const FUNCTIONCONTROLLER M11_M11_Chef_root_run_fc = { M11_M11_Chef_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Chef_root = { &M11_M11_Chef_root_run_fc, &M11_M11_Chef_root_enter_fc, 0, 0, M11_M11_Chef_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M11_M11_Chef_CookState = { &M11_M11_Chef_CookState_run_fc, &M11_M11_Chef_CookState_enter_fc, &M11_M11_Chef_CookState_destroy_fc, 0, M11_M11_Chef_functions, 3, 5, &M11_M11_Chef_state1, 0 };
const STATECONTROLLER M11_M11_Chef_ServeMeatState = { &M11_M11_Chef_ServeMeatState_run_fc, &M11_M11_Chef_ServeMeatState_enter_fc, &M11_M11_Chef_ServeMeatState_destroy_fc, 0, M11_M11_Chef_functions, 3, 5, &M11_M11_Chef_state1, 0 };
const STATECONTROLLER M11_M11_Chef_ReturnToCookingState = { &M11_M11_Chef_ReturnToCookingState_run_fc, &M11_M11_Chef_ReturnToCookingState_enter_fc, 0, 0, M11_M11_Chef_functions, 3, 5, &M11_M11_Chef_state1, 0 };
const STATECONTROLLER M11_M11_Chef_state1 = { &SuspendState_run_fc, &M11_M11_Chef_state1_enter_fc, 0, 0, M11_M11_Chef_functions, 2, 5, &M11_M11_Chef_root, 0 };
static const SCRIPTIMPORT M11_M11_Chef_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Chef_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Chef = {
    "M11_M11_Chef",
    sizeof(M11_M11_Chef_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M11_M11_Chef_root,
    &__ob_script_Alllevels_Civilian,
    M11_M11_Chef_virtual_states,
    M11_M11_Chef_ProcessMessage,
    M11_M11_Chef_Initialize,
    M11_M11_Chef_statics,
    M11_M11_Chef_Imports,
    M11_M11_Chef_StaticImports,
    M11_M11_Chef_UnpackResources,
    M11_M11_Chef_UnpackStaticResources,
    M11_M11_Chef_properties
};

f32 M11_M11_Chef_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M11_M11_Chef_Variables *pScriptVariables;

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
        pScriptVariables->stirAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cut_Meat");
        pScriptVariables->pickupAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cut_Meat_PickUp");
        pScriptVariables->putdownAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cut_Meat_PutDown");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Make_Dinner");
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->animation = anim;
        pScriptVariables->idleState = &M11_M11_Chef_ReturnToCookingState;
        ScriptImports.Zgeom__Copyobjectposdir(pScriptVariables->dishSpot, pScriptVariables->dishItem);
        ScriptImports.Zgeom__Copyobjectposdir(pScriptVariables->trayStartRef, pScriptVariables->tray);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Chef_Imports(ScriptState *pSS) {
    u8 importedValue;
    M11_M11_Chef_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag290_0 = importedValue;
    SF.Input(&pScriptVariables->stovePoint, sizeof(pScriptVariables->stovePoint));
    SF.Input(&pScriptVariables->importedRef298, sizeof(pScriptVariables->importedRef298));
    SF.Input(&pScriptVariables->dishItem, sizeof(pScriptVariables->dishItem));
    SF.Input(&pScriptVariables->dishSpot, sizeof(pScriptVariables->dishSpot));
    SF.Input(&pScriptVariables->tray, sizeof(pScriptVariables->tray));
    SF.Input(&pScriptVariables->trayStartRef, sizeof(pScriptVariables->trayStartRef));
    SF.Input(&pScriptVariables->meat, sizeof(pScriptVariables->meat));
}

void M11_M11_Chef_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Chef_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->event == 1) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Chef_CookState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M11_M11_Chef_CookState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Chef_Variables *pScriptVariables;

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

f32 M11_M11_Chef_CookState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Chef_Variables *pScriptVariables;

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
        pScriptVariables->lookAtEnabled = 1;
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M11_M11_Chef_PlayKitchenComment_Frame M11_M11_Chef_PlayKitchenComment;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Chef_CookState_run_Children;

f32 M11_M11_Chef_CookState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ChefVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[0x290];
        REF stovePoint;
        u8 pad_298[4];
        REF dishItem;
        u8 pad_2A0[8];
        anim stirAnim;
        anim pickupAnim;
        anim putdownAnim;
        u8 pad_2AE[2];
        REF dishSpot;
    };
    struct ChefCookFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        volatile u8 retryCount;
        volatile u8 stirCount;
        u8 pad_17;
        volatile u16 pickupFrame;
        volatile u16 putdownFrame;
        SC_POINTER_TYPED_WORD(void *volatile) moveResult;
        volatile REF pointRef;
        volatile REF itemRef;
        v3 dir;
        v3 pos;
    };
    struct MoveToPointArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct AlignAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 blendIn;
        f32 blendOut;
        f32 speed;
        s32 startTime;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        u8 pad_2E[2];
        v3 dir;
        v3 pos;
    };
    struct WalkToWaypointArgs {
        LocalVarEntry header;
        s32 mode;
        f32 blendIn;
        f32 blendOut;
        f32 speed;
        s32 startTime;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        u8 pad_2E[2];
        v3 dir;
        v3 pos;
    };
    struct TargetRefArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct MetaAnimArgs {
        LocalVarEntry header;
        u32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    };
    struct ItemUseArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    struct StandAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_chef_s2_layout[(sizeof(void *) != 4 || (sizeof(struct ChefVars) == 0x2B4 && sizeof(struct ChefCookFrame) == 0x40 && sizeof(struct MoveToPointArgs) == 0x24 && sizeof(struct AlignAnimArgs) == 0x48 && sizeof(struct MetaAnimArgs) == 0x28 && sizeof(struct ItemUseArgs) == 0x20 && sizeof(struct StandAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Chef_Variables *vars = pSS->m_pScriptVariables;
    struct ChefCookFrame *frame = (struct ChefCookFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Chef_CookState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Chef_CookState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToPointArgs *moveArgs = (volatile struct MoveToPointArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->stovePoint;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct AlignAnimArgs *alignArgs;
        frame->moveResult = ((const struct MoveToPointArgs *)pFrame->m_pNextVariables)->result;
        frame->pointRef = vars->stovePoint;
        ScriptImports.Zgeom__Getposdir(frame->pointRef, &frame->pos, &frame->dir);
        ScriptImports.Math__Vneg(&frame->dir);
        ((volatile v3 *)&frame->dir)->y = 0.0f;
        alignArgs = (volatile struct AlignAnimArgs *)pFrame->m_pNextVariables;
        alignArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile s32 *)&((volatile struct WalkToWaypointArgs *)alignArgs)->pos)[0] = ((const volatile s32 *)&frame->pos)[0];
        ((volatile s32 *)&((volatile struct WalkToWaypointArgs *)alignArgs)->pos)[1] = ((const volatile s32 *)&frame->pos)[1];
        ((volatile s32 *)&((volatile struct WalkToWaypointArgs *)alignArgs)->pos)[2] = ((const volatile s32 *)&frame->pos)[2];
        ((volatile s32 *)&((volatile struct WalkToWaypointArgs *)alignArgs)->dir)[0] = ((const volatile s32 *)&frame->dir)[0];
        ((volatile s32 *)&((volatile struct WalkToWaypointArgs *)alignArgs)->dir)[1] = ((const volatile s32 *)&frame->dir)[1];
        ((volatile s32 *)&((volatile struct WalkToWaypointArgs *)alignArgs)->dir)[2] = ((const volatile s32 *)&frame->dir)[2];
        alignArgs->blendOut = 6.0f;
        alignArgs->startTime = 0;
        alignArgs->blendIn = 6.0f;
        alignArgs->speed = 1.0f;
        alignArgs->mode = ANIMCON_StopMatching;
        alignArgs->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (ScriptImports.Scene__Getdistancebetweenobjects(vars->dishItem, vars->dishSpot) < 40.0f) {
            frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->pickupAnim, eMeta_PICKUP);
            frame->putdownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->putdownAnim, eMeta_PUT_DOWN);
            vars->flags &= ~0x1000U;
            ((volatile struct TargetRefArgs *)pFrame->m_pNextVariables)->target = vars->dishSpot;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 4: {
            volatile struct MetaAnimArgs *animArgs = (volatile struct MetaAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->pickupAnim;
            animArgs->mode = 0x8001;
            animArgs->startFrame = 0.0f;
            animArgs->endFrame = (f32)(s16)frame->pickupFrame;
            animArgs->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        case 5: {
            volatile struct ItemUseArgs *useArgs = (volatile struct ItemUseArgs *)pFrame->m_pNextVariables;
            useArgs->actor = pSS->m_rThis;
            useArgs->item = vars->dishItem;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToLeftHand_fc);
            return SC_CONTINUE;
        }
        case 6:
            frame->flags.b1 = ((const struct ItemUseArgs *)pFrame->m_pNextVariables)->result.b0;
            if (!frame->flags.b1) {
                frame->retryCount = 0;
                for (;;) {
                case 7:
                case 10:
                    if ((s8)frame->retryCount >= 5) {
                        break;
                    }
                    ((volatile struct TargetRefArgs *)pFrame->m_pNextVariables)->target = 0;
                    __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
                    return SC_CONTINUE;
                case 8:
                case 9:
                    frame->retryCount++;
                    if (__ob_rt_check_timeout(pSS, 10)) {
                        return 0.0f;
                    }
                }
            case 11:
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Chef_ServeMeatState;
                __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 12: {
            volatile struct MetaAnimArgs *animArgs;
            ScriptImports.Item__Showitem(vars->dishItem);
            animArgs = (volatile struct MetaAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->pickupAnim;
            animArgs->mode = 0x8001;
            animArgs->startFrame = (f32)(s16)frame->pickupFrame;
            animArgs->endFrame = -1.0f;
            animArgs->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        case 13:
            __ob_rt_call(pSS, pFrame, 14, &M11_M11_Chef_PlayKitchenComment_fc);
            return SC_CONTINUE;
        case 14:
            frame->stirCount = 0;
            for (;;) {
            case 15:
            case 18:
                if ((s8)frame->stirCount >= 6) {
                    break;
                }
                {
                    volatile struct MetaAnimArgs *animArgs = (volatile struct MetaAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = vars->stirAnim;
                    animArgs->mode = 0x8001;
                    animArgs->startFrame = 0.0f;
                    animArgs->endFrame = -1.0f;
                    animArgs->speed = 1.0f;
                    __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                    return SC_CONTINUE;
                }
            case 16:
            case 17:
                frame->stirCount++;
                if (__ob_rt_check_timeout(pSS, 18)) {
                    return 0.0f;
                }
            }
        case 19: {
            volatile struct MetaAnimArgs *animArgs = (volatile struct MetaAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->putdownAnim;
            animArgs->mode = 0x8001;
            animArgs->startFrame = 0.0f;
            animArgs->endFrame = (f32)(s16)frame->putdownFrame;
            animArgs->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        case 20: {
            volatile struct ItemUseArgs *useArgs = (volatile struct ItemUseArgs *)pFrame->m_pNextVariables;
            useArgs->actor = pSS->m_rThis;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            useArgs->item = vars->dishItem;
            __ob_rt_call(pSS, pFrame, 21, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
        case 21: {
            volatile struct MetaAnimArgs *animArgs;
            frame->flags.b0 = ((const struct ItemUseArgs *)pFrame->m_pNextVariables)->result.b0;
            ScriptImports.Zhm3Actor__Makeiteminvisible(pSS->m_rThis, vars->dishItem);
            frame->itemRef = vars->dishItem;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            ScriptImports.Zgeom__Copyobjectposdir(frame->itemRef, vars->dishSpot);
            animArgs = (volatile struct MetaAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->putdownAnim;
            animArgs->mode = 1;
            animArgs->startFrame = (f32)(s16)frame->putdownFrame;
            animArgs->endFrame = -1.0f;
            animArgs->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        case 22: {
            volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)pFrame->m_pNextVariables;
            standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 23, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        case 23:
            pFrame->m_lFunctionIndex = 24;
            return 2.0f;
        case 24:;
        } else {
            ((volatile struct TargetRefArgs *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 25, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 25:;
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Chef_ServeMeatState;
        __ob_rt_call_state(pSS, pFrame, 26, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 26:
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

f32 M11_M11_Chef_PutMeatOnTray(ScriptState *pSS) {
    Alllevels_Human_DetachItemFromRightHand_Frame *next;
    LocalVarEntry *pFrame;
    M11_M11_Chef_PutMeatOnTray_Frame *frame;
    const volatile M11_M11_Chef_PutMeatOnTray_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Chef_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Chef_PutMeatOnTray_Frame *)pFrame;
    vframe = (const volatile M11_M11_Chef_PutMeatOnTray_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_DetachItemFromRightHand_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_DetachItemFromRightHand_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Iscontainercontainsitem(pScriptVariables->tray, pScriptVariables->meat)) {
            break;
        }
        frame->owner = ScriptImports.Item__Getowner(pScriptVariables->meat);
        if (vframe->owner != 0) {
            next = (Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables;
            next->actor = vframe->owner;
            next->item = pScriptVariables->meat;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DetachItemFromRightHand_fc);
            return SC_CONTINUE;
        }
put_meat_on_tray:
        ScriptImports.Item__Insertitemincontainer(pScriptVariables->meat, pScriptVariables->tray);
        break;
    case 2:
        frame->detachResult = (frame->detachResult & ~1) | (*(volatile u8 *)&((Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Item__Setowner(0, pScriptVariables->meat);
        goto put_meat_on_tray;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Chef_ServeMeatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Chef_Variables *pScriptVariables;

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

f32 M11_M11_Chef_ServeMeatState_destroy(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 detached;
        u8 padding[3];
        REF actor;
        REF item;
        u8 flags;
        u8 flagsPadding[3];
    } DetachArguments;
    typedef char check_detach_arguments[(sizeof(void *) != 4 || sizeof(DetachArguments) == 0x24) ? 1 : -1];
    LocalVarEntry *pFrame;
    volatile M11_M11_Chef_ServeMeatState_destroy_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Chef_Variables *chef;
    REF trayOwner;
    REF meatOwner;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Chef_ServeMeatState_destroy_Frame *)pFrame;
    chef = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(DetachArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(DetachArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        chef->lookAtEnabled = 1;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        trayOwner = ScriptImports.Item__Getowner(chef->tray);
        if (trayOwner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(trayOwner);
        }
        if (ScriptImports.Item__Iscontainercontainsitem(chef->tray, chef->meat)) {
            break;
        }
        meatOwner = ScriptImports.Item__Getowner(chef->meat);
        if (meatOwner == pSS->m_rThis) {
            Alllevels_Human_DetachItemFromRightHand_Frame *detach = (Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables;
            detach->actor = meatOwner;
            detach->item = chef->meat;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromRightHand_fc);
            return SC_CONTINUE;
        }
        if (ScriptImports.Item__Getowner(chef->meat) == 0) {
            ScriptImports.Item__Insertitemincontainer(chef->meat, chef->tray);
        }
        break;
    case 3:
        vframe->meatDetached = ((DetachArguments *)pFrame->m_pNextVariables)->detached;
        ScriptImports.Item__Insertitemincontainer(chef->meat, chef->tray);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M11_M11_Chef_PlayBathroomComment_Frame M11_M11_Chef_PlayBathroomComment;
    M11_M11_Chef_PlayKitchenComment_Frame M11_M11_Chef_PlayKitchenComment;
    M11_M11_Chef_PutMeatOnTray_Frame M11_M11_Chef_PutMeatOnTray;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Chef_ServeMeatState_run_Children;

f32 M11_M11_Chef_ServeMeatState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ChefVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M11_M11_Chef_Variables, chefFlags) - SC_MEMBER_OFFSET(M11_M11_Chef_Variables, lastVisualFlags)];
        ScriptFlagWord chefFlags;
        u8 pad_294[SC_MEMBER_OFFSET(M11_M11_Chef_Variables, importedRef298) - SC_MEMBER_OFFSET(M11_M11_Chef_Variables, stovePoint)];
        REF tablePoint;
        u8 pad_29C[SC_MEMBER_OFFSET(M11_M11_Chef_Variables, tray) - SC_MEMBER_OFFSET(M11_M11_Chef_Variables, dishItem)];
        REF trayItem;
        REF lidItem;
        u8 pad_2A8[SC_MEMBER_OFFSET(M11_M11_Chef_Variables, animation) - SC_MEMBER_OFFSET(M11_M11_Chef_Variables, stirAnim)];
        anim serveAnim;
        u8 pad_2B0[SC_MEMBER_OFFSET(M11_M11_Chef_Variables, trayStartRef) - SC_MEMBER_OFFSET(M11_M11_Chef_Variables, dishSpot)];
        REF tableSpot;
    };
    struct ChefServeFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15;
        volatile u16 pickupFrame;
        volatile u16 putdownFrame;
        u8 pad_1A[SC_MEMBER_OFFSET(M11_M11_Chef_ServeMeatState_run_Frame, moveResult) - SC_MEMBER_OFFSET(M11_M11_Chef_ServeMeatState_run_Frame, unknown1A)];
        SC_POINTER_TYPED_WORD(void *volatile) moveResult;
        volatile REF pointRef;
        volatile REF itemRef;
        v3 dir;
        v3 pos;
    };
    struct MoveToPointArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct AlignAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 blendIn;
        f32 blendOut;
        f32 speed;
        s32 startTime;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        u8 pad_2E[2];
        v3 dir;
        v3 pos;
    };
    struct LookAtIfNotAlreadyArgs {
        LocalVarEntry header;
        s32 mode;
        f32 blendIn;
        f32 blendOut;
        f32 speed;
        s32 startTime;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        u8 pad_2E[2];
        v3 dir;
        v3 pos;
    };
    struct TargetRefArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct MetaAnimArgs {
        LocalVarEntry header;
        u32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    };
    struct ItemUseArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    typedef char check_chef_s3_layout[(sizeof(void *) != 4 || (sizeof(struct ChefVars) == 0x2B8 && sizeof(struct ChefServeFrame) == 0x40 && sizeof(struct MoveToPointArgs) == 0x24 && sizeof(struct AlignAnimArgs) == 0x48 && sizeof(struct MetaAnimArgs) == 0x28 && sizeof(struct ItemUseArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct ChefVars *vars = (struct ChefVars *)pSS->m_pScriptVariables;
    struct ChefServeFrame *frame = (struct ChefServeFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Chef_ServeMeatState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Chef_ServeMeatState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToPointArgs *moveArgs = (volatile struct MoveToPointArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->tablePoint;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((const struct MoveToPointArgs *)pFrame->m_pNextVariables)->result;
        frame->pointRef = vars->tablePoint;
        ScriptImports.Zgeom__Getposdir(frame->pointRef, &frame->pos, &frame->dir);
        ScriptImports.Math__Vneg(&frame->dir);
        ((volatile v3 *)&frame->dir)->y = 0.0f;
        vars->baseFlags.word &= ~0x1000U;
        ((volatile struct TargetRefArgs *)pFrame->m_pNextVariables)->target = vars->trayItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3: {
        volatile struct AlignAnimArgs *alignArgs = (volatile struct AlignAnimArgs *)pFrame->m_pNextVariables;
        alignArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile s32 *)&((volatile struct LookAtIfNotAlreadyArgs *)alignArgs)->pos)[0] = ((const volatile s32 *)&frame->pos)[0];
        ((volatile s32 *)&((volatile struct LookAtIfNotAlreadyArgs *)alignArgs)->pos)[1] = ((const volatile s32 *)&frame->pos)[1];
        ((volatile s32 *)&((volatile struct LookAtIfNotAlreadyArgs *)alignArgs)->pos)[2] = ((const volatile s32 *)&frame->pos)[2];
        ((volatile s32 *)&((volatile struct LookAtIfNotAlreadyArgs *)alignArgs)->dir)[0] = ((const volatile s32 *)&frame->dir)[0];
        ((volatile s32 *)&((volatile struct LookAtIfNotAlreadyArgs *)alignArgs)->dir)[1] = ((const volatile s32 *)&frame->dir)[1];
        ((volatile s32 *)&((volatile struct LookAtIfNotAlreadyArgs *)alignArgs)->dir)[2] = ((const volatile s32 *)&frame->dir)[2];
        alignArgs->blendOut = 6.0f;
        alignArgs->startTime = 0;
        alignArgs->blendIn = 6.0f;
        alignArgs->speed = 1.0f;
        alignArgs->mode = ANIMCON_StopMatching;
        alignArgs->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct MetaAnimArgs *animArgs;
        frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->serveAnim, eMeta_PICKUP);
        frame->putdownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->serveAnim, eMeta_PUT_DOWN);
        animArgs = (volatile struct MetaAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->serveAnim;
        animArgs->mode = 1;
        animArgs->startFrame = 0.0f;
        animArgs->endFrame = (f32)(s16)frame->pickupFrame;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile struct ItemUseArgs *useArgs = (volatile struct ItemUseArgs *)pFrame->m_pNextVariables;
        useArgs->actor = pSS->m_rThis;
        useArgs->item = vars->trayItem;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6: {
        struct ItemUseArgs *useArgs = (struct ItemUseArgs *)pFrame->m_pNextVariables;
        frame->flags.b2 = useArgs->result.b0;
        if (frame->flags.b2) {
            __ob_rt_call(pSS, pFrame, 7, &M11_M11_Chef_PutMeatOnTray_fc);
            return SC_CONTINUE;
        case 7:
            __ob_rt_call(pSS, pFrame, 8, &M11_M11_Chef_PlayKitchenComment_fc);
            return SC_CONTINUE;
        case 8: {
            volatile struct ItemUseArgs *useArgs2;
            ScriptImports.Item__Removeitemfromcontainer(vars->lidItem, vars->trayItem);
            useArgs2 = (volatile struct ItemUseArgs *)pFrame->m_pNextVariables;
            useArgs2->actor = pSS->m_rThis;
            useArgs2->item = vars->lidItem;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        }
        case 9: {
            struct ItemUseArgs *useArgs2 = (struct ItemUseArgs *)pFrame->m_pNextVariables;
            volatile struct MetaAnimArgs *animArgs = (volatile struct MetaAnimArgs *)useArgs2;
            frame->flags.b3 = useArgs2->result.b0;
            animArgs->clip = vars->serveAnim;
            animArgs->mode = 1;
            animArgs->startFrame = (f32)(s16)frame->pickupFrame;
            animArgs->endFrame = (f32)(s16)frame->putdownFrame;
            animArgs->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        case 10: {
            volatile struct ItemUseArgs *useArgs2 = (volatile struct ItemUseArgs *)pFrame->m_pNextVariables;
            useArgs2->actor = pSS->m_rThis;
            useArgs2->item = vars->lidItem;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_DetachItemFromRightHand_fc);
            return SC_CONTINUE;
        }
        case 11: {
            volatile struct ItemUseArgs *useArgs2;
            frame->flags.b0 = ((const struct ItemUseArgs *)pFrame->m_pNextVariables)->result.b0;
            ScriptImports.Item__Insertitemincontainer(vars->lidItem, vars->trayItem);
            useArgs2 = (volatile struct ItemUseArgs *)pFrame->m_pNextVariables;
            useArgs2->actor = pSS->m_rThis;
            useArgs2->item = vars->trayItem;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
        case 12: {
            volatile struct MetaAnimArgs *animArgs;
            frame->flags.b1 = ((const struct ItemUseArgs *)pFrame->m_pNextVariables)->result.b0;
            frame->itemRef = vars->trayItem;
            ScriptImports.Zgeom__Copyobjectposdir(frame->itemRef, vars->tableSpot);
            animArgs = (volatile struct MetaAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->serveAnim;
            animArgs->mode = 1;
            animArgs->startFrame = (f32)(s16)frame->putdownFrame;
            animArgs->endFrame = -1.0f;
            animArgs->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        case 13:;
        } else {
            ((volatile struct TargetRefArgs *)useArgs)->target = 0;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 14:;
        }
        if (vars->chefFlags.bits.b0 && ScriptImports.Engine__Random() < 0.5f) {
            __ob_rt_call(pSS, pFrame, 15, &M11_M11_Chef_PlayBathroomComment_fc);
            return SC_CONTINUE;
        case 15:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 16:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Chef_ReturnToCookingState;
        __ob_rt_call_state(pSS, pFrame, 17, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 17:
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

f32 M11_M11_Chef_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Chef_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Chef_ReturnToCookingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Chef_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M11_M11_Chef_ReturnToCookingState;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Chef_ReturnToCookingState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Chef_CookState;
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

f32 M11_M11_Chef_PlayKitchenComment(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } KitchenCommentFrame;
    typedef char check_kitchen_comment_frame[(sizeof(void *) != 4 || sizeof(KitchenCommentFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    KitchenCommentFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (KitchenCommentFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) && !(ScriptImports.Engine__Random() < 0.8f)) {
            frame->roll = ScriptImports.Engine__Random() * 4.0f;
            if (frame->roll < 2.0f) {
                if (frame->roll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/ChefComments/M11_CC_01Chef");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/ChefComments/M11_CC_02Chef");
                }
            } else {
                if (frame->roll < 3.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/ChefComments/M11_CC_03Chef");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/ChefComments/M11_CC_04Chef");
                }
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Chef_PlayBathroomComment(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 roll;
    } BathroomCommentFrame;
    typedef char check_bathroom_comment_frame[(sizeof(void *) != 4 || sizeof(BathroomCommentFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    M11_M11_Chef_PlayBathroomComment_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Chef_PlayBathroomComment_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            ((volatile BathroomCommentFrame *)frame)->roll = ScriptImports.Engine__Random() * 2.0f;
            if (frame->roll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/ChefGoesToBathroom/M11_CGTB_01Chef");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/ChefGoesToBathroom/M11_CGTB_02Chef");
            }
        }
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Chef_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M11_M11_Chef_on_waypointnotify(pSS, msg, pData);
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

f32 M11_M11_Chef_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Chef_root_enter_fc);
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

void M11_M11_Chef_StaticImports(ScriptState *pSS) {
}

void M11_M11_Chef_Initialize(void) {
}

void M11_M11_Chef_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Chef_UnpackStaticResources(ScriptState *pSS) {
}
