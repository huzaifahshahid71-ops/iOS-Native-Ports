#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M03_M03_OPERATOURIST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 operaTouristFlags; \
        struct { \
            u8 followingHitman : 1; \
            u8 waiting : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 waitStartTime; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state6NextState; \
    REF tourGuide; \
    ScriptReference watchedSuit; \
    anim femaleIdleClip; \
    anim maleIdleClip; \
    REF pointList; \
    v3 lastHitmanPos; \
    REF tourPointList;

typedef struct {
    M03_M03_OPERATOURIST_VARIABLES
} M03_M03_Operatourist_Variables;
typedef char check_m03_m03_operatourist_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 cooldownFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} M03_M03_Operatourist_CheckCooldownOver_Frame;
typedef char check_m03_m03_operatourist_checkcooldownover_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_CheckCooldownOver_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr2;
    u8 nr;
    u8 unknown16[2];
    f32 distancebetweenobjects;
    f32 distancebetweenobjects2;
} M03_M03_Operatourist_FindFarthestPointFromHitman_Frame;
typedef char check_m03_m03_operatourist_findfarthestpointfromhitman_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_FindFarthestPointFromHitman_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 speechFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 speechFlagsPad;
    u8 unknown16;
    u8 unknown17;
} M03_M03_Operatourist_MaybePlayActorSpeech_Frame;
typedef char check_m03_m03_operatourist_maybeplayactorspeech_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_MaybePlayActorSpeech_Frame) == 0x18) ? 1 : -1];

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
    f32 idleRoll;
    REF selfCopy;
    v3 unknown20;
    u8 unknown2C[12];
} M03_M03_Operatourist_PlayTouristIdleAnimation_Frame;
typedef char check_m03_m03_operatourist_playtouristidleanimation_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_PlayTouristIdleAnimation_Frame) == 0x38) ? 1 : -1];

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
    f32 speechRoll;
} M03_M03_Operatourist_SayConfusedSpeech_Frame;
typedef char check_m03_m03_operatourist_sayconfusedspeech_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_SayConfusedSpeech_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M03_M03_Operatourist_SayIdleSpeech_Frame;
typedef char check_m03_m03_operatourist_sayidlespeech_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_SayIdleSpeech_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Operatourist_WaitForHitmanNearState_run_Frame;
typedef char check_m03_m03_operatourist_waitforhitmannearstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_WaitForHitmanNearState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 sharedSpotResult;
    s32 ownSpotResult;
} M03_M03_Operatourist_FleeFromHitmanState_run_Frame;
typedef char check_m03_m03_operatourist_fleefromhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_FleeFromHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Operatourist_WalkToWaypointState_run_Frame;
typedef char check_m03_m03_operatourist_walktowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_WalkToWaypointState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 idleAnimHandle;
    f32 distToHitman;
    u8 unknown20[12];
    v3 unknown2C;
    REF hitmanCopy;
    v3 destPos;
} M03_M03_Operatourist_FollowHitmanState_run_Frame;
typedef char check_m03_m03_operatourist_followhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_FollowHitmanState_run_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Operatourist_WalkToNextTourStopState_run_Frame;
typedef char check_m03_m03_operatourist_walktonexttourstopstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_WalkToNextTourStopState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 walkResult;
} M03_M03_Operatourist_WalkToRandomTourPointState_run_Frame;
typedef char check_m03_m03_operatourist_walktorandomtourpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_WalkToRandomTourPointState_run_Frame) == 0x1c) ? 1 : -1];

extern f32 M03_M03_Operatourist_savedStatic0;
extern u8 M03_M03_Operatourist_savedStatic1;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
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
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u32 M03_M03_Operatourist_savedFarthestPointFromHitman;

const FUNCTIONCONTROLLER M03_M03_Operatourist_CheckCooldownOver_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitForHitmanNearState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitForHitmanNearState_F150_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitForHitmanNearState_run_fc;
const STATECONTROLLER M03_M03_Operatourist_WaitForHitmanNearState;
const FUNCTIONCONTROLLER M03_M03_Operatourist_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_CheckWearingWatchedSuit_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_ChangeStateWhenHitmanNear_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_HandleDeath_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_SayConfusedSpeech_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_SayIdleSpeech_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_RecordSpeechTime_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_root_run_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_MaybePlayActorSpeech_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_FleeFromHitmanState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_FindFarthestPointFromHitman_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_FleeFromHitmanState_F150_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_FleeFromHitmanState_run_fc;
const STATECONTROLLER M03_M03_Operatourist_FleeFromHitmanState;
const STATECONTROLLER M03_M03_Operatourist_root;
const FUNCTIONCONTROLLER M03_M03_Operatourist_NotifyTourGuide_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_PlayTouristIdleAnimation_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_FollowHitmanState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_FollowHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitForHitmanNearState_F67_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_FollowHitmanState_run_fc;
const STATECONTROLLER M03_M03_Operatourist_FollowHitmanState;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitAtTourStopState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitAtTourStopState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitAtTourStopState_run_fc;
const STATECONTROLLER M03_M03_Operatourist_WaitAtTourStopState;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToWaypointState_run_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToNextTourStopState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToNextTourStopState_run_fc;
const STATECONTROLLER M03_M03_Operatourist_WalkToNextTourStopState;
const STATECONTROLLER M03_M03_Operatourist_WalkToWaypointState;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToRandomTourPointState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToRandomTourPointState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToRandomTourPointState_run_fc;
const STATECONTROLLER M03_M03_Operatourist_WalkToRandomTourPointState;
f32 M03_M03_Operatourist_CheckCooldownOver(ScriptState *pSS);
f32 M03_M03_Operatourist_WaitForHitmanNearState_enter(ScriptState *pSS);
f32 M03_M03_Operatourist_WaitForHitmanNearState_F150(ScriptState *pSS);
f32 M03_M03_Operatourist_WaitForHitmanNearState_run(ScriptState *pSS);
f32 M03_M03_Operatourist_root_enter(ScriptState *pSS);
f32 M03_M03_Operatourist_CheckWearingWatchedSuit(ScriptState *pSS);
void M03_M03_Operatourist_Imports(ScriptState *pSS);
f32 M03_M03_Operatourist_ChangeStateWhenHitmanNear(ScriptState *pSS);
f32 M03_M03_Operatourist_HandleDeath(ScriptState *pSS);
f32 M03_M03_Operatourist_SayConfusedSpeech(ScriptState *pSS);
f32 M03_M03_Operatourist_SayIdleSpeech(ScriptState *pSS);
f32 M03_M03_Operatourist_OnFleeStarted(ScriptState *pSS);
f32 M03_M03_Operatourist_RecordSpeechTime(ScriptState *pSS);
f32 M03_M03_Operatourist_root_run(ScriptState *pSS);
f32 M03_M03_Operatourist_MaybePlayActorSpeech(ScriptState *pSS);
f32 M03_M03_Operatourist_FleeFromHitmanState_enter(ScriptState *pSS);
f32 M03_M03_Operatourist_FindFarthestPointFromHitman(ScriptState *pSS);
f32 M03_M03_Operatourist_FleeFromHitmanState_F150(ScriptState *pSS);
f32 M03_M03_Operatourist_FleeFromHitmanState_run(ScriptState *pSS);
void M03_M03_Operatourist_StaticImports(ScriptState *pSS);
void M03_M03_Operatourist_Initialize(void);
f32 M03_M03_Operatourist_NotifyTourGuide(ScriptState *pSS);
f32 M03_M03_Operatourist_PlayTouristIdleAnimation(ScriptState *pSS);
f32 M03_M03_Operatourist_WalkToWaypointState_enter(ScriptState *pSS);
f32 M03_M03_Operatourist_FollowHitmanState_enter(ScriptState *pSS);
f32 M03_M03_Operatourist_FollowHitmanState_destroy(ScriptState *pSS);
void M03_M03_Operatourist_FollowHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operatourist_WaitForHitmanNearState_F67(ScriptState *pSS);
void M03_M03_Operatourist_FollowHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operatourist_FollowHitmanState_run(ScriptState *pSS);
void M03_M03_Operatourist_WaitAtTourStopState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operatourist_WaitAtTourStopState_on_m03_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operatourist_WaitAtTourStopState_on_m03_touristsreturntolobby(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operatourist_WaitAtTourStopState_on_m03_waithere(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operatourist_WaitAtTourStopState_enter(ScriptState *pSS);
f32 M03_M03_Operatourist_WaitAtTourStopState_destroy(ScriptState *pSS);
f32 M03_M03_Operatourist_WaitAtTourStopState_run(ScriptState *pSS);
void M03_M03_Operatourist_WaitAtTourStopState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operatourist_WalkToWaypointState_run(ScriptState *pSS);
f32 M03_M03_Operatourist_WalkToNextTourStopState_enter(ScriptState *pSS);
f32 M03_M03_Operatourist_WalkToNextTourStopState_run(ScriptState *pSS);
f32 M03_M03_Operatourist_WalkToRandomTourPointState_enter(ScriptState *pSS);
f32 M03_M03_Operatourist_WalkToRandomTourPointState_destroy(ScriptState *pSS);
f32 M03_M03_Operatourist_WalkToRandomTourPointState_run(ScriptState *pSS);
void M03_M03_Operatourist_UnpackResources(ScriptState *pSS);
void M03_M03_Operatourist_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Operatourist_functions[] = {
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
    &M03_M03_Operatourist_HandleDeath_fc,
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
    &M03_M03_Operatourist_OnFleeStarted_fc,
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
    &M03_M03_Operatourist_RecordSpeechTime_fc,
    &M03_M03_Operatourist_CheckWearingWatchedSuit_fc,
    &M03_M03_Operatourist_SayConfusedSpeech_fc,
    &M03_M03_Operatourist_NotifyTourGuide_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const FUNCTIONCONTROLLER *const M03_M03_Operatourist_WaitForHitmanNearState_functions[] = {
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
    &M03_M03_Operatourist_WaitForHitmanNearState_F67_fc,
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
    &M03_M03_Operatourist_WaitForHitmanNearState_F150_fc,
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
    &M03_M03_Operatourist_RecordSpeechTime_fc,
    &M03_M03_Operatourist_CheckWearingWatchedSuit_fc,
    &M03_M03_Operatourist_SayConfusedSpeech_fc,
    &M03_M03_Operatourist_NotifyTourGuide_fc,
};
static const FUNCTIONCONTROLLER *const M03_M03_Operatourist_FleeFromHitmanState_functions[] = {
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
    &M03_M03_Operatourist_WaitForHitmanNearState_F67_fc,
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
    &M03_M03_Operatourist_FleeFromHitmanState_F150_fc,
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
    &M03_M03_Operatourist_RecordSpeechTime_fc,
    &M03_M03_Operatourist_CheckWearingWatchedSuit_fc,
    &M03_M03_Operatourist_SayConfusedSpeech_fc,
    &M03_M03_Operatourist_NotifyTourGuide_fc,
};
static const FUNCTIONCONTROLLER *const M03_M03_Operatourist_FollowHitmanState_functions[] = {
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
    &M03_M03_Operatourist_WaitForHitmanNearState_F67_fc,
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
    &M03_M03_Operatourist_OnFleeStarted_fc,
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
    &M03_M03_Operatourist_RecordSpeechTime_fc,
    &M03_M03_Operatourist_CheckWearingWatchedSuit_fc,
    &M03_M03_Operatourist_SayConfusedSpeech_fc,
    &M03_M03_Operatourist_NotifyTourGuide_fc,
};
static const STATECONTROLLER *const M03_M03_Operatourist_virtual_states[] = {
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
    &M03_M03_Operatourist_FleeFromHitmanState,
};
const FUNCTIONCONTROLLER M03_M03_Operatourist_CheckCooldownOver_fc = { M03_M03_Operatourist_CheckCooldownOver, sizeof(M03_M03_Operatourist_CheckCooldownOver_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitForHitmanNearState_enter_fc = { M03_M03_Operatourist_WaitForHitmanNearState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitForHitmanNearState_F150_fc = { M03_M03_Operatourist_WaitForHitmanNearState_F150, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitForHitmanNearState_run_fc = { M03_M03_Operatourist_WaitForHitmanNearState_run, sizeof(M03_M03_Operatourist_WaitForHitmanNearState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_WaitForHitmanNearState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_root_enter_fc = { M03_M03_Operatourist_root_enter, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    s8 wearingSuit;
    u8 unknown15[3];
    uptr currentSuit;
} M03_M03_Operatourist_CheckWearingWatchedSuit_Frame;
typedef char check_m03_m03_operatourist_checkwearingwatchedsuit_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_CheckWearingWatchedSuit_Frame) == 0x1c) ? 1 : -1];
static unsigned short M03_M03_Operatourist_CheckWearingWatchedSuit_fc_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M03_M03_Operatourist_CheckWearingWatchedSuit_Frame, currentSuit), SC_MEMBER_END(M03_M03_Operatourist_CheckWearingWatchedSuit_Frame, currentSuit), FIXUP_END };
const FUNCTIONCONTROLLER M03_M03_Operatourist_CheckWearingWatchedSuit_fc = { M03_M03_Operatourist_CheckWearingWatchedSuit, sizeof(M03_M03_Operatourist_CheckWearingWatchedSuit_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_CheckWearingWatchedSuit_Frame, currentSuit), M03_M03_Operatourist_CheckWearingWatchedSuit_fc_strings };
const FUNCTIONCONTROLLER M03_M03_Operatourist_ChangeStateWhenHitmanNear_fc = { M03_M03_Operatourist_ChangeStateWhenHitmanNear, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_HandleDeath_fc = { M03_M03_Operatourist_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_SayConfusedSpeech_fc = { M03_M03_Operatourist_SayConfusedSpeech, sizeof(M03_M03_Operatourist_SayConfusedSpeech_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_SayConfusedSpeech_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_SayIdleSpeech_fc = { M03_M03_Operatourist_SayIdleSpeech, sizeof(M03_M03_Operatourist_SayIdleSpeech_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_SayIdleSpeech_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_OnFleeStarted_fc = { M03_M03_Operatourist_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_RecordSpeechTime_fc = { M03_M03_Operatourist_RecordSpeechTime, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_root_run_fc = { M03_M03_Operatourist_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_MaybePlayActorSpeech_fc = { M03_M03_Operatourist_MaybePlayActorSpeech, sizeof(M03_M03_Operatourist_MaybePlayActorSpeech_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_MaybePlayActorSpeech_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_FleeFromHitmanState_enter_fc = { M03_M03_Operatourist_FleeFromHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_FindFarthestPointFromHitman_fc = { M03_M03_Operatourist_FindFarthestPointFromHitman, sizeof(M03_M03_Operatourist_FindFarthestPointFromHitman_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_FindFarthestPointFromHitman_Frame, nr2), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_FleeFromHitmanState_F150_fc = { M03_M03_Operatourist_FleeFromHitmanState_F150, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_FleeFromHitmanState_run_fc = { M03_M03_Operatourist_FleeFromHitmanState_run, sizeof(M03_M03_Operatourist_FleeFromHitmanState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_FleeFromHitmanState_run_Frame, sharedSpotResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_NotifyTourGuide_fc = { M03_M03_Operatourist_NotifyTourGuide, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_PlayTouristIdleAnimation_fc = { M03_M03_Operatourist_PlayTouristIdleAnimation, sizeof(M03_M03_Operatourist_PlayTouristIdleAnimation_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_PlayTouristIdleAnimation_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToWaypointState_enter_fc = { M03_M03_Operatourist_WalkToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_FollowHitmanState_enter_fc = { M03_M03_Operatourist_FollowHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_FollowHitmanState_destroy_fc = { M03_M03_Operatourist_FollowHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitForHitmanNearState_F67_fc = { M03_M03_Operatourist_WaitForHitmanNearState_F67, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_FollowHitmanState_run_fc = { M03_M03_Operatourist_FollowHitmanState_run, sizeof(M03_M03_Operatourist_FollowHitmanState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_FollowHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitAtTourStopState_enter_fc = { M03_M03_Operatourist_WaitAtTourStopState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitAtTourStopState_destroy_fc = { M03_M03_Operatourist_WaitAtTourStopState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WaitAtTourStopState_run_fc = { M03_M03_Operatourist_WaitAtTourStopState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToWaypointState_run_fc = { M03_M03_Operatourist_WalkToWaypointState_run, sizeof(M03_M03_Operatourist_WalkToWaypointState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_WalkToWaypointState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToNextTourStopState_enter_fc = { M03_M03_Operatourist_WalkToNextTourStopState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToNextTourStopState_run_fc = { M03_M03_Operatourist_WalkToNextTourStopState_run, sizeof(M03_M03_Operatourist_WalkToNextTourStopState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_WalkToNextTourStopState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToRandomTourPointState_enter_fc = { M03_M03_Operatourist_WalkToRandomTourPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToRandomTourPointState_destroy_fc = { M03_M03_Operatourist_WalkToRandomTourPointState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourist_WalkToRandomTourPointState_run_fc = { M03_M03_Operatourist_WalkToRandomTourPointState_run, sizeof(M03_M03_Operatourist_WalkToRandomTourPointState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourist_WalkToRandomTourPointState_run_Frame, turnResult), 0 };
const STATECONTROLLER M03_M03_Operatourist_root = { &M03_M03_Operatourist_root_run_fc, &M03_M03_Operatourist_root_enter_fc, 0, 0, M03_M03_Operatourist_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Operatourist_WaitForHitmanNearState = { &M03_M03_Operatourist_WaitForHitmanNearState_run_fc, &M03_M03_Operatourist_WaitForHitmanNearState_enter_fc, 0, 0, M03_M03_Operatourist_WaitForHitmanNearState_functions, 2, 5, &M03_M03_Operatourist_root, 0 };
const STATECONTROLLER M03_M03_Operatourist_FleeFromHitmanState = { &M03_M03_Operatourist_FleeFromHitmanState_run_fc, &M03_M03_Operatourist_FleeFromHitmanState_enter_fc, 0, 0, M03_M03_Operatourist_FleeFromHitmanState_functions, 2, 5, &M03_M03_Operatourist_root, 0 };
const STATECONTROLLER M03_M03_Operatourist_FollowHitmanState = { &M03_M03_Operatourist_FollowHitmanState_run_fc, &M03_M03_Operatourist_FollowHitmanState_enter_fc, &M03_M03_Operatourist_FollowHitmanState_destroy_fc, M03_M03_Operatourist_FollowHitmanState_messages, M03_M03_Operatourist_FollowHitmanState_functions, 3, 5, &M03_M03_Operatourist_WalkToWaypointState, 0 };
const STATECONTROLLER M03_M03_Operatourist_WaitAtTourStopState = { &M03_M03_Operatourist_WaitAtTourStopState_run_fc, &M03_M03_Operatourist_WaitAtTourStopState_enter_fc, &M03_M03_Operatourist_WaitAtTourStopState_destroy_fc, M03_M03_Operatourist_WaitAtTourStopState_messages, M03_M03_Operatourist_functions, 3, 5, &M03_M03_Operatourist_WalkToWaypointState, 0 };
const STATECONTROLLER M03_M03_Operatourist_WalkToNextTourStopState = { &M03_M03_Operatourist_WalkToNextTourStopState_run_fc, &M03_M03_Operatourist_WalkToNextTourStopState_enter_fc, 0, M03_M03_Operatourist_WaitAtTourStopState_messages, M03_M03_Operatourist_FollowHitmanState_functions, 3, 5, &M03_M03_Operatourist_WalkToWaypointState, 0 };
const STATECONTROLLER M03_M03_Operatourist_WalkToWaypointState = { &M03_M03_Operatourist_WalkToWaypointState_run_fc, &M03_M03_Operatourist_WalkToWaypointState_enter_fc, 0, M03_M03_Operatourist_WaitAtTourStopState_messages, M03_M03_Operatourist_functions, 2, 5, &M03_M03_Operatourist_root, 0 };
const STATECONTROLLER M03_M03_Operatourist_WalkToRandomTourPointState = { &M03_M03_Operatourist_WalkToRandomTourPointState_run_fc, &M03_M03_Operatourist_WalkToRandomTourPointState_enter_fc, &M03_M03_Operatourist_WalkToRandomTourPointState_destroy_fc, M03_M03_Operatourist_WaitAtTourStopState_messages, M03_M03_Operatourist_functions, 3, 5, &M03_M03_Operatourist_WalkToWaypointState, 0 };
static const SCRIPTIMPORT M03_M03_Operatourist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u32 M03_M03_Operatourist_savedFarthestPointFromHitman;
static const SAVEGAMESTATICS M03_M03_Operatourist_statics[] = { { SGST_RAW, sizeof(M03_M03_Operatourist_savedStatic0), &M03_M03_Operatourist_savedStatic0 }, { SGST_RAW, sizeof(M03_M03_Operatourist_savedStatic1), &M03_M03_Operatourist_savedStatic1 }, { SGST_RAW, sizeof(M03_M03_Operatourist_savedFarthestPointFromHitman), &M03_M03_Operatourist_savedFarthestPointFromHitman }, { SGST_END, 0, 0 } };
const f32 M03_M03_Operatourist_constPhotoCooldownDuration = 5.0f;
typedef struct {
    f32 stateEndTime;
    u8 unknown4[56];
} M03_M03_Operatourist_WaitAtTourStopState_Variables;
typedef char check_m03_m03_operatourist_waitattourstopstate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourist_WaitAtTourStopState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M03_M03_Operatourist_WaitAtTourStopState_Variables waitAtTourStopState;
    Alllevels_Civilian_StateVariables inherited;
} M03_M03_Operatourist_StateVariables;

const SCRIPTCREATOR __ob_script_M03_M03_Operatourist = {
    "M03_M03_Operatourist",
    sizeof(M03_M03_Operatourist_Variables),
    sizeof(M03_M03_Operatourist_StateVariables),
    &M03_M03_Operatourist_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Operatourist_virtual_states,
    0,
    M03_M03_Operatourist_Initialize,
    M03_M03_Operatourist_statics,
    M03_M03_Operatourist_Imports,
    M03_M03_Operatourist_StaticImports,
    M03_M03_Operatourist_UnpackResources,
    M03_M03_Operatourist_UnpackStaticResources,
    M03_M03_Operatourist_properties
};



f32 M03_M03_Operatourist_CheckCooldownOver(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 cooldownOver;
    } CooldownFrame;
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((CooldownFrame *)pFrame)->cooldownOver = M03_M03_Operatourist_savedStatic0 + 5.0f < ScriptImports.Engine__Gettime();
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_WaitForHitmanNearState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operatourist_WalkToWaypointState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_WaitForHitmanNearState_F150(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
} M03_M03_Operatourist_WaitForHitmanNearState_run_Children;

f32 M03_M03_Operatourist_WaitForHitmanNearState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_WaitForHitmanNearState_run_Frame *frame;
    const volatile M03_M03_Operatourist_WaitForHitmanNearState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M03_M03_Operatourist_WaitForHitmanNearState_run_Children);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operatourist_WaitForHitmanNearState_run_Frame *)pFrame;
    vframe = (const volatile M03_M03_Operatourist_WaitForHitmanNearState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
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
        frame->counter = 0;
    case 2:
    case 6:
loop_check:
        if ((s8)vframe->counter < 4) {
            __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourist_ChangeStateWhenHitmanNear_fc);
            return SC_CONTINUE;
        }
    case 7:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 8, virtualFunction);
        return SC_CONTINUE;
    case 3:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
        frame->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto loop_check;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 8:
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

typedef union {
    LocalVarEntry header;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M03_M03_Operatourist_root_enter_Children;

f32 M03_M03_Operatourist_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    s8 *animName;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operatourist_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourist_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        animName = "/_Special/LookAtThings";
        pScriptVariables->maleIdleClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, animName);
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, animName);
        ((s16 *)&pScriptVariables->operaTouristFlags)[1] = 0;
        pScriptVariables->femaleIdleClip = anim;
        pScriptVariables->waitStartTime = 0.0f;
        pScriptVariables->waiting = 0;
        pScriptVariables->followingHitman = 0;
        pScriptVariables->armedResponse = 0;
        pScriptVariables->civilianPerception = 1;
        pScriptVariables->idleState = &M03_M03_Operatourist_WalkToWaypointState;
        pScriptVariables->lookAtEnabled = 0;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_CheckWearingWatchedSuit(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operatourist_CheckWearingWatchedSuit_Frame *frame = (M03_M03_Operatourist_CheckWearingWatchedSuit_Frame *)pFrame;
    const M03_M03_Operatourist_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->currentSuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        if (variables->watchedSuit == frame->currentSuit) {
            frame->wearingSuit = 1;
        } else {
            frame->wearingSuit = 0;
        }
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Operatourist_Imports(ScriptState *pSS) {
    M03_M03_Operatourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->tourGuide, sizeof(pScriptVariables->tourGuide));
    SF.Input(&pScriptVariables->state6NextState, sizeof(pScriptVariables->state6NextState));
    SF.Input(&pScriptVariables->pointList, sizeof(pScriptVariables->pointList));
    SF.Input(&pScriptVariables->watchedSuit, sizeof(pScriptVariables->watchedSuit));
    SF.Input(&pScriptVariables->tourPointList, sizeof(pScriptVariables->tourPointList));
}

f32 M03_M03_Operatourist_ChangeStateWhenHitmanNear(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 1000.0f) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourist_FleeFromHitmanState;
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

f32 M03_M03_Operatourist_HandleDeath(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourist_NotifyTourGuide_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_SayConfusedSpeech(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 canSpeak;
        u8 pad15[3];
        volatile f32 speechRoll;
    } ConfusedSpeechFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
    } CheckSpeakArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Operatourist_Variables *vars = pSS->m_pScriptVariables;
    ConfusedSpeechFrame *frame = (ConfusedSpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(CheckSpeakArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(CheckSpeakArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourist_CheckCooldownOver_fc);
        return SC_CONTINUE;
    case 2:
        frame->canSpeak.b0 = ((const CheckSpeakArguments *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && frame->canSpeak.b0) {
            if (0.5f < ScriptImports.Engine__Random()) {
                __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourist_RecordSpeechTime_fc);
                return SC_CONTINUE;
            }
        }
        break;
    case 3:
        if (vars->gender == 0) {
            frame->speechRoll = ScriptImports.Engine__Random() * 2.0f;
            if (frame->speechRoll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/TouristsConfusedByHMAsTourGuide/M03_TCBHMATG_01CTM");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/TouristsConfusedByHMAsTourGuide/M03_TCBHMATG_02CTM");
            }
        } else {
            frame->speechRoll = ScriptImports.Engine__Random() * 3.0f;
            if (frame->speechRoll < 2.0f) {
                if (frame->speechRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/TouristsConfusedByHMAsTourGuide/M03_TCBHMATG_03CTF");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/TouristsConfusedByHMAsTourGuide/M03_TCBHMATG_04CTF");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/TouristsConfusedByHMAsTourGuide/M03_TCBHMATG_05CTF");
            }
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_SayIdleSpeech(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 canSpeak;
    } IdleSpeechFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
    } CheckSpeakArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Operatourist_Variables *vars = pSS->m_pScriptVariables;
    IdleSpeechFrame *frame = (IdleSpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(CheckSpeakArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(CheckSpeakArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourist_CheckCooldownOver_fc);
        return SC_CONTINUE;
    case 2:
        frame->canSpeak.b0 = ((const CheckSpeakArguments *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && frame->canSpeak.b0) {
            s32 gender = vars->gender;
            if (gender == 0 && (s8)M03_M03_Operatourist_savedStatic1 > 0 && (s8)M03_M03_Operatourist_savedStatic1 < 4) {
                switch ((s8)M03_M03_Operatourist_savedStatic1) {
                case 1:
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/TouristMaleRandomIdles/M03_TMRI_01CTM");
                    break;
                case 2:
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/TouristMaleRandomIdles/M03_TMRI_04CTM");
                    break;
                case 3:
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M03/Oneliners/TouristMaleRandomIdles/M03_TMRI_07CTM");
                    break;
                }
                __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourist_RecordSpeechTime_fc);
                return SC_CONTINUE;
            } else if (gender == 1 && (s8)M03_M03_Operatourist_savedStatic1 == 4) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/TouristFemaleRandomIdles/M03_TFRI_04CTF");
                __ob_rt_call(pSS, pFrame, 4, &M03_M03_Operatourist_RecordSpeechTime_fc);
                return SC_CONTINUE;
            }
        }
        break;
    case 3:
        M03_M03_Operatourist_savedStatic1 += 1;
        break;
    case 4:
        M03_M03_Operatourist_savedStatic1 += 1;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourist_FleeFromHitmanState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_RecordSpeechTime(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        M03_M03_Operatourist_savedStatic0 = ScriptImports.Engine__Gettime();
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourist_root_enter_fc);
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

typedef union {
    M03_M03_Operatourist_CheckCooldownOver_Frame M03_M03_Operatourist_CheckCooldownOver;
    LocalVarEntry header;
} M03_M03_Operatourist_MaybePlayActorSpeech_Children;

f32 M03_M03_Operatourist_MaybePlayActorSpeech(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_MaybePlayActorSpeech_Frame *frame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operatourist_MaybePlayActorSpeech_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operatourist_MaybePlayActorSpeech_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourist_MaybePlayActorSpeech_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourist_CheckCooldownOver_fc);
        return SC_CONTINUE;
    case 2:
        frame->speechFlags = (frame->speechFlags & ~1) | (*(volatile u8 *)&((M03_M03_Operatourist_CheckCooldownOver_Frame *)pFrame->m_pNextVariables)->cooldownFlags & 1);
        if ((*(volatile u8 *)&frame->speechFlags & 1) && ScriptImports.Engine__Random() > 0.7f) {
            __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourist_RecordSpeechTime_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_IDLE, eAudioEvent_NONE);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_FleeFromHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operatourist_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(variables->tourGuide, MSG_m03_touristsrunorflee, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        variables->idleState = &M03_M03_Operatourist_WalkToWaypointState;
        if (variables->perception.level < eInterestlevel_Suspicious) {
            variables->perception.level = eInterestlevel_Suspicious;
        }
        variables->waiting = 0;
        variables->followingHitman = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_FindFarthestPointFromHitman(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Operatourist_FindFarthestPointFromHitman_Frame *vframe;
    s8 nr22;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operatourist_FindFarthestPointFromHitman_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->nr = 0;
        vframe->distancebetweenobjects2 = 0.0f;
        vframe->nr2 = 0;
        for (;;) {
        case 2:
        case 4:
            nr22 = (s8)vframe->nr2;
            if (nr22 >= ScriptImports.Zlist__Getcount(pScriptVariables->pointList)) {
                break;
            }
            vframe->distancebetweenobjects = ScriptImports.Scene__Getdistancebetweenobjects(ScriptImports.Zlist__Getref(pScriptVariables->pointList, (s32)(s8)vframe->nr2), Alllevels_Perceptionconverter_savedHitman);
            if (vframe->distancebetweenobjects > vframe->distancebetweenobjects2) {
                vframe->distancebetweenobjects2 = vframe->distancebetweenobjects;
                vframe->nr = vframe->nr2;
            }
        case 3:
            vframe->nr2 = vframe->nr2 + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        M03_M03_Operatourist_savedFarthestPointFromHitman = ScriptImports.Zlist__Getref(pScriptVariables->pointList, (s32)(s8)vframe->nr);
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_FleeFromHitmanState_F150(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    M03_M03_Operatourist_FindFarthestPointFromHitman_Frame M03_M03_Operatourist_FindFarthestPointFromHitman;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourist_FleeFromHitmanState_run_Children;

f32 M03_M03_Operatourist_FleeFromHitmanState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 sharedSpotResult;
        s32 ownSpotResult;
    } TouristFrame;
    typedef char check_tourist_frame[(sizeof(void *) != 4 || sizeof(TouristFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_arguments[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M03_M03_Operatourist_FleeFromHitmanState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    M03_M03_Operatourist_Variables *variables;
    volatile TouristFrame *tourist;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    tourist = (volatile TouristFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourist_FindFarthestPointFromHitman_fc);
        return SC_CONTINUE;
    case 2:
        if (*(REF *)&M03_M03_Operatourist_savedFarthestPointFromHitman != 0) {
            volatile InteractionArguments *walk = (volatile InteractionArguments *)pFrame->m_pNextVariables;
            walk->target = *(REF *)&M03_M03_Operatourist_savedFarthestPointFromHitman;
            walk->callback = NULL;
            walk->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        } else {
            volatile InteractionArguments *walk = (volatile InteractionArguments *)pFrame->m_pNextVariables;
            walk->target = ((uptr)variables->state6NextState);
            walk->callback = NULL;
            walk->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3:
        tourist->sharedSpotResult = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
changeState:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourist_WaitForHitmanNearState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        tourist->ownSpotResult = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        goto changeState;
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

void M03_M03_Operatourist_StaticImports(ScriptState *pSS) {
}

void M03_M03_Operatourist_Initialize(void) {
    M03_M03_Operatourist_savedStatic0 = 0.0f;
    M03_M03_Operatourist_savedStatic1 = 0;
    M03_M03_Operatourist_savedFarthestPointFromHitman = 0;
}

f32 M03_M03_Operatourist_NotifyTourGuide(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->tourGuide, MSG_m03_touristsdied, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_PlayTouristIdleAnimation(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforeGender[SC_MEMBER_OFFSET(M03_M03_Operatourist_Variables, gender)];
        s32 touristGender;
        ScriptFlagWord touristFlags;
        u8 beforeClips[SC_MEMBER_OFFSET(M03_M03_Operatourist_Variables, femaleIdleClip) - SC_MEMBER_OFFSET(M03_M03_Operatourist_Variables, waitStartTime)];
        anim femaleIdleClip;
        anim maleIdleClip;
    } OperaTouristVariables;
    typedef struct {
        u8 beforeTourStop[SC_MEMBER_OFFSET(M03_M03_Operatourist_Variables, operaTouristFlags) + 2];
        s16 tourStop;
    } OperaTouristStopView;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 results;
        u8 pad15[3];
        volatile f32 idleRoll;
        volatile REF selfCopy;
        v3 facingDir;
        v3 actorPos;
    } IdleAnimFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        sptr mode;
        anim clip;
    } PlayStandAnimationByTensionArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 turnSpeed;
        v3 direction;
        u8 pad28[4];
    } TurnDirArguments;
    typedef char check_tourist_anim_layout[(sizeof(void *) != 4 || (sizeof(OperaTouristVariables) == 0x2a8 && sizeof(IdleAnimFrame) == 0x38 && sizeof(TurnDirArguments) == 0x2c)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const OperaTouristVariables *vars = (const OperaTouristVariables *)pSS->m_pScriptVariables;
    const OperaTouristStopView *stopVars = (const OperaTouristStopView *)pSS->m_pScriptVariables;
    IdleAnimFrame *frame = (IdleAnimFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(TurnDirArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(TurnDirArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->idleRoll = ScriptImports.Engine__Random();
        if (0.8f < frame->idleRoll && !vars->touristFlags.bits.b1) {
            if (vars->touristGender == 0) {
                volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
                animArgs->clip = vars->maleIdleClip;
                animArgs->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            } else if (stopVars->tourStop == 0 || stopVars->tourStop == 2) {
                volatile TurnDirArguments *turn;
                frame->selfCopy = pSS->m_rThis;
                ScriptImports.Zgeom__Getposdir(frame->selfCopy, &frame->actorPos, &frame->facingDir);
                ScriptImports.Math__Vneg(&frame->facingDir);
                turn = (volatile TurnDirArguments *)pFrame->m_pNextVariables;
                turn->direction = *(const volatile v3 *)&frame->facingDir;
                turn->options.quickTurn = 0;
                ((volatile TurnDirArguments *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceDirection_fc);
                return SC_CONTINUE;
            }
        } else {
            ((PlayStandAnimationByTensionArgs *)pFrame->m_pNextVariables)->mode = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
        break;
    case 3: {
        volatile PlayAnimArguments *animArgs;
        frame->results.b0 = ((const TurnDirArguments *)pFrame->m_pNextVariables)->result.b0;
        animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vars->femaleIdleClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 4: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 5: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_WalkToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M03_M03_Operatourist_WalkToWaypointState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_FollowHitmanState_enter(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    M03_M03_Operatourist_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operatourist_WalkToNextTourStopState;
        pScriptVariables->upperBodyLocked = 1;
        messageData = 1;
        SF.SendScriptCommand(pScriptVariables->tourGuide, MSG_m03_touristsfollowinghitman, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

f32 M03_M03_Operatourist_FollowHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_Variables *variables;
    s8 following;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        following = 0;
        SF.SendScriptCommand(variables->tourGuide, MSG_m03_touristsfollowinghitman, &following, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        variables->upperBodyLocked = 0;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Operatourist_FollowHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    if ((u32)payload->level >= eInterestlevel_Strange) {
        M03_M03_Operatourist_WaitAtTourStopState_messages(pSS, msg, pData);
    }
}

f32 M03_M03_Operatourist_WaitForHitmanNearState_F67(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M03_M03_Operatourist_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        messageData = 0;
        SF.SendScriptCommand(pScriptVariables->tourGuide, MSG_m03_touristsfollowinghitman, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourist_NotifyTourGuide_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M03_M03_Operatourist_HandleDeath_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

void M03_M03_Operatourist_FollowHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Operatourist_FollowHitmanState_on_perception(pSS, msg, pData);
        return;
    }
    M03_M03_Operatourist_WaitAtTourStopState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    LocalVarEntry header;
    M03_M03_Operatourist_SayConfusedSpeech_Frame M03_M03_Operatourist_SayConfusedSpeech;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourist_FollowHitmanState_run_Children;

f32 M03_M03_Operatourist_FollowHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 farCount;
        u8 pad16[2];
        s32 idleAnimHandle;
        f32 distToHitman;
        v3 hitmanDir;
        v3 hitmanPos;
        REF hitmanCopy;
        v3 destPos;
    } TouristFollowFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF target;
    } FollowHitmanArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        v3 destination;
    } WalkToPosArguments;
    enum { BaseCallFrameSize = sizeof(M03_M03_Operatourist_FollowHitmanState_run_Children),
        SlotWalkPos = 23,
        SlotFollowObj = 26 };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operatourist_Variables *vars = pSS->m_pScriptVariables;
    TouristFollowFrame *frame = (TouristFollowFrame *)pFrame;
    volatile TouristFollowFrame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotWalkPos)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotFollowObj)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vframe->distToHitman = ScriptImports.Scene__Getdistancebetweenobjects(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        vframe->flags.b2 = 0;
        vframe->flags.b3 = 1;
        vframe->idleAnimHandle = 0;
        vframe->farCount = 0;
    case 2:
    case 3:
    case 8:
    case 10:
    case 13:
        if (750.0f <= vframe->distToHitman) {
            goto leave_to_state6;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        if (ScriptImports.Silevelcontrol__Getcurrentzone() >= 2) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourist_WalkToNextTourStopState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
        vframe->distToHitman = ScriptImports.Scene__Getdistancebetweenobjects(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        vframe->hitmanCopy = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposdir(vframe->hitmanCopy, &frame->hitmanPos, &frame->hitmanDir);
        if (vars->lastHitmanPos.x == vframe->hitmanPos.x &&
            vars->lastHitmanPos.z == vframe->hitmanPos.z &&
            220.0f < vframe->distToHitman &&
            !vframe->flags.b2) {
            vframe->destPos = *(const volatile v3 *)&frame->hitmanPos;
            vframe->destPos.x = vframe->destPos.x + (ScriptImports.Engine__Random() * 130.0f + 70.0f);
            vframe->destPos.z = vframe->destPos.z + (ScriptImports.Engine__Random() * 130.0f + 70.0f);
            ScriptImports.Pathfinder__Getclosestwallpos(&frame->destPos, pSS->m_rThis, &frame->destPos);
            vframe->flags.b2 = 1;
        } else if (vars->lastHitmanPos.x != vframe->hitmanPos.x ||
            vars->lastHitmanPos.z != vframe->hitmanPos.z) {
            vars->lastHitmanPos = *(const volatile v3 *)&frame->hitmanPos;
            vframe->destPos = *(const volatile v3 *)&frame->hitmanPos;
            vframe->flags.b2 = 0;
        }
        if (500.0f < vframe->distToHitman) {
            vframe->farCount = vframe->farCount + 1;
            if ((s8)vframe->farCount >= 7) {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourist_WalkToNextTourStopState;
                __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 6:
            ((FollowHitmanArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, SlotFollowObj));
            return SC_CONTINUE;
        } else if (220.0f < vframe->distToHitman) {
            ((WalkToPosArguments *)pFrame->m_pNextVariables)->destination = *(const volatile v3 *)&frame->destPos;
            __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, SlotWalkPos));
            return SC_CONTINUE;
        } else {
            if (vframe->flags.b3) {
                __ob_rt_call(pSS, pFrame, 11, &M03_M03_Operatourist_SayConfusedSpeech_fc);
                return SC_CONTINUE;
            }
stop_and_idle:
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_StopMovement_fc);
            return SC_CONTINUE;
        }
    case 7:
        vframe->flags.b0 = ((const FollowHitmanArguments *)pFrame->m_pNextVariables)->result.b0;
        pFrame->m_lFunctionIndex = 8;
        vframe->flags.b3 = 1;
        return 0.5f;
    case 9:
        vframe->flags.b1 = ((const WalkToPosArguments *)pFrame->m_pNextVariables)->result.b0;
        pFrame->m_lFunctionIndex = 10;
        vframe->flags.b3 = 1;
        return 0.2f;
    case 11:
        vframe->flags.b3 = 0;
        goto stop_and_idle;
    case 12:
        if (!ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, vframe->idleAnimHandle)) {
            frame->idleAnimHandle = ScriptImports.Zlink__Playanimsegment(
                pSS->m_rThis,
                (anim)(*(const u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed),
                ANIMCON_StopMatching | ANIMCON_Loop, 0.0f, -1.0f, 1.0f);
        }
        pFrame->m_lFunctionIndex = 13;
        return 0.2f;
    case 14:
leave_to_state6:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourist_WalkToNextTourStopState;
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

typedef union {
    M03_M03_Operatourist_CheckWearingWatchedSuit_Frame M03_M03_Operatourist_CheckWearingWatchedSuit;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourist_WaitAtTourStopState_on_checkinsideenter_Children;

void M03_M03_Operatourist_WaitAtTourStopState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef union {
        u32 value;
        struct {
            u8 followingHitman : 1;
            u8 waiting : 1;
            u8 : 6;
            u8 unused[3];
        } bits;
    } TourFlags;
    typedef struct {
        u8 beforeTourFlags[SC_MEMBER_OFFSET(M03_M03_Operatourist_Variables, operaTouristFlags)];
        TourFlags tourFlags;
    } TouristVariables;
    typedef char check_tourist_check_in[(sizeof(void *) != 4 || sizeof(TouristVariables) == 0x294) ? 1 : -1];
    enum { FollowingHitman = 1 << 0,
        Waiting = 1 << 1 };
    TouristVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(M03_M03_Operatourist_WaitAtTourStopState_on_checkinsideenter_Children));
    volatile u8 wearingSuit;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if ((variables->tourFlags.value & (FollowingHitman | Waiting)) == Waiting) {
        __ob_rt_call(pSS, frame, 6, &M03_M03_Operatourist_CheckWearingWatchedSuit_fc);
        wearingSuit = ((M03_M03_Operatourist_CheckWearingWatchedSuit_Frame *)frame)->wearingSuit;
        if (wearingSuit) {
            variables->tourFlags.bits.waiting = 0;
            variables->tourFlags.bits.followingHitman = 1;
            ((ScriptStateChangeArguments *)frame)->target = &M03_M03_Operatourist_FollowHitmanState;
            __ob_rt_call_state(pSS, frame, 7, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M03_M03_Operatourist_WaitAtTourStopState_on_m03_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m03_nexttourpoint_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!((*(ScriptFlagWord *)&pScriptVariables->operaTouristFlags).signedWord & 1)) {
        ((u16 *)&pScriptVariables->operaTouristFlags)[1] = payload->tourPoint;
        (*(ScriptFlagWord *)&pScriptVariables->operaTouristFlags).bits.b1 = 0;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operatourist_WalkToRandomTourPointState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operatourist_WaitAtTourStopState_on_m03_touristsreturntolobby(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operatourist_WalkToNextTourStopState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Operatourist_WaitAtTourStopState_on_m03_waithere(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Operatourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (!(pScriptVariables->operaTouristFlags & 1)) {
        pScriptVariables->waitStartTime = ScriptImports.Engine__Gettime();
        pScriptVariables->waiting = 1;
    }
}

f32 M03_M03_Operatourist_WaitAtTourStopState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 deadline;
    M03_M03_Operatourist_Variables *pScriptVariables;
    M03_M03_Operatourist_WaitAtTourStopState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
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
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->idleState = &M03_M03_Operatourist_WaitAtTourStopState;
        deadline = ScriptImports.Engine__Gettime() + 120.0f;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        pStateVariables->stateEndTime = deadline;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourist_WaitAtTourStopState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M03_M03_Operatourist_MaybePlayActorSpeech_Frame M03_M03_Operatourist_MaybePlayActorSpeech;
    M03_M03_Operatourist_PlayTouristIdleAnimation_Frame M03_M03_Operatourist_PlayTouristIdleAnimation;
    M03_M03_Operatourist_SayIdleSpeech_Frame M03_M03_Operatourist_SayIdleSpeech;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourist_WaitAtTourStopState_run_Children;

f32 M03_M03_Operatourist_WaitAtTourStopState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M03_M03_Operatourist_Variables, operaTouristFlags)];
        ScriptFlagWord touristFlags;
    } OperaTouristFlagView;
    typedef struct {
        u8 beforeTourStop[SC_MEMBER_OFFSET(M03_M03_Operatourist_Variables, operaTouristFlags) + 2];
        s16 tourStop;
        f32 waitStartTime;
    } OperaTouristTimingView;
    typedef char check_tourist_s5_layout[(sizeof(void *) != 4 || (sizeof(OperaTouristFlagView) == 0x294 && sizeof(OperaTouristTimingView) == 0x298)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Operatourist_WaitAtTourStopState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    OperaTouristFlagView *flagVars = (OperaTouristFlagView *)pSS->m_pScriptVariables;
    const OperaTouristTimingView *timeVars = (const OperaTouristTimingView *)pSS->m_pScriptVariables;
    const M03_M03_Operatourist_WaitAtTourStopState_Variables *stateVars = pSS->m_pStateVariables;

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
    case 1:
        if (flagVars->touristFlags.bits.b1 &&
            ScriptImports.Engine__Gettime() > timeVars->waitStartTime + 120.0f) {
            flagVars->touristFlags.bits.b1 = 0;
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourist_WalkToNextTourStopState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        if (timeVars->tourStop == 0) {
            __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourist_SayIdleSpeech_fc);
            return SC_CONTINUE;
        } else {
            __ob_rt_call(pSS, pFrame, 4, &M03_M03_Operatourist_MaybePlayActorSpeech_fc);
            return SC_CONTINUE;
        }
    case 4:
        M03_M03_Operatourist_savedStatic1 = 1;
    case 3:
        __ob_rt_call(pSS, pFrame, 5, &M03_M03_Operatourist_PlayTouristIdleAnimation_fc);
        return SC_CONTINUE;
    case 5:
        if (stateVars->stateEndTime < ScriptImports.Engine__Gettime()) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourist_WalkToNextTourStopState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

void M03_M03_Operatourist_WaitAtTourStopState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M03_M03_Operatourist_WaitAtTourStopState_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m03_touristsreturntolobby:
        M03_M03_Operatourist_WaitAtTourStopState_on_m03_touristsreturntolobby(pSS, msg, pData);
        return;
    case MSG_m03_waithere:
        M03_M03_Operatourist_WaitAtTourStopState_on_m03_waithere(pSS, msg, pData);
        return;
    case MSG_m03_nexttourpoint:
        M03_M03_Operatourist_WaitAtTourStopState_on_m03_nexttourpoint(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M03_M03_Operatourist_WalkToWaypointState_run_Children;

f32 M03_M03_Operatourist_WalkToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_WalkToWaypointState_run_Frame *frame;
    LocalVarEntry *next;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    LocalVarEntry *child;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operatourist_WalkToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operatourist_WalkToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourist_WalkToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next2->target = SC_ARGUMENT_WORD(pScriptVariables->state6NextState);
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M03_M03_Operatourist_WalkToNextTourStopState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operatourist_WalkToNextTourStopState;
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->waiting = 0;
        pScriptVariables->followingHitman = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourist_WalkToNextTourStopState_run_Children;

f32 M03_M03_Operatourist_WalkToNextTourStopState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_WalkToNextTourStopState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operatourist_WalkToNextTourStopState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operatourist_WalkToNextTourStopState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourist_WalkToNextTourStopState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state6NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M03_M03_Operatourist_WalkToWaypointState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M03_M03_Operatourist_WalkToRandomTourPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operatourist_Variables *pScriptVariables;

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
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->idleState = &M03_M03_Operatourist_WalkToRandomTourPointState;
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

f32 M03_M03_Operatourist_WalkToRandomTourPointState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M03_M03_Operatourist_MaybePlayActorSpeech_Frame M03_M03_Operatourist_MaybePlayActorSpeech;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourist_WalkToRandomTourPointState_run_Children;

f32 M03_M03_Operatourist_WalkToRandomTourPointState_run(ScriptState *pSS) {
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *pFrame;
    M03_M03_Operatourist_WalkToRandomTourPointState_run_Frame *frame;
    const volatile M03_M03_Operatourist_WalkToRandomTourPointState_run_Frame *vframe;
    Alllevels_Human_TurnToFaceObject_Frame *next2;
    volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next3;
    LocalVarEntry *next4;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next5;
    LocalVarEntry *child;
    f32 roll;
    M03_M03_Operatourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operatourist_WalkToRandomTourPointState_run_Frame *)pFrame;
    vframe = (const volatile M03_M03_Operatourist_WalkToRandomTourPointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operatourist_WalkToRandomTourPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourist_WalkToRandomTourPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourist_MaybePlayActorSpeech_fc);
        return SC_CONTINUE;
    case 2:
        next3 = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next3->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        next3->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        roll = ScriptImports.Engine__Random();
        return roll;
    case 4:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        next->target = ScriptImports.Zlist__Getref(pScriptVariables->tourPointList, (s32)((s16 *)&pScriptVariables->operaTouristFlags)[1]);
        next5 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_POINTER_SLOT(s32) *)&next5->followUp = 0;
        *(volatile u8 *)&next5->user = *(volatile u8 *)&next5->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        next4 = pFrame->m_pNextVariables;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next4)->result;
        ((Alllevels_Human_TurnToFaceObject_TargetWord *)next4)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->tourGuide;
        ((Alllevels_Human_TurnToFaceObject_Frame *)next4)->quickTurnByte = ((Alllevels_Human_TurnToFaceObject_Frame *)next4)->quickTurnByte & 0xFE;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        next2 = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)next2->frameFlags & 1);
        ((ScriptStateChangeArguments *)next2)->target = &M03_M03_Operatourist_WaitAtTourStopState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        roll = 0.0f;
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

void M03_M03_Operatourist_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Operatourist_UnpackStaticResources(ScriptState *pSS) {
}
