#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"
#include "module-support.h"

#define M03_M03_CARPENTER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 carpenterFlags; \
        struct { \
            u8 carryingItem : 1; \
            u8 flag290_1 : 1; \
            u8 toolboxHoldsWeapons : 1; \
            u8 : 5; \
            s8 workStep; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF object2; \
    REF firstWorkSpot; \
    REF secondWorkSpot; \
    REF hammerItem; \
    REF hiddenItem; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state14NextState; \
    REF importedRef2AC; \
    REF toolbox; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    workTarget; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state13NextState; \
    s32 putDownSpot; \
    s32 deliverSpot; \
    anim lookAnimation; \
    u16 nailGunGetdownAnim; \
    u16 nailGunGetupAnim; \
    u16 nailGunLoopAnim; \
    u16 nailGunTakeStepAnim; \
    anim startAnim; \
    u16 stopAnim; \
    u16 scratchHeadAnim; \
    REF importedRef2D4;

typedef struct {
    M03_M03_CARPENTER_VARIABLES
} M03_M03_Carpenter_Variables;
typedef char check_m03_m03_carpenter_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_Variables) == 0x2d8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF alignRef;
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 flag18_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    v3 alignDir;
    u8 unknown28[12];
    REF targetCopy;
} M03_M03_Carpenter_PickUpHammer_Frame;
typedef char check_m03_m03_carpenter_pickuphammer_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_PickUpHammer_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    uptr workSpot;
    u8 turnResult;
    u8 unknown19[3];
    f32 distancebetweenobjects;
    ScriptArgumentWord moveResult;
} M03_M03_Carpenter_PickUpHammerWhenNear_Frame;
typedef char check_m03_m03_carpenter_pickuphammerwhennear_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_PickUpHammerWhenNear_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF alignRef;
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 flag18_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    v3 alignDir;
    u8 unknown28[12];
    REF targetCopy;
} M03_M03_Carpenter_PickUpToolbox_Frame;
typedef char check_m03_m03_carpenter_pickuptoolbox_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_PickUpToolbox_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 remarkHeavy;
    u8 unknown15[3];
    u32 alignRef;
    u8 turnResult;
    u8 unknown1D[3];
    f32 distancebetweenobjects;
    ScriptArgumentWord moveResult;
} M03_M03_Carpenter_PickUpToolboxWhenNear_Frame;
typedef char check_m03_m03_carpenter_pickuptoolboxwhennear_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_PickUpToolboxWhenNear_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    uptr object;
    u8 turnResult;
    u8 unknown19[3];
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    v3 objectPosition;
    u32 objectCopy;
} M03_M03_Carpenter_PutDownHammer_Frame;
typedef char check_m03_m03_carpenter_putdownhammer_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_PutDownHammer_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 carryAfterwards : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF dropSpot;
    const STATECONTROLLER *targetWaypoint;
    union {
        u32 checkFlags;
        struct {
            u8 flag20_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    v3 direction;
    u8 unknown30[12];
    REF markerArgument;
} M03_M03_Carpenter_PutDownToolbox_Frame;
typedef char check_m03_m03_carpenter_putdowntoolbox_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_PutDownToolbox_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M03_M03_Carpenter_RemarkToolboxIsHeavy_Frame;
typedef char check_m03_m03_carpenter_remarktoolboxisheavy_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_RemarkToolboxIsHeavy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M03_M03_Carpenter_WonderAboutToolbox_Frame;
typedef char check_m03_m03_carpenter_wonderabouttoolbox_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_WonderAboutToolbox_Frame) == 0x18) ? 1 : -1];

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
} M03_M03_Carpenter_root_enter_Frame;
typedef char check_m03_m03_carpenter_root_enter_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Carpenter_FetchToolboxState_run_Frame;
typedef char check_m03_m03_carpenter_fetchtoolboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_FetchToolboxState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 followResult;
    f32 timeoutTime;
    s32 moveResult;
} M03_M03_Carpenter_ConfrontHitmanState_run_Frame;
typedef char check_m03_m03_carpenter_confronthitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_ConfrontHitmanState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Carpenter_WalkToToolboxState_run_Frame;
typedef char check_m03_m03_carpenter_walktotoolboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_WalkToToolboxState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[3];
    s32 result;
} M03_M03_Carpenter_ToolboxWorkAnimationState_run_Frame;
typedef char check_m03_m03_carpenter_toolboxworkanimationstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_ToolboxWorkAnimationState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distancebetweenobjects;
    s32 walkResult;
} M03_M03_Carpenter_DeliverToolboxState_run_Frame;
typedef char check_m03_m03_carpenter_delivertoolboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_DeliverToolboxState_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 speechResult;
    f32 distToGuy;
    u8 unknown20[4];
} M03_M03_Carpenter_ToiletChatState_run_Frame;
typedef char check_m03_m03_carpenter_toiletchatstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_ToiletChatState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWalkResult;
    s32 secondWalkResult;
} M03_M03_Carpenter_WalkToWorkSpotState_run_Frame;
typedef char check_m03_m03_carpenter_walktoworkspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_WalkToWorkSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M03_M03_Carpenter_WalkToBenchState_run_Frame;
typedef char check_m03_m03_carpenter_walktobenchstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_WalkToBenchState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Carpenter_PickUpToolboxState_run_Frame;
typedef char check_m03_m03_carpenter_pickuptoolboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_PickUpToolboxState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M03_M03_Carpenter_PutDownHammerState_run_Frame;
typedef char check_m03_m03_carpenter_putdownhammerstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_PutDownHammerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Carpenter_PutDownToolboxState_run_Frame;
typedef char check_m03_m03_carpenter_putdowntoolboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_PutDownToolboxState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 limit;
    u8 unknown16[2];
    u32 nailTarget;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} M03_M03_Carpenter_NailGunState_run_Frame;
typedef char check_m03_m03_carpenter_nailgunstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_NailGunState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M03_M03_Carpenter_WorkState_run_Frame;
typedef char check_m03_m03_carpenter_workstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_WorkState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 patrolIndex;
    u8 patrolCount;
    u8 unknown16[2];
    REF patrolPoint;
    s32 moveResult;
} M03_M03_Carpenter_ShowToolboxState_run_Frame;
typedef char check_m03_m03_carpenter_showtoolboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_ShowToolboxState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_WalkToAndPickUpItemWithLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayHitReaction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartDialogue_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayRelaxedStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SpeakSeeBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItemDefaultAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_02;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M03_M03_Carpenter_state1_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PlayScratchHeadAnimation_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToWorkSpotState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToWorkSpotState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_WalkToWorkSpotState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToBenchState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToBenchState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_WalkToBenchState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpToolboxState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpToolboxState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_PickUpToolboxState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownHammerState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownHammerState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_PutDownHammerState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownToolboxState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownToolboxState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_PutDownToolboxState;
const STATECONTROLLER M03_M03_Carpenter_state1;
const FUNCTIONCONTROLLER M03_M03_Carpenter_NailGunState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_NailGunState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WorkState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WorkState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_WorkState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpHammerWhenNear_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpToolboxWhenNear_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_LookAroundTwiceAlternate_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_LookAroundTwice_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpHammer_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpToolbox_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownHammer_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownToolbox_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ShowToolboxState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ShowToolboxState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ShowToolboxWhenClose_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_FetchToolboxState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_FetchToolboxState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_FetchToolboxState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ShowToolboxState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_ShowToolboxState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ConfrontHitmanState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ConfrontHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ConfrontHitmanState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_ConfrontHitmanState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToToolboxState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToToolboxState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_WalkToToolboxState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ToolboxWorkAnimationState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ToolboxWorkAnimationState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_ToolboxWorkAnimationState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_DeliverToolboxState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_DeliverToolboxState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_DeliverToolboxState;
const STATECONTROLLER M03_M03_Carpenter_state12;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ToiletChatState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_ToiletChatState_run_fc;
const STATECONTROLLER M03_M03_Carpenter_ToiletChatState;
const FUNCTIONCONTROLLER M03_M03_Carpenter_RemarkToolboxIsHeavy_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WonderAboutToolboxFinal_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_WonderAboutToolbox_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter_root_run_fc;
const STATECONTROLLER M03_M03_Carpenter_root;
f32 M03_M03_Carpenter_state1_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_PlayScratchHeadAnimation(ScriptState *pSS);
f32 M03_M03_Carpenter_WalkToWorkSpotState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_WalkToWorkSpotState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_WalkToBenchState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_WalkToBenchState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_PickUpToolboxState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_PickUpToolboxState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_PutDownHammerState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_PutDownHammerState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_PutDownToolboxState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_PutDownToolboxState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_NailGunState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_WorkState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_WorkState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_root_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_PickUpHammerWhenNear(ScriptState *pSS);
f32 M03_M03_Carpenter_PickUpToolboxWhenNear(ScriptState *pSS);
f32 M03_M03_Carpenter_LookAroundTwiceAlternate(ScriptState *pSS);
f32 M03_M03_Carpenter_LookAroundTwice(ScriptState *pSS);
f32 M03_M03_Carpenter_PickUpHammer(ScriptState *pSS);
f32 M03_M03_Carpenter_PickUpToolbox(ScriptState *pSS);
f32 M03_M03_Carpenter_PutDownHammer(ScriptState *pSS);
f32 M03_M03_Carpenter_PutDownToolbox(ScriptState *pSS);
f32 M03_M03_Carpenter_ShowToolboxState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_ShowToolboxState_destroy(ScriptState *pSS);
f32 M03_M03_Carpenter_ShowToolboxWhenClose(ScriptState *pSS);
void M03_M03_Carpenter_ShowToolboxState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpenter_ShowToolboxState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpenter_FetchToolboxState_enter(ScriptState *pSS);
void M03_M03_Carpenter_FetchToolboxState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpenter_FetchToolboxState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpenter_FetchToolboxState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_ShowToolboxState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_ConfrontHitmanState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_ConfrontHitmanState_destroy(ScriptState *pSS);
void M03_M03_Carpenter_ConfrontHitmanState_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpenter_ConfrontHitmanState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpenter_ConfrontHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpenter_ConfrontHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpenter_ConfrontHitmanState_run(ScriptState *pSS);
void M03_M03_Carpenter_Imports(ScriptState *pSS);
f32 M03_M03_Carpenter_WalkToToolboxState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_WalkToToolboxState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_ToolboxWorkAnimationState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_ToolboxWorkAnimationState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_DeliverToolboxState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_DeliverToolboxState_run(ScriptState *pSS);
f32 M03_M03_Carpenter_ToiletChatState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter_ToiletChatState_run(ScriptState *pSS);
void M03_M03_Carpenter_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpenter_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpenter_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpenter_RemarkToolboxIsHeavy(ScriptState *pSS);
f32 M03_M03_Carpenter_WonderAboutToolboxFinal(ScriptState *pSS);
f32 M03_M03_Carpenter_WonderAboutToolbox(ScriptState *pSS);
void M03_M03_Carpenter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpenter_root_run(ScriptState *pSS);
void M03_M03_Carpenter_StaticImports(ScriptState *pSS);
void M03_M03_Carpenter_Initialize(void);
void M03_M03_Carpenter_UnpackResources(ScriptState *pSS);
void M03_M03_Carpenter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Carpenter_functions[] = {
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
    &M03_M03_Carpenter_PutDownToolbox_fc,
    &M03_M03_Carpenter_PickUpToolbox_fc,
    &M03_M03_Carpenter_LookAroundTwice_fc,
    &M03_M03_Carpenter_LookAroundTwiceAlternate_fc,
    &M03_M03_Carpenter_PickUpHammer_fc,
};
enum {
    VSlot_SetAlertLevel = 0
};
static const STATECONTROLLER *const M03_M03_Carpenter_virtual_states[] = {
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
    &M03_M03_Carpenter_ShowToolboxState,
    &M03_M03_Carpenter_state1,
};
const FUNCTIONCONTROLLER M03_M03_Carpenter_state1_enter_fc = { M03_M03_Carpenter_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PlayScratchHeadAnimation_fc = { M03_M03_Carpenter_PlayScratchHeadAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToWorkSpotState_enter_fc = { M03_M03_Carpenter_WalkToWorkSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToWorkSpotState_run_fc = { M03_M03_Carpenter_WalkToWorkSpotState_run, sizeof(M03_M03_Carpenter_WalkToWorkSpotState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_WalkToWorkSpotState_run_Frame, firstWalkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToBenchState_enter_fc = { M03_M03_Carpenter_WalkToBenchState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToBenchState_run_fc = { M03_M03_Carpenter_WalkToBenchState_run, sizeof(M03_M03_Carpenter_WalkToBenchState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_WalkToBenchState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpToolboxState_enter_fc = { M03_M03_Carpenter_PickUpToolboxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpToolboxState_run_fc = { M03_M03_Carpenter_PickUpToolboxState_run, sizeof(M03_M03_Carpenter_PickUpToolboxState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_PickUpToolboxState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownHammerState_enter_fc = { M03_M03_Carpenter_PutDownHammerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownHammerState_run_fc = { M03_M03_Carpenter_PutDownHammerState_run, sizeof(M03_M03_Carpenter_PutDownHammerState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_PutDownHammerState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownToolboxState_enter_fc = { M03_M03_Carpenter_PutDownToolboxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownToolboxState_run_fc = { M03_M03_Carpenter_PutDownToolboxState_run, sizeof(M03_M03_Carpenter_PutDownToolboxState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_PutDownToolboxState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_NailGunState_run_fc = { M03_M03_Carpenter_NailGunState_run, sizeof(M03_M03_Carpenter_NailGunState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_NailGunState_run_Frame, index), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WorkState_enter_fc = { M03_M03_Carpenter_WorkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WorkState_run_fc = { M03_M03_Carpenter_WorkState_run, sizeof(M03_M03_Carpenter_WorkState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_WorkState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_root_enter_fc = { M03_M03_Carpenter_root_enter, sizeof(M03_M03_Carpenter_root_enter_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpHammerWhenNear_fc = { M03_M03_Carpenter_PickUpHammerWhenNear, sizeof(M03_M03_Carpenter_PickUpHammerWhenNear_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_PickUpHammerWhenNear_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpToolboxWhenNear_fc = { M03_M03_Carpenter_PickUpToolboxWhenNear, sizeof(M03_M03_Carpenter_PickUpToolboxWhenNear_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_PickUpToolboxWhenNear_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_LookAroundTwiceAlternate_fc = { M03_M03_Carpenter_LookAroundTwiceAlternate, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_LookAroundTwice_fc = { M03_M03_Carpenter_LookAroundTwice, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpHammer_fc = { M03_M03_Carpenter_PickUpHammer, sizeof(M03_M03_Carpenter_PickUpHammer_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_PickUpHammer_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PickUpToolbox_fc = { M03_M03_Carpenter_PickUpToolbox, sizeof(M03_M03_Carpenter_PickUpToolbox_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_PickUpToolbox_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownHammer_fc = { M03_M03_Carpenter_PutDownHammer, sizeof(M03_M03_Carpenter_PutDownHammer_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_PutDownHammer_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_PutDownToolbox_fc = { M03_M03_Carpenter_PutDownToolbox, sizeof(M03_M03_Carpenter_PutDownToolbox_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_PutDownToolbox_Frame, checkFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ShowToolboxState_enter_fc = { M03_M03_Carpenter_ShowToolboxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ShowToolboxState_destroy_fc = { M03_M03_Carpenter_ShowToolboxState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ShowToolboxWhenClose_fc = { M03_M03_Carpenter_ShowToolboxWhenClose, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_FetchToolboxState_enter_fc = { M03_M03_Carpenter_FetchToolboxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_FetchToolboxState_run_fc = { M03_M03_Carpenter_FetchToolboxState_run, sizeof(M03_M03_Carpenter_FetchToolboxState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_FetchToolboxState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ShowToolboxState_run_fc = { M03_M03_Carpenter_ShowToolboxState_run, sizeof(M03_M03_Carpenter_ShowToolboxState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_ShowToolboxState_run_Frame, patrolIndex), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ConfrontHitmanState_enter_fc = { M03_M03_Carpenter_ConfrontHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ConfrontHitmanState_destroy_fc = { M03_M03_Carpenter_ConfrontHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ConfrontHitmanState_run_fc = { M03_M03_Carpenter_ConfrontHitmanState_run, sizeof(M03_M03_Carpenter_ConfrontHitmanState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_ConfrontHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToToolboxState_enter_fc = { M03_M03_Carpenter_WalkToToolboxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WalkToToolboxState_run_fc = { M03_M03_Carpenter_WalkToToolboxState_run, sizeof(M03_M03_Carpenter_WalkToToolboxState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_WalkToToolboxState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ToolboxWorkAnimationState_enter_fc = { M03_M03_Carpenter_ToolboxWorkAnimationState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ToolboxWorkAnimationState_run_fc = { M03_M03_Carpenter_ToolboxWorkAnimationState_run, sizeof(M03_M03_Carpenter_ToolboxWorkAnimationState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_ToolboxWorkAnimationState_run_Frame, counter), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_DeliverToolboxState_enter_fc = { M03_M03_Carpenter_DeliverToolboxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_DeliverToolboxState_run_fc = { M03_M03_Carpenter_DeliverToolboxState_run, sizeof(M03_M03_Carpenter_DeliverToolboxState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_DeliverToolboxState_run_Frame, distancebetweenobjects), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ToiletChatState_enter_fc = { M03_M03_Carpenter_ToiletChatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_ToiletChatState_run_fc = { M03_M03_Carpenter_ToiletChatState_run, sizeof(M03_M03_Carpenter_ToiletChatState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_ToiletChatState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_RemarkToolboxIsHeavy_fc = { M03_M03_Carpenter_RemarkToolboxIsHeavy, sizeof(M03_M03_Carpenter_RemarkToolboxIsHeavy_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_RemarkToolboxIsHeavy_Frame, roll), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WonderAboutToolboxFinal_fc = { M03_M03_Carpenter_WonderAboutToolboxFinal, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_WonderAboutToolbox_fc = { M03_M03_Carpenter_WonderAboutToolbox, sizeof(M03_M03_Carpenter_WonderAboutToolbox_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter_WonderAboutToolbox_Frame, roll), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter_root_run_fc = { M03_M03_Carpenter_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M03_M03_Carpenter_root = { &M03_M03_Carpenter_root_run_fc, &M03_M03_Carpenter_root_enter_fc, 0, 0, M03_M03_Carpenter_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Carpenter_WalkToWorkSpotState = { &M03_M03_Carpenter_WalkToWorkSpotState_run_fc, &M03_M03_Carpenter_WalkToWorkSpotState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state1, 0 };
const STATECONTROLLER M03_M03_Carpenter_WalkToBenchState = { &M03_M03_Carpenter_WalkToBenchState_run_fc, &M03_M03_Carpenter_WalkToBenchState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state1, 0 };
const STATECONTROLLER M03_M03_Carpenter_PickUpToolboxState = { &M03_M03_Carpenter_PickUpToolboxState_run_fc, &M03_M03_Carpenter_PickUpToolboxState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state1, 0 };
const STATECONTROLLER M03_M03_Carpenter_PutDownHammerState = { &M03_M03_Carpenter_PutDownHammerState_run_fc, &M03_M03_Carpenter_PutDownHammerState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state1, 0 };
const STATECONTROLLER M03_M03_Carpenter_PutDownToolboxState = { &M03_M03_Carpenter_PutDownToolboxState_run_fc, &M03_M03_Carpenter_PutDownToolboxState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state1, 0 };
const STATECONTROLLER M03_M03_Carpenter_state1 = { &SuspendState_run_fc, &M03_M03_Carpenter_state1_enter_fc, 0, 0, M03_M03_Carpenter_functions, 2, 5, &M03_M03_Carpenter_root, 0 };
const STATECONTROLLER M03_M03_Carpenter_NailGunState = { &M03_M03_Carpenter_NailGunState_run_fc, 0, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state1, 0 };
const STATECONTROLLER M03_M03_Carpenter_WorkState = { &M03_M03_Carpenter_WorkState_run_fc, &M03_M03_Carpenter_WorkState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state1, 0 };
const STATECONTROLLER M03_M03_Carpenter_FetchToolboxState = { &M03_M03_Carpenter_FetchToolboxState_run_fc, &M03_M03_Carpenter_FetchToolboxState_enter_fc, 0, M03_M03_Carpenter_FetchToolboxState_messages, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_ShowToolboxState, 0 };
const STATECONTROLLER M03_M03_Carpenter_ShowToolboxState = { &M03_M03_Carpenter_ShowToolboxState_run_fc, &M03_M03_Carpenter_ShowToolboxState_enter_fc, &M03_M03_Carpenter_ShowToolboxState_destroy_fc, M03_M03_Carpenter_ShowToolboxState_messages, M03_M03_Carpenter_functions, 2, 5, &M03_M03_Carpenter_root, 0 };
const STATECONTROLLER M03_M03_Carpenter_ConfrontHitmanState = { &M03_M03_Carpenter_ConfrontHitmanState_run_fc, &M03_M03_Carpenter_ConfrontHitmanState_enter_fc, &M03_M03_Carpenter_ConfrontHitmanState_destroy_fc, M03_M03_Carpenter_ConfrontHitmanState_messages, M03_M03_Carpenter_functions, 2, 5, &M03_M03_Carpenter_root, 0 };
const STATECONTROLLER M03_M03_Carpenter_WalkToToolboxState = { &M03_M03_Carpenter_WalkToToolboxState_run_fc, &M03_M03_Carpenter_WalkToToolboxState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state12, 0 };
const STATECONTROLLER M03_M03_Carpenter_ToolboxWorkAnimationState = { &M03_M03_Carpenter_ToolboxWorkAnimationState_run_fc, &M03_M03_Carpenter_ToolboxWorkAnimationState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state12, 0 };
const STATECONTROLLER M03_M03_Carpenter_DeliverToolboxState = { &M03_M03_Carpenter_DeliverToolboxState_run_fc, &M03_M03_Carpenter_DeliverToolboxState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state12, 0 };
const STATECONTROLLER M03_M03_Carpenter_state12 = { &SuspendState_run_fc, 0, 0, 0, M03_M03_Carpenter_functions, 2, 5, &M03_M03_Carpenter_root, 0 };
const STATECONTROLLER M03_M03_Carpenter_ToiletChatState = { &M03_M03_Carpenter_ToiletChatState_run_fc, &M03_M03_Carpenter_ToiletChatState_enter_fc, 0, 0, M03_M03_Carpenter_functions, 3, 5, &M03_M03_Carpenter_state12, 0 };
static const SCRIPTIMPORT M03_M03_Carpenter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Carpenter_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 currentTarget;
    u8 unknown4[56];
} M03_M03_Carpenter_state1_Variables;
typedef char check_m03_m03_carpenter_state1_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_state1_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u32 nailTarget;
    u8 unknown4[56];
} M03_M03_Carpenter_NailGunState_Variables;
typedef char check_m03_m03_carpenter_nailgunstate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_NailGunState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    REF currentTarget;
    u8 unknown4[56];
} M03_M03_Carpenter_WorkState_Variables;
typedef char check_m03_m03_carpenter_workstate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter_WorkState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M03_M03_Carpenter_state1_Variables state1;
    M03_M03_Carpenter_NailGunState_Variables nailGunState;
    M03_M03_Carpenter_WorkState_Variables workState;
    Alllevels_Civilian_StateVariables inherited;
} M03_M03_Carpenter_StateVariables;

const SCRIPTCREATOR __ob_script_M03_M03_Carpenter = {
    "M03_M03_Carpenter",
    sizeof(M03_M03_Carpenter_Variables),
    sizeof(M03_M03_Carpenter_StateVariables),
    &M03_M03_Carpenter_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Carpenter_virtual_states,
    M03_M03_Carpenter_ProcessMessage,
    M03_M03_Carpenter_Initialize,
    M03_M03_Carpenter_statics,
    M03_M03_Carpenter_Imports,
    M03_M03_Carpenter_StaticImports,
    M03_M03_Carpenter_UnpackResources,
    M03_M03_Carpenter_UnpackStaticResources,
    M03_M03_Carpenter_properties
};



f32 M03_M03_Carpenter_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_state1_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->currentTarget = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_PlayScratchHeadAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->scratchHeadAnim;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->scratchHeadAnim;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_WalkToWorkSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_WorkState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Carpenter_PickUpHammerWhenNear_Frame M03_M03_Carpenter_PickUpHammerWhenNear;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_WalkToWorkSpotState_run_Children;

f32 M03_M03_Carpenter_WalkToWorkSpotState_run(ScriptState *pSS) {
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
    enum { ChildFrameSize = sizeof(M03_M03_Carpenter_WalkToWorkSpotState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    M03_M03_Carpenter_Variables *variables;
    M03_M03_Carpenter_WalkToWorkSpotState_run_Frame *carpenter;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    carpenter = (M03_M03_Carpenter_WalkToWorkSpotState_run_Frame *)pFrame;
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
    case 1: {
        volatile InteractionArguments *walk = (volatile InteractionArguments *)pFrame->m_pNextVariables;
        walk->target = variables->firstWorkSpot;
        walk->callback = NULL;
        walk->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF workSpot = variables->firstWorkSpot;
        carpenter->firstWalkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M03_M03_Carpenter_PickUpHammerWhenNear_Frame *)pFrame->m_pNextVariables)->workSpot = workSpot;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_PickUpHammerWhenNear_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (ScriptImports.Item__Getowner(variables->hammerItem) == pSS->m_rThis) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_WorkState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M03_M03_Carpenter_PlayScratchHeadAnimation_fc);
        return SC_CONTINUE;
    case 5: {
        volatile InteractionArguments *walk = (volatile InteractionArguments *)pFrame->m_pNextVariables;
        walk->target = variables->secondWorkSpot;
        walk->callback = NULL;
        walk->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 6: {
        REF workSpot = variables->secondWorkSpot;
        carpenter->secondWalkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M03_M03_Carpenter_PickUpHammerWhenNear_Frame *)pFrame->m_pNextVariables)->workSpot = workSpot;
        __ob_rt_call(pSS, pFrame, 7, &M03_M03_Carpenter_PickUpHammerWhenNear_fc);
        return SC_CONTINUE;
    }
    case 7:
        if (ScriptImports.Item__Getowner(variables->hammerItem) == pSS->m_rThis) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_WorkState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 8:
        __ob_rt_call(pSS, pFrame, 9, &M03_M03_Carpenter_PlayScratchHeadAnimation_fc);
        return SC_CONTINUE;
    case 9:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_WorkState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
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

f32 M03_M03_Carpenter_WalkToBenchState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_WalkToBenchState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Carpenter_PickUpHammerWhenNear_Frame M03_M03_Carpenter_PickUpHammerWhenNear;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_WalkToBenchState_run_Children;

f32 M03_M03_Carpenter_WalkToBenchState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CarpenterVars {
        u8 pad_000[0x2A0];
        REF hammerItem;
        u8 pad_2A4[0x10];
        REF benchSpot;
    };
    struct BenchFrame {
        LocalVarEntry header;
        s32 moveResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        REF target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct DropToolArgs {
        LocalVarEntry header;
        uptr spot;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckCarpenterVars[sizeof(void *) != 4 || sizeof(struct CarpenterVars) == 0x2B8 ? 1 : -1];
    typedef char CheckBenchFrame[sizeof(void *) != 4 || sizeof(struct BenchFrame) == 0x18 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Carpenter_WalkToBenchState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Carpenter_Variables *vars = pSS->m_pScriptVariables;
    M03_M03_Carpenter_WalkToBenchState_run_Frame *frame = (M03_M03_Carpenter_WalkToBenchState_run_Frame *)pFrame;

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
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = ((uptr)vars->workTarget);
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct DropToolArgs *args = (struct DropToolArgs *)pFrame->m_pNextVariables;
        uptr spot = ((uptr)vars->workTarget);
        frame->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)args)->result;
        ((M03_M03_Carpenter_PickUpHammerWhenNear_Frame *)args)->workSpot = spot;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_PickUpHammerWhenNear_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (ScriptImports.Item__Getowner(vars->hammerItem) == pSS->m_rThis) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Carpenter_WorkState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:;
        } else {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Carpenter_WalkToWorkSpotState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 5:;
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

f32 M03_M03_Carpenter_PickUpToolboxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_PickUpToolboxState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Carpenter_PickUpToolboxWhenNear_Frame M03_M03_Carpenter_PickUpToolboxWhenNear;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_PickUpToolboxState_run_Children;

f32 M03_M03_Carpenter_PickUpToolboxState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_PickUpToolboxState_run_Frame *frame;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter_PickUpToolboxState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_PickUpToolboxState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_PickUpToolboxState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->workTarget;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *)pFrame->m_pNextVariables)->alignRef = ((ScriptReference)pScriptVariables->workTarget);
        ((volatile M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *)pFrame->m_pNextVariables)->remarkHeavy = *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result & 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_PickUpToolboxWhenNear_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_PutDownHammerState;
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

f32 M03_M03_Carpenter_PutDownHammerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_PutDownHammerState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Carpenter_PutDownHammer_Frame M03_M03_Carpenter_PutDownHammer;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_PutDownHammerState_run_Children;

f32 M03_M03_Carpenter_PutDownHammerState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M03_M03_Carpenter_PutDownHammerState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Carpenter_PutDownHammerState_run_Frame *frame = (M03_M03_Carpenter_PutDownHammerState_run_Frame *)pFrame;
    const M03_M03_Carpenter_Variables *variables = pSS->m_pScriptVariables;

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
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = ((uptr)variables->workTarget);
        approach->followUp = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        uptr workObject = ((uptr)variables->workTarget);
        frame->approachResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M03_M03_Carpenter_PutDownHammer_Frame *)pFrame->m_pNextVariables)->object = workObject;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_PutDownHammer_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_DeliverToolboxState;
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

f32 M03_M03_Carpenter_PutDownToolboxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_PutDownToolboxState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Carpenter_PutDownToolbox_Frame M03_M03_Carpenter_PutDownToolbox;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_PutDownToolboxState_run_Children;

f32 M03_M03_Carpenter_PutDownToolboxState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Carpenter_PutDownToolboxState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Carpenter_PutDownToolboxState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_PutDownToolboxState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_PutDownToolboxState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->workTarget;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile M03_M03_Carpenter_PutDownToolbox_Frame *args = (volatile M03_M03_Carpenter_PutDownToolbox_Frame *)pFrame->m_pNextVariables;
            args->targetWaypoint = (const STATECONTROLLER *)pScriptVariables->workTarget;
            args->dropSpot = pScriptVariables->putDownSpot;
            args->carryAfterwards = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_PutDownToolbox_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_WalkToBenchState;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_NailGunState_run_Children;

f32 M03_M03_Carpenter_NailGunState_run(ScriptState *pSS) {
    s8 signedValue;
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_NailGunState_run_Frame *frame;
    volatile M03_M03_Carpenter_NailGunState_run_Frame *vframe;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *child;
    u16 animationClip;
    u32 nailTarget;
    v3 *direction;
    M03_M03_Carpenter_NailGunState_Variables *pStateVariables;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter_NailGunState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Carpenter_NailGunState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_NailGunState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_NailGunState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        nailTarget = pStateVariables->nailTarget;
        if (nailTarget != 0) {
            vframe->nailTarget = nailTarget;
            direction = (v3 *)&frame->directionX;
            ScriptImports.Zgeom__Getposdir(vframe->nailTarget, (v3 *)&frame->positionX, direction);
            ScriptImports.Math__Vneg(direction);
            vframe->directionY = 0;
            next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
            ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->clip = pScriptVariables->nailGunGetdownAnim;
            *(volatile s32 *)&next->pos.x = vframe->positionX;
            *(volatile s32 *)&next->pos.y = vframe->positionY;
            *(volatile s32 *)&next->pos.z = vframe->positionZ;
            *(volatile s32 *)&next->dir.x = vframe->directionX;
            *(volatile s32 *)&next->dir.y = vframe->directionY;
            *(volatile s32 *)&next->dir.z = vframe->directionZ;
            {
                volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next;
                vargs->blendOut = -1.0f;
                vargs->start = 0.0f;
                vargs->blendIn = -1.0f;
                vargs->blendInFrames = 1.0f;
                vargs->flags = 1;
            }
            *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 9:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_WorkState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        vframe->limit = 4;
        if (!(pScriptVariables->carpenterFlags & 4)) {
            vframe->limit = 1;
        }
        vframe->index = 0;
    case 3:
    case 7:
loop_check:
        if ((s8)vframe->index >= (s8)vframe->limit) {
            animationClip = pScriptVariables->nailGunGetupAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        signedValue = vframe->index;
        if (signedValue != 0) {
            animationClip = pScriptVariables->nailGunTakeStepAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 4:
        animationClip = pScriptVariables->nailGunLoopAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
    case 6:
        vframe->index = vframe->index + 1;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto loop_check;
    case 8:
        animationClip = pScriptVariables->nailGunGetupAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 10:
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

f32 M03_M03_Carpenter_WorkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_WorkState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_WorkState_run_Children;

f32 M03_M03_Carpenter_WorkState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CarpenterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, carpenterFlags)];
        union {
            ScriptFlagWord flags;
            struct {
                u8 flagsByte;
                s8 workStep;
            } fields;
        } work;
        u8 pad_294[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, firstWorkSpot) - SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, object2)];
        REF workPoint1;
        REF workPoint2;
        REF hammerItem;
        u8 pad_2A4[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, toolbox) - SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, hiddenItem)];
        REF toolboxItem;
    };
    struct WorkStateVars {
        volatile REF currentTarget;
    };
    struct WorkFrame {
        LocalVarEntry header;
        volatile s32 moveResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckCarpenterVars[sizeof(void *) != 4 || sizeof(struct CarpenterVars) == 0x2B4 ? 1 : -1];
    typedef char CheckWorkFrame[sizeof(void *) != 4 || sizeof(struct WorkFrame) == 0x18 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Carpenter_WorkState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct CarpenterVars *vars = (struct CarpenterVars *)pSS->m_pScriptVariables;
    struct WorkStateVars *stateVars = (struct WorkStateVars *)pSS->m_pStateVariables;
    struct WorkFrame *frame = (struct WorkFrame *)pFrame;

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
        if (ScriptImports.Item__Getowner(vars->toolboxItem) == pSS->m_rThis) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Carpenter_PutDownToolboxState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 2:;
        }
        if (vars->work.fields.workStep >= 3) {
            vars->work.fields.workStep = 1;
            if (ScriptImports.Item__Containweapons(vars->toolboxItem) != 0 || vars->work.flags.bits.b2) {
                vars->work.flags.bits.b2 = 1;
            } else {
                ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Carpenter_PickUpToolboxState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 3:
        if (ScriptImports.Item__Getowner(vars->hammerItem) != pSS->m_rThis) {
            vars->work.fields.workStep++;
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Carpenter_WalkToWorkSpotState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4: {
        REF target;
        if (vars->work.fields.workStep == 1) {
            stateVars->currentTarget = vars->workPoint1;
        } else {
            stateVars->currentTarget = vars->workPoint2;
        }
        target = stateVars->currentTarget;
        if (target != 0) {
            volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
            args->target = target;
            args->callback = NULL;
            args->moveFlags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 5:
            frame->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        }
        vars->work.fields.workStep++;
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Carpenter_NailGunState;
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

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M03_M03_Carpenter_root_enter_Children;

f32 M03_M03_Carpenter_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_root_enter_Frame *frame;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->startAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Start");
        pScriptVariables->stopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Stop");
        pScriptVariables->nailGunGetdownAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/NailGun_Getdown");
        pScriptVariables->nailGunGetupAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/NailGun_Getup");
        pScriptVariables->nailGunLoopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/NailGun_loop");
        pScriptVariables->nailGunTakeStepAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/NailGun_TakeStep");
        pScriptVariables->scratchHeadAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        pScriptVariables->lookAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookLeftRight");
        pScriptVariables->carryingItem = 1;
        pScriptVariables->flag290_1 = 0;
        if (pScriptVariables->toolbox != 0) {
            next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
            next->actor = pSS->m_rThis;
            next->item = pScriptVariables->toolbox;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
            return SC_CONTINUE;
        }
initialize_work_state:
        pScriptVariables->workStep = 1;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->toolboxHoldsWeapons = 0;
        pScriptVariables->idleState = &M03_M03_Carpenter_DeliverToolboxState;
        ScriptImports.Item__Setvisibletonpcs(pScriptVariables->hammerItem, 0);
        ScriptImports.Item__Setvisibletonpcs(pScriptVariables->hiddenItem, 0);
        break;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        goto initialize_work_state;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    M03_M03_Carpenter_PickUpHammer_Frame M03_M03_Carpenter_PickUpHammer;
} M03_M03_Carpenter_PickUpHammerWhenNear_Children;

f32 M03_M03_Carpenter_PickUpHammerWhenNear(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_PickUpHammerWhenNear_Frame *frame;
    volatile M03_M03_Carpenter_PickUpHammerWhenNear_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter_PickUpHammerWhenNear_Frame *)pFrame;
    vframe = (volatile M03_M03_Carpenter_PickUpHammerWhenNear_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_PickUpHammerWhenNear_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_PickUpHammerWhenNear_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->distancebetweenobjects = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, pScriptVariables->hammerItem);
        if (vframe->distancebetweenobjects < 150.0f) {
            ((volatile M03_M03_Carpenter_PickUpHammer_Frame *)pFrame->m_pNextVariables)->alignRef = vframe->workSpot;
            __ob_rt_call(pSS, pFrame, 2, &M03_M03_Carpenter_PickUpHammer_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_LookAroundTwiceAlternate_fc);
        return SC_CONTINUE;
    case 3:
        if (vframe->distancebetweenobjects < 400.0f) {
            {
                const M03_M03_Carpenter_Variables *variables = pScriptVariables;
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                arguments->target = variables->hammerItem;
                arguments->followUp = NULL;
                arguments->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 7, &M03_M03_Carpenter_WonderAboutToolboxFinal_fc);
        return SC_CONTINUE;
    case 4:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->hammerItem;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        vframe->turnResult = (vframe->turnResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M03_M03_Carpenter_PickUpHammer_Frame *)pFrame->m_pNextVariables)->alignRef = 0;
        __ob_rt_call(pSS, pFrame, 6, &M03_M03_Carpenter_PickUpHammer_fc);
        return SC_CONTINUE;
    case 2:
    case 6:
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    M03_M03_Carpenter_PickUpToolbox_Frame M03_M03_Carpenter_PickUpToolbox;
    M03_M03_Carpenter_RemarkToolboxIsHeavy_Frame M03_M03_Carpenter_RemarkToolboxIsHeavy;
    M03_M03_Carpenter_WonderAboutToolbox_Frame M03_M03_Carpenter_WonderAboutToolbox;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_PickUpToolboxWhenNear_Children;

f32 M03_M03_Carpenter_PickUpToolboxWhenNear(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *frame;
    volatile M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *)pFrame;
    vframe = (volatile M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_PickUpToolboxWhenNear_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_PickUpToolboxWhenNear_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->distancebetweenobjects = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, pScriptVariables->toolbox);
        if (vframe->distancebetweenobjects < 150.0f) {
            ((volatile M03_M03_Carpenter_PickUpToolbox_Frame *)pFrame->m_pNextVariables)->alignRef = vframe->alignRef;
            __ob_rt_call(pSS, pFrame, 2, &M03_M03_Carpenter_PickUpToolbox_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 5, &M03_M03_Carpenter_LookAroundTwice_fc);
        return SC_CONTINUE;
    case 2:
        if (!(vframe->remarkHeavy & 1)) {
            SF.SendScriptCommand(pScriptVariables->object2, MSG_evm03_cartentercometalktome, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 3:
        if (vframe->remarkHeavy & 1) {
            __ob_rt_call(pSS, pFrame, 4, &M03_M03_Carpenter_RemarkToolboxIsHeavy_fc);
            return SC_CONTINUE;
        }
        break;
    case 5:
        if (vframe->distancebetweenobjects < 400.0f) {
            {
                const M03_M03_Carpenter_Variables *variables = pScriptVariables;
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                arguments->target = variables->toolbox;
                arguments->followUp = NULL;
                arguments->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 11, &M03_M03_Carpenter_WonderAboutToolbox_fc);
        return SC_CONTINUE;
    case 6:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->toolbox;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 7:
        vframe->turnResult = (vframe->turnResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M03_M03_Carpenter_PickUpToolbox_Frame *)pFrame->m_pNextVariables)->alignRef = 0;
        __ob_rt_call(pSS, pFrame, 8, &M03_M03_Carpenter_PickUpToolbox_fc);
        return SC_CONTINUE;
    case 8:
        if (!(vframe->remarkHeavy & 1)) {
            SF.SendScriptCommand(pScriptVariables->object2, MSG_evm03_cartentercometalktome, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        }
    case 9:
        if (vframe->remarkHeavy & 1) {
            __ob_rt_call(pSS, pFrame, 10, &M03_M03_Carpenter_RemarkToolboxIsHeavy_fc);
            return SC_CONTINUE;
        }
        break;
    case 11:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_ShowToolboxState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    case 10:
    case 12:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_LookAroundTwiceAlternate(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->lookAnimation;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->lookAnimation;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_LookAroundTwice(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->lookAnimation;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->lookAnimation;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
    Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame Alllevels_Human_WalkToAndPickUpItemWithRightHand;
} M03_M03_Carpenter_PickUpHammer_Children;

f32 M03_M03_Carpenter_PickUpHammer(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CarpenterVars {
        u8 pad_000[0x2A0];
        REF hammerItem;
    };
    struct PickupToolFrame {
        LocalVarEntry header;
        volatile REF alignRef;
        volatile FlagBits8 pickupFlags;
        u8 pad_19[3];
        v3 alignDir;
        v3 alignPos;
        volatile REF targetCopy;
    };
    struct TurnDirArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        v3 direction;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF item;
    };
    typedef char CheckCarpenterVars[sizeof(void *) != 4 || sizeof(struct CarpenterVars) == 0x2A4 ? 1 : -1];
    typedef char CheckPickupToolFrame[sizeof(void *) != 4 || sizeof(struct PickupToolFrame) == 0x38 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Carpenter_PickUpHammer_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Carpenter_Variables *vars = pSS->m_pScriptVariables;
    struct PickupToolFrame *frame = (struct PickupToolFrame *)pFrame;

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
        if (ScriptImports.Item__Getowner(vars->hammerItem) != pSS->m_rThis) {
            if (frame->alignRef != 0) {
                frame->targetCopy = frame->alignRef;
                ScriptImports.Zgeom__Getposdir(frame->targetCopy, &frame->alignPos, &frame->alignDir);
                {
                    volatile struct TurnDirArgs *args = (volatile struct TurnDirArgs *)pFrame->m_pNextVariables;
                    args->direction = frame->alignDir;
                    args->turnFlags.b0 = 0;
                    ((struct TurnDirArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                }
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceDirection_fc);
                return SC_CONTINUE;
            case 2:
                frame->pickupFlags.b0 = ((const struct TurnDirArgs *)pFrame->m_pNextVariables)->finished.b0;
            }
            ((struct PickupItemArgs *)pFrame->m_pNextVariables)->item = vars->hammerItem;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc);
            return SC_CONTINUE;
        case 3:
            frame->pickupFlags.b1 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
    Alllevels_Human_WalkToAndPickUpItemWithLeftHand_Frame Alllevels_Human_WalkToAndPickUpItemWithLeftHand;
} M03_M03_Carpenter_PickUpToolbox_Children;

f32 M03_M03_Carpenter_PickUpToolbox(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CarpenterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, toolbox)];
        REF toolboxItem;
    };
    struct PickupToolFrame {
        LocalVarEntry header;
        volatile REF alignRef;
        volatile FlagBits8 pickupFlags;
        u8 pad_19[3];
        v3 alignDir;
        v3 alignPos;
        volatile REF targetCopy;
    };
    struct TurnDirArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        v3 direction;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF item;
    };
    typedef char CheckCarpenterVars[sizeof(void *) != 4 || sizeof(struct CarpenterVars) == 0x2B4 ? 1 : -1];
    typedef char CheckPickupToolFrame[sizeof(void *) != 4 || sizeof(struct PickupToolFrame) == 0x38 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Carpenter_PickUpToolbox_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct CarpenterVars *vars = (const struct CarpenterVars *)pSS->m_pScriptVariables;
    struct PickupToolFrame *frame = (struct PickupToolFrame *)pFrame;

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
        if (ScriptImports.Item__Getowner(vars->toolboxItem) != pSS->m_rThis) {
            if (frame->alignRef != 0) {
                frame->targetCopy = frame->alignRef;
                ScriptImports.Zgeom__Getposdir(frame->targetCopy, &frame->alignPos, &frame->alignDir);
                {
                    volatile struct TurnDirArgs *args = (volatile struct TurnDirArgs *)pFrame->m_pNextVariables;
                    args->direction = frame->alignDir;
                    args->turnFlags.b0 = 0;
                    ((struct TurnDirArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                }
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceDirection_fc);
                return SC_CONTINUE;
            case 2:
                frame->pickupFlags.b0 = ((const struct TurnDirArgs *)pFrame->m_pNextVariables)->finished.b0;
            }
            ((struct PickupItemArgs *)pFrame->m_pNextVariables)->item = vars->toolboxItem;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_WalkToAndPickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        case 3:
            frame->pickupFlags.b1 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaceRightHandItemDefaultAnimation_Frame Alllevels_Human_PlaceRightHandItemDefaultAnimation;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
} M03_M03_Carpenter_PutDownHammer_Children;

f32 M03_M03_Carpenter_PutDownHammer(ScriptState *pSS) {
    Alllevels_Human_TurnToFaceDirection_Frame *next;
    Alllevels_Human_TurnToFaceDirection_Frame *next2;
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_PutDownHammer_Frame *frame;
    volatile M03_M03_Carpenter_PutDownHammer_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter_PutDownHammer_Frame *)pFrame;
    vframe = (volatile M03_M03_Carpenter_PutDownHammer_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_PutDownHammer_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_PutDownHammer_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->hammerItem) == pSS->m_rThis) {
            vframe->objectCopy = vframe->object;
            ScriptImports.Zgeom__Getposdir(vframe->objectCopy, &frame->objectPosition, (v3 *)&frame->directionX);
            next2 = (Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables;
            *(volatile s32 *)&next2->direction.x = vframe->directionX;
            *(volatile s32 *)&next2->direction.y = vframe->directionY;
            *(volatile s32 *)&next2->direction.z = vframe->directionZ;
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next2)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next2)->quickTurnByte & 0xFE;
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceDirection_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        next = (Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables;
        vframe->turnResult = (vframe->turnResult & 0xFE) | (next->frameFlags & 1);
        ((Alllevels_Human_PlaceRightHandItemDefaultAnimation_Frame *)next)->crateTarget = pScriptVariables->hammerItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceRightHandItemDefaultAnimation_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
    M03_PutDownItemAtDropPoint_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
} M03_M03_Carpenter_PutDownToolbox_Children;

f32 M03_M03_Carpenter_PutDownToolbox(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 carryAfterwards : 1;
        u8 : 7;
        REF surface;
        uptr marker;
        u8 faced : 1;
        u8 : 7;
        v3 direction;
        v3 position;
        REF markerArgument;
    } PutDownFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 instant : 1;
        u8 : 7;
        f32 tolerance;
        v3 direction;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        u8 animate : 1;
        u8 : 7;
        REF item;
        REF surface;
    } PlaceItemArguments;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *variables;
    volatile PutDownFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    PutDownFrame *frameView = (PutDownFrame *)pFrame;
    frame = (volatile PutDownFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_PutDownToolbox_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_PutDownToolbox_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(variables->toolbox) == pSS->m_rThis) {
            frame->markerArgument = frame->marker;
            ScriptImports.Zgeom__Getposdir(frame->markerArgument, &frameView->position, &frameView->direction);
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->direction = frame->direction;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->instant = 0;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceDirection_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        frame->faced = ((const TurnArguments *)pFrame->m_pNextVariables)->turned;
        ((volatile PlaceItemArguments *)pFrame->m_pNextVariables)->item = variables->toolbox;
        ((volatile PlaceItemArguments *)pFrame->m_pNextVariables)->surface = frame->surface;
        ((volatile PlaceItemArguments *)pFrame->m_pNextVariables)->animate = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        return SC_CONTINUE;
    case 3:
        variables->carryingItem = frame->carryAfterwards;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_ShowToolboxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M03_M03_Carpenter_ShowToolboxState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_ShowToolboxState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_ShowToolboxWhenClose(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, pScriptVariables->toolbox) < 1000.0f)) {
            break;
        }
        ScriptImports.Zhm3Actor__Makeitemvisible(pSS->m_rThis, pScriptVariables->toolbox);
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Carpenter_ShowToolboxState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    struct CarpenterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, toolbox)];
        REF toolboxItem;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckCarpenterVars[sizeof(void *) != 4 || sizeof(struct CarpenterVars) == 0x2B4 ? 1 : -1];
    typedef char CheckStateChangeArgs[sizeof(void *) != 4 || sizeof(struct StateChangeArgs) == 0x20 ? 1 : -1];
    enum { CallFrameSize = sizeof(ScriptStateTransitionFrame) };

    const struct CarpenterVars *vars = (const struct CarpenterVars *)pSS->m_pScriptVariables;
    LocalVarEntry *next = SF.Alloc(CallFrameSize);
    REF itemRef;

    if (next == NULL) {
        ZDebugBreak();
    }
    itemRef = *(const REF *)pData;
    if (itemRef == vars->toolboxItem) {
        if (ScriptImports.Item__Getowner(itemRef) == Alllevels_Perceptionconverter_savedHitman) {
            ((struct StateChangeArgs *)next)->state = &M03_M03_Carpenter_ConfrontHitmanState;
            __ob_rt_call_state(pSS, next, 3, &__ob_rt_change_state);
        } else {
            ((struct StateChangeArgs *)next)->state = &M03_M03_Carpenter_FetchToolboxState;
            __ob_rt_call_state(pSS, next, 4, &__ob_rt_change_state);
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
            void (*process)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
            pSS->m_pMessageHandler = handler->m_pParentCreator;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(next);
}

void M03_M03_Carpenter_ShowToolboxState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M03_M03_Carpenter_ShowToolboxState_on_objectvisible(pSS, msg, pData);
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

f32 M03_M03_Carpenter_FetchToolboxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M03_M03_Carpenter_FetchToolboxState;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Carpenter_FetchToolboxState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    if (payload->subject != ((s32)((M03_M03_Carpenter_Variables *)pSS->m_pScriptVariables)->toolbox)) {
        M03_M03_Carpenter_ShowToolboxState_messages(pSS, msg, pData);
    }
}

void M03_M03_Carpenter_FetchToolboxState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M03_M03_Carpenter_FetchToolboxState_on_objectvisible(pSS, msg, pData);
        return;
    }
    M03_M03_Carpenter_ShowToolboxState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Carpenter_PickUpToolboxWhenNear_Frame M03_M03_Carpenter_PickUpToolboxWhenNear;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_FetchToolboxState_run_Children;

f32 M03_M03_Carpenter_FetchToolboxState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_FetchToolboxState_run_Frame *frame;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter_FetchToolboxState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_FetchToolboxState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_FetchToolboxState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->toolbox;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *)pFrame->m_pNextVariables)->alignRef = 0;
        ((volatile M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *)pFrame->m_pNextVariables)->remarkHeavy = *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result | 1;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_PickUpToolboxWhenNear_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_WorkState;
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

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_ShowToolboxState_run_Children;

f32 M03_M03_Carpenter_ShowToolboxState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CarpenterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, carpenterFlags)];
        ScriptFlagWord flags;
        u8 pad_294[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, lookAnimation) - SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, object2)];
        anim patrolAnim;
        u8 pad_2C6[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, importedRef2D4) - SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, nailGunGetdownAnim)];
        REF patrolList;
    };
    struct PatrolFrame {
        LocalVarEntry header;
        volatile u8 patrolIndex;
        volatile u8 patrolCount;
        u8 pad_16[2];
        volatile REF patrolPoint;
        s32 moveResult;
    };
    struct PlayGestureArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15;
        anim clip;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckCarpenterVars[sizeof(void *) != 4 || sizeof(struct CarpenterVars) == 0x2D8 ? 1 : -1];
    typedef char CheckPatrolFrame[sizeof(void *) != 4 || sizeof(struct PatrolFrame) == 0x20 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Carpenter_ShowToolboxState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct CarpenterVars *vars = (const struct CarpenterVars *)pSS->m_pScriptVariables;
    struct PatrolFrame *frame = (struct PatrolFrame *)pFrame;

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
        volatile struct PlayGestureArgs *args;
        frame->patrolCount = (u8)ScriptImports.Zlist__Getcount(vars->patrolList);
        args = (volatile struct PlayGestureArgs *)pFrame->m_pNextVariables;
        args->clip = vars->patrolAnim;
        args->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->patrolIndex = 0;
    case 3:
    case 6:
patrol_loop:
        if ((s8)frame->patrolIndex < (s8)frame->patrolCount) {
            if (vars->flags.bits.b0) {
                frame->patrolPoint = ScriptImports.Zlist__Getref(vars->patrolList, (s8)frame->patrolIndex);
            } else {
                frame->patrolPoint = ScriptImports.Zlist__Getref(
                    vars->patrolList, (s8)frame->patrolCount - (s8)frame->patrolIndex);
            }
            {
                volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
                args->target = frame->patrolPoint;
                args->callback = &M03_M03_Carpenter_ShowToolboxWhenClose_fc;
                args->moveFlags.b0 = 0;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 4:
            frame->moveResult = ((const struct MoveToArgs *)pFrame->m_pNextVariables)->result;
        case 5:
            frame->patrolIndex = frame->patrolIndex + 1;
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
            goto patrol_loop;
        }
    case 7:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Carpenter_WorkState;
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

f32 M03_M03_Carpenter_ConfrontHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_WorkState;
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_ConfrontHitmanState_destroy(ScriptState *pSS) {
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

void M03_M03_Carpenter_ConfrontHitmanState_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M03_M03_Carpenter_ConfrontHitmanState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;

    if (payload->subject != Alllevels_Perceptionconverter_savedHitman) {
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
}

void M03_M03_Carpenter_ConfrontHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    M03_M03_Carpenter_Variables *pScriptVariables = pSS->m_pScriptVariables;

    if ((payload->type != ePerceptionType_Sound_Distraction) || (payload->source != pScriptVariables->toolbox)) {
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
}

void M03_M03_Carpenter_ConfrontHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M03_M03_Carpenter_ConfrontHitmanState_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_perception:
        M03_M03_Carpenter_ConfrontHitmanState_on_perception(pSS, msg, pData);
        return;
    case MSG_itemwatch:
        M03_M03_Carpenter_ConfrontHitmanState_on_itemwatch(pSS, msg, pData);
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
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    M03_M03_Carpenter_PickUpToolbox_Frame M03_M03_Carpenter_PickUpToolbox;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_ConfrontHitmanState_run_Children;

f32 M03_M03_Carpenter_ConfrontHitmanState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CarpenterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, perception.level) - SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, approachSource)];
        s32 interestLevel;
        u8 pad_06C[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, toolbox) - SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, perception.dress)];
        REF toolboxItem;
    };
    struct ConfrontFrame {
        LocalVarEntry header;
        volatile FlagBits8 confrontFlags;
        u8 pad_15[3];
        s32 followResult;
        volatile f32 timeoutTime;
        s32 moveResult;
    };
    struct TurnToArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        uptr target;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct FollowArgs {
        LocalVarEntry header;
        s32 result;
        f32 minDist;
        f32 offsetDist;
        REF target;
        sptr mode;
    };
    struct ReportCrimeArgs {
        LocalVarEntry header;
        REF suspect;
        s32 extra;
        eInterestlevel interestLevel;
        s32 crimeType;
    };
    struct PickupToolArgs {
        LocalVarEntry header;
        REF alignRef;
    };
    struct ResetAlertArgs {
        LocalVarEntry header;
        s32 value;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckCarpenterVars[sizeof(void *) != 4 || sizeof(struct CarpenterVars) == 0x2B4 ? 1 : -1];
    typedef char CheckConfrontFrame[sizeof(void *) != 4 || sizeof(struct ConfrontFrame) == 0x24 ? 1 : -1];

    u16 frameSize = sizeof(M03_M03_Carpenter_ConfrontHitmanState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct CarpenterVars *vars = (struct CarpenterVars *)pSS->m_pScriptVariables;
    struct ConfrontFrame *frame = (struct ConfrontFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        REF owner = ScriptImports.Item__Getowner(vars->toolboxItem);
        if (owner == Alllevels_Perceptionconverter_savedHitman) {
            volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
            args->target = owner;
            args->turnFlags.b0 = 1;
            ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 2: {
            struct LookAtArgs *look = (struct LookAtArgs *)pFrame->m_pNextVariables;
            frame->confrontFlags.b0 = ((const struct TurnToArgs *)look)->finished.b0;
            look->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
        case 3:
            if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/AllLevels/Oneliners/French/Civilians/Audios/Suspicious/All_F_C_A_Sus_01C");
            }
            {
                volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
                args->mode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 4:;
        }
        frame->timeoutTime = ScriptImports.Engine__Gettime() + 10.0f;
    }
    case 5:
    case 6:
confront_loop:
        if (ScriptImports.Item__Getowner(vars->toolboxItem) == Alllevels_Perceptionconverter_savedHitman) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            if (300.0f < ScriptImports.Scene__Getdistancebetweenobjects(
                             pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
                volatile struct FollowArgs *args = (volatile struct FollowArgs *)pFrame->m_pNextVariables;
                args->target = Alllevels_Perceptionconverter_savedHitman;
                args->offsetDist = -150.0f;
                args->mode = 0;
                args->minDist = 20.0f;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_FollowObjectRunning_fc);
                return SC_CONTINUE;
            case 8:
                frame->followResult = ((const struct FollowArgs *)pFrame->m_pNextVariables)->result;
            }
            if (frame->timeoutTime < ScriptImports.Engine__Gettime()) {
                volatile struct ReportCrimeArgs *args = (volatile struct ReportCrimeArgs *)pFrame->m_pNextVariables;
                pSS->m_Flags |= SC_KEEP_RUNNING;
                vars->returnState = &M03_M03_Carpenter_ShowToolboxState;
                args->crimeType = 15;
                args->interestLevel = eInterestlevel_Threatening;
                args->suspect = Alllevels_Perceptionconverter_savedHitman;
                args->extra = 0;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_StorePerception_fc);
                return SC_CONTINUE;
            case 9:
                ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Human_HideFromThreatState;
                __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 10:
                pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
            }
            if (frame->confrontFlags.b1) {
                volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
                args->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 11:;
            } else {
                volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_AI_Deny_Access_02;
                args->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 12:;
            }
            frame->confrontFlags.b1 = !frame->confrontFlags.b1;
            goto confront_loop;
        }
    case 13: {
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        args->target = vars->toolboxItem;
        args->callback = NULL;
        args->moveFlags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 14: {
        struct PickupToolArgs *args = (struct PickupToolArgs *)pFrame->m_pNextVariables;
        frame->moveResult = ((const struct MoveToArgs *)args)->result;
        args->alignRef = 0;
        __ob_rt_call(pSS, pFrame, 15, &M03_M03_Carpenter_PickUpToolbox_fc);
        return SC_CONTINUE;
    }
    case 15:
        vars->interestLevel = 0;
        ((struct ResetAlertArgs *)pFrame->m_pNextVariables)->value = 0;
        __ob_rt_call(pSS, pFrame, 16, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 16:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Carpenter_WorkState;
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

void M03_M03_Carpenter_Imports(ScriptState *pSS) {
    M03_M03_Carpenter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->state13NextState, sizeof(pScriptVariables->state13NextState));
    SF.Input(&pScriptVariables->workTarget, sizeof(pScriptVariables->workTarget));
    SF.Input(&pScriptVariables->deliverSpot, sizeof(pScriptVariables->deliverSpot));
    SF.Input(&pScriptVariables->putDownSpot, sizeof(pScriptVariables->putDownSpot));
    SF.Input(&pScriptVariables->importedRef2AC, sizeof(pScriptVariables->importedRef2AC));
    SF.Input(&pScriptVariables->state14NextState, sizeof(pScriptVariables->state14NextState));
    SF.Input(&pScriptVariables->toolbox, sizeof(pScriptVariables->toolbox));
    SF.Input(&pScriptVariables->hammerItem, sizeof(pScriptVariables->hammerItem));
    SF.Input(&pScriptVariables->hiddenItem, sizeof(pScriptVariables->hiddenItem));
    SF.Input(&pScriptVariables->object2, sizeof(pScriptVariables->object2));
    SF.Input(&pScriptVariables->firstWorkSpot, sizeof(pScriptVariables->firstWorkSpot));
    SF.Input(&pScriptVariables->secondWorkSpot, sizeof(pScriptVariables->secondWorkSpot));
    SF.Input(&pScriptVariables->importedRef2D4, sizeof(pScriptVariables->importedRef2D4));
}

f32 M03_M03_Carpenter_WalkToToolboxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_WalkToToolboxState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Carpenter_PickUpToolboxWhenNear_Frame M03_M03_Carpenter_PickUpToolboxWhenNear;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_WalkToToolboxState_run_Children;

f32 M03_M03_Carpenter_WalkToToolboxState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_WalkToToolboxState_run_Frame *frame;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter_WalkToToolboxState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_WalkToToolboxState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_WalkToToolboxState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state13NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *)pFrame->m_pNextVariables)->alignRef = ((ScriptReference)pScriptVariables->state13NextState);
        ((volatile M03_M03_Carpenter_PickUpToolboxWhenNear_Frame *)pFrame->m_pNextVariables)->remarkHeavy = *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result | 1;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_PickUpToolboxWhenNear_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

f32 M03_M03_Carpenter_ToolboxWorkAnimationState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_WalkToToolboxState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_ToolboxWorkAnimationState_run_Children;

f32 M03_M03_Carpenter_ToolboxWorkAnimationState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Carpenter_ToolboxWorkAnimationState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 clip;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Carpenter_ToolboxWorkAnimationState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_ToolboxWorkAnimationState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_ToolboxWorkAnimationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(volatile u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = (u16)Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 1.5f;
    case 3: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state14NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        vframe->result = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        vframe->counter = 0;
    case 5:
    case 8:
loop_check:
        if ((s8)vframe->counter >= 0xA) {
            clip = pScriptVariables->stopAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = clip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        clip = pScriptVariables->startAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
    case 7:
        vframe->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
        goto loop_check;
    case 9:
        clip = pScriptVariables->stopAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 10:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_WalkToToolboxState;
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

f32 M03_M03_Carpenter_DeliverToolboxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_DeliverToolboxState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Carpenter_PutDownToolbox_Frame M03_M03_Carpenter_PutDownToolbox;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_DeliverToolboxState_run_Children;

f32 M03_M03_Carpenter_DeliverToolboxState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Carpenter_DeliverToolboxState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Carpenter_DeliverToolboxState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter_DeliverToolboxState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter_DeliverToolboxState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state13NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile M03_M03_Carpenter_PutDownToolbox_Frame *args = (volatile M03_M03_Carpenter_PutDownToolbox_Frame *)pFrame->m_pNextVariables;
            args->targetWaypoint = (const STATECONTROLLER *)pScriptVariables->state13NextState;
            args->dropSpot = pScriptVariables->deliverSpot;
            args->carryAfterwards = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_PutDownToolbox_fc);
        return SC_CONTINUE;
    case 3:
        vframe->distancebetweenobjects = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, pScriptVariables->object2);
        if (vframe->distancebetweenobjects < 300.0f) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_ToiletChatState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter_ToolboxWorkAnimationState;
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

f32 M03_M03_Carpenter_ToiletChatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter_ToiletChatState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter_ToiletChatState_run_Children;

f32 M03_M03_Carpenter_ToiletChatState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { MoveResult_None = 0 } MoveResult;
    struct CarpenterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, idleState)];
        const STATECONTROLLER *returnState;
        uptr pad_02C;
        u8 pad_02CTail[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, carpenterFlags) - SC_MEMBER_END(M03_M03_Carpenter_Variables, approachSource)];
        ScriptFlagWord flags;
        REF wardrobeGuy;
        u8 pad_298[SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, state13NextState) - SC_MEMBER_OFFSET(M03_M03_Carpenter_Variables, firstWorkSpot)];
        REF toiletSpot;
    };
    struct ToiletChatFrame {
        LocalVarEntry header;
        volatile FlagBits8 chatFlags;
        u8 pad_15[3];
        s32 speechResult;
        volatile f32 distToGuy;
        MoveResult moveResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        MoveResult result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct TurnToArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        uptr target;
    };
    struct ToiletDialogArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 dialogFlags;
        u8 pad_16[2];
        const char *dialogPrefix;
        const char *speakerName;
        const char *partnerName;
        REF partnerState;
    };
    struct SetStanceArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct SpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckCarpenterVars[sizeof(void *) != 4 || sizeof(struct CarpenterVars) == 0x2BC ? 1 : -1];
    typedef char CheckToiletChatFrame[sizeof(void *) != 4 || sizeof(struct ToiletChatFrame) == 0x24 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Carpenter_ToiletChatState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct CarpenterVars *vars = (struct CarpenterVars *)pSS->m_pScriptVariables;
    struct ToiletChatFrame *frame = (struct ToiletChatFrame *)pFrame;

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
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        args->target = vars->toiletSpot;
        args->callback = NULL;
        args->moveFlags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((const struct MoveToArgs *)pFrame->m_pNextVariables)->result;
        frame->distToGuy = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->wardrobeGuy);
        if (frame->distToGuy < 300.0f) {
            volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
            args->target = vars->wardrobeGuy;
            args->turnFlags.b0 = 0;
            ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 3:
            frame->chatFlags.b0 = ((const struct TurnToArgs *)pFrame->m_pNextVariables)->finished.b0;
            vars->returnState = &M03_M03_Carpenter_ToolboxWorkAnimationState;
            if (!vars->flags.bits.b1) {
                struct ToiletDialogArgs *args;
                vars->flags.bits.b1 = 1;
                args = (struct ToiletDialogArgs *)pFrame->m_pNextVariables;
                args->dialogPrefix = "/M03/Dialogue/CarpenterWardrobeGuyToilet/M03_CWGT_";
                args->partnerState = SF.FindScriptStateByRef(vars->wardrobeGuy, "alllevels.human");
                {
                    struct ToiletDialogArgs *rest = (struct ToiletDialogArgs *)pFrame->m_pNextVariables;
                    rest->speakerName = "Carpenter";
                    rest->partnerName = "OpWork";
                    rest->dialogFlags.b0 = 1;
                }
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
                return SC_CONTINUE;
            case 4:
                frame->chatFlags.b1 = ((const struct ToiletDialogArgs *)pFrame->m_pNextVariables)->result.b0;
            } else {
                vars->flags.bits.b1 = 0;
                {
                    volatile struct SetStanceArgs *args = (volatile struct SetStanceArgs *)pFrame->m_pNextVariables;
                    {
                        volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
                        vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
                        vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
                    }
                }
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
                return SC_CONTINUE;
            case 5:
                ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M03/Oneliners/CarpenterRandomIdles/M03_CRI_03Carpenter";
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 6:
                frame->speechResult = ((const volatile struct SpeechArgs *)pFrame->m_pNextVariables)->result;
                SF.SendScriptCommand(vars->wardrobeGuy, MSG_evm03pissoneliner, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 7)) {
                    return 0.0f;
                }
            case 7:
                pFrame->m_lFunctionIndex = 8;
                return 3.0f;
            case 8:
                if (vars->returnState != NULL) {
                    ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = vars->returnState;
                    __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
                    return SC_CONTINUE;
                case 9:;
                }
            }
        }
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Carpenter_WalkToToolboxState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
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

void M03_M03_Carpenter_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_itemwatch_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->actor == pScriptVariables->toolbox) && (payload->item == 0) && ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) && ((ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) || (ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, pScriptVariables->toolbox) < 150.0f))) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Carpenter_ConfrontHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Carpenter_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);
    M03_M03_Carpenter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->subject == Alllevels_Perceptionconverter_savedHitman) && (ScriptImports.Item__Getowner(pScriptVariables->toolbox) == Alllevels_Perceptionconverter_savedHitman) && ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Carpenter_ConfrontHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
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

void M03_M03_Carpenter_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (payload->event == 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Carpenter_PutDownToolboxState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M03_M03_Carpenter_RemarkToolboxIsHeavy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Carpenter_RemarkToolboxIsHeavy_Frame *vframe;
    M03_M03_Carpenter_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Carpenter_RemarkToolboxIsHeavy_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Containweapons(variables->toolbox)) {
            variables->toolboxHoldsWeapons = 1;
            vframe->roll = 2.0f * ScriptImports.Engine__Random();
            if (vframe->roll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/CarpenterToolboxIsHeavy/M03_CTIH_01Carpenter");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/CarpenterToolboxIsHeavy/M03_CTIH_02Carpenter");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_WonderAboutToolboxFinal(ScriptState *pSS) {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Carpenter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/CarpenterWondersToolbox/M03_CWT_03Carpenter");
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = (u16)pScriptVariables->lookAnimation;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpenter_WonderAboutToolbox(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 padding;
        anim clip;
    } UpperBodyArguments;
    LocalVarEntry *pFrame;
    volatile M03_M03_Carpenter_WonderAboutToolbox_Frame *vframe;
    M03_M03_Carpenter_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Carpenter_WonderAboutToolbox_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vframe->roll = ScriptImports.Engine__Random() * 3.0f;
        if (vframe->roll < 2.0f) {
            if (vframe->roll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/CarpenterWondersToolbox/M03_CWT_01Carpenter");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/CarpenterWondersToolbox/M03_CWT_02Carpenter");
            }
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/CarpenterWondersToolbox/M03_CWT_03Carpenter");
        }
        ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->clip = variables->lookAnimation;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Carpenter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M03_M03_Carpenter_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M03_M03_Carpenter_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_itemwatch:
        M03_M03_Carpenter_on_itemwatch(pSS, msg, pData);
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

f32 M03_M03_Carpenter_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M03_M03_Carpenter_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter_root_enter_fc);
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

void M03_M03_Carpenter_StaticImports(ScriptState *pSS) {
}

void M03_M03_Carpenter_Initialize(void) {
}

void M03_M03_Carpenter_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Carpenter_UnpackStaticResources(ScriptState *pSS) {
}
