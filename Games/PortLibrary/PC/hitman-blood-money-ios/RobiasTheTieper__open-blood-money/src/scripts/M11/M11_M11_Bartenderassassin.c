#include "openblood/decompiled.h"
#include "Alllevels/Armedbartender.h"
#include "payloads.h"
#include "Alllevels/Armed.h"
#include "module-support.h"

#define M11_M11_BARTENDERASSASSIN_VARIABLES \
    ALLLEVELS_ARMEDBARTENDER_VARIABLES \
    union { \
        u32 duelFlags; \
        struct { \
            u8 flag2D8_0 : 1; \
            u8 duelRequested : 1; \
            u8 doorSignalled : 1; \
            u8 enteredCheckArea : 1; \
            u8 flag2D8_4 : 1; \
            u8 : 3; \
            s8 duelSpotCount; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 closeDistance; \
    f32 baseHitpoints; \
    f32 phase; \
    REF spotlightController; \
    REF cutSequence; \
    REF duelSpot; \
    REF duelDoor; \
    REF importedRef2F8; \
    REF pos; \
    REF lapDancer; \
    REF item2; \
    s32 firstCheckArea; \
    REF secondCheckArea; \
    REF importedRef310; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    serveGuestWaypoint; \
    REF duelSpots; \
    REF duelRoomGuards; \
    REF item2StartRef;

typedef struct {
    M11_M11_BARTENDERASSASSIN_VARIABLES
} M11_M11_Bartenderassassin_Variables;
typedef char check_m11_m11_bartenderassassin_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_Variables) == 0x324) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_ARMEDBARTENDER_SERVEDRINK_ARGUMENTS
} M11_M11_Bartenderassassin_ServeDrink_Frame;
typedef char check_m11_m11_bartenderassassin_servedrink_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_ServeDrink_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    u8 callResult;
    u8 unknown19[3];
    ScriptArgumentWord moveResult;
} M11_M11_Bartenderassassin_ApproachAndFaceTarget_Frame;
typedef char check_m11_m11_bartenderassassin_approachandfacetarget_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_ApproachAndFaceTarget_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 walkToPoint : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 waitTime;
    f32 deadline;
    v3 waitPosition;
    v3 spotPosition;
    u8 unknown38[12];
    v3 destination;
} M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Frame;
typedef char check_m11_m11_bartenderassassin_approachduelspotandsignaldoor_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 standPosition;
    s8 lastSpot;
    s8 firstSpot;
    u8 unknown22[2];
    s8 spot;
    s8 bestSpot;
    u8 unknown26[2];
    f32 ownDistance;
    f32 sidePenalty;
    f32 alignment;
    f32 score;
    f32 bestDistance;
    f32 hitmanDistance;
    f32 bestScore;
    REF spotObject;
    REF hitman;
    u8 unknown4C[4];
    f32 y;
    u8 unknown54[16];
    v3 lineStart;
    v3 lineEnd;
    u8 unknown7C[36];
} M11_M11_Bartenderassassin_ChooseDuelSpot_Frame;
typedef char check_m11_m11_bartenderassassin_chooseduelspot_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_ChooseDuelSpot_Frame) == 0xa0) ? 1 : -1];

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
    u8 nr;
    u8 unknown19[3];
    u32 ref;
    u32 duelRoomGuards;
} M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame;
typedef char check_m11_m11_bartenderassassin_notifyguardsnexttoduelroom_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 walkToPoint;
    s8 spotlight;
    u8 unknown16[2];
} M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight_Frame;
typedef char check_m11_m11_bartenderassassin_pullweaponandcuespotlight_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 m_rThis;
} M11_M11_Bartenderassassin_RevealAsTarget_Frame;
typedef char check_m11_m11_bartenderassassin_revealastarget_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_RevealAsTarget_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 walkToPoint : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 waitTime;
    union {
        u32 extraFlags;
        struct {
            u8 reachedHitman : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 pickedPoint;
    f32 deadline;
    u8 unknown28[8];
} M11_M11_Bartenderassassin_DuelState_F192_Frame;
typedef char check_m11_m11_bartenderassassin_duelstate_f192_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_DuelState_F192_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Bartenderassassin_DuelState_F193_Frame;
typedef char check_m11_m11_bartenderassassin_duelstate_f193_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_DuelState_F193_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pickedPoint;
    s32 first;
    s32 last;
    s32 last2;
} M11_M11_Bartenderassassin_DuelState_F195_Frame;
typedef char check_m11_m11_bartenderassassin_duelstate_f195_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_DuelState_F195_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 duration;
    v3 position;
    union {
        u32 optionFlags;
        struct {
            u8 flag24_0 : 1;
            u8 flag24_1 : 1;
            u8 flag24_2 : 1;
            u8 flag24_3 : 1;
            u8 flag24_4 : 1;
            u8 flag24_5 : 1;
            u8 : 2;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distancetoobject;
    f32 startTime;
    s32 moveResult;
} M11_M11_Bartenderassassin_DuelState_F196_Frame;
typedef char check_m11_m11_bartenderassassin_duelstate_f196_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_DuelState_F196_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
    u32 duelSpot;
} M11_M11_Bartenderassassin_DuelBeginDialogState_enter_Frame;
typedef char check_m11_m11_bartenderassassin_duelbegindialogstate_enter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_DuelBeginDialogState_enter_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[24];
    REF spot;
} M11_M11_Bartenderassassin_DuelBeginDialogState_run_Frame;
typedef char check_m11_m11_bartenderassassin_duelbegindialogstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_DuelBeginDialogState_run_Frame) == 0x30) ? 1 : -1];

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
    SC_POINTER_TYPED_WORD(void *)moveResult;
    REF pickupTarget;
} M11_M11_Bartenderassassin_PickUpDrinkState_run_Frame;
typedef char check_m11_m11_bartenderassassin_pickupdrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_PickUpDrinkState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 index;
    s32 callResult;
} M11_M11_Bartenderassassin_ServeGuestState_run_Frame;
typedef char check_m11_m11_bartenderassassin_servegueststate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_ServeGuestState_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 moveResult;
} M11_M11_Bartenderassassin_WalkToDuelRoomState_run_Frame;
typedef char check_m11_m11_bartenderassassin_walktoduelroomstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_WalkToDuelRoomState_run_Frame) == 0x1c) ? 1 : -1];

extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_RunBartenderRoutine_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_CheckReadyToServeGuest_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_CleanGlassWithCloth_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_RequestGlass_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_F186_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_FinishServing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_GreetGuest_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armedbartender;
extern const STATECONTROLLER Alllevels_Armedbartender_root;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationWithHandTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectRunning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ConsumeItem_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpDrinkWithLeftHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetScriptPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Armedbartender_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_StartDuelSpotlights_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F194_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_SwitchDuelSpotlightToFinalCue_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F192_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ChooseDuelSpot_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F195_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_run_fc;
const STATECONTROLLER M11_M11_Bartenderassassin_DuelState;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F196_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F193_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelBeginDialogState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelBeginDialogState_run_fc;
const STATECONTROLLER M11_M11_Bartenderassassin_DuelBeginDialogState;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_BartenderRoutineState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_BartenderRoutineState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_BartenderRoutineState_run_fc;
const STATECONTROLLER M11_M11_Bartenderassassin_BartenderRoutineState;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_state3_enter_fc;
const STATECONTROLLER M11_M11_Bartenderassassin_state3;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DeactivateCheckAreaState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_PickUpDrinkState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_PickUpDrinkState_run_fc;
const STATECONTROLLER M11_M11_Bartenderassassin_PickUpDrinkState;
const STATECONTROLLER M11_M11_Bartenderassassin_DeactivateCheckAreaState;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ServeGuestState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ServeGuestState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ServeGuestState_run_fc;
const STATECONTROLLER M11_M11_Bartenderassassin_ServeGuestState;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_HandleDeath_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ServeDrink_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_root_run_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_RevealAsTarget_fc;
const STATECONTROLLER M11_M11_Bartenderassassin_root;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ChallengeHitmanState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ChallengeHitmanState_run_fc;
const STATECONTROLLER M11_M11_Bartenderassassin_ChallengeHitmanState;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ApproachAndFaceTarget_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_WalkToDuelRoomState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_WalkToDuelRoomState_run_fc;
const STATECONTROLLER M11_M11_Bartenderassassin_WalkToDuelRoomState;
f32 M11_M11_Bartenderassassin_StartDuelSpotlights(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_DuelState_F194(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_SwitchDuelSpotlightToFinalCue(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_DuelState_F192(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_DuelState_enter(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_DuelState_destroy(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_ChooseDuelSpot(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_DuelState_F195(ScriptState *pSS);
void M11_M11_Bartenderassassin_DuelState_on_evm11_dualroomafteradoor(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderassassin_DuelState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Bartenderassassin_DuelState_run(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_DuelState_F196(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_DuelState_F193(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_DuelBeginDialogState_enter(ScriptState *pSS);
void M11_M11_Bartenderassassin_DuelBeginDialogState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderassassin_DuelBeginDialogState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderassassin_DuelBeginDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Bartenderassassin_DuelBeginDialogState_run(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_root_enter(ScriptState *pSS);
void M11_M11_Bartenderassassin_Imports(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_BartenderRoutineState_enter(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_BartenderRoutineState_destroy(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_BartenderRoutineState_run(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_state3_enter(ScriptState *pSS);
void M11_M11_Bartenderassassin_BartenderRoutineState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderassassin_BartenderRoutineState_on_evm11_showgotosee(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderassassin_BartenderRoutineState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Bartenderassassin_DeactivateCheckAreaState_enter(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_PickUpDrinkState_destroy(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_PickUpDrinkState_run(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_ServeGuestState_enter(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_ServeGuestState_destroy(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_ServeGuestState_run(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_HandleDeath(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_ServeDrink(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_root_run(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_RevealAsTarget(ScriptState *pSS);
void M11_M11_Bartenderassassin_StaticImports(ScriptState *pSS);
void M11_M11_Bartenderassassin_Initialize(void);
f32 M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_ChallengeHitmanState_enter(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_ChallengeHitmanState_run(ScriptState *pSS);
void M11_M11_Bartenderassassin_UnpackResources(ScriptState *pSS);
void M11_M11_Bartenderassassin_UnpackStaticResources(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_ApproachAndFaceTarget(ScriptState *pSS);
f32 M11_M11_Bartenderassassin_WalkToDuelRoomState_enter(ScriptState *pSS);
void M11_M11_Bartenderassassin_WalkToDuelRoomState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderassassin_WalkToDuelRoomState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderassassin_WalkToDuelRoomState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Bartenderassassin_WalkToDuelRoomState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Bartenderassassin_functions[] = {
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
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &M11_M11_Bartenderassassin_HandleDeath_fc,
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
    &Alllevels_Armedbartender_GreetGuest_fc,
    &Alllevels_Armedbartender_FinishServing_fc,
    &M11_M11_Bartenderassassin_ServeDrink_fc,
    &Alllevels_Armedbartender_F186_fc,
    &Alllevels_Armedbartender_RequestGlass_fc,
    &Alllevels_Armedbartender_CleanGlassWithCloth_fc,
    &Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc,
    &Alllevels_Armedbartender_CheckReadyToServeGuest_fc,
    &M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_fc,
};
enum {
    VSlot_CopyActorToReference = 50
};
static const FUNCTIONCONTROLLER *const M11_M11_Bartenderassassin_DuelState_functions[] = {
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
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &M11_M11_Bartenderassassin_HandleDeath_fc,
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
    &Alllevels_Armedbartender_GreetGuest_fc,
    &Alllevels_Armedbartender_FinishServing_fc,
    &M11_M11_Bartenderassassin_ServeDrink_fc,
    &Alllevels_Armedbartender_F186_fc,
    &Alllevels_Armedbartender_RequestGlass_fc,
    &Alllevels_Armedbartender_CleanGlassWithCloth_fc,
    &Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc,
    &Alllevels_Armedbartender_CheckReadyToServeGuest_fc,
    &M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_fc,
    &M11_M11_Bartenderassassin_DuelState_F192_fc,
    &M11_M11_Bartenderassassin_DuelState_F193_fc,
    &M11_M11_Bartenderassassin_DuelState_F194_fc,
    &M11_M11_Bartenderassassin_DuelState_F195_fc,
    &M11_M11_Bartenderassassin_DuelState_F196_fc,
};
static const STATECONTROLLER *const M11_M11_Bartenderassassin_virtual_states[] = {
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
    &M11_M11_Bartenderassassin_ChallengeHitmanState,
    &M11_M11_Bartenderassassin_DuelBeginDialogState,
};
typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 placement;
    v3 position;
} M11_M11_Bartenderassassin_ChallengeHitmanState_run_Frame;
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_StartDuelSpotlights_fc = { M11_M11_Bartenderassassin_StartDuelSpotlights, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F194_fc = { M11_M11_Bartenderassassin_DuelState_F194, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_SwitchDuelSpotlightToFinalCue_fc = { M11_M11_Bartenderassassin_SwitchDuelSpotlightToFinalCue, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F192_fc = { M11_M11_Bartenderassassin_DuelState_F192, sizeof(M11_M11_Bartenderassassin_DuelState_F192_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_DuelState_F192_Frame, extraFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_fc = { M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor, sizeof(M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Frame, deadline), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_enter_fc = { M11_M11_Bartenderassassin_DuelState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_destroy_fc = { M11_M11_Bartenderassassin_DuelState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ChooseDuelSpot_fc = { M11_M11_Bartenderassassin_ChooseDuelSpot, sizeof(M11_M11_Bartenderassassin_ChooseDuelSpot_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_ChooseDuelSpot_Frame, spot), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight_fc = { M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight, sizeof(M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F195_fc = { M11_M11_Bartenderassassin_DuelState_F195, sizeof(M11_M11_Bartenderassassin_DuelState_F195_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_DuelState_F195_Frame, last2), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_run_fc = { M11_M11_Bartenderassassin_DuelState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F196_fc = { M11_M11_Bartenderassassin_DuelState_F196, sizeof(M11_M11_Bartenderassassin_DuelState_F196_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_DuelState_F196_Frame, optionFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelState_F193_fc = { M11_M11_Bartenderassassin_DuelState_F193, sizeof(M11_M11_Bartenderassassin_DuelState_F193_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_DuelState_F193_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelBeginDialogState_enter_fc = { M11_M11_Bartenderassassin_DuelBeginDialogState_enter, sizeof(M11_M11_Bartenderassassin_DuelBeginDialogState_enter_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_DuelBeginDialogState_enter_Frame, direction), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DuelBeginDialogState_run_fc = { M11_M11_Bartenderassassin_DuelBeginDialogState_run, sizeof(M11_M11_Bartenderassassin_DuelBeginDialogState_run_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_DuelBeginDialogState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_root_enter_fc = { M11_M11_Bartenderassassin_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_BartenderRoutineState_enter_fc = { M11_M11_Bartenderassassin_BartenderRoutineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_BartenderRoutineState_destroy_fc = { M11_M11_Bartenderassassin_BartenderRoutineState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_BartenderRoutineState_run_fc = { M11_M11_Bartenderassassin_BartenderRoutineState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_state3_enter_fc = { M11_M11_Bartenderassassin_state3_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_DeactivateCheckAreaState_enter_fc = { M11_M11_Bartenderassassin_DeactivateCheckAreaState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_PickUpDrinkState_destroy_fc = { M11_M11_Bartenderassassin_PickUpDrinkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_PickUpDrinkState_run_fc = { M11_M11_Bartenderassassin_PickUpDrinkState_run, sizeof(M11_M11_Bartenderassassin_PickUpDrinkState_run_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_PickUpDrinkState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ServeGuestState_enter_fc = { M11_M11_Bartenderassassin_ServeGuestState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ServeGuestState_destroy_fc = { M11_M11_Bartenderassassin_ServeGuestState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ServeGuestState_run_fc = { M11_M11_Bartenderassassin_ServeGuestState_run, sizeof(M11_M11_Bartenderassassin_ServeGuestState_run_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_ServeGuestState_run_Frame, index), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_HandleDeath_fc = { M11_M11_Bartenderassassin_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ServeDrink_fc = { M11_M11_Bartenderassassin_ServeDrink, sizeof(M11_M11_Bartenderassassin_ServeDrink_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_root_run_fc = { M11_M11_Bartenderassassin_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_RevealAsTarget_fc = { M11_M11_Bartenderassassin_RevealAsTarget, sizeof(M11_M11_Bartenderassassin_RevealAsTarget_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_RevealAsTarget_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_fc = { M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom, sizeof(M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame, nr), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ChallengeHitmanState_enter_fc = { M11_M11_Bartenderassassin_ChallengeHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ChallengeHitmanState_run_fc = { M11_M11_Bartenderassassin_ChallengeHitmanState_run, sizeof(M11_M11_Bartenderassassin_ChallengeHitmanState_run_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_ChallengeHitmanState_run_Frame, direction), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_ApproachAndFaceTarget_fc = { M11_M11_Bartenderassassin_ApproachAndFaceTarget, sizeof(M11_M11_Bartenderassassin_ApproachAndFaceTarget_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_ApproachAndFaceTarget_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_WalkToDuelRoomState_enter_fc = { M11_M11_Bartenderassassin_WalkToDuelRoomState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderassassin_WalkToDuelRoomState_run_fc = { M11_M11_Bartenderassassin_WalkToDuelRoomState_run, sizeof(M11_M11_Bartenderassassin_WalkToDuelRoomState_run_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderassassin_WalkToDuelRoomState_run_Frame, frameFlags), 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_root = { &M11_M11_Bartenderassassin_root_run_fc, &M11_M11_Bartenderassassin_root_enter_fc, 0, 0, M11_M11_Bartenderassassin_functions, 1, 7, &Alllevels_Armedbartender_root, 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_DuelState = { &M11_M11_Bartenderassassin_DuelState_run_fc, &M11_M11_Bartenderassassin_DuelState_enter_fc, &M11_M11_Bartenderassassin_DuelState_destroy_fc, M11_M11_Bartenderassassin_DuelState_messages, M11_M11_Bartenderassassin_DuelState_functions, 2, 7, &M11_M11_Bartenderassassin_root, 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_DuelBeginDialogState = { &M11_M11_Bartenderassassin_DuelBeginDialogState_run_fc, &M11_M11_Bartenderassassin_DuelBeginDialogState_enter_fc, 0, M11_M11_Bartenderassassin_DuelBeginDialogState_messages, M11_M11_Bartenderassassin_functions, 2, 7, &M11_M11_Bartenderassassin_root, 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_BartenderRoutineState = { &M11_M11_Bartenderassassin_BartenderRoutineState_run_fc, &M11_M11_Bartenderassassin_BartenderRoutineState_enter_fc, &M11_M11_Bartenderassassin_BartenderRoutineState_destroy_fc, M11_M11_Bartenderassassin_BartenderRoutineState_messages, M11_M11_Bartenderassassin_functions, 3, 7, &M11_M11_Bartenderassassin_state3, 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_state3 = { &SuspendState_run_fc, &M11_M11_Bartenderassassin_state3_enter_fc, 0, M11_M11_Bartenderassassin_BartenderRoutineState_messages, M11_M11_Bartenderassassin_functions, 2, 7, &M11_M11_Bartenderassassin_root, 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_PickUpDrinkState = { &M11_M11_Bartenderassassin_PickUpDrinkState_run_fc, 0, &M11_M11_Bartenderassassin_PickUpDrinkState_destroy_fc, M11_M11_Bartenderassassin_BartenderRoutineState_messages, M11_M11_Bartenderassassin_functions, 4, 7, &M11_M11_Bartenderassassin_DeactivateCheckAreaState, 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_DeactivateCheckAreaState = { &SuspendState_run_fc, &M11_M11_Bartenderassassin_DeactivateCheckAreaState_enter_fc, 0, M11_M11_Bartenderassassin_BartenderRoutineState_messages, M11_M11_Bartenderassassin_functions, 3, 7, &M11_M11_Bartenderassassin_state3, 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_ServeGuestState = { &M11_M11_Bartenderassassin_ServeGuestState_run_fc, &M11_M11_Bartenderassassin_ServeGuestState_enter_fc, &M11_M11_Bartenderassassin_ServeGuestState_destroy_fc, M11_M11_Bartenderassassin_BartenderRoutineState_messages, M11_M11_Bartenderassassin_functions, 4, 7, &M11_M11_Bartenderassassin_DeactivateCheckAreaState, 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_ChallengeHitmanState = { &M11_M11_Bartenderassassin_ChallengeHitmanState_run_fc, &M11_M11_Bartenderassassin_ChallengeHitmanState_enter_fc, 0, 0, M11_M11_Bartenderassassin_functions, 2, 7, &M11_M11_Bartenderassassin_root, 0 };
const STATECONTROLLER M11_M11_Bartenderassassin_WalkToDuelRoomState = { &M11_M11_Bartenderassassin_WalkToDuelRoomState_run_fc, &M11_M11_Bartenderassassin_WalkToDuelRoomState_enter_fc, 0, M11_M11_Bartenderassassin_WalkToDuelRoomState_messages, M11_M11_Bartenderassassin_functions, 2, 7, &M11_M11_Bartenderassassin_root, 0 };
static const SCRIPTIMPORT M11_M11_Bartenderassassin_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Bartenderassassin_statics[] = { { SGST_END, 0, 0 } };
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
    u8 unknown4[56];
} M11_M11_Bartenderassassin_DuelState_Variables;
typedef char check_m11_m11_bartenderassassin_duelstate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderassassin_DuelState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Bartenderassassin_DuelState_Variables duelState;
    Alllevels_Armed_StateVariables inherited;
} M11_M11_Bartenderassassin_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Bartenderassassin = {
    "M11_M11_Bartenderassassin",
    sizeof(M11_M11_Bartenderassassin_Variables),
    sizeof(M11_M11_Bartenderassassin_StateVariables),
    &M11_M11_Bartenderassassin_root,
    &__ob_script_Alllevels_Armedbartender,
    M11_M11_Bartenderassassin_virtual_states,
    0,
    M11_M11_Bartenderassassin_Initialize,
    M11_M11_Bartenderassassin_statics,
    M11_M11_Bartenderassassin_Imports,
    M11_M11_Bartenderassassin_StaticImports,
    M11_M11_Bartenderassassin_UnpackResources,
    M11_M11_Bartenderassassin_UnpackStaticResources,
    M11_M11_Bartenderassassin_properties
};


f32 M11_M11_Bartenderassassin_StartDuelSpotlights(ScriptState *pSS) {
    enum { DuelRequested = 1 << 1 };
    typedef struct {
        u8 spotlight;
        u8 enabled;
    } SpotlightMessage;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        variables->doorSignalled = 0;
        {
            SpotlightMessage message = { 1, 0 };
            SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controlspotlight, &message, pSS->m_rThis);
        }
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    }
    case 2: {
        SpotlightMessage message = { 3, 1 };
        SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controlspotlight, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    }
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_DuelState_F194(ScriptState *pSS) {
    enum { DuelRequested = 1 << 1 };
    typedef struct {
        u8 spotlight;
        u8 enabled;
    } SpotlightMessage;
    static const SpotlightMessage kCue = { 4, 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;
    SpotlightMessage message;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->doorSignalled = 0;
        message = *(const volatile SpotlightMessage *)&kCue;
        SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controlspotlight, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_SwitchDuelSpotlightToFinalCue(ScriptState *pSS) {
    enum { DuelRequested = 1 << 1 };
    typedef struct {
        u8 spotlight;
        u8 enabled;
    } SpotlightMessage;
    static const SpotlightMessage kCue = { 5, 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;
    SpotlightMessage message;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->doorSignalled = 0;
        message = *(const volatile SpotlightMessage *)&kCue;
        SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controlspotlight, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M11_M11_Bartenderassassin_DuelState_F193_Frame M11_M11_Bartenderassassin_DuelState_F193;
    M11_M11_Bartenderassassin_DuelState_F195_Frame M11_M11_Bartenderassassin_DuelState_F195;
} M11_M11_Bartenderassassin_DuelState_F192_Children;

f32 M11_M11_Bartenderassassin_DuelState_F192(ScriptState *pSS) {
    enum { DoorSignalled = 1 << 2 };
    typedef enum { ApproachResultUnset } ApproachOutcome;
    typedef struct {
        LocalVarEntry header;
        u8 walkToPoint : 1;
        u8 : 7;
        s8 spotlight;
        s8 lastPoint;
        s8 firstPoint;
        f32 waitTime;
        u8 reachedHitman : 1;
        u8 : 7;
        s8 point;
        s32 pickedPoint;
        f32 deadline;
        ApproachOutcome pointApproachResult;
        ApproachOutcome firstApproachResult;
    } RoutineFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 reached : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    typedef struct {
        s8 spotlight;
        u8 activate;
        u8 immediately;
    } DoorLightsRequest;
    typedef struct {
        u8 spotlight;
        u8 enabled;
    } SpotlightMessage;
    enum { NoSpotlight = 99 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    RoutineFrame *routine = (RoutineFrame *)pFrame;
    volatile RoutineFrame *live = (volatile RoutineFrame *)pFrame;
    const M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Bartenderassassin_DuelState_F192_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_DuelState_F192_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (live->walkToPoint) {
            ((volatile ApproachArguments *)pFrame->m_pNextVariables)->target =
                ScriptImports.Zlist__Getref(variables->duelSpots, live->firstPoint);
            ((volatile ApproachArguments *)pFrame->m_pNextVariables)->callback = NULL;
            ((volatile ApproachArguments *)pFrame->m_pNextVariables)->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3:
lights:
        if (live->spotlight != NoSpotlight) {
            {
                DoorLightsRequest request = { live->spotlight, 0, 1 };

                SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controldoor, &request, pSS->m_rThis);
            }
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 4: {
        static const SpotlightMessage kCue = { 2, 1 };
        SpotlightMessage cue = *(const volatile SpotlightMessage *)&kCue;

        SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controlspotlight, &cue, pSS->m_rThis);
    }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        routine->deadline = ScriptImports.Engine__Gettime() + live->waitTime;
    case 6:
    case 7:
    case 13:
        if (live->deadline <= ScriptImports.Engine__Gettime() && (variables->duelFlags & DoorSignalled)) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        ((volatile M11_M11_Bartenderassassin_DuelState_F195_Frame *)pFrame->m_pNextVariables)->first = live->firstPoint;
        ((volatile M11_M11_Bartenderassassin_DuelState_F195_Frame *)pFrame->m_pNextVariables)->last = live->lastPoint;
        __ob_rt_call(pSS, pFrame, 9, &M11_M11_Bartenderassassin_DuelState_F195_fc);
        return SC_CONTINUE;
    case 2:
        live->firstApproachResult = ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->result;
        {
            DoorLightsRequest request = { live->spotlight + 1, 1, 0 };

            SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controldoor, &request, pSS->m_rThis);
        }
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
        goto lights;
    case 9:
        routine->pickedPoint = ((M11_M11_Bartenderassassin_DuelState_F195_Frame *)pFrame->m_pNextVariables)->pickedPoint;
        routine->point = live->pickedPoint;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->target =
            ScriptImports.Zlist__Getref(variables->duelSpots, live->point);
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->callback = &M11_M11_Bartenderassassin_DuelState_F193_fc;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 10:
        live->pointApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 0;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 11:
        live->reachedHitman = ((const ApproachPointArguments *)pFrame->m_pNextVariables)->reached;
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 0.3f;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 12:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 14:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    M11_M11_Bartenderassassin_ChooseDuelSpot_Frame M11_M11_Bartenderassassin_ChooseDuelSpot;
    M11_M11_Bartenderassassin_DuelState_F196_Frame M11_M11_Bartenderassassin_DuelState_F196;
} M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Children;

f32 M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor(ScriptState *pSS) {
    enum { DoorSignalled = 1 << 2 };
    typedef enum { MoveResultUnset } MoveOutcome;
    typedef struct {
        LocalVarEntry header;
        u8 walkToPoint : 1;
        u8 : 7;
        s8 spotlight;
        s8 lastPoint;
        s8 firstPoint;
        f32 waitTime;
        f32 deadline;
        v3 waitPosition;
        v3 spotPosition;
        MoveOutcome walkResult;
        MoveOutcome approachResult;
        MoveOutcome moveResult;
        v3 destination;
    } RoutineFrame;
    typedef struct {
        s8 spotlight;
        u8 activate;
        u8 immediately;
    } DoorLightsRequest;
    enum { NoSpotlight = 99 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile RoutineFrame *routine = (volatile RoutineFrame *)pFrame;
    const M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (routine->walkToPoint) {
            ((volatile M11_M11_Bartenderassassin_ChooseDuelSpot_Frame *)pFrame->m_pNextVariables)->firstSpot = routine->firstPoint;
            ((volatile M11_M11_Bartenderassassin_ChooseDuelSpot_Frame *)pFrame->m_pNextVariables)->lastSpot = routine->lastPoint;
            __ob_rt_call(pSS, pFrame, 2, &M11_M11_Bartenderassassin_ChooseDuelSpot_fc);
            return SC_CONTINUE;
        }
lights:
        if (routine->spotlight != NoSpotlight) {
            {
                DoorLightsRequest request = { routine->spotlight, 0, 1 };

                SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controldoor, &request, pSS->m_rThis);
            }
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        }
    case 6:
        routine->deadline = ScriptImports.Engine__Gettime() + routine->waitTime;
    case 7:
    case 8:
    case 11:
        if (routine->deadline <= ScriptImports.Engine__Gettime() && (variables->duelFlags & DoorSignalled)) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        ((volatile M11_M11_Bartenderassassin_ChooseDuelSpot_Frame *)pFrame->m_pNextVariables)->firstSpot = routine->firstPoint;
        ((volatile M11_M11_Bartenderassassin_ChooseDuelSpot_Frame *)pFrame->m_pNextVariables)->lastSpot = routine->lastPoint;
        __ob_rt_call(pSS, pFrame, 10, &M11_M11_Bartenderassassin_ChooseDuelSpot_fc);
        return SC_CONTINUE;
    case 2:
        routine->spotPosition = ((M11_M11_Bartenderassassin_ChooseDuelSpot_Frame *)pFrame->m_pNextVariables)->standPosition;
        routine->destination = routine->spotPosition;
        ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->targetPos = routine->destination;
        ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 3:
        routine->walkResult = ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        routine->moveResult = routine->walkResult;
        {
            DoorLightsRequest request = { routine->spotlight + 1, 1, 0 };

            SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controldoor, &request, pSS->m_rThis);
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination = routine->destination;
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 5:
        routine->approachResult = ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        routine->moveResult = routine->approachResult;
        goto lights;
    case 10:
        routine->waitPosition = ((M11_M11_Bartenderassassin_ChooseDuelSpot_Frame *)pFrame->m_pNextVariables)->standPosition;
        routine->destination = routine->waitPosition;
        ((volatile M11_M11_Bartenderassassin_DuelState_F196_Frame *)pFrame->m_pNextVariables)->position = routine->destination;
        ((volatile M11_M11_Bartenderassassin_DuelState_F196_Frame *)pFrame->m_pNextVariables)->duration = 6.0f;
        __ob_rt_call(pSS, pFrame, 11, &M11_M11_Bartenderassassin_DuelState_F196_fc);
        return SC_CONTINUE;
    case 12:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    Alllevels_Perceptionconverter_SetScriptPriority_Frame Alllevels_Perceptionconverter_SetScriptPriority;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
} M11_M11_Bartenderassassin_DuelState_enter_Children;

f32 M11_M11_Bartenderassassin_DuelState_enter(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BartenderAssassinVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *defaultState;
        u8 pad_02C[8];
        const STATECONTROLLER *combatState;
        u8 pad_038[0x2A8];
        f32 baseHitpoints;
        u8 pad_2E4[4];
        REF dualController;
    };
    struct CombatState {
        FlagBits8 flags;
        s8 coverIndex;
    };
    struct DoorCommandPayload {
        s8 doorIndex;
        s8 lockFlag;
        s8 openFlag;
    };
    struct ZoneCommandPayload {
        s8 zoneIndex;
        s8 enableFlag;
    };
    struct LightCommandPayload {
        s8 enableFlag;
    };
    struct AddTargetArgs {
        LocalVarEntry header;
        REF target;
        s32 info;
        s32 level;
        s32 type;
    };
    struct SuitTargetArgs {
        LocalVarEntry header;
        REF suit;
        REF target;
    };
    struct ResetArg {
        LocalVarEntry header;
        u32 value;
    };
    typedef char check_barass_s1_enter_layout[(sizeof(void *) != 4 || (sizeof(struct BartenderAssassinVars) == 0x2EC && sizeof(struct CombatState) == 0x02 && sizeof(struct DoorCommandPayload) == 0x03 && sizeof(struct ZoneCommandPayload) == 0x02 && sizeof(struct LightCommandPayload) == 0x01 && sizeof(struct AddTargetArgs) == 0x24 && sizeof(struct SuitTargetArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bartenderassassin_Variables *vars = pSS->m_pScriptVariables;
    struct CombatState *state = (struct CombatState *)pSS->m_pStateVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Bartenderassassin_DuelState_enter_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_DuelState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        static const struct DoorCommandPayload kDoorArgs = { -1, 1, 0 };
        static const struct ZoneCommandPayload kZoneArgs = { -1, 0 };
        struct DoorCommandPayload doorArgs;
        struct ZoneCommandPayload zoneArgs;
        struct LightCommandPayload lightArg;
        volatile Alllevels_Perceptionconverter_StorePerception_Frame *addArgs;
        state->flags.b0 = 0;
        state->coverIndex = -1;
        state->flags.b1 = 0;
        vars->idleState = pSS->m_pStateController;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        vars->respondToThreat = pSS->m_pStateController;
        lightArg.enableFlag = 0;
        SF.SendScriptCommand(vars->spotlightController, MSG_evm11_dual_controlenvironmentlight, &lightArg, pSS->m_rThis);
        doorArgs = *(const volatile struct DoorCommandPayload *)&kDoorArgs;
        SF.SendScriptCommand(vars->spotlightController, MSG_evm11_dual_controldoor, &doorArgs, pSS->m_rThis);
        zoneArgs = *(const volatile struct ZoneCommandPayload *)&kZoneArgs;
        SF.SendScriptCommand(vars->spotlightController, MSG_evm11_dual_controlspotlight, &zoneArgs, pSS->m_rThis);
        addArgs = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
        addArgs->type = ePerceptionType_HitmanVisible;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        addArgs->level = eInterestlevel_Threatening;
        addArgs->target = Alllevels_Perceptionconverter_savedHitman;
        addArgs->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    }
    case 2: {
        Alllevels_Perceptionconverter_SetFightTarget_Frame *suitArgs = (Alllevels_Perceptionconverter_SetFightTarget_Frame *)pFrame->m_pNextVariables;
        suitArgs->target = Alllevels_Perceptionconverter_savedHitman;
        suitArgs->dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetFightTarget_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((volatile Alllevels_Perceptionconverter_SetScriptPriority_Frame *)pFrame->m_pNextVariables)->priority = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_SetScriptPriority_fc);
        return SC_CONTINUE;
    case 4:
        ScriptImports.Zhm3Actor__Sethitpoints(pSS->m_rThis, vars->baseHitpoints * 5.0f);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_DuelState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_ChooseDuelSpot(ScriptState *pSS) {
    typedef struct {
        u8 smallDuelSpot : 1;
        u8 : 7;
        s8 chosenSpot;
    } DuelSpotState;
    typedef struct {
        LocalVarEntry header;
        v3 standPosition;
        s8 lastSpot;
        s8 firstSpot;
        u8 padding[2];
        s8 spot;
        s8 bestSpot;
        f32 ownDistance;
        f32 sidePenalty;
        f32 alignment;
        f32 score;
        f32 bestDistance;
        f32 hitmanDistance;
        f32 bestScore;
        REF spotObject;
        REF hitman;
        v3 spotSize;
        v3 bestDirection;
        v3 lineStart;
        v3 lineEnd;
        v3 spotDirection;
        v3 hitmanDirection;
        v3 hitmanPosition;
    } DuelSpotFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DuelSpotFrame *search = (DuelSpotFrame *)pFrame;
    volatile M11_M11_Bartenderassassin_ChooseDuelSpot_Frame *live = (volatile M11_M11_Bartenderassassin_ChooseDuelSpot_Frame *)pFrame;
    const M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;
    DuelSpotState *state = pSS->m_pStateVariables;
    v3 position;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        live->hitman = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposition(&search->hitmanPosition, live->hitman);
        ScriptImports.Zgeom__Getposition(&position, pSS->m_rThis);
        ScriptImports.Math__Vsub(&search->hitmanDirection, &position, &search->hitmanPosition);
        ScriptImports.Math__Vnorm(&search->hitmanDirection);
        live->bestSpot = -1;
        live->bestScore = -1000000.0f;
        live->bestDistance = 0.0f;
        live->spot = live->firstSpot;
        for (;;) {
        case 2:
        case 4:
            if (live->spot > live->lastSpot) {
                break;
            }
            if (live->spot != state->chosenSpot) {
                live->spotObject = ScriptImports.Zlist__Getref(variables->duelSpots, live->spot);
                ScriptImports.Zgeom__Getposition(&position, live->spotObject);
                ScriptImports.Math__Vsub(&search->spotDirection, &position, &search->hitmanPosition);
                ScriptImports.Math__Vnorm(&search->spotDirection);
                live->hitmanDistance = ScriptImports.Scene__Getdistancebetweenobjects(Alllevels_Perceptionconverter_savedHitman, ScriptImports.Zlist__Getref(variables->duelSpots, live->spot));
                live->ownDistance = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, ScriptImports.Zlist__Getref(variables->duelSpots, live->spot));
                live->alignment = ScriptImports.Math__Vdot(&search->spotDirection, &search->hitmanDirection);
                live->alignment = live->alignment >= 0.0f ? live->alignment : -live->alignment;
                live->sidePenalty = live->hitmanDistance * (1.0f - live->alignment);
                live->score = live->hitmanDistance - live->ownDistance + live->sidePenalty;
                if (live->score > live->bestScore) {
                    live->bestSpot = live->spot;
                    live->bestScore = live->score;
                    live->bestDistance = live->hitmanDistance;
                    ScriptImports.Math__Vcpy(&search->bestDirection, &search->spotDirection);
                    ScriptImports.Zgeom__Getsize(&search->spotSize, live->spotObject);
                    state->smallDuelSpot = live->y < 75.0f;
                }
            }
        case 3:
            live->spot++;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        state->chosenSpot = live->bestSpot;
        ScriptImports.Math__Vaddscalar(&search->lineStart, &search->hitmanPosition, &search->bestDirection, live->bestDistance + 200.0f);
        live->lineStart.y -= 40.0f;
        live->lineEnd = live->lineStart;
        live->lineEnd.y += 150.0f;
        ScriptImports.Debugfunctions__Displaypermanentscriptlinefrompos(&search->lineStart, &search->lineEnd, -1);
        search->standPosition = live->lineStart;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight(ScriptState *pSS) {
    enum { DuelRequested = 1 << 1 };
    typedef struct {
        u8 spotlight;
        u8 enabled;
    } SpotlightMessage;
    static const SpotlightMessage kCue = { 1, 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;
    SpotlightMessage message;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(Alllevels_Human_DrawWeapon_Frame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_DrawWeapon_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1.5f;
    case 2:
        ((volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->waitForLinkAction = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 0.5f;
    case 4:
        message = *(const volatile SpotlightMessage *)&kCue;
        SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controlspotlight, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 2.5f;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_DuelState_F195(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_DuelState_F195_Frame *frame;
    const volatile M11_M11_Bartenderassassin_DuelState_F195_Frame *vframe;
    s32 first2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Bartenderassassin_DuelState_F195_Frame *)pFrame;
    vframe = (const volatile M11_M11_Bartenderassassin_DuelState_F195_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        first2 = vframe->first;
        frame->last2 = (s32)((f32)first2 + (ScriptImports.Engine__Random() * (f32)((vframe->last - vframe->first) + 1)));
        if (vframe->last2 > vframe->last) {
            frame->last2 = vframe->last;
        }
        frame->pickedPoint = vframe->last2;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Bartenderassassin_DuelState_on_evm11_dualroomafteradoor(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->doorSignalled = 1;
}

void M11_M11_Bartenderassassin_DuelState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_dualroomafteradoor:
        M11_M11_Bartenderassassin_DuelState_on_evm11_dualroomafteradoor(pSS, msg, pData);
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
    M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Frame M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor;
    M11_M11_Bartenderassassin_DuelState_F192_Frame M11_M11_Bartenderassassin_DuelState_F192;
    LocalVarEntry header;
    M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight_Frame M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight;
} M11_M11_Bartenderassassin_DuelState_run_Children;

f32 M11_M11_Bartenderassassin_DuelState_run(ScriptState *pSS) {
    enum { DuelRequested = 1 << 1 };
    typedef volatile struct {
        LocalVarEntry header;
        u8 walkToPoint : 1;
        u8 : 7;
        s8 spotlight;
        s8 lastPoint;
        s8 firstPoint;
        f32 waitTime;
    } RoutineArguments;
    typedef char check_routine_layout[(sizeof(void *) != 4 || sizeof(RoutineArguments) == 0x1c) ? 1 : -1];
    enum { NoSpotlight = 99 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M11_M11_Bartenderassassin_DuelState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_DuelState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (variables->phase == 0.0f) {
            ((volatile M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight_Frame *)pFrame->m_pNextVariables)->spotlight = 0;
            ((volatile M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight_Frame *)pFrame->m_pNextVariables)->walkToPoint = 0;
            __ob_rt_call(pSS, pFrame, 2, &M11_M11_Bartenderassassin_PullWeaponAndCueSpotlight_fc);
            return SC_CONTINUE;
        }
        if (variables->phase == 1.0f) {
            ((RoutineArguments *)pFrame->m_pNextVariables)->firstPoint = 0;
            ((RoutineArguments *)pFrame->m_pNextVariables)->lastPoint = 0;
            ((volatile M11_M11_Bartenderassassin_DuelState_F192_Frame *)pFrame->m_pNextVariables)->waitTime = 17.0f;
            ((RoutineArguments *)pFrame->m_pNextVariables)->spotlight = NoSpotlight;
            ((volatile M11_M11_Bartenderassassin_DuelState_F192_Frame *)pFrame->m_pNextVariables)->walkToPoint = 0;
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Bartenderassassin_DuelState_F192_fc);
            return SC_CONTINUE;
        }
        if (variables->phase == 2.0f) {
            ((RoutineArguments *)pFrame->m_pNextVariables)->firstPoint = 3;
            ((RoutineArguments *)pFrame->m_pNextVariables)->lastPoint = 3;
            ((volatile M11_M11_Bartenderassassin_DuelState_F192_Frame *)pFrame->m_pNextVariables)->waitTime = 12.0f;
            ((RoutineArguments *)pFrame->m_pNextVariables)->spotlight = 0;
            ((volatile M11_M11_Bartenderassassin_DuelState_F192_Frame *)pFrame->m_pNextVariables)->walkToPoint = 1;
            __ob_rt_call(pSS, pFrame, 5, &M11_M11_Bartenderassassin_DuelState_F192_fc);
            return SC_CONTINUE;
        }
        if (variables->phase == 3.0f) {
            ((RoutineArguments *)pFrame->m_pNextVariables)->firstPoint = 7;
            ((RoutineArguments *)pFrame->m_pNextVariables)->lastPoint = 8;
            ((volatile M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Frame *)pFrame->m_pNextVariables)->waitTime = 12.0f;
            ((RoutineArguments *)pFrame->m_pNextVariables)->spotlight = 1;
            ((volatile M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Frame *)pFrame->m_pNextVariables)->walkToPoint = 1;
            __ob_rt_call(pSS, pFrame, 7, &M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_fc);
            return SC_CONTINUE;
        }
        if (variables->phase == 4.0f) {
            ((RoutineArguments *)pFrame->m_pNextVariables)->firstPoint = 7;
            ((RoutineArguments *)pFrame->m_pNextVariables)->lastPoint = 8;
            ((volatile M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Frame *)pFrame->m_pNextVariables)->waitTime = 1000000.0f;
            ((RoutineArguments *)pFrame->m_pNextVariables)->spotlight = 2;
            ((volatile M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_Frame *)pFrame->m_pNextVariables)->walkToPoint = 0;
            __ob_rt_call(pSS, pFrame, 9, &M11_M11_Bartenderassassin_ApproachDuelSpotAndSignalDoor_fc);
            return SC_CONTINUE;
        }
    case 9:
    default:
nextPhase:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 2:
        variables->phase = 1.0f;
        goto nextPhase;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Bartenderassassin_StartDuelSpotlights_fc);
        return SC_CONTINUE;
    case 4:
        variables->phase = 2.0f;
        goto nextPhase;
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M11_M11_Bartenderassassin_DuelState_F194_fc);
        return SC_CONTINUE;
    case 6:
        variables->phase = 3.0f;
        goto nextPhase;
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M11_M11_Bartenderassassin_SwitchDuelSpotlightToFinalCue_fc);
        return SC_CONTINUE;
    case 8:
        variables->phase = 4.0f;
        goto nextPhase;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M11_M11_Bartenderassassin_DuelState_F193_Frame M11_M11_Bartenderassassin_DuelState_F193;
} M11_M11_Bartenderassassin_DuelState_F196_Children;

f32 M11_M11_Bartenderassassin_DuelState_F196(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BartenderAssassinVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_Variables, closeDistance)];
        f32 closeDistance;
    };
    struct CombatState {
        FlagBits8 flags;
    };
    struct CoverFireFrame {
        LocalVarEntry header;
        volatile f32 timeout;
        v3 coverPos;
        volatile FlagBits8 flags;
        u8 pad_25[3];
        volatile f32 distance;
        volatile f32 startTime;
        s32 moveResult;
    };
    struct MoveToPosArgs {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *callback;
        v3 targetPos;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct AimArgs {
        LocalVarEntry header;
        f32 duration;
        uptr target;
    };
    struct TargetRefArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct ShootTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    typedef char check_barass_s1_f196_layout[(sizeof(void *) != 4 || (sizeof(struct BartenderAssassinVars) == 0x2E0 && sizeof(struct CoverFireFrame) == 0x34 && sizeof(struct MoveToPosArgs) == 0x28 && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct AimArgs) == 0x1C && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct ShootTargetArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BartenderAssassinVars *vars = (const struct BartenderAssassinVars *)pSS->m_pScriptVariables;
    struct CombatState *state = (struct CombatState *)pSS->m_pStateVariables;
    struct CoverFireFrame *frame = (struct CoverFireFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Bartenderassassin_DuelState_F196_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_DuelState_F196_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToPosArgs *moveArgs = (volatile struct MoveToPosArgs *)pFrame->m_pNextVariables;
        moveArgs->targetPos = *(const volatile v3 *)&frame->coverPos;
        moveArgs->callback = &M11_M11_Bartenderassassin_DuelState_F193_fc;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        frame->moveResult = ((const struct MoveToPosArgs *)faceArgs)->result;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct AimArgs *aimArgs = (volatile struct AimArgs *)faceArgs;
        frame->flags.b2 = faceArgs->result.b0;
        aimArgs->target = Alllevels_Perceptionconverter_savedHitman;
        aimArgs->duration = 0.3f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 4:
        ((volatile struct TargetRefArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 5:
        frame->flags.b3 = (ScriptImports.Engine__Random() < 0.5f) ? 1 : 0;
        if (frame->flags.b3 || state->flags.b0) {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 6: {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        }
    case 7:
        frame->distance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        state->flags.b1 = 0;
        frame->startTime = -999.0f;
        frame->flags.b4 = 0;
        for (;;) {
        case 8:
        case 9:
            if (state->flags.b1 || frame->distance <= vars->closeDistance) {
                break;
            }
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        case 10: {
            volatile struct AimArgs *aimArgs;
            if (!frame->flags.b4) {
                frame->startTime = ScriptImports.Engine__Gettime();
                frame->flags.b4 = 1;
            }
            aimArgs = (volatile struct AimArgs *)pFrame->m_pNextVariables;
            aimArgs->target = Alllevels_Perceptionconverter_savedHitman;
            aimArgs->duration = 0.3f;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_AimWeaponAtObject_fc);
            return SC_CONTINUE;
        }
        case 11:
            ((volatile struct TargetRefArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 12: {
            volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
            faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
            faceArgs->flags.b0 = 0;
            ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 13: {
            struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
            volatile struct ShootTargetArgs *shootArgs = (volatile struct ShootTargetArgs *)faceArgs;
            frame->flags.b0 = faceArgs->result.b0;
            shootArgs->target = Alllevels_Perceptionconverter_savedHitman;
            shootArgs->duration = 999.0f;
            shootArgs->flags.b0 = 1;
            ((volatile struct ShootTargetArgs *)pFrame->m_pNextVariables)->flags.b1 = 0;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_AimAtTargetOrPosition_fc);
            return SC_CONTINUE;
        }
        case 14:
            frame->flags.b1 = ((const struct ShootTargetArgs *)pFrame->m_pNextVariables)->result.b0;
            frame->distance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
            frame->flags.b5 = (frame->timeout < (ScriptImports.Engine__Gettime() - frame->startTime)) ? 1 : 0;
            if (frame->flags.b4 && frame->flags.b5) {
                state->flags.b1 = 1;
            }
        }
    case 15:
        ((volatile struct TargetRefArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 16: {
        volatile struct AimArgs *aimArgs = (volatile struct AimArgs *)pFrame->m_pNextVariables;
        aimArgs->target = 0;
        aimArgs->duration = 0.0f;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 17:
        if (frame->flags.b3 || state->flags.b0) {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
        break;
    case 18:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M11_M11_Bartenderassassin_DuelState_F193_Children;

f32 M11_M11_Bartenderassassin_DuelState_F193(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_DuelState_F193_Frame *frame;
    volatile M11_M11_Bartenderassassin_DuelState_F193_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Bartenderassassin_DuelState_F193_Frame *)pFrame;
    vframe = (volatile M11_M11_Bartenderassassin_DuelState_F193_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Bartenderassassin_DuelState_F193_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_DuelState_F193_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 0.5f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->aimTolerance = 999.0f;
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->skipAimCheck = 1;
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->turnToTarget = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    case 4:
        vframe->callResult = (frame->callResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_DuelBeginDialogState_enter(ScriptState *pSS) {
    s32 messageData;
    v3 *direction;
    M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame *next;
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_DuelBeginDialogState_enter_Frame *frame;
    const volatile M11_M11_Bartenderassassin_DuelBeginDialogState_enter_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    v3 *position;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Bartenderassassin_DuelBeginDialogState_enter_Frame *)pFrame;
    vframe = (const volatile M11_M11_Bartenderassassin_DuelBeginDialogState_enter_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        position = &frame->position;
        direction = &frame->direction;
        ScriptImports.Zactor__Stoppath(pSS->m_rThis);
        pScriptVariables->idleState = &M11_M11_Bartenderassassin_DuelState;
        ScriptImports.Silevelcontrol__Copyhmtoref(pScriptVariables->pos);
        pScriptVariables->flag2D8_0 = 0;
        frame->duelSpot = pScriptVariables->duelSpot;
        ScriptImports.Zgeom__Getposdir(vframe->duelSpot, position, direction);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, position, direction);
        ScriptImports.Pathfinder__Teleportboid(pSS->m_rThis, position);
        messageData = 0;
        SF.SendCommand(pScriptVariables->duelDoor, MSG_doorclose, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        SF.SendCommand(pScriptVariables->duelDoor, MSG_msg_lockdoor, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm11_startduelmusic, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        next = (M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame *)pFrame->m_pNextVariables;
        next->frameFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

void M11_M11_Bartenderassassin_DuelBeginDialogState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->duelRequested = 1;
}

void M11_M11_Bartenderassassin_DuelBeginDialogState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M11_M11_Bartenderassassin_DuelBeginDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_cutend:
        M11_M11_Bartenderassassin_DuelBeginDialogState_on_cutend(pSS, MSG_cutend, pData);
        return;
    case MSG_perception:
        M11_M11_Bartenderassassin_DuelBeginDialogState_on_perception(pSS, MSG_perception, pData);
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

f32 M11_M11_Bartenderassassin_DuelBeginDialogState_run(ScriptState *pSS) {
    enum { DuelRequested = 1 << 1 };
    typedef struct {
        LocalVarEntry header;
        v3 direction;
        v3 position;
        REF spot;
    } DuelFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;
    DuelFrame *frame = (DuelFrame *)pFrame;
    volatile DuelFrame *vframe = (volatile DuelFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Dialog__Startdialog(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M11/Dialogue/BartenderAssassinDuelBegin/M11_BADB_", "BarAss", "HM");
    case 2:
    case 3:
    case 5:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.05f;
        }
    case 6: {
        REF self = pSS->m_rThis;
        SF.SendCommand(variables->cutSequence, MSG_cutsequence_startscene, &self, self);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.1f;
    case 8:
        frame->spot = ScriptImports.Zlist__Getref(variables->duelSpots, 0);
        ScriptImports.Zgeom__Getposdir(vframe->spot, &frame->position, &frame->direction);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, &frame->position, &frame->direction);
        ScriptImports.Pathfinder__Teleportboid(pSS->m_rThis, &frame->position);
    case 9:
        if (!(variables->duelFlags & DuelRequested) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 9;
            return SC_YIELD;
        }
        variables->duelRequested = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Bartenderassassin_DuelState;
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

f32 M11_M11_Bartenderassassin_root_enter(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armedbartender_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->phase = 0.0f;
        pScriptVariables->closeDistance = 500.0f;
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->flag2D8_4 = 0;
        pScriptVariables->enteredCheckArea = 0;
        pScriptVariables->flag2D8_0 = 0;
        pScriptVariables->doorSignalled = 1;
        pScriptVariables->duelRequested = 0;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->ignoreNotoriety = 1;
        pScriptVariables->idleState = &M11_M11_Bartenderassassin_BartenderRoutineState;
        messageData = 0;
        SF.SendCommand(pScriptVariables->duelDoor, MSG_doorclose, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(pScriptVariables->duelDoor, MSG_msg_lockdoor, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pScriptVariables->duelSpotCount = ScriptImports.Zlist__Getcount(pScriptVariables->duelSpots);
        ScriptImports.Zgeom__Copyobjectposdir(pScriptVariables->item2StartRef, pScriptVariables->item2);
        pScriptVariables->baseHitpoints = ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis);
        break;
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

void M11_M11_Bartenderassassin_Imports(ScriptState *pSS) {
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armedbartender_Imports(pSS);
    SF.Input(&pScriptVariables->duelSpot, sizeof(pScriptVariables->duelSpot));
    SF.Input(&pScriptVariables->duelDoor, sizeof(pScriptVariables->duelDoor));
    SF.Input(&pScriptVariables->importedRef2F8, sizeof(pScriptVariables->importedRef2F8));
    SF.Input(&pScriptVariables->pos, sizeof(pScriptVariables->pos));
    SF.Input(&pScriptVariables->firstCheckArea, sizeof(pScriptVariables->firstCheckArea));
    SF.Input(&pScriptVariables->secondCheckArea, sizeof(pScriptVariables->secondCheckArea));
    SF.Input(&pScriptVariables->duelRoomGuards, sizeof(pScriptVariables->duelRoomGuards));
    SF.Input(&pScriptVariables->duelSpots, sizeof(pScriptVariables->duelSpots));
    SF.Input(&pScriptVariables->spotlightController, sizeof(pScriptVariables->spotlightController));
    SF.Input(&pScriptVariables->item2, sizeof(pScriptVariables->item2));
    SF.Input(&pScriptVariables->item2StartRef, sizeof(pScriptVariables->item2StartRef));
    SF.Input(&pScriptVariables->importedRef310, sizeof(pScriptVariables->importedRef310));
    SF.Input(&pScriptVariables->serveGuestWaypoint, sizeof(pScriptVariables->serveGuestWaypoint));
    SF.Input(&pScriptVariables->cutSequence, sizeof(pScriptVariables->cutSequence));
    SF.Input(&pScriptVariables->lapDancer, sizeof(pScriptVariables->lapDancer));
}

f32 M11_M11_Bartenderassassin_BartenderRoutineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        SF.SendCommand(pScriptVariables->secondCheckArea, MSG_activate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_BartenderRoutineState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_BartenderRoutineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_RunBartenderRoutine_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_RunBartenderRoutine_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armedbartender_RunBartenderRoutine_fc);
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

f32 M11_M11_Bartenderassassin_state3_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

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

void M11_M11_Bartenderassassin_BartenderRoutineState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 triggerArea;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    triggerArea = payload->area;
    if (((triggerArea == pScriptVariables->firstCheckArea) || (triggerArea == pScriptVariables->secondCheckArea)) && (ScriptImports.Dialog__Isplaying() == 0)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Bartenderassassin_ChallengeHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Bartenderassassin_BartenderRoutineState_on_evm11_showgotosee(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->bartenderFlags & 1) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Bartenderassassin_ServeGuestState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Bartenderassassin_BartenderRoutineState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M11_M11_Bartenderassassin_BartenderRoutineState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_evm11_showgotosee:
        M11_M11_Bartenderassassin_BartenderRoutineState_on_evm11_showgotosee(pSS, MSG_evm11_showgotosee, pData);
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

f32 M11_M11_Bartenderassassin_DeactivateCheckAreaState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->secondCheckArea, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_PickUpDrinkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 owner;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        owner = ScriptImports.Item__Getowner(pScriptVariables->item2);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
    Alllevels_Human_PickUpDrinkWithLeftHand_Frame Alllevels_Human_PickUpDrinkWithLeftHand;
    Alllevels_Human_PutDownDrinkFromLeftHand_Frame Alllevels_Human_PutDownDrinkFromLeftHand;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Bartenderassassin_PickUpDrinkState_run_Children;

f32 M11_M11_Bartenderassassin_PickUpDrinkState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BartenderAssassinVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_Variables, item2)];
        REF weaponRef;
        u8 pad_308[SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_Variables, importedRef310) - SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_Variables, firstCheckArea)];
        REF weaponSpot;
        u32 pad_314;
        u8 pad_314Tail[SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_Variables, item2StartRef) - SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_Variables, duelSpots)];
        REF pickupSpot;
    };
    struct PickupWeaponFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_PickUpDrinkState_run_Frame, moveResult) - (SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_PickUpDrinkState_run_Frame, frameFlags) + 1)];
        SC_POINTER_TYPED_WORD(void *)moveResult;
        volatile REF pickupTarget;
    };
    struct MoveToPointArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct CheckItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        REF item;
    };
    struct EquipItemArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        u32 slot;
        u32 mode;
        REF item;
    };
    struct DropItemArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        REF item;
        REF target;
    };
    typedef char check_barass_s6_layout[(sizeof(void *) != 4 || (sizeof(struct BartenderAssassinVars) == 0x324 && sizeof(struct PickupWeaponFrame) == 0x20 && sizeof(struct MoveToPointArgs) == 0x24 && sizeof(struct CheckItemArgs) == 0x1C && sizeof(struct EquipItemArgs) == 0x24 && sizeof(struct DropItemArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BartenderAssassinVars *vars = (const struct BartenderAssassinVars *)pSS->m_pScriptVariables;
    struct PickupWeaponFrame *frame = (struct PickupWeaponFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Bartenderassassin_PickUpDrinkState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_PickUpDrinkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToPointArgs *moveArgs = (volatile struct MoveToPointArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->weaponSpot;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((const struct MoveToPointArgs *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Item__Getowner(vars->weaponRef) == 0) {
            volatile struct CheckItemArgs *checkArgs;
            frame->pickupTarget = vars->pickupSpot;
            ScriptImports.Zgeom__Copyobjectposdir(frame->pickupTarget, vars->weaponRef);
            checkArgs = (volatile struct CheckItemArgs *)pFrame->m_pNextVariables;
            checkArgs->item = vars->weaponRef;
            checkArgs->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpDrinkWithLeftHand_fc);
            return SC_CONTINUE;
        case 3: {
            struct CheckItemArgs *checkArgs = (struct CheckItemArgs *)pFrame->m_pNextVariables;
            frame->flags.b0 = checkArgs->result.b0;
            if (frame->flags.b0) {
                volatile struct EquipItemArgs *equipArgs = (volatile struct EquipItemArgs *)checkArgs;
                equipArgs->item = vars->weaponRef;
                equipArgs->slot = 2;
                equipArgs->mode = 2;
                equipArgs->flags.b0 = 1;
                ((volatile struct EquipItemArgs *)pFrame->m_pNextVariables)->flags.b1 = 0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_ConsumeItem_fc);
                return SC_CONTINUE;
            case 4: {
                volatile struct DropItemArgs *dropArgs = (volatile struct DropItemArgs *)pFrame->m_pNextVariables;
                dropArgs->item = vars->weaponRef;
                dropArgs->target = vars->pickupSpot;
                dropArgs->flags.b0 = 1;
                ((volatile struct DropItemArgs *)pFrame->m_pNextVariables)->flags.b1 = 1;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PutDownDrinkFromLeftHand_fc);
                return SC_CONTINUE;
            }
            }
        }
        }
    case 5: {
        volatile struct CheckItemArgs *checkArgs = (volatile struct CheckItemArgs *)pFrame->m_pNextVariables;
        checkArgs->item = vars->weaponRef;
        checkArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PickUpDrinkWithLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6: {
        struct CheckItemArgs *checkArgs = (struct CheckItemArgs *)pFrame->m_pNextVariables;
        frame->flags.b1 = checkArgs->result.b0;
        if (frame->flags.b1) {
            volatile struct EquipItemArgs *equipArgs = (volatile struct EquipItemArgs *)checkArgs;
            equipArgs->item = vars->weaponRef;
            equipArgs->slot = 1;
            equipArgs->mode = 0;
            equipArgs->flags.b0 = 1;
            ((volatile struct EquipItemArgs *)pFrame->m_pNextVariables)->flags.b1 = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_ConsumeItem_fc);
            return SC_CONTINUE;
        case 7: {
            volatile struct DropItemArgs *dropArgs = (volatile struct DropItemArgs *)pFrame->m_pNextVariables;
            dropArgs->item = vars->weaponRef;
            dropArgs->target = vars->pickupSpot;
            dropArgs->flags.b0 = 1;
            ((volatile struct DropItemArgs *)pFrame->m_pNextVariables)->flags.b1 = 1;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PutDownDrinkFromLeftHand_fc);
            return SC_CONTINUE;
        }
        }
    }
    case 8:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Bartenderassassin_BartenderRoutineState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M11_M11_Bartenderassassin_ServeGuestState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->readyToServe = 0;
        pScriptVariables->servingGuest = 0;
        pScriptVariables->glassRequested = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_ServeGuestState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->readyToServe = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Bartenderassassin_ServeGuestState_run_Children;

f32 M11_M11_Bartenderassassin_ServeGuestState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Bartenderassassin_ServeGuestState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Bartenderassassin_ServeGuestState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Bartenderassassin_ServeGuestState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_ServeGuestState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->serveGuestWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->callResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        vframe->index = 0;
    case 3:
    case 6:
loop_check:
        if (vframe->index < 5) {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Bartenderassassin_PickUpDrinkState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    case 5:
        vframe->index++;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto loop_check;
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
    LocalVarEntry header;
    M11_M11_Bartenderassassin_RevealAsTarget_Frame M11_M11_Bartenderassassin_RevealAsTarget;
} M11_M11_Bartenderassassin_HandleDeath_Children;

f32 M11_M11_Bartenderassassin_HandleDeath(ScriptState *pSS) {
    enum { DuelRequested = 1 << 1 };
    typedef struct {
        u8 spotlight;
        u8 enabled;
    } SpotlightMessage;
    typedef struct {
        u8 enabled;
    } EnvironmentLightMessage;
    static const SpotlightMessage kCue = { 0xFF, 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;
    EnvironmentLightMessage light;
    SpotlightMessage spotlight;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M11_M11_Bartenderassassin_HandleDeath_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_HandleDeath_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Bartenderassassin_RevealAsTarget_fc);
        return SC_CONTINUE;
    case 2:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        SF.SendScriptCommand(variables->spotlightController, MSG_evm11_bartenderdead, NULL, pSS->m_rThis);
        light.enabled = 1;
        SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controlenvironmentlight, &light, pSS->m_rThis);
        spotlight = *(const volatile SpotlightMessage *)&kCue;
        SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controlspotlight, &spotlight, pSS->m_rThis);
        SF.SendScriptCommand(variables->spotlightController, MSG_evm11_dual_controldoorend, NULL, pSS->m_rThis);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_ServeDrink(ScriptState *pSS) {
    struct SpeechLineFrame {
        LocalVarEntry header;
        volatile u8 lineIndex;
    };
    typedef char check_barass_f185_layout[(sizeof(void *) != 4 ||
                                              sizeof(struct SpeechLineFrame) == 0x18)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct SpeechLineFrame *frame = (const struct SpeechLineFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch ((s8)frame->lineIndex) {
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M11/Dialogue/GuestsWithHellBartenderAssassin1/M11_GWHBA1_02BarAss");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M11/Dialogue/GuestsWithHellBartenderAssassin2/M11_GWHBA2_02BarAss");
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M11/Dialogue/GuestsWithHellBartenderAssassin3/M11_GWHBA3_02BarAss");
            break;
        case 4:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M11/Dialogue/GuestsWithHellBartenderAssassin4/M11_GWHBA4_02BarAss");
            break;
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Bartenderassassin_root_enter_fc);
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

f32 M11_M11_Bartenderassassin_RevealAsTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_RevealAsTarget_Frame *frame;
    const volatile M11_M11_Bartenderassassin_RevealAsTarget_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Bartenderassassin_RevealAsTarget_Frame *)pFrame;
    vframe = (const volatile M11_M11_Bartenderassassin_RevealAsTarget_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Unhideobjective(5);
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zhm3Actor__Changemapiconandcharactertype(vframe->m_rThis, eCharacterType_Target, 0);
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Bartenderassassin_StaticImports(ScriptState *pSS) {
}

void M11_M11_Bartenderassassin_Initialize(void) {
}

f32 M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom(ScriptState *pSS) {
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    s8 messageData;
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame *frame;
    volatile M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame *vframe;
    f32 result;
    s8 nr2;
    u32 resume;
    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame *)pFrame;
    vframe = (volatile M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->duelRoomGuards = pScriptVariables->duelRoomGuards;
        vframe->nr = 0;
        for (;;) {
        case 2:
        case 5:
            nr2 = (s8)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(vframe->duelRoomGuards)) {
                break;
            }
            vframe->ref = ScriptImports.Zlist__Getref(vframe->duelRoomGuards, (s32)(s8)vframe->nr);
            messageData = *(volatile u8 *)&frame->frameFlags & 1;
            SF.SendCommand(vframe->ref, MSG_evm11_guardsnexttodualroom, &messageData, pSS->m_rThis);
            result = 0.0f;
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            vframe->nr = vframe->nr + 1;
            result = 0.0f;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
        break;
    case 6:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

typedef union {
    M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom;
    M11_M11_Bartenderassassin_RevealAsTarget_Frame M11_M11_Bartenderassassin_RevealAsTarget;
} M11_M11_Bartenderassassin_ChallengeHitmanState_enter_Children;

f32 M11_M11_Bartenderassassin_ChallengeHitmanState_enter(ScriptState *pSS) {
    M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Bartenderassassin_ChallengeHitmanState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_ChallengeHitmanState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M11_M11_Bartenderassassin_WalkToDuelRoomState;
        SF.SendCommand(pScriptVariables->firstCheckArea, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        SF.SendCommand(pScriptVariables->secondCheckArea, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pScriptVariables->readyToServe = 0;
        next = (M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_Frame *)pFrame->m_pNextVariables;
        next->frameFlags |= 1;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Bartenderassassin_NotifyGuardsNextToDuelRoom_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M11_M11_Bartenderassassin_RevealAsTarget_fc);
        return SC_CONTINUE;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Bartenderassassin_ChallengeHitmanState_run_Children;

f32 M11_M11_Bartenderassassin_ChallengeHitmanState_run(ScriptState *pSS) {
    enum { DuelRequested = 1 << 1 };

    enum { AmbientPlaybackMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bartenderassassin_Variables *variables = pSS->m_pScriptVariables;
    M11_M11_Bartenderassassin_ChallengeHitmanState_run_Frame *frame = (M11_M11_Bartenderassassin_ChallengeHitmanState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M11_M11_Bartenderassassin_ChallengeHitmanState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_ChallengeHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->position, &frame->direction);
        ScriptImports.Math__Vaddscalar(&frame->placement, &frame->position, &frame->direction, 20.0f);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, &frame->placement, &frame->direction);
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = AmbientPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendScriptCommand(variables->lapDancer, MSG_evm11_startlabdancenowifyoucan, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ScriptImports.Dialog__Startdialog(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M11/Dialogue/BartenderAssassinChallenge/M11_BAC_", "BarAss", "HM");
    case 4:
    case 5:
    case 7:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.2f;
        }
    case 8:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Bartenderassassin_WalkToDuelRoomState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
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

void M11_M11_Bartenderassassin_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Bartenderassassin_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M11_M11_Bartenderassassin_ApproachAndFaceTarget_Children;

f32 M11_M11_Bartenderassassin_ApproachAndFaceTarget(ScriptState *pSS) {
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_ApproachAndFaceTarget_Frame *frame;
    volatile M11_M11_Bartenderassassin_ApproachAndFaceTarget_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Bartenderassassin_ApproachAndFaceTarget_Frame *)pFrame;
    vframe = (volatile M11_M11_Bartenderassassin_ApproachAndFaceTarget_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Bartenderassassin_ApproachAndFaceTarget_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bartenderassassin_ApproachAndFaceTarget_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 1;
    case 2:
    case 3:
check_target_distance:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vframe->target) <= 1000.0f) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 1000.0f);
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->target = vframe->target;
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (500.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) && ScriptImports.Zhm3Actor__Objectisinfront(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) == 0) {
            next2 = pFrame->m_pNextVariables;
            {
                volatile Alllevels_Human_TurnToFaceObject_Frame *vargs = (volatile Alllevels_Human_TurnToFaceObject_Frame *)next2;
                vargs->target = Alllevels_Perceptionconverter_savedHitman;
                vargs->quickTurnByte &= 0xFE;
            }
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        } else {
            goto check_target_distance;
        }
    case 6:
        vframe->callResult = (frame->callResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        goto check_target_distance;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderassassin_WalkToDuelRoomState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm11_dualwalktoroom, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Bartenderassassin_WalkToDuelRoomState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->duelFlags & 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Bartenderassassin_DuelBeginDialogState;
        __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    }
    pScriptVariables->enteredCheckArea = 1;
    SF.Free(stateFrame);
}

void M11_M11_Bartenderassassin_WalkToDuelRoomState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Bartenderassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->enteredCheckArea = 0;
}

void M11_M11_Bartenderassassin_WalkToDuelRoomState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M11_M11_Bartenderassassin_WalkToDuelRoomState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M11_M11_Bartenderassassin_WalkToDuelRoomState_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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
    M11_M11_Bartenderassassin_ApproachAndFaceTarget_Frame M11_M11_Bartenderassassin_ApproachAndFaceTarget;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Bartenderassassin_WalkToDuelRoomState_run_Children;

f32 M11_M11_Bartenderassassin_WalkToDuelRoomState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BartenderAssassinVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_Variables, duelFlags)];
        ScriptFlagWord flags;
        u8 pad_2DC[SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_Variables, duelDoor) - SC_MEMBER_OFFSET(M11_M11_Bartenderassassin_Variables, closeDistance)];
        REF doorRef;
        REF targetPoint;
    };
    struct State9Frame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        s32 moveResult;
    };
    struct TargetRefArgs {
        LocalVarEntry header;
        REF target;
    };
    struct PlayStandAnimationByTensionArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct MoveToPointArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct FacePointArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        REF target;
    };
    typedef char check_barass_s9_layout[(sizeof(void *) != 4 || (sizeof(struct BartenderAssassinVars) == 0x2FC && sizeof(struct State9Frame) == 0x1C && sizeof(struct MoveToPointArgs) == 0x24 && sizeof(struct FacePointArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BartenderAssassinVars *vars = (struct BartenderAssassinVars *)pSS->m_pScriptVariables;
    struct State9Frame *frame = (struct State9Frame *)pFrame;
    u16 frameSize = sizeof(M11_M11_Bartenderassassin_WalkToDuelRoomState_run_Children);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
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
        ((volatile struct TargetRefArgs *)pFrame->m_pNextVariables)->target = vars->targetPoint;
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Bartenderassassin_ApproachAndFaceTarget_fc);
        return SC_CONTINUE;
    case 2: {
        volatile struct MoveToPointArgs *moveArgs = (volatile struct MoveToPointArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->targetPoint;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct MoveToPointArgs *moveArgs = (struct MoveToPointArgs *)pFrame->m_pNextVariables;
        frame->moveResult = moveArgs->result;
        if (vars->flags.bits.b3) {
            ((ScriptStateTransitionFrame *)moveArgs)->target = &M11_M11_Bartenderassassin_DuelBeginDialogState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4:
        SF.SendCommand(vars->doorRef, MSG_msg_unlockdoor, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5: {
        volatile struct FacePointArgs *faceArgs = (volatile struct FacePointArgs *)pFrame->m_pNextVariables;
        faceArgs->target = vars->targetPoint;
        faceArgs->flags.b0 = 0;
        ((volatile struct FacePointArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    }
    case 6:
        frame->flags.b0 = ((const struct FacePointArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->flags.word |= 1;
        if (vars->flags.word & 8) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Bartenderassassin_DuelBeginDialogState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 7:
        goto wait_loop;
    case 8:
    case 9:
    case 11:
wait_loop:
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        ((volatile struct PlayStandAnimationByTensionArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 12:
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
