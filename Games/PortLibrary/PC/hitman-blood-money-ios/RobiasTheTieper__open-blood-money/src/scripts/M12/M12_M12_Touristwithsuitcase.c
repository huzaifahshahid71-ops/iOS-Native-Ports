#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

enum {
    AlienUseableTryReserveOffset = 0,
    AlienUseableUseObjectOffset = 0x18
};

#define M12_M12_TOURISTWITHSUITCASE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 touristFlags; \
        struct { \
            u8 suitcaseChecked : 1; \
            u8 wasDamaged : 1; \
            u8 xrayPassed : 1; \
            u8 flag290_3 : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF suitcase2; \
    s32 target3; \
    REF checkpoint; \
    REF guardQuarterNotifyTarget; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state4NextState; \
    REF suitcase; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state3Target; \
    REF xrayReceiver; \
    REF useablePointRef; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state12Target; \
    REF suitcasePlacement; \
    REF xrayWaitPoint; \
    REF pickUpWaypoint; \
    const STATECONTROLLER *state12NextState; \
    anim putDownClip; \
    anim smokingAnim;

typedef struct {
    M12_M12_TOURISTWITHSUITCASE_VARIABLES
} M12_M12_Touristwithsuitcase_Variables;
typedef char check_m12_m12_touristwithsuitcase_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_Variables) == 0x2d0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_HANDLEWEAPONPICKUP_ARGUMENTS
} M12_M12_Touristwithsuitcase_HandleWeaponPickup_Frame;
typedef char check_m12_m12_touristwithsuitcase_handleweaponpickup_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_HandleWeaponPickup_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF placement;
    u8 itemFlags;
    u8 unknown21[3];
    s32 pickUpFrame;
    REF heldItem;
} M12_M12_Touristwithsuitcase_PickUpSuitcase_Frame;
typedef char check_m12_m12_touristwithsuitcase_pickupsuitcase_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_PickUpSuitcase_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF item;
    u8 itemFlags;
    u8 unknown19[3];
    s32 putDownFrame;
    f32 placeDistance;
    f32 placeHeight;
    f32 x;
    f32 y;
    f32 z;
    f32 x2;
    f32 y2;
    f32 z2;
    REF placedItem;
    f32 x3;
    f32 y3;
    f32 z3;
    f32 x4;
    f32 y4;
    f32 z4;
} M12_M12_Touristwithsuitcase_PutDownSuitcase_Frame;
typedef char check_m12_m12_touristwithsuitcase_putdownsuitcase_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_PutDownSuitcase_Frame) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 attachResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 attachResultPad;
    u8 unknown16;
    u8 unknown17;
} M12_M12_Touristwithsuitcase_root_enter_Frame;
typedef char check_m12_m12_touristwithsuitcase_root_enter_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 walkResult;
} M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_walktotourpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 pickedUp : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_pickupsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_putdownsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_asktoentercheckpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 waitStart;
    s32 walkResult;
} M12_M12_Touristwithsuitcase_WaitForXrayState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_waitforxraystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_WaitForXrayState_run_Frame) == 0x1c) ? 1 : -1];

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
    u8 unknown18[4];
    f32 alertDeadline;
    f32 speechRoll;
    u8 unknown24[4];
} M12_M12_Touristwithsuitcase_WatchItemOwnerState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_watchitemownerstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_WatchItemOwnerState_run_Frame) == 0x28) ? 1 : -1];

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
    f32 distToSuitcase;
    f32 distCheck;
    u8 unknown20[8];
} M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_followsuitcaseownerstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M12_M12_Touristwithsuitcase_ReturnToTourState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_returntotourstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_ReturnToTourState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 flags14Pad[3];
    ScriptArgumentWord moveResult;
} M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_collectsuitcasefromxraystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_gotoguardquarterstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M12_M12_Touristwithsuitcase_EnterCheckpointState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_entercheckpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_EnterCheckpointState_run_Frame) == 0x18) ? 1 : -1];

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
    REF useableSS;
    u8 unknown1C[4];
} M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_checksuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 useResults;
    u8 unknown15[3];
    REF useable;
} M12_M12_Touristwithsuitcase_UseSuitcaseState_run_Frame;
typedef char check_m12_m12_touristwithsuitcase_usesuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristwithsuitcase_UseSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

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
extern REF Alllevels_Perceptionconverter_savedHitman;

extern u8 M12_M12_Touristwithsuitcase_savedStatic0;

const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_HandleWeaponPickup_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WatchItemOwnerState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WatchItemOwnerState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WatchItemOwnerState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_WatchItemOwnerState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PutDownSuitcase_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_root_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_root;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PickUpSuitcase_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_IdleState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_ReturnToTourState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_ReturnToTourState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_ReturnToTourState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_GoToGuardQuarterState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_EnterCheckpointState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_EnterCheckpointState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_EnterCheckpointState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_CheckSuitcaseState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_CheckSuitcaseState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_UseSuitcaseState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_UseSuitcaseState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForNextTourPointState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_WaitForNextTourPointState;
const STATECONTROLLER M12_M12_Touristwithsuitcase_FollowTourState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WalkToTourPointState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WalkToTourPointState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_WalkToTourPointState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PickUpSuitcaseState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_PickUpSuitcaseState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PutDownSuitcaseState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_PutDownSuitcaseState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_AskToEnterCheckpointState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_IdleState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_IdleState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForXrayState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForXrayState_run_fc;
const STATECONTROLLER M12_M12_Touristwithsuitcase_WaitForXrayState;
f32 M12_M12_Touristwithsuitcase_root_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_HandleWeaponPickup(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_WatchItemOwnerState_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_WatchItemOwnerState_destroy(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_WatchItemOwnerState_run(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_Imports(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristwithsuitcase_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristwithsuitcase_on_m12_gotoguardquarter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristwithsuitcase_on_m12_xrayok(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristwithsuitcase_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristwithsuitcase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Touristwithsuitcase_PutDownSuitcase(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_root_run(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_StaticImports(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_Initialize(void);
f32 M12_M12_Touristwithsuitcase_PickUpSuitcase(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_IdleState_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_ReturnToTourState_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_ReturnToTourState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_EnterCheckpointState_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_EnterCheckpointState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_CheckSuitcaseState_destroy(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_CheckSuitcaseState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_UseSuitcaseState_run(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_on_m12_gotoguardquarter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristwithsuitcase_WaitForNextTourPointState_on_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Touristwithsuitcase_WaitForNextTourPointState_run(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_WaitForNextTourPointState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Touristwithsuitcase_WalkToTourPointState_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_WalkToTourPointState_run(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Touristwithsuitcase_PickUpSuitcaseState_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_PutDownSuitcaseState_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_on_m12_iwanttoenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_IdleState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_enter(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_run(ScriptState *pSS);
f32 M12_M12_Touristwithsuitcase_WaitForXrayState_enter(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_WaitForXrayState_on_m12_xrayok(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristwithsuitcase_WaitForXrayState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Touristwithsuitcase_WaitForXrayState_run(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_UnpackResources(ScriptState *pSS);
void M12_M12_Touristwithsuitcase_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Touristwithsuitcase_functions[] = {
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
    &M12_M12_Touristwithsuitcase_HandleWeaponPickup_fc,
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
    &M12_M12_Touristwithsuitcase_PickUpSuitcase_fc,
};
enum {
    VSlot_SetAlertLevel = 0
};
static const STATECONTROLLER *const M12_M12_Touristwithsuitcase_virtual_states[] = {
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
    &M12_M12_Touristwithsuitcase_IdleState,
};
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_root_enter_fc = { M12_M12_Touristwithsuitcase_root_enter, sizeof(M12_M12_Touristwithsuitcase_root_enter_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_HandleWeaponPickup_fc = { M12_M12_Touristwithsuitcase_HandleWeaponPickup, sizeof(M12_M12_Touristwithsuitcase_HandleWeaponPickup_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WatchItemOwnerState_enter_fc = { M12_M12_Touristwithsuitcase_WatchItemOwnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WatchItemOwnerState_destroy_fc = { M12_M12_Touristwithsuitcase_WatchItemOwnerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WatchItemOwnerState_run_fc = { M12_M12_Touristwithsuitcase_WatchItemOwnerState_run, sizeof(M12_M12_Touristwithsuitcase_WatchItemOwnerState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_WatchItemOwnerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PutDownSuitcase_fc = { M12_M12_Touristwithsuitcase_PutDownSuitcase, sizeof(M12_M12_Touristwithsuitcase_PutDownSuitcase_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_PutDownSuitcase_Frame, itemFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_root_run_fc = { M12_M12_Touristwithsuitcase_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PickUpSuitcase_fc = { M12_M12_Touristwithsuitcase_PickUpSuitcase, sizeof(M12_M12_Touristwithsuitcase_PickUpSuitcase_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_PickUpSuitcase_Frame, itemFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_fc = { M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run, sizeof(M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_IdleState_enter_fc = { M12_M12_Touristwithsuitcase_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_ReturnToTourState_enter_fc = { M12_M12_Touristwithsuitcase_ReturnToTourState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_ReturnToTourState_run_fc = { M12_M12_Touristwithsuitcase_ReturnToTourState_run, sizeof(M12_M12_Touristwithsuitcase_ReturnToTourState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_ReturnToTourState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_enter_fc = { M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_fc = { M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run, sizeof(M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_fc = { M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run, sizeof(M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_EnterCheckpointState_enter_fc = { M12_M12_Touristwithsuitcase_EnterCheckpointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_EnterCheckpointState_run_fc = { M12_M12_Touristwithsuitcase_EnterCheckpointState_run, sizeof(M12_M12_Touristwithsuitcase_EnterCheckpointState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_EnterCheckpointState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_CheckSuitcaseState_destroy_fc = { M12_M12_Touristwithsuitcase_CheckSuitcaseState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_fc = { M12_M12_Touristwithsuitcase_CheckSuitcaseState_run, sizeof(M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_UseSuitcaseState_run_fc = { M12_M12_Touristwithsuitcase_UseSuitcaseState_run, sizeof(M12_M12_Touristwithsuitcase_UseSuitcaseState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_UseSuitcaseState_run_Frame, useResults), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForNextTourPointState_run_fc = { M12_M12_Touristwithsuitcase_WaitForNextTourPointState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WalkToTourPointState_enter_fc = { M12_M12_Touristwithsuitcase_WalkToTourPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WalkToTourPointState_run_fc = { M12_M12_Touristwithsuitcase_WalkToTourPointState_run, sizeof(M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PickUpSuitcaseState_enter_fc = { M12_M12_Touristwithsuitcase_PickUpSuitcaseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run_fc = { M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run, sizeof(M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PutDownSuitcaseState_enter_fc = { M12_M12_Touristwithsuitcase_PutDownSuitcaseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_fc = { M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run, sizeof(M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run_fc = { M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run, sizeof(M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_IdleState_run_fc = { M12_M12_Touristwithsuitcase_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_enter_fc = { M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_run_fc = { M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForXrayState_enter_fc = { M12_M12_Touristwithsuitcase_WaitForXrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristwithsuitcase_WaitForXrayState_run_fc = { M12_M12_Touristwithsuitcase_WaitForXrayState_run, sizeof(M12_M12_Touristwithsuitcase_WaitForXrayState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristwithsuitcase_WaitForXrayState_run_Frame, waitStart), 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_root = { &M12_M12_Touristwithsuitcase_root_run_fc, &M12_M12_Touristwithsuitcase_root_enter_fc, 0, 0, M12_M12_Touristwithsuitcase_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_WatchItemOwnerState = { &M12_M12_Touristwithsuitcase_WatchItemOwnerState_run_fc, &M12_M12_Touristwithsuitcase_WatchItemOwnerState_enter_fc, &M12_M12_Touristwithsuitcase_WatchItemOwnerState_destroy_fc, 0, M12_M12_Touristwithsuitcase_functions, 2, 5, &M12_M12_Touristwithsuitcase_root, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState = { &M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_fc, 0, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_ReturnToTourState = { &M12_M12_Touristwithsuitcase_ReturnToTourState_run_fc, &M12_M12_Touristwithsuitcase_ReturnToTourState_enter_fc, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState = { &M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_fc, &M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_enter_fc, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_GoToGuardQuarterState = { &M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_fc, 0, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_EnterCheckpointState = { &M12_M12_Touristwithsuitcase_EnterCheckpointState_run_fc, &M12_M12_Touristwithsuitcase_EnterCheckpointState_enter_fc, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_CheckSuitcaseState = { &M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_fc, 0, &M12_M12_Touristwithsuitcase_CheckSuitcaseState_destroy_fc, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_UseSuitcaseState = { &M12_M12_Touristwithsuitcase_UseSuitcaseState_run_fc, 0, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_WaitForNextTourPointState = { &M12_M12_Touristwithsuitcase_WaitForNextTourPointState_run_fc, 0, 0, M12_M12_Touristwithsuitcase_WaitForNextTourPointState_messages, M12_M12_Touristwithsuitcase_functions, 4, 5, &M12_M12_Touristwithsuitcase_FollowTourState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_FollowTourState = { &SuspendState_run_fc, 0, 0, M12_M12_Touristwithsuitcase_WaitForNextTourPointState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_WalkToTourPointState = { &M12_M12_Touristwithsuitcase_WalkToTourPointState_run_fc, &M12_M12_Touristwithsuitcase_WalkToTourPointState_enter_fc, 0, M12_M12_Touristwithsuitcase_WaitForNextTourPointState_messages, M12_M12_Touristwithsuitcase_functions, 4, 5, &M12_M12_Touristwithsuitcase_FollowTourState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_PickUpSuitcaseState = { &M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run_fc, &M12_M12_Touristwithsuitcase_PickUpSuitcaseState_enter_fc, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_PutDownSuitcaseState = { &M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_fc, &M12_M12_Touristwithsuitcase_PutDownSuitcaseState_enter_fc, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_AskToEnterCheckpointState = { &M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run_fc, 0, 0, M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_IdleState = { &M12_M12_Touristwithsuitcase_IdleState_run_fc, &M12_M12_Touristwithsuitcase_IdleState_enter_fc, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 2, 5, &M12_M12_Touristwithsuitcase_root, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState = { &M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_run_fc, &M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_enter_fc, 0, M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
const STATECONTROLLER M12_M12_Touristwithsuitcase_WaitForXrayState = { &M12_M12_Touristwithsuitcase_WaitForXrayState_run_fc, &M12_M12_Touristwithsuitcase_WaitForXrayState_enter_fc, 0, M12_M12_Touristwithsuitcase_WaitForXrayState_messages, M12_M12_Touristwithsuitcase_functions, 3, 5, &M12_M12_Touristwithsuitcase_IdleState, 0 };
static const SCRIPTIMPORT M12_M12_Touristwithsuitcase_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Touristwithsuitcase_statics[] = { { SGST_RAW, sizeof(M12_M12_Touristwithsuitcase_savedStatic0), &M12_M12_Touristwithsuitcase_savedStatic0 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Touristwithsuitcase = {
    "M12_M12_Touristwithsuitcase",
    sizeof(M12_M12_Touristwithsuitcase_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M12_M12_Touristwithsuitcase_root,
    &__ob_script_Alllevels_Civilian,
    M12_M12_Touristwithsuitcase_virtual_states,
    M12_M12_Touristwithsuitcase_ProcessMessage,
    M12_M12_Touristwithsuitcase_Initialize,
    M12_M12_Touristwithsuitcase_statics,
    M12_M12_Touristwithsuitcase_Imports,
    M12_M12_Touristwithsuitcase_StaticImports,
    M12_M12_Touristwithsuitcase_UnpackResources,
    M12_M12_Touristwithsuitcase_UnpackStaticResources,
    M12_M12_Touristwithsuitcase_properties
};

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M12_M12_Touristwithsuitcase_root_enter_Children;

f32 M12_M12_Touristwithsuitcase_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_root_enter_Frame *frame;
    LocalVarEntry *child;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristwithsuitcase_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->smokingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient02/Smoking");
        pScriptVariables->suitcaseChecked = 0;
        pScriptVariables->flag290_3 = 0;
        pScriptVariables->xrayPassed = 0;
        pScriptVariables->wasDamaged = 0;
        pScriptVariables->putDownClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/PutDown_Suitcase");
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_IdleState;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->suitcase;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->attachResult = (frame->attachResult & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_HandleWeaponPickup_Frame Alllevels_Human_HandleWeaponPickup;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_HandleWeaponPickup_Children;

f32 M12_M12_Touristwithsuitcase_HandleWeaponPickup(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_HandleWeaponPickup_Frame *frame;
    volatile M12_M12_Touristwithsuitcase_HandleWeaponPickup_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristwithsuitcase_HandleWeaponPickup_Frame *)pFrame;
    vframe = (volatile M12_M12_Touristwithsuitcase_HandleWeaponPickup_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_HandleWeaponPickup_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_HandleWeaponPickup_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->touristFlags & 2)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        {
            volatile Alllevels_Human_HandleWeaponPickup_Frame *args = (volatile Alllevels_Human_HandleWeaponPickup_Frame *)pFrame->m_pNextVariables;
            args->weapon = vframe->weapon;
            args->flag = *(volatile u8 *)&frame->frameFlags;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_HandleWeaponPickup_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Touristwithsuitcase_WatchItemOwnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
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

f32 M12_M12_Touristwithsuitcase_WatchItemOwnerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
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
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_WatchItemOwnerState_run_Children;

f32 M12_M12_Touristwithsuitcase_WatchItemOwnerState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct SuitcaseVars {
        u8 pad_000[SC_MEMBER_OFFSET(M12_M12_Touristwithsuitcase_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M12_M12_Touristwithsuitcase_Variables, perception.level) - SC_MEMBER_OFFSET(M12_M12_Touristwithsuitcase_Variables, approachSource)];
        s32 walkMode;
        u8 pad_06C[SC_MEMBER_OFFSET(M12_M12_Touristwithsuitcase_Variables, suitcase) - SC_MEMBER_OFFSET(M12_M12_Touristwithsuitcase_Variables, perception.dress)];
        REF suitcaseRef;
    };
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct SuitcaseState1Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        enum MoveResult followResult;
        f32 alertDeadline;
        f32 speechRoll;
        enum MoveResult returnMoveResult;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtTargetArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct ReportArgs {
        LocalVarEntry header;
        REF target;
        f32 dist;
        u32 interest;
        u32 info;
    };
    struct FollowDistArgs {
        LocalVarEntry header;
        enum MoveResult result;
        f32 minDist;
        f32 stopDist;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct AlertLevelArgs {
        LocalVarEntry header;
        s32 level;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        uptr item;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF item;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct SuitcaseVars) == 0x2AC ? 1 : -1];

    u16 frameSize = sizeof(M12_M12_Touristwithsuitcase_WatchItemOwnerState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct SuitcaseVars *vars = (struct SuitcaseVars *)pSS->m_pScriptVariables;
    struct SuitcaseState1Frame *frame = (struct SuitcaseState1Frame *)pFrame;
    volatile struct SuitcaseState1Frame *vframe = (volatile struct SuitcaseState1Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        REF owner;
        ((FlagBits8 *)&frame->flags)->b2 = 1;
        owner = ScriptImports.Item__Getowner(vars->suitcaseRef);
        if (owner == Alllevels_Perceptionconverter_savedHitman) {
            volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = owner;
            ((volatile FlagBits8 *)&turn->options)->b0 = 1;
            ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 2:
            ((FlagBits8 *)&frame->flags)->b1 = ((volatile FlagBits8 *)&((struct LookAtTargetArgs *)pFrame->m_pNextVariables)->result)->b0;
            ((volatile struct LookAtArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 3:
            if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
                frame->speechRoll = ScriptImports.Engine__Random();
                if (vframe->speechRoll < 0.66f) {
                    if (vframe->speechRoll < 0.33f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/AllLevels/Oneliners/Generic/Female/WhenPushed/All_G_C_WP_01CF");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/AllLevels/Oneliners/Generic/Female/WhenPushed/All_G_C_WP_03CF");
                    }
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/AllLevels/Oneliners/Generic/Female/WhenPushed/All_G_C_WP_04CF");
                }
            }
        }
        frame->alertDeadline = ScriptImports.Engine__Gettime() + 10.0f;
    }
    case 4:
    case 5:
follow_loop:
        if (ScriptImports.Item__Getowner(vars->suitcaseRef) == Alllevels_Perceptionconverter_savedHitman) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            if (vframe->alertDeadline < ScriptImports.Engine__Gettime()) {
                volatile struct ReportArgs *rep = (volatile struct ReportArgs *)pFrame->m_pNextVariables;
                rep->info = 15;
                pSS->m_Flags |= SC_KEEP_RUNNING;
                rep->interest = 4;
                vars->returnState = &Alllevels_Basefunc_FollowPathState;
                rep->target = Alllevels_Perceptionconverter_savedHitman;
                rep->dist = 0.0f;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_StorePerception_fc);
                return SC_CONTINUE;
            case 7:
                ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Human_HideFromThreatState;
                __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 8:
                pSS->m_Flags &= ~SC_KEEP_RUNNING;
            }
            if (300.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
                volatile struct FollowDistArgs *follow = (volatile struct FollowDistArgs *)pFrame->m_pNextVariables;
                follow->target = Alllevels_Perceptionconverter_savedHitman;
                follow->stopDist = -150.0f;
                follow->followUp = NULL;
                follow->minDist = 20.0f;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_FollowObjectRunning_fc);
                return SC_CONTINUE;
            case 9:
                frame->followResult = ((volatile struct FollowDistArgs *)pFrame->m_pNextVariables)->result;
            }
            goto follow_loop;
        }
    case 10: {
        volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->suitcaseRef;
        move->followUp = NULL;
        move->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 11: {
        struct MoveObjArgs *prev = (struct MoveObjArgs *)pFrame->m_pNextVariables;
        const FUNCTIONCONTROLLER *fc;
        ((volatile struct SuitcaseVars *)vars)->walkMode = 0;
        vframe->returnMoveResult = prev->result;
        fc = ((const FUNCTIONCONTROLLER *volatile *)pSS->m_pFunctionsVirtualTable)[0];
        ((volatile struct AlertLevelArgs *)prev)->level = 0;
        __ob_rt_call(pSS, pFrame, 12, fc);
        return SC_CONTINUE;
    }
    case 12:
        ((volatile struct PickupItemArgs *)pFrame->m_pNextVariables)->item = vars->suitcaseRef;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 13: {
        struct StateChangeArgs *out = (struct StateChangeArgs *)pFrame->m_pNextVariables;
        ((FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&out->result)->b0;
        if (vars->returnState != NULL) {
            ((struct ChangeStateArgs *)out)->state = vars->returnState;
            __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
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

void M12_M12_Touristwithsuitcase_Imports(ScriptState *pSS) {
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->state12Target, sizeof(pScriptVariables->state12Target));
    SF.Input(&pScriptVariables->state4NextState, sizeof(pScriptVariables->state4NextState));
    SF.Input(&pScriptVariables->suitcase, sizeof(pScriptVariables->suitcase));
    SF.Input(&pScriptVariables->state3Target, sizeof(pScriptVariables->state3Target));
    SF.Input(&pScriptVariables->useablePointRef, sizeof(pScriptVariables->useablePointRef));
    SF.Input(&pScriptVariables->pickUpWaypoint, sizeof(pScriptVariables->pickUpWaypoint));
    SF.Input(&pScriptVariables->xrayWaitPoint, sizeof(pScriptVariables->xrayWaitPoint));
    SF.Input(&pScriptVariables->suitcasePlacement, sizeof(pScriptVariables->suitcasePlacement));
    SF.Input(&pScriptVariables->xrayReceiver, sizeof(pScriptVariables->xrayReceiver));
    SF.Input(&pScriptVariables->suitcase2, sizeof(pScriptVariables->suitcase2));
    SF.Input(&pScriptVariables->guardQuarterNotifyTarget, sizeof(pScriptVariables->guardQuarterNotifyTarget));
    SF.Input(&pScriptVariables->checkpoint, sizeof(pScriptVariables->checkpoint));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
}

void M12_M12_Touristwithsuitcase_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->wasDamaged = 1;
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

void M12_M12_Touristwithsuitcase_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF item;
        s32 reason;
    } ItemWatchEvent;
    const f32 noticeDistance = 300.0f;
    const M12_M12_Touristwithsuitcase_Variables *variables = pSS->m_pScriptVariables;
    const ItemWatchEvent *event = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));
    s32 currentWatcher;

    if (transition == NULL) {
        ZDebugBreak();
    }
    if (event->item == variables->suitcase && event->reason == 0 &&
        variables->perception.level < eInterestlevel_Threatening &&
        (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) ||
            ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, variables->suitcase) < noticeDistance)) {
        currentWatcher = (s8)M12_M12_Touristwithsuitcase_savedStatic0;
        if (currentWatcher == 0 || currentWatcher == pSS->m_rThis) {
            M12_M12_Touristwithsuitcase_savedStatic0 = (u8)pSS->m_rThis;
            transition->target = &M12_M12_Touristwithsuitcase_WatchItemOwnerState;
            __ob_rt_call_state(pSS, &transition->header, 6, &__ob_rt_change_state);
        }
    }
    SF.Free(transition);
}

void M12_M12_Touristwithsuitcase_on_m12_gotoguardquarter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Touristwithsuitcase_GoToGuardQuarterState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Touristwithsuitcase_on_m12_xrayok(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->xrayPassed = 1;
}

void M12_M12_Touristwithsuitcase_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF object;
    } ObjectVisibleEvent;
    const M12_M12_Touristwithsuitcase_Variables *variables = pSS->m_pScriptVariables;
    const ObjectVisibleEvent *event = pData;
    ScriptStateTransitionFrame *change = SF.Alloc(sizeof(*change));

    if (change == NULL) {
        ZDebugBreak();
    }
    if (event->object == variables->suitcase && ScriptImports.Item__Getowner(event->object) == Alllevels_Perceptionconverter_savedHitman) {
        change->target = &M12_M12_Touristwithsuitcase_WatchItemOwnerState;
        __ob_rt_call_state(pSS, &change->header, 7, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
            void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
            pSS->m_pMessageHandler = pParent;
            if (pProcess != NULL) {
                pProcess(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(change);
}

void M12_M12_Touristwithsuitcase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_itemwatch:
        M12_M12_Touristwithsuitcase_on_itemwatch(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        M12_M12_Touristwithsuitcase_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_m12_gotoguardquarter:
        M12_M12_Touristwithsuitcase_on_m12_gotoguardquarter(pSS, msg, pData);
        return;
    case MSG_m12_xrayok:
        M12_M12_Touristwithsuitcase_on_m12_xrayok(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M12_M12_Touristwithsuitcase_on_actordamage(pSS, msg, pData);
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
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M12_M12_Touristwithsuitcase_PutDownSuitcase_Children;

f32 M12_M12_Touristwithsuitcase_PutDownSuitcase(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF item;
        u8 itemFlags;
        s32 putDownFrame;
        f32 placeDistance;
        f32 placeHeight;
        v3 direction;
        v3 position;
        REF placedItem;
        v3 itemDirection;
        v3 itemPosition;
    } PutDownItemFrame;
    typedef char check_put_down_frame[(sizeof(void *) != 4 ||
                                          (sizeof(PutDownItemFrame) == 0x5C &&
                                              SC_MEMBER_OFFSET(PutDownItemFrame, putDownFrame) == 0x1C &&
                                              SC_MEMBER_OFFSET(PutDownItemFrame, direction) == 0x28 &&
                                              SC_MEMBER_OFFSET(PutDownItemFrame, placedItem) == 0x40 &&
                                              SC_MEMBER_OFFSET(PutDownItemFrame, itemPosition) == 0x50))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 reserved[3];
        REF actor;
        REF item;
    } ItemTransferArguments;
    typedef char check_item_transfer[(sizeof(void *) != 4 || SC_MEMBER_OFFSET(ItemTransferArguments, item) == 0x1C) ? 1 : -1];
    enum { ItemRemoved = 1,
        LoopAnimation = 1,
        ChildFrameSize = sizeof(M12_M12_Touristwithsuitcase_PutDownSuitcase_Children),
        CleanupIndex = 5 };
    volatile ScriptAnimationSegmentFrame *pAnimation;
    volatile ItemTransferArguments *pRemoveItem;
    LocalVarEntry *pFrame;
    PutDownItemFrame *pPutDown;
    volatile PutDownItemFrame *pLivePutDown;
    const M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pPutDown = (PutDownItemFrame *)pFrame;
    pLivePutDown = (volatile PutDownItemFrame *)pFrame;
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
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &pPutDown->position, &pPutDown->direction);
        pLivePutDown->placeDistance = 30.0f;
        pLivePutDown->placeHeight = 45.0f;
        pLivePutDown->direction.y = 0.0f;
        pLivePutDown->itemDirection.x = pLivePutDown->direction.z;
        pLivePutDown->itemDirection.y = pLivePutDown->direction.y;
        pLivePutDown->itemDirection.z = -pLivePutDown->direction.x;
        pLivePutDown->itemPosition.x = pLivePutDown->position.x + pLivePutDown->direction.z * pLivePutDown->placeDistance;
        pLivePutDown->itemPosition.y = pLivePutDown->position.y + pLivePutDown->placeHeight;
        pLivePutDown->itemPosition.z = pLivePutDown->position.z + -pLivePutDown->direction.x * pLivePutDown->placeDistance;
        pLivePutDown->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->putDownClip, eMeta_PUT_DOWN);
        pAnimation = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pAnimation->clip = pScriptVariables->putDownClip;
        pAnimation->mode = LoopAnimation;
        pAnimation->from = 0.0f;
        pAnimation->to = (f32)pLivePutDown->putDownFrame;
        pAnimation->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        pRemoveItem = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        pRemoveItem->actor = pSS->m_rThis;
        pRemoveItem->item = pLivePutDown->item;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        pLivePutDown->itemFlags = (pPutDown->itemFlags & ~ItemRemoved) |
            (((volatile ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & ItemRemoved);
        pLivePutDown->placedItem = pLivePutDown->item;
        ScriptImports.Zgeom__Setposdir(pLivePutDown->placedItem, &pPutDown->itemPosition, &pPutDown->itemDirection);
        pAnimation = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pAnimation->clip = pScriptVariables->putDownClip;
        pAnimation->mode = LoopAnimation;
        pAnimation->from = (f32)pLivePutDown->putDownFrame;
        pAnimation->to = -1.0f;
        pAnimation->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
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

f32 M12_M12_Touristwithsuitcase_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Touristwithsuitcase_root_enter_fc);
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

void M12_M12_Touristwithsuitcase_StaticImports(ScriptState *pSS) {
}

void M12_M12_Touristwithsuitcase_Initialize(void) {
    M12_M12_Touristwithsuitcase_savedStatic0 = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M12_M12_Touristwithsuitcase_PickUpSuitcase_Children;

f32 M12_M12_Touristwithsuitcase_PickUpSuitcase(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 copyDirection : 1;
        u8 : 7;
        REF item;
        REF placement;
        u8 itemFlags;
        s32 pickUpFrame;
        REF heldItem;
    } PickUpItemFrame;
    typedef char check_pick_up_frame[(sizeof(void *) != 4 ||
                                         (sizeof(PickUpItemFrame) == 0x2C &&
                                             SC_MEMBER_OFFSET(PickUpItemFrame, item) == 0x18 &&
                                             SC_MEMBER_OFFSET(PickUpItemFrame, itemFlags) == 0x20 &&
                                             SC_MEMBER_OFFSET(PickUpItemFrame, heldItem) == 0x28))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 reserved[3];
        REF actor;
        REF item;
    } ItemTransferArguments;
    typedef char check_item_transfer[(sizeof(void *) != 4 || SC_MEMBER_OFFSET(ItemTransferArguments, item) == 0x1C) ? 1 : -1];
    typedef struct {
        REF suitcase;
        REF carrier;
    } XrayRequest;
    enum {
        ItemTaken = 1,
        LoopAnimation = 1,
        ChildFrameSize = sizeof(M12_M12_Touristwithsuitcase_PickUpSuitcase_Children),
        CleanupIndex = 6,
        NoPickUpFrame = -1,
        DefaultPickUpFrame = 21
    };
    volatile ScriptAnimationSegmentFrame *pAnimation;
    volatile ItemTransferArguments *pTakeItem;
    XrayRequest request;
    LocalVarEntry *pFrame;
    PickUpItemFrame *pPickUp;
    volatile PickUpItemFrame *pLivePickUp;
    const M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pPickUp = (PickUpItemFrame *)pFrame;
    pLivePickUp = (volatile PickUpItemFrame *)pFrame;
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
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        pPickUp->pickUpFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pickUpLeft100, eMeta_PICKUP);
        if (pLivePickUp->pickUpFrame == NoPickUpFrame) {
            pPickUp->pickUpFrame = DefaultPickUpFrame;
        }
        pAnimation = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pAnimation->clip = pScriptVariables->pickUpLeft100;
        pAnimation->mode = LoopAnimation;
        pAnimation->from = 0.0f;
        pAnimation->to = (f32)pLivePickUp->pickUpFrame;
        pAnimation->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        pTakeItem = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        pTakeItem->actor = pSS->m_rThis;
        pTakeItem->item = pLivePickUp->item;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        pLivePickUp->itemFlags = (pPickUp->itemFlags & ~ItemTaken) |
            (((volatile ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & ItemTaken);
        request.suitcase = pScriptVariables->suitcase;
        request.carrier = pSS->m_rThis;
        SF.SendScriptCommand(pScriptVariables->xrayReceiver, MSG_m12_doxray, &request, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pLivePickUp->heldItem = pLivePickUp->item;
        if (pLivePickUp->copyDirection) {
            ScriptImports.Zgeom__Copyobjectposdir(pLivePickUp->heldItem, pLivePickUp->placement);
        } else {
            ScriptImports.Zgeom__Copyobjectpos(pLivePickUp->heldItem, pLivePickUp->placement);
        }
        pAnimation = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pAnimation->clip = pScriptVariables->pickUpLeft100;
        pAnimation->mode = LoopAnimation;
        pAnimation->from = (f32)pLivePickUp->pickUpFrame;
        pAnimation->to = 38.0f;
        pAnimation->speed = 1.0f;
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_Children;

f32 M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct SuitcaseState3Vars {
        u8 pad_000[0x28];
        const STATECONTROLLER *returnState;
        u8 pad_02C[0x27C];
        REF suitcaseRef;
        REF checkPointRef;
    };
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct SuitcaseState3Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        f32 distToSuitcase;
        f32 distCheck;
        enum MoveResult firstMoveResult;
        enum MoveResult approachResult;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct SuitcaseState3Vars) == 0x2B0 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Touristwithsuitcase_Variables *vars = pSS->m_pScriptVariables;
    struct SuitcaseState3Frame *frame = (struct SuitcaseState3Frame *)pFrame;
    volatile struct SuitcaseState3Frame *vframe = (volatile struct SuitcaseState3Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveObjArgs *move;
        vars->idleState = &M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState;
        move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = ((uptr)vars->state3Target);
        move->followUp = NULL;
        move->faceTarget = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->firstMoveResult = ((volatile struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        frame->distToSuitcase = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->suitcase);
        if (ScriptImports.Item__Getowner(vars->suitcase) == 0U && vframe->distToSuitcase < 300.0f) {
            frame->distCheck = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, (REF)(s32)vframe->distToSuitcase);
            if (30.0f < vframe->distCheck) {
                volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
                turn->target = vars->suitcase;
                ((volatile FlagBits8 *)&turn->options)->b0 = 0;
                ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            case 3: {
                struct TurnArgs *prev = (struct TurnArgs *)pFrame->m_pNextVariables;
                ((FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&prev->result)->b0;
                ((struct LookAtArgs *)prev)->target = vars->suitcase;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                return SC_CONTINUE;
            }
            case 4: {
                volatile struct MoveObjArgs *move;
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -25.0f);
                move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
                move->target = vars->suitcase;
                move->followUp = NULL;
                move->faceTarget = 0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            }
            case 5: {
                struct MoveObjArgs *prev = (struct MoveObjArgs *)pFrame->m_pNextVariables;
                vframe->approachResult = prev->result;
                ((volatile struct LookAtArgs *)prev)->target = 0;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                return SC_CONTINUE;
            }
            }
        case 6:
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Touristwithsuitcase_PickUpSuitcaseState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Touristwithsuitcase_ReturnToTourState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 7:
        goto do_restart;
    case 8:
    default:
do_restart:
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

f32 M12_M12_Touristwithsuitcase_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_IdleState;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Touristwithsuitcase_ReturnToTourState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_ReturnToTourState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_ReturnToTourState_run_Children;

f32 M12_M12_Touristwithsuitcase_ReturnToTourState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_ReturnToTourState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristwithsuitcase_ReturnToTourState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_ReturnToTourState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_ReturnToTourState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state4NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M12_M12_Touristwithsuitcase_FollowTourState;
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

f32 M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_Children;

f32 M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_Frame *frame;
    Alllevels_Human_PickUpItemWithLeftHand_Frame *next;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    LocalVarEntry *next3;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -25.0f);
        next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next2->target = SC_ARGUMENT_WORD(pScriptVariables->xrayWaitPoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Item__Getowner((pScriptVariables->suitcase)) == 0 && ScriptImports.Scene__Getdistancebetweenobjects((pScriptVariables->xrayWaitPoint), (pScriptVariables->suitcase)) < 150.0f) {
            next3 = pFrame->m_pNextVariables;
            *(volatile uptr *)&((Alllevels_Human_TurnToFaceObject_Frame *)next3)->target = (uptr)pScriptVariables->suitcase;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next3)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next3)->quickTurnByte & 0xFE;
            *(volatile f32 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
notify_checkpoint:
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand((pScriptVariables->checkpoint), MSG_m12_imin, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        *(uptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = (uptr)&M12_M12_Touristwithsuitcase_ReturnToTourState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables;
        *(u8 *)&frame->frameFlags = (*(volatile u8 *)&frame->frameFlags & 0xFE) | ((u8) * (u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)next)->frameFlags & 1);
        next->item = pScriptVariables->suitcase;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        frame->frameFlags = (frame->frameFlags & ~2) | ((*(volatile u8 *)&((Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) << 1);
        ScriptImports.Item__Setowner((pScriptVariables->suitcase), pSS->m_rThis);
        goto notify_checkpoint;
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_Children;

f32 M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_GoToGuardQuarterState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_GoToGuardQuarterState;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->target = (s32)pScriptVariables->suitcase2;
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(pScriptVariables->guardQuarterNotifyTarget, MSG_m12_inbasement, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_UseSuitcaseState;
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

f32 M12_M12_Touristwithsuitcase_EnterCheckpointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_EnterCheckpointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M12_M12_Touristwithsuitcase_PickUpSuitcase_Frame M12_M12_Touristwithsuitcase_PickUpSuitcase;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_EnterCheckpointState_run_Children;

f32 M12_M12_Touristwithsuitcase_EnterCheckpointState_run(ScriptState *pSS) {
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        ApproachResult walkResult;
    } PickUpFrame;
    enum { ChildFrameSize = sizeof(M12_M12_Touristwithsuitcase_EnterCheckpointState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *next;
    volatile PickUpFrame *frame;
    M12_M12_Touristwithsuitcase_Variables *variables;
    REF arrival;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile PickUpFrame *)pFrame;
    variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(variables->suitcase) == pSS->m_rThis) {
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -25.0f);
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = variables->pickUpWaypoint;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        arrival = pSS->m_rThis;
        SF.SendScriptCommand(variables->checkpoint, MSG_m12_imin, &arrival, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_ReturnToTourState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((ApproachResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        {
            volatile M12_M12_Touristwithsuitcase_PickUpSuitcase_Frame *args = (volatile M12_M12_Touristwithsuitcase_PickUpSuitcase_Frame *)pFrame->m_pNextVariables;
            args->item = variables->suitcase;
            args->placement = variables->suitcasePlacement;
            args->copyDirection = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Touristwithsuitcase_PickUpSuitcase_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Item__Setowner(variables->suitcase, 0);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_WaitForXrayState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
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

f32 M12_M12_Touristwithsuitcase_CheckSuitcaseState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->suitcaseChecked = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_Children;

f32 M12_M12_Touristwithsuitcase_CheckSuitcaseState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct SuitcaseState8Vars {
        u8 pad_000[0x28];
        const STATECONTROLLER *returnState;
        u8 pad_02C[0x27C];
        REF suitcaseRef;
        u8 pad_2AC[8];
        REF useablePointRef;
    };
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct SuitcaseState8Frame {
        LocalVarEntry header;
        u8 flags;
        s8 useLoops;
        u8 pad_16[2];
        REF useableSS;
        enum MoveResult moveResult;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct LockArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF userSS;
    };
    struct UseArgs {
        LocalVarEntry header;
        REF userSS;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct SuitcaseState8Vars) == 0x2B8 ? 1 : -1];

    const FUNCTIONCONTROLLER *fc;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Touristwithsuitcase_Variables *vars = pSS->m_pScriptVariables;
    struct SuitcaseState8Frame *frame = (struct SuitcaseState8Frame *)pFrame;
    volatile struct SuitcaseState8Frame *vframe = (volatile struct SuitcaseState8Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_CheckSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        vars->idleState = &M12_M12_Touristwithsuitcase_CheckSuitcaseState;
        move->target = vars->useablePointRef;
        move->followUp = NULL;
        move->faceTarget = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframe->moveResult = ((volatile struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        vframe->useableSS = SF.FindScriptStateByRef(vars->useablePointRef, "alllevels.useable.useable_object");
        fc = SF.GetAlienVirtualTableEntry(vframe->useableSS, AlienUseableTryReserveOffset);
        if (vframe->useableSS != 0) {
            u16 need = fc->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < need) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
            }
        }
        ((struct LockArgs *)pFrame->m_pNextVariables)->userSS = SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.basefunc");
        return __ob_rt_alien_call(pSS, vframe->useableSS, pFrame, 3, fc);
    case 3:
        ((volatile FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&((struct LockArgs *)pFrame->m_pNextVariables)->result)->b0;
        vframe->useLoops = 0;
    case 4:
    case 7:
use_loop:
        if (ScriptImports.Item__Iscontainerisempty(vars->suitcase) != 0 && vframe->useLoops < 3) {
            fc = SF.GetAlienVirtualTableEntry(vframe->useableSS, AlienUseableUseObjectOffset);
            if (vframe->useableSS != 0) {
                u16 need = fc->m_lInputSize;
                if ((u16)pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            ((struct UseArgs *)pFrame->m_pNextVariables)->userSS = SF.GetRootScriptStateRef();
            return __ob_rt_alien_call(pSS, vframe->useableSS, pFrame, 5, fc);
        case 5:
        case 6:
            vframe->useLoops++;
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
            goto use_loop;
        }
    case 8:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState;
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

f32 M12_M12_Touristwithsuitcase_UseSuitcaseState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 useResults;
        REF useable;
    } UseSuitcaseFrame;
    typedef struct {
        LocalVarEntry header;
        u8 accepted : 1;
        u8 : 7;
        REF user;
    } UseArguments;
    typedef struct {
        LocalVarEntry header;
        REF user;
    } ReleaseArguments;
    typedef char check_use_frame[(sizeof(void *) != 4 ||
                                     (SC_MEMBER_OFFSET(UseSuitcaseFrame, useable) == 0x18 &&
                                         SC_MEMBER_OFFSET(UseArguments, user) == 0x18 &&
                                         SC_MEMBER_OFFSET(ReleaseArguments, user) == 0x14))
            ? 1
            : -1];
    enum { UseOffset = 0x0,
        ReleaseOffset = 0x18,
        UseAccepted = 1 };
    const FUNCTIONCONTROLLER *controller;
    LocalVarEntry *pFrame;
    UseSuitcaseFrame *frame;
    volatile UseSuitcaseFrame *vframe;
    M12_M12_Touristwithsuitcase_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (UseSuitcaseFrame *)pFrame;
    vframe = (volatile UseSuitcaseFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lNextVariablesSize = 0;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->idleState = &M12_M12_Touristwithsuitcase_UseSuitcaseState;
        frame->useable = SF.FindScriptStateByRef(variables->suitcase2, "alllevels.useable.useable_object");
        controller = SF.GetAlienVirtualTableEntry(vframe->useable, UseOffset);
        if (vframe->useable != 0) {
            u16 inputSize = controller->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
            }
        }
        ((UseArguments *)pFrame->m_pNextVariables)->user = SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.basefunc");
        return __ob_rt_alien_call(pSS, vframe->useable, pFrame, 2, controller);
    case 2:
        vframe->useResults =
            (frame->useResults & ~UseAccepted) |
            ((const volatile UseArguments *)pFrame->m_pNextVariables)->accepted;
        controller = SF.GetAlienVirtualTableEntry(vframe->useable, ReleaseOffset);
        if (vframe->useable != 0) {
            u16 inputSize = controller->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
            }
        }
        ((ReleaseArguments *)pFrame->m_pNextVariables)->user = SF.GetRootScriptStateRef();
        return __ob_rt_alien_call(pSS, vframe->useable, pFrame, 3, controller);
    case 3:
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

void M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_on_m12_gotoguardquarter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Touristwithsuitcase_GoToGuardQuarterState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Touristwithsuitcase_WaitForNextTourPointState_on_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_nexttourpoint_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    *(sptr *)&pScriptVariables->state12NextState = (sptr)payload->target3;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Touristwithsuitcase_WalkToTourPointState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

f32 M12_M12_Touristwithsuitcase_WaitForNextTourPointState_run(ScriptState *pSS) {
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
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M12_M12_Touristwithsuitcase_WaitForNextTourPointState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_nexttourpoint:
        M12_M12_Touristwithsuitcase_WaitForNextTourPointState_on_nexttourpoint(pSS, msg, pData);
        return;
    }
    M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M12_M12_Touristwithsuitcase_WalkToTourPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_WalkToTourPointState;
        ((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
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
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Children;

f32 M12_M12_Touristwithsuitcase_WalkToTourPointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Frame *frame;
    volatile M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Frame *vframe;
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    f32 roll;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Frame *)pFrame;
    vframe = (volatile M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_WalkToTourPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        roll = ScriptImports.Engine__Random();
        return roll;
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state12NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        next2 = pFrame->m_pNextVariables;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_TurnToFaceObject_TargetWord *)next2)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))pScriptVariables->state12Target;
        ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte = ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte & 0xFE;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 4:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | (next->frameFlags & 1);
        ((M12_LookAtTarget_Frame *)next)->refObject = ((uptr)pScriptVariables->state12Target);
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_WaitForNextTourPointState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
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

void M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_gotoguardquarter:
        M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_on_m12_gotoguardquarter(pSS, msg, pData);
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

f32 M12_M12_Touristwithsuitcase_PickUpSuitcaseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_PickUpSuitcaseState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run_Children;

f32 M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run(ScriptState *pSS) {
    typedef enum { WalkFailed,
        WalkArrived } WalkResult;
    typedef struct {
        LocalVarEntry header;
        u8 pickedUp : 1;
        u8 : 7;
        u8 pad15[3];
        WalkResult walkResult;
    } FetchSuitcaseFrame;
    typedef char check_fetch_suitcase_frame[(sizeof(void *) != 4 || sizeof(FetchSuitcaseFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        WalkResult result;
        u8 playFollowUp : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } InteractionArguments;
    typedef char check_interaction_arguments[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 pickedUp : 1;
        u8 : 7;
        uptr item;
    } PickUpArguments;
    typedef char check_pick_up_arguments[(sizeof(void *) != 4 || sizeof(PickUpArguments) == 0x1C) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M12_M12_Touristwithsuitcase_PickUpSuitcaseState_run_Children) };
    const f32 giveUpDistance = 500.0f;
    LocalVarEntry *pFrame;
    FetchSuitcaseFrame *frame;
    volatile FetchSuitcaseFrame *vframe;
    const M12_M12_Touristwithsuitcase_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (FetchSuitcaseFrame *)pFrame;
    vframe = (volatile FetchSuitcaseFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (giveUpDistance < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, variables->suitcase)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -25.0f);
        {
            volatile InteractionArguments *args = (volatile InteractionArguments *)pFrame->m_pNextVariables;
            args->target = variables->suitcase;
            args->followUp = NULL;
            args->playFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        frame->walkResult = ((const InteractionArguments *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Item__Getowner(variables->suitcase) == pSS->m_rThis ||
            ScriptImports.Item__Getowner(variables->suitcase) == 0) {
            ((volatile PickUpArguments *)pFrame->m_pNextVariables)->item = variables->suitcase;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        case 4:
            vframe->pickedUp = ((const PickUpArguments *)pFrame->m_pNextVariables)->pickedUp;
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_AskToEnterCheckpointState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 5:;
        } else {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_ReturnToTourState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 6:;
        }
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

f32 M12_M12_Touristwithsuitcase_PutDownSuitcaseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_PutDownSuitcaseState;
        if (ScriptImports.Item__Getowner(pScriptVariables->suitcase) != pSS->m_rThis) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState;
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M12_M12_Touristwithsuitcase_PutDownSuitcase_Frame M12_M12_Touristwithsuitcase_PutDownSuitcase;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_Children;

f32 M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_Frame *frame;
    LocalVarEntry *child;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_PutDownSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -25.0f);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)pScriptVariables->state3Target;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M12_M12_Touristwithsuitcase_PutDownSuitcase_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->suitcase;
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Touristwithsuitcase_PutDownSuitcase_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_CheckSuitcaseState;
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

void M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_on_m12_iwanttoenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Touristwithsuitcase_EnterCheckpointState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_iwanttoenter:
        M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_on_m12_iwanttoenter(pSS, msg, pData);
        return;
    }
    M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristwithsuitcase_AskToEnterCheckpointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_AskToEnterCheckpointState;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->target = pScriptVariables->target3;
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 7:
check_timeout:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1.0f;
    case 6:
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->checkpoint, MSG_m12_iwanttoenter, &messageData, self);
        if (!__ob_rt_check_timeout(pSS, 7)) {
            goto check_timeout;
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

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_IdleState_run_Children;

f32 M12_M12_Touristwithsuitcase_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Touristwithsuitcase_IdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristwithsuitcase_IdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/TouristWithCaseMustSmoke/M12_TWCMP_01Tourist");
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_PutDownSuitcaseState;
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

f32 M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_run_Children;

f32 M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M12_M12_Touristwithsuitcase_WaitForSuitcaseCheckState_run_Children) };
    LocalVarEntry *pFrame;
    const M12_M12_Touristwithsuitcase_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        if (variables->suitcaseChecked) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_AskToEnterCheckpointState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
        } else {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_CheckSuitcaseState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:;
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

f32 M12_M12_Touristwithsuitcase_WaitForXrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Touristwithsuitcase_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M12_M12_Touristwithsuitcase_WaitForXrayState;
        if (pScriptVariables->touristFlags & 4) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState;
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

void M12_M12_Touristwithsuitcase_WaitForXrayState_on_m12_xrayok(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Touristwithsuitcase_WaitForXrayState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_xrayok:
        M12_M12_Touristwithsuitcase_WaitForXrayState_on_m12_xrayok(pSS, msg, pData);
        return;
    }
    M12_M12_Touristwithsuitcase_FollowSuitcaseOwnerState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristwithsuitcase_WaitForXrayState_run_Children;

f32 M12_M12_Touristwithsuitcase_WaitForXrayState_run(ScriptState *pSS) {
    enum { XrayOk = 1 << 2 };
    enum { ChildFrameSize = sizeof(M12_M12_Touristwithsuitcase_WaitForXrayState_run_Children) };
    const f32 xrayWaitSeconds = 10.0f;
    LocalVarEntry *pFrame;
    M12_M12_Touristwithsuitcase_WaitForXrayState_run_Frame *frame;
    const M12_M12_Touristwithsuitcase_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristwithsuitcase_WaitForXrayState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -25.0f);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = variables->xrayWaitPoint;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        frame->waitStart = ScriptImports.Engine__Gettime();
    case 3:
    case 4:
    case 6:
        if (!(variables->touristFlags & XrayOk) &&
            !(xrayWaitSeconds <= ScriptImports.Engine__Gettime() - frame->waitStart)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristwithsuitcase_CollectSuitcaseFromXrayState;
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

void M12_M12_Touristwithsuitcase_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Touristwithsuitcase_UnpackStaticResources(ScriptState *pSS) {
}
