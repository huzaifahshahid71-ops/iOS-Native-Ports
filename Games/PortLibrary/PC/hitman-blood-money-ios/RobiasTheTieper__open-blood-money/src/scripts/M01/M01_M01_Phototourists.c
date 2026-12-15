#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M01_M01_PHOTOTOURISTS_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 photoFlags; \
        struct { \
            u8 firstAtPoint : 1; \
            u8 firstReadyForPicture : 1; \
            u8 secondAtPoint : 1; \
            u8 secondReadyForPicture : 1; \
            u8 moveCloserRequested : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 spotIndex; \
    REF cameraProp; \
    REF photographer; \
    REF importedRef2A0; \
    REF partnerB; \
    REF secondGuest; \
    REF waitSpot; \
    REF drinkProp; \
    REF thirdCompanion; \
    anim pointClip; \
    anim poseLoopClip; \
    anim poseStartClip; \
    anim poseStopClip; \
    anim sidestepClip; \
    anim cameraClip; \
    anim lookWatchClip; \
    anim smokingClip; \
    s32 role; \
    REF poseSpot; \
    REF spotList; \
    REF photoPoints; \
    REF secondMarker;

typedef struct {
    M01_M01_PHOTOTOURISTS_VARIABLES
} M01_M01_Phototourists_Variables;
typedef char check_m01_m01_phototourists_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_Variables) == 0x2dc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
} M01_M01_Phototourists_TouristASidestepState_run_Frame;
typedef char check_m01_m01_phototourists_touristasidestepstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TouristASidestepState_run_Frame) == 0x2c) ? 1 : -1];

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
} M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame;
typedef char check_m01_m01_phototourists_placetouristsatphotopoint_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame) == 0x5c) ? 1 : -1];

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
} M01_M01_Phototourists_root_enter_Frame;
typedef char check_m01_m01_phototourists_root_enter_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 unknown14;
    v3 unknown20;
    u8 unknown2C[4];
} M01_M01_Phototourists_TouristAPoseState_run_Frame;
typedef char check_m01_m01_phototourists_touristaposestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TouristAPoseState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
    s32 messageData;
} M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Frame;
typedef char check_m01_m01_phototourists_touristawalktoposespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M01_M01_Phototourists_TouristBWalkToLobbyState_run_Frame;
typedef char check_m01_m01_phototourists_touristbwalktolobbystate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TouristBWalkToLobbyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    u32 ref;
    s32 messageData;
} M01_M01_Phototourists_TouristBPoseState_run_Frame;
typedef char check_m01_m01_phototourists_touristbposestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TouristBPoseState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF photoSpot;
    s32 walkResult;
    s32 pose;
} M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run_Frame;
typedef char check_m01_m01_phototourists_touristbplaceatphotopointstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M01_M01_Phototourists_TouristCWalkToLobbyState_run_Frame;
typedef char check_m01_m01_phototourists_touristcwalktolobbystate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TouristCWalkToLobbyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_Frame;
typedef char check_m01_m01_phototourists_touristcwalktoposespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 counter;
} M01_M01_Phototourists_IdleBeforePhotoState_run_Frame;
typedef char check_m01_m01_phototourists_idlebeforephotostate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_IdleBeforePhotoState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    s32 pickupFrame;
    REF photoPoint;
} M01_M01_Phototourists_TakePictureState_run_Frame;
typedef char check_m01_m01_phototourists_takepicturestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TakePictureState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF targetSpot;
    u8 unknown18[4];
} M01_M01_Phototourists_WalkToPhotoSpotState_run_Frame;
typedef char check_m01_m01_phototourists_walktophotospotstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_WalkToPhotoSpotState_run_Frame) == 0x1c) ? 1 : -1];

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
    REF selfActor;
    v3 unknown20;
    u8 unknown2C[12];
} M01_M01_Phototourists_TouristAWalkToLobbyState_run_Frame;
typedef char check_m01_m01_phototourists_touristawalktolobbystate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Phototourists_TouristAWalkToLobbyState_run_Frame) == 0x38) ? 1 : -1];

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

const FUNCTIONCONTROLLER M01_M01_Phototourists_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_IdleBeforePhotoState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_IdleBeforePhotoState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_IdleBeforePhotoState;
const STATECONTROLLER M01_M01_Phototourists_state2;
const FUNCTIONCONTROLLER M01_M01_Phototourists_RaiseCameraState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_RaiseCameraState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TakePictureState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TakePictureState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TakePictureState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TakePictureState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_WalkToPhotoSpotState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_WalkToPhotoSpotState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_WalkToPhotoSpotState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAIdleState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAIdleState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristAIdleState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAWalkToLobbyState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristAWalkToLobbyState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristASidestepState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristASidestepState;
const STATECONTROLLER M01_M01_Phototourists_state7;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAStandAfterPictureState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAStandAfterPictureState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristAStandAfterPictureState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAPoseState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAPoseState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAPoseState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristAPoseState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristAWalkToPoseSpotState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBIdleState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBIdleState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristBIdleState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBWalkToLobbyState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristBWalkToLobbyState;
const STATECONTROLLER M01_M01_Phototourists_state14;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBStandAfterPictureState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBStandAfterPictureState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristBStandAfterPictureState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBPoseState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBPoseState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBPoseState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristBPoseState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristBPlaceAtPhotoPointState;
const STATECONTROLLER M01_M01_Phototourists_state1;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCIdleState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCIdleState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristCIdleState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCWalkToLobbyState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristCWalkToLobbyState;
const STATECONTROLLER M01_M01_Phototourists_state20;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCStandAfterPictureState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCStandAfterPictureState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristCStandAfterPictureState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCWalkToPoseSpotState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_fc;
const STATECONTROLLER M01_M01_Phototourists_TouristCWalkToPoseSpotState;
const FUNCTIONCONTROLLER M01_M01_Phototourists_root_run_fc;
const FUNCTIONCONTROLLER M01_M01_Phototourists_ResetPhotoState_fc;
const STATECONTROLLER M01_M01_Phototourists_root;
f32 M01_M01_Phototourists_root_enter(ScriptState *pSS);
void M01_M01_Phototourists_Imports(ScriptState *pSS);
void M01_M01_Phototourists_on_evm10_meetinlobby(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Phototourists_IdleBeforePhotoState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_IdleBeforePhotoState_run(ScriptState *pSS);
void M01_M01_Phototourists_IdleBeforePhotoState_on_evm10_atpoint(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_IdleBeforePhotoState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_IdleBeforePhotoState_on_evm10_readyforpicture(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_IdleBeforePhotoState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Phototourists_RaiseCameraState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_TakePictureState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_TakePictureState_destroy(ScriptState *pSS);
f32 M01_M01_Phototourists_TakePictureState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_WalkToPhotoSpotState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_WalkToPhotoSpotState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristAIdleState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristAIdleState_run(ScriptState *pSS);
void M01_M01_Phototourists_TouristAIdleState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_TouristAIdleState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_TouristAIdleState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_TouristAIdleState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Phototourists_TouristAWalkToLobbyState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristASidestepState_run(ScriptState *pSS);
void M01_M01_Phototourists_TouristAIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Phototourists_TouristAStandAfterPictureState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristAStandAfterPictureState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristAPoseState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristAPoseState_destroy(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristAPoseState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristAWalkToPoseSpotState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_PlaceTouristsAtPhotoPoint(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristBIdleState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristBIdleState_run(ScriptState *pSS);
void M01_M01_Phototourists_TouristBIdleState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_TouristBIdleState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_TouristBIdleState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_TouristBIdleState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Phototourists_TouristBWalkToLobbyState_run(ScriptState *pSS);
void M01_M01_Phototourists_TouristBIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Phototourists_TouristBStandAfterPictureState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristBStandAfterPictureState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristBPoseState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristBPoseState_destroy(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristBPoseState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristCIdleState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristCIdleState_run(ScriptState *pSS);
void M01_M01_Phototourists_TouristCIdleState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Phototourists_TouristCIdleState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Phototourists_TouristCWalkToLobbyState_run(ScriptState *pSS);
void M01_M01_Phototourists_TouristCIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Phototourists_TouristCStandAfterPictureState_enter(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristCStandAfterPictureState_run(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristCWalkToPoseSpotState_destroy(ScriptState *pSS);
f32 M01_M01_Phototourists_TouristCWalkToPoseSpotState_run(ScriptState *pSS);
void M01_M01_Phototourists_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Phototourists_root_run(ScriptState *pSS);
f32 M01_M01_Phototourists_ResetPhotoState(ScriptState *pSS);
void M01_M01_Phototourists_StaticImports(ScriptState *pSS);
void M01_M01_Phototourists_Initialize(void);
void M01_M01_Phototourists_UnpackResources(ScriptState *pSS);
void M01_M01_Phototourists_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Phototourists_functions[] = {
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
static const STATECONTROLLER *const M01_M01_Phototourists_virtual_states[] = {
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
const FUNCTIONCONTROLLER M01_M01_Phototourists_root_enter_fc = { M01_M01_Phototourists_root_enter, sizeof(M01_M01_Phototourists_root_enter_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_IdleBeforePhotoState_enter_fc = { M01_M01_Phototourists_IdleBeforePhotoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_IdleBeforePhotoState_run_fc = { M01_M01_Phototourists_IdleBeforePhotoState_run, sizeof(M01_M01_Phototourists_IdleBeforePhotoState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_IdleBeforePhotoState_run_Frame, counter), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_RaiseCameraState_run_fc = { M01_M01_Phototourists_RaiseCameraState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TakePictureState_enter_fc = { M01_M01_Phototourists_TakePictureState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TakePictureState_destroy_fc = { M01_M01_Phototourists_TakePictureState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TakePictureState_run_fc = { M01_M01_Phototourists_TakePictureState_run, sizeof(M01_M01_Phototourists_TakePictureState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TakePictureState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_WalkToPhotoSpotState_enter_fc = { M01_M01_Phototourists_WalkToPhotoSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_WalkToPhotoSpotState_run_fc = { M01_M01_Phototourists_WalkToPhotoSpotState_run, sizeof(M01_M01_Phototourists_WalkToPhotoSpotState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_WalkToPhotoSpotState_run_Frame, targetSpot), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAIdleState_enter_fc = { M01_M01_Phototourists_TouristAIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAIdleState_run_fc = { M01_M01_Phototourists_TouristAIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAWalkToLobbyState_run_fc = { M01_M01_Phototourists_TouristAWalkToLobbyState_run, sizeof(M01_M01_Phototourists_TouristAWalkToLobbyState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TouristAWalkToLobbyState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristASidestepState_run_fc = { M01_M01_Phototourists_TouristASidestepState_run, sizeof(M01_M01_Phototourists_TouristASidestepState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TouristASidestepState_run_Frame, direction), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAStandAfterPictureState_enter_fc = { M01_M01_Phototourists_TouristAStandAfterPictureState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAStandAfterPictureState_run_fc = { M01_M01_Phototourists_TouristAStandAfterPictureState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAPoseState_enter_fc = { M01_M01_Phototourists_TouristAPoseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAPoseState_destroy_fc = { M01_M01_Phototourists_TouristAPoseState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAPoseState_run_fc = { M01_M01_Phototourists_TouristAPoseState_run, sizeof(M01_M01_Phototourists_TouristAPoseState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TouristAPoseState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_fc = { M01_M01_Phototourists_TouristAWalkToPoseSpotState_run, sizeof(M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_fc = { M01_M01_Phototourists_PlaceTouristsAtPhotoPoint, sizeof(M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame, x), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBIdleState_enter_fc = { M01_M01_Phototourists_TouristBIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBIdleState_run_fc = { M01_M01_Phototourists_TouristBIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBWalkToLobbyState_run_fc = { M01_M01_Phototourists_TouristBWalkToLobbyState_run, sizeof(M01_M01_Phototourists_TouristBWalkToLobbyState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TouristBWalkToLobbyState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBStandAfterPictureState_enter_fc = { M01_M01_Phototourists_TouristBStandAfterPictureState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBStandAfterPictureState_run_fc = { M01_M01_Phototourists_TouristBStandAfterPictureState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBPoseState_enter_fc = { M01_M01_Phototourists_TouristBPoseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBPoseState_destroy_fc = { M01_M01_Phototourists_TouristBPoseState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBPoseState_run_fc = { M01_M01_Phototourists_TouristBPoseState_run, sizeof(M01_M01_Phototourists_TouristBPoseState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TouristBPoseState_run_Frame, directionX), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run_fc = { M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run, sizeof(M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run_Frame, photoSpot), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCIdleState_enter_fc = { M01_M01_Phototourists_TouristCIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCIdleState_run_fc = { M01_M01_Phototourists_TouristCIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCWalkToLobbyState_run_fc = { M01_M01_Phototourists_TouristCWalkToLobbyState_run, sizeof(M01_M01_Phototourists_TouristCWalkToLobbyState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TouristCWalkToLobbyState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCStandAfterPictureState_enter_fc = { M01_M01_Phototourists_TouristCStandAfterPictureState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCStandAfterPictureState_run_fc = { M01_M01_Phototourists_TouristCStandAfterPictureState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCWalkToPoseSpotState_destroy_fc = { M01_M01_Phototourists_TouristCWalkToPoseSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_fc = { M01_M01_Phototourists_TouristCWalkToPoseSpotState_run, sizeof(M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_Frame), SC_LOCALS_SIZE(M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_root_run_fc = { M01_M01_Phototourists_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Phototourists_ResetPhotoState_fc = { M01_M01_Phototourists_ResetPhotoState, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M01_M01_Phototourists_root = { &M01_M01_Phototourists_root_run_fc, &M01_M01_Phototourists_root_enter_fc, 0, 0, M01_M01_Phototourists_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M01_M01_Phototourists_IdleBeforePhotoState = { &M01_M01_Phototourists_IdleBeforePhotoState_run_fc, &M01_M01_Phototourists_IdleBeforePhotoState_enter_fc, 0, M01_M01_Phototourists_IdleBeforePhotoState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state2, 0 };
const STATECONTROLLER M01_M01_Phototourists_state2 = { &SuspendState_run_fc, 0, 0, M01_M01_Phototourists_IdleBeforePhotoState_messages, M01_M01_Phototourists_functions, 3, 5, &M01_M01_Phototourists_state1, 0 };
const STATECONTROLLER M01_M01_Phototourists_RaiseCameraState = { &M01_M01_Phototourists_RaiseCameraState_run_fc, 0, 0, M01_M01_Phototourists_IdleBeforePhotoState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state2, 0 };
const STATECONTROLLER M01_M01_Phototourists_TakePictureState = { &M01_M01_Phototourists_TakePictureState_run_fc, &M01_M01_Phototourists_TakePictureState_enter_fc, &M01_M01_Phototourists_TakePictureState_destroy_fc, M01_M01_Phototourists_IdleBeforePhotoState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state2, 0 };
const STATECONTROLLER M01_M01_Phototourists_WalkToPhotoSpotState = { &M01_M01_Phototourists_WalkToPhotoSpotState_run_fc, &M01_M01_Phototourists_WalkToPhotoSpotState_enter_fc, 0, M01_M01_Phototourists_IdleBeforePhotoState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state2, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristAIdleState = { &M01_M01_Phototourists_TouristAIdleState_run_fc, &M01_M01_Phototourists_TouristAIdleState_enter_fc, 0, M01_M01_Phototourists_TouristAIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state7, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristAWalkToLobbyState = { &M01_M01_Phototourists_TouristAWalkToLobbyState_run_fc, 0, 0, M01_M01_Phototourists_TouristAIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state7, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristASidestepState = { &M01_M01_Phototourists_TouristASidestepState_run_fc, 0, 0, M01_M01_Phototourists_TouristAIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state7, 0 };
const STATECONTROLLER M01_M01_Phototourists_state7 = { &SuspendState_run_fc, 0, 0, M01_M01_Phototourists_TouristAIdleState_messages, M01_M01_Phototourists_functions, 3, 5, &M01_M01_Phototourists_state1, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristAStandAfterPictureState = { &M01_M01_Phototourists_TouristAStandAfterPictureState_run_fc, &M01_M01_Phototourists_TouristAStandAfterPictureState_enter_fc, 0, M01_M01_Phototourists_TouristAIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state7, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristAPoseState = { &M01_M01_Phototourists_TouristAPoseState_run_fc, &M01_M01_Phototourists_TouristAPoseState_enter_fc, &M01_M01_Phototourists_TouristAPoseState_destroy_fc, M01_M01_Phototourists_TouristAIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state7, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristAWalkToPoseSpotState = { &M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_fc, 0, 0, M01_M01_Phototourists_TouristAIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state7, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristBIdleState = { &M01_M01_Phototourists_TouristBIdleState_run_fc, &M01_M01_Phototourists_TouristBIdleState_enter_fc, 0, M01_M01_Phototourists_TouristBIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state14, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristBWalkToLobbyState = { &M01_M01_Phototourists_TouristBWalkToLobbyState_run_fc, 0, 0, M01_M01_Phototourists_TouristBIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state14, 0 };
const STATECONTROLLER M01_M01_Phototourists_state14 = { &SuspendState_run_fc, 0, 0, M01_M01_Phototourists_TouristBIdleState_messages, M01_M01_Phototourists_functions, 3, 5, &M01_M01_Phototourists_state1, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristBStandAfterPictureState = { &M01_M01_Phototourists_TouristBStandAfterPictureState_run_fc, &M01_M01_Phototourists_TouristBStandAfterPictureState_enter_fc, 0, M01_M01_Phototourists_TouristBIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state14, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristBPoseState = { &M01_M01_Phototourists_TouristBPoseState_run_fc, &M01_M01_Phototourists_TouristBPoseState_enter_fc, &M01_M01_Phototourists_TouristBPoseState_destroy_fc, M01_M01_Phototourists_TouristBIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state14, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristBPlaceAtPhotoPointState = { &M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run_fc, 0, 0, M01_M01_Phototourists_TouristBIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state14, 0 };
const STATECONTROLLER M01_M01_Phototourists_state1 = { &SuspendState_run_fc, 0, 0, 0, M01_M01_Phototourists_functions, 2, 5, &M01_M01_Phototourists_root, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristCIdleState = { &M01_M01_Phototourists_TouristCIdleState_run_fc, &M01_M01_Phototourists_TouristCIdleState_enter_fc, 0, M01_M01_Phototourists_TouristCIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state20, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristCWalkToLobbyState = { &M01_M01_Phototourists_TouristCWalkToLobbyState_run_fc, 0, 0, M01_M01_Phototourists_TouristCIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state20, 0 };
const STATECONTROLLER M01_M01_Phototourists_state20 = { &SuspendState_run_fc, 0, 0, M01_M01_Phototourists_TouristCIdleState_messages, M01_M01_Phototourists_functions, 3, 5, &M01_M01_Phototourists_state1, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristCStandAfterPictureState = { &M01_M01_Phototourists_TouristCStandAfterPictureState_run_fc, &M01_M01_Phototourists_TouristCStandAfterPictureState_enter_fc, 0, M01_M01_Phototourists_TouristCIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state20, 0 };
const STATECONTROLLER M01_M01_Phototourists_TouristCWalkToPoseSpotState = { &M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_fc, 0, &M01_M01_Phototourists_TouristCWalkToPoseSpotState_destroy_fc, M01_M01_Phototourists_TouristCIdleState_messages, M01_M01_Phototourists_functions, 4, 5, &M01_M01_Phototourists_state20, 0 };
static const SCRIPTIMPORT M01_M01_Phototourists_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Phototourists_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Phototourists = {
    "M01_M01_Phototourists",
    sizeof(M01_M01_Phototourists_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M01_M01_Phototourists_root,
    &__ob_script_Alllevels_Civilian,
    M01_M01_Phototourists_virtual_states,
    M01_M01_Phototourists_ProcessMessage,
    M01_M01_Phototourists_Initialize,
    M01_M01_Phototourists_statics,
    M01_M01_Phototourists_Imports,
    M01_M01_Phototourists_StaticImports,
    M01_M01_Phototourists_UnpackResources,
    M01_M01_Phototourists_UnpackStaticResources,
    M01_M01_Phototourists_properties
};

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Phototourists_root_enter_Children;

f32 M01_M01_Phototourists_root_enter(ScriptState *pSS) {
    typedef enum {
        PhotoRoleCamera = 0,
        PhotoRolePoserA = 1,
        PhotoRolePoserB = 2,
        PhotoRoleDrinker = 3
    } PhotoTouristRole;
    typedef struct {
        ScriptFlagWord baseFlags;
        u8 beforeReturnState[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, idleState) - SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, lastVisualFlags)];
        const STATECONTROLLER *returnState;
        u8 beforeActivity[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, perception.level) - SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, approachSource)];
        s32 activityState;
        u8 beforeHumanFlags[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, civFlags) - SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, perception.dress)];
        ScriptFlagWord humanFlags;
        u8 beforePhotoFlags[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, photoFlags) - SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, warnedDress)];
        ScriptFlagWord photoFlags;
        s32 spotIndex;
        REF cameraProp;
        u8 pad29C[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, partnerB) - SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, photographer)];
        REF partnerB;
        u8 pad2A8[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, drinkProp) - SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, secondGuest)];
        REF drinkProp;
        u8 pad2B4[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, pointClip) - SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, thirdCompanion)];
        anim pointClip;
        anim poseLoopClip;
        anim poseStartClip;
        anim poseStopClip;
        anim sidestepClip;
        anim takePictureClip;
        anim lookWatchClip;
        anim smokingClip;
        PhotoTouristRole role;
    } PhotoTouristVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 equipFlags;
    } PhotoRootEnterFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } EquipPropArguments;
    typedef char check_pt_re_layout[(sizeof(void *) != 4 || (sizeof(PhotoTouristVariables) == 0x2CC && sizeof(EquipPropArguments) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M01_M01_Phototourists_root_enter_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PhotoTouristVariables *vars = (PhotoTouristVariables *)pSS->m_pScriptVariables;
    volatile PhotoRootEnterFrame *vframe = (volatile PhotoRootEnterFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        vars->spotIndex = 0;
        vars->photoFlags.bits.b2 = 0;
        vars->photoFlags.bits.b0 = 0;
        vars->photoFlags.bits.b3 = 0;
        vars->photoFlags.bits.b1 = 0;
        vars->photoFlags.bits.b4 = 0;
        vars->poseStartClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02_Start");
        vars->poseLoopClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02");
        vars->poseStopClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02_Stop");
        vars->takePictureClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TakePicture");
        vars->pointClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
        vars->sidestepClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk/Sidestep_Left");
        vars->lookWatchClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookWatch");
        vars->smokingClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/UB_Smoking");
        vars->baseFlags.bits.b9 = 1;
        vars->humanFlags.bits.b2 = 0;
        vars->activityState = 0;
        if (vars->cameraProp != 0) {
            EquipPropArguments *equip = (EquipPropArguments *)pFrame->m_pNextVariables;
            vars->role = PhotoRoleCamera;
            equip->actor = pSS->m_rThis;
            equip->item = vars->cameraProp;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        } else if (vars->drinkProp != 0) {
            EquipPropArguments *equip = (EquipPropArguments *)pFrame->m_pNextVariables;
            vars->role = PhotoRoleDrinker;
            equip->actor = pSS->m_rThis;
            equip->item = vars->drinkProp;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToLeftHand_fc);
            return SC_CONTINUE;
        } else if (vars->partnerB != 0) {
            vars->returnState = &M01_M01_Phototourists_TouristBIdleState;
            vars->role = PhotoRolePoserB;
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Phototourists_TouristBIdleState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            vars->returnState = &M01_M01_Phototourists_TouristAIdleState;
            vars->role = PhotoRolePoserA;
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Phototourists_TouristAIdleState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3: {
        const STATECONTROLLER *nextState = &M01_M01_Phototourists_IdleBeforePhotoState;
        vframe->equipFlags.b0 = ((const EquipPropArguments *)pFrame->m_pNextVariables)->result.b0;
        vars->returnState = nextState;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = nextState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 5: {
        const STATECONTROLLER *nextState = &M01_M01_Phototourists_TouristCIdleState;
        vframe->equipFlags.b1 = ((const EquipPropArguments *)pFrame->m_pNextVariables)->result.b0;
        vars->returnState = nextState;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = nextState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 4:
    case 6:
    case 7:
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Phototourists_Imports(ScriptState *pSS) {
    M01_M01_Phototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->cameraProp, sizeof(pScriptVariables->cameraProp));
    SF.Input(&pScriptVariables->drinkProp, sizeof(pScriptVariables->drinkProp));
    SF.Input(&pScriptVariables->partnerB, sizeof(pScriptVariables->partnerB));
    SF.Input(&pScriptVariables->secondGuest, sizeof(pScriptVariables->secondGuest));
    SF.Input(&pScriptVariables->thirdCompanion, sizeof(pScriptVariables->thirdCompanion));
    SF.Input(&pScriptVariables->photographer, sizeof(pScriptVariables->photographer));
    SF.Input(&pScriptVariables->waitSpot, sizeof(pScriptVariables->waitSpot));
    SF.Input(&pScriptVariables->photoPoints, sizeof(pScriptVariables->photoPoints));
    SF.Input(&pScriptVariables->spotList, sizeof(pScriptVariables->spotList));
    SF.Input(&pScriptVariables->poseSpot, sizeof(pScriptVariables->poseSpot));
    SF.Input(&pScriptVariables->secondMarker, sizeof(pScriptVariables->secondMarker));
    SF.Input(&pScriptVariables->importedRef2A0, sizeof(pScriptVariables->importedRef2A0));
}

void M01_M01_Phototourists_on_evm10_meetinlobby(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { CallFrameSize = sizeof(ScriptStateTransitionFrame) };

    const M01_M01_Phototourists_Variables *vars = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(CallFrameSize);
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (vars->perception.level == eInterestlevel_Neutral) {
        s32 role = vars->role;
        if (role == 2) {
            ((ScriptStateTransitionFrame *)frame)->target = &M01_M01_Phototourists_TouristBWalkToLobbyState;
            __ob_rt_call_state(pSS, frame, 6, &__ob_rt_change_state);
        } else if (role == 1) {
            ((ScriptStateTransitionFrame *)frame)->target = &M01_M01_Phototourists_TouristAWalkToLobbyState;
            __ob_rt_call_state(pSS, frame, 7, &__ob_rt_change_state);
        } else if (role == 3) {
            ((ScriptStateTransitionFrame *)frame)->target = &M01_M01_Phototourists_TouristCWalkToLobbyState;
            __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M01_M01_Phototourists_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF waypoint;
        s32 notifyId;
    } WaypointNotifyMessage;
    enum { MeetingWaypoint = 1,
        LobbyWaypoint = 2 };
    const M01_M01_Phototourists_Variables *variables = pSS->m_pScriptVariables;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));
    const WaypointNotifyMessage *notice = pData;

    if (transition == NULL)
        ZDebugBreak();
    if (notice->notifyId == MeetingWaypoint && variables->perception.level == eInterestlevel_Neutral) {
        SF.SendScriptCommand(variables->partnerB, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        SF.SendScriptCommand(variables->secondGuest, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        SF.SendScriptCommand(variables->thirdCompanion, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        transition->target = &M01_M01_Phototourists_WalkToPhotoSpotState;
        __ob_rt_call_state(pSS, &transition->header, 9, &__ob_rt_change_state);
    } else if (notice->notifyId == LobbyWaypoint && variables->perception.level == eInterestlevel_Neutral && variables->role == 0) {
        transition->target = &M01_M01_Phototourists_RaiseCameraState;
        __ob_rt_call_state(pSS, &transition->header, 10, &__ob_rt_change_state);
    }
    SF.Free(transition);
}

f32 M01_M01_Phototourists_IdleBeforePhotoState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Phototourists_ResetPhotoState_fc);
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
} M01_M01_Phototourists_IdleBeforePhotoState_run_Children;

f32 M01_M01_Phototourists_IdleBeforePhotoState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Phototourists_IdleBeforePhotoState_run_Frame *frame;
    const volatile M01_M01_Phototourists_IdleBeforePhotoState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Phototourists_IdleBeforePhotoState_run_Frame *)pFrame;
    vframe = (const volatile M01_M01_Phototourists_IdleBeforePhotoState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Phototourists_IdleBeforePhotoState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Phototourists_IdleBeforePhotoState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->counter = 0;
    case 2:
    case 5:
loop_check:
        if (vframe->counter < 4) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    case 4:
        frame->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto loop_check;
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

void M01_M01_Phototourists_IdleBeforePhotoState_on_evm10_atpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm10_atpoint_Payload *payload = pData;
    s32 touristIndex;
    M01_M01_Phototourists_Variables *pScriptVariables;

    touristIndex = payload->touristIndex;
    pScriptVariables = pSS->m_pScriptVariables;
    if (touristIndex == 2) {
        pScriptVariables->secondAtPoint = 1;
        return;
    }
    if (touristIndex == 1) {
        pScriptVariables->firstAtPoint = 1;
    }
}

void M01_M01_Phototourists_IdleBeforePhotoState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Phototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->moveCloserRequested = 1;
}

void M01_M01_Phototourists_IdleBeforePhotoState_on_evm10_readyforpicture(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm10_readyforpicture_Payload *payload = pData;
    s32 touristIndex;
    M01_M01_Phototourists_Variables *pScriptVariables;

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

void M01_M01_Phototourists_IdleBeforePhotoState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_readyforpicture:
        M01_M01_Phototourists_IdleBeforePhotoState_on_evm10_readyforpicture(pSS, msg, pData);
        return;
    case MSG_evm10_movecloser:
        M01_M01_Phototourists_IdleBeforePhotoState_on_evm10_movecloser(pSS, msg, pData);
        return;
    case MSG_evm10_atpoint:
        M01_M01_Phototourists_IdleBeforePhotoState_on_evm10_atpoint(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Phototourists_RaiseCameraState_run_Children;

f32 M01_M01_Phototourists_RaiseCameraState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Phototourists_RaiseCameraState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Phototourists_RaiseCameraState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = pScriptVariables->cameraClip;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

f32 M01_M01_Phototourists_TakePictureState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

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

f32 M01_M01_Phototourists_TakePictureState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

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
        pScriptVariables->spotIndex++;
        if (pScriptVariables->spotIndex >= ScriptImports.Zlist__Getcount(pScriptVariables->spotList)) {
            pScriptVariables->spotIndex = 0;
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

f32 M01_M01_Phototourists_TakePictureState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        union {
            u8 result;
            struct {
                u8 turnedToPhotoPoint : 1;
                u8 finishedGroupPhoto : 1;
                u8 : 6;
            };
        };
        s32 pickupFrame;
        REF photoPoint;
    } PictureFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
        f32 angle;
        u8 reserved[8];
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef struct {
        LocalVarEntry header;
        sptr seconds;
    } WaitArguments;
    typedef struct { u8 finishedGroupPhoto; } PictureDoneMessage;
    enum { FirstGuestReady = 1 << 1,
        SecondGuestReady = 1 << 3 };
    enum { TurnSucceeded = 1,
        PlayOnce = 1,
        LoopAnimation = 5 };
    enum { BothGuestsReady = FirstGuestReady | SecondGuestReady };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Phototourists_Variables *variables = pSS->m_pScriptVariables;
    PictureFrame *picture = (PictureFrame *)pFrame;
    volatile PictureFrame *livePicture = picture;
    PictureDoneMessage first, second, other;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(Alllevels_Human_TurnToFaceObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        picture->photoPoint = ScriptImports.Zlist__Getref(variables->photoPoints, variables->spotIndex);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = livePicture->photoPoint;
        turn->quickTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        picture->result = (picture->result & ~TurnSucceeded) |
            (((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->result & TurnSucceeded);
        SF.SendScriptCommand(variables->partnerB, MSG_evm10_takepicture, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendScriptCommand(variables->secondGuest, MSG_evm10_takepicture, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4: {
        volatile PlaybackArguments *playback = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
        playback->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        playback->mode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
    case 6:
    case 7:
    case 9:
        if ((variables->photoFlags & BothGuestsReady) == BothGuestsReady) {
        case 10:
            pFrame->m_lFunctionIndex = 11;
            return 2.2f;
        }
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 0.2f;
    case 11:
        picture->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->cameraClip, eMeta_PICKUP);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        {
            volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
            args->clip = variables->cameraClip;
            args->mode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 12:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        ((WaitArguments *)pFrame->m_pNextVariables)->seconds = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 13:
        livePicture->finishedGroupPhoto = variables->spotIndex == 0;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        {
            volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
            args->clip = variables->cameraClip;
            args->mode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 14: {
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        first.finishedGroupPhoto = livePicture->finishedGroupPhoto;
        SF.SendScriptCommand(variables->partnerB, MSG_evm10_picturedone, &first, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 15)) {
            return 0.0f;
        }
    }
    case 15: {
        second.finishedGroupPhoto = livePicture->finishedGroupPhoto;
        SF.SendScriptCommand(variables->secondGuest, MSG_evm10_picturedone, &second, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 16)) {
            return 0.0f;
        }
    }
    case 16: {
        other.finishedGroupPhoto = livePicture->finishedGroupPhoto;
        SF.SendScriptCommand(variables->thirdCompanion, MSG_evm10_picturedone, &other, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 17)) {
            return 0.0f;
        }
    }
    case 17:
        if (livePicture->finishedGroupPhoto) {
            ((WaitArguments *)pFrame->m_pNextVariables)->seconds = 0;
            __ob_rt_call(pSS, pFrame, 18, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 19:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Phototourists_IdleBeforePhotoState;
        __ob_rt_call_state(pSS, pFrame, 20, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 18:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Phototourists_WalkToPhotoSpotState;
        __ob_rt_call_state(pSS, pFrame, 19, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 20:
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

f32 M01_M01_Phototourists_WalkToPhotoSpotState_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Phototourists_ResetPhotoState_fc);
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
} M01_M01_Phototourists_WalkToPhotoSpotState_run_Children;

f32 M01_M01_Phototourists_WalkToPhotoSpotState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum { PhotoMoveNone } PhotoMoveResult;
    typedef struct {
        LocalVarEntry header;
        REF targetSpot;
        PhotoMoveResult moveResult;
    } PhotoState6Frame;
    typedef struct {
        LocalVarEntry header;
        PhotoMoveResult moveResult;
        FlagBits8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    enum {
        CallFrameSize = sizeof(M01_M01_Phototourists_WalkToPhotoSpotState_run_Children),
        SpotSelectedMsg = MSG_evm10_comesowecantakepicture,
        TakePoseMsg = MSG_evm10_movecloser,
        BothReadyMask = 5,
        PhotoDoneMask = 0x10,
        PlayOnce = 1,
        LoopAnimation = 5
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Phototourists_Variables *vars = pSS->m_pScriptVariables;
    PhotoState6Frame *frame = (PhotoState6Frame *)pFrame;
    volatile PhotoState6Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile MoveArguments *move;
        frame->targetSpot = ScriptImports.Zlist__Getref(vars->spotList, vars->spotIndex);
        move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vframe->targetSpot;
        move->callback = NULL;
        move->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        s32 messageData;
        frame->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        messageData = vars->spotIndex;
        SF.SendScriptCommand(vars->secondGuest, SpotSelectedMsg, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    }
    case 3: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vars->pointClip;
        animArgs->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
    case 6:
    case 7:
    case 9:
        if ((vars->photoFlags & BothReadyMask) != BothReadyMask) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            pFrame->m_lFunctionIndex = 9;
            return 0.5f;
        }
    case 10:
        SF.SendScriptCommand(vars->secondGuest, TakePoseMsg, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        SF.SendScriptCommand(vars->partnerB, TakePoseMsg, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12:
    case 13:
    case 14:
    case 16:
        if (!(vars->photoFlags & PhotoDoneMask)) {
            if (__ob_rt_check_timeout(pSS, 15)) {
                return 0.0f;
            }
        case 15:
            pFrame->m_lFunctionIndex = 16;
            return 0.2f;
        }
    case 17:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Phototourists_TakePictureState;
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

f32 M01_M01_Phototourists_TouristAIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Phototourists_ResetPhotoState_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Phototourists_TouristAIdleState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M01_M01_Phototourists_TouristAIdleState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Phototourists_TouristAWalkToPoseSpotState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Phototourists_TouristAIdleState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Phototourists_TouristASidestepState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Phototourists_TouristAIdleState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { u8 finishedGroupPhoto; } PictureDoneMessage;
    const PictureDoneMessage *picture = pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    ScriptStateChangeArguments *transition;

    if (pFrame == NULL) {
        ZDebugBreak();
    }

    transition = (ScriptStateChangeArguments *)pFrame;
    if (picture->finishedGroupPhoto == 1) {
        transition->target = &M01_M01_Phototourists_TouristAStandAfterPictureState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
    } else {
        transition->target = &M01_M01_Phototourists_TouristAIdleState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M01_M01_Phototourists_TouristAIdleState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Phototourists_TouristAPoseState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
} M01_M01_Phototourists_TouristAWalkToLobbyState_run_Children;

f32 M01_M01_Phototourists_TouristAWalkToLobbyState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum { PhotoMoveNone } PhotoMoveResult;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 turnResult;
        u8 pad15[3];
        PhotoMoveResult moveResult;
        REF selfActor;
        v3 direction;
        v3 position;
    } PhotoState9Frame;
    typedef struct {
        LocalVarEntry header;
        PhotoMoveResult moveResult;
        FlagBits8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } quickTurn;
        u8 pad16[2];
        f32 tolerance;
        v3 direction;
    } TurnDirectionArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15;
        anim clip;
    } UpperBodyAnimArguments;
    typedef struct {
        LocalVarEntry header;
        sptr waitMode;
    } WaitArguments;
    enum { CallFrameSize = sizeof(M01_M01_Phototourists_TouristAWalkToLobbyState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Phototourists_Variables *vars = pSS->m_pScriptVariables;
    PhotoState9Frame *frame = (PhotoState9Frame *)pFrame;
    volatile PhotoState9Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->waitSpot;
        move->callback = NULL;
        move->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframe->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
    case 3:
    case 4:
    case 6:
    case 8:
poll_loop:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (0.8f < ScriptImports.Engine__Random()) {
            if (0.6f < ScriptImports.Engine__Random()) {
                volatile UpperBodyAnimArguments *ub = (volatile UpperBodyAnimArguments *)pFrame->m_pNextVariables;
                ub->clip = vars->smokingClip;
                ub->flags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            } else {
                volatile TurnDirectionArguments *turn;
                frame->selfActor = pSS->m_rThis;
                ScriptImports.Zgeom__Getposdir(vframe->selfActor, &frame->position, &frame->direction);
                ScriptImports.Math__Vneg(&frame->direction);
                turn = (volatile TurnDirectionArguments *)pFrame->m_pNextVariables;
                turn->direction = *(const volatile v3 *)&frame->direction;
                turn->quickTurn.quickTurn = 0;
                ((volatile TurnDirectionArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceDirection_fc);
                return SC_CONTINUE;
            }
        } else {
            ((WaitArguments *)pFrame->m_pNextVariables)->waitMode = 0;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 7:
        vframe->turnResult.b0 = ((const TurnDirectionArguments *)pFrame->m_pNextVariables)->result.b0;
        goto poll_loop;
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
} M01_M01_Phototourists_TouristASidestepState_run_Children;

f32 M01_M01_Phototourists_TouristASidestepState_run(ScriptState *pSS) {
    v3 *direction;
    LocalVarEntry *pFrame;
    M01_M01_Phototourists_TouristASidestepState_run_Frame *frame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Phototourists_TouristASidestepState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Phototourists_TouristASidestepState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Phototourists_TouristASidestepState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = &frame->direction;
        ScriptImports.Zgeom__Getposdir(pScriptVariables->poseSpot, &frame->position, direction);
        ScriptImports.Math__Vneg(direction);
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
        next->clip = pScriptVariables->sidestepClip;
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

void M01_M01_Phototourists_TouristAIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_comesowecantakepicture:
        M01_M01_Phototourists_TouristAIdleState_on_evm10_comesowecantakepicture(pSS, msg, pData);
        return;
    case MSG_evm10_picturedone:
        M01_M01_Phototourists_TouristAIdleState_on_evm10_picturedone(pSS, msg, pData);
        return;
    case MSG_evm10_takepicture:
        M01_M01_Phototourists_TouristAIdleState_on_evm10_takepicture(pSS, msg, pData);
        return;
    case MSG_evm10_movecloser:
        M01_M01_Phototourists_TouristAIdleState_on_evm10_movecloser(pSS, msg, pData);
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

f32 M01_M01_Phototourists_TouristAStandAfterPictureState_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Phototourists_ResetPhotoState_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Phototourists_TouristAStandAfterPictureState_run(ScriptState *pSS) {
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

f32 M01_M01_Phototourists_TouristAPoseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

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
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Phototourists_TouristAPoseState_destroy(ScriptState *pSS) {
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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Phototourists_TouristAPoseState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforePhotographer[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, photographer)];
        REF photographer;
        u8 pad2A0[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, poseLoopClip) - SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, importedRef2A0)];
        anim poseLoopClip;
        anim poseStartClip;
        anim poseStopClip;
        u8 pad2C0[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, poseSpot) - SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, sidestepClip)];
        REF poseSpot;
    } PhotoState12Variables;
    typedef enum { PoseNotReady = 0,
        PoseReady = 1 } PoseReadyState;
    typedef struct {
        LocalVarEntry header;
        v3 direction;
        v3 position;
        PoseReadyState readyValue;
    } PhotoState12Frame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 endFrame;
        f32 blendFrames;
        f32 speed;
        f32 startFrame;
        sptr alignFlag;
        anim clip;
        u8 pad2E[2];
        v3 direction;
        v3 position;
    } AlignedAnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef char check_pt_s12_layout[(sizeof(void *) != 4 || (sizeof(PhotoState12Variables) == 0x2D0 && sizeof(PhotoState12Frame) == 0x30 && sizeof(AlignedAnimArguments) == 0x48 && sizeof(PlayAnimArguments) == 0x1C)) ? 1 : -1];
    enum { PoseReadyMsg = MSG_evm10_readyforpicture,
        PlayOnce = 1 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const PhotoState12Variables *vars = (const PhotoState12Variables *)pSS->m_pScriptVariables;
    PhotoState12Frame *frame = (PhotoState12Frame *)pFrame;
    volatile PhotoState12Frame *vframe = frame;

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
    case 1: {
        s32 messageData;
        REF self;
        REF photographer;
        ScriptImports.Zgeom__Getposdir(vars->poseSpot, &frame->position, &frame->direction);
        ScriptImports.Math__Vneg(&frame->direction);
        self = ((const volatile ScriptState *)pSS)->m_rThis;
        frame->readyValue = PoseReady;
        photographer = ((const volatile PhotoState12Variables *)vars)->photographer;
        messageData = vframe->readyValue;
        SF.SendScriptCommand(photographer, PoseReadyMsg, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    }
    case 2: {
        volatile AlignedAnimArguments *animArgs;
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, vars->poseStartClip, vars->poseSpot, &frame->position);
        animArgs = (volatile AlignedAnimArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)animArgs;
            vargs->clip = vars->poseStartClip;
            vargs->pos = *(const volatile v3 *)&frame->position;
            vargs->dir = *(const volatile v3 *)&frame->direction;
            vargs->blendOut = 3.0f;
            vargs->start = 0.0f;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = PlayOnce;
        }
        animArgs->alignFlag = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)animArgs;
            vargs->clip = vars->poseLoopClip;
            vargs->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)animArgs;
            vargs->clip = vars->poseLoopClip;
            vargs->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)animArgs;
            vargs->clip = vars->poseLoopClip;
            vargs->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)animArgs;
            vargs->clip = vars->poseStopClip;
            vargs->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M01_M01_Phototourists_ResetPhotoState_fc);
        return SC_CONTINUE;
    case 8:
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
} M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Children;

f32 M01_M01_Phototourists_TouristAWalkToPoseSpotState_run(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Frame *frame;
    volatile M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 resume2;
    M01_M01_Phototourists_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Frame *)pFrame;
    vframe = (volatile M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Phototourists_TouristAWalkToPoseSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M01_M01_Phototourists_Variables *variables = pScriptVariables;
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

f32 M01_M01_Phototourists_PlaceTouristsAtPhotoPoint(ScriptState *pSS) {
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
    const M01_M01_Phototourists_Variables *variables = pSS->m_pScriptVariables;
    PhotoPlacementFrame *placement = (PhotoPlacementFrame *)pFrame;
    volatile M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame *livePlacement = (volatile M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        livePlacement->photoPoint = ScriptImports.Zlist__Getref(variables->photoPoints, variables->spotIndex);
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

f32 M01_M01_Phototourists_TouristBIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Phototourists_ResetPhotoState_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Phototourists_TouristBIdleState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M01_M01_Phototourists_TouristBIdleState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm10_comesowecantakepicture_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M01_M01_Phototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->spotIndex = payload->pointIndex;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Phototourists_TouristBPlaceAtPhotoPointState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Phototourists_TouristBIdleState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    {
        M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame *args = (M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame *)callFrame;
        args->firstDistance = 60.5f;
        args->secondDistance = -80.0f;
    }
    __ob_rt_call(pSS, &callFrame->header, 3, &M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_fc);
    ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
    SF.Free(callFrame);
}

void M01_M01_Phototourists_TouristBIdleState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { u8 finishedGroupPhoto; } PictureDoneMessage;
    const PictureDoneMessage *picture = pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    ScriptStateChangeArguments *transition;

    if (pFrame == NULL) {
        ZDebugBreak();
    }

    transition = (ScriptStateChangeArguments *)pFrame;
    if (picture->finishedGroupPhoto == 1) {
        transition->target = &M01_M01_Phototourists_TouristBStandAfterPictureState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
    } else {
        transition->target = &M01_M01_Phototourists_TouristBIdleState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M01_M01_Phototourists_TouristBIdleState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Phototourists_TouristBPoseState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M01_M01_Phototourists_TouristBWalkToLobbyState_run_Children;

f32 M01_M01_Phototourists_TouristBWalkToLobbyState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum { PhotoMoveNone } PhotoMoveResult;
    typedef struct {
        LocalVarEntry header;
        PhotoMoveResult moveResult;
    } PhotoState16Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15;
        anim clip;
    } UpperBodyAnimArguments;
    enum { CallFrameSize = sizeof(M01_M01_Phototourists_TouristBWalkToLobbyState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Phototourists_Variables *vars = pSS->m_pScriptVariables;
    PhotoState16Frame *frame = (PhotoState16Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *move = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        move->target = vars->waitSpot;
        move->followUp = NULL;
        move->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((PhotoMoveResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
    case 3:
    case 4:
poll_loop:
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
            volatile UpperBodyAnimArguments *ub = (volatile UpperBodyAnimArguments *)pFrame->m_pNextVariables;
            ub->clip = vars->lookWatchClip;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)ub)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        case 7:;
        }
        goto poll_loop;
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

void M01_M01_Phototourists_TouristBIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_comesowecantakepicture:
        M01_M01_Phototourists_TouristBIdleState_on_evm10_comesowecantakepicture(pSS, msg, pData);
        return;
    case MSG_evm10_picturedone:
        M01_M01_Phototourists_TouristBIdleState_on_evm10_picturedone(pSS, msg, pData);
        return;
    case MSG_evm10_takepicture:
        M01_M01_Phototourists_TouristBIdleState_on_evm10_takepicture(pSS, msg, pData);
        return;
    case MSG_evm10_movecloser:
        M01_M01_Phototourists_TouristBIdleState_on_evm10_movecloser(pSS, msg, pData);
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

f32 M01_M01_Phototourists_TouristBStandAfterPictureState_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Phototourists_ResetPhotoState_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Phototourists_TouristBStandAfterPictureState_run(ScriptState *pSS) {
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

f32 M01_M01_Phototourists_TouristBPoseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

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
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Phototourists_TouristBPoseState_destroy(ScriptState *pSS) {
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
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
} M01_M01_Phototourists_TouristBPoseState_run_Children;

f32 M01_M01_Phototourists_TouristBPoseState_run(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *direction;
    LocalVarEntry *pFrame;
    M01_M01_Phototourists_TouristBPoseState_run_Frame *frame;
    volatile M01_M01_Phototourists_TouristBPoseState_run_Frame *vframe;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *child;
    s32 resume2;
    u16 animationClip;
    M01_M01_Phototourists_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Phototourists_TouristBPoseState_run_Frame *)pFrame;
    vframe = (volatile M01_M01_Phototourists_TouristBPoseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Phototourists_TouristBPoseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Phototourists_TouristBPoseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = (LocalVarEntry *)&frame->directionX;
        frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->photoPoints, pScriptVariables->spotIndex);
        ScriptImports.Zgeom__Getposdir(vframe->ref, (v3 *)&frame->positionX, (v3 *)direction);
        ScriptImports.Math__Vneg((v3 *)direction);
        frame->messageData = 2;
        messageData = vframe->messageData;
        SF.SendScriptCommand((*(ScriptReference *)&pScriptVariables->photographer), MSG_evm10_readyforpicture, &messageData, (*(ScriptReference *)&pSS->m_rThis));
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zlink__Getanimendpoint((*(ScriptReference *)&pSS->m_rThis), pScriptVariables->poseStartClip, vframe->ref, (v3 *)&frame->positionX);
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->clip = pScriptVariables->poseStartClip;
        *(volatile s32 *)&next->pos.x = vframe->positionX;
        *(volatile s32 *)&next->pos.y = vframe->positionY;
        *(volatile s32 *)&next->pos.z = vframe->positionZ;
        *(volatile s32 *)&next->dir.x = vframe->directionX;
        *(volatile s32 *)&next->dir.y = vframe->directionY;
        *(volatile s32 *)&next->dir.z = vframe->directionZ;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->blendOut = 3.0f;
        *(volatile s32 *)&next->start = 0;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = 1;
        }
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        animationClip = pScriptVariables->poseLoopClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        animationClip = pScriptVariables->poseLoopClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        animationClip = pScriptVariables->poseLoopClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        animationClip = pScriptVariables->poseStopClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M01_M01_Phototourists_ResetPhotoState_fc);
        return SC_CONTINUE;
    case 8:
        ScriptImports.Zactor__Usereservations((*(ScriptReference *)&pSS->m_rThis));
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
    M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_Frame M01_M01_Phototourists_PlaceTouristsAtPhotoPoint;
} M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run_Children;

f32 M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforePhotoSpotIndex[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, spotIndex)];
        s32 photoSpotIndex;
        u8 pad298[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, photographer) - SC_MEMBER_END(M01_M01_Phototourists_Variables, spotIndex)];
        ScriptReference photographer;
        u8 pad2A0[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, partnerB) - SC_MEMBER_END(M01_M01_Phototourists_Variables, photographer)];
        REF firstCompanion;
        u8 pad2A8[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, thirdCompanion) - SC_MEMBER_END(M01_M01_Phototourists_Variables, partnerB)];
        REF thirdCompanion;
        u8 pad2B8[SC_MEMBER_OFFSET(M01_M01_Phototourists_Variables, photoPoints) - SC_MEMBER_END(M01_M01_Phototourists_Variables, thirdCompanion)];
        REF photoSpots;
    } PhotoTouristVariables;
    typedef char check_photo_tourist_variables[(sizeof(void *) != 4 || sizeof(PhotoTouristVariables) == 0x2D8) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile REF photoSpot;
        s32 walkResult;
        volatile s32 pose;
    } PhotoFrame;
    typedef char check_photo_frame[(sizeof(void *) != 4 || sizeof(PhotoFrame) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        f32 firstMarkerOffset;
        f32 secondMarkerOffset;
    } MarkerArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceTarget : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } WalkArguments;
    typedef char check_walk_arguments[(sizeof(void *) != 4 || sizeof(WalkArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        sptr delaySeconds;
    } ReactArguments;
    enum { ChildFrameSize = sizeof(M01_M01_Phototourists_TouristBPlaceAtPhotoPointState_run_Children),
        StandingPose = 2 };
    LocalVarEntry *pFrame;
    PhotoFrame *frame;
    const PhotoTouristVariables *variables;
    volatile MarkerArguments *markers;
    volatile WalkArguments *walk;
    s32 firstComeData;
    s32 thirdComeData;
    s32 atPointData;

    pFrame = __ob_rt_frame(pSS);
    frame = (PhotoFrame *)pFrame;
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
        frame->photoSpot = ScriptImports.Zlist__Getref(variables->photoSpots, variables->photoSpotIndex);
        markers = (volatile MarkerArguments *)pFrame->m_pNextVariables;
        markers->firstMarkerOffset = 90.5f;
        markers->secondMarkerOffset = -80.0f;
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Phototourists_PlaceTouristsAtPhotoPoint_fc);
        return SC_CONTINUE;
    case 2:
        firstComeData = 0;
        SF.SendScriptCommand(variables->firstCompanion, MSG_evm10_comesowecantakepicture, &firstComeData, (*(ScriptReference *)&pSS->m_rThis));
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        thirdComeData = 0;
        SF.SendScriptCommand(variables->thirdCompanion, MSG_evm10_comesowecantakepicture, &thirdComeData, (*(ScriptReference *)&pSS->m_rThis));
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        walk = (volatile WalkArguments *)pFrame->m_pNextVariables;
        walk->target = frame->photoSpot;
        walk->followUp = NULL;
        walk->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        frame->walkResult = ((const volatile WalkArguments *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement((*(ScriptReference *)&pSS->m_rThis));
        frame->pose = StandingPose;
        atPointData = frame->pose;
        SF.SendScriptCommand(variables->photographer, MSG_evm10_atpoint, &atPointData, (*(ScriptReference *)&pSS->m_rThis));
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
        ((volatile ReactArguments *)pFrame->m_pNextVariables)->delaySeconds = 0;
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

f32 M01_M01_Phototourists_TouristCIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Phototourists_Variables *pScriptVariables;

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

f32 M01_M01_Phototourists_TouristCIdleState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M01_M01_Phototourists_TouristCIdleState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Phototourists_TouristCWalkToPoseSpotState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Phototourists_TouristCIdleState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { CallFrameSize = sizeof(ScriptStateTransitionFrame) };

    LocalVarEntry *frame = SF.Alloc(CallFrameSize);
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (*(const u8 *)pData == 1) {
        ((ScriptStateTransitionFrame *)frame)->target = &M01_M01_Phototourists_TouristCStandAfterPictureState;
        __ob_rt_call_state(pSS, frame, 4, &__ob_rt_change_state);
    } else {
        ((ScriptStateTransitionFrame *)frame)->target = &M01_M01_Phototourists_TouristCIdleState;
        __ob_rt_call_state(pSS, frame, 5, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M01_M01_Phototourists_TouristCWalkToLobbyState_run_Children;

f32 M01_M01_Phototourists_TouristCWalkToLobbyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Phototourists_TouristCWalkToLobbyState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Phototourists_TouristCWalkToLobbyState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Phototourists_TouristCWalkToLobbyState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Phototourists_TouristCWalkToLobbyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->waitSpot);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkToWaypointResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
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

void M01_M01_Phototourists_TouristCIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_comesowecantakepicture:
        M01_M01_Phototourists_TouristCIdleState_on_evm10_comesowecantakepicture(pSS, MSG_evm10_comesowecantakepicture, pData);
        return;
    case MSG_evm10_picturedone:
        M01_M01_Phototourists_TouristCIdleState_on_evm10_picturedone(pSS, MSG_evm10_picturedone, pData);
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

f32 M01_M01_Phototourists_TouristCStandAfterPictureState_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Phototourists_ResetPhotoState_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Phototourists_TouristCStandAfterPictureState_run(ScriptState *pSS) {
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

f32 M01_M01_Phototourists_TouristCWalkToPoseSpotState_destroy(ScriptState *pSS) {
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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_Children;

f32 M01_M01_Phototourists_TouristCWalkToPoseSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M01_M01_Phototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Phototourists_TouristCWalkToPoseSpotState_run_Children);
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
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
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

void M01_M01_Phototourists_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_meetinlobby:
        M01_M01_Phototourists_on_evm10_meetinlobby(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M01_M01_Phototourists_on_waypointnotify(pSS, msg, pData);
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

f32 M01_M01_Phototourists_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M01_M01_Phototourists_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Phototourists_root_enter_fc);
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

f32 M01_M01_Phototourists_ResetPhotoState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Phototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondAtPoint = 0;
        pScriptVariables->firstAtPoint = 0;
        pScriptVariables->secondReadyForPicture = 0;
        pScriptVariables->firstReadyForPicture = 0;
        pScriptVariables->moveCloserRequested = 0;
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Phototourists_StaticImports(ScriptState *pSS) {
}

void M01_M01_Phototourists_Initialize(void) {
}

void M01_M01_Phototourists_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Phototourists_UnpackStaticResources(ScriptState *pSS) {
}
