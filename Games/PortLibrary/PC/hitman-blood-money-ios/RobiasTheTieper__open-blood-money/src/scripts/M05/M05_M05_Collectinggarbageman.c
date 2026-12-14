#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M05_M05_COLLECTINGGARBAGEMAN_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 garbageFlags; \
        struct { \
            u8 droppedItem : 1; \
            u8 collectedNearbyItem : 1; \
            u8 flag290_2 : 1; \
            u8 : 5; \
            s8 rubbishIndex; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 routeIndex; \
    f32 pickupDistance; \
    REF rubbish; \
    REF routeMarker; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    walkToRubbishWaypoint; \
    REF containerMarker; \
    REF container; \
    REF idleWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    followTarget; \
    REF rubbishList; \
    REF collectionMarkers; \
    v3 vector; \
    REF importedRouteMarkers; \
    REF importedRubbishList; \
    REF importedCollectionMarkers;

typedef struct {
    M05_M05_COLLECTINGGARBAGEMAN_VARIABLES
} M05_M05_Collectinggarbageman_Variables;
typedef char check_m05_m05_collectinggarbageman_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_Variables) == 0x2d8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 owner;
    v3 ownerDirection;
} M05_M05_Collectinggarbageman_OnFleeStarted_Frame;
typedef char check_m05_m05_collectinggarbageman_onfleestarted_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_OnFleeStarted_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 owner;
    v3 ownerDirection;
} M05_M05_Collectinggarbageman_ReactToThreateningPerception_Frame;
typedef char check_m05_m05_collectinggarbageman_reacttothreateningperception_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_ReactToThreateningPerception_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 resultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 pickUpResult;
    u8 unknown19[3];
    ScriptArgumentWord moveResult;
} M05_M05_Collectinggarbageman_CollectNearbyRubbish_Frame;
typedef char check_m05_m05_collectinggarbageman_collectnearbyrubbish_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_CollectNearbyRubbish_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 body;
    u32 owner;
    v3 ownerDirection;
} M05_M05_Collectinggarbageman_SpeakSeeBody_Frame;
typedef char check_m05_m05_collectinggarbageman_speakseebody_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_SpeakSeeBody_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M05_M05_Collectinggarbageman_IdleAtWaypointState_run_Frame;
typedef char check_m05_m05_collectinggarbageman_idleatwaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_IdleAtWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[7];
} M05_M05_Collectinggarbageman_DropRubbishInContainerState_run_Frame;
typedef char check_m05_m05_collectinggarbageman_droprubbishincontainerstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_DropRubbishInContainerState_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 firstApproachResult;
    s32 secondApproachResult;
} M05_M05_Collectinggarbageman_WalkCollectionRouteState_run_Frame;
typedef char check_m05_m05_collectinggarbageman_walkcollectionroutestate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_WalkCollectionRouteState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToPositionResult;
    s32 firstWalkResult;
    s32 secondWalkResult;
} M05_M05_Collectinggarbageman_WalkToRubbishState_run_Frame;
typedef char check_m05_m05_collectinggarbageman_walktorubbishstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_WalkToRubbishState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 rubbishFlags;
        struct {
            u8 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 rubbishFlagsPad[3];
    s32 walkResult;
} M05_M05_Collectinggarbageman_PickUpRubbishState_run_Frame;
typedef char check_m05_m05_collectinggarbageman_pickuprubbishstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Collectinggarbageman_PickUpRubbishState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_IdleAtWaypointState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_IdleAtWaypointState_run_fc;
const STATECONTROLLER M05_M05_Collectinggarbageman_IdleAtWaypointState;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_DropRubbishInContainerState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_DropRubbishInContainerState_run_fc;
const STATECONTROLLER M05_M05_Collectinggarbageman_DropRubbishInContainerState;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_ShowRubbish_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_WalkCollectionRouteState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_WalkCollectionRouteState_run_fc;
const STATECONTROLLER M05_M05_Collectinggarbageman_WalkCollectionRouteState;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_WalkToRubbishState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_WalkToRubbishState_run_fc;
const STATECONTROLLER M05_M05_Collectinggarbageman_WalkToRubbishState;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_CollectNearbyRubbish_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_PickUpRubbishState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_PickUpRubbishState_run_fc;
const STATECONTROLLER M05_M05_Collectinggarbageman_PickUpRubbishState;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_SpeakSeeBody_fc;
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_root_run_fc;
const STATECONTROLLER M05_M05_Collectinggarbageman_root;
f32 M05_M05_Collectinggarbageman_IdleAtWaypointState_enter(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_IdleAtWaypointState_run(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_DropRubbishInContainerState_enter(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_DropRubbishInContainerState_run(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_ShowRubbish(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_root_enter(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_WalkCollectionRouteState_enter(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_WalkCollectionRouteState_run(ScriptState *pSS);
void M05_M05_Collectinggarbageman_Imports(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_WalkToRubbishState_enter(ScriptState *pSS);
void M05_M05_Collectinggarbageman_WalkToRubbishState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Collectinggarbageman_WalkToRubbishState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Collectinggarbageman_WalkToRubbishState_run(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_OnFleeStarted(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_ReactToThreateningPerception(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_CollectNearbyRubbish(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_PickUpRubbishState_enter(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_PickUpRubbishState_run(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_SpeakSeeBody(ScriptState *pSS);
f32 M05_M05_Collectinggarbageman_root_run(ScriptState *pSS);
void M05_M05_Collectinggarbageman_StaticImports(ScriptState *pSS);
void M05_M05_Collectinggarbageman_Initialize(void);
void M05_M05_Collectinggarbageman_UnpackResources(ScriptState *pSS);
void M05_M05_Collectinggarbageman_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Collectinggarbageman_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &M05_M05_Collectinggarbageman_ReactToThreateningPerception_fc,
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
    &M05_M05_Collectinggarbageman_SpeakSeeBody_fc,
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
    &M05_M05_Collectinggarbageman_OnFleeStarted_fc,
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
    &M05_M05_Collectinggarbageman_ShowRubbish_fc,
};
static const STATECONTROLLER *const M05_M05_Collectinggarbageman_virtual_states[] = {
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
    &M05_M05_Collectinggarbageman_IdleAtWaypointState,
    &M05_M05_Collectinggarbageman_DropRubbishInContainerState,
    &M05_M05_Collectinggarbageman_PickUpRubbishState,
};
enum {
    VState_IdleAtWaypointState = 24
};
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_IdleAtWaypointState_enter_fc = { M05_M05_Collectinggarbageman_IdleAtWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_IdleAtWaypointState_run_fc = { M05_M05_Collectinggarbageman_IdleAtWaypointState_run, sizeof(M05_M05_Collectinggarbageman_IdleAtWaypointState_run_Frame), SC_LOCALS_SIZE(M05_M05_Collectinggarbageman_IdleAtWaypointState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_DropRubbishInContainerState_enter_fc = { M05_M05_Collectinggarbageman_DropRubbishInContainerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_DropRubbishInContainerState_run_fc = { M05_M05_Collectinggarbageman_DropRubbishInContainerState_run, sizeof(M05_M05_Collectinggarbageman_DropRubbishInContainerState_run_Frame), SC_LOCALS_SIZE(M05_M05_Collectinggarbageman_DropRubbishInContainerState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_ShowRubbish_fc = { M05_M05_Collectinggarbageman_ShowRubbish, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_root_enter_fc = { M05_M05_Collectinggarbageman_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_WalkCollectionRouteState_enter_fc = { M05_M05_Collectinggarbageman_WalkCollectionRouteState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_WalkCollectionRouteState_run_fc = { M05_M05_Collectinggarbageman_WalkCollectionRouteState_run, sizeof(M05_M05_Collectinggarbageman_WalkCollectionRouteState_run_Frame), SC_LOCALS_SIZE(M05_M05_Collectinggarbageman_WalkCollectionRouteState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_WalkToRubbishState_enter_fc = { M05_M05_Collectinggarbageman_WalkToRubbishState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_WalkToRubbishState_run_fc = { M05_M05_Collectinggarbageman_WalkToRubbishState_run, sizeof(M05_M05_Collectinggarbageman_WalkToRubbishState_run_Frame), SC_LOCALS_SIZE(M05_M05_Collectinggarbageman_WalkToRubbishState_run_Frame, walkToPositionResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_OnFleeStarted_fc = { M05_M05_Collectinggarbageman_OnFleeStarted, sizeof(M05_M05_Collectinggarbageman_OnFleeStarted_Frame), SC_LOCALS_SIZE(M05_M05_Collectinggarbageman_OnFleeStarted_Frame, owner), 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_ReactToThreateningPerception_fc = { M05_M05_Collectinggarbageman_ReactToThreateningPerception, sizeof(M05_M05_Collectinggarbageman_ReactToThreateningPerception_Frame), SC_LOCALS_SIZE(M05_M05_Collectinggarbageman_ReactToThreateningPerception_Frame, owner), 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_CollectNearbyRubbish_fc = { M05_M05_Collectinggarbageman_CollectNearbyRubbish, sizeof(M05_M05_Collectinggarbageman_CollectNearbyRubbish_Frame), SC_LOCALS_SIZE(M05_M05_Collectinggarbageman_CollectNearbyRubbish_Frame, pickUpResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_PickUpRubbishState_enter_fc = { M05_M05_Collectinggarbageman_PickUpRubbishState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_PickUpRubbishState_run_fc = { M05_M05_Collectinggarbageman_PickUpRubbishState_run, sizeof(M05_M05_Collectinggarbageman_PickUpRubbishState_run_Frame), SC_LOCALS_SIZE(M05_M05_Collectinggarbageman_PickUpRubbishState_run_Frame, rubbishFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_SpeakSeeBody_fc = { M05_M05_Collectinggarbageman_SpeakSeeBody, sizeof(M05_M05_Collectinggarbageman_SpeakSeeBody_Frame), SC_LOCALS_SIZE(M05_M05_Collectinggarbageman_SpeakSeeBody_Frame, owner), 0 };
const FUNCTIONCONTROLLER M05_M05_Collectinggarbageman_root_run_fc = { M05_M05_Collectinggarbageman_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Collectinggarbageman_root = { &M05_M05_Collectinggarbageman_root_run_fc, &M05_M05_Collectinggarbageman_root_enter_fc, 0, 0, M05_M05_Collectinggarbageman_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M05_M05_Collectinggarbageman_IdleAtWaypointState = { &M05_M05_Collectinggarbageman_IdleAtWaypointState_run_fc, &M05_M05_Collectinggarbageman_IdleAtWaypointState_enter_fc, 0, 0, M05_M05_Collectinggarbageman_functions, 2, 5, &M05_M05_Collectinggarbageman_root, 0 };
const STATECONTROLLER M05_M05_Collectinggarbageman_DropRubbishInContainerState = { &M05_M05_Collectinggarbageman_DropRubbishInContainerState_run_fc, &M05_M05_Collectinggarbageman_DropRubbishInContainerState_enter_fc, 0, 0, M05_M05_Collectinggarbageman_functions, 2, 5, &M05_M05_Collectinggarbageman_root, 0 };
const STATECONTROLLER M05_M05_Collectinggarbageman_WalkCollectionRouteState = { &M05_M05_Collectinggarbageman_WalkCollectionRouteState_run_fc, &M05_M05_Collectinggarbageman_WalkCollectionRouteState_enter_fc, 0, 0, M05_M05_Collectinggarbageman_functions, 2, 5, &M05_M05_Collectinggarbageman_root, 0 };
const STATECONTROLLER M05_M05_Collectinggarbageman_WalkToRubbishState = { &M05_M05_Collectinggarbageman_WalkToRubbishState_run_fc, &M05_M05_Collectinggarbageman_WalkToRubbishState_enter_fc, 0, M05_M05_Collectinggarbageman_WalkToRubbishState_messages, M05_M05_Collectinggarbageman_functions, 2, 5, &M05_M05_Collectinggarbageman_root, 0 };
const STATECONTROLLER M05_M05_Collectinggarbageman_PickUpRubbishState = { &M05_M05_Collectinggarbageman_PickUpRubbishState_run_fc, &M05_M05_Collectinggarbageman_PickUpRubbishState_enter_fc, 0, 0, M05_M05_Collectinggarbageman_functions, 2, 5, &M05_M05_Collectinggarbageman_root, 0 };
static const SCRIPTIMPORT M05_M05_Collectinggarbageman_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_FLOAT, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Collectinggarbageman_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Collectinggarbageman = {
    "M05_M05_Collectinggarbageman",
    sizeof(M05_M05_Collectinggarbageman_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M05_M05_Collectinggarbageman_root,
    &__ob_script_Alllevels_Civilian,
    M05_M05_Collectinggarbageman_virtual_states,
    0,
    M05_M05_Collectinggarbageman_Initialize,
    M05_M05_Collectinggarbageman_statics,
    M05_M05_Collectinggarbageman_Imports,
    M05_M05_Collectinggarbageman_StaticImports,
    M05_M05_Collectinggarbageman_UnpackResources,
    M05_M05_Collectinggarbageman_UnpackStaticResources,
    M05_M05_Collectinggarbageman_properties
};

f32 M05_M05_Collectinggarbageman_IdleAtWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = SC_VIRTUAL_STATE(pSS, VState_IdleAtWaypointState);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M05_M05_Collectinggarbageman_IdleAtWaypointState_run_Children;

f32 M05_M05_Collectinggarbageman_IdleAtWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M05_M05_Collectinggarbageman_IdleAtWaypointState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Collectinggarbageman_IdleAtWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Collectinggarbageman_IdleAtWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Collectinggarbageman_IdleAtWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->idleWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next2)->duration = 0;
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

f32 M05_M05_Collectinggarbageman_DropRubbishInContainerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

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
        if (pScriptVariables->garbageFlags & 1) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Collectinggarbageman_WalkToRubbishState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M05_M05_Collectinggarbageman_DropRubbishInContainerState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Collectinggarbageman_DropRubbishInContainerState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry entry;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *callback;
    } FollowArguments;
    typedef struct {
        LocalVarEntry entry;
        u8 turned : 1;
        u8 : 7;
        u8 animationFlags;
        f32 threshold;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry entry;
        u8 carryItem : 1;
        u8 : 7;
        REF item;
        REF target;
        f32 height;
        f32 adjustment;
        v3 actorPosition;
        v3 targetPosition;
    } DepositArguments;
    typedef struct {
        LocalVarEntry entry;
        u8 turnResult;
        ScriptArgumentWord approachResult;
    } DepositFrame;
    enum { TurnComplete = 1,
        AnimateTurn = 1,
        RelaxedIdleMode = 5 };

    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *follow;
    TurnArguments *turn;
    volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *deposit;
    DepositFrame *frame;
    M05_M05_Collectinggarbageman_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (DepositFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(DepositArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(DepositArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        follow = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        follow->target = ((uptr)variables->followTarget);
        follow->followUp = NULL;
        follow->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        turn = (TurnArguments *)pFrame->m_pNextVariables;
        frame->approachResult = ((const FollowArguments *)turn)->result;
        ((Alllevels_Human_TurnToFaceObject_Frame *)turn)->target = variables->containerMarker;
        turn->animationFlags &= ~AnimateTurn;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnResult = (frame->turnResult & ~TurnComplete) | ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(variables->container, MSG_containeropen, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4: {
        volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->playbackMode = RelaxedIdleMode;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 0.8f;
    case 6:
        deposit = (volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *)pFrame->m_pNextVariables;
        deposit->item = variables->rubbish;
        deposit->destination = variables->containerMarker;
        deposit->copyDirection = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        return SC_CONTINUE;
    case 7:
        SF.SendCommand(variables->container, MSG_containerclose, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8: {
        volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->playbackMode = RelaxedIdleMode;
    }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 0.8f;
    case 10:
        ScriptImports.Item__Hideitem(variables->rubbish);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Collectinggarbageman_WalkCollectionRouteState;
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

f32 M05_M05_Collectinggarbageman_ShowRubbish(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Makeitemvisible(pSS->m_rThis, pScriptVariables->rubbish);
        pFrame->m_lFunctionIndex = 2;
        return 2.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Collectinggarbageman_root_enter(ScriptState *pSS) {
    typedef struct {
        u8 droppedItem : 1;
        u8 collectedNearbyItem : 1;
        u8 reservedWorkFlag : 1;
        u8 : 5;
        s8 nearbyItemIndex;
        u8 padding[2];
    } __attribute__((aligned(4))) CollectionWork;
    typedef struct {
        u8 inherited[SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, idleState)];
        const STATECONTROLLER *workingState;
        u8 beforeCollectionWork[SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, garbageFlags) - SC_MEMBER_END(M05_M05_Collectinggarbageman_Variables, idleState)];
        CollectionWork work;
        s32 routeIndex;
        f32 pickupRadius;
        REF rubbish;
        REF routeMarker;
        REF collectionMarker;
        REF containerMarker;
        REF container;
        u8 beforeDropoffMarker[SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, followTarget) - SC_MEMBER_END(M05_M05_Collectinggarbageman_Variables, container)];
        REF dropoffMarker;
        REF rubbishList;
        REF collectionMarkers;
        v3 droppedItemPosition;
        REF importedRouteMarkers;
        REF importedRubbishList;
        REF importedCollectionMarkers;
    } CollectionVariables;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    REF routeMarker;
    CollectionVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        variables->work.nearbyItemIndex = 0;
        variables->routeIndex = 0;
        variables->work.collectedNearbyItem = 0;
        variables->work.reservedWorkFlag = 0;
        variables->work.droppedItem = 0;
        variables->collectionMarker = ScriptImports.Zlist__Getref(variables->importedCollectionMarkers, 0);
        routeMarker = ScriptImports.Zlist__Getref(variables->importedRouteMarkers, variables->routeIndex);
        variables->routeMarker = routeMarker;
        variables->collectionMarkers = variables->importedCollectionMarkers;
        variables->rubbishList = variables->importedRubbishList;
        variables->workingState = &M05_M05_Collectinggarbageman_WalkCollectionRouteState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Collectinggarbageman_WalkCollectionRouteState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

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
        if (pScriptVariables->routeIndex >= ScriptImports.Zlist__Getcount(pScriptVariables->collectionMarkers)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_IdleAtWaypointState);
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M05_M05_Collectinggarbageman_WalkCollectionRouteState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M05_M05_Collectinggarbageman_CollectNearbyRubbish_Frame M05_M05_Collectinggarbageman_CollectNearbyRubbish;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Collectinggarbageman_WalkCollectionRouteState_run_Children;

f32 M05_M05_Collectinggarbageman_WalkCollectionRouteState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeStopIndex[SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, routeIndex)];
        s32 stopIndex;
        u8 beforeCurrentWaitPoint[SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, routeMarker) - SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, pickupDistance)];
        REF currentWaitPoint;
        ScriptReference currentTrashBin;
        u8 beforeWaitList[SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, importedRouteMarkers) - SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, containerMarker)];
        REF waitPointList;
        u8 beforeBinList[SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, importedCollectionMarkers) - SC_MEMBER_OFFSET(M05_M05_Collectinggarbageman_Variables, importedRubbishList)];
        REF trashBinList;
    } GarbageCollectorVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 doneFlags;
        u8 pad15[3];
        s32 firstApproachResult;
        s32 secondApproachResult;
    } GarbageCollectorState3Frame;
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
        FlagBits8 doneFlags;
    } AdvanceStopResult;
    typedef char check_garbageman_state3_layout[(sizeof(void *) != 4 || (sizeof(GarbageCollectorVariables) == 0x2D8 && sizeof(GarbageCollectorState3Frame) == 0x20 && sizeof(ApproachArguments) == 0x24)) ? 1 : -1];

    enum { CallFrameSize = sizeof(M05_M05_Collectinggarbageman_WalkCollectionRouteState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    GarbageCollectorState3Frame *frameView = (GarbageCollectorState3Frame *)pFrame;
    GarbageCollectorVariables *vars = pSS->m_pScriptVariables;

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
        REF waitPoint;
        vars->currentTrashBin = (ScriptReference)ScriptImports.Zlist__Getref(vars->trashBinList, vars->stopIndex);
        waitPoint = ScriptImports.Zlist__Getref(vars->waitPointList, vars->stopIndex);
        vars->currentWaitPoint = waitPoint;
        args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = waitPoint;
        args->callback = NULL;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        frameView->firstApproachResult = args->moveResult;
        args->target = (REF)vars->currentTrashBin;
        args->callback = NULL;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frameView->secondApproachResult =
            ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        __ob_rt_call(pSS, pFrame, 4, &M05_M05_Collectinggarbageman_CollectNearbyRubbish_fc);
        return SC_CONTINUE;
    case 4: {
        GarbageCollectorState3Frame *frame = (GarbageCollectorState3Frame *)pFrame;
        const AdvanceStopResult *res = (const AdvanceStopResult *)pFrame->m_pNextVariables;
        frame->doneFlags.b0 = res->doneFlags.b0;
        if (frame->doneFlags.b0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
                &M05_M05_Collectinggarbageman_DropRubbishInContainerState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 5:
            goto loop_continue;
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
                &M05_M05_Collectinggarbageman_WalkCollectionRouteState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 6:
            goto loop_next;
        }
    }
loop_continue:
loop_next:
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

void M05_M05_Collectinggarbageman_Imports(ScriptState *pSS) {
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedCollectionMarkers, sizeof(pScriptVariables->importedCollectionMarkers));
    SF.Input(&pScriptVariables->importedRubbishList, sizeof(pScriptVariables->importedRubbishList));
    SF.Input(&pScriptVariables->pickupDistance, sizeof(pScriptVariables->pickupDistance));
    SF.Input(&pScriptVariables->followTarget, sizeof(pScriptVariables->followTarget));
    SF.Input(&pScriptVariables->container, sizeof(pScriptVariables->container));
    SF.Input(&pScriptVariables->idleWaypoint, sizeof(pScriptVariables->idleWaypoint));
    SF.Input(&pScriptVariables->containerMarker, sizeof(pScriptVariables->containerMarker));
    SF.Input(&pScriptVariables->importedRouteMarkers, sizeof(pScriptVariables->importedRouteMarkers));
}

f32 M05_M05_Collectinggarbageman_WalkToRubbishState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Collectinggarbageman_WalkToRubbishState;
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Collectinggarbageman_WalkToRubbishState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF visible;
        s32 data;
        s32 extraData;
    } ObjectVisibleMessage;
    const ObjectVisibleMessage *payload = pData;
    const M05_M05_Collectinggarbageman_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (payload->visible == variables->rubbish) {
        ((ScriptStateChangeArguments *)frame)->target = &M05_M05_Collectinggarbageman_PickUpRubbishState;
        __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*processMessage)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (processMessage != NULL) {
                processMessage(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M05_M05_Collectinggarbageman_WalkToRubbishState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M05_M05_Collectinggarbageman_WalkToRubbishState_on_objectvisible(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Collectinggarbageman_WalkToRubbishState_run_Children;

f32 M05_M05_Collectinggarbageman_WalkToRubbishState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M05_M05_Collectinggarbageman_WalkToRubbishState_run_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Collectinggarbageman_WalkToRubbishState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Collectinggarbageman_WalkToRubbishState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Collectinggarbageman_WalkToRubbishState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *args = (volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables;
        args->destination = pScriptVariables->vector;
        args->followUp = &M05_M05_Collectinggarbageman_ShowRubbish_fc;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkToPositionResult = ((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)pScriptVariables->walkToRubbishWaypoint;
            args->followUp = &M05_M05_Collectinggarbageman_ShowRubbish_fc;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        vframe->firstWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 5;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->followTarget;
        args->followUp = &M05_M05_Collectinggarbageman_ShowRubbish_fc;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        vframe->secondWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 5;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Collectinggarbageman_WalkCollectionRouteState;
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

f32 M05_M05_Collectinggarbageman_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Collectinggarbageman_OnFleeStarted_Frame *frame;
    const volatile M05_M05_Collectinggarbageman_OnFleeStarted_Frame *vframe;
    LocalVarEntry *child;
    u32 owner;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Collectinggarbageman_OnFleeStarted_Frame *)pFrame;
    vframe = (const volatile M05_M05_Collectinggarbageman_OnFleeStarted_Frame *)pFrame;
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
        owner = ScriptImports.Item__Getowner(pScriptVariables->rubbish);
        if (owner == pSS->m_rThis) {
            frame->owner = owner;
            ScriptImports.Zgeom__Getposdir(vframe->owner, &pScriptVariables->vector, &frame->ownerDirection);
            pScriptVariables->droppedItem = 1;
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnFleeStarted_fc);
            return SC_CONTINUE;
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

f32 M05_M05_Collectinggarbageman_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Collectinggarbageman_ReactToThreateningPerception_Frame *frame;
    const volatile M05_M05_Collectinggarbageman_ReactToThreateningPerception_Frame *vframe;
    LocalVarEntry *child;
    u32 owner;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Collectinggarbageman_ReactToThreateningPerception_Frame *)pFrame;
    vframe = (const volatile M05_M05_Collectinggarbageman_ReactToThreateningPerception_Frame *)pFrame;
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
        owner = ScriptImports.Item__Getowner(pScriptVariables->rubbish);
        if (owner == pSS->m_rThis) {
            frame->owner = owner;
            ScriptImports.Zgeom__Getposdir(vframe->owner, &pScriptVariables->vector, &frame->ownerDirection);
            pScriptVariables->droppedItem = 1;
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToThreateningPerception_fc);
            return SC_CONTINUE;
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame Alllevels_Human_PickUpItemLeftHandDefaultAnimation;
} M05_M05_Collectinggarbageman_CollectNearbyRubbish_Children;

f32 M05_M05_Collectinggarbageman_CollectNearbyRubbish(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Collectinggarbageman_CollectNearbyRubbish_Frame *frame;
    volatile M05_M05_Collectinggarbageman_CollectNearbyRubbish_Frame *vframe;
    LocalVarEntry *child;
    s8 rubbishIndex;
    u32 ref;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Collectinggarbageman_CollectNearbyRubbish_Frame *)pFrame;
    vframe = (volatile M05_M05_Collectinggarbageman_CollectNearbyRubbish_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Collectinggarbageman_CollectNearbyRubbish_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Collectinggarbageman_CollectNearbyRubbish_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->collectedNearbyItem = 0;
        pScriptVariables->rubbishIndex = 0;
    case 2:
    case 3:
check_collection_state:
        if (!(pScriptVariables->garbageFlags & 2)) {
            rubbishIndex = pScriptVariables->rubbishIndex;
            if (rubbishIndex < ScriptImports.Zlist__Getcount((pScriptVariables->rubbishList))) {
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            case 4:
                ref = ScriptImports.Zlist__Getref((pScriptVariables->rubbishList), pScriptVariables->rubbishIndex);
                pScriptVariables->rubbish = ref;
                if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, ref) < pScriptVariables->pickupDistance) {
                    {
                        const M05_M05_Collectinggarbageman_Variables *variables = pScriptVariables;
                        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                        arguments->target = variables->rubbish;
                        arguments->followUp = NULL;
                        arguments->runFollowUp = 0;
                    }
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
                    return SC_CONTINUE;
                }
advance_rubbish_index:
                pScriptVariables->rubbishIndex = (s8)((u8)pScriptVariables->rubbishIndex + 1);
                goto check_collection_state;
            } else {
            case 7:
resume_case_7:
                if (pScriptVariables->garbageFlags & 2) {
                    *(s8 *)&frame->resultFlags = 1;
                    break;
                }
                pScriptVariables->routeIndex++;
                *(s8 *)&frame->resultFlags = 0;
                break;
            }
        }
        goto resume_case_7;
    case 5:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            ((volatile Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->rubbish;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PickUpItemLeftHandDefaultAnimation_fc);
        return SC_CONTINUE;
    case 6:
        vframe->pickUpResult = (frame->pickUpResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->collectedNearbyItem = 1;
        goto advance_rubbish_index;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Collectinggarbageman_PickUpRubbishState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Collectinggarbageman_PickUpRubbishState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame Alllevels_Human_PickUpItemLeftHandDefaultAnimation;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Collectinggarbageman_PickUpRubbishState_run_Children;

f32 M05_M05_Collectinggarbageman_PickUpRubbishState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Collectinggarbageman_PickUpRubbishState_run_Frame *frame;
    Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Collectinggarbageman_PickUpRubbishState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Collectinggarbageman_PickUpRubbishState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Collectinggarbageman_PickUpRubbishState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->rubbish;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_TurnToFaceObject_TargetWord *)next2)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->rubbish;
        ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte = ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte & 0xFE;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame *)pFrame->m_pNextVariables;
        frame->rubbishFlags = (*(volatile u8 *)&frame->rubbishFlags & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)next)->frameFlags & 1);
        *(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&next->item = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->rubbish;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemLeftHandDefaultAnimation_fc);
        return SC_CONTINUE;
    case 4:
        frame->rubbishFlags = (frame->rubbishFlags & ~2) | ((*(volatile u8 *)&((Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) << 1);
        if (*(volatile u8 *)&frame->rubbishFlags & 2) {
            pScriptVariables->droppedItem = 0;
        }
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Collectinggarbageman_DropRubbishInContainerState;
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

f32 M05_M05_Collectinggarbageman_SpeakSeeBody(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Collectinggarbageman_SpeakSeeBody_Frame *frame;
    const volatile M05_M05_Collectinggarbageman_SpeakSeeBody_Frame *vframe;
    LocalVarEntry *child;
    u32 owner;
    M05_M05_Collectinggarbageman_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Collectinggarbageman_SpeakSeeBody_Frame *)pFrame;
    vframe = (const volatile M05_M05_Collectinggarbageman_SpeakSeeBody_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Civilian_SpeakSeeCorpse_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Civilian_SpeakSeeCorpse_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        owner = ScriptImports.Item__Getowner(pScriptVariables->rubbish);
        if (owner == pSS->m_rThis) {
            frame->owner = owner;
            ScriptImports.Zgeom__Getposdir(vframe->owner, &pScriptVariables->vector, &frame->ownerDirection);
            pScriptVariables->droppedItem = 1;
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            ((Alllevels_Civilian_SpeakSeeCorpse_Frame *)pFrame->m_pNextVariables)->body = vframe->body;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_SpeakSeeCorpse_fc);
            return SC_CONTINUE;
        }
        ((Alllevels_Civilian_SpeakSeeCorpse_Frame *)pFrame->m_pNextVariables)->body = vframe->body;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_SpeakSeeCorpse_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Collectinggarbageman_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Collectinggarbageman_root_enter_fc);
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

void M05_M05_Collectinggarbageman_StaticImports(ScriptState *pSS) {
}

void M05_M05_Collectinggarbageman_Initialize(void) {
}

void M05_M05_Collectinggarbageman_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Collectinggarbageman_UnpackStaticResources(ScriptState *pSS) {
}
