#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M05_M05_WITNESSWIFE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 wifeFlags; \
        struct { \
            u8 bbqRigged : 1; \
            u8 isGuardee : 1; \
            u8 burnStarted : 1; \
            u8 flag290_3 : 1; \
            u8 burning : 1; \
            u8 : 3; \
            s8 conversationStage; \
            s8 smalltalkTarget; \
            u8 : 8; \
        }; \
    }; \
    s32 burnSoundHandle; \
    REF currentLeadPoint; \
    s32 catererSuit; \
    s32 clownSuit; \
    s32 poolCleanerSuit; \
    s32 witnessSuit; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state11Waypoint; \
    REF gardenPoint; \
    REF burnFx; \
    REF exitPoint; \
    REF talkPoint; \
    REF poolApproachTarget; \
    ScriptReference drinkItem3; \
    REF drinkSpot3; \
    REF drinkItem2; \
    REF drinkSpot2; \
    REF drinkItem; \
    REF drinkSpot; \
    REF bbqRef; \
    REF poolEdge; \
    ScriptReference runPointA; \
    ScriptReference runPointB; \
    ScriptReference runPointC; \
    REF tablePoint; \
    REF friskPosition; \
    REF plantPointB; \
    REF plantPointA; \
    REF kitchenPoint; \
    REF importedRef304; \
    REF houseArea; \
    REF loungePoint; \
    REF friskApproachTarget; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    waterPlantsWaypoint; \
    REF burnSound; \
    anim igniteAnim; \
    anim flirtClip; \
    anim pickUpHigh; \
    anim pickUpLow; \
    anim waterAnim; \
    anim fallInPoolAnim; \
    anim carryCanAnim; \
    anim flailAnim; \
    anim uBGreeting01Anim; \
    u16 left100Anim; \
    REF friskBox; \
    REF toggledGeom;

typedef struct {
    M05_M05_WITNESSWIFE_VARIABLES
} M05_M05_Witnesswife_Variables;
typedef char check_m05_m05_witnesswife_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_Variables) == 0x338) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
    s32 speechResult;
    sptr currentSuit;
} M05_M05_Witnesswife_FollowHitmanState_run_Frame;
typedef char check_m05_m05_witnesswife_followhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_FollowHitmanState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 useSpeechCallback : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 audioHandle;
    f32 lineChoice;
    const char *line;
} M05_M05_Witnesswife_SayRandomIdleLine_Frame;
typedef char check_m05_m05_witnesswife_sayrandomidleline_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_SayRandomIdleLine_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 low : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    s32 pickUpFrame;
    u16 clip;
    u8 unknown22[2];
} M05_M05_Witnesswife_PickUpItem_Frame;
typedef char check_m05_m05_witnesswife_pickupitem_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_PickUpItem_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 stopDistance;
    REF target;
    u8 turnResult;
    u8 loopIndex;
    u8 unknown1E[2];
    u32 walkResult;
} M05_M05_Witnesswife_StartFollowingHitman_Frame;
typedef char check_m05_m05_witnesswife_startfollowinghitman_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_StartFollowingHitman_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M05_M05_Witnesswife_WalkToPlantsState_run_Frame;
typedef char check_m05_m05_witnesswife_walktoplantsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_WalkToPlantsState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M05_M05_Witnesswife_ArriveWithDrinkState_run_Frame;
typedef char check_m05_m05_witnesswife_arrivewithdrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_ArriveWithDrinkState_run_Frame) == 0x18) ? 1 : -1];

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
} M05_M05_Witnesswife_CarryDrinkToKitchenState_run_Frame;
typedef char check_m05_m05_witnesswife_carrydrinktokitchenstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_CarryDrinkToKitchenState_run_Frame) == 0x1c) ? 1 : -1];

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
} M05_M05_Witnesswife_ConsumeDrinkState_run_Frame;
typedef char check_m05_m05_witnesswife_consumedrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_ConsumeDrinkState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 move1Result;
    s32 move2Result;
    s32 move3Result;
} M05_M05_Witnesswife_TendPlantsState_run_Frame;
typedef char check_m05_m05_witnesswife_tendplantsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_TendPlantsState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M05_M05_Witnesswife_WaterPlantsState_run_Frame;
typedef char check_m05_m05_witnesswife_waterplantsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_WaterPlantsState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    s32 move5Result;
    s32 move6Result;
    s32 move7Result;
    s32 move8Result;
    s32 move9Result;
    s32 move10Result;
    s32 move11Result;
    u8 unknown34[4];
    s32 move1Result;
    s32 move2Result;
    s32 move3Result;
} M05_M05_Witnesswife_BurningState_run_Frame;
typedef char check_m05_m05_witnesswife_burningstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_BurningState_run_Frame) == 0x44) ? 1 : -1];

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
    s32 speech2Result;
    s32 speech3Result;
    s32 exitApproachResult;
    s32 speech1Result;
    s32 talkApproachResult;
    s32 gardenApproachResult;
    u8 unknown30[4];
} M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_Frame;
typedef char check_m05_m05_witnesswife_smalltalkwithpoolcleanerstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_Frame) == 0x34) ? 1 : -1];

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
    s32 speech2Result;
    s32 speech3Result;
    s32 speech1Result;
    s32 approachResult;
} M05_M05_Witnesswife_SmalltalkWithCatererState_run_Frame;
typedef char check_m05_m05_witnesswife_smalltalkwithcatererstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_SmalltalkWithCatererState_run_Frame) == 0x28) ? 1 : -1];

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
            u8 flag14_5 : 1;
            u8 flag14_6 : 1;
            u8 flag14_7 : 1;
            u8 flag14_8 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 speech2Result;
    s32 speech3Result;
    s32 speech1Result;
    s32 approachResult;
} M05_M05_Witnesswife_SmalltalkWithClownState_run_Frame;
typedef char check_m05_m05_witnesswife_smalltalkwithclownstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_SmalltalkWithClownState_run_Frame) == 0x28) ? 1 : -1];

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
    s32 speechResult;
    s32 friskApproachResult;
    s32 corridorApproachResult;
} M05_M05_Witnesswife_FlirtWithCatererState_run_Frame;
typedef char check_m05_m05_witnesswife_flirtwithcatererstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_FlirtWithCatererState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    s32 speechHandle;
    s32 friskApproachResult;
    s32 friskWalkResult;
} M05_M05_Witnesswife_FlirtWithClownState_run_Frame;
typedef char check_m05_m05_witnesswife_flirtwithclownstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_FlirtWithClownState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    s32 speechHandle;
    s32 poolWalkResult;
    s32 friskApproachResult;
    s32 friskWalkResult;
} M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_Frame;
typedef char check_m05_m05_witnesswife_flirtwithpoolcleanerstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_Frame) == 0x28) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationRange_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ConsumeItem_fc;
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
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_Cough;
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M05_M05_Witnesswife_SwitchToArriveWithDrinkState_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_DeathState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_DeathState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_DeathState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_BurningState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_BurningState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_BurningState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_BurningState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FollowHitmanState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FollowHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FollowHitmanState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_FollowHitmanState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_PickUpItem_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_SmalltalkWithPoolCleanerState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithCatererState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithCatererState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithCatererState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_SmalltalkWithCatererState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithClownState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithClownState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithClownState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_SmalltalkWithClownState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_HandleDeath_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SayRandomIdleLine_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_root_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_root;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithCatererState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithCatererState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_FlirtWithCatererState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithClownState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithClownState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithClownState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_FlirtWithClownState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithPoolCleanerState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithPoolCleanerState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_FlirtWithPoolCleanerState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_StartFollowingHitman_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WalkToPlantsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WalkToPlantsState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WalkToPlantsState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_WalkToPlantsState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ArriveWithDrinkState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ArriveWithDrinkState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_ArriveWithDrinkState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_CarryDrinkToKitchenState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_CarryDrinkToKitchenState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_CarryDrinkToKitchenState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_CarryDrinkToKitchenState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ConsumeDrinkState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ConsumeDrinkState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ConsumeDrinkState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_ConsumeDrinkState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_TendPlantsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_TendPlantsState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_TendPlantsState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_TendPlantsState;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WaterPlantsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WaterPlantsState_run_fc;
const STATECONTROLLER M05_M05_Witnesswife_WaterPlantsState;
f32 M05_M05_Witnesswife_SwitchToArriveWithDrinkState(ScriptState *pSS);
f32 M05_M05_Witnesswife_DeathState_enter(ScriptState *pSS);
void M05_M05_Witnesswife_DeathState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witnesswife_DeathState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Witnesswife_DeathState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_BurningState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_BurningState_destroy(ScriptState *pSS);
void M05_M05_Witnesswife_BurningState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witnesswife_BurningState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Witnesswife_BurningState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_root_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_FollowHitmanState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_FollowHitmanState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_FollowHitmanState_run(ScriptState *pSS);
void M05_M05_Witnesswife_Imports(ScriptState *pSS);
f32 M05_M05_Witnesswife_PickUpItem(ScriptState *pSS);
f32 M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_SmalltalkWithCatererState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_SmalltalkWithCatererState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_SmalltalkWithCatererState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_SmalltalkWithClownState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_SmalltalkWithClownState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_SmalltalkWithClownState_run(ScriptState *pSS);
void M05_M05_Witnesswife_on_m05_bbqrigged(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witnesswife_on_m05_guardee(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witnesswife_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Witnesswife_HandleDeath(ScriptState *pSS);
f32 M05_M05_Witnesswife_OnFleeStarted(ScriptState *pSS);
f32 M05_M05_Witnesswife_ReactToThreateningPerception(ScriptState *pSS);
void M05_M05_Witnesswife_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Witnesswife_SayRandomIdleLine(ScriptState *pSS);
f32 M05_M05_Witnesswife_root_run(ScriptState *pSS);
void M05_M05_Witnesswife_StaticImports(ScriptState *pSS);
void M05_M05_Witnesswife_Initialize(void);
f32 M05_M05_Witnesswife_FlirtWithCatererState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_FlirtWithCatererState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_FlirtWithClownState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_FlirtWithClownState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_FlirtWithClownState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_FlirtWithPoolCleanerState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_FlirtWithPoolCleanerState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_FlirtWithPoolCleanerState_run(ScriptState *pSS);
void M05_M05_Witnesswife_UnpackResources(ScriptState *pSS);
void M05_M05_Witnesswife_UnpackStaticResources(ScriptState *pSS);
f32 M05_M05_Witnesswife_StartFollowingHitman(ScriptState *pSS);
f32 M05_M05_Witnesswife_WalkToPlantsState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_WalkToPlantsState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_WalkToPlantsState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_ArriveWithDrinkState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_ArriveWithDrinkState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_CarryDrinkToKitchenState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_CarryDrinkToKitchenState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_CarryDrinkToKitchenState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_ConsumeDrinkState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_ConsumeDrinkState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_ConsumeDrinkState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_TendPlantsState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_TendPlantsState_destroy(ScriptState *pSS);
f32 M05_M05_Witnesswife_TendPlantsState_run(ScriptState *pSS);
f32 M05_M05_Witnesswife_WaterPlantsState_enter(ScriptState *pSS);
f32 M05_M05_Witnesswife_WaterPlantsState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Witnesswife_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &M05_M05_Witnesswife_ReactToThreateningPerception_fc,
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
    &M05_M05_Witnesswife_HandleDeath_fc,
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
    &M05_M05_Witnesswife_OnFleeStarted_fc,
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
    &M05_M05_Witnesswife_SwitchToArriveWithDrinkState_fc,
    &M05_M05_Witnesswife_PickUpItem_fc,
};
static const STATECONTROLLER *const M05_M05_Witnesswife_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Human_UnconsciousState,
    &M05_M05_Witnesswife_DeathState,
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
    &M05_M05_Witnesswife_WaterPlantsState,
    &M05_M05_Witnesswife_ArriveWithDrinkState,
    &M05_M05_Witnesswife_TendPlantsState,
    &M05_M05_Witnesswife_FollowHitmanState,
    &M05_M05_Witnesswife_SmalltalkWithCatererState,
    &M05_M05_Witnesswife_SmalltalkWithPoolCleanerState,
    &M05_M05_Witnesswife_SmalltalkWithClownState,
};
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SwitchToArriveWithDrinkState_fc = { M05_M05_Witnesswife_SwitchToArriveWithDrinkState, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_DeathState_enter_fc = { M05_M05_Witnesswife_DeathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_DeathState_run_fc = { M05_M05_Witnesswife_DeathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_BurningState_enter_fc = { M05_M05_Witnesswife_BurningState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_BurningState_destroy_fc = { M05_M05_Witnesswife_BurningState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_BurningState_run_fc = { M05_M05_Witnesswife_BurningState_run, sizeof(M05_M05_Witnesswife_BurningState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_BurningState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_root_enter_fc = { M05_M05_Witnesswife_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FollowHitmanState_enter_fc = { M05_M05_Witnesswife_FollowHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FollowHitmanState_destroy_fc = { M05_M05_Witnesswife_FollowHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M05_M05_Witnesswife_FollowHitmanState_run_fc_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M05_M05_Witnesswife_FollowHitmanState_run_Frame, currentSuit), SC_MEMBER_END(M05_M05_Witnesswife_FollowHitmanState_run_Frame, currentSuit), FIXUP_END };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FollowHitmanState_run_fc = { M05_M05_Witnesswife_FollowHitmanState_run, sizeof(M05_M05_Witnesswife_FollowHitmanState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_FollowHitmanState_run_Frame, followResult), M05_M05_Witnesswife_FollowHitmanState_run_fc_strings };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_PickUpItem_fc = { M05_M05_Witnesswife_PickUpItem, sizeof(M05_M05_Witnesswife_PickUpItem_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_PickUpItem_Frame, pickUpFrame), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_enter_fc = { M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_destroy_fc = { M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_fc = { M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run, sizeof(M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithCatererState_enter_fc = { M05_M05_Witnesswife_SmalltalkWithCatererState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithCatererState_destroy_fc = { M05_M05_Witnesswife_SmalltalkWithCatererState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithCatererState_run_fc = { M05_M05_Witnesswife_SmalltalkWithCatererState_run, sizeof(M05_M05_Witnesswife_SmalltalkWithCatererState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_SmalltalkWithCatererState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithClownState_enter_fc = { M05_M05_Witnesswife_SmalltalkWithClownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithClownState_destroy_fc = { M05_M05_Witnesswife_SmalltalkWithClownState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SmalltalkWithClownState_run_fc = { M05_M05_Witnesswife_SmalltalkWithClownState_run, sizeof(M05_M05_Witnesswife_SmalltalkWithClownState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_SmalltalkWithClownState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_HandleDeath_fc = { M05_M05_Witnesswife_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_OnFleeStarted_fc = { M05_M05_Witnesswife_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ReactToThreateningPerception_fc = { M05_M05_Witnesswife_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M05_M05_Witnesswife_SayRandomIdleLine_fc_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M05_M05_Witnesswife_SayRandomIdleLine_Frame, line), SC_MEMBER_END(M05_M05_Witnesswife_SayRandomIdleLine_Frame, line), FIXUP_END };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_SayRandomIdleLine_fc = { M05_M05_Witnesswife_SayRandomIdleLine, sizeof(M05_M05_Witnesswife_SayRandomIdleLine_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_SayRandomIdleLine_Frame, audioHandle), M05_M05_Witnesswife_SayRandomIdleLine_fc_strings };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_root_run_fc = { M05_M05_Witnesswife_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithCatererState_enter_fc = { M05_M05_Witnesswife_FlirtWithCatererState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithCatererState_run_fc = { M05_M05_Witnesswife_FlirtWithCatererState_run, sizeof(M05_M05_Witnesswife_FlirtWithCatererState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_FlirtWithCatererState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithClownState_enter_fc = { M05_M05_Witnesswife_FlirtWithClownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithClownState_destroy_fc = { M05_M05_Witnesswife_FlirtWithClownState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithClownState_run_fc = { M05_M05_Witnesswife_FlirtWithClownState_run, sizeof(M05_M05_Witnesswife_FlirtWithClownState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_FlirtWithClownState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithPoolCleanerState_enter_fc = { M05_M05_Witnesswife_FlirtWithPoolCleanerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithPoolCleanerState_destroy_fc = { M05_M05_Witnesswife_FlirtWithPoolCleanerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_fc = { M05_M05_Witnesswife_FlirtWithPoolCleanerState_run, sizeof(M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_StartFollowingHitman_fc = { M05_M05_Witnesswife_StartFollowingHitman, sizeof(M05_M05_Witnesswife_StartFollowingHitman_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_StartFollowingHitman_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WalkToPlantsState_enter_fc = { M05_M05_Witnesswife_WalkToPlantsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WalkToPlantsState_destroy_fc = { M05_M05_Witnesswife_WalkToPlantsState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WalkToPlantsState_run_fc = { M05_M05_Witnesswife_WalkToPlantsState_run, sizeof(M05_M05_Witnesswife_WalkToPlantsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_WalkToPlantsState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ArriveWithDrinkState_enter_fc = { M05_M05_Witnesswife_ArriveWithDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ArriveWithDrinkState_run_fc = { M05_M05_Witnesswife_ArriveWithDrinkState_run, sizeof(M05_M05_Witnesswife_ArriveWithDrinkState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_ArriveWithDrinkState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_CarryDrinkToKitchenState_enter_fc = { M05_M05_Witnesswife_CarryDrinkToKitchenState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_CarryDrinkToKitchenState_destroy_fc = { M05_M05_Witnesswife_CarryDrinkToKitchenState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_CarryDrinkToKitchenState_run_fc = { M05_M05_Witnesswife_CarryDrinkToKitchenState_run, sizeof(M05_M05_Witnesswife_CarryDrinkToKitchenState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_CarryDrinkToKitchenState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ConsumeDrinkState_enter_fc = { M05_M05_Witnesswife_ConsumeDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ConsumeDrinkState_destroy_fc = { M05_M05_Witnesswife_ConsumeDrinkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_ConsumeDrinkState_run_fc = { M05_M05_Witnesswife_ConsumeDrinkState_run, sizeof(M05_M05_Witnesswife_ConsumeDrinkState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_ConsumeDrinkState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_TendPlantsState_enter_fc = { M05_M05_Witnesswife_TendPlantsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_TendPlantsState_destroy_fc = { M05_M05_Witnesswife_TendPlantsState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_TendPlantsState_run_fc = { M05_M05_Witnesswife_TendPlantsState_run, sizeof(M05_M05_Witnesswife_TendPlantsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_TendPlantsState_run_Frame, move1Result), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WaterPlantsState_enter_fc = { M05_M05_Witnesswife_WaterPlantsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnesswife_WaterPlantsState_run_fc = { M05_M05_Witnesswife_WaterPlantsState_run, sizeof(M05_M05_Witnesswife_WaterPlantsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnesswife_WaterPlantsState_run_Frame, walkResult), 0 };
const STATECONTROLLER M05_M05_Witnesswife_root = { &M05_M05_Witnesswife_root_run_fc, &M05_M05_Witnesswife_root_enter_fc, 0, 0, M05_M05_Witnesswife_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_DeathState = { &M05_M05_Witnesswife_DeathState_run_fc, &M05_M05_Witnesswife_DeathState_enter_fc, 0, M05_M05_Witnesswife_DeathState_messages, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_BurningState = { &M05_M05_Witnesswife_BurningState_run_fc, &M05_M05_Witnesswife_BurningState_enter_fc, &M05_M05_Witnesswife_BurningState_destroy_fc, M05_M05_Witnesswife_BurningState_messages, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_FollowHitmanState = { &M05_M05_Witnesswife_FollowHitmanState_run_fc, &M05_M05_Witnesswife_FollowHitmanState_enter_fc, &M05_M05_Witnesswife_FollowHitmanState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_SmalltalkWithPoolCleanerState = { &M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_fc, &M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_enter_fc, &M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_SmalltalkWithCatererState = { &M05_M05_Witnesswife_SmalltalkWithCatererState_run_fc, &M05_M05_Witnesswife_SmalltalkWithCatererState_enter_fc, &M05_M05_Witnesswife_SmalltalkWithCatererState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_SmalltalkWithClownState = { &M05_M05_Witnesswife_SmalltalkWithClownState_run_fc, &M05_M05_Witnesswife_SmalltalkWithClownState_enter_fc, &M05_M05_Witnesswife_SmalltalkWithClownState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_FlirtWithCatererState = { &M05_M05_Witnesswife_FlirtWithCatererState_run_fc, &M05_M05_Witnesswife_FlirtWithCatererState_enter_fc, 0, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_FlirtWithClownState = { &M05_M05_Witnesswife_FlirtWithClownState_run_fc, &M05_M05_Witnesswife_FlirtWithClownState_enter_fc, &M05_M05_Witnesswife_FlirtWithClownState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_FlirtWithPoolCleanerState = { &M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_fc, &M05_M05_Witnesswife_FlirtWithPoolCleanerState_enter_fc, &M05_M05_Witnesswife_FlirtWithPoolCleanerState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_WalkToPlantsState = { &M05_M05_Witnesswife_WalkToPlantsState_run_fc, &M05_M05_Witnesswife_WalkToPlantsState_enter_fc, &M05_M05_Witnesswife_WalkToPlantsState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_ArriveWithDrinkState = { &M05_M05_Witnesswife_ArriveWithDrinkState_run_fc, &M05_M05_Witnesswife_ArriveWithDrinkState_enter_fc, 0, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_CarryDrinkToKitchenState = { &M05_M05_Witnesswife_CarryDrinkToKitchenState_run_fc, &M05_M05_Witnesswife_CarryDrinkToKitchenState_enter_fc, &M05_M05_Witnesswife_CarryDrinkToKitchenState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_ConsumeDrinkState = { &M05_M05_Witnesswife_ConsumeDrinkState_run_fc, &M05_M05_Witnesswife_ConsumeDrinkState_enter_fc, &M05_M05_Witnesswife_ConsumeDrinkState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_TendPlantsState = { &M05_M05_Witnesswife_TendPlantsState_run_fc, &M05_M05_Witnesswife_TendPlantsState_enter_fc, &M05_M05_Witnesswife_TendPlantsState_destroy_fc, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
const STATECONTROLLER M05_M05_Witnesswife_WaterPlantsState = { &M05_M05_Witnesswife_WaterPlantsState_run_fc, &M05_M05_Witnesswife_WaterPlantsState_enter_fc, 0, 0, M05_M05_Witnesswife_functions, 2, 5, &M05_M05_Witnesswife_root, 0 };
static const SCRIPTIMPORT M05_M05_Witnesswife_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Witnesswife_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Witnesswife = {
    "M05_M05_Witnesswife",
    sizeof(M05_M05_Witnesswife_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M05_M05_Witnesswife_root,
    &__ob_script_Alllevels_Civilian,
    M05_M05_Witnesswife_virtual_states,
    M05_M05_Witnesswife_ProcessMessage,
    M05_M05_Witnesswife_Initialize,
    M05_M05_Witnesswife_statics,
    M05_M05_Witnesswife_Imports,
    M05_M05_Witnesswife_StaticImports,
    M05_M05_Witnesswife_UnpackResources,
    M05_M05_Witnesswife_UnpackStaticResources,
    M05_M05_Witnesswife_properties
};

f32 M05_M05_Witnesswife_SwitchToArriveWithDrinkState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witnesswife_Variables *pScriptVariables;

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
        if (pScriptVariables->wifeFlags & 1) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_ArriveWithDrinkState;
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

f32 M05_M05_Witnesswife_DeathState_enter(ScriptState *pSS) {
    enum { SetTensionSlot = 0,
        BeforeDeathSlot = 66,
        MinimumFrameSize = sizeof(LocalVarEntry) };
    u16 frameSize = MinimumFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Witnesswife_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        u16 size = SC_VIRTUAL_FUNCTION(pSS, SetTensionSlot)->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
        }
        size = SC_VIRTUAL_FUNCTION(pSS, BeforeDeathSlot)->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, BeforeDeathSlot));
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Die(pSS->m_rThis);
        ((volatile Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, SetTensionSlot));
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StopMovement_fc);
        return SC_CONTINUE;
    case 4:
        variables->isRagdollWaiting = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Witnesswife_DeathState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M05_M05_Witnesswife_DeathState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    M05_M05_Witnesswife_DeathState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M05_M05_Witnesswife_DeathState_run(ScriptState *pSS) {
    enum { WIFE_BURNED_TO_DEATH = 1 << 2,
        WIFE_BURNING = 1 << 4 };
    enum { DeadBodySlot = 67,
        SuppressScriptMessages = 0x100 };
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, DeadBodySlot)->m_lInputSize;
        if (frameSize != 0) {
            LocalVarEntry *next = SF.Alloc(frameSize);
            pFrame->m_pNextVariables = next;
            if (next == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, DeadBodySlot));
        return SC_CONTINUE;
    case 2:
        if (variables->wifeFlags & WIFE_BURNING) {
            variables->burning = 0;
            pFrame->m_lFunctionIndex = 3;
            return 0.2f;
        }
    case 4:
checkBurnedToDeath:
        if (variables->wifeFlags & WIFE_BURNED_TO_DEATH) {
            pFrame->m_lFunctionIndex = 5;
            return 0.6f;
        }
    case 6:
suspend:
        pSS->m_Flags |= SuppressScriptMessages;
        pFrame->m_lFunctionIndex = 7;
        return SC_SUSPEND;
    case 3:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm05_swapwifemodel, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
        goto checkBurnedToDeath;
    case 5:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm05_stopburnwife, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto suspend;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M05_M05_Witnesswife_BurningState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        pScriptVariables->idleState = &M05_M05_Witnesswife_BurningState;
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Dangerous;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_BurningState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 burnSoundHandle2;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Dontstop(pSS->m_rThis, 0);
        burnSoundHandle2 = pScriptVariables->burnSoundHandle;
        if (burnSoundHandle2 != 0) {
            ScriptImports.Audio__Stopsound(burnSoundHandle2);
        }
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Witnesswife_BurningState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M05_M05_Witnesswife_BurningState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordamage:
        M05_M05_Witnesswife_BurningState_on_actordamage(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayIdleAnimationRange_Frame Alllevels_Basefunc_PlayIdleAnimationRange;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame Alllevels_Basefunc_StartEventCameraWithPosition;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_BurningState_run_Children;

f32 M05_M05_Witnesswife_BurningState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord move4Result;
        s32 move5Result;
        s32 move6Result;
        s32 move7Result;
        s32 move8Result;
        s32 move9Result;
        s32 move10Result;
        volatile s32 move11Result;
        ScriptArgumentWord poolMoveResult;
        s32 move1Result;
        s32 move2Result;
        s32 move3Result;
    } WitnessWifeState2Frame;
    typedef struct {
        LocalVarEntry header;
        s32 eventKind;
        f32 radius;
        REF source;
        REF actor;
        s32 priority;
    } BroadcastEventArguments;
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
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        volatile struct { u8 runFollowUp : 1; } runFollowUp;
        u8 pad19[3];
        volatile uptr target;
        const FUNCTIONCONTROLLER *volatile callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord moveResult;
    } MoveResultArguments;

    enum {
        CallFrameSize = sizeof(M05_M05_Witnesswife_BurningState_run_Children),
        BurnFxCommand = MSG_m05_bbqburnlarge,
        FlagIgnoreBroadcast = 0x8000,
        FlagExtendedRun = 0x2,
        DeathVirtualStateSlot = 3
    };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Witnesswife_Variables *vars = pSS->m_pScriptVariables;
    WitnessWifeState2Frame *frame = (WitnessWifeState2Frame *)pFrame;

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
        vars->burning = 1;
        if (!(vars->flags & FlagIgnoreBroadcast)) {
            volatile BroadcastEventArguments *args = (volatile BroadcastEventArguments *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)args;
                vargs->subject = pSS->m_rThis;
                vargs->lookAt = vars->bbqRef;
                vargs->priority = 0x32;
                vargs->duration = 12.0f;
                vargs->position = eEventCameraPosition_DefaultPosition;
            }
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
            return SC_CONTINUE;
        }
    case 2:
        SF.SendScriptCommand(vars->burnFx, BurnFxCommand, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        vars->burnSoundHandle = ScriptImports.Audio__Playsound3D(vars->burnSound, pSS->m_rThis);
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm05_burnwife, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4: {
        volatile AnimPlayArguments *args;
        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PAINSEVERE, eAudioEvent_PAIN);
        args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = vars->igniteAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile UpperBodyArguments *args;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
            pSS->m_rThis, "/M05/ActorSounds/HausFrauScream");
        args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->flailAnim;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)args)->mirror = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 6: {
        ApproachArguments *args;
        ScriptImports.Zactor__Dontstop(pSS->m_rThis, 1);
        args = (ApproachArguments *)pFrame->m_pNextVariables;
        args->target = (REF)vars->runPointA;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 7: {
        ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->move1Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = (REF)vars->runPointB;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 8: {
        ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->move2Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = (REF)vars->runPointC;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 9: {
        ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->move3Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = (REF)vars->runPointA;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 10:
        frame->move4Result = ((const MoveResultArguments *)pFrame->m_pNextVariables)->moveResult;
        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PAINSEVERE, eAudioEvent_PAIN);
        if (vars->wifeFlags & FlagExtendedRun) {
            ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
            args->target = (REF)vars->runPointB;
            args->callback = NULL;
            args->runFollowUp.runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
run_to_pool:
        {
            ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->poolEdge;
            args->callback = NULL;
            args->runFollowUp.runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 11: {
        ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->move5Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = (REF)vars->runPointC;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 12: {
        ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->move6Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = (REF)vars->runPointA;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 13: {
        ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->move7Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = (REF)vars->runPointB;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 14: {
        ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->move8Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = (REF)vars->runPointA;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 15: {
        ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->move9Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = (REF)vars->runPointC;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 16: {
        ApproachArguments *args = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->move10Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = (REF)vars->runPointB;
        args->callback = NULL;
        args->runFollowUp.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 17:
        frame->move11Result = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        goto run_to_pool;
    case 18: {
        volatile ScriptAnimationSegmentFrame *seg;
        frame->poolMoveResult = ((const MoveResultArguments *)pFrame->m_pNextVariables)->moveResult;
        ScriptImports.Zhm3Actor__Positionlock(pSS->m_rThis);
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)seg;
            vargs->clip = vars->fallInPoolAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 0.0f;
            vargs->to = 12.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 19: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)seg;
            vargs->clip = vars->fallInPoolAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 12.0f;
            vargs->to = 16.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
        return SC_CONTINUE;
    }
    case 20:
        vars->burnStarted = 1;
        ScriptImports.Zhm3Actor__Setleavebloodtrail(pSS->m_rThis, 0);
        ScriptImports.Zhm3Actor__Activateragdollnextframe(pSS->m_rThis);
        ScriptImports.Silevelcontrol__Incaccidentkill(pSS->m_rThis);
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            SC_VIRTUAL_STATE(pSS, DeathVirtualStateSlot);
        __ob_rt_call_state(pSS, pFrame, 21, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 21:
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

f32 M05_M05_Witnesswife_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M05_M05_Witnesswife_Variables *pScriptVariables;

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
        pScriptVariables->conversationStage = 0;
        pScriptVariables->burnSoundHandle = 0;
        pScriptVariables->burning = 0;
        pScriptVariables->burnStarted = 0;
        pScriptVariables->isGuardee = 0;
        pScriptVariables->flirtClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Flirt2");
        pScriptVariables->waterAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Shower");
        pScriptVariables->carryCanAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Splash_Water");
        pScriptVariables->uBGreeting01Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/UB_Greeting_01");
        pScriptVariables->left100Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/Left100");
        pScriptVariables->fallInPoolAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Push/Trip_Back");
        pScriptVariables->flailAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Burning");
        pScriptVariables->igniteAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Push/StepBack_Front");
        pScriptVariables->pickUpLow = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Bottle_75_Left");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Bottle_100_Left");
        pScriptVariables->smalltalkTarget = -1;
        pScriptVariables->pickUpHigh = anim;
        pScriptVariables->skipFacingHitman = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->flag290_3 = 1;
        pScriptVariables->bbqRigged = 0;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->upperBodyLocked = 1;
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->toggledGeom);
        pScriptVariables->idleState = &M05_M05_Witnesswife_TendPlantsState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_FollowHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag290_3 = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_FollowHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->smalltalkTarget = -1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_FollowHitmanState_run_Children;

f32 M05_M05_Witnesswife_FollowHitmanState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 followResult;
        volatile s32 speechResult;
        volatile sptr currentSuit;
    } WitnessWifeState3Frame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 stopDistance;
        REF target;
        const FUNCTIONCONTROLLER *callback;
    } FollowWithCallbackArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speechResource;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        REF source;
        ePerceptionInfo info;
        eInterestlevel level;
        ePerceptionType type;
    } AlertArguments;

    enum { CallFrameSize = sizeof(M05_M05_Witnesswife_FollowHitmanState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Witnesswife_Variables *vars = pSS->m_pScriptVariables;
    WitnessWifeState3Frame *frame = (WitnessWifeState3Frame *)pFrame;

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
        volatile FollowWithCallbackArguments *args =
            (volatile FollowWithCallbackArguments *)pFrame->m_pNextVariables;
        args->target = Alllevels_Perceptionconverter_savedHitman;
        args->stopDistance = -300.0f;
        args->callback = NULL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectWalking_fc);
        return SC_CONTINUE;
    }
    case 2: {
        s32 suit;
        frame->followResult = ((Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->result;
        suit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        frame->currentSuit = suit;
        if (vars->poolCleanerSuit == suit) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_FlirtWithPoolCleanerState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:
            goto loop_from_3;
        } else if (vars->catererSuit == suit) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_FlirtWithCatererState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:
            goto loop_from_4;
        } else if (vars->clownSuit == suit) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_FlirtWithClownState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 5:
            goto loop_from_5;
        } else if (vars->witnessSuit == suit) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/M05/Oneliners/WifeIdle/M05_WI_03Wife";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 6: {
            volatile AlertArguments *args = (volatile AlertArguments *)pFrame->m_pNextVariables;
            frame->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
            {
                volatile Alllevels_Perceptionconverter_StorePerception_Frame *vargs = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)args;
                vargs->type = ePerceptionType_HitmanVisible;
                vargs->level = eInterestlevel_Threatening;
                vargs->target = Alllevels_Perceptionconverter_savedHitman;
                vargs->info = ePerceptionInfo_NONE;
            }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_StorePerception_fc);
            return SC_CONTINUE;
        }
        case 7:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 8:
            goto loop_from_8;
        }
    }
loop_from_3:
loop_from_4:
loop_from_5:
loop_from_8:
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

void M05_M05_Witnesswife_Imports(ScriptState *pSS) {
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef304, sizeof(pScriptVariables->importedRef304));
    SF.Input(&pScriptVariables->poolCleanerSuit, sizeof(pScriptVariables->poolCleanerSuit));
    SF.Input(&pScriptVariables->catererSuit, sizeof(pScriptVariables->catererSuit));
    SF.Input(&pScriptVariables->clownSuit, sizeof(pScriptVariables->clownSuit));
    SF.Input(&pScriptVariables->witnessSuit, sizeof(pScriptVariables->witnessSuit));
    SF.Input(&pScriptVariables->exitPoint, sizeof(pScriptVariables->exitPoint));
    SF.Input(&pScriptVariables->waterPlantsWaypoint, sizeof(pScriptVariables->waterPlantsWaypoint));
    SF.Input(&pScriptVariables->plantPointB, sizeof(pScriptVariables->plantPointB));
    SF.Input(&pScriptVariables->plantPointA, sizeof(pScriptVariables->plantPointA));
    SF.Input(&pScriptVariables->tablePoint, sizeof(pScriptVariables->tablePoint));
    SF.Input(&pScriptVariables->talkPoint, sizeof(pScriptVariables->talkPoint));
    SF.Input(&pScriptVariables->poolApproachTarget, sizeof(pScriptVariables->poolApproachTarget));
    SF.Input(&pScriptVariables->gardenPoint, sizeof(pScriptVariables->gardenPoint));
    SF.Input(&pScriptVariables->kitchenPoint, sizeof(pScriptVariables->kitchenPoint));
    SF.Input(&pScriptVariables->loungePoint, sizeof(pScriptVariables->loungePoint));
    SF.Input(&pScriptVariables->friskApproachTarget, sizeof(pScriptVariables->friskApproachTarget));
    SF.Input(&pScriptVariables->friskPosition, sizeof(pScriptVariables->friskPosition));
    SF.Input(&pScriptVariables->state11Waypoint, sizeof(pScriptVariables->state11Waypoint));
    SF.Input(&pScriptVariables->drinkItem3, sizeof(pScriptVariables->drinkItem3));
    SF.Input(&pScriptVariables->drinkSpot3, sizeof(pScriptVariables->drinkSpot3));
    SF.Input(&pScriptVariables->drinkItem2, sizeof(pScriptVariables->drinkItem2));
    SF.Input(&pScriptVariables->drinkSpot2, sizeof(pScriptVariables->drinkSpot2));
    SF.Input(&pScriptVariables->drinkItem, sizeof(pScriptVariables->drinkItem));
    SF.Input(&pScriptVariables->drinkSpot, sizeof(pScriptVariables->drinkSpot));
    SF.Input(&pScriptVariables->houseArea, sizeof(pScriptVariables->houseArea));
    SF.Input(&pScriptVariables->bbqRef, sizeof(pScriptVariables->bbqRef));
    SF.Input(&pScriptVariables->burnSound, sizeof(pScriptVariables->burnSound));
    SF.Input(&pScriptVariables->poolEdge, sizeof(pScriptVariables->poolEdge));
    SF.Input(&pScriptVariables->runPointA, sizeof(pScriptVariables->runPointA));
    SF.Input(&pScriptVariables->runPointB, sizeof(pScriptVariables->runPointB));
    SF.Input(&pScriptVariables->runPointC, sizeof(pScriptVariables->runPointC));
    SF.Input(&pScriptVariables->toggledGeom, sizeof(pScriptVariables->toggledGeom));
    SF.Input(&pScriptVariables->friskBox, sizeof(pScriptVariables->friskBox));
    SF.Input(&pScriptVariables->burnFx, sizeof(pScriptVariables->burnFx));
}

typedef union {
    Alllevels_Basefunc_PlayAnimationWithHandTarget_Frame Alllevels_Basefunc_PlayAnimationWithHandTarget;
    Alllevels_Human_AttachItemToHand_Frame Alllevels_Human_AttachItemToHand;
} M05_M05_Witnesswife_PickUpItem_Children;

f32 M05_M05_Witnesswife_PickUpItem(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 pickedUp;
        u8 low : 1;
        u8 : 7;
        REF item;
        s32 pickUpFrame;
        u16 clip;
    } WitnesswifePickUpFrame;
    typedef char check_pick_up_frame[(sizeof(void *) != 4 || sizeof(WitnesswifePickUpFrame) == 0x24) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M05_M05_Witnesswife_PickUpItem_Children),
        CleanupIndex = 3,
        DefaultPickUpFrame = 0x12,
        MirroredPickUpMode = 0x8001 };
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *variables;
    WitnesswifePickUpFrame *pickUp;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    pickUp = (WitnesswifePickUpFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = CleanupIndex;
    }
    case 1:
        if (150.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pickUp->item)) {
            pickUp->pickedUp = 0;
            break;
        }
        if (((volatile WitnesswifePickUpFrame *)pickUp)->low) {
            ((volatile WitnesswifePickUpFrame *)pickUp)->clip = variables->pickUpLow;
        } else {
            ((volatile WitnesswifePickUpFrame *)pickUp)->clip = variables->pickUpHigh;
        }
        variables->itemPickedUp = 0;
        ((volatile WitnesswifePickUpFrame *)pickUp)->pickUpFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, (anim)((volatile WitnesswifePickUpFrame *)pickUp)->clip, eMeta_PICKUP);
        if (((volatile WitnesswifePickUpFrame *)pickUp)->pickUpFrame == 0) {
            ((volatile WitnesswifePickUpFrame *)pickUp)->pickUpFrame = DefaultPickUpFrame;
        }
        if (ScriptImports.Item__Getowner(pickUp->item) != 0) {
            pickUp->pickedUp = 0;
            break;
        }
        if (ScriptImports.Item__Isitemhidden(pickUp->item)) {
            pickUp->pickedUp = 0;
            break;
        }
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        {
            volatile Alllevels_Basefunc_PlayAnimationWithHandTarget_Frame *animation = (volatile Alllevels_Basefunc_PlayAnimationWithHandTarget_Frame *)pFrame->m_pNextVariables;
            animation->clip = ((volatile WitnesswifePickUpFrame *)pickUp)->clip;
            animation->pickUpMode = MirroredPickUpMode;
            animation->hand = 0;
            animation->target = ((volatile WitnesswifePickUpFrame *)pickUp)->item;
            animation->blendFrames = ((volatile WitnesswifePickUpFrame *)pickUp)->pickUpFrame;
            animation->whileHeld = &Alllevels_Human_AttachItemToHand_fc;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationWithHandTarget_fc);
        return SC_CONTINUE;
    case 2:
        if (__ob_rt_check_timeout(pSS, CleanupIndex)) {
            return 0.0f;
        }
    case CleanupIndex:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        pickUp->pickedUp = variables->itemPickedUp;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_SmalltalkWithPoolCleanerState;
        pScriptVariables->civilianPerception = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->civilianPerception = 0;
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_Children;

f32 M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeStage[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 1 - SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, approachSource)];
        s8 conversationStage;
        u8 beforeGardenPoint[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, gardenPoint) - (SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 2)];
        REF gardenPoint;
        u8 beforeExitPoint[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, exitPoint) - SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, burnFx)];
        REF exitPoint;
        REF talkPoint;
        u8 beforeWaterAnim[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, waterAnim) - SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, poolApproachTarget)];
        anim waterAnim;
    } WitnessWifeVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef void *ApproachResultSlot;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15[SC_MEMBER_OFFSET(M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_Frame, speech2Result) - (SC_MEMBER_OFFSET(M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_Frame, frameFlags) + 1)];
        volatile s32 speech2Result;
        volatile s32 speech3Result;
        volatile s32 exitApproachResult;
        volatile s32 speech1Result;
        volatile s32 talkApproachResult;
        volatile s32 gardenApproachResult;
        SC_POINTER_TYPED_WORD(ApproachResultSlot) returnApproachResult;
    } WitnessWifeState4Frame;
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
        SC_POINTER_TYPED_WORD(ApproachResultSlot) moveResult;
    } ReturnApproachResult;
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
        s32 result;
        const char *speechResource;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 pad15;
        anim clip;
    } UpperBodyArguments;
    typedef char check_witnesswife_state4_layout[(sizeof(void *) != 4 || (sizeof(WitnessWifeVariables) == 0x328 && sizeof(WitnessWifeState4Frame) == 0x34 && sizeof(ApproachArguments) == 0x24 && sizeof(TurnToArguments) == 0x20 && sizeof(AnimPlayArguments) == 0x1C && sizeof(SpeechArguments) == 0x1C && sizeof(UpperBodyArguments) == 0x18)) ? 1 : -1];

    enum { CallFrameSize = sizeof(M05_M05_Witnesswife_SmalltalkWithPoolCleanerState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WitnessWifeVariables *vars = pSS->m_pScriptVariables;
    WitnessWifeState4Frame *frame = (WitnessWifeState4Frame *)pFrame;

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
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) > 500.0f) {
            vars->conversationStage = 2;
        }
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->talkPoint) > 100.0f) {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->talkPoint;
            args->callback = NULL;
            args->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
dispatch_stage:
        switch (vars->conversationStage) {
        case 0:
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 1: {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->gardenPoint;
            args->callback = NULL;
            args->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        case 2:
            ScriptImports.Zlink__Lockfacing(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
            vars->conversationStage++;
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/M05/Oneliners/WifeSmalltalkPoolCleaner/M05_WSPC_03Wife";
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 3: {
            volatile ApproachArguments *args;
            vars->conversationStage = 0;
            vars->returnState = &M05_M05_Witnesswife_WalkToPlantsState;
            args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->exitPoint;
            args->callback = NULL;
            args->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
            return SC_CONTINUE;
        }
        }
        goto loop_from_dispatch;
    case 2:
        frame->talkApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        goto dispatch_stage;
    case 3: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
        vars->conversationStage++;
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
            "/M05/Oneliners/WifeSmalltalkPoolCleaner/M05_WSPC_01Wife";
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 5:
        frame->speech1Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithPoolCleanerState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
        goto loop_from_6;
    case 7: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->gardenApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        args->clip = vars->waterAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->talkPoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 9:
        frame->returnApproachResult = ((const ReturnApproachResult *)pFrame->m_pNextVariables)->moveResult;
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        vars->conversationStage++;
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
            "/M05/Oneliners/WifeSmalltalkPoolCleaner/M05_WSPC_02Wife";
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 10: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        frame->speech2Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        args->mirror = 0;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 12:
        pFrame->m_lFunctionIndex = 13;
        return 5.0f;
    case 13:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithPoolCleanerState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 14:
        goto loop_from_14;
    case 15: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->speech3Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 16:
        pFrame->m_lFunctionIndex = 17;
        return 2.0f;
    case 17:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithPoolCleanerState;
        __ob_rt_call_state(pSS, pFrame, 18, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 18:
        goto loop_from_18;
    case 19:
        frame->exitApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_WalkToPlantsState;
        __ob_rt_call_state(pSS, pFrame, 20, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 20:
        goto loop_from_20;
loop_from_dispatch:
loop_from_6:
loop_from_14:
loop_from_18:
loop_from_20:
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

f32 M05_M05_Witnesswife_SmalltalkWithCatererState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_SmalltalkWithCatererState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_SmalltalkWithCatererState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) == 0) {
            break;
        }
        ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M05_M05_Witnesswife_PickUpItem_Frame M05_M05_Witnesswife_PickUpItem;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_SmalltalkWithCatererState_run_Children;

f32 M05_M05_Witnesswife_SmalltalkWithCatererState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeStage[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 1 - SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, approachSource)];
        s8 conversationStage;
        u8 beforeDrinkItem[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, drinkItem2) - (SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 2)];
        REF drinkItem;
        REF drinkSpot;
        u8 beforeKitchenPoint[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, kitchenPoint) - SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, drinkItem)];
        REF kitchenPoint;
    } WitnessWifeVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15[3];
        volatile s32 speech2Result;
        volatile s32 speech3Result;
        volatile s32 speech1Result;
        volatile s32 approachResult;
    } WitnessWifeState5Frame;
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
        volatile FlagBits8 options;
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
        s32 result;
        const char *speechResource;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 options;
        u8 pad16[2];
        volatile REF item;
    } PickupDrinkArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        s32 animType;
        s32 handMode;
        REF item;
    } DrinkActionArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        REF item;
        REF destination;
    } PlaceItemArguments;
    typedef char check_witnesswife_state5_layout[(sizeof(void *) != 4 || (sizeof(WitnessWifeVariables) == 0x304 && sizeof(WitnessWifeState5Frame) == 0x28 && sizeof(ApproachArguments) == 0x24 && sizeof(TurnToArguments) == 0x20 && sizeof(AnimPlayArguments) == 0x1C && sizeof(SpeechArguments) == 0x1C && sizeof(PickupDrinkArguments) == 0x1C && sizeof(DrinkActionArguments) == 0x24 && sizeof(PlaceItemArguments) == 0x20)) ? 1 : -1];

    enum { CallFrameSize = sizeof(M05_M05_Witnesswife_SmalltalkWithCatererState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WitnessWifeVariables *vars = pSS->m_pScriptVariables;
    WitnessWifeState5Frame *frame = (WitnessWifeState5Frame *)pFrame;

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
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) > 500.0f) {
            vars->conversationStage = 2;
        }
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->kitchenPoint) > 100.0f) {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->kitchenPoint;
            args->callback = NULL;
            args->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
dispatch_stage:
        switch (vars->conversationStage) {
        case 0:
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 1:
            vars->conversationStage++;
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/M05/Oneliners/WifeSmalltalkCaterer/M05_WSCat_02Wife";
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            vars->conversationStage = 0;
            vars->returnState = &M05_M05_Witnesswife_WalkToPlantsState;
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/M05/Oneliners/WifeSmalltalkCaterer/M05_WSCat_03Wife";
            __ob_rt_call(pSS, pFrame, 19, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        goto loop_from_dispatch;
    case 2:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        goto dispatch_stage;
    case 3: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->stepFlags.b3 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 2.0f;
    case 5:
        vars->conversationStage++;
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
            "/M05/Oneliners/WifeSmalltalkCaterer/M05_WSCat_01Wife";
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 6: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->speech1Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 5.0f;
    case 8:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithCatererState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 9:
        goto loop_from_9;
    case 10:
        frame->speech2Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->drinkItem;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 11:
        frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ((PickupDrinkArguments *)pFrame->m_pNextVariables)->item = vars->drinkItem;
        ((PickupDrinkArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
        __ob_rt_call(pSS, pFrame, 12, &M05_M05_Witnesswife_PickUpItem_fc);
        return SC_CONTINUE;
    case 12:
        frame->stepFlags.b1 = ((const PickupDrinkArguments *)pFrame->m_pNextVariables)->result.b0;
        if (frame->stepFlags.b1) {
            volatile DrinkActionArguments *args = (volatile DrinkActionArguments *)pFrame->m_pNextVariables;
            args->item = vars->drinkItem;
            args->animType = 3;
            args->handMode = 2;
            args->options.b0 = 1;
            ((volatile DrinkActionArguments *)pFrame->m_pNextVariables)->options.b1 = 0;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_ConsumeItem_fc);
            return SC_CONTINUE;
        case 13: {
            volatile PlaceItemArguments *args = (volatile PlaceItemArguments *)pFrame->m_pNextVariables;
            args->item = vars->drinkItem;
            args->destination = vars->drinkSpot;
            args->options.b0 = 1;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
            return SC_CONTINUE;
        }
        case 14:
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 15:
            frame->stepFlags.b2 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        }
        {
            volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 16:
        pFrame->m_lFunctionIndex = 17;
        return 4.0f;
    case 17:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithCatererState;
        __ob_rt_call_state(pSS, pFrame, 18, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 18:
        goto loop_from_18;
    case 19: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->speech3Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 20:
        pFrame->m_lFunctionIndex = 21;
        return 3.0f;
    case 21:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_WalkToPlantsState;
        __ob_rt_call_state(pSS, pFrame, 22, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 22:
        goto loop_from_22;
loop_from_dispatch:
loop_from_9:
loop_from_18:
loop_from_22:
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

f32 M05_M05_Witnesswife_SmalltalkWithClownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_SmalltalkWithClownState;
        pScriptVariables->civilianPerception = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_SmalltalkWithClownState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->civilianPerception = 0;
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M05_M05_Witnesswife_PickUpItem_Frame M05_M05_Witnesswife_PickUpItem;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_SmalltalkWithClownState_run_Children;

f32 M05_M05_Witnesswife_SmalltalkWithClownState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeStage[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 1 - SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, approachSource)];
        s8 conversationStage;
        u8 beforeDrinkItem[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, drinkItem) - (SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 2)];
        REF drinkItem;
        REF drinkSpot;
        u8 beforeLoungePoint[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, loungePoint) - SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, bbqRef)];
        REF loungePoint;
    } WitnessWifeVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        volatile FlagBits8 extraFlags;
        u8 pad16[2];
        volatile s32 speech2Result;
        volatile s32 speech3Result;
        volatile s32 speech1Result;
        volatile s32 approachResult;
    } WitnessWifeState6Frame;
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
        volatile FlagBits8 options;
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
        s32 result;
        const char *speechResource;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile FlagBits8 options;
        u8 pad16[2];
        volatile REF item;
    } PickupDrinkArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        s32 animType;
        s32 handMode;
        REF item;
    } DrinkActionArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        REF item;
        REF destination;
    } PlaceItemArguments;
    typedef char check_witnesswife_state6_layout[(sizeof(void *) != 4 || (sizeof(WitnessWifeVariables) == 0x310 && sizeof(WitnessWifeState6Frame) == 0x28 && sizeof(ApproachArguments) == 0x24 && sizeof(TurnToArguments) == 0x20 && sizeof(AnimPlayArguments) == 0x1C && sizeof(SpeechArguments) == 0x1C && sizeof(PickupDrinkArguments) == 0x1C && sizeof(DrinkActionArguments) == 0x24 && sizeof(PlaceItemArguments) == 0x20)) ? 1 : -1];

    enum { CallFrameSize = sizeof(M05_M05_Witnesswife_SmalltalkWithClownState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WitnessWifeVariables *vars = pSS->m_pScriptVariables;
    WitnessWifeState6Frame *frame = (WitnessWifeState6Frame *)pFrame;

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
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) > 500.0f) {
            vars->conversationStage = 2;
        }
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->loungePoint) > 100.0f) {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->loungePoint;
            args->callback = NULL;
            args->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
dispatch_stage:
        switch (vars->conversationStage) {
        case 0:
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->drinkSpot;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 1:
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->drinkItem;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 2:
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 28, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        goto loop_from_dispatch;
    case 2:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        goto dispatch_stage;
    case 3:
        frame->stepFlags.b6 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ((PickupDrinkArguments *)pFrame->m_pNextVariables)->item = vars->drinkItem;
        ((PickupDrinkArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
        __ob_rt_call(pSS, pFrame, 4, &M05_M05_Witnesswife_PickUpItem_fc);
        return SC_CONTINUE;
    case 4:
        frame->stepFlags.b7 = ((const PickupDrinkArguments *)pFrame->m_pNextVariables)->result;
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->extraFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 3.0f;
    case 7:
        vars->conversationStage++;
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
            "/M05/Oneliners/WifeSmalltalkClown/M05_WSC_01Wife";
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 8:
        frame->speech1Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 9:
        if (ScriptImports.Item__Getowner(vars->drinkItem) == pSS->m_rThis) {
            volatile DrinkActionArguments *args = (volatile DrinkActionArguments *)pFrame->m_pNextVariables;
            args->item = vars->drinkItem;
            args->animType = 2;
            args->handMode = 3;
            args->options.b0 = 1;
            ((volatile DrinkActionArguments *)pFrame->m_pNextVariables)->options.b1 = 0;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_ConsumeItem_fc);
            return SC_CONTINUE;
        case 10:
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->drinkSpot;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 11: {
            volatile PlaceItemArguments *args = (volatile PlaceItemArguments *)pFrame->m_pNextVariables;
            frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
            args->item = vars->drinkItem;
            args->destination = vars->drinkSpot;
            args->options.b0 = 1;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
            return SC_CONTINUE;
        }
        case 12:
            goto stand_stage0;
        }
stand_stage0:
        {
            volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 13:
        pFrame->m_lFunctionIndex = 14;
        return 5.0f;
    case 14:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithClownState;
        __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 15:
        goto loop_from_15;
    case 16: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->stepFlags.b1 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 17:
        ((PickupDrinkArguments *)pFrame->m_pNextVariables)->item = vars->drinkItem;
        ((PickupDrinkArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
        __ob_rt_call(pSS, pFrame, 18, &M05_M05_Witnesswife_PickUpItem_fc);
        return SC_CONTINUE;
    case 18:
        frame->stepFlags.b2 = ((const PickupDrinkArguments *)pFrame->m_pNextVariables)->result;
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 19:
        frame->stepFlags.b3 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Item__Getowner(vars->drinkItem) == pSS->m_rThis) {
            volatile DrinkActionArguments *args = (volatile DrinkActionArguments *)pFrame->m_pNextVariables;
            args->item = vars->drinkItem;
            args->animType = 2;
            args->handMode = 3;
            args->options.b0 = 1;
            ((volatile DrinkActionArguments *)pFrame->m_pNextVariables)->options.b1 = 0;
            __ob_rt_call(pSS, pFrame, 20, &Alllevels_Human_ConsumeItem_fc);
            return SC_CONTINUE;
        case 20:
            goto speak_stage1;
        }
speak_stage1:
        vars->conversationStage++;
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
            "/M05/Oneliners/WifeSmalltalkClown/M05_WSC_02Wife";
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 21:
        frame->speech2Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Item__Getowner(vars->drinkItem) == pSS->m_rThis) {
            volatile DrinkActionArguments *args = (volatile DrinkActionArguments *)pFrame->m_pNextVariables;
            args->item = vars->drinkItem;
            args->animType = 3;
            args->handMode = 0;
            args->options.b0 = 1;
            ((volatile DrinkActionArguments *)pFrame->m_pNextVariables)->options.b1 = 0;
            __ob_rt_call(pSS, pFrame, 22, &Alllevels_Human_ConsumeItem_fc);
            return SC_CONTINUE;
        case 22:
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->drinkSpot;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 23, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 23: {
            volatile PlaceItemArguments *args = (volatile PlaceItemArguments *)pFrame->m_pNextVariables;
            frame->stepFlags.b4 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
            args->item = vars->drinkItem;
            args->destination = vars->drinkSpot;
            args->options.b0 = 1;
            __ob_rt_call(pSS, pFrame, 24, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
            return SC_CONTINUE;
        }
        case 24:
            goto stand_stage1;
        }
stand_stage1:
        {
            volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 25, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 25:
        pFrame->m_lFunctionIndex = 26;
        return 2.0f;
    case 26:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithClownState;
        __ob_rt_call_state(pSS, pFrame, 27, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 27:
        goto loop_from_27;
    case 28:
        frame->stepFlags.b5 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
            "/M05/Oneliners/WifeSmalltalkClown/M05_WSC_03Wife";
        __ob_rt_call(pSS, pFrame, 29, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 29: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        vars->returnState = &M05_M05_Witnesswife_WalkToPlantsState;
        frame->speech3Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 30, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 30:
        pFrame->m_lFunctionIndex = 31;
        return 2.0f;
    case 31:
        vars->conversationStage = 0;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_WalkToPlantsState;
        __ob_rt_call_state(pSS, pFrame, 32, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 32:
        goto loop_from_32;
loop_from_dispatch:
loop_from_15:
loop_from_27:
loop_from_32:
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

void M05_M05_Witnesswife_on_m05_bbqrigged(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->bbqRigged = 1;
}

void M05_M05_Witnesswife_on_m05_guardee(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->isGuardee = 1;
}

void M05_M05_Witnesswife_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {

    enum { CallFrameSize = sizeof(ScriptStateTransitionFrame),
        FlagCanGreetHitman = 0x8 };
    const M05_M05_Witnesswife_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    LocalVarEntry *frame = SF.Alloc(CallFrameSize);
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_HitmanVisible &&
        (vars->perception.level) < 2U &&
        (vars->wifeFlags & FlagCanGreetHitman)) {
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 800.0f) {
            s32 suit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            if (vars->catererSuit == suit || vars->poolCleanerSuit == suit ||
                vars->clownSuit == suit || vars->witnessSuit == suit) {
                ((ScriptStateTransitionFrame *)frame)->target = &M05_M05_Witnesswife_FollowHitmanState;
                __ob_rt_call_state(pSS, frame, 2, &__ob_rt_change_state);
            } else {
                sc_forward_message(pSS, msg, pData);
            }
        } else {
            sc_forward_message(pSS, msg, pData);
        }
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

f32 M05_M05_Witnesswife_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witnesswife_Variables *pScriptVariables;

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
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->toggledGeom);
        ScriptImports.Friskbox__Setenabled(pScriptVariables->friskBox, 1);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witnesswife_Variables *pScriptVariables;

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
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->toggledGeom);
        ScriptImports.Friskbox__Setenabled(pScriptVariables->friskBox, 1);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witnesswife_Variables *pScriptVariables;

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
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->toggledGeom);
        ScriptImports.Friskbox__Setenabled(pScriptVariables->friskBox, 1);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Witnesswife_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M05_M05_Witnesswife_on_perception(pSS, msg, pData);
        return;
    case MSG_m05_bbqrigged:
        M05_M05_Witnesswife_on_m05_bbqrigged(pSS, msg, pData);
        return;
    case MSG_m05_guardee:
        M05_M05_Witnesswife_on_m05_guardee(pSS, msg, pData);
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

f32 M05_M05_Witnesswife_SayRandomIdleLine(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 useSpeechCallback : 1;
        u8 : 7;
        s32 audioHandle;
        f32 lineChoice;
        const char *line;
    } IdleLineFrame;
    typedef char check_idle_line_frame[(sizeof(void *) != 4 || sizeof(IdleLineFrame) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    enum { ChildFrameSize = sizeof(Alllevels_Human_PlaySpeechLine_Frame) };
    LocalVarEntry *pFrame;
    IdleLineFrame *idle;

    pFrame = __ob_rt_frame(pSS);
    idle = (IdleLineFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        idle->lineChoice = ScriptImports.Engine__Random() * 7.0f;
        if (((volatile IdleLineFrame *)idle)->lineChoice < 4.0f) {
            if (((volatile IdleLineFrame *)idle)->lineChoice < 2.0f) {
                if (((volatile IdleLineFrame *)idle)->lineChoice < 1.0f) {
                    idle->line = "/M05/Oneliners/WifeIdle/M05_WI_01Wife";
                } else {
                    idle->line = "/M05/Oneliners/WifeIdle/M05_WI_02Wife";
                }
            } else {
                if (((volatile IdleLineFrame *)idle)->lineChoice < 3.0f) {
                    idle->line = "/M05/Oneliners/WifeIdle/M05_WI_03Wife";
                } else {
                    idle->line = "/M05/Oneliners/WifeIdle/M05_WI_04Wife";
                }
            }
        } else {
            if (((volatile IdleLineFrame *)idle)->lineChoice < 6.0f) {
                if (((volatile IdleLineFrame *)idle)->lineChoice < 5.0f) {
                    idle->line = "/M05/Oneliners/WifeIdle/M05_WI_05Wife";
                } else {
                    idle->line = "/M05/Oneliners/WifeIdle/M05_WI_06Wife";
                }
            } else {
                idle->line = "/M05/Oneliners/WifeIdle/M05_WI_07Wife";
            }
        }
        if (((volatile IdleLineFrame *)idle)->useSpeechCallback) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->line = idle->line;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, ((volatile IdleLineFrame *)idle)->line);
        break;
    case 2:
        idle->audioHandle = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Witnesswife_root_enter_fc);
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

void M05_M05_Witnesswife_StaticImports(ScriptState *pSS) {
}

void M05_M05_Witnesswife_Initialize(void) {
}

f32 M05_M05_Witnesswife_FlirtWithCatererState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_FlirtWithCatererState;
        ScriptImports.Zgeom__Makeactive(pScriptVariables->toggledGeom);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M05_M05_Witnesswife_StartFollowingHitman_Frame M05_M05_Witnesswife_StartFollowingHitman;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_FlirtWithCatererState_run_Children;

f32 M05_M05_Witnesswife_FlirtWithCatererState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turnResult;
        u8 pad15[3];
        volatile s32 speechResult;
        volatile s32 friskApproachResult;
        volatile s32 corridorApproachResult;
    } WitnessWifeState7Frame;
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
        volatile f32 followDistance;
        volatile REF destination;
    } LeadArguments;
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
        s32 result;
        const char *speechResource;
    } SpeechArguments;

    enum { CallFrameSize = sizeof(M05_M05_Witnesswife_FlirtWithCatererState_run_Children) };
    v3 wifePos;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Witnesswife_Variables *vars = pSS->m_pScriptVariables;
    WitnessWifeState7Frame *frame = (WitnessWifeState7Frame *)pFrame;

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
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 1;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2: {
        volatile AnimPlayArguments *args;
        frame->turnResult.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
            pSS->m_rThis, "/M05/Oneliners/WifeFlirtCaterer/M05_WFC_01Wife");
        args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->flirtClip;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        ScriptImports.Scene__Getobjectposition(&wifePos, pSS->m_rThis);
        if (ScriptImports.Scene__Isposinsidebox(vars->houseArea, &wifePos)) {
            LeadArguments *args;
            ScriptImports.Friskbox__Setenabled(vars->friskBox, 0);
            vars->currentLeadPoint = vars->friskApproachTarget;
            args = (LeadArguments *)pFrame->m_pNextVariables;
            args->destination = vars->friskApproachTarget;
            args->followDistance = 300.0f;
            __ob_rt_call(pSS, pFrame, 4, &M05_M05_Witnesswife_StartFollowingHitman_fc);
            return SC_CONTINUE;
        } else {
lead_to_kitchen:
            {
                LeadArguments *args = (LeadArguments *)pFrame->m_pNextVariables;
                args->destination = vars->kitchenPoint;
                args->followDistance = 300.0f;
                __ob_rt_call(pSS, pFrame, 9, &M05_M05_Witnesswife_StartFollowingHitman_fc);
                return SC_CONTINUE;
            }
        }
    case 4: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->friskApproachTarget;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->friskApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
            "/M05/Oneliners/WifeFriskCaterer/M05_WFrCa_01Wife";
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 6: {
        LeadArguments *args = (LeadArguments *)pFrame->m_pNextVariables;
        frame->speechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        args->destination = vars->friskPosition;
        args->followDistance = 100.0f;
        __ob_rt_call(pSS, pFrame, 7, &M05_M05_Witnesswife_StartFollowingHitman_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->friskPosition;
        args->callback = NULL;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 8:
        frame->corridorApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        goto lead_to_kitchen;
    case 9:
        ScriptImports.Friskbox__Setenabled(vars->friskBox, 1);
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithCatererState;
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

f32 M05_M05_Witnesswife_FlirtWithClownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_FlirtWithClownState;
        pScriptVariables->civilianPerception = 1;
        ScriptImports.Zgeom__Makeactive(pScriptVariables->toggledGeom);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_FlirtWithClownState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->civilianPerception = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M05_M05_Witnesswife_StartFollowingHitman_Frame M05_M05_Witnesswife_StartFollowingHitman;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_FlirtWithClownState_run_Children;

f32 M05_M05_Witnesswife_FlirtWithClownState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeSmalltalkStep[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 0x1];
        s8 smalltalkStep;
        u8 beforePoolWaypoint[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, talkPoint) - (SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 0x2)];
        REF poolWaypoint;
        REF poolApproachTarget;
        u8 beforeFriskPosition[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, friskPosition) - SC_MEMBER_END(M05_M05_Witnesswife_Variables, poolApproachTarget)];
        REF friskPosition;
        u8 beforeHouseArea[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, houseArea) - SC_MEMBER_END(M05_M05_Witnesswife_Variables, friskPosition)];
        REF houseArea;
        REF clownApproachTarget;
        REF friskApproachTarget;
        u8 beforeFlirtClip[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, flirtClip) - SC_MEMBER_END(M05_M05_Witnesswife_Variables, friskApproachTarget)];
        anim flirtClip;
        u8 beforeFriskBox[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, friskBox) - SC_MEMBER_END(M05_M05_Witnesswife_Variables, flirtClip)];
        REF friskBox;
    } WitnesswifeFlirtVariables;
    typedef char check_flirt_variables[(sizeof(void *) != 4 || sizeof(WitnesswifeFlirtVariables) == 0x334) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
        s32 speechHandle;
        s32 friskApproachResult;
        s32 friskWalkResult;
    } WitnesswifeFlirtFrame;
    typedef char check_flirt_frame[(sizeof(void *) != 4 || sizeof(WitnesswifeFlirtFrame) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turnResult;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 playbackMode;
        anim clip;
    } PlayAnimationArguments;
    typedef struct {
        LocalVarEntry header;
        f32 stopDistance;
        REF target;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WalkArguments;
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || SC_MEMBER_OFFSET(TurnArguments, target) == 0x1C) ? 1 : -1];
    typedef char check_walk_arguments[(sizeof(void *) != 4 || SC_MEMBER_OFFSET(WalkArguments, followUp) == 0x20) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M05_M05_Witnesswife_FlirtWithClownState_run_Children),
        TurnSucceeded = 1,
        FlirtPlaybackMode = 1,
        AmbientPlaybackMode = 5 };
    v3 position;
    LocalVarEntry *pFrame;
    WitnesswifeFlirtVariables *variables;
    M05_M05_Witnesswife_FlirtWithClownState_run_Frame *flirt;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    flirt = (M05_M05_Witnesswife_FlirtWithClownState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = Alllevels_Perceptionconverter_savedHitman;
        turn->quickTurn = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        flirt->turnFlags = (flirt->turnFlags & ~TurnSucceeded) |
            (((volatile TurnArguments *)pFrame->m_pNextVariables)->turnResult & TurnSucceeded);
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/WifeFlirtClown/M05_WFCl_01Wife");
        {
            volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
            args->clip = variables->flirtClip;
            args->playbackMode = FlirtPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Scene__Getobjectposition(&position, pSS->m_rThis);
        if (ScriptImports.Scene__Isposinsidebox(variables->houseArea, &position)) {
            ScriptImports.Friskbox__Setenabled(variables->friskBox, 0);
            {
                volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
                args->target = variables->friskApproachTarget;
                args->stopDistance = 300.0f;
            }
            __ob_rt_call(pSS, pFrame, 4, &M05_M05_Witnesswife_StartFollowingHitman_fc);
            return SC_CONTINUE;
        }
approachClown:
        {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = variables->clownApproachTarget;
            args->stopDistance = 250.0f;
        }
        __ob_rt_call(pSS, pFrame, 9, &M05_M05_Witnesswife_StartFollowingHitman_fc);
        return SC_CONTINUE;
    case 4: {
        REF waypoint = variables->friskApproachTarget;
        {
            volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
            args->waypoint = waypoint;
            args->followUp = NULL;
            args->faceWaypoint = 1;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 5: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        ((SpeechArguments *)next)->line = "/M05/Oneliners/WifeFriskClown/M05_WFrCl_01Wife";
        flirt->friskApproachResult = ((WalkArguments *)next)->result;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    }
    case 6:
        flirt->speechHandle = ((SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = variables->friskPosition;
            args->stopDistance = 100.0f;
        }
        __ob_rt_call(pSS, pFrame, 7, &M05_M05_Witnesswife_StartFollowingHitman_fc);
        return SC_CONTINUE;
    case 7: {
        REF waypoint = variables->friskPosition;
        {
            volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
            args->waypoint = waypoint;
            args->followUp = NULL;
            args->faceWaypoint = 1;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 8:
        ((volatile WitnesswifeFlirtFrame *)flirt)->friskWalkResult = ((volatile WalkArguments *)pFrame->m_pNextVariables)->result;
        goto approachClown;
    case 9:
        ScriptImports.Friskbox__Setenabled(variables->friskBox, 1);
        variables->smalltalkStep = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithClownState;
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

f32 M05_M05_Witnesswife_FlirtWithPoolCleanerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_FlirtWithPoolCleanerState;
        pScriptVariables->civilianPerception = 1;
        ScriptImports.Zgeom__Makeactive(pScriptVariables->toggledGeom);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_FlirtWithPoolCleanerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->civilianPerception = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M05_M05_Witnesswife_StartFollowingHitman_Frame M05_M05_Witnesswife_StartFollowingHitman;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_Children;

f32 M05_M05_Witnesswife_FlirtWithPoolCleanerState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeSmalltalkStep[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 0x1];
        s8 smalltalkStep;
        u8 beforePoolWaypoint[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, talkPoint) - (SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, wifeFlags) + 0x2)];
        REF poolWaypoint;
        REF poolApproachTarget;
        u8 beforeFriskPosition[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, friskPosition) - SC_MEMBER_END(M05_M05_Witnesswife_Variables, poolApproachTarget)];
        REF friskPosition;
        u8 beforeHouseArea[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, houseArea) - SC_MEMBER_END(M05_M05_Witnesswife_Variables, friskPosition)];
        REF houseArea;
        REF clownApproachTarget;
        REF friskApproachTarget;
        u8 beforeFlirtClip[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, flirtClip) - SC_MEMBER_END(M05_M05_Witnesswife_Variables, friskApproachTarget)];
        anim flirtClip;
        u8 beforeFriskBox[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, friskBox) - SC_MEMBER_END(M05_M05_Witnesswife_Variables, flirtClip)];
        REF friskBox;
    } WitnesswifeFlirtVariables;
    typedef char check_flirt_variables[(sizeof(void *) != 4 || sizeof(WitnesswifeFlirtVariables) == 0x334) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
        s32 speechHandle;
        s32 poolWalkResult;
        s32 friskApproachResult;
        s32 friskWalkResult;
    } WitnesswifeFlirtFrame;
    typedef char check_flirt_frame[(sizeof(void *) != 4 || sizeof(WitnesswifeFlirtFrame) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turnResult;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 playbackMode;
        anim clip;
    } PlayAnimationArguments;
    typedef struct {
        LocalVarEntry header;
        f32 stopDistance;
        REF target;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WalkArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || SC_MEMBER_OFFSET(TurnArguments, target) == 0x1C) ? 1 : -1];
    typedef char check_walk_arguments[(sizeof(void *) != 4 || SC_MEMBER_OFFSET(WalkArguments, followUp) == 0x20) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_Children),
        TurnSucceeded = 1,
        FlirtPlaybackMode = 1,
        AmbientPlaybackMode = 5 };
    v3 position;
    LocalVarEntry *pFrame;
    WitnesswifeFlirtVariables *variables;
    M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_Frame *flirt;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    flirt = (M05_M05_Witnesswife_FlirtWithPoolCleanerState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = Alllevels_Perceptionconverter_savedHitman;
        turn->quickTurn = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        flirt->turnFlags = (flirt->turnFlags & ~TurnSucceeded) |
            (((volatile TurnArguments *)pFrame->m_pNextVariables)->turnResult & TurnSucceeded);
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/WifeFlirtPoolcleaner/M05_WFP_01Wife");
        {
            volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
            args->clip = variables->flirtClip;
            args->playbackMode = FlirtPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Scene__Getobjectposition(&position, pSS->m_rThis);
        if (ScriptImports.Scene__Isposinsidebox(variables->houseArea, &position)) {
            ScriptImports.Friskbox__Setenabled(variables->friskBox, 0);
            {
                volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
                args->target = variables->friskApproachTarget;
                args->stopDistance = 300.0f;
            }
            __ob_rt_call(pSS, pFrame, 4, &M05_M05_Witnesswife_StartFollowingHitman_fc);
            return SC_CONTINUE;
        }
approachPool:
        {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = variables->poolApproachTarget;
            args->stopDistance = 250.0f;
        }
        __ob_rt_call(pSS, pFrame, 10, &M05_M05_Witnesswife_StartFollowingHitman_fc);
        return SC_CONTINUE;
    case 4: {
        REF waypoint = variables->friskApproachTarget;
        {
            volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
            args->waypoint = waypoint;
            args->followUp = NULL;
            args->faceWaypoint = 1;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((volatile WitnesswifeFlirtFrame *)flirt)->friskApproachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile SpeechArguments *)pFrame->m_pNextVariables)->line = "/M05/Oneliners/WifeFriskPoolcleaner/M05_WFrP_01Wife";
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile WitnesswifeFlirtFrame *)flirt)->speechHandle = ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = variables->friskPosition;
            args->stopDistance = 100.0f;
        }
        __ob_rt_call(pSS, pFrame, 8, &M05_M05_Witnesswife_StartFollowingHitman_fc);
        return SC_CONTINUE;
    case 8: {
        REF waypoint = variables->friskPosition;
        {
            volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
            args->waypoint = waypoint;
            args->followUp = NULL;
            args->faceWaypoint = 1;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 9:
        ((volatile WitnesswifeFlirtFrame *)flirt)->friskWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        goto approachPool;
    case 10: {
        REF waypoint = variables->poolWaypoint;
        {
            volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
            args->waypoint = waypoint;
            args->followUp = NULL;
            args->faceWaypoint = 1;
        }
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 11:
        ((volatile WitnesswifeFlirtFrame *)flirt)->poolWalkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile PlayAnimationArguments *args = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = AmbientPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 12:
        ScriptImports.Friskbox__Setenabled(variables->friskBox, 1);
        variables->smalltalkStep = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_SmalltalkWithPoolCleanerState;
        __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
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

void M05_M05_Witnesswife_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Witnesswife_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_StartFollowingHitman_Children;

f32 M05_M05_Witnesswife_StartFollowingHitman(ScriptState *pSS) {
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *next;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    Alllevels_Human_TurnToFaceObject_Frame *next3;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next4;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next5;
    LocalVarEntry *pFrame;
    volatile M05_M05_Witnesswife_StartFollowingHitman_Frame *vframe;
    LocalVarEntry *child;
    s8 *speechResource;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Witnesswife_StartFollowingHitman_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnesswife_StartFollowingHitman_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnesswife_StartFollowingHitman_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 1;
    case 2:
    case 3:
    case 15:
check_follow_distance:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, (vframe->target)) <= vframe->stopDistance) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, vframe->stopDistance);
        next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile uptr *)&next2->target = (uptr)vframe->target;
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        vframe->walkResult = (u32)((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        vframe->loopIndex = 0;
    case 6:
    case 7:
check_distance_to_hitman:
        if (!(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) <= 500.0f)) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            if ((s8)vframe->loopIndex >= 5) {
                ScriptImports.Friskbox__Setenabled((pScriptVariables->friskBox), 1);
                *(uptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = (uptr)&M05_M05_Witnesswife_WalkToPlantsState;
                __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 9:
            next3 = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
            *(volatile uptr *)&next3->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next3)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next3)->quickTurnByte & 0xFE;
            *(volatile f32 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        } else {
            goto check_follow_distance;
        }
        return 0.0f;
    case 10:
        next = (Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables;
        vframe->turnResult = (vframe->turnResult & 0xFE) | ((u8) * (u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)next)->frameFlags & 1);
        next->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 11:
        next4 = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next4->clip = pScriptVariables->uBGreeting01Anim;
        next4->playbackMode = 1;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 12:
        next5 = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next5->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile u32 *)&next5->playbackMode = 5;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 13:
        if (0.5f < ScriptImports.Engine__Random()) {
            speechResource = "/M05/Oneliners/WifeFollowMe/M05_WFM_01Wife";
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, speechResource);
            pFrame->m_lFunctionIndex = 14;
            return 3.0f;
        }
        speechResource = "/M05/Oneliners/WifeFollowMe/M05_WFM_02Wife";
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, speechResource);
        pFrame->m_lFunctionIndex = 14;
        return 3.0f;
    case 14:
        vframe->loopIndex = vframe->loopIndex + 1;
        goto check_distance_to_hitman;
    case 16:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_WalkToPlantsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_WalkToPlantsState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_WalkToPlantsState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->toggledGeom);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_WalkToPlantsState_run_Children;

f32 M05_M05_Witnesswife_WalkToPlantsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_WalkToPlantsState_run_Frame *frame;
    LocalVarEntry *child;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Witnesswife_WalkToPlantsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnesswife_WalkToPlantsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnesswife_WalkToPlantsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->friskApproachTarget;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->result = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Witnesswife_SwitchToArriveWithDrinkState_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_WaterPlantsState;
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

f32 M05_M05_Witnesswife_ArriveWithDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_ArriveWithDrinkState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_ArriveWithDrinkState_run_Children;

f32 M05_M05_Witnesswife_ArriveWithDrinkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M05_M05_Witnesswife_ArriveWithDrinkState_run_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Witnesswife_ArriveWithDrinkState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnesswife_ArriveWithDrinkState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnesswife_ArriveWithDrinkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state11Waypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->left100Anim;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        if (pScriptVariables->wifeFlags & 1) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_BurningState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        SF.SendScriptCommand(pScriptVariables->burnFx, MSG_m05_bbqburnsmall, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_Cough;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 6: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->left100Anim;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_ConsumeDrinkState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M05_M05_Witnesswife_CarryDrinkToKitchenState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_CarryDrinkToKitchenState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_CarryDrinkToKitchenState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 owner;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        owner = ScriptImports.Item__Getowner(pScriptVariables->drinkItem2);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    M05_M05_Witnesswife_PickUpItem_Frame M05_M05_Witnesswife_PickUpItem;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_CarryDrinkToKitchenState_run_Children;

f32 M05_M05_Witnesswife_CarryDrinkToKitchenState_run(ScriptState *pSS) {
    typedef enum { ScriptReferenceNone = 0 } ScriptReference;
    typedef struct {
        u8 beforeDrinkItem[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, drinkItem2)];
        ScriptReference drinkItem;
        REF drinkSpot;
        u8 beforeKitchenPoint[SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, kitchenPoint) - SC_MEMBER_OFFSET(M05_M05_Witnesswife_Variables, drinkItem)];
        REF kitchenPoint;
    } WitnessWifeVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 pickupResult;
        u8 pad15[3];
        s32 approachResult;
    } WitnessWifeState12Frame;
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
        volatile FlagBits8 options;
        u8 pad16[2];
        volatile REF item;
    } PickupDrinkArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        s32 animType;
        s32 handMode;
        REF item;
    } DrinkActionArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        REF item;
        REF destination;
    } PlaceItemArguments;
    typedef char check_witnesswife_state12_layout[(sizeof(void *) != 4 || (sizeof(WitnessWifeVariables) == 0x304 && sizeof(WitnessWifeState12Frame) == 0x1C && sizeof(ApproachArguments) == 0x24 && sizeof(PickupDrinkArguments) == 0x1C && sizeof(DrinkActionArguments) == 0x24 && sizeof(PlaceItemArguments) == 0x20)) ? 1 : -1];

    enum { CallFrameSize = sizeof(M05_M05_Witnesswife_CarryDrinkToKitchenState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const WitnessWifeVariables *vars = pSS->m_pScriptVariables;
    WitnessWifeState12Frame *frame = (WitnessWifeState12Frame *)pFrame;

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
        args->target = vars->kitchenPoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        {
            PickupDrinkArguments *args = (PickupDrinkArguments *)pFrame->m_pNextVariables;
            args->item = (REF)vars->drinkItem;
            args->options.b0 = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Witnesswife_PickUpItem_fc);
        return SC_CONTINUE;
    case 3:
        frame->pickupResult.b0 = ((const PickupDrinkArguments *)pFrame->m_pNextVariables)->result.b0;
        if (frame->pickupResult.b0) {
            volatile DrinkActionArguments *args = (volatile DrinkActionArguments *)pFrame->m_pNextVariables;
            args->item = (REF)vars->drinkItem;
            args->animType = 1;
            args->handMode = 0;
            args->options.b0 = 1;
            ((volatile DrinkActionArguments *)pFrame->m_pNextVariables)->options.b1 = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_ConsumeItem_fc);
            return SC_CONTINUE;
        case 4: {
            volatile PlaceItemArguments *args = (volatile PlaceItemArguments *)pFrame->m_pNextVariables;
            args->item = (REF)vars->drinkItem;
            args->destination = vars->drinkSpot;
            args->options.b0 = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
            return SC_CONTINUE;
        }
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M05_M05_Witnesswife_SwitchToArriveWithDrinkState_fc);
        return SC_CONTINUE;
    case 6:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_ArriveWithDrinkState;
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

f32 M05_M05_Witnesswife_ConsumeDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_ConsumeDrinkState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_ConsumeDrinkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 owner;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        owner = ScriptImports.Item__Getowner(pScriptVariables->drinkItem3);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M05_M05_Witnesswife_PickUpItem_Frame M05_M05_Witnesswife_PickUpItem;
    M05_M05_Witnesswife_SayRandomIdleLine_Frame M05_M05_Witnesswife_SayRandomIdleLine;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_ConsumeDrinkState_run_Children;

f32 M05_M05_Witnesswife_ConsumeDrinkState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15[3];
        s32 approachResult;
    } WitnessWifeState13Frame;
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
        volatile FlagBits8 options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 options;
        u8 pad16[2];
        volatile REF item;
    } PickupDrinkArguments;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 options;
    } IdleDrinkArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        s32 animType;
        s32 handMode;
        REF item;
    } DrinkActionArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        REF item;
        REF destination;
    } PlaceItemArguments;

    enum { CallFrameSize = sizeof(M05_M05_Witnesswife_ConsumeDrinkState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Witnesswife_Variables *vars = pSS->m_pScriptVariables;
    WitnessWifeState13Frame *frame = (WitnessWifeState13Frame *)pFrame;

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
        args->target = vars->tablePoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = (REF)vars->drinkItem3;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 1;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ((PickupDrinkArguments *)pFrame->m_pNextVariables)->item = (REF)vars->drinkItem3;
        ((PickupDrinkArguments *)pFrame->m_pNextVariables)->options.b0 = 1;
        __ob_rt_call(pSS, pFrame, 4, &M05_M05_Witnesswife_PickUpItem_fc);
        return SC_CONTINUE;
    case 4:
        frame->stepFlags.b1 = ((const PickupDrinkArguments *)pFrame->m_pNextVariables)->result.b0;
        if (frame->stepFlags.b1) {
            ((IdleDrinkArguments *)pFrame->m_pNextVariables)->options.b0 = 1;
            __ob_rt_call(pSS, pFrame, 5, &M05_M05_Witnesswife_SayRandomIdleLine_fc);
            return SC_CONTINUE;
        case 5: {
            volatile DrinkActionArguments *args = (volatile DrinkActionArguments *)pFrame->m_pNextVariables;
            args->item = (REF)vars->drinkItem3;
            args->animType = 2;
            args->handMode = 3;
            args->options.b0 = 1;
            ((volatile DrinkActionArguments *)pFrame->m_pNextVariables)->options.b1 = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_ConsumeItem_fc);
            return SC_CONTINUE;
        }
        case 6: {
            volatile PlaceItemArguments *args = (volatile PlaceItemArguments *)pFrame->m_pNextVariables;
            args->item = (REF)vars->drinkItem3;
            args->destination = vars->drinkSpot3;
            args->options.b0 = 1;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
            return SC_CONTINUE;
        }
        }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M05_M05_Witnesswife_SwitchToArriveWithDrinkState_fc);
        return SC_CONTINUE;
    case 8:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_TendPlantsState;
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

f32 M05_M05_Witnesswife_TendPlantsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_TendPlantsState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnesswife_TendPlantsState_destroy(ScriptState *pSS) {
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    LocalVarEntry header;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_TendPlantsState_run_Children;

f32 M05_M05_Witnesswife_TendPlantsState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        REF target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 pad15;
        anim clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;

    enum { CallFrameSize = sizeof(M05_M05_Witnesswife_TendPlantsState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Witnesswife_Variables *vars = pSS->m_pScriptVariables;
    M05_M05_Witnesswife_TendPlantsState_run_Frame *frame = (M05_M05_Witnesswife_TendPlantsState_run_Frame *)pFrame;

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
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = vars->plantPointA;
            vargs->followUp = NULL;
            vargs->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        frame->move1Result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        args->clip = vars->carryCanAnim;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)args)->mirror = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = vars->plantPointB;
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->move2Result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 5: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = vars->waterAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->carryCanAnim;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)args)->mirror = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = vars->plantPointA;
            vargs->followUp = NULL;
            vargs->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 8:
        frame->move3Result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M05_M05_Witnesswife_SwitchToArriveWithDrinkState_fc);
        return SC_CONTINUE;
    case 10:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_WaterPlantsState;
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

f32 M05_M05_Witnesswife_WaterPlantsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnesswife_WaterPlantsState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M05_M05_Witnesswife_SayRandomIdleLine_Frame M05_M05_Witnesswife_SayRandomIdleLine;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnesswife_WaterPlantsState_run_Children;

f32 M05_M05_Witnesswife_WaterPlantsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnesswife_WaterPlantsState_run_Frame *frame;
    LocalVarEntry *child;
    M05_M05_Witnesswife_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Witnesswife_WaterPlantsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnesswife_WaterPlantsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnesswife_WaterPlantsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->waterPlantsWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M05_M05_Witnesswife_SayRandomIdleLine_Frame *)pFrame->m_pNextVariables)->useSpeechCallback = 0;
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Witnesswife_SayRandomIdleLine_fc);
        return SC_CONTINUE;
    case 3: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->waterAnim;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        pScriptVariables->flag290_3 = 1;
        __ob_rt_call(pSS, pFrame, 5, &M05_M05_Witnesswife_SwitchToArriveWithDrinkState_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnesswife_CarryDrinkToKitchenState;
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
