#include "openblood/decompiled.h"
#include "payloads.h"
#include "M10_M10_Armed_Room.h"
#include "Alllevels/Armed.h"
#include "module-support.h"
#include "M10_M10_Afrikaaner.h"

typedef struct {
    LocalVarEntry header;
    u8 itemincontainer2;
    u8 unknown15[3];
    u32 itemincontainer;
} M10_M10_Afrikaaner_GetBombFromSuitcase_Frame;
typedef char check_m10_m10_afrikaaner_getbombfromsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_GetBombFromSuitcase_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 itemResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 itemResultFlagsPad[3];
    u32 itemincontainer;
    s16 anim;
    s16 anim2;
} M10_M10_Afrikaaner_InspectSuitcase_Frame;
typedef char check_m10_m10_afrikaaner_inspectsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_InspectSuitcase_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    union {
        u32 carryFlags;
        struct {
            u8 isCarrying : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u32 owner;
} M10_M10_Afrikaaner_IsCarryingHandItem_Frame;
typedef char check_m10_m10_afrikaaner_iscarryinghanditem_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_IsCarryingHandItem_Frame) == 0x20) ? 1 : -1];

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
    union {
        u32 carryFlags;
        struct {
            u8 isCarrying : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u32 owner;
} M10_M10_Afrikaaner_IsCarryingSuitcase_Frame;
typedef char check_m10_m10_afrikaaner_iscarryingsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_IsCarryingSuitcase_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 inside;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Afrikaaner_IsObjectInsideBox_Frame;
typedef char check_m10_m10_afrikaaner_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 itemFlags;
    u8 unknown15[3];
    s32 pickUpFrame;
    f32 standDistance;
    f32 standDepth;
    u8 unknown24[4];
    v3 standDirection;
    v3 standPosition;
    f32 x;
    f32 y;
    f32 z;
    f32 x2;
    f32 y2;
    f32 z2;
    REF item;
} M10_M10_Afrikaaner_PickUpSuitcase_Frame;
typedef char check_m10_m10_afrikaaner_pickupsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_PickUpSuitcase_Frame) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 putDown : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 putDownFrame;
    f32 forwardOffset;
    f32 heightOffset;
    f32 x;
    f32 y;
    f32 z;
    f32 x2;
    f32 y2;
    f32 z2;
    REF item;
    f32 x3;
    f32 y3;
    f32 z3;
    f32 x4;
    f32 y4;
    f32 z4;
} M10_M10_Afrikaaner_PutDownSuitcase_Frame;
typedef char check_m10_m10_afrikaaner_putdownsuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_PutDownSuitcase_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minVal;
    s32 maxVal;
    s32 randomValue;
} M10_M10_Afrikaaner_RandomIntInRange_Frame;
typedef char check_m10_m10_afrikaaner_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14;
    u8 unknown15[3];
    union {
        u32 callFlags;
        struct {
            u8 pickedUp : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF owner;
    u8 unknown20[4];
} M10_M10_Afrikaaner_RecoverSuitcase_Frame;
typedef char check_m10_m10_afrikaaner_recoversuitcase_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_RecoverSuitcase_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 startResult;
    s32 endResult;
} M10_M10_Afrikaaner_WalkRoute_Frame;
typedef char check_m10_m10_afrikaaner_walkroute_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_WalkRoute_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *walkResult;
} M10_M10_Afrikaaner_WalkToSeatState_run_Frame;
typedef char check_m10_m10_afrikaaner_walktoseatstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_WalkToSeatState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 carryResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 carryResultFlagsPad[3];
    s32 walkResult;
} M10_M10_Afrikaaner_InspectSuitcaseState_run_Frame;
typedef char check_m10_m10_afrikaaner_inspectsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_InspectSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitFlags;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Afrikaaner_SitDownState_run_Frame;
typedef char check_m10_m10_afrikaaner_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_SitDownState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actionFlags;
    u8 unknown15[3];
    s32 walkResult;
} M10_M10_Afrikaaner_PutDownSuitcaseState_run_Frame;
typedef char check_m10_m10_afrikaaner_putdownsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_PutDownSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actionFlags;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Afrikaaner_PickUpHandItemState_run_Frame;
typedef char check_m10_m10_afrikaaner_pickuphanditemstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_PickUpHandItemState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[8];
} M10_M10_Afrikaaner_SearchSuitcaseState_run_Frame;
typedef char check_m10_m10_afrikaaner_searchsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_SearchSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 pickupRes : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M10_M10_Afrikaaner_DrinkChampagneState_run_Frame;
typedef char check_m10_m10_afrikaaner_drinkchampagnestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_DrinkChampagneState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M10_M10_Afrikaaner_OrderDrinkState_run_Frame;
typedef char check_m10_m10_afrikaaner_orderdrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_OrderDrinkState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 insideArea : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)walkResult;
} M10_M10_Afrikaaner_WalkToSuitcaseState_run_Frame;
typedef char check_m10_m10_afrikaaner_walktosuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_WalkToSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turn1Res : 1;
            u8 turn2Res : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 step;
} M10_M10_Afrikaaner_FlirtWithGuestState_run_Frame;
typedef char check_m10_m10_afrikaaner_flirtwithgueststate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_FlirtWithGuestState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M10_M10_Afrikaaner_ReactToPerceptionState_run_Frame;
typedef char check_m10_m10_afrikaaner_reacttoperceptionstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_ReactToPerceptionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M10_M10_Afrikaaner_WaitForSheikState_run_Frame;
typedef char check_m10_m10_afrikaaner_waitforsheikstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_WaitForSheikState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 suitcaseInPlace : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[12];
} M10_M10_Afrikaaner_WaitingRoutineState_run_Frame;
typedef char check_m10_m10_afrikaaner_waitingroutinestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_WaitingRoutineState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 holdsSuitcase : 1;
            u8 gotSuitcase : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M10_M10_Afrikaaner_PickUpSuitcaseState_run_Frame;
typedef char check_m10_m10_afrikaaner_pickupsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_PickUpSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 holdsSuitcase : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M10_M10_Afrikaaner_LeaveRestroomState_run_Frame;
typedef char check_m10_m10_afrikaaner_leaverestroomstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_LeaveRestroomState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 suitcaseInPlace : 1;
            u16 restroomFree : 1;
            u16 : 14;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M10_M10_Afrikaaner_UseRestroomState_run_Frame;
typedef char check_m10_m10_afrikaaner_userestroomstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_UseRestroomState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 holdsSuitcase : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M10_M10_Afrikaaner_DeliverSuitcaseState_run_Frame;
typedef char check_m10_m10_afrikaaner_deliversuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_DeliverSuitcaseState_run_Frame) == 0x18) ? 1 : -1];

extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
extern const STATECONTROLLER Alllevels_Armed_InterestResponseState;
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
extern const STATECONTROLLER Alllevels_Civilian_RunToDisturbanceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Civilian_KeyholeReactionState;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToVisibleBody_fc;
extern const STATECONTROLLER Alllevels_Civilian_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F175_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingPerception_fc;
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
extern const STATECONTROLLER Alllevels_Civilian_ProtectDoorState;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_DrawWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeEnded_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER M10_M10_Armed_Room_root_enter_fc;
extern const FUNCTIONCONTROLLER M10_M10_Armed_Room_IsObjectInArea_fc;
extern const SCRIPTCREATOR __ob_script_M10_M10_Armed_Room;
extern const STATECONTROLLER M10_M10_Armed_Room_root;
void M10_M10_Armed_Room_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WaitForSheikState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_WaitForSheikState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WaitingRoutineState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_WaitingRoutineState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_StartWaitingRoutineState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_StartWaitingRoutineState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_IsCarryingHandItem_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_RecoverSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_InspectSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PickUpSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_PickUpSuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_LeaveRestroomState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_LeaveRestroomState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_UseRestroomState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_UseRestroomState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_DeliverSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_DeliverSuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WaitForSeatCommandState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_WaitForSeatCommandState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WalkToSeatState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_WalkToSeatState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_InspectSuitcaseState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_InspectSuitcaseState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_InspectSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_InspectSuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_ArrivalState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_ArrivalState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_SitDownState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_SitDownState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_CarrySuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_CarrySuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PutDownSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_PutDownSuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PickUpHandItemState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_PickUpHandItemState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_SearchSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_SearchSuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WalkRoute_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_SaveHandItemState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_SaveHandItemState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_IsCarryingSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_IsContainerSuspicious_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_GetBombFromSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_BarVisitState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_DrinkChampagneState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_DrinkChampagneState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_DrinkChampagneState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_DrinkChampagneState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_OrderDrinkState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_OrderDrinkState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_BarIdleState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_BarIdleState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WalkToSuitcaseState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_WalkToSuitcaseState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WalkRestroomRouteState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_WalkRestroomRouteState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_FlirtWithGuestState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_FlirtWithGuestState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_FlirtWithGuestState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_BarVisitState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_BarVisitState;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PickUpSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PutDownSuitcase_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_root_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_root;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_SetIdleState_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_ReactToPerceptionState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_ReactToPerceptionState_run_fc;
const STATECONTROLLER M10_M10_Afrikaaner_ReactToPerceptionState;
f32 M10_M10_Afrikaaner_WaitForSheikState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_WaitingRoutineState_run(ScriptState *pSS);
void M10_M10_Afrikaaner_WaitForSheikState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_WaitForSheikState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Afrikaaner_StartWaitingRoutineState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_IsCarryingHandItem(ScriptState *pSS);
f32 M10_M10_Afrikaaner_RecoverSuitcase(ScriptState *pSS);
f32 M10_M10_Afrikaaner_InspectSuitcase(ScriptState *pSS);
void M10_M10_Afrikaaner_PickUpSuitcaseState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_PickUpSuitcaseState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Afrikaaner_PickUpSuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_LeaveRestroomState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_UseRestroomState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_DeliverSuitcaseState_run(ScriptState *pSS);
void M10_M10_Afrikaaner_WaitForSeatCommandState_on_evm10_gotoseat(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_WaitForSeatCommandState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Afrikaaner_WaitForSeatCommandState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_WalkToSeatState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_InspectSuitcaseState_enter(ScriptState *pSS);
f32 M10_M10_Afrikaaner_InspectSuitcaseState_destroy(ScriptState *pSS);
f32 M10_M10_Afrikaaner_InspectSuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_ArrivalState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_SitDownState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_CarrySuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_PutDownSuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_PickUpHandItemState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_root_enter(ScriptState *pSS);
f32 M10_M10_Afrikaaner_SearchSuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_WalkRoute(ScriptState *pSS);
void M10_M10_Afrikaaner_Imports(ScriptState *pSS);
f32 M10_M10_Afrikaaner_SaveHandItemState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Afrikaaner_IsCarryingSuitcase(ScriptState *pSS);
f32 M10_M10_Afrikaaner_IsObjectInsideBox(ScriptState *pSS);
f32 M10_M10_Afrikaaner_IsContainerSuspicious(ScriptState *pSS);
f32 M10_M10_Afrikaaner_GetBombFromSuitcase(ScriptState *pSS);
f32 M10_M10_Afrikaaner_BarVisitState_enter(ScriptState *pSS);
f32 M10_M10_Afrikaaner_DrinkChampagneState_enter(ScriptState *pSS);
f32 M10_M10_Afrikaaner_DrinkChampagneState_destroy(ScriptState *pSS);
f32 M10_M10_Afrikaaner_DrinkChampagneState_run(ScriptState *pSS);
void M10_M10_Afrikaaner_OrderDrinkState_on_evm10_drinkserved(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_OrderDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Afrikaaner_OrderDrinkState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_BarIdleState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_WalkToSuitcaseState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_WalkRestroomRouteState_run(ScriptState *pSS);
f32 M10_M10_Afrikaaner_FlirtWithGuestState_destroy(ScriptState *pSS);
f32 M10_M10_Afrikaaner_FlirtWithGuestState_run(ScriptState *pSS);
void M10_M10_Afrikaaner_DrinkChampagneState_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_DrinkChampagneState_on_evm10_sheikarrivalimminent(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_DrinkChampagneState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_DrinkChampagneState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Afrikaaner_BarVisitState_run(ScriptState *pSS);
void M10_M10_Afrikaaner_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_on_evm10_dna_ok(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_on_evm10_sheikarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Afrikaaner_PickUpSuitcase(ScriptState *pSS);
f32 M10_M10_Afrikaaner_PutDownSuitcase(ScriptState *pSS);
f32 M10_M10_Afrikaaner_root_run(ScriptState *pSS);
void M10_M10_Afrikaaner_StaticImports(ScriptState *pSS);
void M10_M10_Afrikaaner_Initialize(void);
f32 M10_M10_Afrikaaner_SetIdleState(ScriptState *pSS);
f32 M10_M10_Afrikaaner_ReactToPerceptionState_enter(ScriptState *pSS);
void M10_M10_Afrikaaner_ReactToPerceptionState_on_evm10_dna_ok(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_ReactToPerceptionState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Afrikaaner_ReactToPerceptionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Afrikaaner_ReactToPerceptionState_run(ScriptState *pSS);
void M10_M10_Afrikaaner_UnpackResources(ScriptState *pSS);
void M10_M10_Afrikaaner_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Afrikaaner_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &M10_M10_Afrikaaner_IsContainerSuspicious_fc,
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
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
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
    &Alllevels_Armed_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc,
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
    &Alllevels_Armed_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Armed_SetThreatAndObjectResponseStates_fc,
    &Alllevels_Armed_AfterInterestResponse_fc,
    &M10_M10_Afrikaaner_IsObjectInsideBox_fc,
    &M10_M10_Afrikaaner_IsCarryingSuitcase_fc,
    &M10_M10_Afrikaaner_PickUpSuitcase_fc,
    &M10_M10_Afrikaaner_GetBombFromSuitcase_fc,
    &M10_M10_Afrikaaner_IsCarryingHandItem_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Afrikaaner_virtual_states[] = {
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
    &Alllevels_Armed_PickUpDroppedWeaponState,
    &Alllevels_Armed_FightFromCoverState,
    &M10_M10_Afrikaaner_ReactToPerceptionState,
    &M10_M10_Afrikaaner_BarVisitState,
    &M10_M10_Afrikaaner_CarrySuitcaseState,
};
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WaitForSheikState_run_fc = { M10_M10_Afrikaaner_WaitForSheikState_run, sizeof(M10_M10_Afrikaaner_WaitForSheikState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_WaitForSheikState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WaitingRoutineState_run_fc = { M10_M10_Afrikaaner_WaitingRoutineState_run, sizeof(M10_M10_Afrikaaner_WaitingRoutineState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_WaitingRoutineState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_StartWaitingRoutineState_run_fc = { M10_M10_Afrikaaner_StartWaitingRoutineState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_IsCarryingHandItem_fc = { M10_M10_Afrikaaner_IsCarryingHandItem, sizeof(M10_M10_Afrikaaner_IsCarryingHandItem_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_IsCarryingHandItem_Frame, carryFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_RecoverSuitcase_fc = { M10_M10_Afrikaaner_RecoverSuitcase, sizeof(M10_M10_Afrikaaner_RecoverSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_RecoverSuitcase_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_InspectSuitcase_fc = { M10_M10_Afrikaaner_InspectSuitcase, sizeof(M10_M10_Afrikaaner_InspectSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_InspectSuitcase_Frame, itemResultFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PickUpSuitcaseState_run_fc = { M10_M10_Afrikaaner_PickUpSuitcaseState_run, sizeof(M10_M10_Afrikaaner_PickUpSuitcaseState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_PickUpSuitcaseState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_LeaveRestroomState_run_fc = { M10_M10_Afrikaaner_LeaveRestroomState_run, sizeof(M10_M10_Afrikaaner_LeaveRestroomState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_LeaveRestroomState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_UseRestroomState_run_fc = { M10_M10_Afrikaaner_UseRestroomState_run, sizeof(M10_M10_Afrikaaner_UseRestroomState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_UseRestroomState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_DeliverSuitcaseState_run_fc = { M10_M10_Afrikaaner_DeliverSuitcaseState_run, sizeof(M10_M10_Afrikaaner_DeliverSuitcaseState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_DeliverSuitcaseState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WaitForSeatCommandState_run_fc = { M10_M10_Afrikaaner_WaitForSeatCommandState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WalkToSeatState_run_fc = { M10_M10_Afrikaaner_WalkToSeatState_run, sizeof(M10_M10_Afrikaaner_WalkToSeatState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_WalkToSeatState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_InspectSuitcaseState_enter_fc = { M10_M10_Afrikaaner_InspectSuitcaseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_InspectSuitcaseState_destroy_fc = { M10_M10_Afrikaaner_InspectSuitcaseState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_InspectSuitcaseState_run_fc = { M10_M10_Afrikaaner_InspectSuitcaseState_run, sizeof(M10_M10_Afrikaaner_InspectSuitcaseState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_InspectSuitcaseState_run_Frame, carryResultFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_ArrivalState_run_fc = { M10_M10_Afrikaaner_ArrivalState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_SitDownState_run_fc = { M10_M10_Afrikaaner_SitDownState_run, sizeof(M10_M10_Afrikaaner_SitDownState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_SitDownState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_CarrySuitcaseState_run_fc = { M10_M10_Afrikaaner_CarrySuitcaseState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PutDownSuitcaseState_run_fc = { M10_M10_Afrikaaner_PutDownSuitcaseState_run, sizeof(M10_M10_Afrikaaner_PutDownSuitcaseState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_PutDownSuitcaseState_run_Frame, actionFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PickUpHandItemState_run_fc = { M10_M10_Afrikaaner_PickUpHandItemState_run, sizeof(M10_M10_Afrikaaner_PickUpHandItemState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_PickUpHandItemState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_root_enter_fc = { M10_M10_Afrikaaner_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_SearchSuitcaseState_run_fc = { M10_M10_Afrikaaner_SearchSuitcaseState_run, sizeof(M10_M10_Afrikaaner_SearchSuitcaseState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_SearchSuitcaseState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WalkRoute_fc = { M10_M10_Afrikaaner_WalkRoute, sizeof(M10_M10_Afrikaaner_WalkRoute_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_WalkRoute_Frame, startResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_SaveHandItemState_run_fc = { M10_M10_Afrikaaner_SaveHandItemState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_RandomIntInRange_fc = { M10_M10_Afrikaaner_RandomIntInRange, sizeof(M10_M10_Afrikaaner_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_IsCarryingSuitcase_fc = { M10_M10_Afrikaaner_IsCarryingSuitcase, sizeof(M10_M10_Afrikaaner_IsCarryingSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_IsCarryingSuitcase_Frame, carryFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_IsObjectInsideBox_fc = { M10_M10_Afrikaaner_IsObjectInsideBox, sizeof(M10_M10_Afrikaaner_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_IsObjectInsideBox_Frame, objectPosition), 0 };
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ISCONTAINERSUSPICIOUS_ARGUMENTS
} M10_M10_Afrikaaner_IsContainerSuspicious_Frame;
typedef char check_m10_m10_afrikaaner_iscontainersuspicious_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_IsContainerSuspicious_Frame) == 0x1c) ? 1 : -1];

const FUNCTIONCONTROLLER M10_M10_Afrikaaner_IsContainerSuspicious_fc = { M10_M10_Afrikaaner_IsContainerSuspicious, sizeof(M10_M10_Afrikaaner_IsContainerSuspicious_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_GetBombFromSuitcase_fc = { M10_M10_Afrikaaner_GetBombFromSuitcase, sizeof(M10_M10_Afrikaaner_GetBombFromSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_GetBombFromSuitcase_Frame, itemincontainer), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_BarVisitState_enter_fc = { M10_M10_Afrikaaner_BarVisitState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_DrinkChampagneState_enter_fc = { M10_M10_Afrikaaner_DrinkChampagneState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_DrinkChampagneState_destroy_fc = { M10_M10_Afrikaaner_DrinkChampagneState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_DrinkChampagneState_run_fc = { M10_M10_Afrikaaner_DrinkChampagneState_run, sizeof(M10_M10_Afrikaaner_DrinkChampagneState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_DrinkChampagneState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_OrderDrinkState_run_fc = { M10_M10_Afrikaaner_OrderDrinkState_run, sizeof(M10_M10_Afrikaaner_OrderDrinkState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_OrderDrinkState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_BarIdleState_run_fc = { M10_M10_Afrikaaner_BarIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WalkToSuitcaseState_run_fc = { M10_M10_Afrikaaner_WalkToSuitcaseState_run, sizeof(M10_M10_Afrikaaner_WalkToSuitcaseState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_WalkToSuitcaseState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_WalkRestroomRouteState_run_fc = { M10_M10_Afrikaaner_WalkRestroomRouteState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_FlirtWithGuestState_destroy_fc = { M10_M10_Afrikaaner_FlirtWithGuestState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_FlirtWithGuestState_run_fc = { M10_M10_Afrikaaner_FlirtWithGuestState_run, sizeof(M10_M10_Afrikaaner_FlirtWithGuestState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_FlirtWithGuestState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_BarVisitState_run_fc = { M10_M10_Afrikaaner_BarVisitState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PickUpSuitcase_fc = { M10_M10_Afrikaaner_PickUpSuitcase, sizeof(M10_M10_Afrikaaner_PickUpSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_PickUpSuitcase_Frame, itemFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_PutDownSuitcase_fc = { M10_M10_Afrikaaner_PutDownSuitcase, sizeof(M10_M10_Afrikaaner_PutDownSuitcase_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_PutDownSuitcase_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_root_run_fc = { M10_M10_Afrikaaner_root_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *target;
} M10_M10_Afrikaaner_SetIdleState_Frame;
typedef char check_m10_m10_afrikaaner_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_SetIdleState_Frame) == 0x18) ? 1 : -1];
static unsigned short M10_M10_Afrikaaner_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Afrikaaner_SetIdleState_Frame, target), SC_MEMBER_END(M10_M10_Afrikaaner_SetIdleState_Frame, target), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_SetIdleState_fc = { M10_M10_Afrikaaner_SetIdleState, sizeof(M10_M10_Afrikaaner_SetIdleState_Frame), 0, M10_M10_Afrikaaner_SetIdleState_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_ReactToPerceptionState_enter_fc = { M10_M10_Afrikaaner_ReactToPerceptionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Afrikaaner_ReactToPerceptionState_run_fc = { M10_M10_Afrikaaner_ReactToPerceptionState_run, sizeof(M10_M10_Afrikaaner_ReactToPerceptionState_run_Frame), SC_LOCALS_SIZE(M10_M10_Afrikaaner_ReactToPerceptionState_run_Frame, runResult), 0 };
static unsigned short M10_M10_Afrikaaner_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Afrikaaner_Variables, savedSearchState), SC_MEMBER_END(M10_M10_Afrikaaner_Variables, savedInteractionState), FIXUP_END };
const STATECONTROLLER M10_M10_Afrikaaner_root = { &M10_M10_Afrikaaner_root_run_fc, &M10_M10_Afrikaaner_root_enter_fc, 0, 0, M10_M10_Afrikaaner_functions, 1, 8, &M10_M10_Armed_Room_root, M10_M10_Afrikaaner_root_strings };
const STATECONTROLLER M10_M10_Afrikaaner_WaitForSheikState = { &M10_M10_Afrikaaner_WaitForSheikState_run_fc, 0, 0, M10_M10_Afrikaaner_WaitForSheikState_messages, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_StartWaitingRoutineState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_WaitingRoutineState = { &M10_M10_Afrikaaner_WaitingRoutineState_run_fc, 0, 0, M10_M10_Afrikaaner_WaitForSheikState_messages, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_StartWaitingRoutineState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_StartWaitingRoutineState = { &M10_M10_Afrikaaner_StartWaitingRoutineState_run_fc, 0, 0, M10_M10_Afrikaaner_WaitForSheikState_messages, M10_M10_Afrikaaner_functions, 2, 8, &M10_M10_Afrikaaner_root, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_PickUpSuitcaseState = { &M10_M10_Afrikaaner_PickUpSuitcaseState_run_fc, 0, 0, M10_M10_Afrikaaner_PickUpSuitcaseState_messages, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_CarrySuitcaseState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_LeaveRestroomState = { &M10_M10_Afrikaaner_LeaveRestroomState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_CarrySuitcaseState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_UseRestroomState = { &M10_M10_Afrikaaner_UseRestroomState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_CarrySuitcaseState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_DeliverSuitcaseState = { &M10_M10_Afrikaaner_DeliverSuitcaseState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 4, 8, &M10_M10_Afrikaaner_ArrivalState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_WaitForSeatCommandState = { &M10_M10_Afrikaaner_WaitForSeatCommandState_run_fc, 0, 0, M10_M10_Afrikaaner_WaitForSeatCommandState_messages, M10_M10_Afrikaaner_functions, 4, 8, &M10_M10_Afrikaaner_ArrivalState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_WalkToSeatState = { &M10_M10_Afrikaaner_WalkToSeatState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 4, 8, &M10_M10_Afrikaaner_ArrivalState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_InspectSuitcaseState = { &M10_M10_Afrikaaner_InspectSuitcaseState_run_fc, &M10_M10_Afrikaaner_InspectSuitcaseState_enter_fc, &M10_M10_Afrikaaner_InspectSuitcaseState_destroy_fc, 0, M10_M10_Afrikaaner_functions, 4, 8, &M10_M10_Afrikaaner_ArrivalState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_ArrivalState = { &M10_M10_Afrikaaner_ArrivalState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_CarrySuitcaseState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_SitDownState = { &M10_M10_Afrikaaner_SitDownState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 4, 8, &M10_M10_Afrikaaner_ArrivalState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_CarrySuitcaseState = { &M10_M10_Afrikaaner_CarrySuitcaseState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 2, 8, &M10_M10_Afrikaaner_root, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_PutDownSuitcaseState = { &M10_M10_Afrikaaner_PutDownSuitcaseState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_CarrySuitcaseState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_PickUpHandItemState = { &M10_M10_Afrikaaner_PickUpHandItemState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_CarrySuitcaseState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_SearchSuitcaseState = { &M10_M10_Afrikaaner_SearchSuitcaseState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 2, 8, &M10_M10_Afrikaaner_root, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_SaveHandItemState = { &M10_M10_Afrikaaner_SaveHandItemState_run_fc, 0, 0, 0, M10_M10_Afrikaaner_functions, 2, 8, &M10_M10_Afrikaaner_root, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_DrinkChampagneState = { &M10_M10_Afrikaaner_DrinkChampagneState_run_fc, &M10_M10_Afrikaaner_DrinkChampagneState_enter_fc, &M10_M10_Afrikaaner_DrinkChampagneState_destroy_fc, M10_M10_Afrikaaner_DrinkChampagneState_messages, M10_M10_Afrikaaner_functions, 4, 8, &M10_M10_Afrikaaner_BarIdleState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_OrderDrinkState = { &M10_M10_Afrikaaner_OrderDrinkState_run_fc, 0, 0, M10_M10_Afrikaaner_OrderDrinkState_messages, M10_M10_Afrikaaner_functions, 4, 8, &M10_M10_Afrikaaner_BarIdleState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_BarIdleState = { &M10_M10_Afrikaaner_BarIdleState_run_fc, 0, 0, M10_M10_Afrikaaner_DrinkChampagneState_messages, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_BarVisitState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_WalkToSuitcaseState = { &M10_M10_Afrikaaner_WalkToSuitcaseState_run_fc, 0, 0, M10_M10_Afrikaaner_DrinkChampagneState_messages, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_BarVisitState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_WalkRestroomRouteState = { &M10_M10_Afrikaaner_WalkRestroomRouteState_run_fc, 0, 0, M10_M10_Afrikaaner_DrinkChampagneState_messages, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_BarVisitState, 0 };
const STATECONTROLLER M10_M10_Afrikaaner_FlirtWithGuestState = { &M10_M10_Afrikaaner_FlirtWithGuestState_run_fc, 0, &M10_M10_Afrikaaner_FlirtWithGuestState_destroy_fc, M10_M10_Afrikaaner_DrinkChampagneState_messages, M10_M10_Afrikaaner_functions, 3, 8, &M10_M10_Afrikaaner_BarVisitState, 0 };
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 flag0_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 lineIndex;
    s32 timer;
    s32 targetObject;
    sptr returnState;
    u8 unknown14[40];
} M10_M10_Afrikaaner_BarVisitState_Variables;
typedef char check_m10_m10_afrikaaner_barvisitstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_BarVisitState_Variables) == 0x3c) ? 1 : -1];
static unsigned short M10_M10_Afrikaaner_BarVisitState_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Afrikaaner_BarVisitState_Variables, returnState), SC_MEMBER_END(M10_M10_Afrikaaner_BarVisitState_Variables, returnState), FIXUP_END };
const STATECONTROLLER M10_M10_Afrikaaner_BarVisitState = { &M10_M10_Afrikaaner_BarVisitState_run_fc, &M10_M10_Afrikaaner_BarVisitState_enter_fc, 0, M10_M10_Afrikaaner_DrinkChampagneState_messages, M10_M10_Afrikaaner_functions, 2, 8, &M10_M10_Afrikaaner_root, M10_M10_Afrikaaner_BarVisitState_strings };
const STATECONTROLLER M10_M10_Afrikaaner_ReactToPerceptionState = { &M10_M10_Afrikaaner_ReactToPerceptionState_run_fc, &M10_M10_Afrikaaner_ReactToPerceptionState_enter_fc, 0, M10_M10_Afrikaaner_ReactToPerceptionState_messages, M10_M10_Afrikaaner_functions, 2, 8, &M10_M10_Afrikaaner_root, 0 };
static const SCRIPTIMPORT M10_M10_Afrikaaner_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Afrikaaner_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        s32 drinkFlags;
        struct {
            u8 busy : 1;
            u8 flag0_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[4];
    f32 startTime;
    u32 enteringObject;
    const STATECONTROLLER *idleState;
    u8 unknown14[40];
} M10_M10_Afrikaaner_DrinkChampagneState_Variables;
typedef char check_m10_m10_afrikaaner_drinkchampagnestate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_DrinkChampagneState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[4];
    s32 lineIndex;
    f32 finishTime;
    REF targetGirl;
    const STATECONTROLLER *returnState;
    u8 unknown14[40];
} M10_M10_Afrikaaner_FlirtWithGuestState_Variables;
typedef char check_m10_m10_afrikaaner_flirtwithgueststate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_FlirtWithGuestState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M10_M10_Afrikaaner_DrinkChampagneState_Variables drinkChampagneState;
    M10_M10_Afrikaaner_FlirtWithGuestState_Variables flirtWithGuestState;
    M10_M10_Afrikaaner_BarVisitState_Variables barVisitState;
    Alllevels_Armed_StateVariables inherited;
} M10_M10_Afrikaaner_StateVariables;

const SCRIPTCREATOR __ob_script_M10_M10_Afrikaaner = {
    "M10_M10_Afrikaaner",
    sizeof(M10_M10_Afrikaaner_Variables),
    sizeof(M10_M10_Afrikaaner_StateVariables),
    &M10_M10_Afrikaaner_root,
    &__ob_script_M10_M10_Armed_Room,
    M10_M10_Afrikaaner_virtual_states,
    M10_M10_Afrikaaner_ProcessMessage,
    M10_M10_Afrikaaner_Initialize,
    M10_M10_Afrikaaner_statics,
    M10_M10_Afrikaaner_Imports,
    M10_M10_Afrikaaner_StaticImports,
    M10_M10_Afrikaaner_UnpackResources,
    M10_M10_Afrikaaner_UnpackStaticResources,
    M10_M10_Afrikaaner_properties
};



typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
} M10_M10_Afrikaaner_WaitForSheikState_run_Children;

f32 M10_M10_Afrikaaner_WaitForSheikState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M10_M10_Afrikaaner_WaitForSheikState_run_Children),
        SheikArrivedFlag = 0x10 };
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_WaitForSheikState_run_Frame *frame;
    LocalVarEntry *allocated;
    const M10_M10_Afrikaaner_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_WaitForSheikState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = variables->waitingPoint;
        approach->followUp = NULL;
        approach->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)child)->result;
        if (variables->scriptFlags & SheikArrivedFlag) {
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)child)->target = &M10_M10_Afrikaaner_CarrySuitcaseState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        case 3:;
        } else {
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)child)->target = &M10_M10_Afrikaaner_BarVisitState;
            __ob_rt_call(pSS, pFrame, 4, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        case 4:;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Armed_Room_IsObjectInArea_Frame M10_M10_Armed_Room_IsObjectInArea;
} M10_M10_Afrikaaner_WaitingRoutineState_run_Children;

f32 M10_M10_Afrikaaner_WaitingRoutineState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 suitcaseInPlace : 1;
        u8 : 7;
        u8 padding[3];
        ScriptArgumentWord suitcaseSpotResult;
        ScriptArgumentWord yawnSpotResult;
        ScriptArgumentWord mirrorSpotResult;
    } SuitcaseCheckFrame;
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
        u8 inPlace;
        u8 padding[3];
        REF suitcase;
    } SuitcaseArguments;
    typedef struct {
        LocalVarEntry header;
        u8 rightHand : 1;
        u8 : 7;
        u8 padding;
        anim clip;
    } UpperBodyArguments;
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    SuitcaseCheckFrame *check;
    volatile SuitcaseCheckFrame *liveCheck;
    M10_M10_Afrikaaner_Variables *variables;
    REF waypoint;

    pFrame = __ob_rt_frame(pSS);
    check = (SuitcaseCheckFrame *)pFrame;
    liveCheck = (volatile SuitcaseCheckFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Afrikaaner_WaitingRoutineState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_WaitingRoutineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypoint = variables->suitcaseSpot;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = waypoint;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        liveCheck->suitcaseSpotResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile M10_M10_Armed_Room_IsObjectInArea_Frame *)pFrame->m_pNextVariables)->item = variables->suitcase;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Armed_Room_IsObjectInArea_fc);
        return SC_CONTINUE;
    case 3: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        liveCheck->suitcaseInPlace = ((const SuitcaseArguments *)child)->inPlace;
        if (!liveCheck->suitcaseInPlace) {
            variables->savedInteractionState = pSS->m_pStateController;
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)child)->target = &M10_M10_Afrikaaner_ReactToPerceptionState;
            __ob_rt_call(pSS, pFrame, 4, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    }
    case 4:
        if (!(200.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->suitcase))) {
            waypoint = variables->yawnSpot;
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = waypoint;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        variables->savedSearchState = pSS->m_pStateController;
        ((volatile M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_SearchSuitcaseState;
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Afrikaaner_SetIdleState_fc);
        return SC_CONTINUE;
    case 5:
        waypoint = variables->yawnSpot;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = waypoint;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 6:
        liveCheck->yawnSpotResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->clip = variables->yawn;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 7:
        waypoint = variables->mirrorSpot;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = waypoint;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 8: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        liveCheck->mirrorSpotResult = ((const ApproachArguments *)child)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->lookInMirror;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 9:
        ((volatile M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_WaitForSheikState;
        __ob_rt_call(pSS, pFrame, 10, &M10_M10_Afrikaaner_SetIdleState_fc);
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

typedef union {
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Armed_Room_IsObjectInArea_Frame M10_M10_Armed_Room_IsObjectInArea;
    ScriptSendPerceptionFrame SendPerception;
} M10_M10_Afrikaaner_WaitForSheikState_on_perception_Children;

void M10_M10_Afrikaaner_WaitForSheikState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 noticed;
        u8 padding[3];
        REF item;
    } ItemCheckArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Afrikaaner_WaitForSheikState_on_perception_Children) };
    M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(ChildFrameSize);
    const ScriptPerception *perception = pData;
    volatile u8 noticed;
    ePerceptionType type;

    if (frame == NULL) {
        ZDebugBreak();
    }
    type = perception->type;
    if (type == ePerceptionType_ItemVisible && perception->source == variables->suitcase) {
        ((M10_M10_Armed_Room_IsObjectInArea_Frame *)frame)->item = perception->source;
        __ob_rt_call(pSS, frame, 5, &M10_M10_Armed_Room_IsObjectInArea_fc);
        noticed = *(u8 *)&((M10_M10_Afrikaaner_SetIdleState_Frame *)frame)->target;
        if (!noticed) {
            variables->savedSearchState = pSS->m_pStateController;
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)frame)->target = &M10_M10_Afrikaaner_SearchSuitcaseState;
            __ob_rt_call(pSS, frame, 6, &M10_M10_Afrikaaner_SetIdleState_fc);
        }
    } else if (type == ePerceptionType_HitmanVisible && perception->level < eInterestlevel_Threatening && ScriptImports.Silevelcontrol__Getcurrenthitmanlefthanditem() == variables->suitcase) {
        {
            volatile ScriptPerceptionArguments *vargs = (volatile ScriptPerceptionArguments *)frame;
            vargs->type = type;
            vargs->level = eInterestlevel_Threatening;
            vargs->source = Alllevels_Perceptionconverter_savedHitman;
            vargs->info = ePerceptionInfo_HASNONGUN;
        }
        __ob_rt_call(pSS, frame, 7, &SendPerception_fc);
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M10_M10_Afrikaaner_WaitForSheikState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M10_M10_Afrikaaner_WaitForSheikState_on_perception(pSS, msg, pData);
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

f32 M10_M10_Afrikaaner_StartWaitingRoutineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->sheikArrivalPending = 0;
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_WaitingRoutineState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_SetIdleState_fc);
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

f32 M10_M10_Afrikaaner_IsCarryingHandItem(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_IsCarryingHandItem_Frame *frame;
    volatile M10_M10_Afrikaaner_IsCarryingHandItem_Frame *vframe;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_IsCarryingHandItem_Frame *)pFrame;
    vframe = (volatile M10_M10_Afrikaaner_IsCarryingHandItem_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->owner = ScriptImports.Item__Getowner(pScriptVariables->handItem);
        vframe->isCarrying = vframe->owner == pSS->m_rThis;
        frame->result = *(volatile u8 *)&frame->carryFlags & 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
} M10_M10_Afrikaaner_RecoverSuitcase_Children;

f32 M10_M10_Afrikaaner_RecoverSuitcase(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 recovered;
        u8 padding[3];
        struct {
            u8 pickedUp : 1;
            u8 : 7;
        } pickUp;
        u8 padding2[3];
        REF owner;
        ScriptArgumentWord walkResult;
    } RecoverItemFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        u8 pickedUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr item;
    } PickUpArguments;
    typedef struct {
        LocalVarEntry header;
        REF actor;
    } ActorArguments;
    const f32 giveUpDistance = 500.0f;
    const f32 reachDistance = 100.0f;
    LocalVarEntry *pFrame;
    RecoverItemFrame *frame;
    volatile RecoverItemFrame *live;
    const M10_M10_Afrikaaner_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (RecoverItemFrame *)pFrame;
    live = frame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M10_M10_Afrikaaner_RecoverSuitcase_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_RecoverSuitcase_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->owner = ScriptImports.Item__Getowner(variables->suitcase);
        if (live->owner == pSS->m_rThis) {
            frame->recovered = 1;
            break;
        }
        if (giveUpDistance < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->suitcase)) {
            goto lost;
        }
    case 2:
    case 3:
search:
        if (ScriptImports.Item__Getowner(variables->suitcase) == 0 && !(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->suitcase) <= reachDistance)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4: {
            volatile WaypointArguments *args = (volatile WaypointArguments *)pFrame->m_pNextVariables;
            args->waypoint = variables->suitcase;
            args->followUp = NULL;
            args->faceWaypoint = 0;
        }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        } else {
        case 6:
            if (ScriptImports.Item__Getowner(variables->suitcase) == 0) {
                ((volatile PickUpArguments *)pFrame->m_pNextVariables)->item = variables->suitcase;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PickUpItemWithLeftHand_fc);
                return SC_CONTINUE;
            }
attack:
            ((volatile ActorArguments *)pFrame->m_pNextVariables)->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_MakeActorVisible_fc);
            return SC_CONTINUE;
        }
    case 5:
        frame->walkResult = ((const volatile WaypointArguments *)pFrame->m_pNextVariables)->result;
        goto search;
    case 7:
        live->pickUp.pickedUp = ((const PickUpArguments *)pFrame->m_pNextVariables)->pickedUp;
        if (live->pickUp.pickedUp) {
            frame->recovered = 1;
            break;
        }
        goto attack;
    case 8:
lost:
        frame->recovered = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M10_M10_Afrikaaner_InspectSuitcase_Children;

f32 M10_M10_Afrikaaner_InspectSuitcase(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *next3;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next4;
    LocalVarEntry *next5;
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_InspectSuitcase_Frame *frame;
    LocalVarEntry *child;
    f32 firstSpeed;
    f32 secondSpeed;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_InspectSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_InspectSuitcase_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_InspectSuitcase_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->anim2 = ScriptImports.Item__Getanim((pScriptVariables->suitcase), "/Movement/Put_Suitcase");
        frame->anim = ScriptImports.Item__Getanim((pScriptVariables->suitcase), "/Movement/Get_Suitcase");
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        ScriptImports.Zactor__Addtoforcedrawoffscreenlist(pSS->m_rThis);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->putSuitcase;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = 22.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
        *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->suitcase;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        firstSpeed = 1.0f;
        frame->itemResultFlags = (frame->itemResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zactor__Removefromforcedrawoffscreenlist(pSS->m_rThis);
        ScriptImports.Item__Playanimsegment((pScriptVariables->suitcase), (s16)(u16) * (volatile s16 *)&frame->anim2, 0x801, 0.0f, -1.0f, firstSpeed);
        next3 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next3;
            playback->clip = pScriptVariables->putSuitcase;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 23.0f;
            playback->to = 64.0f;
            playback->speed = firstSpeed;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        *(volatile u32 *)&frame->itemincontainer = ScriptImports.Item__Getitemincontainer((pScriptVariables->suitcase), "Equip_Bomb_01");
        next4 = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next4->clip = pScriptVariables->checkSuitcase;
        *(volatile s32 *)&next4->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        if (*(volatile u32 *)&frame->itemincontainer != 0) {
            SF.SendCommand(*(volatile u32 *)&frame->itemincontainer, MSG_hm3explodebombnodelay, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        }
    case 6:
        secondSpeed = 1.0f;
        ScriptImports.Item__Playanimsegment((pScriptVariables->suitcase), (s16)(u16) * (volatile s16 *)&frame->anim, 0x801, 0.0f, -1.0f, secondSpeed);
        next5 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next5;
            playback->clip = pScriptVariables->getSuitcase;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = 30.0f;
            playback->speed = secondSpeed;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 7:
        *(volatile u32 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
        *(volatile u32 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->suitcase;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 8:
        next = pFrame->m_pNextVariables;
        frame->itemResultFlags = (*(volatile u8 *)&frame->itemResultFlags & 0xFD) | ((*(u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)next)->frameFlags & 1) * 2);
        *(volatile u16 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->clip = pScriptVariables->getSuitcase;
        *(volatile u32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->playbackMode = ANIMCON_StopMatching;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->from = 31.0f;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->to = 48.0f;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 9:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Armed_Room_IsObjectInArea_Frame M10_M10_Armed_Room_IsObjectInArea;
    ScriptSendPerceptionFrame SendPerception;
} M10_M10_Afrikaaner_PickUpSuitcaseState_on_perception_Children;

void M10_M10_Afrikaaner_PickUpSuitcaseState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 noticed;
        u8 padding[3];
        REF item;
    } ItemCheckArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Afrikaaner_PickUpSuitcaseState_on_perception_Children) };
    M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(ChildFrameSize);
    const ScriptPerception *perception = pData;
    volatile u8 noticed;
    ePerceptionType type;

    if (frame == NULL) {
        ZDebugBreak();
    }
    type = perception->type;
    if (type == ePerceptionType_ItemVisible && perception->source == variables->suitcase) {
        ((M10_M10_Armed_Room_IsObjectInArea_Frame *)frame)->item = perception->source;
        __ob_rt_call(pSS, frame, 9, &M10_M10_Armed_Room_IsObjectInArea_fc);
        noticed = *(u8 *)&((M10_M10_Afrikaaner_SetIdleState_Frame *)frame)->target;
        if (!noticed) {
            variables->savedSearchState = pSS->m_pStateController;
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)frame)->target = &M10_M10_Afrikaaner_SearchSuitcaseState;
            __ob_rt_call(pSS, frame, 10, &M10_M10_Afrikaaner_SetIdleState_fc);
        }
    } else if (type == ePerceptionType_HitmanVisible && perception->level < eInterestlevel_Threatening && ScriptImports.Silevelcontrol__Getcurrenthitmanlefthanditem() == variables->suitcase) {
        {
            volatile ScriptPerceptionArguments *vargs = (volatile ScriptPerceptionArguments *)frame;
            vargs->type = type;
            vargs->level = eInterestlevel_Threatening;
            vargs->source = Alllevels_Perceptionconverter_savedHitman;
            vargs->info = ePerceptionInfo_HASNONGUN;
        }
        __ob_rt_call(pSS, frame, 11, &SendPerception_fc);
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M10_M10_Afrikaaner_PickUpSuitcaseState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M10_M10_Afrikaaner_PickUpSuitcaseState_on_perception(pSS, msg, pData);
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
    M10_M10_Afrikaaner_IsCarryingSuitcase_Frame M10_M10_Afrikaaner_IsCarryingSuitcase;
    M10_M10_Afrikaaner_PickUpSuitcase_Frame M10_M10_Afrikaaner_PickUpSuitcase;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Armed_Room_IsObjectInArea_Frame M10_M10_Armed_Room_IsObjectInArea;
} M10_M10_Afrikaaner_PickUpSuitcaseState_run_Children;

f32 M10_M10_Afrikaaner_PickUpSuitcaseState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *target;
    } StateRequestArguments;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded;
    } CheckArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded;
        u8 padding[3];
        REF suitcase;
    } SuitcaseArguments;
    typedef struct {
        LocalVarEntry header;
        u8 holdsSuitcase : 1;
        u8 gotSuitcase : 1;
        u8 : 6;
        u8 padding[3];
        ScriptArgumentWord approachResult;
    } SuitcaseFrame;
    typedef char CheckRequestSize[(sizeof(void *) != 4 ||
                                      sizeof(StateRequestArguments) == 0x18)
            ? 1
            : -1];
    typedef char CheckApproachSize[(sizeof(void *) != 4 ||
                                       sizeof(ApproachArguments) == 0x24)
            ? 1
            : -1];
    typedef char CheckSuitcaseArgumentsSize[(sizeof(void *) != 4 ||
                                                sizeof(SuitcaseArguments) == 0x1C)
            ? 1
            : -1];
    typedef char CheckSuitcaseFrameSize[(sizeof(void *) != 4 ||
                                            sizeof(SuitcaseFrame) == 0x1C)
            ? 1
            : -1];
    enum { FrameSize = sizeof(M10_M10_Afrikaaner_PickUpSuitcaseState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    M10_M10_Afrikaaner_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    volatile SuitcaseFrame *vframe = (volatile SuitcaseFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(FrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = FrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->followSuitcaseRoute = 0;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_IsCarryingSuitcase_fc);
        return SC_CONTINUE;
    case 2:
        vframe->holdsSuitcase = ((const CheckArguments *)pFrame->m_pNextVariables)->succeeded;
        if (vframe->holdsSuitcase) {
            ((StateRequestArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_UseRestroomState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = variables->suitcaseSpot;
        approach->callback = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        vframe->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile SuitcaseArguments *)pFrame->m_pNextVariables)->suitcase = variables->suitcase;
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Armed_Room_IsObjectInArea_fc);
        return SC_CONTINUE;
    case 5:
        vframe->gotSuitcase = ((const SuitcaseArguments *)pFrame->m_pNextVariables)->succeeded;
        if (!vframe->gotSuitcase) {
            variables->savedInteractionState = pSS->m_pStateController;
            ((StateRequestArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_ReactToPerceptionState;
            __ob_rt_call(pSS, pFrame, 6, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Afrikaaner_PickUpSuitcase_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile StateRequestArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_UseRestroomState;
        __ob_rt_call(pSS, pFrame, 8, &M10_M10_Afrikaaner_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Afrikaaner_IsCarryingSuitcase_Frame M10_M10_Afrikaaner_IsCarryingSuitcase;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
} M10_M10_Afrikaaner_LeaveRestroomState_run_Children;

f32 M10_M10_Afrikaaner_LeaveRestroomState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *target;
    } StateRequestArguments;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded;
    } CheckArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 holdsSuitcase : 1;
        u8 gotSuitcase : 1;
        u8 : 6;
        u8 padding[3];
        ScriptArgumentWord approachResult;
    } SuitcaseFrame;
    typedef char CheckRequestSize[(sizeof(void *) != 4 ||
                                      sizeof(StateRequestArguments) == 0x18)
            ? 1
            : -1];
    typedef char CheckApproachSize[(sizeof(void *) != 4 ||
                                       sizeof(ApproachArguments) == 0x24)
            ? 1
            : -1];
    typedef char CheckSuitcaseFrameSize[(sizeof(void *) != 4 ||
                                            sizeof(SuitcaseFrame) == 0x1C)
            ? 1
            : -1];
    typedef union {
        LocalVarEntry header;
        ApproachArguments approach;
        StateRequestArguments stateRequest;
    } CallArguments;
    enum { FrameSize = sizeof(M10_M10_Afrikaaner_LeaveRestroomState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    M10_M10_Afrikaaner_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    volatile SuitcaseFrame *vframe = (volatile SuitcaseFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(FrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = FrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_IsCarryingSuitcase_fc);
        return SC_CONTINUE;
    case 2:
        vframe->holdsSuitcase = ((const CheckArguments *)pFrame->m_pNextVariables)->succeeded;
        if (!vframe->holdsSuitcase) {
            variables->savedInteractionState = pSS->m_pStateController;
            ((StateRequestArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_ReactToPerceptionState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = variables->restroom;
        approach->callback = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        ((SuitcaseFrame *)pFrame)->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((CallArguments *)pFrame->m_pNextVariables)->stateRequest.target = &M10_M10_Afrikaaner_ArrivalState;
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Afrikaaner_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_PlaceRightHandItemAtObject_Frame Alllevels_Human_PlaceRightHandItemAtObject;
    M10_M10_Afrikaaner_IsCarryingHandItem_Frame M10_M10_Afrikaaner_IsCarryingHandItem;
    M10_M10_Afrikaaner_IsCarryingSuitcase_Frame M10_M10_Afrikaaner_IsCarryingSuitcase;
    M10_M10_Afrikaaner_PickUpSuitcase_Frame M10_M10_Afrikaaner_PickUpSuitcase;
    M10_M10_Afrikaaner_PutDownSuitcase_Frame M10_M10_Afrikaaner_PutDownSuitcase;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Afrikaaner_WalkRoute_Frame M10_M10_Afrikaaner_WalkRoute;
} M10_M10_Afrikaaner_UseRestroomState_run_Children;

f32 M10_M10_Afrikaaner_UseRestroomState_run(ScriptState *pSS) {
    enum { NoActivity = 0,
        ItemPutAway = 3 };
    typedef struct {
        LocalVarEntry header;
        u8 result;
    } CheckArguments;
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    volatile M10_M10_Afrikaaner_UseRestroomState_run_Frame *restroom;
    M10_M10_Afrikaaner_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    restroom = (volatile M10_M10_Afrikaaner_UseRestroomState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M10_M10_Afrikaaner_UseRestroomState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_UseRestroomState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_IsCarryingSuitcase_fc);
        return SC_CONTINUE;
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        restroom->suitcaseInPlace = ((const CheckArguments *)child)->result;
        if (!restroom->suitcaseInPlace) {
            variables->savedInteractionState = pSS->m_pStateController;
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)child)->target = &M10_M10_Afrikaaner_ReactToPerceptionState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Afrikaaner_IsCarryingHandItem_fc);
        return SC_CONTINUE;
    case 4: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        restroom->restroomFree = ((M10_M10_Afrikaaner_IsCarryingHandItem_Frame *)child)->result;
        if (!restroom->restroomFree) {
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)child)->target = &M10_M10_Afrikaaner_LeaveRestroomState;
            __ob_rt_call(pSS, pFrame, 5, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Afrikaaner_WalkRoute_fc);
        return SC_CONTINUE;
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Afrikaaner_PutDownSuitcase_fc);
        return SC_CONTINUE;
    case 7: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->restroomStart;
        args->playbackMode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 5.0f;
    case 9: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->restroomStop;
        args->playbackMode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 10:
        ((volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->waitForLinkAction = 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 11: {
        volatile Alllevels_Human_PlaceRightHandItemAtObject_Frame *putAway = (volatile Alllevels_Human_PlaceRightHandItemAtObject_Frame *)pFrame->m_pNextVariables;
        variables->perception.level = ItemPutAway;
        putAway->item = variables->handItem;
        putAway->spot = variables->handItemHolder;
        putAway->copyDirection = 1;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 12:
        ScriptImports.Zhm3Actor__Makeiteminvisible(pSS->m_rThis, variables->handItem);
        variables->perception.level = NoActivity;
        __ob_rt_call(pSS, pFrame, 13, &M10_M10_Afrikaaner_PickUpSuitcase_fc);
        return SC_CONTINUE;
    case 13:
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_LeaveRestroomState;
        __ob_rt_call(pSS, pFrame, 14, &M10_M10_Afrikaaner_SetIdleState_fc);
        return SC_CONTINUE;
    case 14:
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
    M10_M10_Afrikaaner_IsCarryingSuitcase_Frame M10_M10_Afrikaaner_IsCarryingSuitcase;
    M10_M10_Afrikaaner_PutDownSuitcase_Frame M10_M10_Afrikaaner_PutDownSuitcase;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
} M10_M10_Afrikaaner_DeliverSuitcaseState_run_Children;

f32 M10_M10_Afrikaaner_DeliverSuitcaseState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 holdsSuitcase;
    } SuitcaseCheckArguments;
    enum { FrameSize = sizeof(M10_M10_Afrikaaner_DeliverSuitcaseState_run_Children) };
    LocalVarEntry *pFrame;
    volatile M10_M10_Afrikaaner_DeliverSuitcaseState_run_Frame *vframe;
    LocalVarEntry *nextFrame;
    M10_M10_Afrikaaner_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Afrikaaner_DeliverSuitcaseState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(FrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = FrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_IsCarryingSuitcase_fc);
        return SC_CONTINUE;
    case 2:
        vframe->holdsSuitcase = ((const SuitcaseCheckArguments *)pFrame->m_pNextVariables)->holdsSuitcase;
        if (!vframe->holdsSuitcase) {
            variables->savedInteractionState = pSS->m_pStateController;
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_ReactToPerceptionState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Afrikaaner_PutDownSuitcase_fc);
        return SC_CONTINUE;
    case 4:
        SF.SendCommand(variables->arrivalReceiver, MSG_evm10_afrikaanerarrived, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_WaitForSeatCommandState;
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Afrikaaner_SetIdleState_fc);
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

void M10_M10_Afrikaaner_WaitForSeatCommandState_on_evm10_gotoseat(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Afrikaaner_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Afrikaaner_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->target = &M10_M10_Afrikaaner_WalkToSeatState;
    __ob_rt_call(pSS, &callFrame->header, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Afrikaaner_WaitForSeatCommandState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_gotoseat:
        M10_M10_Afrikaaner_WaitForSeatCommandState_on_evm10_gotoseat(pSS, msg, pData);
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

f32 M10_M10_Afrikaaner_WaitForSeatCommandState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return SC_SUSPEND;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
} M10_M10_Afrikaaner_WalkToSeatState_run_Children;

f32 M10_M10_Afrikaaner_WalkToSeatState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_WalkToSeatState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_WalkToSeatState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_WalkToSeatState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_WalkToSeatState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->seatWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->walkResult = (const STATECONTROLLER *)((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)next2)->target = &M10_M10_Afrikaaner_SitDownState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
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

f32 M10_M10_Afrikaaner_InspectSuitcaseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->suitcase = pScriptVariables->propertySuitcase;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Afrikaaner_InspectSuitcaseState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame Alllevels_Basefunc_StartEventCameraWithPosition;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Afrikaaner_GetBombFromSuitcase_Frame M10_M10_Afrikaaner_GetBombFromSuitcase;
    M10_M10_Afrikaaner_InspectSuitcase_Frame M10_M10_Afrikaaner_InspectSuitcase;
    M10_M10_Afrikaaner_IsCarryingSuitcase_Frame M10_M10_Afrikaaner_IsCarryingSuitcase;
    M10_M10_Afrikaaner_PickUpSuitcase_Frame M10_M10_Afrikaaner_PickUpSuitcase;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
} M10_M10_Afrikaaner_InspectSuitcaseState_run_Children;

f32 M10_M10_Afrikaaner_InspectSuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_InspectSuitcaseState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_InspectSuitcaseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_InspectSuitcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_InspectSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_IsCarryingSuitcase_fc);
        return SC_CONTINUE;
    case 2:
        frame->carryResultFlags = (frame->carryResultFlags & ~1) | (*(volatile u8 *)&((M10_M10_Afrikaaner_IsCarryingSuitcase_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        if (!(*(volatile u8 *)&frame->carryResultFlags & 1)) {
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_PickUpSuitcase_fc);
            return SC_CONTINUE;
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Afrikaaner_GetBombFromSuitcase_fc);
        return SC_CONTINUE;
    case 4:
        next = pFrame->m_pNextVariables;
        frame->carryResultFlags = (*(volatile u8 *)&frame->carryResultFlags & 0xFD) | ((((M10_M10_Afrikaaner_GetBombFromSuitcase_Frame *)next)->itemincontainer2 & 1) * 2);
        if (*(volatile u8 *)&frame->carryResultFlags & 2) {
            *(volatile s32 *)&((Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)next)->subject = pScriptVariables->cameraSubject;
            *(volatile s32 *)&((Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)next)->lookAt = pScriptVariables->cameraLookAt;
            *(volatile u32 *)&((Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)next)->priority = 0x2A;
            *(volatile f32 *)&((Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)next)->duration = 10.0f;
            *(volatile s32 *)&((Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)next)->position = eEventCameraPosition_DefaultPosition;
            __ob_rt_call_any(pSS, pFrame, 5, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
            return SC_CONTINUE;
        }
    case 5:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        {
            typedef volatile struct {
                LocalVarEntry header;
                u8 unknown[4];
                u8 runFollowUp : 1;
                u8 unknown2[3];
                uptr target;
                const FUNCTIONCONTROLLER *callback;
            } FollowArguments;
            const M10_M10_Afrikaaner_Variables *variables = pScriptVariables;
            FollowArguments *arguments = (FollowArguments *)pFrame->m_pNextVariables;
            arguments->target = variables->target3;
            arguments->callback = NULL;
            arguments->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 6:
        frame->walkResult = (s32) * (volatile u32 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Afrikaaner_InspectSuitcase_fc);
        return SC_CONTINUE;
    case 7: {
        typedef volatile struct {
            LocalVarEntry header;
            const STATECONTROLLER *nextState;
        } Arguments;
        ((Arguments *)pFrame->m_pNextVariables)->nextState = &M10_M10_Afrikaaner_PickUpHandItemState;
    }
        __ob_rt_call(pSS, pFrame, 8, &M10_M10_Afrikaaner_SetIdleState_fc);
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

f32 M10_M10_Afrikaaner_ArrivalState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_DeliverSuitcaseState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_SetIdleState_fc);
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

f32 M10_M10_Afrikaaner_SitDownState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_SitDownState_run_Frame *frame;
    volatile M10_M10_Afrikaaner_SitDownState_run_Frame *vframe;
    volatile Alllevels_Human_SitDown_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_SitDownState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Afrikaaner_SitDownState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_SitDown_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_SitDown_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
        next->duration = 0;
        next->postureArg = 0;
        next->staySeatedByte &= 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    case 2:
        vframe->sitFlags = (frame->sitFlags & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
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

f32 M10_M10_Afrikaaner_CarrySuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_PickUpSuitcaseState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Afrikaaner_PutDownSuitcase_Frame M10_M10_Afrikaaner_PutDownSuitcase;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Armed_Room_IsObjectInArea_Frame M10_M10_Armed_Room_IsObjectInArea;
} M10_M10_Afrikaaner_PutDownSuitcaseState_run_Children;

f32 M10_M10_Afrikaaner_PutDownSuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_PutDownSuitcaseState_run_Frame *frame;
    const volatile M10_M10_Afrikaaner_PutDownSuitcaseState_run_Frame *vframe;
    M10_M10_Armed_Room_IsObjectInArea_Frame *next;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    LocalVarEntry *child;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_PutDownSuitcaseState_run_Frame *)pFrame;
    vframe = (const volatile M10_M10_Afrikaaner_PutDownSuitcaseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_PutDownSuitcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_PutDownSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Armed_Room_IsObjectInArea_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->suitcase;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Armed_Room_IsObjectInArea_fc);
        return SC_CONTINUE;
    case 2:
        next = (M10_M10_Armed_Room_IsObjectInArea_Frame *)pFrame->m_pNextVariables;
        frame->actionFlags = (vframe->actionFlags & 0xFE) | (next->isInArea & 1);
        if (vframe->actionFlags & 1) {
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)next)->target = &M10_M10_Afrikaaner_BarVisitState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 3:
        next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next2->target = SC_ARGUMENT_WORD(pScriptVariables->suitcaseSpot);
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user | 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Afrikaaner_PutDownSuitcase_fc);
        return SC_CONTINUE;
    case 5:
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_BarVisitState;
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Afrikaaner_SetIdleState_fc);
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

typedef union {
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    M10_M10_Afrikaaner_IsCarryingHandItem_Frame M10_M10_Afrikaaner_IsCarryingHandItem;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Afrikaaner_WalkRoute_Frame M10_M10_Afrikaaner_WalkRoute;
} M10_M10_Afrikaaner_PickUpHandItemState_run_Children;

f32 M10_M10_Afrikaaner_PickUpHandItemState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_PickUpHandItemState_run_Frame *frame;
    const volatile M10_M10_Afrikaaner_PickUpHandItemState_run_Frame *vframe;
    M10_M10_Afrikaaner_IsCarryingHandItem_Frame *next;
    Alllevels_Human_PickUpItemWithRightHand_Frame *next2;
    LocalVarEntry *child;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_PickUpHandItemState_run_Frame *)pFrame;
    vframe = (const volatile M10_M10_Afrikaaner_PickUpHandItemState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_PickUpHandItemState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_PickUpHandItemState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_IsCarryingHandItem_fc);
        return SC_CONTINUE;
    case 2:
        next = (M10_M10_Afrikaaner_IsCarryingHandItem_Frame *)pFrame->m_pNextVariables;
        frame->actionFlags = (vframe->actionFlags & 0xFE) | (next->result & 1);
        if (vframe->actionFlags & 1) {
            *(const STATECONTROLLER **)&((M10_M10_Afrikaaner_SetIdleState_Frame *)next)->target = &M10_M10_Afrikaaner_PutDownSuitcaseState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Afrikaaner_WalkRoute_fc);
        return SC_CONTINUE;
    case 4:
        *(s32 *)&((Alllevels_Human_PickUpItemWithRightHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->handItem;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    case 5:
        next2 = (Alllevels_Human_PickUpItemWithRightHand_Frame *)pFrame->m_pNextVariables;
        frame->actionFlags = (vframe->actionFlags & 0xFD) | ((*(u8 *)&next2->frameFlags & 1) * 2);
        ((volatile Alllevels_Human_HolsterWeapon_Frame *)next2)->flag = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 6:
        *(const STATECONTROLLER **)&((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_PutDownSuitcaseState;
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Afrikaaner_SetIdleState_fc);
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

f32 M10_M10_Afrikaaner_root_enter(ScriptState *pSS) {
    enum { ChangeStateSlot = 3 };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    anim putDownSuitcase;
    anim getSuitcase;
    anim yawn;
    u16 frameSize = sizeof(LocalVarEntry);
    u32 stateChangeSize;
    M10_M10_Afrikaaner_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        stateChangeSize = SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot)->m_lInputSize;
        if (frameSize < stateChangeSize) {
            frameSize = stateChangeSize;
        }
        nextFrame = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Armed_Room_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->pickUpClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Suitcase_Ground");
        putDownSuitcase = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Hero_Generic/PutDown_Suitcase");
        variables->suitcase = 0;
        variables->putDownClip = putDownSuitcase;
        variables->putSuitcase = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Put_Suitcase");
        variables->checkSuitcase = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Check_Suitcase");
        getSuitcase = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Get_Suitcase");
        variables->handItem = 0;
        variables->getSuitcase = getSuitcase;
        variables->followSuitcaseRoute = 1;
        variables->flag2C0_2 = 1;
        variables->sheikArrived = 0;
        variables->insideRouteArea = 0;
        variables->restroomStart = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Start");
        variables->restroomStop = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Stop");
        variables->drinkChampagne = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Eat_Drink/UB_Drink_Champagne");
        variables->shrug = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Shrug_Shoulder");
        variables->lookInMirror = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Bathroom_LookMirror");
        yawn = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Yawn");
        variables->sheikArrivalPending = 0;
        variables->yawn = yawn;
        variables->noRagdollDeath = 0;
        variables->suitcase = variables->initialSuitcase;
        variables->savedInteractionState = NULL;
        variables->savedSearchState = NULL;
        variables->idleState = &M10_M10_Afrikaaner_SaveHandItemState;
        variables->turnTowardSource = &Alllevels_Civilian_ReactToFootstepsState;
        variables->approachSource = &Alllevels_Civilian_PerceptionReactionState;
        variables->protectDoor = &Alllevels_Civilian_ProtectDoorState;
        variables->respondToThreat = &Alllevels_Armed_InterestResponseState;
        variables->objectInteraction = &Alllevels_Armed_InterestResponseState;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot));
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    M10_M10_Afrikaaner_PickUpSuitcase_Frame M10_M10_Afrikaaner_PickUpSuitcase;
    M10_M10_Afrikaaner_PutDownSuitcase_Frame M10_M10_Afrikaaner_PutDownSuitcase;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    ScriptSendPerceptionFrame SendPerception;
} M10_M10_Afrikaaner_SearchSuitcaseState_run_Children;

f32 M10_M10_Afrikaaner_SearchSuitcaseState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        MoveResult approachRes;
        MoveResult returnRes;
    } State16Frame;
    typedef char check_s16_frame[(sizeof(void *) != 4 ||
                                     (SC_MEMBER_OFFSET(State16Frame, approachRes) == 0x14 &&
                                         SC_MEMBER_OFFSET(State16Frame, returnRes) == 0x18))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        u8 flags;
        u8 pad19[3];
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveTargetArgs;
    typedef struct {
        LocalVarEntry header;
        REF target;
        u32 percType;
        s32 percLevel;
        s32 percInfo;
    } ReportPercArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Afrikaaner_SearchSuitcaseState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    State16Frame *frame = (State16Frame *)pFrame;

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
    case 1: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)args;
            vargs->target = variables->suitcase;
            vargs->followUp = NULL;
            vargs->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachRes = ((MoveResult)((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        if (ScriptImports.Silevelcontrol__Getcurrenthitmanlefthanditem() == variables->suitcase) {
            volatile ReportPercArgs *args = (volatile ReportPercArgs *)pFrame->m_pNextVariables;
            args->percInfo = 2;
            args->percLevel = 4;
            args->target = Alllevels_Perceptionconverter_savedHitman;
            args->percType = 12;
            __ob_rt_call(pSS, pFrame, 3, &SendPerception_fc);
            return SC_CONTINUE;
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Afrikaaner_PickUpSuitcase_fc);
        return SC_CONTINUE;
    case 4: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)args;
            vargs->target = variables->suitcaseSpot;
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->returnRes = ((MoveResult)((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Afrikaaner_PutDownSuitcase_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = variables->savedSearchState;
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Afrikaaner_SetIdleState_fc);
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

f32 M10_M10_Afrikaaner_WalkRoute(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame),
        InsideRouteArea = 1 << 1 };
    const f32 waitForEvent = SC_YIELD;
    LocalVarEntry *pFrame;
    volatile M10_M10_Afrikaaner_WalkRoute_Frame *vframe;
    LocalVarEntry *nextFrame;
    const M10_M10_Afrikaaner_Variables *variables;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach;
    REF target;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Afrikaaner_WalkRoute_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        target = variables->routeStart;
        approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = target;
        approach->followUp = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->startResult =
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
        if ((variables->scriptFlags & InsideRouteArea) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 3;
            return waitForEvent;
        }
        target = variables->routeEnd;
        approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = target;
        approach->followUp = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        vframe->endResult =
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Afrikaaner_Imports(ScriptState *pSS) {
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Armed_Room_Imports(pSS);
    SF.Input(&pScriptVariables->waitingPoint, sizeof(pScriptVariables->waitingPoint));
    SF.Input(&pScriptVariables->routeStart, sizeof(pScriptVariables->routeStart));
    SF.Input(&pScriptVariables->routeEnd, sizeof(pScriptVariables->routeEnd));
    SF.Input(&pScriptVariables->importedRef2F0, sizeof(pScriptVariables->importedRef2F0));
    SF.Input(&pScriptVariables->suitcaseSpot, sizeof(pScriptVariables->suitcaseSpot));
    SF.Input(&pScriptVariables->seatWaypoint, sizeof(pScriptVariables->seatWaypoint));
    SF.Input(&pScriptVariables->restroom, sizeof(pScriptVariables->restroom));
    SF.Input(&pScriptVariables->importedRef304, sizeof(pScriptVariables->importedRef304));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->mirrorSpot, sizeof(pScriptVariables->mirrorSpot));
    SF.Input(&pScriptVariables->yawnSpot, sizeof(pScriptVariables->yawnSpot));
    SF.Input(&pScriptVariables->bartender, sizeof(pScriptVariables->bartender));
    SF.Input(&pScriptVariables->drinkItem, sizeof(pScriptVariables->drinkItem));
    SF.Input(&pScriptVariables->placeTarget, sizeof(pScriptVariables->placeTarget));
    SF.Input(&pScriptVariables->arrivalReceiver, sizeof(pScriptVariables->arrivalReceiver));
    SF.Input(&pScriptVariables->importedRef2E4, sizeof(pScriptVariables->importedRef2E4));
    SF.Input(&pScriptVariables->initialSuitcase, sizeof(pScriptVariables->initialSuitcase));
    SF.Input(&pScriptVariables->propertySuitcase, sizeof(pScriptVariables->propertySuitcase));
    SF.Input(&pScriptVariables->handItemHolder, sizeof(pScriptVariables->handItemHolder));
    SF.Input(&pScriptVariables->checkInsideArea, sizeof(pScriptVariables->checkInsideArea));
    SF.Input(&pScriptVariables->importedRef2C4, sizeof(pScriptVariables->importedRef2C4));
    SF.Input(&pScriptVariables->importedRef2E0, sizeof(pScriptVariables->importedRef2E0));
    SF.Input(&pScriptVariables->cameraLookAt, sizeof(pScriptVariables->cameraLookAt));
    SF.Input(&pScriptVariables->cameraSubject, sizeof(pScriptVariables->cameraSubject));
}

f32 M10_M10_Afrikaaner_SaveHandItemState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *target;
    } StateRequestArguments;
    typedef char CheckRequestSize[(sizeof(void *) != 4 ||
                                      sizeof(StateRequestArguments) == 0x18)
            ? 1
            : -1];
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    M10_M10_Afrikaaner_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(StateRequestArguments));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(StateRequestArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 2.0f;
    case 2: {
        volatile Alllevels_Human_DrawWeapon_Frame *draw = (volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables;
        draw->waitForLinkAction = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 2.0f;
    case 4: {
        volatile Alllevels_Human_HolsterWeapon_Frame *holster;

        variables->handItem = ScriptImports.Item__Getrhanditem(pSS->m_rThis);
        holster = (volatile Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables;
        holster->flag = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_BarVisitState;
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Afrikaaner_SetIdleState_fc);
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

f32 M10_M10_Afrikaaner_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Afrikaaner_RandomIntInRange_Frame *vframe;
    s32 minVal2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Afrikaaner_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minVal2 = vframe->minVal;
        frame->randomValue = (s32)((f32)minVal2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxVal - vframe->minVal) + 1)));
        if (vframe->randomValue > vframe->maxVal) {
            frame->randomValue = vframe->maxVal;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Afrikaaner_IsCarryingSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_IsCarryingSuitcase_Frame *frame;
    volatile M10_M10_Afrikaaner_IsCarryingSuitcase_Frame *vframe;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_IsCarryingSuitcase_Frame *)pFrame;
    vframe = (volatile M10_M10_Afrikaaner_IsCarryingSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->owner = ScriptImports.Item__Getowner(pScriptVariables->suitcase);
        vframe->isCarrying = vframe->owner == pSS->m_rThis;
        *(s8 *)&frame->frameFlags = *(volatile u8 *)&frame->carryFlags & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Afrikaaner_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Afrikaaner_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Afrikaaner_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->inside = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Afrikaaner_IsContainerSuspicious(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_IsContainerSuspicious_Frame *frame;
    const volatile M10_M10_Afrikaaner_IsContainerSuspicious_Frame *vframe;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_IsContainerSuspicious_Frame *)pFrame;
    vframe = (const volatile M10_M10_Afrikaaner_IsContainerSuspicious_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = vframe->container == pScriptVariables->suitcase;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Afrikaaner_GetBombFromSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_GetBombFromSuitcase_Frame *frame;
    const volatile M10_M10_Afrikaaner_GetBombFromSuitcase_Frame *vframe;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_GetBombFromSuitcase_Frame *)pFrame;
    vframe = (const volatile M10_M10_Afrikaaner_GetBombFromSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->itemincontainer = ScriptImports.Item__Getitemincontainer(pScriptVariables->suitcase, "Equip_Bomb_01");
        frame->itemincontainer2 = vframe->itemincontainer;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Afrikaaner_BarVisitState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_BarVisitState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->returnState = 0;
        pStateVariables->targetObject = 0;
        pStateVariables->timer = 0;
        pStateVariables->lineIndex = 0;
        pStateVariables->flag0_0 = 0;
        pStateVariables->flag0_1 = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Afrikaaner_DrinkChampagneState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_DrinkChampagneState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->flag0_1 = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Afrikaaner_DrinkChampagneState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 drinkFlags;
    M10_M10_Afrikaaner_DrinkChampagneState_Variables *pStateVariables;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        drinkFlags = pStateVariables->drinkFlags | 2;
        pStateVariables->drinkFlags = drinkFlags;
        if (drinkFlags & 1) {
            ScriptImports.Item__Sliplefthanditem(pScriptVariables->drinkItem);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
} M10_M10_Afrikaaner_DrinkChampagneState_run_Children;

f32 M10_M10_Afrikaaner_DrinkChampagneState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 pickupRes : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } ChangeStateArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        uptr item;
    } PickupArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag0 : 1;
        u8 : 7;
    } FlagBitView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15;
        anim clip;
    } PlayUbArgs;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        REF item;
        REF target;
    } PlaceItemArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Afrikaaner_DrinkChampagneState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Afrikaaner_DrinkChampagneState_Variables *stateVars = pSS->m_pStateVariables;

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
        if (variables->scriptFlags & 8) {
            ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M10_M10_Afrikaaner_StartWaitingRoutineState;
            __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 2:
        stateVars->busy = 1;
        ((volatile PickupArgs *)pFrame->m_pNextVariables)->item = variables->drinkItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile FrameBitFlags *)pFrame)->pickupRes = ((const PickupArgs *)pFrame->m_pNextVariables)->status.result;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        {
            volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
            args->clip = variables->drinkChampagne;
            ((volatile FlagBitView *)pFrame->m_pNextVariables)->flag0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 4:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        {
            volatile PlaceItemArgs *args = (volatile PlaceItemArgs *)pFrame->m_pNextVariables;
            args->item = variables->drinkItem;
            args->target = variables->placeTarget;
            ((volatile FlagBitView *)pFrame->m_pNextVariables)->flag0 = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
            return SC_CONTINUE;
        }
    case 5:
        stateVars->busy = 0;
        ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M10_M10_Afrikaaner_WalkRestroomRouteState;
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Afrikaaner_SetIdleState_fc);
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

void M10_M10_Afrikaaner_OrderDrinkState_on_evm10_drinkserved(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Afrikaaner_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Afrikaaner_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->target = &M10_M10_Afrikaaner_DrinkChampagneState;
    __ob_rt_call(pSS, &callFrame->header, 8, &M10_M10_Afrikaaner_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Afrikaaner_OrderDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_drinkserved:
        M10_M10_Afrikaaner_OrderDrinkState_on_evm10_drinkserved(pSS, msg, pData);
        return;
    }
    M10_M10_Afrikaaner_DrinkChampagneState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
} M10_M10_Afrikaaner_OrderDrinkState_run_Children;

f32 M10_M10_Afrikaaner_OrderDrinkState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        MoveResult moveRes;
    } State21Frame;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        u8 flags;
        u8 pad19[3];
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveTargetArgs;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15;
        anim clip;
    } PlayUbArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Afrikaaner_OrderDrinkState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    State21Frame *frame = (State21Frame *)pFrame;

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
        if (variables->scriptFlags & 8) {
            ((volatile M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_StartWaitingRoutineState;
            __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = variables->waitingPoint;
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->moveRes = ((MoveResult)((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        if (ScriptImports.Zactor__Isawake(variables->bartender) != 0 &&
            ScriptImports.Zgeom__Getdistancetoobject(variables->bartender, pSS->m_rThis) < 1000.0f) {
            SF.SendCommand(variables->bartender, MSG_evm10_orderdrink2, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 20.0f;
        }
    case 5: {
        volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
        args->clip = variables->shrug;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
        ((volatile M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_WalkRestroomRouteState;
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Afrikaaner_SetIdleState_fc);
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

f32 M10_M10_Afrikaaner_BarIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_OrderDrinkState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_SetIdleState_fc);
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Armed_Room_IsObjectInArea_Frame M10_M10_Armed_Room_IsObjectInArea;
} M10_M10_Afrikaaner_WalkToSuitcaseState_run_Children;

f32 M10_M10_Afrikaaner_WalkToSuitcaseState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 insideArea : 1;
        u8 : 7;
    } RoomCheckFrame;
    LocalVarEntry *pFrame;
    M10_M10_Afrikaaner_WalkToSuitcaseState_run_Frame *frame;
    M10_M10_Afrikaaner_SetIdleState_Frame *next;
    M10_M10_Armed_Room_IsObjectInArea_Frame *next2;
    LocalVarEntry *child;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Afrikaaner_WalkToSuitcaseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_WalkToSuitcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_WalkToSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->scriptFlags & 8) {
            ((volatile M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_StartWaitingRoutineState;
            __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 2: {
        typedef volatile struct {
            LocalVarEntry header;
            u8 unknown[4];
            u8 runFollowUp : 1;
            u8 unknown2[3];
            uptr target;
            const FUNCTIONCONTROLLER *callback;
        } FollowArguments;
        const M10_M10_Afrikaaner_Variables *variables = pScriptVariables;
        FollowArguments *arguments = (FollowArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->suitcaseSpot;
        arguments->callback = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (M10_M10_Armed_Room_IsObjectInArea_Frame *)pFrame->m_pNextVariables;
        *(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)volatile *)&frame->walkResult = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        *(volatile u32 *)&next2->item = pScriptVariables->suitcase;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Armed_Room_IsObjectInArea_fc);
        return SC_CONTINUE;
    case 4:
        next = (M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables;
        ((volatile RoomCheckFrame *)pFrame)->insideArea =
            ((const RoomCheckFrame *)next)->insideArea;
        if (!((const volatile RoomCheckFrame *)pFrame)->insideArea) {
            pScriptVariables->savedInteractionState = (const STATECONTROLLER *)pSS->m_pStateController;
            *(const STATECONTROLLER **)&next->target = &M10_M10_Afrikaaner_ReactToPerceptionState;
            __ob_rt_call(pSS, pFrame, 5, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 5:
        if (200.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->suitcase)) {
            pScriptVariables->savedSearchState = (const STATECONTROLLER *)pSS->m_pStateController;
            *(const STATECONTROLLER **)&((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_SearchSuitcaseState;
            __ob_rt_call(pSS, pFrame, 6, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 6:
        ((volatile M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_BarIdleState;
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Afrikaaner_SetIdleState_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M10_M10_Afrikaaner_WalkRestroomRouteState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *target;
    } StateRequestArguments;
    typedef char CheckRequestSize[(sizeof(void *) != 4 ||
                                      sizeof(StateRequestArguments) == 0x18)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } AnimationArguments;
    typedef char CheckAnimationSize[(sizeof(void *) != 4 ||
                                        sizeof(AnimationArguments) == 0x1C)
            ? 1
            : -1];
    enum { FollowSuitcaseRoute = 1,
        SheikArrivalPending = 8 };
    LocalVarEntry *pFrame;
    StateRequestArguments *stateRequest;
    LocalVarEntry *nextFrame;
    M10_M10_Afrikaaner_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(AnimationArguments));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AnimationArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->scriptFlags & SheikArrivalPending) {
            volatile StateRequestArguments *request = (volatile StateRequestArguments *)pFrame->m_pNextVariables;
            request->target = &M10_M10_Afrikaaner_StartWaitingRoutineState;
            __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_WalkRoute_fc);
        return SC_CONTINUE;
    case 3: {
        volatile AnimationArguments *animation = (volatile AnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = variables->restroomStart;
        animation->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 5.0f;
    case 5: {
        volatile AnimationArguments *animation = (volatile AnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = variables->restroomStop;
        animation->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
        if (variables->scriptFlags & FollowSuitcaseRoute) {
            stateRequest = (StateRequestArguments *)pFrame->m_pNextVariables;
            stateRequest->target = &M10_M10_Afrikaaner_BarIdleState;
            __ob_rt_call(pSS, pFrame, 7, &M10_M10_Afrikaaner_SetIdleState_fc);
            return SC_CONTINUE;
        }
        stateRequest = (StateRequestArguments *)pFrame->m_pNextVariables;
        stateRequest->target = &M10_M10_Afrikaaner_WalkToSuitcaseState;
        __ob_rt_call(pSS, pFrame, 8, &M10_M10_Afrikaaner_SetIdleState_fc);
        return SC_CONTINUE;
    case 7:
        goto restart;
    case 8:
    default:
restart:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    }
    return 0.0f;
}

f32 M10_M10_Afrikaaner_FlirtWithGuestState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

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
        if (pScriptVariables->perception.level == eInterestlevel_Interesting) {
            pScriptVariables->perception.level = eInterestlevel_Neutral;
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
    LocalVarEntry header;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
} M10_M10_Afrikaaner_FlirtWithGuestState_run_Children;

f32 M10_M10_Afrikaaner_FlirtWithGuestState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 turn1Res : 1;
        u8 turn2Res : 1;
        u8 : 6;
    } FrameBitFlags;
    enum { HeadTrack_Default = 0,
        HeadTrack_Look = 1 };
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 1];
        u8 quickTurn : 1;
        u8 : 7;
    } TurnFlagView;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 flags;
        u8 pad16[2];
        f32 tolerance;
        uptr target;
    } TurnArgs;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } ChangeStateArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Afrikaaner_FlirtWithGuestState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Afrikaaner_FlirtWithGuestState_Variables *stateVars = pSS->m_pStateVariables;
    M10_M10_Afrikaaner_FlirtWithGuestState_run_Frame *frame = (M10_M10_Afrikaaner_FlirtWithGuestState_run_Frame *)pFrame;
    volatile M10_M10_Afrikaaner_FlirtWithGuestState_run_Frame *vframe = (volatile M10_M10_Afrikaaner_FlirtWithGuestState_run_Frame *)pFrame;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopMovement_fc);
        return SC_CONTINUE;
    case 2: {
        volatile TurnArgs *args = (volatile TurnArgs *)pFrame->m_pNextVariables;
        args->target = stateVars->targetGirl;
        ((volatile TurnFlagView *)args)->quickTurn = 0;
        ((volatile TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframeBits->turn1Res = ((const TurnArgs *)pFrame->m_pNextVariables)->status.result;
        variables->perception.level = HeadTrack_Look;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = stateVars->targetGirl;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        switch (stateVars->lineIndex) {
        case 0:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/AfrikanerHitsOnChicks/M10_AHOC_01Afrikaner");
            break;
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/AfrikanerHitsOnChicks/M10_AHOC_02Afrikaner");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/AfrikanerHitsOnChicks/M10_AHOC_03Afrikaner");
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/AfrikanerHitsOnChicks/M10_AHOC_04Afrikaner");
            break;
        }
        stateVars->lineIndex++;
        if (stateVars->lineIndex >= 4) {
            stateVars->lineIndex = 0;
        }
        vframe->step = 0;
    case 5:
    case 9:
flirt_loop:
        if (vframe->step < 7) {
            volatile TurnArgs *args = (volatile TurnArgs *)pFrame->m_pNextVariables;
            args->target = stateVars->targetGirl;
            ((volatile TurnFlagView *)args)->quickTurn = 0;
            ((volatile TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 10:
        stateVars->finishTime = ScriptImports.Engine__Gettime();
        ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = stateVars->returnState;
        __ob_rt_call(pSS, pFrame, 11, &M10_M10_Afrikaaner_SetIdleState_fc);
        return SC_CONTINUE;
    case 6:
        vframeBits->turn2Res = ((const TurnArgs *)pFrame->m_pNextVariables)->status.result;
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
    case 7:
    case 8:
        frame->step = vframe->step + 1;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto flirt_loop;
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

void M10_M10_Afrikaaner_DrinkChampagneState_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkdistanceenter_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    u32 enteringObject;
    u32 currentroom;
    M10_M10_Afrikaaner_DrinkChampagneState_Variables *pStateVariables;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pStateVariables = pSS->m_pStateVariables;
    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pStateVariables->drinkFlags & 2) && (30.0f < (ScriptImports.Engine__Gettime() - pStateVariables->startTime))) {
        enteringObject = payload->enteringObject;
        currentroom = ScriptImports.Zgeom__Getcurrentroom(pSS->m_rThis);
        if (currentroom == ScriptImports.Zgeom__Getcurrentroom(enteringObject)) {
            pStateVariables->idleState = pScriptVariables->idleState;
            pStateVariables->enteringObject = payload->enteringObject;
            ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Afrikaaner_FlirtWithGuestState;
            __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

void M10_M10_Afrikaaner_DrinkChampagneState_on_evm10_sheikarrivalimminent(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *target;
    } StateRequestArguments;
    M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    const M10_M10_Afrikaaner_DrinkChampagneState_Variables *state = pSS->m_pStateVariables;
    StateRequestArguments *request = SF.Alloc(sizeof(StateRequestArguments));

    if (request == NULL) {
        ZDebugBreak();
    }
    if (!state->busy) {
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)request)->target = &M10_M10_Afrikaaner_StartWaitingRoutineState;
        __ob_rt_call(pSS, &request->header, 3, &M10_M10_Afrikaaner_SetIdleState_fc);
    } else {
        variables->sheikArrivalPending = 1;
    }
    SF.Free(request);
}

typedef union {
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Armed_Room_IsObjectInArea_Frame M10_M10_Armed_Room_IsObjectInArea;
    ScriptSendPerceptionFrame SendPerception;
} M10_M10_Afrikaaner_DrinkChampagneState_on_perception_Children;

void M10_M10_Afrikaaner_DrinkChampagneState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 noticed;
        u8 padding[3];
        REF item;
    } ItemCheckArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Afrikaaner_DrinkChampagneState_on_perception_Children) };
    M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(ChildFrameSize);
    const ScriptPerception *perception = pData;
    volatile u8 noticed;
    ePerceptionType type;

    if (frame == NULL) {
        ZDebugBreak();
    }
    type = perception->type;
    if (type == ePerceptionType_ItemVisible && perception->source == variables->suitcase) {
        ((M10_M10_Armed_Room_IsObjectInArea_Frame *)frame)->item = perception->source;
        __ob_rt_call(pSS, frame, 5, &M10_M10_Armed_Room_IsObjectInArea_fc);
        noticed = *(u8 *)&((M10_M10_Afrikaaner_SetIdleState_Frame *)frame)->target;
        if (!noticed) {
            variables->savedSearchState = pSS->m_pStateController;
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)frame)->target = &M10_M10_Afrikaaner_SearchSuitcaseState;
            __ob_rt_call(pSS, frame, 6, &M10_M10_Afrikaaner_SetIdleState_fc);
        }
    } else if (type == ePerceptionType_HitmanVisible && perception->level < eInterestlevel_Threatening && ScriptImports.Silevelcontrol__Getcurrenthitmanlefthanditem() == variables->suitcase) {
        {
            volatile ScriptPerceptionArguments *vargs = (volatile ScriptPerceptionArguments *)frame;
            vargs->type = type;
            vargs->level = eInterestlevel_Threatening;
            vargs->source = Alllevels_Perceptionconverter_savedHitman;
            vargs->info = ePerceptionInfo_HASNONGUN;
        }
        __ob_rt_call(pSS, frame, 7, &SendPerception_fc);
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M10_M10_Afrikaaner_DrinkChampagneState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkdistanceenter:
        M10_M10_Afrikaaner_DrinkChampagneState_on_checkdistanceenter(pSS, msg, pData);
        return;
    case MSG_evm10_sheikarrivalimminent:
        M10_M10_Afrikaaner_DrinkChampagneState_on_evm10_sheikarrivalimminent(pSS, msg, pData);
        return;
    case MSG_perception:
        M10_M10_Afrikaaner_DrinkChampagneState_on_perception(pSS, msg, pData);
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

f32 M10_M10_Afrikaaner_BarVisitState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Afrikaaner_BarVisitState_Variables *pStateVariables;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->flag0_0 = 0;
        pScriptVariables->sheikArrivalPending = 0;
        ((M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame->m_pNextVariables)->target = &M10_M10_Afrikaaner_BarIdleState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Afrikaaner_SetIdleState_fc);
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

void M10_M10_Afrikaaner_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->checkInsideArea) {
        pScriptVariables->insideRouteArea = 1;
    }
}

void M10_M10_Afrikaaner_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->checkInsideArea) {
        pScriptVariables->insideRouteArea = 0;
    }
}

void M10_M10_Afrikaaner_on_evm10_dna_ok(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Afrikaaner_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Afrikaaner_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->target = &M10_M10_Afrikaaner_InspectSuitcaseState;
    __ob_rt_call(pSS, &callFrame->header, 7, &M10_M10_Afrikaaner_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Afrikaaner_on_evm10_sheikarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->sheikArrived = 1;
}

void M10_M10_Afrikaaner_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;

    if (perception->type == ePerceptionType_ItemVisible) {
        if (perception->source == variables->suitcase) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
                const SCRIPTCREATOR *parent = creator->m_pParentCreator;
                void (*process)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
                pSS->m_pMessageHandler = parent;
                if (process != NULL) {
                    process(pSS, msg, pData);
                    break;
                }
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*process)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        }
    }
}

void M10_M10_Afrikaaner_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M10_M10_Afrikaaner_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M10_M10_Afrikaaner_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_evm10_dna_ok:
        M10_M10_Afrikaaner_on_evm10_dna_ok(pSS, msg, pData);
        return;
    case MSG_evm10_sheikarrived:
        M10_M10_Afrikaaner_on_evm10_sheikarrived(pSS, msg, pData);
        return;
    case MSG_perception:
        M10_M10_Afrikaaner_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToPositionAndFace_Frame Alllevels_Basefunc_WalkToPositionAndFace;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M10_M10_Afrikaaner_PickUpSuitcase_Children;

f32 M10_M10_Afrikaaner_PickUpSuitcase(ScriptState *pSS) {
    typedef enum { MoveCouldNotStart = 1,
        MoveComplete = 2 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        u8 itemFlags;
        s32 pickUpFrame;
        f32 standDistance;
        f32 standDepth;
        MoveResult moveResult;
        v3 standDirection;
        v3 standPosition;
        v3 itemDirection;
        v3 itemPosition;
        REF item;
    } PickUpFrame;
    typedef char check_pick_up_frame[(sizeof(void *) != 4 ||
                                         (sizeof(PickUpFrame) == 0x5C &&
                                             SC_MEMBER_OFFSET(PickUpFrame, moveResult) == 0x24 &&
                                             SC_MEMBER_OFFSET(PickUpFrame, itemDirection) == 0x40 &&
                                             SC_MEMBER_OFFSET(PickUpFrame, item) == 0x58))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        sptr options;
        v3 direction;
        v3 position;
    } MoveArguments;
    typedef char check_move_arguments[(sizeof(void *) != 4 || sizeof(MoveArguments) == 0x34) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        REF actor;
        REF item;
    } ItemTransferArguments;
    typedef char check_item_transfer[(sizeof(void *) != 4 || sizeof(ItemTransferArguments) == 0x20) ? 1 : -1];
    enum { ItemTaken = 1,
        UpperBodySegment = 1,
        ChildFrameSize = sizeof(M10_M10_Afrikaaner_PickUpSuitcase_Children),
        CleanupIndex = 6 };
    LocalVarEntry *pFrame;
    PickUpFrame *pPickUp;
    volatile PickUpFrame *pLivePickUp;
    const M10_M10_Afrikaaner_Variables *pScriptVariables;
    volatile MoveArguments *pMove;
    volatile ScriptAnimationSegmentFrame *pReachForItem;
    volatile ScriptAnimationSegmentFrame *pLiftItem;
    volatile ItemTransferArguments *pTakeItem;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pPickUp = (PickUpFrame *)pFrame;
    pLivePickUp = (volatile PickUpFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee;

        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pCallee = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = CleanupIndex;
    }
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pLivePickUp->item = pScriptVariables->suitcase;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(pLivePickUp->item, &pPickUp->itemPosition, &pPickUp->itemDirection);
        pLivePickUp->standDistance = 30.0f;
        pLivePickUp->standDepth = 45.0f;
        pLivePickUp->itemDirection.y = 0.0f;
        pLivePickUp->standDirection.x = -pLivePickUp->itemDirection.z;
        pLivePickUp->standDirection.y = pLivePickUp->itemDirection.y;
        pLivePickUp->standDirection.z = pLivePickUp->itemDirection.x;
        pLivePickUp->standPosition.x = pLivePickUp->itemPosition.x + -pLivePickUp->itemDirection.x * pLivePickUp->standDistance;
        pLivePickUp->standPosition.y = pLivePickUp->itemPosition.y - pLivePickUp->standDepth;
        pLivePickUp->standPosition.z = pLivePickUp->itemPosition.z + -pLivePickUp->itemDirection.z * pLivePickUp->standDistance;
        pLivePickUp->standDirection.z = -pLivePickUp->standDirection.z;
        pLivePickUp->standDirection.x = -pLivePickUp->standDirection.x;
        pMove = (volatile MoveArguments *)pFrame->m_pNextVariables;
        pMove->position = pLivePickUp->standPosition;
        pMove->direction = pLivePickUp->standDirection;
        pMove->options = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionAndFace_fc);
        return SC_CONTINUE;
    case 2:
        pLivePickUp->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->result;
        pLivePickUp->pickUpFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pickUpClip, eMeta_PICKUP);
        pReachForItem = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pReachForItem->clip = pScriptVariables->pickUpClip;
        pReachForItem->mode = UpperBodySegment;
        pReachForItem->from = 0.0f;
        pReachForItem->to = (f32)pLivePickUp->pickUpFrame;
        pReachForItem->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        pTakeItem = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        pTakeItem->actor = pSS->m_rThis;
        pTakeItem->item = pScriptVariables->suitcase;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        pLivePickUp->itemFlags = (pLivePickUp->itemFlags & ~ItemTaken) |
            (((const ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & ItemTaken);
        pLiftItem = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pLiftItem->clip = pScriptVariables->pickUpClip;
        pLiftItem->mode = UpperBodySegment;
        pLiftItem->from = (f32)pLivePickUp->pickUpFrame;
        pLiftItem->to = -1.0f;
        pLiftItem->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5:
        if (__ob_rt_check_timeout(pSS, CleanupIndex)) {
            return 0.0f;
        }
    case CleanupIndex:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M10_M10_Afrikaaner_PutDownSuitcase_Children;

f32 M10_M10_Afrikaaner_PutDownSuitcase(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 putDown : 1;
        u8 : 7;
        u8 padding[3];
        s32 putDownFrame;
        f32 forwardOffset;
        f32 heightOffset;
        v3 direction;
        v3 position;
        REF item;
        v3 itemDirection;
        v3 itemPosition;
    } PutDownFrame;
    typedef struct {
        LocalVarEntry header;
        u8 putDown : 1;
        u8 : 7;
        u8 padding[3];
        REF actor;
        REF item;
    } PutDownArguments;
    typedef char CheckPutDownFrameSize[(sizeof(void *) != 4 ||
                                           sizeof(PutDownFrame) == 0x58)
            ? 1
            : -1];
    typedef char CheckPutDownArgumentsSize[(sizeof(void *) != 4 ||
                                               sizeof(PutDownArguments) == 0x20)
            ? 1
            : -1];
    enum { PlayOnce = 1,
        ChildFrameSize = sizeof(M10_M10_Afrikaaner_PutDownSuitcase_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    const M10_M10_Afrikaaner_Variables *variables;
    PutDownFrame *frame;
    volatile PutDownFrame *live;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (PutDownFrame *)pFrame;
    live = (volatile PutDownFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = 5;
    case 1: {
        volatile ScriptAnimationSegmentFrame *playback;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= (u16)~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->position, &frame->direction);
        live->forwardOffset = 30.0f;
        live->heightOffset = 45.0f;
        live->direction.y = 0.0f;
        live->itemDirection.x = live->direction.z;
        live->itemDirection.y = live->direction.y;
        live->itemDirection.z = -live->direction.x;
        live->itemPosition.x = live->position.x + live->direction.z * live->forwardOffset;
        live->itemPosition.y = live->position.y + live->heightOffset;
        live->itemPosition.z = live->position.z + -live->direction.x * live->forwardOffset;
        live->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->putDownClip, eMeta_PUT_DOWN);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->putDownClip;
        playback->mode = PlayOnce;
        playback->from = 0.0f;
        playback->to = live->putDownFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 2: {
        PutDownArguments *args = (PutDownArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->suitcase;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3: {
        volatile ScriptAnimationSegmentFrame *playback;
        live->putDown = ((const PutDownArguments *)pFrame->m_pNextVariables)->putDown;
        live->item = variables->suitcase;
        ScriptImports.Zgeom__Setposdir(live->item, &frame->itemPosition, &frame->itemDirection);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->putDownClip;
        playback->mode = PlayOnce;
        playback->from = live->putDownFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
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
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Afrikaaner_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Afrikaaner_root_enter_fc);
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

void M10_M10_Afrikaaner_StaticImports(ScriptState *pSS) {
}

void M10_M10_Afrikaaner_Initialize(void) {
}

f32 M10_M10_Afrikaaner_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Afrikaaner_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Afrikaaner_SetIdleState_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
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
        *(sptr *)&pScriptVariables->idleState = (sptr)vframe->target;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M10_M10_Afrikaaner_ReactToPerceptionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Afrikaaner_ReactToPerceptionState_on_evm10_dna_ok(ScriptState *pSS, ZMSG msg, void *pData) {
}

typedef union {
    M10_M10_Afrikaaner_SetIdleState_Frame M10_M10_Afrikaaner_SetIdleState;
    M10_M10_Armed_Room_IsObjectInArea_Frame M10_M10_Armed_Room_IsObjectInArea;
    ScriptSendPerceptionFrame SendPerception;
} M10_M10_Afrikaaner_ReactToPerceptionState_on_perception_Children;

void M10_M10_Afrikaaner_ReactToPerceptionState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 noticed;
        u8 padding[3];
        REF item;
    } ItemCheckArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Afrikaaner_ReactToPerceptionState_on_perception_Children) };
    M10_M10_Afrikaaner_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(ChildFrameSize);
    const ScriptPerception *perception = pData;
    volatile u8 noticed;
    ePerceptionType type;

    if (frame == NULL) {
        ZDebugBreak();
    }
    type = perception->type;
    if (type == ePerceptionType_ItemVisible && perception->source == variables->suitcase) {
        ((M10_M10_Armed_Room_IsObjectInArea_Frame *)frame)->item = perception->source;
        __ob_rt_call(pSS, frame, 4, &M10_M10_Armed_Room_IsObjectInArea_fc);
        noticed = *(u8 *)&((M10_M10_Afrikaaner_SetIdleState_Frame *)frame)->target;
        if (!noticed) {
            variables->savedSearchState = variables->savedInteractionState;
            ((M10_M10_Afrikaaner_SetIdleState_Frame *)frame)->target = &M10_M10_Afrikaaner_SearchSuitcaseState;
            __ob_rt_call(pSS, frame, 5, &M10_M10_Afrikaaner_SetIdleState_fc);
        }
    } else if (type == ePerceptionType_HitmanVisible && perception->level < eInterestlevel_Threatening && ScriptImports.Silevelcontrol__Getcurrenthitmanlefthanditem() == variables->suitcase) {
        {
            volatile ScriptPerceptionArguments *vargs = (volatile ScriptPerceptionArguments *)frame;
            vargs->type = type;
            vargs->level = eInterestlevel_Threatening;
            vargs->source = Alllevels_Perceptionconverter_savedHitman;
            vargs->info = ePerceptionInfo_HASNONGUN;
        }
        __ob_rt_call(pSS, frame, 6, &SendPerception_fc);
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M10_M10_Afrikaaner_ReactToPerceptionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_dna_ok:
        M10_M10_Afrikaaner_ReactToPerceptionState_on_evm10_dna_ok(pSS, msg, pData);
        return;
    case MSG_perception:
        M10_M10_Afrikaaner_ReactToPerceptionState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
} M10_M10_Afrikaaner_ReactToPerceptionState_run_Children;

f32 M10_M10_Afrikaaner_ReactToPerceptionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M10_M10_Afrikaaner_ReactToPerceptionState_run_Frame *vframe;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M10_M10_Afrikaaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Afrikaaner_ReactToPerceptionState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Afrikaaner_ReactToPerceptionState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Afrikaaner_ReactToPerceptionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->suitcaseSpot);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        vframe->runResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next2)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next2;
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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

void M10_M10_Afrikaaner_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Afrikaaner_UnpackStaticResources(ScriptState *pSS) {
}
