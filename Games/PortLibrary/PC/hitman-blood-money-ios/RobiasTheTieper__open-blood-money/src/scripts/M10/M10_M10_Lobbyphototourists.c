#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M10_M10_LOBBYPHOTOTOURISTS_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 photoFlags; \
        struct { \
            u8 firstAtPhotoPoint : 1; \
            u8 firstReadyForPicture : 1; \
            u8 secondAtPhotoPoint : 1; \
            u8 secondReadyForPicture : 1; \
            u8 moveCloserRequested : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 photoPointIndex; \
    REF cameraItem; \
    REF photographer; \
    s32 triggerArea; \
    REF firstGuest; \
    REF secondGuest; \
    REF waitPoint; \
    REF phoneItem; \
    REF otherGuest; \
    anim pointAnim; \
    anim poseLoopAnim; \
    anim poseStartAnim; \
    anim poseStopAnim; \
    anim sidestepAnim; \
    anim takePicturePose; \
    anim lookWatchAnim; \
    anim smokingAnim; \
    s32 photoStage; \
    REF poseSpot; \
    REF photographerPoints; \
    REF photoPoints; \
    REF secondMarker;

typedef struct {
    M10_M10_LOBBYPHOTOTOURISTS_VARIABLES
} M10_M10_Lobbyphototourists_Variables;
typedef char check_m10_m10_lobbyphototourists_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_Variables) == 0x2dc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
} M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_smokersidestepforphotostate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 firstDistance;
    f32 secondDistance;
    f32 x;
    f32 y;
    f32 z2;
    u8 unknown28[24];
    REF photoPoint;
    f32 x2;
    f32 y2;
    f32 z;
    u8 unknown50[12];
} M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame;
typedef char check_m10_m10_lobbyphototourists_placeatphotopoint_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 equip1Res : 1;
            u16 equip2Res : 1;
            u16 : 14;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M10_M10_Lobbyphototourists_root_enter_Frame;
typedef char check_m10_m10_lobbyphototourists_root_enter_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 unknown14;
    v3 unknown20;
    u8 unknown2C[4];
} M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_smokerposeforphotostate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
    s32 messageData;
} M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_smokerwalktoposespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_watcherwatchwhilewaitingstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
    REF photoPoint;
    u8 unknown30[4];
} M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_watcherposeforphotostate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF photoPoint;
    u8 unknown18[8];
} M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_watcherwalktophotopointstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Lobbyphototourists_OtherGuestWaitState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_otherguestwaitstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_OtherGuestWaitState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_otherguestwalktophotographerstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 index;
} M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_waitforguestsatphotopointstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnedToPhotoPoint : 1;
            u8 finishedGroupPhoto : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 pickupFrame;
    REF photoPoint;
} M10_M10_Lobbyphototourists_TakePictureState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_takepicturestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_TakePictureState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF photographerPoint;
    u8 unknown18[4];
} M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_movetophotopointstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 approachResult;
    REF actor;
    v3 direction;
    u8 unknown2C[12];
} M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_Frame;
typedef char check_m10_m10_lobbyphototourists_smokersmokewhilewaitingstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_Frame) == 0x38) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_NotifyGuestsState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_NotifyGuestsState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_NotifyGuestsState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState;
const STATECONTROLLER M10_M10_Lobbyphototourists_state2;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_TakePictureState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_TakePictureState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_TakePictureState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_TakePictureState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_MoveToPhotoPointState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_MoveToPhotoPointState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState;
const STATECONTROLLER M10_M10_Lobbyphototourists_state7;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerPoseForPhotoState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState;
const STATECONTROLLER M10_M10_Lobbyphototourists_state14;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherPoseForPhotoState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState;
const STATECONTROLLER M10_M10_Lobbyphototourists_state1;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestWaitState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_OtherGuestWaitState;
const STATECONTROLLER M10_M10_Lobbyphototourists_state20;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_root_run_fc;
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_ClearPhotoFlags_fc;
const STATECONTROLLER M10_M10_Lobbyphototourists_root;
f32 M10_M10_Lobbyphototourists_root_enter(ScriptState *pSS);
void M10_M10_Lobbyphototourists_Imports(ScriptState *pSS);
void M10_M10_Lobbyphototourists_on_evm10_meetinlobby(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_NotifyGuestsState_enter(ScriptState *pSS);
void M10_M10_Lobbyphototourists_NotifyGuestsState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_NotifyGuestsState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_NotifyGuestsState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run(ScriptState *pSS);
void M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_on_evm10_atpoint(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_on_evm10_readyforpicture(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_TakePictureState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_TakePictureState_destroy(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_TakePictureState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_MoveToPhotoPointState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_MoveToPhotoPointState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_run(ScriptState *pSS);
void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run(ScriptState *pSS);
void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_destroy(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_PlaceAtPhotoPoint(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_run(ScriptState *pSS);
void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run(ScriptState *pSS);
void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_destroy(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_run(ScriptState *pSS);
void M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_OtherGuestWaitState_run(ScriptState *pSS);
void M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_enter(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_destroy(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run(ScriptState *pSS);
void M10_M10_Lobbyphototourists_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Lobbyphototourists_root_run(ScriptState *pSS);
f32 M10_M10_Lobbyphototourists_ClearPhotoFlags(ScriptState *pSS);
void M10_M10_Lobbyphototourists_StaticImports(ScriptState *pSS);
void M10_M10_Lobbyphototourists_Initialize(void);
void M10_M10_Lobbyphototourists_UnpackResources(ScriptState *pSS);
void M10_M10_Lobbyphototourists_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Lobbyphototourists_functions[] = {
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
static const STATECONTROLLER *const M10_M10_Lobbyphototourists_virtual_states[] = {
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
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_root_enter_fc = { M10_M10_Lobbyphototourists_root_enter, sizeof(M10_M10_Lobbyphototourists_root_enter_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_NotifyGuestsState_enter_fc = { M10_M10_Lobbyphototourists_NotifyGuestsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_NotifyGuestsState_run_fc = { M10_M10_Lobbyphototourists_NotifyGuestsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_enter_fc = { M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_fc = { M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run, sizeof(M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Frame, index), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_TakePictureState_enter_fc = { M10_M10_Lobbyphototourists_TakePictureState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_TakePictureState_destroy_fc = { M10_M10_Lobbyphototourists_TakePictureState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_TakePictureState_run_fc = { M10_M10_Lobbyphototourists_TakePictureState_run, sizeof(M10_M10_Lobbyphototourists_TakePictureState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_TakePictureState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_MoveToPhotoPointState_enter_fc = { M10_M10_Lobbyphototourists_MoveToPhotoPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_fc = { M10_M10_Lobbyphototourists_MoveToPhotoPointState_run, sizeof(M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_Frame, photographerPoint), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_enter_fc = { M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_run_fc = { M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_fc = { M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run, sizeof(M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_fc = { M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run, sizeof(M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_Frame, direction), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_enter_fc = { M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_run_fc = { M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_enter_fc = { M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_destroy_fc = { M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run_fc = { M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run, sizeof(M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_fc = { M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run, sizeof(M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_fc = { M10_M10_Lobbyphototourists_PlaceAtPhotoPoint, sizeof(M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame, x), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_enter_fc = { M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_run_fc = { M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_fc = { M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run, sizeof(M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_enter_fc = { M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_run_fc = { M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_enter_fc = { M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_destroy_fc = { M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_fc = { M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run, sizeof(M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_Frame, direction), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_fc = { M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run, sizeof(M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_Frame, photoPoint), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_enter_fc = { M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_run_fc = { M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestWaitState_run_fc = { M10_M10_Lobbyphototourists_OtherGuestWaitState_run, sizeof(M10_M10_Lobbyphototourists_OtherGuestWaitState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_OtherGuestWaitState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_enter_fc = { M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_run_fc = { M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_destroy_fc = { M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_fc = { M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run, sizeof(M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_Frame), SC_LOCALS_SIZE(M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_root_run_fc = { M10_M10_Lobbyphototourists_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Lobbyphototourists_ClearPhotoFlags_fc = { M10_M10_Lobbyphototourists_ClearPhotoFlags, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_root = { &M10_M10_Lobbyphototourists_root_run_fc, &M10_M10_Lobbyphototourists_root_enter_fc, 0, 0, M10_M10_Lobbyphototourists_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_NotifyGuestsState = { &M10_M10_Lobbyphototourists_NotifyGuestsState_run_fc, &M10_M10_Lobbyphototourists_NotifyGuestsState_enter_fc, 0, M10_M10_Lobbyphototourists_NotifyGuestsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state2, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState = { &M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_fc, &M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_enter_fc, 0, M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state2, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_state2 = { &SuspendState_run_fc, 0, 0, M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_messages, M10_M10_Lobbyphototourists_functions, 3, 5, &M10_M10_Lobbyphototourists_state1, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_TakePictureState = { &M10_M10_Lobbyphototourists_TakePictureState_run_fc, &M10_M10_Lobbyphototourists_TakePictureState_enter_fc, &M10_M10_Lobbyphototourists_TakePictureState_destroy_fc, M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state2, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_MoveToPhotoPointState = { &M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_fc, &M10_M10_Lobbyphototourists_MoveToPhotoPointState_enter_fc, 0, M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state2, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState = { &M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_run_fc, &M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_enter_fc, 0, M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state7, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState = { &M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_fc, 0, 0, M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state7, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState = { &M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_fc, 0, 0, M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state7, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_state7 = { &SuspendState_run_fc, 0, 0, M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 3, 5, &M10_M10_Lobbyphototourists_state1, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState = { &M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_run_fc, &M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_enter_fc, 0, M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state7, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerPoseForPhotoState = { &M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run_fc, &M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_enter_fc, &M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_destroy_fc, M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state7, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState = { &M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_fc, 0, 0, M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state7, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState = { &M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_run_fc, &M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_enter_fc, 0, M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state14, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState = { &M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_fc, 0, 0, M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state14, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_state14 = { &SuspendState_run_fc, 0, 0, M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 3, 5, &M10_M10_Lobbyphototourists_state1, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState = { &M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_run_fc, &M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_enter_fc, 0, M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state14, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherPoseForPhotoState = { &M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_fc, &M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_enter_fc, &M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_destroy_fc, M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state14, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState = { &M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_fc, 0, 0, M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state14, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_state1 = { &SuspendState_run_fc, 0, 0, 0, M10_M10_Lobbyphototourists_functions, 2, 5, &M10_M10_Lobbyphototourists_root, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState = { &M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_run_fc, &M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_enter_fc, 0, M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state20, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_OtherGuestWaitState = { &M10_M10_Lobbyphototourists_OtherGuestWaitState_run_fc, 0, 0, M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state20, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_state20 = { &SuspendState_run_fc, 0, 0, M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 3, 5, &M10_M10_Lobbyphototourists_state1, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState = { &M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_run_fc, &M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_enter_fc, 0, M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state20, 0 };
const STATECONTROLLER M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState = { &M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_fc, 0, &M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_destroy_fc, M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_messages, M10_M10_Lobbyphototourists_functions, 4, 5, &M10_M10_Lobbyphototourists_state20, 0 };
static const SCRIPTIMPORT M10_M10_Lobbyphototourists_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Lobbyphototourists_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Lobbyphototourists = {
    "M10_M10_Lobbyphototourists",
    sizeof(M10_M10_Lobbyphototourists_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Lobbyphototourists_root,
    &__ob_script_Alllevels_Civilian,
    M10_M10_Lobbyphototourists_virtual_states,
    M10_M10_Lobbyphototourists_ProcessMessage,
    M10_M10_Lobbyphototourists_Initialize,
    M10_M10_Lobbyphototourists_statics,
    M10_M10_Lobbyphototourists_Imports,
    M10_M10_Lobbyphototourists_StaticImports,
    M10_M10_Lobbyphototourists_UnpackResources,
    M10_M10_Lobbyphototourists_UnpackStaticResources,
    M10_M10_Lobbyphototourists_properties
};

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Lobbyphototourists_root_enter_Children;

f32 M10_M10_Lobbyphototourists_root_enter(ScriptState *pSS) {
    typedef enum {
        Role_Camera = 0,
        Role_Idle = 1,
        Role_Partner = 2,
        Role_Phone = 3
    } TouristRole;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 equip1Res : 1;
        u8 equip2Res : 1;
        u8 : 6;
    } FrameBitFlags;
    typedef struct {
        union {
            u32 word;
            struct {
                u32 padBits : 9;
                u32 bit9 : 1;
                u32 rest : 22;
            } bits;
        } actorFlags;
        u8 pad4[SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, idleState) - SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, lastVisualFlags)];
        const STATECONTROLLER *defaultState;
        u8 pad2C[SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, perception.level) - SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, approachSource)];
        s32 headTrackMode;
        u8 pad6C[SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, civFlags) - SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, perception.dress)];
        union {
            u32 word;
            struct {
                u32 padBits : 2;
                u32 bit2 : 1;
                u32 rest : 29;
            } bits;
        } flags270;
        u8 pad274[SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, photoFlags) - SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, warnedDress)];
        union {
            u32 word;
            struct {
                u32 b0 : 1;
                u32 b1 : 1;
                u32 b2 : 1;
                u32 b3 : 1;
                u32 b4 : 1;
                u32 rest : 27;
            } bits;
        } photoFlags;
        s32 state294;
        REF cameraItem;
        u8 pad29C[SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, firstGuest) - SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, photographer)];
        REF partner2A4;
        u8 pad2A8[SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, phoneItem) - SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, secondGuest)];
        REF phoneItem;
        u8 pad2B4[SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, pointAnim) - SC_MEMBER_OFFSET(M10_M10_Lobbyphototourists_Variables, otherGuest)];
        anim pointAnim;
        anim poseLoopAnim;
        anim poseStartAnim;
        anim poseStopAnim;
        anim sidestepAnim;
        anim takePicAnim;
        anim lookWatchAnim;
        anim smokingAnim;
        TouristRole role;
    } LobbyPhotoVars;
    typedef char check_lp_vars[(sizeof(void *) != 4 ||
                                   (SC_MEMBER_OFFSET(LobbyPhotoVars, defaultState) == 0x28 &&
                                       SC_MEMBER_OFFSET(LobbyPhotoVars, headTrackMode) == 0x68 &&
                                       SC_MEMBER_OFFSET(LobbyPhotoVars, flags270) == 0x270 &&
                                       SC_MEMBER_OFFSET(LobbyPhotoVars, photoFlags) == 0x290 &&
                                       SC_MEMBER_OFFSET(LobbyPhotoVars, cameraItem) == 0x298 &&
                                       SC_MEMBER_OFFSET(LobbyPhotoVars, partner2A4) == 0x2A4 &&
                                       SC_MEMBER_OFFSET(LobbyPhotoVars, phoneItem) == 0x2B0 &&
                                       SC_MEMBER_OFFSET(LobbyPhotoVars, pointAnim) == 0x2B8 &&
                                       SC_MEMBER_OFFSET(LobbyPhotoVars, smokingAnim) == 0x2C6 &&
                                       SC_MEMBER_OFFSET(LobbyPhotoVars, role) == 0x2C8))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF actor;
        REF item;
    } EquipItemArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Lobbyphototourists_root_enter_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    LobbyPhotoVars *variables = (LobbyPhotoVars *)pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->state294 = 0;
        variables->photoFlags.bits.b2 = 0;
        variables->photoFlags.bits.b0 = 0;
        variables->photoFlags.bits.b3 = 0;
        variables->photoFlags.bits.b1 = 0;
        variables->photoFlags.bits.b4 = 0;
        variables->poseStartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02_Start");
        variables->poseLoopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02");
        variables->poseStopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02_Stop");
        variables->takePicAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TakePicture");
        variables->pointAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
        variables->sidestepAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk/Sidestep_Left");
        variables->lookWatchAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookWatch");
        variables->smokingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/UB_Smoking");
        variables->actorFlags.bits.bit9 = 1;
        variables->flags270.bits.bit2 = 0;
        variables->headTrackMode = 0;
        if (variables->cameraItem != 0) {
            EquipItemArgs *args = (EquipItemArgs *)pFrame->m_pNextVariables;
            variables->role = Role_Camera;
            args->actor = pSS->m_rThis;
            args->item = variables->cameraItem;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        case 3:
            vframeBits->equip1Res = ((const EquipItemArgs *)pFrame->m_pNextVariables)->status.result;
            variables->defaultState = &M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState;
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:
            goto done4;
        } else if (variables->phoneItem != 0) {
            EquipItemArgs *args = (EquipItemArgs *)pFrame->m_pNextVariables;
            variables->role = Role_Phone;
            args->actor = pSS->m_rThis;
            args->item = variables->phoneItem;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToLeftHand_fc);
            return SC_CONTINUE;
        case 5:
            vframeBits->equip2Res = ((const EquipItemArgs *)pFrame->m_pNextVariables)->status.result;
            variables->defaultState = &M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState;
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 6:
            goto done6;
        } else if (variables->partner2A4 != 0) {
            variables->defaultState = &M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState;
            variables->role = Role_Partner;
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 7:
            goto done7;
        } else {
            variables->defaultState = &M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState;
            variables->role = Role_Idle;
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 8:
            goto done8;
        }
    }
done4:
done6:
done7:
done8:
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Lobbyphototourists_Imports(ScriptState *pSS) {
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->cameraItem, sizeof(pScriptVariables->cameraItem));
    SF.Input(&pScriptVariables->phoneItem, sizeof(pScriptVariables->phoneItem));
    SF.Input(&pScriptVariables->firstGuest, sizeof(pScriptVariables->firstGuest));
    SF.Input(&pScriptVariables->secondGuest, sizeof(pScriptVariables->secondGuest));
    SF.Input(&pScriptVariables->otherGuest, sizeof(pScriptVariables->otherGuest));
    SF.Input(&pScriptVariables->photographer, sizeof(pScriptVariables->photographer));
    SF.Input(&pScriptVariables->waitPoint, sizeof(pScriptVariables->waitPoint));
    SF.Input(&pScriptVariables->photoPoints, sizeof(pScriptVariables->photoPoints));
    SF.Input(&pScriptVariables->photographerPoints, sizeof(pScriptVariables->photographerPoints));
    SF.Input(&pScriptVariables->poseSpot, sizeof(pScriptVariables->poseSpot));
    SF.Input(&pScriptVariables->secondMarker, sizeof(pScriptVariables->secondMarker));
    SF.Input(&pScriptVariables->triggerArea, sizeof(pScriptVariables->triggerArea));
}

void M10_M10_Lobbyphototourists_on_evm10_meetinlobby(ScriptState *pSS, ZMSG msg, void *pData) {
    const M10_M10_Lobbyphototourists_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    ScriptStateChangeArguments *transition;

    if (pFrame == NULL) {
        ZDebugBreak();
    }

    transition = (ScriptStateChangeArguments *)pFrame;
    if (variables->perception.level == eInterestlevel_Neutral) {
        if (variables->photoStage == 2) {
            transition->target = &M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        } else if (variables->photoStage == 1) {
            transition->target = &M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        } else if (variables->photoStage == 3) {
            transition->target = &M10_M10_Lobbyphototourists_OtherGuestWaitState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        }
    }
    SF.Free(pFrame);
}

void M10_M10_Lobbyphototourists_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->event == 1) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        SF.SendScriptCommand(pScriptVariables->firstGuest, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        SF.SendScriptCommand(pScriptVariables->secondGuest, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        SF.SendScriptCommand(pScriptVariables->otherGuest, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Lobbyphototourists_MoveToPhotoPointState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M10_M10_Lobbyphototourists_NotifyGuestsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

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
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Lobbyphototourists_NotifyGuestsState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->area == pScriptVariables->triggerArea) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Lobbyphototourists_MoveToPhotoPointState;
        __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M10_M10_Lobbyphototourists_NotifyGuestsState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M10_M10_Lobbyphototourists_NotifyGuestsState_on_checkinsideenter(pSS, msg, pData);
        return;
    }
    M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M10_M10_Lobbyphototourists_NotifyGuestsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        SF.SendScriptCommand(pScriptVariables->firstGuest, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        SF.SendScriptCommand(pScriptVariables->secondGuest, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendScriptCommand(pScriptVariables->otherGuest, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
    case 5:
    case 6:
    case 8:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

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
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Children;

f32 M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Frame *frame;
    const volatile M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Frame *)pFrame;
    vframe = (const volatile M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->index = 0;
    case 2:
    case 5:
loop_check:
        if (vframe->index < 4) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_MoveToPhotoPointState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    case 4:
        frame->index = vframe->index + 1;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto loop_check;
    case 7:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_on_evm10_atpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm10_atpoint_Payload *payload = pData;
    s32 touristIndex;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    touristIndex = payload->touristIndex;
    pScriptVariables = pSS->m_pScriptVariables;
    if (touristIndex == 2) {
        pScriptVariables->secondAtPhotoPoint = 1;
        return;
    }
    if (touristIndex == 1) {
        pScriptVariables->firstAtPhotoPoint = 1;
    }
}

void M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->moveCloserRequested = 1;
}

void M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_on_evm10_readyforpicture(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm10_readyforpicture_Payload *payload = pData;
    s32 touristIndex;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    touristIndex = payload->touristIndex;
    pScriptVariables = pSS->m_pScriptVariables;
    if (touristIndex == 2) {
        pScriptVariables->secondReadyForPicture = 1;
        return;
    }
    if (touristIndex == 1) {
        pScriptVariables->firstReadyForPicture = 1;
    }
}

void M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_readyforpicture:
        M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_on_evm10_readyforpicture(pSS, msg, pData);
        return;
    case MSG_evm10_movecloser:
        M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_on_evm10_movecloser(pSS, msg, pData);
        return;
    case MSG_evm10_atpoint:
        M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState_on_evm10_atpoint(pSS, msg, pData);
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

f32 M10_M10_Lobbyphototourists_TakePictureState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->secondGuest;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbyphototourists_TakePictureState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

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
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        pScriptVariables->photoPointIndex++;
        if (pScriptVariables->photoPointIndex >= ScriptImports.Zlist__Getcount(pScriptVariables->photographerPoints)) {
            pScriptVariables->photoPointIndex = 0;
        }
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Lobbyphototourists_TakePictureState_run_Children;

f32 M10_M10_Lobbyphototourists_TakePictureState_run(ScriptState *pSS) {
    enum {
        FirstGuestAtPoint = 1 << 0,
        FirstGuestReady = 1 << 1,
        SecondGuestAtPoint = 1 << 2,
        SecondGuestReady = 1 << 3,
        GuestsMovedCloser = 1 << 4
    };
    typedef struct {
        LocalVarEntry header;
        u8 turnedToPhotoPoint : 1;
        u8 finishedGroupPhoto : 1;
        u8 : 6;
        u8 padding[3];
        s32 pickupFrame;
        REF photoPoint;
    } PictureFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef struct {
        LocalVarEntry header;
        sptr seconds;
    } IdleArguments;
    typedef struct { u8 finishedGroupPhoto; } PictureDoneMessage;
    typedef char check_picture_layout[(sizeof(void *) != 4 ||
                                          (sizeof(PictureFrame) == 0x20 && sizeof(TurnArguments) == 0x20 &&
                                              sizeof(PlaybackArguments) == 0x1c))
            ? 1
            : -1];
    enum { PlayOnce = 1,
        PlayIdle = 5 };
    enum { BothGuestsReady = FirstGuestReady | SecondGuestReady };
    s32 flash;
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    PictureFrame *picture;
    volatile PictureFrame *livePicture;
    const M10_M10_Lobbyphototourists_Variables *variables;
    volatile ScriptAnimationSegmentFrame *playback;
    s32 resumeIndex;

    pFrame = __ob_rt_frame(pSS);
    picture = (PictureFrame *)pFrame;
    livePicture = (volatile PictureFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_TakePictureState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_TakePictureState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile TurnArguments *turn;
        picture->photoPoint = ScriptImports.Zlist__Getref(variables->photoPoints, variables->photoPointIndex);
        turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = livePicture->photoPoint;
        turn->quickTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        livePicture->turnedToPhotoPoint = ((const TurnArguments *)pFrame->m_pNextVariables)->turned;
        SF.SendScriptCommand(variables->firstGuest, MSG_evm10_takepicture, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendScriptCommand(variables->secondGuest, MSG_evm10_takepicture, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4: {
        volatile PlaybackArguments *idle = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
        idle->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        idle->mode = PlayIdle;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
    case 6:
    case 7:
    case 9:
        if ((variables->photoFlags & BothGuestsReady) != BothGuestsReady) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            pFrame->m_lFunctionIndex = 9;
            return 0.2f;
        }
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return 2.2f;
    case 11:
        picture->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->takePicturePose, eMeta_PICKUP);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->takePicturePose;
        playback->mode = PlayOnce;
        playback->from = 0.0f;
        playback->to = livePicture->pickupFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 12:
        flash = variables->cameraItem;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m10_sendacticaterecursive, &flash, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
    case 13:
        pFrame->m_lFunctionIndex = 14;
        return 0.3f;
    case 14:
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->takePicturePose;
        playback->mode = PlayOnce;
        playback->from = livePicture->pickupFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 15:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        ((IdleArguments *)pFrame->m_pNextVariables)->seconds = 0;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 16: {
        PictureDoneMessage done;
        livePicture->finishedGroupPhoto = variables->photoPointIndex == 0;
        done.finishedGroupPhoto = livePicture->finishedGroupPhoto;
        SF.SendScriptCommand(variables->firstGuest, MSG_evm10_picturedone, &done, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 17)) {
            return 0.0f;
        }
    }
    case 17: {
        PictureDoneMessage done;
        done.finishedGroupPhoto = livePicture->finishedGroupPhoto;
        SF.SendScriptCommand(variables->secondGuest, MSG_evm10_picturedone, &done, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 18)) {
            return 0.0f;
        }
    }
    case 18: {
        PictureDoneMessage done;
        done.finishedGroupPhoto = livePicture->finishedGroupPhoto;
        SF.SendScriptCommand(variables->otherGuest, MSG_evm10_picturedone, &done, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 19)) {
            return 0.0f;
        }
    }
    case 19:
        if (livePicture->finishedGroupPhoto) {
            ((IdleArguments *)pFrame->m_pNextVariables)->seconds = 0;
            __ob_rt_call(pSS, pFrame, 20, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 21:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_WaitForGuestsAtPhotoPointState;
        __ob_rt_call_state(pSS, pFrame, 22, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 20:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_MoveToPhotoPointState;
        __ob_rt_call_state(pSS, pFrame, 21, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 22:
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

f32 M10_M10_Lobbyphototourists_MoveToPhotoPointState_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_Children;

f32 M10_M10_Lobbyphototourists_MoveToPhotoPointState_run(ScriptState *pSS) {
    enum {
        FirstGuestAtPoint = 1 << 0,
        FirstGuestReady = 1 << 1,
        SecondGuestAtPoint = 1 << 2,
        SecondGuestReady = 1 << 3,
        GuestsMovedCloser = 1 << 4
    };
    typedef struct {
        LocalVarEntry header;
        REF photographerPoint;
        ScriptArgumentWord approachResult;
    } PhotographerFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef char check_photographer_layout[(sizeof(void *) != 4 ||
                                               (sizeof(PhotographerFrame) == 0x1c && sizeof(ApproachArguments) == 0x24 &&
                                                   sizeof(PlaybackArguments) == 0x1c))
            ? 1
            : -1];
    enum { BothGuestsAtPoint = FirstGuestAtPoint | SecondGuestAtPoint };
    enum { PlayOnce = 1,
        PlayIdle = 5 };
    s32 photoPoint;
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    PhotographerFrame *photographer;
    volatile M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_Frame *livePhotographer;
    const M10_M10_Lobbyphototourists_Variables *variables;
    s32 resumeIndex;

    pFrame = __ob_rt_frame(pSS);
    photographer = (PhotographerFrame *)pFrame;
    livePhotographer = (volatile M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_MoveToPhotoPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        photographer->photographerPoint = ScriptImports.Zlist__Getref(variables->photographerPoints, variables->photoPointIndex);
        {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = livePhotographer->photographerPoint;
            args->callback = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        photographer->approachResult = ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        photoPoint = variables->photoPointIndex;
        SF.SendScriptCommand(variables->secondGuest, MSG_evm10_comesowecantakepicture, &photoPoint, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3: {
        volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
        args->clip = variables->pointAnim;
        args->mode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4: {
        volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = PlayIdle;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
    case 6:
    case 7:
    case 9:
        if ((variables->photoFlags & BothGuestsAtPoint) != BothGuestsAtPoint) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            pFrame->m_lFunctionIndex = 9;
            return 0.5f;
        }
    case 10:
        SF.SendScriptCommand(variables->secondGuest, MSG_evm10_movecloser, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        SF.SendScriptCommand(variables->firstGuest, MSG_evm10_movecloser, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12:
    case 13:
    case 14:
    case 16:
        if (!(variables->photoFlags & GuestsMovedCloser)) {
            if (__ob_rt_check_timeout(pSS, 15)) {
                return 0.0f;
            }
        case 15:
            pFrame->m_lFunctionIndex = 16;
            return 0.2f;
        }
    case 17:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_TakePictureState;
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

f32 M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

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
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { u8 finishedGroupPhoto; } PictureDoneMessage;
    const PictureDoneMessage *picture = pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    ScriptStateChangeArguments *transition;

    if (pFrame == NULL) {
        ZDebugBreak();
    }

    transition = (ScriptStateChangeArguments *)pFrame;
    if (picture->finishedGroupPhoto != 0) {
        transition->target = &M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
    } else {
        transition->target = &M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Lobbyphototourists_SmokerPoseForPhotoState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
} M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_Children;

f32 M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 padding[3];
        s32 approachResult;
        REF actor;
        v3 direction;
        v3 position;
    } WaitFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 loop : 1;
        u8 : 7;
        anim clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        sptr seconds;
    } IdleArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 instant : 1;
        u8 : 7;
        f32 tolerance;
        v3 direction;
    } TurnArguments;
    typedef char check_wait_frames[(sizeof(void *) != 4 ||
                                       (sizeof(WaitFrame) == 0x38 && sizeof(ApproachArguments) == 0x24 &&
                                           sizeof(UpperBodyArguments) == 0x18 && sizeof(TurnArguments) == 0x28))
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Lobbyphototourists_Variables *variables = pSS->m_pScriptVariables;
    WaitFrame *frame = (WaitFrame *)pFrame;
    volatile WaitFrame *liveFrame = (volatile WaitFrame *)pFrame;
    LocalVarEntry *allocated;
    volatile ApproachArguments *approach;
    volatile UpperBodyArguments *gesture;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_SmokerSmokeWhileWaitingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = variables->waitPoint;
        approach->callback = NULL;
        approach->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        liveFrame->approachResult = ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 6:
    case 8:
wait:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (0.8f < ScriptImports.Engine__Random()) {
            if (0.6f < ScriptImports.Engine__Random()) {
                gesture = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
                gesture->clip = variables->smokingAnim;
                gesture->loop = 0;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            } else {
                liveFrame->actor = pSS->m_rThis;
                ScriptImports.Zgeom__Getposdir(liveFrame->actor, &frame->position, &frame->direction);
                ScriptImports.Math__Vneg(&frame->direction);
                ((volatile TurnArguments *)pFrame->m_pNextVariables)->direction = liveFrame->direction;
                ((volatile TurnArguments *)pFrame->m_pNextVariables)->instant = 0;
                ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceDirection_fc);
                return SC_CONTINUE;
            }
        } else {
            ((IdleArguments *)pFrame->m_pNextVariables)->seconds = 0;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 7:
        liveFrame->turned = ((const TurnArguments *)pFrame->m_pNextVariables)->turned;
        goto wait;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_Children;

f32 M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run(ScriptState *pSS) {
    v3 *direction;
    LocalVarEntry *pFrame;
    M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_Frame *frame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_SmokerSidestepForPhotoState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = &frame->direction;
        ScriptImports.Zgeom__Getposdir(pScriptVariables->poseSpot, &frame->position, direction);
        ScriptImports.Math__Vneg(direction);
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
        next->clip = pScriptVariables->sidestepAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendScriptCommand(pScriptVariables->photographer, MSG_evm10_movecloser, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
        case 4:
        case 5:
        case 7:
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
        return 0.0f;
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

void M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_comesowecantakepicture:
        M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_comesowecantakepicture(pSS, msg, pData);
        return;
    case MSG_evm10_picturedone:
        M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_picturedone(pSS, msg, pData);
        return;
    case MSG_evm10_takepicture:
        M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_takepicture(pSS, msg, pData);
        return;
    case MSG_evm10_movecloser:
        M10_M10_Lobbyphototourists_SmokerListenForPhotoEventsState_on_evm10_movecloser(pSS, msg, pData);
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

f32 M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbyphototourists_SmokerAfterPictureIdleState_run(ScriptState *pSS) {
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
    case 2:
    case 3:
    case 5:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->photographer;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_destroy(ScriptState *pSS) {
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
} M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run_Children;

f32 M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run(ScriptState *pSS) {
    typedef enum { PhotoMsg_Ready = 1 } PhotoMessage;
    typedef struct {
        LocalVarEntry header;
        v3 dir;
        v3 pos;
        PhotoMessage msgVal;
    } State12Frame;
    typedef char check_lp12_frame[(sizeof(void *) != 4 ||
                                      (SC_MEMBER_OFFSET(State12Frame, dir) == 0x14 &&
                                          SC_MEMBER_OFFSET(State12Frame, pos) == 0x20 &&
                                          SC_MEMBER_OFFSET(State12Frame, msgVal) == 0x2C))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 blendIn;
        f32 blendOut;
        f32 blendInFrames;
        s32 startTime;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        u8 pad2E[2];
        v3 dir;
        v3 pos;
    } InterpAnimArgs;
    typedef char check_interp_args[(sizeof(void *) != 4 ||
                                       (SC_MEMBER_OFFSET(InterpAnimArgs, clip) == 0x2C &&
                                           SC_MEMBER_OFFSET(InterpAnimArgs, dir) == 0x30 &&
                                           SC_MEMBER_OFFSET(InterpAnimArgs, pos) == 0x3C))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Lobbyphototourists_SmokerPoseForPhotoState_run_Children) };

    PhotoMessage messageData;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Lobbyphototourists_Variables *variables = pSS->m_pScriptVariables;
    State12Frame *frame = (State12Frame *)pFrame;
    volatile State12Frame *vframe = (volatile State12Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposdir(variables->poseSpot, &frame->pos, &frame->dir);
        ScriptImports.Math__Vneg(&frame->dir);
        frame->msgVal = PhotoMsg_Ready;
        messageData = vframe->msgVal;
        SF.SendScriptCommand(variables->photographer, MSG_evm10_readyforpicture, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, variables->poseStartAnim, variables->poseSpot, &frame->pos);
        {
            volatile InterpAnimArgs *args = (volatile InterpAnimArgs *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)args;
                vargs->clip = variables->poseStartAnim;
                vargs->pos = *(const volatile v3 *)&frame->pos;
                vargs->dir = *(const volatile v3 *)&frame->dir;
                vargs->blendOut = 3.0f;
            }
            args->startTime = 0;
            {
                volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)args;
                vargs->blendIn = -1.0f;
                vargs->blendInFrames = 1.0f;
                vargs->flags = 1;
            }
            args->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = variables->poseLoopAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = variables->poseLoopAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = variables->poseLoopAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = variables->poseStopAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 8:
    case 9:
    case 10:
    case 12:
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Children;

f32 M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Frame *frame;
    volatile M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 resume2;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_SmokerWalkToPoseSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M10_M10_Lobbyphototourists_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->poseSpot;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement((*(ScriptReference *)&pSS->m_rThis));
        vframe->messageData = 1;
        messageData = vframe->messageData;
        SF.SendScriptCommand(pScriptVariables->photographer, MSG_evm10_atpoint, &messageData, (*(ScriptReference *)&pSS->m_rThis));
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
        case 4:
        case 5:
        case 7:
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6: {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
        return 0.0f;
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

f32 M10_M10_Lobbyphototourists_PlaceAtPhotoPoint(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 firstDistance, secondDistance;
        v3 direction, position, displacedPosition;
        REF photoPoint;
        v3 lateralDirection, displacement;
    } PhotoPlacementFrame;
    typedef char check_photo_placement[(sizeof(void *) != 4 ||
                                           sizeof(PhotoPlacementFrame) == 0x5c)
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Lobbyphototourists_Variables *variables = pSS->m_pScriptVariables;
    PhotoPlacementFrame *placement = (PhotoPlacementFrame *)pFrame;
    volatile M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame *livePlacement = (volatile M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        livePlacement->photoPoint = ScriptImports.Zlist__Getref(variables->photoPoints, variables->photoPointIndex);
        ScriptImports.Zgeom__Getposdir(livePlacement->photoPoint, &placement->position, &placement->direction);
        livePlacement->z = livePlacement->x;
        livePlacement->x2 = livePlacement->z2;
        livePlacement->y2 = livePlacement->y;
        livePlacement->z = -livePlacement->z;
        ScriptImports.Math__Vscalar(&placement->displacement, &placement->lateralDirection, livePlacement->firstDistance);
        ScriptImports.Math__Vadd(&placement->displacedPosition, &placement->position, &placement->displacement);
        ScriptImports.Zgeom__Setposdir(variables->poseSpot, &placement->displacedPosition, &placement->direction);
        ScriptImports.Math__Vscalar(&placement->displacement, &placement->lateralDirection, livePlacement->secondDistance);
        ScriptImports.Math__Vadd(&placement->displacedPosition, &placement->position, &placement->displacement);
        ScriptImports.Zgeom__Setposdir(variables->secondMarker, &placement->displacedPosition, &placement->direction);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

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
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm10_comesowecantakepicture_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->photoPointIndex = payload->pointIndex;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    {
        M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame *args = (M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame *)callFrame;
        args->firstDistance = 60.5f;
        args->secondDistance = -80.0f;
    }
    __ob_rt_call(pSS, &callFrame->header, 3, &M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_fc);
    ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
    SF.Free(callFrame);
}

void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { u8 finishedGroupPhoto; } PictureDoneMessage;
    const PictureDoneMessage *picture = pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    ScriptStateChangeArguments *transition;

    if (pFrame == NULL) {
        ZDebugBreak();
    }

    transition = (ScriptStateChangeArguments *)pFrame;
    if (picture->finishedGroupPhoto != 0) {
        transition->target = &M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
    } else {
        transition->target = &M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Lobbyphototourists_WatcherPoseForPhotoState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_Children;

f32 M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 loop : 1;
        u8 : 7;
        anim clip;
    } UpperBodyArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Lobbyphototourists_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_Frame *frame = (M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_Frame *)pFrame;
    LocalVarEntry *allocated;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach;
    volatile UpperBodyArguments *gesture;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_WatcherWatchWhileWaitingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = variables->waitPoint;
        approach->followUp = NULL;
        approach->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->approachResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
wait:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (0.8f < ScriptImports.Engine__Random()) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 6:;
        } else {
            gesture = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
            gesture->clip = variables->lookWatchAnim;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)gesture)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        case 7:;
        }
        goto wait;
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

void M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_comesowecantakepicture:
        M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_comesowecantakepicture(pSS, msg, pData);
        return;
    case MSG_evm10_picturedone:
        M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_picturedone(pSS, msg, pData);
        return;
    case MSG_evm10_takepicture:
        M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_takepicture(pSS, msg, pData);
        return;
    case MSG_evm10_movecloser:
        M10_M10_Lobbyphototourists_WatcherListenForPhotoEventsState_on_evm10_movecloser(pSS, msg, pData);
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

f32 M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbyphototourists_WatcherAfterPictureIdleState_run(ScriptState *pSS) {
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
    case 2:
    case 3:
    case 5:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->photographer;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_destroy(ScriptState *pSS) {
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
} M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_Children;

f32 M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run(ScriptState *pSS) {
    typedef enum { SecondParticipant = 2 } PhotoParticipant;
    typedef struct {
        LocalVarEntry header;
        v3 direction, position;
        REF photoPoint;
        PhotoParticipant participant;
    } PhotoPoseFrame;
    enum { PosePlaybackMode = 1 };
    s32 message;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Lobbyphototourists_Variables *variables = pSS->m_pScriptVariables;
    PhotoPoseFrame *pose = (PhotoPoseFrame *)pFrame;
    volatile PhotoPoseFrame *livePose = (volatile PhotoPoseFrame *)pFrame;
    LocalVarEntry *allocated;
    v3 *direction;
    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *animation;
    u16 clip;
    REF sender;
    s32 resumeIndex;

resume:
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_WatcherPoseForPhotoState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = &pose->direction;
        pose->photoPoint = ScriptImports.Zlist__Getref(variables->photoPoints, variables->photoPointIndex);
        ScriptImports.Zgeom__Getposdir(livePose->photoPoint, &pose->position, direction);
        ScriptImports.Math__Vneg(direction);
        pose->participant = SecondParticipant;
        message = livePose->participant;
        sender = pSS->m_rThis;
        SF.SendScriptCommand(variables->photographer, MSG_evm10_readyforpicture, &message, sender);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, variables->poseStartAnim, livePose->photoPoint,
            &pose->position);
        animation = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        animation->clip = variables->poseStartAnim;
        animation->pos = livePose->position;
        animation->dir = livePose->direction;
        animation->blendOut = 3.0f;
        animation->start = 0.0f;
        animation->blendIn = -1.0f;
        animation->blendInFrames = 1.0f;
        animation->flags = PosePlaybackMode;
        animation->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        clip = (u16)variables->poseLoopAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PosePlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        clip = variables->poseLoopAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PosePlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        clip = variables->poseLoopAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PosePlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        clip = variables->poseStopAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PosePlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 8:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
    case 9:
    case 10:
    case 12:
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame M10_M10_Lobbyphototourists_PlaceAtPhotoPoint;
} M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_Children;

f32 M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run(ScriptState *pSS) {
    typedef enum { SecondParticipant = 2 } PhotoParticipant;
    typedef struct {
        LocalVarEntry header;
        REF photoPoint;
        ScriptArgumentWord approachResult;
        PhotoParticipant participant;
    } PhotoApproachFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef char check_photo_approach[(sizeof(void *) != 4 ||
                                          (sizeof(PhotoApproachFrame) == 0x20 && sizeof(ApproachArguments) == 0x24))
            ? 1
            : -1];
    s32 invitation;
    s32 otherInvitation;
    s32 message;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Lobbyphototourists_Variables *variables = pSS->m_pScriptVariables;
    PhotoApproachFrame *approach = (PhotoApproachFrame *)pFrame;
    volatile PhotoApproachFrame *liveApproach = (volatile PhotoApproachFrame *)pFrame;
    LocalVarEntry *allocated;
    volatile M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame *placement;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    REF recipient;
    s32 resumeIndex;

resume:
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_WatcherWalkToPhotoPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        liveApproach->photoPoint = ScriptImports.Zlist__Getref(variables->photoPoints, variables->photoPointIndex);
        placement = (volatile M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_Frame *)pFrame->m_pNextVariables;
        placement->firstDistance = 90.5f;
        placement->secondDistance = -80.0f;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbyphototourists_PlaceAtPhotoPoint_fc);
        return SC_CONTINUE;
    case 2:
        invitation = 0;
        SF.SendScriptCommand(variables->firstGuest, MSG_evm10_comesowecantakepicture, &invitation, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        otherInvitation = 0;
        SF.SendScriptCommand(variables->otherGuest, MSG_evm10_comesowecantakepicture, &otherInvitation, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        next = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        next->target = liveApproach->photoPoint;
        next->followUp = NULL;
        next->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        approach->approachResult = ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        liveApproach->participant = SecondParticipant;
        recipient = variables->photographer;
        message = liveApproach->participant;
        SF.SendScriptCommand(recipient, MSG_evm10_atpoint, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
    case 7:
    case 8:
    case 10:
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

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

f32 M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Lobbyphototourists_OtherGuestWaitState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { u8 finishedGroupPhoto; } PictureDoneMessage;
    const PictureDoneMessage *picture = pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    ScriptStateChangeArguments *transition;

    if (pFrame == NULL) {
        ZDebugBreak();
    }

    transition = (ScriptStateChangeArguments *)pFrame;
    if (picture->finishedGroupPhoto != 0) {
        transition->target = &M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
    } else {
        transition->target = &M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M10_M10_Lobbyphototourists_OtherGuestWaitState_run_Children;

f32 M10_M10_Lobbyphototourists_OtherGuestWaitState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbyphototourists_OtherGuestWaitState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbyphototourists_OtherGuestWaitState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_OtherGuestWaitState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_OtherGuestWaitState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->waitPoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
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

void M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_comesowecantakepicture:
        M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_on_evm10_comesowecantakepicture(pSS, MSG_evm10_comesowecantakepicture, pData);
        return;
    case MSG_evm10_picturedone:
        M10_M10_Lobbyphototourists_OtherGuestListenForPhotoEventsState_on_evm10_picturedone(pSS, MSG_evm10_picturedone, pData);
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

f32 M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Lobbyphototourists_ClearPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Lobbyphototourists_OtherGuestAfterPictureIdleState_run(ScriptState *pSS) {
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
    case 2:
    case 3:
    case 5:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_destroy(ScriptState *pSS) {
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_Children;

f32 M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Lobbyphototourists_OtherGuestWalkToPhotographerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->secondMarker);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->photographer;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M10_M10_Lobbyphototourists_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_meetinlobby:
        M10_M10_Lobbyphototourists_on_evm10_meetinlobby(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M10_M10_Lobbyphototourists_on_waypointnotify(pSS, msg, pData);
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

f32 M10_M10_Lobbyphototourists_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M10_M10_Lobbyphototourists_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Lobbyphototourists_root_enter_fc);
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

f32 M10_M10_Lobbyphototourists_ClearPhotoFlags(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Lobbyphototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondAtPhotoPoint = 0;
        pScriptVariables->firstAtPhotoPoint = 0;
        pScriptVariables->secondReadyForPicture = 0;
        pScriptVariables->firstReadyForPicture = 0;
        pScriptVariables->moveCloserRequested = 0;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Lobbyphototourists_StaticImports(ScriptState *pSS) {
}

void M10_M10_Lobbyphototourists_Initialize(void) {
}

void M10_M10_Lobbyphototourists_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Lobbyphototourists_UnpackStaticResources(ScriptState *pSS) {
}
