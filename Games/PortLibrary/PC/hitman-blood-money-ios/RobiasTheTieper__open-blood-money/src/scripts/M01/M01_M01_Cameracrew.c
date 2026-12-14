#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M01_M01_CAMERACREW_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 crewFlags; \
        struct { \
            u8 starFilmingStarted : 1; \
            u8 flag290_1 : 1; \
            u8 flag290_2 : 1; \
            u8 flag290_3 : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 maxHitPoints; \
    s32 waitUntilTime; \
    s32 actionMode; \
    s32 currentPriority; \
    s32 filmingPriority; \
    s32 calmDownTime; \
    REF cameraDropSource; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    moveTarget; \
    REF patrolPoint; \
    REF filmTargetA; \
    REF restPoint; \
    REF focusTarget; \
    anim backAnim; \
    anim forwardAnim; \
    anim filmingClip; \
    anim leftAnim; \
    anim rightAnim; \
    anim liftCameraAnim; \
    anim headLookAnim; \
    anim lookWatchAnim; \
    anim lowerCameraAnim; \
    anim sidestepLeftAnim; \
    anim sidestepRightAnim; \
    anim gestureClip; \
    anim uBHoldCameraAnim; \
    u8 unknown2DE[2]; \
    REF cameraDropPoint; \
    v3 lastTargetPos;

typedef struct {
    M01_M01_CAMERACREW_VARIABLES
} M01_M01_Cameracrew_Variables;
typedef char check_m01_m01_cameracrew_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_Variables) == 0x2f0) ? 1 : -1];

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
    s32 metakeyframenr;
} M01_M01_Cameracrew_LiftCamera_Frame;
typedef char check_m01_m01_cameracrew_liftcamera_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_LiftCamera_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad[3];
    s32 metakeyframenr;
} M01_M01_Cameracrew_LowerCamera_Frame;
typedef char check_m01_m01_cameracrew_lowercamera_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_LowerCamera_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} M01_M01_Cameracrew_PlayRandomFilmingAnimation_Frame;
typedef char check_m01_m01_cameracrew_playrandomfilminganimation_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_PlayRandomFilmingAnimation_Frame) == 0x18) ? 1 : -1];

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
} M01_M01_Cameracrew_ReportCaughtOnTape_Frame;
typedef char check_m01_m01_cameracrew_reportcaughtontape_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_ReportCaughtOnTape_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 flags14Pad[3];
    f32 roll;
} M01_M01_Cameracrew_SidestepWhileFilming_Frame;
typedef char check_m01_m01_cameracrew_sidestepwhilefilming_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_SidestepWhileFilming_Frame) == 0x1c) ? 1 : -1];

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
    s32 actionMode;
    s32 priority;
    REF target;
} M01_M01_Cameracrew_TryFocusOnTarget_Frame;
typedef char check_m01_m01_cameracrew_tryfocusontarget_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_TryFocusOnTarget_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad;
    u8 unknown16;
    u8 unknown17;
} M01_M01_Cameracrew_FocusOnTargetState_enter_Frame;
typedef char check_m01_m01_cameracrew_focusontargetstate_enter_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_FocusOnTargetState_enter_Frame) == 0x18) ? 1 : -1];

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
    s32 strafeMoveResult;
    sCover searchCover;
    s32 coverMoveResult;
    s32 followMoveResult;
    s32 posMoveResult;
} M01_M01_Cameracrew_FocusOnTargetState_run_Frame;
typedef char check_m01_m01_cameracrew_focusontargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_FocusOnTargetState_run_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sCover foundCover;
} M01_M01_Cameracrew_FindCoverState_enter_Frame;
typedef char check_m01_m01_cameracrew_findcoverstate_enter_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_FindCoverState_enter_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M01_M01_Cameracrew_FindCoverState_run_Frame;
typedef char check_m01_m01_cameracrew_findcoverstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_FindCoverState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnToFaceObjectResult;
    u8 unknown15[3];
    s32 runToWaypointResult;
} M01_M01_Cameracrew_RunToWaypointState_run_Frame;
typedef char check_m01_m01_cameracrew_runtowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_RunToWaypointState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 patrolMoveResult;
    s32 dropMoveResult;
} M01_M01_Cameracrew_FollowBossState_run_Frame;
typedef char check_m01_m01_cameracrew_followbossstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_FollowBossState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 flag14_3 : 1;
            u8 flag14_4 : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[8];
} M01_M01_Cameracrew_FilmTargetState_run_Frame;
typedef char check_m01_m01_cameracrew_filmtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_FilmTargetState_run_Frame) == 0x20) ? 1 : -1];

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
    f32 roll;
    u8 unknown1C[8];
} M01_M01_Cameracrew_SidestepWhileFilmingState_run_Frame;
typedef char check_m01_m01_cameracrew_sidestepwhilefilmingstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_SidestepWhileFilmingState_run_Frame) == 0x24) ? 1 : -1];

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
    f32 roll;
    u8 unknown1C[4];
} M01_M01_Cameracrew_IdleChooseActivityState_run_Frame;
typedef char check_m01_m01_cameracrew_idlechooseactivitystate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_IdleChooseActivityState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M01_M01_Cameracrew_ReturnToPostState_run_Frame;
typedef char check_m01_m01_cameracrew_returntopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_ReturnToPostState_run_Frame) == 0x18) ? 1 : -1];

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
} M01_M01_Cameracrew_ReactToPerceptionState_run_Frame;
typedef char check_m01_m01_cameracrew_reacttoperceptionstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_ReactToPerceptionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 flag14_1 : 1;
            u16 flag14_2 : 1;
            u16 flag14_3 : 1;
            u16 : 12;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M01_M01_Cameracrew_BlowDisguiseState_run_Frame;
typedef char check_m01_m01_cameracrew_blowdisguisestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_BlowDisguiseState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_FindBestCover_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FindBestCoverFromPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResolveAnimationId_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitUntilDizzyState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_F22_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PerformWaypointAction_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForIdleAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_FollowTargetWithOffset_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_TakePositionInCover_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifySoundPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HideVisibleTypes_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSoundPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsVisualPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Basefunc_savedCoverList;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReportCaughtOnTape_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_TryFocusOnTarget_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FollowBossState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FollowBossState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_FollowBossState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FilmTargetState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FilmTargetState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_FilmTargetState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_SidestepWhileFilmingState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_SidestepWhileFilmingState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_SidestepWhileFilmingState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ChooseIdleActivityState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_ChooseIdleActivityState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_IdleChooseActivityState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_IdleChooseActivityState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_IdleChooseActivityState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReturnToPostState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReturnToPostState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_ReturnToPostState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_HandleDeath_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_LiftCamera_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_LowerCamera_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_root_run_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_PlayRandomFilmingAnimation_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_SidestepWhileFilming_fc;
const STATECONTROLLER M01_M01_Cameracrew_root;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_SelectBehaviorStates_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReactToPerceptionState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_TakeCoverAlertState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_TakeCoverAlertState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReactToPerceptionState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_ReactToPerceptionState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FocusOnTargetState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FocusOnTargetState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FindCoverState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FindCoverState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FindCoverState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_FindCoverState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FocusOnTargetState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_FocusOnTargetState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_CalmDownState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_CalmDownState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_CalmDownState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_CalmDownState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_BlowDisguiseState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_BlowDisguiseState;
const FUNCTIONCONTROLLER M01_M01_Cameracrew_RunToWaypointState_run_fc;
const STATECONTROLLER M01_M01_Cameracrew_RunToWaypointState;
f32 M01_M01_Cameracrew_ReportCaughtOnTape(ScriptState *pSS);
f32 M01_M01_Cameracrew_root_enter(ScriptState *pSS);
f32 M01_M01_Cameracrew_TryFocusOnTarget(ScriptState *pSS);
void M01_M01_Cameracrew_Imports(ScriptState *pSS);
void M01_M01_Cameracrew_on_m01_startfilmingstar(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cameracrew_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cameracrew_FollowBossState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrew_FollowBossState_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_FilmTargetState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrew_FilmTargetState_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_SidestepWhileFilmingState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrew_SidestepWhileFilmingState_run(ScriptState *pSS);
void M01_M01_Cameracrew_FollowBossState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cameracrew_FollowBossState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cameracrew_ChooseIdleActivityState_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_IdleChooseActivityState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrew_IdleChooseActivityState_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_ReturnToPostState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrew_ReturnToPostState_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_HandleDeath(ScriptState *pSS);
void M01_M01_Cameracrew_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cameracrew_LiftCamera(ScriptState *pSS);
f32 M01_M01_Cameracrew_LowerCamera(ScriptState *pSS);
f32 M01_M01_Cameracrew_root_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_PlayRandomFilmingAnimation(ScriptState *pSS);
f32 M01_M01_Cameracrew_SidestepWhileFilming(ScriptState *pSS);
void M01_M01_Cameracrew_StaticImports(ScriptState *pSS);
void M01_M01_Cameracrew_Initialize(void);
f32 M01_M01_Cameracrew_SelectBehaviorStates(ScriptState *pSS);
f32 M01_M01_Cameracrew_ReactToPerceptionState_enter(ScriptState *pSS);
void M01_M01_Cameracrew_TakeCoverAlertState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cameracrew_TakeCoverAlertState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cameracrew_TakeCoverAlertState_run(ScriptState *pSS);
void M01_M01_Cameracrew_ReactToPerceptionState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cameracrew_ReactToPerceptionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cameracrew_ReactToPerceptionState_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_FocusOnTargetState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrew_FocusOnTargetState_destroy(ScriptState *pSS);
f32 M01_M01_Cameracrew_FindCoverState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrew_FindCoverState_destroy(ScriptState *pSS);
f32 M01_M01_Cameracrew_FindCoverState_run(ScriptState *pSS);
void M01_M01_Cameracrew_FindCoverState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cameracrew_FindCoverState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cameracrew_FindCoverState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cameracrew_FocusOnTargetState_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_CalmDownState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrew_CalmDownState_destroy(ScriptState *pSS);
f32 M01_M01_Cameracrew_CalmDownState_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_BlowDisguiseState_run(ScriptState *pSS);
f32 M01_M01_Cameracrew_RunToWaypointState_run(ScriptState *pSS);
void M01_M01_Cameracrew_UnpackResources(ScriptState *pSS);
void M01_M01_Cameracrew_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Cameracrew_functions[] = {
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
    &M01_M01_Cameracrew_HandleDeath_fc,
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
    &M01_M01_Cameracrew_SidestepWhileFilming_fc,
    &M01_M01_Cameracrew_LiftCamera_fc,
    &M01_M01_Cameracrew_ReportCaughtOnTape_fc,
};
static const STATECONTROLLER *const M01_M01_Cameracrew_virtual_states[] = {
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
    &M01_M01_Cameracrew_ReactToPerceptionState,
};
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReportCaughtOnTape_fc = { M01_M01_Cameracrew_ReportCaughtOnTape, sizeof(M01_M01_Cameracrew_ReportCaughtOnTape_Frame), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_root_enter_fc = { M01_M01_Cameracrew_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_TryFocusOnTarget_fc = { M01_M01_Cameracrew_TryFocusOnTarget, sizeof(M01_M01_Cameracrew_TryFocusOnTarget_Frame), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FollowBossState_enter_fc = { M01_M01_Cameracrew_FollowBossState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FollowBossState_run_fc = { M01_M01_Cameracrew_FollowBossState_run, sizeof(M01_M01_Cameracrew_FollowBossState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_FollowBossState_run_Frame, patrolMoveResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FilmTargetState_enter_fc = { M01_M01_Cameracrew_FilmTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FilmTargetState_run_fc = { M01_M01_Cameracrew_FilmTargetState_run, sizeof(M01_M01_Cameracrew_FilmTargetState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_FilmTargetState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_SidestepWhileFilmingState_enter_fc = { M01_M01_Cameracrew_SidestepWhileFilmingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_SidestepWhileFilmingState_run_fc = { M01_M01_Cameracrew_SidestepWhileFilmingState_run, sizeof(M01_M01_Cameracrew_SidestepWhileFilmingState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_SidestepWhileFilmingState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ChooseIdleActivityState_run_fc = { M01_M01_Cameracrew_ChooseIdleActivityState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_IdleChooseActivityState_enter_fc = { M01_M01_Cameracrew_IdleChooseActivityState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_IdleChooseActivityState_run_fc = { M01_M01_Cameracrew_IdleChooseActivityState_run, sizeof(M01_M01_Cameracrew_IdleChooseActivityState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_IdleChooseActivityState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReturnToPostState_enter_fc = { M01_M01_Cameracrew_ReturnToPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReturnToPostState_run_fc = { M01_M01_Cameracrew_ReturnToPostState_run, sizeof(M01_M01_Cameracrew_ReturnToPostState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_ReturnToPostState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_HandleDeath_fc = { M01_M01_Cameracrew_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_LiftCamera_fc = { M01_M01_Cameracrew_LiftCamera, sizeof(M01_M01_Cameracrew_LiftCamera_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_LiftCamera_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_LowerCamera_fc = { M01_M01_Cameracrew_LowerCamera, sizeof(M01_M01_Cameracrew_LowerCamera_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_LowerCamera_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_root_run_fc = { M01_M01_Cameracrew_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_PlayRandomFilmingAnimation_fc = { M01_M01_Cameracrew_PlayRandomFilmingAnimation, sizeof(M01_M01_Cameracrew_PlayRandomFilmingAnimation_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_PlayRandomFilmingAnimation_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_SidestepWhileFilming_fc = { M01_M01_Cameracrew_SidestepWhileFilming, sizeof(M01_M01_Cameracrew_SidestepWhileFilming_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_SidestepWhileFilming_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_SelectBehaviorStates_fc = { M01_M01_Cameracrew_SelectBehaviorStates, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReactToPerceptionState_enter_fc = { M01_M01_Cameracrew_ReactToPerceptionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_TakeCoverAlertState_run_fc = { M01_M01_Cameracrew_TakeCoverAlertState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_ReactToPerceptionState_run_fc = { M01_M01_Cameracrew_ReactToPerceptionState_run, sizeof(M01_M01_Cameracrew_ReactToPerceptionState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_ReactToPerceptionState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FocusOnTargetState_enter_fc = { M01_M01_Cameracrew_FocusOnTargetState_enter, sizeof(M01_M01_Cameracrew_FocusOnTargetState_enter_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_FocusOnTargetState_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FocusOnTargetState_destroy_fc = { M01_M01_Cameracrew_FocusOnTargetState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FindCoverState_enter_fc = { M01_M01_Cameracrew_FindCoverState_enter, sizeof(M01_M01_Cameracrew_FindCoverState_enter_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_FindCoverState_enter_Frame, foundCover), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FindCoverState_destroy_fc = { M01_M01_Cameracrew_FindCoverState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FindCoverState_run_fc = { M01_M01_Cameracrew_FindCoverState_run, sizeof(M01_M01_Cameracrew_FindCoverState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_FindCoverState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_FocusOnTargetState_run_fc = { M01_M01_Cameracrew_FocusOnTargetState_run, sizeof(M01_M01_Cameracrew_FocusOnTargetState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_FocusOnTargetState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_CalmDownState_enter_fc = { M01_M01_Cameracrew_CalmDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_CalmDownState_destroy_fc = { M01_M01_Cameracrew_CalmDownState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_CalmDownState_run_fc = { M01_M01_Cameracrew_CalmDownState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_BlowDisguiseState_run_fc = { M01_M01_Cameracrew_BlowDisguiseState_run, sizeof(M01_M01_Cameracrew_BlowDisguiseState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_BlowDisguiseState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrew_RunToWaypointState_run_fc = { M01_M01_Cameracrew_RunToWaypointState_run, sizeof(M01_M01_Cameracrew_RunToWaypointState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrew_RunToWaypointState_run_Frame, turnToFaceObjectResult), 0 };
const STATECONTROLLER M01_M01_Cameracrew_root = { &M01_M01_Cameracrew_root_run_fc, &M01_M01_Cameracrew_root_enter_fc, 0, 0, M01_M01_Cameracrew_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M01_M01_Cameracrew_FollowBossState = { &M01_M01_Cameracrew_FollowBossState_run_fc, &M01_M01_Cameracrew_FollowBossState_enter_fc, 0, M01_M01_Cameracrew_FollowBossState_messages, M01_M01_Cameracrew_functions, 3, 5, &M01_M01_Cameracrew_ChooseIdleActivityState, 0 };
const STATECONTROLLER M01_M01_Cameracrew_FilmTargetState = { &M01_M01_Cameracrew_FilmTargetState_run_fc, &M01_M01_Cameracrew_FilmTargetState_enter_fc, 0, M01_M01_Cameracrew_FollowBossState_messages, M01_M01_Cameracrew_functions, 3, 5, &M01_M01_Cameracrew_ChooseIdleActivityState, 0 };
const STATECONTROLLER M01_M01_Cameracrew_SidestepWhileFilmingState = { &M01_M01_Cameracrew_SidestepWhileFilmingState_run_fc, &M01_M01_Cameracrew_SidestepWhileFilmingState_enter_fc, 0, M01_M01_Cameracrew_FollowBossState_messages, M01_M01_Cameracrew_functions, 3, 5, &M01_M01_Cameracrew_ChooseIdleActivityState, 0 };
const STATECONTROLLER M01_M01_Cameracrew_ChooseIdleActivityState = { &M01_M01_Cameracrew_ChooseIdleActivityState_run_fc, 0, 0, M01_M01_Cameracrew_FollowBossState_messages, M01_M01_Cameracrew_functions, 2, 5, &M01_M01_Cameracrew_root, 0 };
const STATECONTROLLER M01_M01_Cameracrew_IdleChooseActivityState = { &M01_M01_Cameracrew_IdleChooseActivityState_run_fc, &M01_M01_Cameracrew_IdleChooseActivityState_enter_fc, 0, M01_M01_Cameracrew_FollowBossState_messages, M01_M01_Cameracrew_functions, 3, 5, &M01_M01_Cameracrew_ChooseIdleActivityState, 0 };
const STATECONTROLLER M01_M01_Cameracrew_ReturnToPostState = { &M01_M01_Cameracrew_ReturnToPostState_run_fc, &M01_M01_Cameracrew_ReturnToPostState_enter_fc, 0, M01_M01_Cameracrew_FollowBossState_messages, M01_M01_Cameracrew_functions, 3, 5, &M01_M01_Cameracrew_ChooseIdleActivityState, 0 };
const STATECONTROLLER M01_M01_Cameracrew_TakeCoverAlertState = { &M01_M01_Cameracrew_TakeCoverAlertState_run_fc, 0, 0, M01_M01_Cameracrew_TakeCoverAlertState_messages, M01_M01_Cameracrew_functions, 3, 5, &M01_M01_Cameracrew_ReactToPerceptionState, 0 };
const STATECONTROLLER M01_M01_Cameracrew_ReactToPerceptionState = { &M01_M01_Cameracrew_ReactToPerceptionState_run_fc, &M01_M01_Cameracrew_ReactToPerceptionState_enter_fc, 0, M01_M01_Cameracrew_ReactToPerceptionState_messages, M01_M01_Cameracrew_functions, 2, 5, &M01_M01_Cameracrew_root, 0 };
const STATECONTROLLER M01_M01_Cameracrew_FindCoverState = { &M01_M01_Cameracrew_FindCoverState_run_fc, &M01_M01_Cameracrew_FindCoverState_enter_fc, &M01_M01_Cameracrew_FindCoverState_destroy_fc, M01_M01_Cameracrew_FindCoverState_messages, M01_M01_Cameracrew_functions, 4, 5, &M01_M01_Cameracrew_FocusOnTargetState, 0 };
const STATECONTROLLER M01_M01_Cameracrew_FocusOnTargetState = { &M01_M01_Cameracrew_FocusOnTargetState_run_fc, &M01_M01_Cameracrew_FocusOnTargetState_enter_fc, &M01_M01_Cameracrew_FocusOnTargetState_destroy_fc, M01_M01_Cameracrew_FindCoverState_messages, M01_M01_Cameracrew_functions, 3, 5, &M01_M01_Cameracrew_BlowDisguiseState, 0 };
const STATECONTROLLER M01_M01_Cameracrew_CalmDownState = { &M01_M01_Cameracrew_CalmDownState_run_fc, &M01_M01_Cameracrew_CalmDownState_enter_fc, &M01_M01_Cameracrew_CalmDownState_destroy_fc, M01_M01_Cameracrew_FindCoverState_messages, M01_M01_Cameracrew_functions, 4, 5, &M01_M01_Cameracrew_FocusOnTargetState, 0 };
const STATECONTROLLER M01_M01_Cameracrew_BlowDisguiseState = { &M01_M01_Cameracrew_BlowDisguiseState_run_fc, 0, 0, 0, M01_M01_Cameracrew_functions, 2, 5, &M01_M01_Cameracrew_root, 0 };
const STATECONTROLLER M01_M01_Cameracrew_RunToWaypointState = { &M01_M01_Cameracrew_RunToWaypointState_run_fc, 0, 0, 0, M01_M01_Cameracrew_functions, 3, 5, &M01_M01_Cameracrew_BlowDisguiseState, 0 };
static const SCRIPTIMPORT M01_M01_Cameracrew_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Cameracrew_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 cycleCount;
    u8 unknown4[56];
} M01_M01_Cameracrew_SidestepWhileFilmingState_Variables;
typedef char check_m01_m01_cameracrew_sidestepwhilefilmingstate_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrew_SidestepWhileFilmingState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M01_M01_Cameracrew_SidestepWhileFilmingState_Variables sidestepWhileFilmingState;
    Alllevels_Civilian_StateVariables inherited;
} M01_M01_Cameracrew_StateVariables;

const SCRIPTCREATOR __ob_script_M01_M01_Cameracrew = {
    "M01_M01_Cameracrew",
    sizeof(M01_M01_Cameracrew_Variables),
    sizeof(M01_M01_Cameracrew_StateVariables),
    &M01_M01_Cameracrew_root,
    &__ob_script_Alllevels_Civilian,
    M01_M01_Cameracrew_virtual_states,
    M01_M01_Cameracrew_ProcessMessage,
    M01_M01_Cameracrew_Initialize,
    M01_M01_Cameracrew_statics,
    M01_M01_Cameracrew_Imports,
    M01_M01_Cameracrew_StaticImports,
    M01_M01_Cameracrew_UnpackResources,
    M01_M01_Cameracrew_UnpackStaticResources,
    M01_M01_Cameracrew_properties
};


f32 M01_M01_Cameracrew_ReportCaughtOnTape(ScriptState *pSS) {
    volatile Alllevels_Basefunc_StartEventCamera_Frame *next;
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_ReportCaughtOnTape_Frame *frame;
    LocalVarEntry *child;
    s32 crewFlags2;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrew_ReportCaughtOnTape_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_StartEventCamera_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_StartEventCamera_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        crewFlags2 = pScriptVariables->crewFlags;
        if (!(crewFlags2 & 2)) {
            pScriptVariables->crewFlags = crewFlags2 | 2;
            ScriptImports.Silevelcontrol__Caughtontape();
            ScriptImports.Hm3Gui__Displaypipinfo("/M01/Info/CaughtOnVideo");
            next = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)pFrame->m_pNextVariables;
            next->subject = pSS->m_rThis;
            next->type = eEventCameraType_FrontView;
            next->priority = 2;
            next->duration = 10.0f;
            next->lookAt = 0;
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 2:
        *(s8 *)&frame->frameFlags = 1;
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cameracrew_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 hitpoints;
    M01_M01_Cameracrew_Variables *pScriptVariables;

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
        pScriptVariables->lookWatchAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookWatch");
        pScriptVariables->headLookAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/HeadLook");
        pScriptVariables->liftCameraAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Lift_Camera");
        pScriptVariables->uBHoldCameraAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Hold_Camera");
        pScriptVariables->lowerCameraAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Lower_Camera");
        pScriptVariables->filmingClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Crouch/Ambient");
        pScriptVariables->leftAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Crouch/Left");
        pScriptVariables->rightAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Crouch/Right");
        pScriptVariables->forwardAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Crouch/Forward");
        pScriptVariables->backAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Crouch/Back");
        pScriptVariables->sidestepLeftAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk/Sidestep_Left");
        pScriptVariables->sidestepRightAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk/Sidestep_Right");
        pScriptVariables->gestureClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Fix_Camera");
        hitpoints = (s32)ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis);
        pScriptVariables->filmingPriority = 1;
        pScriptVariables->currentPriority = 1;
        pScriptVariables->maxHitPoints = hitpoints;
        pScriptVariables->starFilmingStarted = 0;
        pScriptVariables->flag290_1 = 0;
        pScriptVariables->flag290_2 = 1;
        pScriptVariables->flag290_3 = 0;
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cameracrew_SelectBehaviorStates_fc);
        return SC_CONTINUE;
    case 3:
        SF.SendCommand(pScriptVariables->cameraDropPoint, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 4)) {
            break;
        }
        return 0.0f;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cameracrew_TryFocusOnTarget(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s8 accepted;
        u8 pad15[3];
        volatile s32 actionMode;
        volatile s32 priority;
        volatile REF target;
    } TryFocusFrame;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;
    TryFocusFrame *frame = (TryFocusFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->target == vars->focusTarget) {
            frame->accepted = 0;
            break;
        }
        if (frame->priority > vars->currentPriority) {
        } else if (frame->priority == vars->currentPriority) {
            if (ScriptImports.Engine__Random() < 0.33f) {
                frame->accepted = 0;
                break;
            }
        } else {
            if (ScriptImports.Engine__Random() < 0.95f) {
                frame->accepted = 0;
                break;
            }
        }
        vars->filmingPriority = frame->priority;
        vars->currentPriority = frame->priority;
        vars->actionMode = frame->actionMode;
        vars->focusTarget = frame->target;
        ScriptImports.Scene__Getobjectposition(&vars->lastTargetPos, vars->focusTarget);
        frame->accepted = 1;
        break;
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Cameracrew_Imports(ScriptState *pSS) {
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->cameraDropPoint, sizeof(pScriptVariables->cameraDropPoint));
    SF.Input(&pScriptVariables->moveTarget, sizeof(pScriptVariables->moveTarget));
    SF.Input(&pScriptVariables->cameraDropSource, sizeof(pScriptVariables->cameraDropSource));
    SF.Input(&pScriptVariables->filmTargetA, sizeof(pScriptVariables->filmTargetA));
    SF.Input(&pScriptVariables->restPoint, sizeof(pScriptVariables->restPoint));
    SF.Input(&pScriptVariables->patrolPoint, sizeof(pScriptVariables->patrolPoint));
}

void M01_M01_Cameracrew_on_m01_startfilmingstar(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->starFilmingStarted = 1;
}

void M01_M01_Cameracrew_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {

    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            return;
        }
    }
}

f32 M01_M01_Cameracrew_FollowBossState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cameracrew_FollowBossState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    M01_M01_Cameracrew_LowerCamera_Frame M01_M01_Cameracrew_LowerCamera;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrew_FollowBossState_run_Children;

f32 M01_M01_Cameracrew_FollowBossState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        volatile u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveToObjectArgs;
    enum { CallFrameSize = sizeof(M01_M01_Cameracrew_FollowBossState_run_Children),
        FlagFollowBoss = 1 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;
    M01_M01_Cameracrew_FollowBossState_run_Frame *frame = (M01_M01_Cameracrew_FollowBossState_run_Frame *)pFrame;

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
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            volatile MoveToObjectArgs *moveArgs = (volatile MoveToObjectArgs *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)moveArgs;
                vargs->target = vars->cameraDropPoint;
                vargs->followUp = NULL;
            }
            moveArgs->moveFlags &= (u8)~1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            frame->dropMoveResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
            __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cameracrew_LowerCamera_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile MoveToObjectArgs *moveArgs = (volatile MoveToObjectArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)moveArgs;
            vargs->waypoint = vars->patrolPoint;
            vargs->followUp = NULL;
        }
        moveArgs->moveFlags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 4: {
        ScriptStateChangeArguments *stateArgs = (ScriptStateChangeArguments *)pFrame->m_pNextVariables;
        frame->patrolMoveResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)stateArgs)->result;
        if (vars->crewFlags & FlagFollowBoss) {
            stateArgs->target = &M01_M01_Cameracrew_SidestepWhileFilmingState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 5:;
        } else {
            stateArgs->target = &M01_M01_Cameracrew_FilmTargetState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 6:;
        }
    }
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

f32 M01_M01_Cameracrew_FilmTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cameracrew_FilmTargetState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WaitForIdleAnimation_Frame Alllevels_Basefunc_WaitForIdleAnimation;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M01_M01_Cameracrew_LiftCamera_Frame M01_M01_Cameracrew_LiftCamera;
    M01_M01_Cameracrew_LowerCamera_Frame M01_M01_Cameracrew_LowerCamera;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrew_FilmTargetState_run_Children;

f32 M01_M01_Cameracrew_FilmTargetState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum {
        CrewMoveNone = 0
    } CrewMoveStatus;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad15[3];
        volatile CrewMoveStatus returnMoveResult;
        volatile CrewMoveStatus pickupMoveResult;
    } State3RunFrame;
    typedef struct {
        LocalVarEntry header;
        CrewMoveStatus result;
        FlagBits8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 options;
        u8 pad16[2];
        f32 turnSpeed;
        REF target;
    } CopyActorToReferenceArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayLoopAnimArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15;
        anim clip;
    } UpperBodyAnimArgs;
    typedef struct {
        LocalVarEntry header;
        sptr arg;
    } WaitArgs;
    enum {
        BaseCallFrameSize = sizeof(M01_M01_Cameracrew_FilmTargetState_run_Children),
        SlotTurnToTarget = 50
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;
    State3RunFrame *frame = (State3RunFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotTurnToTarget)->m_lInputSize;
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
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) == 0) {
            volatile MoveToObjectArgs *moveArgs;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -25.0f);
            moveArgs = (volatile MoveToObjectArgs *)pFrame->m_pNextVariables;
            moveArgs->target = vars->cameraDropPoint;
            moveArgs->followUp = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 4: {
        volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->filmingClip;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        frame->pickupMoveResult = ((const MoveToObjectArgs *)pFrame->m_pNextVariables)->result;
        turnArgs->target = vars->cameraDropPoint;
        turnArgs->options.b0 = 0;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->turnFlags.b3 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        __ob_rt_call(pSS, pFrame, 4, &M01_M01_Cameracrew_LiftCamera_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 2.0f;
    case 6: {
        volatile UpperBodyAnimArgs *ubArgs = (volatile UpperBodyAnimArgs *)pFrame->m_pNextVariables;
        ubArgs->clip = vars->gestureClip;
        ubArgs->options.b0 = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 2.0f;
    case 8: {
        volatile TurnToObjectArgs *turnArgs;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        turnArgs->target = vars->filmTargetA;
        turnArgs->options.b0 = 0;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b4 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return 3.0f;
    case 11:
        ((volatile WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 12: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        turnArgs->target = vars->filmTargetA;
        turnArgs->options.b0 = 0;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 13: {
        volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b0 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 14:
        pFrame->m_lFunctionIndex = 15;
        return 6.0f;
    case 15:
        ((volatile WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 16: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        {
            volatile CopyActorToReferenceArgs *vargs = (volatile CopyActorToReferenceArgs *)turnArgs;
            vargs->target = vars->restPoint;
            vargs->options.b0 = 0;
        }
        ((volatile CopyActorToReferenceArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 17, SC_VIRTUAL_FUNCTION(pSS, SlotTurnToTarget));
        return SC_CONTINUE;
    }
    case 17: {
        volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b1 = ((const CopyActorToReferenceArgs *)pFrame->m_pNextVariables)->result.b0;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 18:
        pFrame->m_lFunctionIndex = 19;
        return 2.0f;
    case 19:
        ((volatile WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 20: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        turnArgs->target = vars->filmTargetA;
        turnArgs->options.b0 = 0;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 21: {
        volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b2 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 22:
        pFrame->m_lFunctionIndex = 23;
        return 5.0f;
    case 23:
        ((volatile WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 24, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 24:
        if (200.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, (REF)vars->moveTarget)) {
            volatile MoveToObjectArgs *moveArgs = (volatile MoveToObjectArgs *)pFrame->m_pNextVariables;
            moveArgs->target = ((uptr)vars->moveTarget);
            moveArgs->followUp = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 25, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 26:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_IdleChooseActivityState;
        __ob_rt_call_state(pSS, pFrame, 27, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 25:
        frame->returnMoveResult = ((const MoveToObjectArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 26, &M01_M01_Cameracrew_LowerCamera_fc);
        return SC_CONTINUE;
    case 27:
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

f32 M01_M01_Cameracrew_SidestepWhileFilmingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;
    M01_M01_Cameracrew_SidestepWhileFilmingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->cycleCount = 0;
        pScriptVariables->idleState = &M01_M01_Cameracrew_SidestepWhileFilmingState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToOffsetFromObject_Frame Alllevels_Basefunc_WalkToOffsetFromObject;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M01_M01_Cameracrew_LiftCamera_Frame M01_M01_Cameracrew_LiftCamera;
    M01_M01_Cameracrew_SidestepWhileFilming_Frame M01_M01_Cameracrew_SidestepWhileFilming;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrew_SidestepWhileFilmingState_run_Children;

f32 M01_M01_Cameracrew_SidestepWhileFilmingState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum {
        CrewMoveNone = 0
    } CrewMoveStatus;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad15[3];
        volatile f32 roll;
        CrewMoveStatus pickupMoveResult;
        volatile CrewMoveStatus followResult;
    } State4RunFrame;
    typedef struct {
        LocalVarEntry header;
        CrewMoveStatus result;
        volatile u8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        CrewMoveStatus result;
        f32 minDist;
        SC_POINTER_TYPED_WORD(const FUNCTIONCONTROLLER *)followUp;
        f32 maxDist;
        uptr target;
        sptr reserved;
    } FollowActorArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToObjectArgs;
    enum { CallFrameSize = sizeof(M01_M01_Cameracrew_SidestepWhileFilmingState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;
    M01_M01_Cameracrew_SidestepWhileFilmingState_Variables *state = pSS->m_pStateVariables;
    State4RunFrame *frame = (State4RunFrame *)pFrame;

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
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) == 0) {
            volatile MoveToObjectArgs *moveArgs = (volatile MoveToObjectArgs *)pFrame->m_pNextVariables;
            moveArgs->target = vars->cameraDropPoint;
            moveArgs->followUp = NULL;
            moveArgs->flags &= (u8)~1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile FollowActorArgs *followArgs = (volatile FollowActorArgs *)pFrame->m_pNextVariables;
        followArgs->target = vars->filmTargetA;
        followArgs->minDist = -150.0f;
        followArgs->followUp = 0;
        followArgs->maxDist = -300.0f;
        followArgs->reserved = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToOffsetFromObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->pickupMoveResult = ((const MoveToObjectArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cameracrew_LiftCamera_fc);
        return SC_CONTINUE;
    case 4: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        frame->followResult = ((const FollowActorArgs *)pFrame->m_pNextVariables)->result;
        turnArgs->target = vars->filmTargetA;
        turnArgs->options.quickTurn = 1;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile Alllevels_Basefunc_StartAnimationSegment_Frame *animArgs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        frame->turnFlags.b0 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return ScriptImports.Engine__Random() * 5.0f;
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M01_M01_Cameracrew_SidestepWhileFilming_fc);
        return SC_CONTINUE;
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return ScriptImports.Engine__Random() * 10.0f;
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M01_M01_Cameracrew_SidestepWhileFilming_fc);
        return SC_CONTINUE;
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return ScriptImports.Engine__Random() * 5.0f;
    case 11:
        __ob_rt_call(pSS, pFrame, 12, &M01_M01_Cameracrew_SidestepWhileFilming_fc);
        return SC_CONTINUE;
    case 12:
        state->cycleCount++;
        if (state->cycleCount >= 3) {
            frame->roll = ScriptImports.Engine__Random();
            if (!(frame->roll < 0.6f)) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_ReturnToPostState;
                __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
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

void M01_M01_Cameracrew_FollowBossState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *target;
        u8 pad20[4];
    } StateChangeArgs;
    typedef char check_crew_alert_layout[(sizeof(void *) != 4 ||
                                             sizeof(StateChangeArgs) == 0x24)
            ? 1
            : -1];

    StateChangeArgs *args = (StateChangeArgs *)SF.Alloc(sizeof(StateChangeArgs));
    const ScriptPerception *perception = (const ScriptPerception *)pData;

    if (args == NULL) {
        ZDebugBreak();
    }
    switch (perception->type) {
    case ePerceptionType_HitmanHumanShield:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 5, &__ob_rt_change_state);
        break;
    case ePerceptionType_CorpseVisible:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 6, &__ob_rt_change_state);
        break;
    case ePerceptionType_BloodTrail:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 7, &__ob_rt_change_state);
        break;
    case ePerceptionType_BloodStain:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 17, &__ob_rt_change_state);
        break;
    case ePerceptionType_WeaponVisible:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 16, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Shot:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 8, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Pain:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 9, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Impact:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 10, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Explosion:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 11, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Die:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 12, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Strangulated:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 13, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_CutThroat:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 14, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Moaning:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 15, &__ob_rt_change_state);
        break;
    }
    sc_forward_message(pSS, msg, pData);
    SF.Free(&args->header);
}

void M01_M01_Cameracrew_FollowBossState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M01_M01_Cameracrew_FollowBossState_on_perception(pSS, msg, pData);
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

f32 M01_M01_Cameracrew_ChooseIdleActivityState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_IdleChooseActivityState;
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

f32 M01_M01_Cameracrew_IdleChooseActivityState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cameracrew_IdleChooseActivityState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WaitForIdleAnimation_Frame Alllevels_Basefunc_WaitForIdleAnimation;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrew_IdleChooseActivityState_run_Children;

f32 M01_M01_Cameracrew_IdleChooseActivityState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum {
        CrewMoveNone = 0
    } CrewMoveStatus;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 turnFlags;
        u8 pad15[3];
        f32 roll;
        volatile CrewMoveStatus moveResult;
    } State5RunFrame;
    typedef struct {
        LocalVarEntry header;
        CrewMoveStatus result;
        volatile u8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *volatile followUp;
    } MoveToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile u8 options;
        u8 pad16[2];
        f32 turnSpeed;
        REF target;
    } TurnToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    } PlayLoopAnimArgs;
    typedef struct {
        LocalVarEntry header;
        uptr arg;
    } WaitArgs;
    enum {
        BaseCallFrameSize = sizeof(M01_M01_Cameracrew_IdleChooseActivityState_run_Children),
        SlotTurnToTarget = 50,
        FlagFollowBoss = 1
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile State5RunFrame *vframe = (volatile State5RunFrame *)pFrame;
    M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;
    State5RunFrame *frame = (State5RunFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotTurnToTarget)->m_lInputSize;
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
    case 1: {
        volatile MoveToObjectArgs *moveArgs;
        vars->waitUntilTime = (s32)(ScriptImports.Engine__Gettime() + 10.0f);
        moveArgs = (volatile MoveToObjectArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->restPoint;
        moveArgs->followUp = NULL;
        moveArgs->flags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        frame->moveResult = ((const MoveToObjectArgs *)pFrame->m_pNextVariables)->result;
        turnArgs->target = vars->restPoint;
        turnArgs->options &= (u8)~1;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, SlotTurnToTarget));
        return SC_CONTINUE;
    }
    case 3: {
        volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        vframe->turnFlags.b0 =
            ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
    case 5:
    case 6:
    case 8:
        if (!(ScriptImports.Engine__Gettime() >= (f32)vars->waitUntilTime)) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            pFrame->m_lFunctionIndex = 8;
            return 1.0f;
        }
    case 9:
        ((WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 10:
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.5f) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_FollowBossState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 11:;
        } else if (vars->crewFlags & FlagFollowBoss) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_SidestepWhileFilmingState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 12:;
        } else {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_FilmTargetState;
            __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 13:;
        }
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

f32 M01_M01_Cameracrew_ReturnToPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cameracrew_ReturnToPostState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M01_M01_Cameracrew_LowerCamera_Frame M01_M01_Cameracrew_LowerCamera;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrew_ReturnToPostState_run_Children;

f32 M01_M01_Cameracrew_ReturnToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_ReturnToPostState_run_Frame *frame;
    LocalVarEntry *child;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrew_ReturnToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrew_ReturnToPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrew_ReturnToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = (uptr)pScriptVariables->moveTarget;
                args->followUp = NULL;
                args->runFollowUp = 0;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_IdleChooseActivityState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        frame->walkToWaypointResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cameracrew_LowerCamera_fc);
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

f32 M01_M01_Cameracrew_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->cameraDropPoint, MSG_actionshow, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Cameracrew_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m01_startfilmingstar:
        M01_M01_Cameracrew_on_m01_startfilmingstar(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M01_M01_Cameracrew_on_waypointnotify(pSS, msg, pData);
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
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M01_M01_Cameracrew_LiftCamera_Children;

f32 M01_M01_Cameracrew_LiftCamera(ScriptState *pSS) {
    Alllevels_Human_AttachItemToRightHand_Frame *next;
    LocalVarEntry *next2;
    Alllevels_Human_AttachItemToRightHand_Frame *next3;
    LocalVarEntry *pFrame;
    volatile M01_M01_Cameracrew_LiftCamera_Frame *vframe;
    LocalVarEntry *child;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M01_M01_Cameracrew_LiftCamera_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrew_LiftCamera_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrew_LiftCamera_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->crewFlags & 2) {
            SF.SendCommand(pScriptVariables->cameraDropPoint, MSG_actionhide, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        vframe->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->liftCameraAnim, eMeta_PICKUP);
        if (vframe->metakeyframenr == -1) {
            vframe->metakeyframenr = 0x22;
        }
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->liftCameraAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        next3 = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        next3->actor = pSS->m_rThis;
        next3->item = pScriptVariables->cameraDropPoint;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 4:
        next = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        vframe->flag14_0 = next->frameFlags;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->liftCameraAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
} M01_M01_Cameracrew_LowerCamera_Children;

f32 M01_M01_Cameracrew_LowerCamera(ScriptState *pSS) {
    LocalVarEntry *next;
    Alllevels_Human_DetachItemFromRightHand_Frame *next2;
    LocalVarEntry *next3;
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_LowerCamera_Frame *frame;
    LocalVarEntry *child;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrew_LowerCamera_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrew_LowerCamera_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrew_LowerCamera_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->lowerCameraAnim, eMeta_PUT_DOWN);
        if (*(volatile s32 *)&frame->metakeyframenr == -1) {
            frame->metakeyframenr = 0x22;
        }
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->lowerCameraAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32) * (volatile s32 *)&frame->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables;
        next2->actor = pSS->m_rThis;
        next2->item = pScriptVariables->cameraDropPoint;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zgeom__Copyobjectposdir(pScriptVariables->cameraDropPoint, pScriptVariables->cameraDropSource);
        if (pScriptVariables->crewFlags & 2) {
            SF.SendCommand(pScriptVariables->cameraDropPoint, MSG_actionshow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 4:
        next3 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next3;
            playback->clip = pScriptVariables->lowerCameraAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32) * (volatile s32 *)&frame->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cameracrew_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cameracrew_root_enter_fc);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
} M01_M01_Cameracrew_PlayRandomFilmingAnimation_Children;

f32 M01_M01_Cameracrew_PlayRandomFilmingAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_PlayRandomFilmingAnimation_Frame *frame;
    const volatile M01_M01_Cameracrew_PlayRandomFilmingAnimation_Frame *vframe;
    LocalVarEntry *child;
    LocalVarEntry *next;
    u16 clip;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrew_PlayRandomFilmingAnimation_Frame *)pFrame;
    vframe = (const volatile M01_M01_Cameracrew_PlayRandomFilmingAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrew_PlayRandomFilmingAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrew_PlayRandomFilmingAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->randomValue = ScriptImports.Engine__Random();
        if (vframe->randomValue < 0.4f) {
            if (vframe->randomValue < 0.2f) {
                clip = pScriptVariables->leftAnim;
                next = pFrame->m_pNextVariables;
                *(s32 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next)->playbackMode = ANIMCON_StopMatching;
                *(u16 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next)->clip = clip;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
            clip = pScriptVariables->rightAnim;
            next = pFrame->m_pNextVariables;
            *(s32 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next)->playbackMode = ANIMCON_StopMatching;
            *(u16 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next)->clip = clip;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        } else {
            if (vframe->randomValue < 0.6f) {
                clip = pScriptVariables->forwardAnim;
                next = pFrame->m_pNextVariables;
                *(s32 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next)->playbackMode = ANIMCON_StopMatching;
                *(u16 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next)->clip = clip;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
            clip = pScriptVariables->backAnim;
            next = pFrame->m_pNextVariables;
            *(s32 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next)->playbackMode = ANIMCON_StopMatching;
            *(u16 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next)->clip = clip;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
        next = pFrame->m_pNextVariables;
        *(s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        *(u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = pScriptVariables->filmingClip;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
        next = pFrame->m_pNextVariables;
        *(s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        *(u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = pScriptVariables->filmingClip;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 6:
        next = pFrame->m_pNextVariables;
        *(s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        *(u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = pScriptVariables->filmingClip;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 8:
        next = pFrame->m_pNextVariables;
        *(s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        *(u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = pScriptVariables->filmingClip;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
    case 5:
    case 7:
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M01_M01_Cameracrew_SidestepWhileFilming_Children;

f32 M01_M01_Cameracrew_SidestepWhileFilming(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_SidestepWhileFilming_Frame *frame;
    volatile M01_M01_Cameracrew_SidestepWhileFilming_Frame *vframe;
    LocalVarEntry *child;
    u16 clip;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrew_SidestepWhileFilming_Frame *)pFrame;
    vframe = (volatile M01_M01_Cameracrew_SidestepWhileFilming_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrew_SidestepWhileFilming_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrew_SidestepWhileFilming_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.5f) {
            clip = pScriptVariables->sidestepLeftAnim;
            *(volatile u16 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = clip;
            *(volatile s32 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        clip = pScriptVariables->sidestepRightAnim;
        *(volatile u16 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = clip;
        *(volatile s32 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile sptr *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->filmTargetA;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte | 1;
        *(volatile f32 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        *(volatile u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        *(volatile sptr *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->filmTargetA;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte | 1;
        *(volatile f32 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        frame->frameFlags = (frame->frameFlags & ~2) | ((*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) << 1);
        *(volatile u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Cameracrew_StaticImports(ScriptState *pSS) {
}

void M01_M01_Cameracrew_Initialize(void) {
}

f32 M01_M01_Cameracrew_SelectBehaviorStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        M01_M01_Cameracrew_Variables *selection = pScriptVariables;
        selection->idleState = &M01_M01_Cameracrew_ChooseIdleActivityState;
        selection->turnTowardSource = &M01_M01_Cameracrew_ReactToPerceptionState;
        selection->approachSource = &M01_M01_Cameracrew_ReactToPerceptionState;
        selection->protectDoor = &M01_M01_Cameracrew_ReactToPerceptionState;
        selection->objectInteraction = &M01_M01_Cameracrew_BlowDisguiseState;
        selection->respondToThreat = &M01_M01_Cameracrew_BlowDisguiseState;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cameracrew_ReactToPerceptionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Cameracrew_TakeCoverAlertState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        union {
            u8 accepted;
            eInterestlevel level;
        } result;
        ScriptPerception perception;
        u8 tail[8];
    } PerceptionFilterFrame;

    M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;
    PerceptionFilterFrame *frame = (PerceptionFilterFrame *)SF.Alloc(sizeof(PerceptionFilterFrame));
    volatile u8 accepted;
    volatile eInterestlevel level;

    if (frame == NULL) {
        ZDebugBreak();
    }
    ((Alllevels_Perceptionconverter_IsSoundPerception_Frame *)frame)->perception = *(const ScriptPerception *)pData;
    __ob_rt_call(pSS, &frame->header, 7, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
    accepted = ((Alllevels_Perceptionconverter_ClassifySoundPerception_Frame *)frame)->level;
    if (accepted) {
        ((Alllevels_Perceptionconverter_ClassifySoundPerception_Frame *)frame)->perception = *(const ScriptPerception *)pData;
        __ob_rt_call(pSS, &frame->header, 8, &Alllevels_Perceptionconverter_ClassifySoundPerception_fc);
        level = frame->result.level;
        if (level == vars->perception.level &&
            200.0f < ScriptImports.Math__Vdist(&vars->perception.pos, &((const ScriptPerception *)pData)->pos)) {
            vars->perception = *(const ScriptPerception *)pData;
            ((volatile ScriptStateChangeArguments *)frame)->target = &M01_M01_Cameracrew_TakeCoverAlertState;
            __ob_rt_call_state(pSS, &frame->header, 9, &__ob_rt_change_state);
        } else {
            M01_M01_Cameracrew_ReactToPerceptionState_messages(pSS, msg, pData);
        }
    } else {
        M01_M01_Cameracrew_ReactToPerceptionState_messages(pSS, msg, pData);
    }
    SF.Free(&frame->header);
}

void M01_M01_Cameracrew_TakeCoverAlertState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M01_M01_Cameracrew_TakeCoverAlertState_on_perception(pSS, msg, pData);
        return;
    }
    M01_M01_Cameracrew_ReactToPerceptionState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TakePositionInCover_Frame Alllevels_Human_TakePositionInCover;
} M01_M01_Cameracrew_TakeCoverAlertState_run_Children;

f32 M01_M01_Cameracrew_TakeCoverAlertState_run(ScriptState *pSS) {
    enum {
        BaseCallFrameSize = sizeof(M01_M01_Cameracrew_TakeCoverAlertState_run_Children),
        SlotFinishReaction = 3,
        SlotStartAlert = 161,
        SlotEndAlert = 165
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinishReaction)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotStartAlert)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotEndAlert)->m_lInputSize;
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
        ((Alllevels_Civilian_SpeakWarning_Frame *)pFrame->m_pNextVariables)->level = vars->perception.level;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, SlotStartAlert));
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_TakePositionInCover_Frame *)pFrame->m_pNextVariables)->targetPos = vars->perception.pos;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TakePositionInCover_fc);
        return SC_CONTINUE;
    case 3:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((Alllevels_Civilian_SpeakStandDown_Frame *)pFrame->m_pNextVariables)->level = vars->perception.level;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, SlotEndAlert));
        return SC_CONTINUE;
    case 5:
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, SlotFinishReaction));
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

void M01_M01_Cameracrew_ReactToPerceptionState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *target;
        u8 pad20[4];
    } StateChangeArgs;
    typedef char check_crew_alert_layout[(sizeof(void *) != 4 ||
                                             sizeof(StateChangeArgs) == 0x24)
            ? 1
            : -1];

    StateChangeArgs *args = (StateChangeArgs *)SF.Alloc(sizeof(StateChangeArgs));
    const ScriptPerception *perception = (const ScriptPerception *)pData;

    if (args == NULL) {
        ZDebugBreak();
    }
    switch (perception->type) {
    case ePerceptionType_HitmanHumanShield:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 10, &__ob_rt_change_state);
        break;
    case ePerceptionType_CorpseVisible:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 11, &__ob_rt_change_state);
        break;
    case ePerceptionType_BloodTrail:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 12, &__ob_rt_change_state);
        break;
    case ePerceptionType_BloodStain:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 22, &__ob_rt_change_state);
        break;
    case ePerceptionType_WeaponVisible:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 21, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Shot:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 13, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Pain:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 14, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Impact:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 15, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Explosion:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 16, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Die:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 17, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Strangulated:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 18, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_CutThroat:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 19, &__ob_rt_change_state);
        break;
    case ePerceptionType_Sound_Moaning:
        args->target = &M01_M01_Cameracrew_BlowDisguiseState;
        __ob_rt_call_state(pSS, &args->header, 20, &__ob_rt_change_state);
        break;
    }
    sc_forward_message(pSS, msg, pData);
    SF.Free(&args->header);
}

void M01_M01_Cameracrew_ReactToPerceptionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M01_M01_Cameracrew_ReactToPerceptionState_on_perception(pSS, msg, pData);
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

f32 M01_M01_Cameracrew_ReactToPerceptionState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 turnFlags;
    } State7RunFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        ScriptPerception perception;
    } ReactPerceptionArgs;
    enum {
        BaseCallFrameSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame),
        SlotFinishReaction = 3,
        SlotReactPerception = 169
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinishReaction)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotReactPerception)->m_lInputSize;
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
    case 1: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        turnArgs->target = vars->perception.source;
        turnArgs->options.quickTurn = 1;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        ReactPerceptionArgs *reactArgs = (ReactPerceptionArgs *)pFrame->m_pNextVariables;
        ((volatile State7RunFrame *)pFrame)->turnFlags.b0 =
            ((const TurnToObjectArgs *)reactArgs)->result.b0;
        reactArgs->perception = vars->perception;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, SlotReactPerception));
        return SC_CONTINUE;
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, SlotFinishReaction));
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

f32 M01_M01_Cameracrew_FocusOnTargetState_enter(ScriptState *pSS) {
    M01_M01_Cameracrew_TryFocusOnTarget_Frame *next;
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_FocusOnTargetState_enter_Frame *frame;
    LocalVarEntry *child;
    s32 perceptionSource;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrew_FocusOnTargetState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrew_TryFocusOnTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrew_TryFocusOnTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        perceptionSource = pScriptVariables->perception.source;
        next = (M01_M01_Cameracrew_TryFocusOnTarget_Frame *)pFrame->m_pNextVariables;
        pScriptVariables->focusTarget = perceptionSource;
        *(volatile s32 *)&next->target = perceptionSource;
        *(volatile s32 *)&next->priority = 1;
        *(volatile s32 *)&next->actionMode = 2;
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
        return SC_CONTINUE;
    case 2:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((M01_M01_Cameracrew_TryFocusOnTarget_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = &M01_M01_Cameracrew_FocusOnTargetState;
        pScriptVariables->flag290_2 = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cameracrew_FocusOnTargetState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag290_2 = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cameracrew_FindCoverState_enter(ScriptState *pSS) {
    typedef struct {
        u8 beforePerception[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, perception)];
        ScriptPerception perception;
        u8 beforeCover[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, position) - SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, lastPerception)];
        sCover activeCover;
    } CameracrewCoverVariables;
    typedef struct {
        LocalVarEntry header;
        sCover result;
        f32 maxDistance;
        REF threat;
        eDirection direction;
        sCover fallback;
    } BestCoverArgs;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    CameracrewCoverVariables *vars = (CameracrewCoverVariables *)pSS->m_pScriptVariables;
    M01_M01_Cameracrew_FindCoverState_enter_Frame *frame = (M01_M01_Cameracrew_FindCoverState_enter_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(BestCoverArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(BestCoverArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)vars->perception.level >= eInterestlevel_Suspicious) {
            ((Alllevels_Human_HideVisibleTypes_Frame *)pFrame->m_pNextVariables)->hiddenTypes = SEEABLE_Actor | SEEABLE_DecalMask;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HideVisibleTypes_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile Alllevels_Basefunc_FindBestCover_Frame *coverArgs = (volatile Alllevels_Basefunc_FindBestCover_Frame *)pFrame->m_pNextVariables;
        coverArgs->threat = vars->perception.source;
        coverArgs->maxDistance = 1000.0f;
        coverArgs->direction = eDirection_AWAY;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_FindBestCover_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->foundCover = ((Alllevels_Basefunc_FindBestCover_Frame *)pFrame->m_pNextVariables)->result;
        vars->activeCover = frame->foundCover;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cameracrew_FindCoverState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Coverlist__Releasecover(Alllevels_Basefunc_savedCoverList, (sCover *)&pScriptVariables->position);
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cameracrew_FindCoverState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeCover[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, position)];
        sCover activeCover;
    } CameracrewCoverVariables;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        sptr reserved;
        v3 direction;
        v3 position;
        u8 tail[8];
    } MoveToCoverArgs;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M01_M01_Cameracrew_FindCoverState_run_Frame *vframe = (volatile M01_M01_Cameracrew_FindCoverState_run_Frame *)pFrame;
    CameracrewCoverVariables *vars = (CameracrewCoverVariables *)pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(MoveToCoverArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(MoveToCoverArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->activeCover.indx != -1) {
            volatile MoveToCoverArgs *args;
            ScriptImports.Coverlist__Getcoverposdir(Alllevels_Basefunc_savedCoverList, &vars->activeCover);
            args = (volatile MoveToCoverArgs *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_RunToPositionAndFace_Frame *vargs = (volatile Alllevels_Basefunc_RunToPositionAndFace_Frame *)args;
                vargs->destination = vars->activeCover.position;
                vargs->facing = vars->activeCover.facing;
            }
            args->reserved = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionAndFace_fc);
            return SC_CONTINUE;
        } else {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_FocusOnTargetState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        vframe->moveResult =
            ((volatile Alllevels_Basefunc_RunToPositionAndFace_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_FocusOnTargetState;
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

void M01_M01_Cameracrew_FindCoverState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    s32 crewFlags2;
    u32 visibleObject;
    void (*process)(ScriptState *, u16, void *);
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    visibleObject = payload->subject;
    if (visibleObject == pScriptVariables->focusTarget) {
        ScriptImports.Scene__Getobjectposition(&pScriptVariables->lastTargetPos, visibleObject);
        crewFlags2 = pScriptVariables->crewFlags;
        if (crewFlags2 & 8) {
            (*(ScriptFlagWord *)&pScriptVariables->crewFlags).word = crewFlags2 & ~8;
            ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Cameracrew_FocusOnTargetState;
            __ob_rt_call_state(pSS, stateFrame, 0x16, &__ob_rt_change_state);
        }
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_6:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_6;
        }
    }
    SF.Free(stateFrame);
}

void M01_M01_Cameracrew_FindCoverState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 accepted;
        u8 pad15[3];
        volatile s32 actionMode;
        volatile s32 priority;
        volatile REF source;
    } FocusTargetArgs;
    enum { FlagCanFilmPerceptions = 4 };

    const M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = (const ScriptPerception *)pData;
    FocusTargetArgs *args = (FocusTargetArgs *)SF.Alloc(sizeof(FocusTargetArgs));
    volatile u8 callAccepted[20];

    if (args == NULL) {
        ZDebugBreak();
    }
    if (vars->crewFlags & FlagCanFilmPerceptions) {
        switch (perception->type) {
        case ePerceptionType_TargetVisible: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 4;
            vargs->actionMode = 1;
        }
            __ob_rt_call(pSS, &args->header, 2, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[0] = args->accepted;
            break;
        case ePerceptionType_HitmanVisible: {
            ePerceptionInfo info = perception->info;
            if (info == ePerceptionInfo_ATTACKING || info == ePerceptionInfo_DRAGGINGMALEBODY || info == ePerceptionInfo_DRAGGINGFEMALEBODY || info == ePerceptionInfo_NOTORIETY) {
                {
                    volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
                    vargs->target = perception->source;
                    vargs->priority = 4;
                    vargs->actionMode = 2;
                }
                __ob_rt_call(pSS, &args->header, 3, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
                callAccepted[1] = args->accepted;
            } else if (info == ePerceptionInfo_CHANGINGCLOTHES || info == ePerceptionInfo_HASGUN) {
                {
                    volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
                    vargs->target = perception->source;
                    vargs->priority = 3;
                    vargs->actionMode = 2;
                }
                __ob_rt_call(pSS, &args->header, 4, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
                callAccepted[2] = args->accepted;
            }
            break;
        }
        case ePerceptionType_HitmanHumanShield: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 3;
            vargs->actionMode = 2;
        }
            __ob_rt_call(pSS, &args->header, 5, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[3] = args->accepted;
            __ob_rt_call(pSS, &args->header, 6, &M01_M01_Cameracrew_ReportCaughtOnTape_fc);
            callAccepted[4] = args->accepted;
            break;
        case ePerceptionType_CorpseVisible: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 2;
            vargs->actionMode = 1;
        }
            __ob_rt_call(pSS, &args->header, 11, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[9] = args->accepted;
            break;
        case ePerceptionType_BloodTrail: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 1;
            vargs->actionMode = 1;
        }
            __ob_rt_call(pSS, &args->header, 16, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[14] = args->accepted;
            break;
        case ePerceptionType_BloodStain: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 1;
            vargs->actionMode = 1;
        }
            __ob_rt_call(pSS, &args->header, 17, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[15] = args->accepted;
            break;
        case ePerceptionType_WeaponVisible: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 1;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 18, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[16] = args->accepted;
            break;
        case ePerceptionType_Sound_Shot: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 3;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 8, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[6] = args->accepted;
            break;
        case ePerceptionType_Sound_Pain: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 3;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 9, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[7] = args->accepted;
            break;
        case ePerceptionType_Sound_Impact: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 1;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 21, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[19] = args->accepted;
            break;
        case ePerceptionType_Sound_Explosion: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 3;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 7, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[5] = args->accepted;
            break;
        case ePerceptionType_Sound_Die: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 3;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 10, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[8] = args->accepted;
            break;
        case ePerceptionType_Sound_Strangulated: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 2;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 12, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[10] = args->accepted;
            break;
        case ePerceptionType_Sound_SilentShot: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 1;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 19, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[17] = args->accepted;
            break;
        case ePerceptionType_Sound_CutThroat: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 2;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 13, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[11] = args->accepted;
            break;
        case ePerceptionType_Sound_Moaning: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 2;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 14, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[12] = args->accepted;
            break;
        case ePerceptionType_Sound_HelpRequest: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 1;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 20, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[18] = args->accepted;
            break;
        case ePerceptionType_Sound_HitmanThreatening: {
            volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *vargs = (volatile M01_M01_Cameracrew_TryFocusOnTarget_Frame *)args;
            vargs->target = perception->source;
            vargs->priority = 2;
            vargs->actionMode = 0;
        }
            __ob_rt_call(pSS, &args->header, 15, &M01_M01_Cameracrew_TryFocusOnTarget_fc);
            callAccepted[13] = args->accepted;
            break;
        }
    }
    SF.Free(&args->header);
}

void M01_M01_Cameracrew_FindCoverState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M01_M01_Cameracrew_FindCoverState_on_perception(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        M01_M01_Cameracrew_FindCoverState_on_objectvisible(pSS, msg, pData);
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
    Alllevels_Basefunc_FindBestCover_Frame Alllevels_Human_FindBestCover;
    Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame Alllevels_Guard_FollowTargetWithOffset;
    Alllevels_Basefunc_RunToPositionAndFace_Frame Alllevels_Basefunc_RunToPositionAndFace;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M01_M01_Cameracrew_PlayRandomFilmingAnimation_Frame M01_M01_Cameracrew_PlayRandomFilmingAnimation;
    M01_M01_Cameracrew_ReportCaughtOnTape_Frame M01_M01_Cameracrew_ReportCaughtOnTape;
    M01_M01_Cameracrew_SidestepWhileFilming_Frame M01_M01_Cameracrew_SidestepWhileFilming;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrew_FocusOnTargetState_run_Children;

f32 M01_M01_Cameracrew_FocusOnTargetState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforePerception[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, perception)];
        ScriptPerception perception;
        u8 beforeCover[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, position) - SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, lastPerception)];
        sCover activeCover;
        u8 beforeFlags[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, crewFlags) - SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, waypointList)];
        u32 crewFlags;
        u8 pad294[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, actionMode) - SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, maxHitPoints)];
        s32 actionMode;
        u8 pad2A0[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, filmingPriority) - SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, currentPriority)];
        s32 filmingPriority;
        u8 beforeTarget[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, focusTarget) - SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, calmDownTime)];
        REF focusTarget;
        u8 pad2C4[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, filmingClip) - SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, backAnim)];
        anim filmingClip;
        u8 beforeLastPos[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, lastTargetPos) - SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, leftAnim)];
        v3 lastTargetPos;
    } CameracrewVariables;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad15[3];
        volatile s32 strafeMoveResult;
        sCover searchCover;
        volatile s32 coverMoveResult;
        volatile s32 followMoveResult;
        volatile s32 posMoveResult;
    } CameracrewState10Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        sptr flags;
        v3 targetPos;
    } MoveToPosArgs;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveToTargetArgs;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 maxDist;
        f32 minDist;
        s32 reservedA;
        f32 desiredDist;
        REF target;
        sptr reservedB;
    } KeepDistanceArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
    } BoolResultArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayLoopAnimArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        f32 angle;
    } TurnAngleArgs;
    typedef struct {
        LocalVarEntry header;
        sCover result;
        f32 maxDistance;
        REF threat;
        eDirection direction;
    } BestCoverArgs;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        sptr reserved;
        v3 direction;
        v3 position;
    } MoveToCoverArgs;
    typedef char check_crew_s10_layout[(sizeof(void *) != 4 || (sizeof(CameracrewVariables) == 0x2F0 && sizeof(CameracrewState10Frame) == 0x4C && sizeof(MoveToPosArgs) == 0x28 && sizeof(KeepDistanceArgs) == 0x30 && sizeof(BestCoverArgs) == 0x44 && sizeof(MoveToCoverArgs) == 0x34)) ? 1 : -1];
    enum {
        BaseCallFrameSize = sizeof(M01_M01_Cameracrew_FocusOnTargetState_run_Children),
        SlotTurnAngle = 142,
        FlagAlreadySpokeToHitman = 2
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    CameracrewVariables *vars = (CameracrewVariables *)pSS->m_pScriptVariables;
    CameracrewState10Frame *frame = (CameracrewState10Frame *)pFrame;
    volatile CameracrewState10Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotTurnAngle)->m_lInputSize;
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
        if (vars->focusTarget == 0) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_CalmDownState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        turnArgs->target = vars->focusTarget;
        turnArgs->options.b0 = 1;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->flags.b0 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Zhm3Actor__Isobjectvisible(pSS->m_rThis, vars->focusTarget)) {
            switch (vars->actionMode) {
            case 0:
                __ob_rt_call(pSS, pFrame, 4, &M01_M01_Cameracrew_SidestepWhileFilming_fc);
                return SC_CONTINUE;
            case 1: {
                volatile MoveToTargetArgs *moveArgs;
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -400.0f);
                moveArgs = (volatile MoveToTargetArgs *)pFrame->m_pNextVariables;
                moveArgs->target = vars->focusTarget;
                moveArgs->followUp = NULL;
                moveArgs->flags |= 1;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_RunToWaypoint_fc);
                return SC_CONTINUE;
            }
            case 2: {
                volatile KeepDistanceArgs *distArgs;
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -400.0f);
                distArgs = (volatile KeepDistanceArgs *)pFrame->m_pNextVariables;
                distArgs->target = vars->focusTarget;
                distArgs->minDist = -550.0f;
                distArgs->reservedA = 0;
                distArgs->desiredDist = 400.0f;
                distArgs->maxDist = 500.0f;
                distArgs->reservedB = 0;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Guard_FollowTargetWithOffset_fc);
                return SC_CONTINUE;
            }
            }
        } else {
            volatile MoveToPosArgs *posArgs;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -400.0f);
            posArgs = (volatile MoveToPosArgs *)pFrame->m_pNextVariables;
            posArgs->targetPos = vars->lastTargetPos;
            posArgs->flags = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        }
    case 4:
turn_to_target:
        {
            volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
            turnArgs->target = vars->focusTarget;
            turnArgs->options.b0 = 1;
            ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 5:
        frame->followMoveResult = ((const volatile MoveToTargetArgs *)pFrame->m_pNextVariables)->result;
        goto turn_to_target;
    case 6:
        frame->strafeMoveResult = ((const volatile KeepDistanceArgs *)pFrame->m_pNextVariables)->result;
        goto turn_to_target;
    case 7:
        frame->posMoveResult = ((const volatile MoveToPosArgs *)pFrame->m_pNextVariables)->result;
        goto turn_to_target;
    case 8:
        frame->flags.b1 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        if (vars->focusTarget == Alllevels_Perceptionconverter_savedHitman &&
            !(vars->crewFlags & FlagAlreadySpokeToHitman) &&
            ScriptImports.Zhm3Actor__Isobjectvisible(pSS->m_rThis, vars->focusTarget) != 0) {
            __ob_rt_call(pSS, pFrame, 9, &M01_M01_Cameracrew_ReportCaughtOnTape_fc);
            return SC_CONTINUE;
        }
handle_priority:
        switch (vars->filmingPriority) {
        case 1:
            if (ScriptImports.Engine__Random() < 0.5f) {
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_CalmDownState;
                __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
wait_case_11:
            pFrame->m_lFunctionIndex = 11;
            return 0.1f;
        case 2: {
            volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->filmingClip;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        case 3: {
            volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->filmingClip;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        case 4: {
            volatile BestCoverArgs *coverArgs = (volatile BestCoverArgs *)pFrame->m_pNextVariables;
            coverArgs->threat = vars->perception.source;
            coverArgs->maxDistance = 1000.0f;
            coverArgs->direction = eDirection_AWAY;
            __ob_rt_call(pSS, pFrame, 26, &Alllevels_Human_FindBestCover_fc);
            return SC_CONTINUE;
        }
        default:
            break;
        }
        goto loop_end;
    case 9:
        frame->flags.b2 = ((const BoolResultArgs *)pFrame->m_pNextVariables)->result.b0;
        goto handle_priority;
    case 10:
        goto wait_case_11;
    case 11: {
        TurnAngleArgs *angleArgs = (TurnAngleArgs *)pFrame->m_pNextVariables;
        angleArgs->angle = ScriptImports.Engine__Random() * 20.0f + 80.0f;
        ((volatile TurnAngleArgs *)pFrame->m_pNextVariables)->options.b0 = 1;
        __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, SlotTurnAngle));
        return SC_CONTINUE;
    }
    case 12: {
        volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 13:
        pFrame->m_lFunctionIndex = 14;
        return 0.2f;
    case 14: {
        TurnAngleArgs *angleArgs = (TurnAngleArgs *)pFrame->m_pNextVariables;
        angleArgs->angle = ScriptImports.Engine__Random() * 20.0f + 170.0f;
        ((volatile TurnAngleArgs *)pFrame->m_pNextVariables)->options.b0 = 1;
        __ob_rt_call(pSS, pFrame, 15, SC_VIRTUAL_FUNCTION(pSS, SlotTurnAngle));
        return SC_CONTINUE;
    }
    case 15: {
        volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 16:
        pFrame->m_lFunctionIndex = 17;
        return 0.2f;
    case 18:
        pFrame->m_lFunctionIndex = 19;
        return 3.0f;
    case 19:
        __ob_rt_call(pSS, pFrame, 20, &M01_M01_Cameracrew_PlayRandomFilmingAnimation_fc);
        return SC_CONTINUE;
    case 20:
        pFrame->m_lFunctionIndex = 21;
        return 2.0f;
    case 22:
        pFrame->m_lFunctionIndex = 23;
        return 3.0f;
    case 23:
        __ob_rt_call(pSS, pFrame, 24, &M01_M01_Cameracrew_PlayRandomFilmingAnimation_fc);
        return SC_CONTINUE;
    case 24:
        pFrame->m_lFunctionIndex = 25;
        return 2.0f;
    case 26: {
        BestCoverArgs *coverArgs = (BestCoverArgs *)pFrame->m_pNextVariables;
        frame->searchCover = coverArgs->result;
        vars->activeCover = frame->searchCover;
        if (vars->activeCover.indx != -1) {
            volatile MoveToCoverArgs *moveArgs;
            ScriptImports.Coverlist__Getcoverposdir(Alllevels_Basefunc_savedCoverList, &vars->activeCover);
            moveArgs = (volatile MoveToCoverArgs *)pFrame->m_pNextVariables;
            moveArgs->position = vars->activeCover.position;
            moveArgs->direction = vars->activeCover.facing;
            moveArgs->reserved = 0;
            __ob_rt_call(pSS, pFrame, 27, &Alllevels_Basefunc_RunToPositionAndFace_fc);
            return SC_CONTINUE;
        } else {
            volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)coverArgs;
            animArgs->clip = vars->filmingClip;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 28, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    }
    case 27:
        frame->coverMoveResult = ((const volatile MoveToCoverArgs *)pFrame->m_pNextVariables)->result;
    case 31:
        ScriptImports.Coverlist__Releasecover(Alllevels_Basefunc_savedCoverList, &vars->activeCover);
        goto loop_end;
    case 28:
        pFrame->m_lFunctionIndex = 29;
        return 3.0f;
    case 29:
        __ob_rt_call(pSS, pFrame, 30, &M01_M01_Cameracrew_PlayRandomFilmingAnimation_fc);
        return SC_CONTINUE;
    case 30:
        pFrame->m_lFunctionIndex = 31;
        return 2.0f;
    case 17:
    case 21:
    case 25:
    default:
loop_end:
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

f32 M01_M01_Cameracrew_CalmDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->flag290_2 = 1;
        pScriptVariables->calmDownTime = (s32)(ScriptImports.Engine__Gettime() + 10.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cameracrew_CalmDownState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag290_2 = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrew_CalmDownState_run_Children;

f32 M01_M01_Cameracrew_CalmDownState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 options;
        u8 pad15[3];
        f32 angle;
    } TurnAngleArgs;
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    } PlayLoopAnimArgs;
    enum {
        BaseCallFrameSize = sizeof(M01_M01_Cameracrew_CalmDownState_run_Children),
        SlotTurnAngle = 142
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cameracrew_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotTurnAngle)->m_lInputSize;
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
        if (ScriptImports.Engine__Gettime() > (f32)vars->calmDownTime) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_ReturnToPostState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 2.0f;
    case 3: {
        volatile TurnAngleArgs *angleArgs = (volatile TurnAngleArgs *)pFrame->m_pNextVariables;
        angleArgs->angle = ScriptImports.Engine__Random() * 90.0f + -45.0f;
        ((volatile TurnAngleArgs *)pFrame->m_pNextVariables)->options &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, SlotTurnAngle));
        return SC_CONTINUE;
    }
    case 4: {
        volatile PlayLoopAnimArgs *animArgs = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 2.0f;
    case 6:
        if (vars->filmingPriority >= 2) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_RunToWaypointState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 7:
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

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_IsSoundPerception_Frame Alllevels_Perceptionconverter_IsSoundPerception;
    Alllevels_Perceptionconverter_IsVisualPerception_Frame Alllevels_Perceptionconverter_IsVisualPerception;
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrew_BlowDisguiseState_run_Children;

f32 M01_M01_Cameracrew_BlowDisguiseState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforePerception[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, perception)];
        ScriptPerception perception;
        u8 beforeMaxHp[SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, maxHitPoints) - SC_MEMBER_OFFSET(M01_M01_Cameracrew_Variables, lastPerception)];
        s32 maxHitPoints;
    } CameracrewState9Variables;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    } State9RunFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        ScriptPerception perception;
    } FilterPerceptionArgs;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel level;
    } AlertLevelArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        ScriptReference dress;
        REF target;
    } BlowDisguiseArgs;
    typedef char check_crew_s9_layout[(sizeof(void *) != 4 || (sizeof(CameracrewState9Variables) == 0x298 && sizeof(FilterPerceptionArgs) == 0x40 && sizeof(TurnToObjectArgs) == 0x20 && sizeof(BlowDisguiseArgs) == 0x1C)) ? 1 : -1];
    enum {
        BaseCallFrameSize = sizeof(M01_M01_Cameracrew_BlowDisguiseState_run_Children),
        SlotStartAlert = 161,
        SlotNotifyAlert = 163
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    CameracrewState9Variables *vars = (CameracrewState9Variables *)pSS->m_pScriptVariables;
    State9RunFrame *frame = (State9RunFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotStartAlert)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotNotifyAlert)->m_lInputSize;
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
        ((FilterPerceptionArgs *)pFrame->m_pNextVariables)->perception = vars->perception;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        return SC_CONTINUE;
    case 2: {
        FilterPerceptionArgs *filterArgs = (FilterPerceptionArgs *)pFrame->m_pNextVariables;
        frame->flags.b0 = filterArgs->result.b0;
        frame->flags.b3 = frame->flags.b0;
        if (frame->flags.b3) {
            ((AlertLevelArgs *)filterArgs)->level = vars->perception.level;
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, SlotStartAlert));
            return SC_CONTINUE;
        }
    }
    case 3: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        turnArgs->target = vars->perception.source;
        turnArgs->options.quickTurn = 1;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->flags.b1 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, SlotNotifyAlert));
        return SC_CONTINUE;
    case 5:
        ((FilterPerceptionArgs *)pFrame->m_pNextVariables)->perception = vars->perception;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_IsVisualPerception_fc);
        return SC_CONTINUE;
    case 6: {
        BlowDisguiseArgs *disguiseArgs = (BlowDisguiseArgs *)pFrame->m_pNextVariables;
        REF source;
        frame->flags.b2 = ((const FilterPerceptionArgs *)disguiseArgs)->result.b0;
        source = vars->perception.source;
        if (source == Alllevels_Perceptionconverter_savedHitman && frame->flags.b2) {
            disguiseArgs->target = source;
            ((volatile ScriptPerception *)&vars->perception)->type = ePerceptionType_TargetVisible;
            ((volatile BlowDisguiseArgs *)disguiseArgs)->dress =
                ((const volatile ScriptPerception *)&vars->perception)->dress;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_SetFightTarget_fc);
            return SC_CONTINUE;
        }
    }
    case 7:
        if (ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis) > (f32)(vars->maxHitPoints / 2)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_RunToWaypointState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M01_M01_Cameracrew_LiftCamera_Frame M01_M01_Cameracrew_LiftCamera;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrew_RunToWaypointState_run_Children;

f32 M01_M01_Cameracrew_RunToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrew_RunToWaypointState_run_Frame *frame;
    volatile M01_M01_Cameracrew_RunToWaypointState_run_Frame *vframe;
    LocalVarEntry *child;
    M01_M01_Cameracrew_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrew_RunToWaypointState_run_Frame *)pFrame;
    vframe = (volatile M01_M01_Cameracrew_RunToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrew_RunToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrew_RunToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) == 0) {
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -25.0f);
            ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->cameraDropPoint;
            ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
            ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->perception.source;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->runToWaypointResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cameracrew_LiftCamera_fc);
        return SC_CONTINUE;
    case 4:
        frame->turnToFaceObjectResult = (vframe->turnToFaceObjectResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrew_FocusOnTargetState;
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

void M01_M01_Cameracrew_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Cameracrew_UnpackStaticResources(ScriptState *pSS) {
}
