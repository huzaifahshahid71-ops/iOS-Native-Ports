#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"
#include "module-support.h"

#define M05_M05_CATERER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 all; \
        struct { \
            u8 checkedInside : 1; \
            u8 droppedItem : 1; \
            u8 reactedToPoison : 1; \
            u8 donutsPoisoned : 1; \
            u8 reactedToWeapons : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF trackedTemplate; \
    REF activeTray; \
    REF trayItem; \
    REF donutGuard; \
    REF item2; \
    REF servicePoint; \
    REF kitchenPoint; \
    REF waypointD; \
    REF door; \
    REF knockDoorWaypoint; \
    s32 doorTrayWaypoint; \
    REF doorPoint; \
    s32 target3; \
    REF routeStart; \
    anim knockOnDoor; \
    anim groundPickupAnim; \
    anim pickupAnim; \
    anim putDownBox; \
    anim putdownAnim; \
    anim idleUpperBodyAnim; \
    REF dropPointList; \
    REF trayList; \
    REF primaryTray; \
    REF secondaryTray;

typedef struct {
    M05_M05_CATERER_VARIABLES
} M05_M05_Caterer_Variables;
typedef char check_m05_m05_caterer_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_Variables) == 0x2e8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 tray;
    u32 ref;
} M05_M05_Caterer_PlaceTrays_Frame;
typedef char check_m05_m05_caterer_placetrays_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_PlaceTrays_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 move4Result;
    s32 move5Result;
    s32 move1Result;
    s32 move2Result;
    s32 move3Result;
} M05_M05_Caterer_BringTrayToDoorState_run_Frame;
typedef char check_m05_m05_caterer_bringtraytodoorstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_BringTrayToDoorState_run_Frame) == 0x28) ? 1 : -1];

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
    u8 unknown18[12];
} M05_M05_Caterer_PickUpActiveTrayState_run_Frame;
typedef char check_m05_m05_caterer_pickupactivetraystate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_PickUpActiveTrayState_run_Frame) == 0x24) ? 1 : -1];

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
    s32 approachResult;
} M05_M05_Caterer_PickUpTrayFromGroundState_run_Frame;
typedef char check_m05_m05_caterer_pickuptrayfromgroundstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_PickUpTrayFromGroundState_run_Frame) == 0x1c) ? 1 : -1];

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
    u8 unknown18[8];
} M05_M05_Caterer_PickUpTrayState_run_Frame;
typedef char check_m05_m05_caterer_pickuptraystate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_PickUpTrayState_run_Frame) == 0x20) ? 1 : -1];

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
    f32 breakRoll;
    REF dropPoint;
    u8 unknown20[16];
    REF placedTray;
} M05_M05_Caterer_PutDownTrayState_run_Frame;
typedef char check_m05_m05_caterer_putdowntraystate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_PutDownTrayState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M05_M05_Caterer_PlaceDonutsState_run_Frame;
typedef char check_m05_m05_caterer_placedonutsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_PlaceDonutsState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 routeStartResult;
    s32 routeEndResult;
} M05_M05_Caterer_WalkRouteWithTrayState_run_Frame;
typedef char check_m05_m05_caterer_walkroutewithtraystate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_WalkRouteWithTrayState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 result2;
} M05_M05_Caterer_CheckTrayAtDoorState_run_Frame;
typedef char check_m05_m05_caterer_checktrayatdoorstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_CheckTrayAtDoorState_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 chaseResult;
    f32 alertDeadline;
    s32 trayApproachResult;
} M05_M05_Caterer_TrayAlertReactionState_run_Frame;
typedef char check_m05_m05_caterer_trayalertreactionstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_TrayAlertReactionState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M05_M05_Caterer_KnockOnDoorState_run_Frame;
typedef char check_m05_m05_caterer_knockondoorstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Caterer_KnockOnDoorState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_02;
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M05_M05_Caterer_CheckTrayForWeaponsOrPoison_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_ShowActiveTray_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_PlaceTrays_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_AlertStandState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_AlertStandState_run_fc;
const STATECONTROLLER M05_M05_Caterer_AlertStandState;
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpTrayState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpTrayState_run_fc;
const STATECONTROLLER M05_M05_Caterer_PickUpTrayState;
const FUNCTIONCONTROLLER M05_M05_Caterer_PutDownTrayState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_PutDownTrayState_run_fc;
const STATECONTROLLER M05_M05_Caterer_PutDownTrayState;
const FUNCTIONCONTROLLER M05_M05_Caterer_PlaceDonutsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_PlaceDonutsState_run_fc;
const STATECONTROLLER M05_M05_Caterer_PlaceDonutsState;
const FUNCTIONCONTROLLER M05_M05_Caterer_WalkRouteWithTrayState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_WalkRouteWithTrayState_run_fc;
const STATECONTROLLER M05_M05_Caterer_WalkRouteWithTrayState;
const FUNCTIONCONTROLLER M05_M05_Caterer_CheckTrayAtDoorState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_CheckTrayAtDoorState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_CheckTrayAtDoorState_run_fc;
const STATECONTROLLER M05_M05_Caterer_CheckTrayAtDoorState;
const FUNCTIONCONTROLLER M05_M05_Caterer_TrayAlertReactionState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_TrayAlertReactionState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_TrayAlertReactionState_run_fc;
const STATECONTROLLER M05_M05_Caterer_TrayAlertReactionState;
const FUNCTIONCONTROLLER M05_M05_Caterer_KnockOnDoorState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_KnockOnDoorState_run_fc;
const STATECONTROLLER M05_M05_Caterer_KnockOnDoorState;
const FUNCTIONCONTROLLER M05_M05_Caterer_BringTrayToDoorState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_BringTrayToDoorState_run_fc;
const STATECONTROLLER M05_M05_Caterer_BringTrayToDoorState;
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpActiveTrayState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpActiveTrayState_run_fc;
const STATECONTROLLER M05_M05_Caterer_PickUpActiveTrayState;
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpTrayFromGroundState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpTrayFromGroundState_run_fc;
const STATECONTROLLER M05_M05_Caterer_PickUpTrayFromGroundState;
const STATECONTROLLER M05_M05_Caterer_state1;
const FUNCTIONCONTROLLER M05_M05_Caterer_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M05_M05_Caterer_root_run_fc;
const STATECONTROLLER M05_M05_Caterer_root;
f32 M05_M05_Caterer_CheckTrayForWeaponsOrPoison(ScriptState *pSS);
f32 M05_M05_Caterer_ShowActiveTray(ScriptState *pSS);
f32 M05_M05_Caterer_root_enter(ScriptState *pSS);
void M05_M05_Caterer_Imports(ScriptState *pSS);
f32 M05_M05_Caterer_PlaceTrays(ScriptState *pSS);
void M05_M05_Caterer_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Caterer_on_m05_donutspoisoned(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Caterer_AlertStandState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_AlertStandState_run(ScriptState *pSS);
f32 M05_M05_Caterer_PickUpTrayState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_PickUpTrayState_run(ScriptState *pSS);
f32 M05_M05_Caterer_PutDownTrayState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_PutDownTrayState_run(ScriptState *pSS);
f32 M05_M05_Caterer_PlaceDonutsState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_PlaceDonutsState_run(ScriptState *pSS);
f32 M05_M05_Caterer_WalkRouteWithTrayState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_WalkRouteWithTrayState_run(ScriptState *pSS);
f32 M05_M05_Caterer_CheckTrayAtDoorState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_CheckTrayAtDoorState_destroy(ScriptState *pSS);
f32 M05_M05_Caterer_CheckTrayAtDoorState_run(ScriptState *pSS);
f32 M05_M05_Caterer_TrayAlertReactionState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_TrayAlertReactionState_destroy(ScriptState *pSS);
f32 M05_M05_Caterer_TrayAlertReactionState_run(ScriptState *pSS);
f32 M05_M05_Caterer_KnockOnDoorState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_KnockOnDoorState_run(ScriptState *pSS);
f32 M05_M05_Caterer_BringTrayToDoorState_enter(ScriptState *pSS);
void M05_M05_Caterer_BringTrayToDoorState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Caterer_BringTrayToDoorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Caterer_BringTrayToDoorState_run(ScriptState *pSS);
void M05_M05_Caterer_AlertStandState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Caterer_AlertStandState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Caterer_PickUpActiveTrayState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_PickUpActiveTrayState_run(ScriptState *pSS);
f32 M05_M05_Caterer_PickUpTrayFromGroundState_enter(ScriptState *pSS);
f32 M05_M05_Caterer_PickUpTrayFromGroundState_run(ScriptState *pSS);
f32 M05_M05_Caterer_OnFleeStarted(ScriptState *pSS);
f32 M05_M05_Caterer_ReactToThreateningPerception(ScriptState *pSS);
void M05_M05_Caterer_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Caterer_root_run(ScriptState *pSS);
void M05_M05_Caterer_StaticImports(ScriptState *pSS);
void M05_M05_Caterer_Initialize(void);
void M05_M05_Caterer_UnpackResources(ScriptState *pSS);
void M05_M05_Caterer_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Caterer_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &M05_M05_Caterer_ReactToThreateningPerception_fc,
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
    &M05_M05_Caterer_OnFleeStarted_fc,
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
    &M05_M05_Caterer_PlaceTrays_fc,
};
enum {
    VSlot_SetAlertLevel = 0
};
static const STATECONTROLLER *const M05_M05_Caterer_virtual_states[] = {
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
const FUNCTIONCONTROLLER M05_M05_Caterer_CheckTrayForWeaponsOrPoison_fc = { M05_M05_Caterer_CheckTrayForWeaponsOrPoison, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_ShowActiveTray_fc = { M05_M05_Caterer_ShowActiveTray, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_root_enter_fc = { M05_M05_Caterer_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PlaceTrays_fc = { M05_M05_Caterer_PlaceTrays, sizeof(M05_M05_Caterer_PlaceTrays_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_PlaceTrays_Frame, tray), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_AlertStandState_enter_fc = { M05_M05_Caterer_AlertStandState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_AlertStandState_run_fc = { M05_M05_Caterer_AlertStandState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpTrayState_enter_fc = { M05_M05_Caterer_PickUpTrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpTrayState_run_fc = { M05_M05_Caterer_PickUpTrayState_run, sizeof(M05_M05_Caterer_PickUpTrayState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_PickUpTrayState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PutDownTrayState_enter_fc = { M05_M05_Caterer_PutDownTrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PutDownTrayState_run_fc = { M05_M05_Caterer_PutDownTrayState_run, sizeof(M05_M05_Caterer_PutDownTrayState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_PutDownTrayState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PlaceDonutsState_enter_fc = { M05_M05_Caterer_PlaceDonutsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PlaceDonutsState_run_fc = { M05_M05_Caterer_PlaceDonutsState_run, sizeof(M05_M05_Caterer_PlaceDonutsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_PlaceDonutsState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_WalkRouteWithTrayState_enter_fc = { M05_M05_Caterer_WalkRouteWithTrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_WalkRouteWithTrayState_run_fc = { M05_M05_Caterer_WalkRouteWithTrayState_run, sizeof(M05_M05_Caterer_WalkRouteWithTrayState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_WalkRouteWithTrayState_run_Frame, routeStartResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_CheckTrayAtDoorState_enter_fc = { M05_M05_Caterer_CheckTrayAtDoorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_CheckTrayAtDoorState_destroy_fc = { M05_M05_Caterer_CheckTrayAtDoorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_CheckTrayAtDoorState_run_fc = { M05_M05_Caterer_CheckTrayAtDoorState_run, sizeof(M05_M05_Caterer_CheckTrayAtDoorState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_CheckTrayAtDoorState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_TrayAlertReactionState_enter_fc = { M05_M05_Caterer_TrayAlertReactionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_TrayAlertReactionState_destroy_fc = { M05_M05_Caterer_TrayAlertReactionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_TrayAlertReactionState_run_fc = { M05_M05_Caterer_TrayAlertReactionState_run, sizeof(M05_M05_Caterer_TrayAlertReactionState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_TrayAlertReactionState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_KnockOnDoorState_enter_fc = { M05_M05_Caterer_KnockOnDoorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_KnockOnDoorState_run_fc = { M05_M05_Caterer_KnockOnDoorState_run, sizeof(M05_M05_Caterer_KnockOnDoorState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_KnockOnDoorState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_BringTrayToDoorState_enter_fc = { M05_M05_Caterer_BringTrayToDoorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_BringTrayToDoorState_run_fc = { M05_M05_Caterer_BringTrayToDoorState_run, sizeof(M05_M05_Caterer_BringTrayToDoorState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_BringTrayToDoorState_run_Frame, move4Result), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpActiveTrayState_enter_fc = { M05_M05_Caterer_PickUpActiveTrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpActiveTrayState_run_fc = { M05_M05_Caterer_PickUpActiveTrayState_run, sizeof(M05_M05_Caterer_PickUpActiveTrayState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_PickUpActiveTrayState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpTrayFromGroundState_enter_fc = { M05_M05_Caterer_PickUpTrayFromGroundState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_PickUpTrayFromGroundState_run_fc = { M05_M05_Caterer_PickUpTrayFromGroundState_run, sizeof(M05_M05_Caterer_PickUpTrayFromGroundState_run_Frame), SC_LOCALS_SIZE(M05_M05_Caterer_PickUpTrayFromGroundState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_OnFleeStarted_fc = { M05_M05_Caterer_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_ReactToThreateningPerception_fc = { M05_M05_Caterer_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Caterer_root_run_fc = { M05_M05_Caterer_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Caterer_root = { &M05_M05_Caterer_root_run_fc, &M05_M05_Caterer_root_enter_fc, 0, 0, M05_M05_Caterer_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M05_M05_Caterer_AlertStandState = { &M05_M05_Caterer_AlertStandState_run_fc, &M05_M05_Caterer_AlertStandState_enter_fc, 0, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_PickUpTrayState = { &M05_M05_Caterer_PickUpTrayState_run_fc, &M05_M05_Caterer_PickUpTrayState_enter_fc, 0, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_PutDownTrayState = { &M05_M05_Caterer_PutDownTrayState_run_fc, &M05_M05_Caterer_PutDownTrayState_enter_fc, 0, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_PlaceDonutsState = { &M05_M05_Caterer_PlaceDonutsState_run_fc, &M05_M05_Caterer_PlaceDonutsState_enter_fc, 0, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_WalkRouteWithTrayState = { &M05_M05_Caterer_WalkRouteWithTrayState_run_fc, &M05_M05_Caterer_WalkRouteWithTrayState_enter_fc, 0, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_CheckTrayAtDoorState = { &M05_M05_Caterer_CheckTrayAtDoorState_run_fc, &M05_M05_Caterer_CheckTrayAtDoorState_enter_fc, &M05_M05_Caterer_CheckTrayAtDoorState_destroy_fc, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_TrayAlertReactionState = { &M05_M05_Caterer_TrayAlertReactionState_run_fc, &M05_M05_Caterer_TrayAlertReactionState_enter_fc, &M05_M05_Caterer_TrayAlertReactionState_destroy_fc, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_KnockOnDoorState = { &M05_M05_Caterer_KnockOnDoorState_run_fc, &M05_M05_Caterer_KnockOnDoorState_enter_fc, 0, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_BringTrayToDoorState = { &M05_M05_Caterer_BringTrayToDoorState_run_fc, &M05_M05_Caterer_BringTrayToDoorState_enter_fc, 0, M05_M05_Caterer_BringTrayToDoorState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_PickUpActiveTrayState = { &M05_M05_Caterer_PickUpActiveTrayState_run_fc, &M05_M05_Caterer_PickUpActiveTrayState_enter_fc, 0, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_PickUpTrayFromGroundState = { &M05_M05_Caterer_PickUpTrayFromGroundState_run_fc, &M05_M05_Caterer_PickUpTrayFromGroundState_enter_fc, 0, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 3, 5, &M05_M05_Caterer_state1, 0 };
const STATECONTROLLER M05_M05_Caterer_state1 = { &SuspendState_run_fc, 0, 0, M05_M05_Caterer_AlertStandState_messages, M05_M05_Caterer_functions, 2, 5, &M05_M05_Caterer_root, 0 };
static const SCRIPTIMPORT M05_M05_Caterer_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Caterer_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Caterer = {
    "M05_M05_Caterer",
    sizeof(M05_M05_Caterer_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M05_M05_Caterer_root,
    &__ob_script_Alllevels_Civilian,
    M05_M05_Caterer_virtual_states,
    M05_M05_Caterer_ProcessMessage,
    M05_M05_Caterer_Initialize,
    M05_M05_Caterer_statics,
    M05_M05_Caterer_Imports,
    M05_M05_Caterer_StaticImports,
    M05_M05_Caterer_UnpackResources,
    M05_M05_Caterer_UnpackStaticResources,
    M05_M05_Caterer_properties
};

f32 M05_M05_Caterer_CheckTrayForWeaponsOrPoison(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Caterer_Variables *pScriptVariables;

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
        if (!(pScriptVariables->all & 0x10) && ScriptImports.Item__Containweapons(pScriptVariables->secondaryTray) != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_PickUpActiveTrayState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (!(pScriptVariables->all & 4) && ScriptImports.Zhm3Actor__Getiteminfectiontype(pSS->m_rThis, pScriptVariables->item2) != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_PickUpTrayState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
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

f32 M05_M05_Caterer_ShowActiveTray(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Makeitemvisible(pSS->m_rThis, pScriptVariables->activeTray);
        pFrame->m_lFunctionIndex = 2;
        return 2.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M05_M05_Caterer_PlaceTrays_Frame M05_M05_Caterer_PlaceTrays;
} M05_M05_Caterer_root_enter_Children;

f32 M05_M05_Caterer_root_enter(ScriptState *pSS) {
    typedef struct {
        u8 beforeState[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, idleState)];
        const STATECONTROLLER *currentState;
        u8 beforeAlertLevel[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, perception.level) - SC_MEMBER_END(M05_M05_Caterer_Variables, idleState)];
        u32 alertLevel;
        u8 beforeFlags[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, all) - SC_MEMBER_END(M05_M05_Caterer_Variables, perception.level)];
        union {
            u32 all;
            struct SC_GCC_LAYOUT {
                u32 checkedInside : 1;
                u32 droppedItem : 1;
                u32 reactedToPoison : 1;
                u32 donutsPoisoned : 1;
                u32 reactedToWeapons : 1;
                u32 : 11;
                u8 stage;
            } bits;
        } flags;
        REF itemTemplate;
        REF carriedItem;
        u8 beforeRoute[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, doorPoint) - SC_MEMBER_END(M05_M05_Caterer_Variables, activeTray)];
        REF routeEnd;
        u8 beforeRouteStart[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, routeStart) - SC_MEMBER_END(M05_M05_Caterer_Variables, doorPoint)];
        REF routeStart;
        anim knockOnDoor;
        anim pickUpBox;
        anim pickUpBox75;
        anim putDownBox;
        anim putDownBox75;
        anim scratchHead;
    } CatererVariables;
    typedef char check_caterer_variables[(sizeof(void *) != 4 ||
                                             (sizeof(CatererVariables) == 0x2D8 &&
                                                 SC_MEMBER_OFFSET(CatererVariables, alertLevel) == 0x68 &&
                                                 SC_MEMBER_OFFSET(CatererVariables, flags.bits.stage) == 0x292 &&
                                                 SC_MEMBER_OFFSET(CatererVariables, itemTemplate) == 0x294 &&
                                                 SC_MEMBER_OFFSET(CatererVariables, routeEnd) == 0x2C0 &&
                                                 SC_MEMBER_OFFSET(CatererVariables, routeStart) == 0x2C8 &&
                                                 SC_MEMBER_OFFSET(CatererVariables, knockOnDoor) == 0x2CC))
            ? 1
            : -1];
    enum { DroppedItem = 1 << 1,
        ReactedToWeapons = 1 << 4 };
    enum { ChildFrameSize = sizeof(M05_M05_Caterer_root_enter_Children),
        InitialStage = 2 };
    LocalVarEntry *pFrame;
    CatererVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->carriedItem = 0;
        variables->flags.bits.donutsPoisoned = 0;
        variables->flags.bits.droppedItem = 0;
        variables->flags.bits.reactedToPoison = 0;
        variables->flags.bits.reactedToWeapons = 0;
        variables->pickUpBox = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Box");
        variables->putDownBox = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PutDown_Box");
        variables->pickUpBox75 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Box_75");
        variables->putDownBox75 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PutDown_Box_75");
        variables->scratchHead = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        variables->knockOnDoor = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Knock_On_Door");
        variables->flags.bits.checkedInside = 0;
        variables->currentState = &M05_M05_Caterer_AlertStandState;
        variables->flags.bits.stage = InitialStage;
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Caterer_PlaceTrays_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Caterer_Imports(ScriptState *pSS) {
    M05_M05_Caterer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->trayItem, sizeof(pScriptVariables->trayItem));
    SF.Input(&pScriptVariables->item2, sizeof(pScriptVariables->item2));
    SF.Input(&pScriptVariables->donutGuard, sizeof(pScriptVariables->donutGuard));
    SF.Input(&pScriptVariables->kitchenPoint, sizeof(pScriptVariables->kitchenPoint));
    SF.Input(&pScriptVariables->servicePoint, sizeof(pScriptVariables->servicePoint));
    SF.Input(&pScriptVariables->trayList, sizeof(pScriptVariables->trayList));
    SF.Input(&pScriptVariables->dropPointList, sizeof(pScriptVariables->dropPointList));
    SF.Input(&pScriptVariables->primaryTray, sizeof(pScriptVariables->primaryTray));
    SF.Input(&pScriptVariables->secondaryTray, sizeof(pScriptVariables->secondaryTray));
    SF.Input(&pScriptVariables->trackedTemplate, sizeof(pScriptVariables->trackedTemplate));
    SF.Input(&pScriptVariables->waypointD, sizeof(pScriptVariables->waypointD));
    SF.Input(&pScriptVariables->knockDoorWaypoint, sizeof(pScriptVariables->knockDoorWaypoint));
    SF.Input(&pScriptVariables->door, sizeof(pScriptVariables->door));
    SF.Input(&pScriptVariables->doorPoint, sizeof(pScriptVariables->doorPoint));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->routeStart, sizeof(pScriptVariables->routeStart));
    SF.Input(&pScriptVariables->doorTrayWaypoint, sizeof(pScriptVariables->doorTrayWaypoint));
}

f32 M05_M05_Caterer_PlaceTrays(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_PlaceTrays_Frame *frame;
    const volatile M05_M05_Caterer_PlaceTrays_Frame *vframe;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Caterer_PlaceTrays_Frame *)pFrame;
    vframe = (const volatile M05_M05_Caterer_PlaceTrays_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->tray = pScriptVariables->primaryTray;
        frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->trayList, 0);
        ScriptImports.Zgeom__Copyobjectposdir(pScriptVariables->primaryTray, vframe->ref);
        frame->tray = pScriptVariables->secondaryTray;
        frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->trayList, 1);
        ScriptImports.Zgeom__Copyobjectposdir(pScriptVariables->secondaryTray, vframe->ref);
        pScriptVariables->activeTray = pScriptVariables->primaryTray;
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Caterer_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { DroppedItem = 1 << 1,
        ReactedToWeapons = 1 << 4 };
    M05_M05_Caterer_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (variables->perception.level == eInterestlevel_Neutral) {
        if (!variables->checkedInside) {
            variables->checkedInside = 1;
            ((ScriptStateChangeArguments *)frame)->target = &M05_M05_Caterer_PickUpActiveTrayState;
            __ob_rt_call_state(pSS, frame, 7, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M05_M05_Caterer_on_m05_donutspoisoned(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Caterer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->donutsPoisoned = 1;
}

f32 M05_M05_Caterer_AlertStandState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Caterer_PickUpActiveTrayState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M05_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M05_M05_Caterer_AlertStandState_run_Children;

f32 M05_M05_Caterer_AlertStandState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Caterer_AlertStandState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Caterer_AlertStandState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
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

f32 M05_M05_Caterer_PickUpTrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Caterer_Variables *pScriptVariables;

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
        if (pScriptVariables->all & 4) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_WalkRouteWithTrayState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M05_M05_Caterer_PickUpTrayState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Caterer_PickUpTrayState_run_Children;

f32 M05_M05_Caterer_PickUpTrayState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 pickupResult;
        u8 pad15[3];
        volatile ScriptArgumentWord doorApproachResult;
        ScriptArgumentWord kitchenApproachResult;
    } CatererState3Frame;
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
        uptr item;
    } PickupItemArguments;

    enum { CallFrameSize = sizeof(M05_M05_Caterer_PickUpTrayState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Caterer_Variables *vars = pSS->m_pScriptVariables;
    CatererState3Frame *frame = (CatererState3Frame *)pFrame;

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
        if (!ScriptImports.Zhm3Actor__Isinoutsidelocation(pSS->m_rThis)) {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->doorPoint;
            args->callback = NULL;
            args->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            frame->doorApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        }
        {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->kitchenPoint;
            args->callback = NULL;
            args->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3:
        frame->kitchenApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->trayItem) < 200.0f) {
            ((PickupItemArguments *)pFrame->m_pNextVariables)->item = vars->trayItem;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        case 4:
            frame->pickupResult.b0 = ((const PickupItemArguments *)pFrame->m_pNextVariables)->result.b0;
            if (frame->pickupResult.b0) {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_PlaceDonutsState;
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 5:
                goto change_to_state6;
            } else {
                vars->reactedToPoison = 1;
                goto change_to_state6;
            }
        } else {
            vars->reactedToPoison = 1;
        }
change_to_state6:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_WalkRouteWithTrayState;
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

f32 M05_M05_Caterer_PutDownTrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Caterer_Variables *pScriptVariables;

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
        if (ScriptImports.Item__Getowner(pScriptVariables->activeTray) != pSS->m_rThis) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_PickUpActiveTrayState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M05_M05_Caterer_PutDownTrayState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M05_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Caterer_PutDownTrayState_run_Children;

f32 M05_M05_Caterer_PutDownTrayState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15;
        volatile s16 putdownFrame;
        volatile f32 breakRoll;
        volatile REF dropPoint;
        ScriptArgumentWord exitApproachResult;
        volatile ScriptArgumentWord doorApproachResult;
        volatile ScriptArgumentWord serviceApproachResult;
        volatile ScriptArgumentWord dropApproachResult;
        volatile REF placedTray;
    } CatererState4Frame;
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
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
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
    } SingleIntArguments;

    enum { CallFrameSize = sizeof(M05_M05_Caterer_PutDownTrayState_run_Children),
        DefaultPutdownFrame = 15 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Caterer_Variables *vars = pSS->m_pScriptVariables;
    CatererState4Frame *frame = (CatererState4Frame *)pFrame;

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
        args->target = vars->doorPoint;
        args->callback = NULL;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        frame->doorApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        args->target = vars->servicePoint;
        args->callback = NULL;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile ApproachArguments *args;
        REF active = vars->activeTray;
        REF primary = vars->primaryTray;
        frame->serviceApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        if (active == primary) {
            frame->dropPoint = ScriptImports.Zlist__Getref(vars->dropPointList, 0);
        } else {
            frame->dropPoint = ScriptImports.Zlist__Getref(vars->dropPointList, 1);
        }
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -20.0f);
        args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = frame->dropPoint;
        args->callback = NULL;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->dropApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = frame->dropPoint;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5: {
        volatile ScriptAnimationSegmentFrame *seg;
        frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        frame->putdownFrame = ScriptImports.Zlink__Getmetakeyframenr(
            pSS->m_rThis, vars->putdownAnim, eMeta_PUT_DOWN);
        if (frame->putdownFrame == -1) {
            frame->putdownFrame = DefaultPutdownFrame;
        }
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->putdownAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 0.0f;
        seg->to = frame->putdownFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->activeTray;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile ScriptAnimationSegmentFrame *seg;
        frame->stepFlags.b1 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
        frame->placedTray = vars->activeTray;
        ScriptImports.Zgeom__Copyobjectposdir(frame->placedTray, frame->dropPoint);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->putdownAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->putdownFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        if (vars->activeTray == vars->primaryTray) {
            vars->activeTray = vars->secondaryTray;
        } else {
            vars->activeTray = 0;
            vars->reactedToWeapons = 1;
        }
        ((SingleIntArguments *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 9:
        frame->breakRoll = ScriptImports.Engine__Random();
        if (frame->breakRoll < 0.3f) {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->doorPoint;
            args->callback = NULL;
            args->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 10:
            frame->exitApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_WalkRouteWithTrayState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 11:
            goto loop_from_break;
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_CheckTrayAtDoorState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 12:
            goto loop_from_work;
        }
loop_from_break:
loop_from_work:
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

f32 M05_M05_Caterer_PlaceDonutsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Caterer_Variables *pScriptVariables;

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
        if (ScriptImports.Item__Getowner(pScriptVariables->trayItem) != pSS->m_rThis) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_WalkRouteWithTrayState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M05_M05_Caterer_PlaceDonutsState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaceLeftHandItem_Frame Alllevels_Human_PlaceLeftHandItem;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Caterer_PlaceDonutsState_run_Children;

f32 M05_M05_Caterer_PlaceDonutsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_PlaceDonutsState_run_Frame *frame;
    LocalVarEntry *child;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Caterer_PlaceDonutsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Caterer_PlaceDonutsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Caterer_PlaceDonutsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M05_M05_Caterer_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->waypointD;
        arguments->followUp = NULL;
        arguments->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlaceLeftHandItem_Frame *)pFrame->m_pNextVariables)->glass = pScriptVariables->trayItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceLeftHandItem_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->reactedToPoison = 1;
        SF.SendCommand(pScriptVariables->donutGuard, MSG_m05_donutsplaced, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_KnockOnDoorState;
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

f32 M05_M05_Caterer_WalkRouteWithTrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Caterer_WalkRouteWithTrayState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Caterer_WalkRouteWithTrayState_run_Children;

f32 M05_M05_Caterer_WalkRouteWithTrayState_run(ScriptState *pSS) {
    enum { DroppedItem = 1 << 1,
        ReactedToWeapons = 1 << 4 };
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        REF target;
        const FUNCTIONCONTROLLER *callback;
    } FollowArguments;
    typedef char check_follow_arguments[(sizeof(void *) != 4 || sizeof(FollowArguments) == 0x24) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M05_M05_Caterer_WalkRouteWithTrayState_run_Children) };
    LocalVarEntry *pFrame;
    volatile M05_M05_Caterer_WalkRouteWithTrayState_run_Frame *vframe;
    const M05_M05_Caterer_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Caterer_WalkRouteWithTrayState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        __ob_rt_call(pSS, pFrame, 2, &M05_M05_Caterer_CheckTrayForWeaponsOrPoison_fc);
        return SC_CONTINUE;
    case 2: {
        FollowArguments *arguments = (FollowArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)arguments;
            vargs->waypoint = variables->routeStart;
            vargs->followUp = NULL;
            vargs->faceWaypoint = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframe->routeStartResult =
            ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 4, &M05_M05_Caterer_CheckTrayForWeaponsOrPoison_fc);
        return SC_CONTINUE;
    case 4: {
        FollowArguments *arguments = (FollowArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)arguments;
            vargs->target = variables->doorPoint;
            vargs->followUp = NULL;
            vargs->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 5:
        vframe->routeEndResult =
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 6, &M05_M05_Caterer_CheckTrayForWeaponsOrPoison_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_CheckTrayAtDoorState;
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

f32 M05_M05_Caterer_CheckTrayAtDoorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Caterer_CheckTrayAtDoorState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Caterer_CheckTrayAtDoorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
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
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Caterer_CheckTrayAtDoorState_run_Children;

f32 M05_M05_Caterer_CheckTrayAtDoorState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M05_M05_Caterer_CheckTrayAtDoorState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    s32 waypointTarget;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Caterer_CheckTrayAtDoorState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Caterer_CheckTrayAtDoorState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Caterer_CheckTrayAtDoorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M05_M05_Caterer_CheckTrayForWeaponsOrPoison_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->target3;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        waypointTarget = pScriptVariables->doorTrayWaypoint;
        ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->waypoint = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->callFlags = *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->callFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 4:
        next = pFrame->m_pNextVariables;
        vframe->result = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)next)->result;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)next)->target = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M05_M05_Caterer_CheckTrayForWeaponsOrPoison_fc);
        return SC_CONTINUE;
    case 6:
        waypointTarget = pScriptVariables->doorPoint;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user = *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 7:
        next2 = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next2)->target = &M05_M05_Caterer_WalkRouteWithTrayState;
        vframe->result2 = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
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

f32 M05_M05_Caterer_TrayAlertReactionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume;
    u16 frameSize = sizeof(M05_SetAlertLevel_Frame);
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
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = resume;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Caterer_TrayAlertReactionState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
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
} M05_M05_Caterer_TrayAlertReactionState_run_Children;

f32 M05_M05_Caterer_TrayAlertReactionState_run(ScriptState *pSS) {
    typedef enum { ScriptReferenceNone = 0 } ScriptReference;
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeCatererFlags[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, all) - SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, approachSource)];
        ScriptFlagWord catererFlags;
        REF trackedTemplate;
        ScriptReference activeTray;
    } CatererVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15[3];
        s32 chaseResult;
        volatile f32 alertDeadline;
        s32 trayApproachResult;
    } CatererState8Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
    } SetAlertLevelArgs;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 maxDistance;
        f32 stopDistance;
        REF target;
        sptr mode;
    } ChaseArguments;
    typedef struct {
        LocalVarEntry header;
        REF source;
        f32 radius;
        eInterestlevel level;
        ePerceptionType type;
    } AlertArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;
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
        FlagBits8 result;
        u8 pad15[3];
        uptr item;
    } PickupItemArguments;
    typedef char check_caterer_state8_layout[(sizeof(void *) != 4 || (sizeof(CatererVariables) == 0x29C && sizeof(CatererState8Frame) == 0x24 && sizeof(TurnToArguments) == 0x20 && sizeof(ChaseArguments) == 0x28 && sizeof(AlertArguments) == 0x24 && sizeof(AnimPlayArguments) == 0x1C && sizeof(ApproachArguments) == 0x24 && sizeof(PickupItemArguments) == 0x1C)) ? 1 : -1];

    enum {
        MinCallFrameSize = sizeof(M05_M05_Caterer_TrayAlertReactionState_run_Children),
        ResetPostureVirtualSlot = 0,
        FlagDroppedTray = 0x2,
        FlagAlertInProgress = 0x400
    };
    u16 allocSize = MinCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    CatererVariables *vars = pSS->m_pScriptVariables;
    CatererState8Frame *frame = (CatererState8Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, ResetPostureVirtualSlot)->m_lInputSize;
        LocalVarEntry *next;
        if (allocSize < slotSize) {
            allocSize = slotSize;
        }
        next = SF.Alloc(allocSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = allocSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 1;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->stepFlags.b1 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        if (ScriptImports.Item__Getowner((REF)vars->activeTray) == pSS->m_rThis) {
            vars->catererFlags.bits.b1 = 1;
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        }
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis,
                "/AllLevels/Oneliners/Generic/Civilians/Audios/Suspicious/All_G_C_A_Sus_01C");
        }
        frame->alertDeadline = ScriptImports.Engine__Gettime() + 10.0f;
    case 4:
    case 5:
check_inventory:
        if (ScriptImports.Silevelcontrol__Isitemtemplateinhminventory(vars->trackedTemplate)) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            if (ScriptImports.Scene__Getdistancebetweenobjects(
                    pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) > 300.0f) {
                volatile ChaseArguments *args = (volatile ChaseArguments *)pFrame->m_pNextVariables;
                args->target = Alllevels_Perceptionconverter_savedHitman;
                args->stopDistance = -150.0f;
                args->mode = 0;
                args->maxDistance = 20.0f;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_FollowObjectRunning_fc);
                return SC_CONTINUE;
            }
check_alert_timer:
            if (ScriptImports.Engine__Gettime() > frame->alertDeadline) {
                volatile AlertArguments *args;
                pSS->m_Flags |= FlagAlertInProgress;
                vars->returnState = &M05_M05_Caterer_BringTrayToDoorState;
                args = (volatile AlertArguments *)pFrame->m_pNextVariables;
                args->type = ePerceptionType_ItemVisible;
                args->level = eInterestlevel_Threatening;
                args->source = Alllevels_Perceptionconverter_savedHitman;
                args->radius = 0.0f;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_StorePerception_fc);
                return SC_CONTINUE;
            }
check_deny_anim:
            if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) == 0) {
                if (frame->stepFlags.b2) {
                    volatile AnimPlayArguments *args;
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis,
                        "/AllLevels/Oneliners/Generic/Civilians/Audios/Suspicious/All_G_C_A_Sus_01C");
                    args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
                    args->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                case 10:
                    goto toggle_deny_a;
                } else {
                    volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Human_savedAnim_AI_Deny_Access_02;
                    args->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                case 11:
                    goto toggle_deny_b;
                }
toggle_deny_a:
toggle_deny_b:
                frame->stepFlags.b2 = !frame->stepFlags.b2;
            }
            goto check_inventory;
        } else {
        case 12:
            ((SetAlertLevelArgs *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, ResetPostureVirtualSlot));
            return SC_CONTINUE;
        }
    case 7:
        frame->chaseResult = ((const ChaseArguments *)pFrame->m_pNextVariables)->result;
        goto check_alert_timer;
    case 8:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 9:
        pSS->m_Flags &= ~FlagAlertInProgress;
        goto check_deny_anim;
    case 13:
        if (vars->catererFlags.signedWord & FlagDroppedTray) {
            volatile ApproachArguments *args;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->activeTray;
            args->callback = NULL;
            args->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
return_to_previous:
        {
            const STATECONTROLLER *ret = vars->returnState;
            if (ret != NULL) {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = ret;
                __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 16:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 14:
        frame->trayApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((PickupItemArguments *)pFrame->m_pNextVariables)->item = vars->activeTray;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 15:
        frame->stepFlags.b0 = ((const PickupItemArguments *)pFrame->m_pNextVariables)->result.b0;
        if (frame->stepFlags.b0) {
            vars->catererFlags.bits.b1 = 0;
        }
        goto return_to_previous;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M05_M05_Caterer_KnockOnDoorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Caterer_WalkRouteWithTrayState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Caterer_KnockOnDoorState_run_Children;

f32 M05_M05_Caterer_KnockOnDoorState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_KnockOnDoorState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next2;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next3;
    LocalVarEntry *child;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Caterer_KnockOnDoorState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Caterer_KnockOnDoorState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Caterer_KnockOnDoorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->knockDoorWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = (u8) * (volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Silevelcontrol__Isdooropen(pScriptVariables->door)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_WalkRouteWithTrayState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        next3 = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next3)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&next3->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next2->clip = (u16)pScriptVariables->knockOnDoor;
        *(volatile u8 *)&next2->mirror = (u8) * (volatile u8 *)&next2->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_WalkRouteWithTrayState;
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

f32 M05_M05_Caterer_BringTrayToDoorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Caterer_BringTrayToDoorState;
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Caterer_BringTrayToDoorState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { DroppedItem = 1 << 1,
        ReactedToWeapons = 1 << 4 };
    typedef struct { REF object; } ObjectVisibleMessage;
    const M05_M05_Caterer_Variables *variables = pSS->m_pScriptVariables;
    const ObjectVisibleMessage *event = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (event->object == Alllevels_Perceptionconverter_savedHitman &&
        ScriptImports.Silevelcontrol__Isitemtemplateinhminventory(variables->trackedTemplate)) {
        ((ScriptStateChangeArguments *)frame)->target = &M05_M05_Caterer_TrayAlertReactionState;
        __ob_rt_call_state(pSS, frame, 17, &__ob_rt_change_state);
    } else if (event->object == variables->activeTray) {
        ((ScriptStateChangeArguments *)frame)->target = &M05_M05_Caterer_PickUpTrayFromGroundState;
        __ob_rt_call_state(pSS, frame, 18, &__ob_rt_change_state);
    } else {
        M05_M05_Caterer_AlertStandState_messages(pSS, msg, pData);
    }
    SF.Free(frame);
}

void M05_M05_Caterer_BringTrayToDoorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M05_M05_Caterer_BringTrayToDoorState_on_objectvisible(pSS, msg, pData);
        return;
    }
    M05_M05_Caterer_AlertStandState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
} M05_M05_Caterer_BringTrayToDoorState_run_Children;

f32 M05_M05_Caterer_BringTrayToDoorState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 move4Result;
        volatile s32 move5Result;
        volatile s32 move1Result;
        volatile s32 move2Result;
        volatile s32 move3Result;
    } CatererState10Frame;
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
        s32 mode;
        anim clip;
    } AnimPlayArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 pad15;
        anim clip;
    } UpperBodyArguments;

    enum { CallFrameSize = sizeof(M05_M05_Caterer_BringTrayToDoorState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Caterer_Variables *vars = pSS->m_pScriptVariables;
    CatererState10Frame *frame = (CatererState10Frame *)pFrame;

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
        args->target = vars->doorPoint;
        args->callback = &M05_M05_Caterer_ShowActiveTray_fc;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->move1Result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleUpperBodyAnim;
        args->mirror = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->servicePoint;
        args->callback = &M05_M05_Caterer_ShowActiveTray_fc;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->move2Result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleUpperBodyAnim;
        args->mirror = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->doorPoint;
        args->callback = &M05_M05_Caterer_ShowActiveTray_fc;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->move3Result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleUpperBodyAnim;
        args->mirror = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->waypointD;
        args->callback = &M05_M05_Caterer_ShowActiveTray_fc;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->move4Result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 12: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleUpperBodyAnim;
        args->mirror = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 13: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->kitchenPoint;
        args->callback = &M05_M05_Caterer_ShowActiveTray_fc;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 14: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->move5Result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 15: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->idleUpperBodyAnim;
        args->mirror = 0;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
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

void M05_M05_Caterer_AlertStandState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);
    M05_M05_Caterer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->subject == Alllevels_Perceptionconverter_savedHitman) && (ScriptImports.Silevelcontrol__Isitemtemplateinhminventory(pScriptVariables->trackedTemplate) != 0) && ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Caterer_TrayAlertReactionState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    } else if (pSS->m_pMessageHandler != NULL) {
loop_8:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process == NULL) {
            if (parent == NULL) {

            } else {
                goto loop_8;
            }
        } else {
            process(pSS, msg, pData);
        }
    }
    SF.Free(stateFrame);
}

void M05_M05_Caterer_AlertStandState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M05_M05_Caterer_AlertStandState_on_objectvisible(pSS, msg, pData);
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

f32 M05_M05_Caterer_PickUpActiveTrayState_enter(ScriptState *pSS) {
    enum { DroppedItem = 1 << 1,
        ReactedToWeapons = 1 << 4 };
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame;
    M05_M05_Caterer_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        if (ScriptImports.Item__Getowner(variables->activeTray) == pSS->m_rThis) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_PutDownTrayState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 2:;
        } else if (variables->all & ReactedToWeapons) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_WalkRouteWithTrayState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
        } else if (variables->all & DroppedItem) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_BringTrayToDoorState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:;
        }
        variables->idleState = &M05_M05_Caterer_PickUpActiveTrayState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    LocalVarEntry header;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Caterer_PickUpActiveTrayState_run_Children;

f32 M05_M05_Caterer_PickUpActiveTrayState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15;
        volatile s16 pickupFrame;
        ScriptArgumentWord exitApproachResult;
        volatile ScriptArgumentWord doorApproachResult;
        ScriptArgumentWord kitchenApproachResult;
    } CatererState11Frame;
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
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 pad15;
        anim clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } ItemHandArguments;

    enum { CallFrameSize = sizeof(M05_M05_Caterer_PickUpActiveTrayState_run_Children),
        DefaultPickupFrame = 86 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Caterer_Variables *vars = pSS->m_pScriptVariables;
    CatererState11Frame *frame = (CatererState11Frame *)pFrame;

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
        if (!ScriptImports.Zhm3Actor__Isinoutsidelocation(pSS->m_rThis)) {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->doorPoint;
            args->callback = NULL;
            args->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            frame->doorApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        }
        {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->kitchenPoint;
            args->callback = NULL;
            args->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3:
        frame->kitchenApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        if (ScriptImports.Scene__Getdistancebetweenobjects(vars->activeTray, vars->kitchenPoint) > 300.0f ||
            ScriptImports.Item__Getowner(vars->activeTray) == Alllevels_Perceptionconverter_savedHitman) {
            volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        } else {
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->activeTray;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 2.0f;
    case 5: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        args->mirror = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_ScratchHead;
        args->mirror = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 8:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_BringTrayToDoorState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 9:
leave_kitchen:
        {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->doorPoint;
            args->callback = NULL;
            args->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 10: {
        volatile ScriptAnimationSegmentFrame *seg;
        frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(
            pSS->m_rThis, vars->pickupAnim, eMeta_PICKUP);
        if (frame->pickupFrame == -1) {
            frame->pickupFrame = DefaultPickupFrame;
        }
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->pickupAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 0.0f;
        seg->to = frame->pickupFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 11:
        if (ScriptImports.Item__Getowner(vars->activeTray) == 0) {
            volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
            args->actor = pSS->m_rThis;
            args->item = vars->activeTray;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_AttachItemToLeftHand_fc);
            return SC_CONTINUE;
        case 12: {
            volatile ScriptAnimationSegmentFrame *seg =
                (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            frame->stepFlags.b1 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
            seg->clip = vars->pickupAnim;
            seg->mode = ANIMCON_StopMatching;
            seg->from = frame->pickupFrame;
            seg->to = -1.0f;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        case 13:
            goto to_state4_a;
        } else {
            volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        case 14:
            goto to_state4_b;
        }
to_state4_a:
to_state4_b:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_PutDownTrayState;
        __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 15:
        goto leave_kitchen;
    case 16:
        frame->exitApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_CheckTrayAtDoorState;
        __ob_rt_call_state(pSS, pFrame, 17, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M05_M05_Caterer_PickUpTrayFromGroundState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Caterer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Caterer_PickUpTrayFromGroundState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Caterer_PickUpTrayFromGroundState_run_Children;

f32 M05_M05_Caterer_PickUpTrayFromGroundState_run(ScriptState *pSS) {
    typedef enum { ScriptReferenceNone = 0 } ScriptReference;
    typedef struct {
        u8 beforeCatererFlags[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, all)];
        ScriptFlagWord catererFlags;
        u8 beforeActiveTray[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, activeTray) - SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, trackedTemplate)];
        ScriptReference activeTray;
        u8 beforeGroundPickupAnim[SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, groundPickupAnim) - SC_MEMBER_OFFSET(M05_M05_Caterer_Variables, trayItem)];
        anim groundPickupAnim;
    } CatererVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15;
        volatile s16 pickupFrame;
        s32 approachResult;
    } CatererState12Frame;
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
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } ItemHandArguments;
    typedef char check_caterer_state12_layout[(sizeof(void *) != 4 || (sizeof(CatererVariables) == 0x2D0 && sizeof(CatererState12Frame) == 0x1C && sizeof(ApproachArguments) == 0x24 && sizeof(TurnToArguments) == 0x20 && sizeof(AnimPlayArguments) == 0x1C && sizeof(ItemHandArguments) == 0x20)) ? 1 : -1];

    enum { CallFrameSize = sizeof(M05_M05_Caterer_PickUpTrayFromGroundState_run_Children),
        DefaultPickupFrame = 86 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    CatererVariables *vars = pSS->m_pScriptVariables;
    CatererState12Frame *frame = (CatererState12Frame *)pFrame;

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
        volatile ApproachArguments *args;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
        args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->activeTray;
        args->callback = NULL;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->activeTray;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Item__Getowner((REF)vars->activeTray) == 0) {
            volatile ScriptAnimationSegmentFrame *seg;
            frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(
                pSS->m_rThis, vars->groundPickupAnim, eMeta_PICKUP);
            if (frame->pickupFrame == -1) {
                frame->pickupFrame = DefaultPickupFrame;
            }
            seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            seg->clip = vars->groundPickupAnim;
            seg->mode = ANIMCON_StopMatching;
            seg->from = 0.0f;
            seg->to = frame->pickupFrame;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        case 4:
            if (ScriptImports.Item__Getowner((REF)vars->activeTray) == 0) {
                volatile ItemHandArguments *args = (volatile ItemHandArguments *)pFrame->m_pNextVariables;
                args->actor = pSS->m_rThis;
                args->item = ((const volatile CatererVariables *)vars)->activeTray;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToLeftHand_fc);
                return SC_CONTINUE;
            case 5: {
                volatile ScriptAnimationSegmentFrame *seg;
                frame->stepFlags.b1 = ((const ItemHandArguments *)pFrame->m_pNextVariables)->result.b0;
                vars->catererFlags.bits.b1 = 0;
                seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
                seg->clip = vars->groundPickupAnim;
                seg->mode = ANIMCON_StopMatching;
                seg->from = frame->pickupFrame;
                seg->to = -1.0f;
                seg->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                return SC_CONTINUE;
            }
            case 6:
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_PutDownTrayState;
                __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 7:
                goto loop_from_4;
            } else {
                volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
                args->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
                return SC_CONTINUE;
            case 8:
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_BringTrayToDoorState;
                __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 9:
                goto loop_from_8;
            }
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Caterer_BringTrayToDoorState;
            __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 10:
            goto loop_from_3;
        }
loop_from_4:
loop_from_8:
loop_from_3:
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

f32 M05_M05_Caterer_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Caterer_Variables *pScriptVariables;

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
        if (ScriptImports.Item__Getowner(pScriptVariables->activeTray) == pSS->m_rThis || ScriptImports.Item__Getowner(pScriptVariables->trayItem) == pSS->m_rThis) {
            pScriptVariables->droppedItem = 1;
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Caterer_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Caterer_Variables *pScriptVariables;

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
        if (ScriptImports.Item__Getowner(pScriptVariables->activeTray) == pSS->m_rThis || ScriptImports.Item__Getowner(pScriptVariables->trayItem) == pSS->m_rThis) {
            pScriptVariables->droppedItem = 1;
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Caterer_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M05_M05_Caterer_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_m05_donutspoisoned:
        M05_M05_Caterer_on_m05_donutspoisoned(pSS, MSG_m05_donutspoisoned, pData);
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

f32 M05_M05_Caterer_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Caterer_root_enter_fc);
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

void M05_M05_Caterer_StaticImports(ScriptState *pSS) {
}

void M05_M05_Caterer_Initialize(void) {
}

void M05_M05_Caterer_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Caterer_UnpackStaticResources(ScriptState *pSS) {
}
