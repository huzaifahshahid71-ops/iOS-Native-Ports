#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M03_M03_ACTORMAUSER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 mauserFlags; \
        struct { \
            u8 lookingForLastActor : 1; \
            u8 comeToStageFlag : 1; \
            u8 : 6; \
            s8 dialogState; \
            s8 moveEnabled; \
            u8 : 8; \
        }; \
    }; \
    s32 currentSpot; \
    REF importedRef298; \
    s32 leftHandItem; \
    REF importedRef2A0; \
    REF importedRef2A4; \
    REF importedRef2A8; \
    REF importedRef2AC; \
    REF firstPistol; \
    REF gunTableSpot; \
    REF secondPistol; \
    s32 firstSpot; \
    s32 secondSpot; \
    s32 thirdSpot; \
    s32 moveTarget; \
    REF stageController; \
    REF stagePosition; \
    s32 importedInt2D4; \
    anim ambientExecutorAnim; \
    anim inspectAnim; \
    anim shootExecutorAnim; \
    u8 unknown2DE[2];

typedef struct {
    M03_M03_ACTORMAUSER_VARIABLES
} M03_M03_Actormauser_Variables;
typedef char check_m03_m03_actormauser_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_Variables) == 0x2e0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 resultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 flag14_8 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
        struct {
            u8 aimResultByte;
            u8 skipAimCheckByte;
            u8 resultFlagsPad2;
            u8 resultFlagsPad3;
        };
    };
    f32 maxRange;
    REF target;
    union {
        u8 checkFlags;
        struct {
            u8 flag20_0 : 1;
            u8 : 7;
        };
    };
    u8 flags20Pad;
    u8 unknown22;
    u8 unknown23;
} M03_M03_Actormauser_AimAtTargetIgnoringSounds_Frame;
typedef char check_m03_m03_actormauser_aimattargetignoringsounds_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_AimAtTargetIgnoringSounds_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 ownsGun;
    u8 unknown15[3];
} M03_M03_Actormauser_CheckOwnsPistol_Frame;
typedef char check_m03_m03_actormauser_checkownspistol_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_CheckOwnsPistol_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWalkResult;
    s32 secondWalkResult;
    s32 thirdWalkResult;
    s32 fourthWalkResult;
    s32 fifthWalkResult;
} M03_M03_Actormauser_MoveToTargetIfEnabled_Frame;
typedef char check_m03_m03_actormauser_movetotargetifenabled_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_MoveToTargetIfEnabled_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstLineResult;
    s32 secondLineResult;
    f32 roll;
} M03_M03_Actormauser_PlayGladNotRealGunSpeech_Frame;
typedef char check_m03_m03_actormauser_playgladnotrealgunspeech_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_PlayGladNotRealGunSpeech_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF mark;
    union {
        u8 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
        };
    };
    u8 flags18Pad[3];
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    v3 markPosition;
    u32 markCopy;
} M03_M03_Actormauser_TurnTowardsObject_Frame;
typedef char check_m03_m03_actormauser_turntowardsobject_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_TurnTowardsObject_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Actormauser_WaitForDialogState_run_Frame;
typedef char check_m03_m03_actormauser_waitfordialogstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_WaitForDialogState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 line8Result;
    s32 line9Result;
    s32 line2Result;
    s32 line4Result;
    s32 line6Result;
    s32 line7Result;
} M03_M03_Actormauser_FreakoutState_run_Frame;
typedef char check_m03_m03_actormauser_freakoutstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_FreakoutState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Actormauser_ActBoysState_run_Frame;
typedef char check_m03_m03_actormauser_actboysstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_ActBoysState_run_Frame) == 0x18) ? 1 : -1];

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
} M03_M03_Actormauser_ShootSingerState_run_Frame;
typedef char check_m03_m03_actormauser_shootsingerstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_ShootSingerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopCount;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Actormauser_WaitBackstageState_run_Frame;
typedef char check_m03_m03_actormauser_waitbackstagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_WaitBackstageState_run_Frame) == 0x18) ? 1 : -1];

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
            u8 : 2;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 firstPistolDist;
    f32 secondPistolDist;
    f32 choiceRoll;
    u8 unknown24[12];
} M03_M03_Actormauser_InspectPistolsState_run_Frame;
typedef char check_m03_m03_actormauser_inspectpistolsstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_InspectPistolsState_run_Frame) == 0x30) ? 1 : -1];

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
            u8 : 2;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 firstPistolDist;
    f32 secondPistolDist;
    f32 choiceRoll;
    u8 unknown24[16];
} M03_M03_Actormauser_PracticeShotState_run_Frame;
typedef char check_m03_m03_actormauser_practiceshotstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_PracticeShotState_run_Frame) == 0x34) ? 1 : -1];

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
    s32 moveFirstResult;
    s32 moveSecondResult;
} M03_M03_Actormauser_PutBackPistolState_run_Frame;
typedef char check_m03_m03_actormauser_putbackpistolstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_PutBackPistolState_run_Frame) == 0x20) ? 1 : -1];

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
} M03_M03_Actormauser_RehearseState_run_Frame;
typedef char check_m03_m03_actormauser_rehearsestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_RehearseState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstLineResult;
    s32 secondLineResult;
    s32 thirdLineResult;
    f32 roll;
} M03_M03_Actormauser_ScaredSpeechState_run_Frame;
typedef char check_m03_m03_actormauser_scaredspeechstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_ScaredSpeechState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 farApproachResult;
    s32 nearApproachResult;
} M03_M03_Actormauser_ComeToStageState_run_Frame;
typedef char check_m03_m03_actormauser_cometostagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_ComeToStageState_run_Frame) == 0x1c) ? 1 : -1];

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
    u8 unknown18[12];
} M03_M03_Actormauser_LeaveStageState_run_Frame;
typedef char check_m03_m03_actormauser_leavestagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Actormauser_LeaveStageState_run_Frame) == 0x24) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M03_ClearPriorityOverride_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;

const FUNCTIONCONTROLLER M03_M03_Actormauser_AimAtTargetIgnoringSounds_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_InspectPistolsState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_InspectPistolsState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_CheckOwnsPistol_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_PracticeShotState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_PracticeShotState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_TurnTowardsObject_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_StartFollowPathState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_PutBackPistolState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_PutBackPistolState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_StartFollowPathState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_StartFollowPathState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_PlayGladNotRealGunSpeech_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_root_run_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_RehearseState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_RehearseState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_LeaveStagePerceptionState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_LeaveStagePerceptionState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_ScaredSpeechState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_ScaredSpeechState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_ComeToStageState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_ComeToStageState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_LeaveStageState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_LeaveStageState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_LeaveStageState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_WaitForDialogState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_WaitForDialogState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_FreakoutState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_FreakoutState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_FreakoutState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_ActBoysState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_ActBoysState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_IdleState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_IdleState;
const STATECONTROLLER M03_M03_Actormauser_LeaveStagePerceptionState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_ShootSingerState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_ShootSingerState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Actormauser_ShootSingerState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_ShootSingerState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_WaitBackstageState_run_fc;
const STATECONTROLLER M03_M03_Actormauser_WaitBackstageState;
const FUNCTIONCONTROLLER M03_M03_Actormauser_MoveToTargetIfEnabled_fc;
const STATECONTROLLER M03_M03_Actormauser_root;
f32 M03_M03_Actormauser_AimAtTargetIgnoringSounds(ScriptState *pSS);
f32 M03_M03_Actormauser_root_enter(ScriptState *pSS);
f32 M03_M03_Actormauser_InspectPistolsState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_CheckOwnsPistol(ScriptState *pSS);
void M03_M03_Actormauser_Imports(ScriptState *pSS);
f32 M03_M03_Actormauser_PracticeShotState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_TurnTowardsObject(ScriptState *pSS);
f32 M03_M03_Actormauser_StartFollowPathState_enter(ScriptState *pSS);
f32 M03_M03_Actormauser_PutBackPistolState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_StartFollowPathState_run(ScriptState *pSS);
void M03_M03_Actormauser_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Actormauser_PlayGladNotRealGunSpeech(ScriptState *pSS);
void M03_M03_Actormauser_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Actormauser_root_run(ScriptState *pSS);
f32 M03_M03_Actormauser_RehearseState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_LeaveStagePerceptionState_enter(ScriptState *pSS);
f32 M03_M03_Actormauser_LeaveStagePerceptionState_destroy(ScriptState *pSS);
f32 M03_M03_Actormauser_ScaredSpeechState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_ComeToStageState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_LeaveStageState_enter(ScriptState *pSS);
f32 M03_M03_Actormauser_LeaveStageState_run(ScriptState *pSS);
void M03_M03_Actormauser_RehearseState_on_evm03_actorshootingnow(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_RehearseState_on_evm03_dialogchoreactor(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_RehearseState_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_RehearseState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_WaitForDialogState_on_evm03_dialogchoreactor(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_WaitForDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Actormauser_WaitForDialogState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_FreakoutState_enter(ScriptState *pSS);
f32 M03_M03_Actormauser_FreakoutState_run(ScriptState *pSS);
void M03_M03_Actormauser_RehearseState_messages(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_ActBoysState_on_evm03_actboys(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_ActBoysState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Actormauser_ActBoysState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_IdleState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_ShootSingerState_enter(ScriptState *pSS);
f32 M03_M03_Actormauser_ShootSingerState_destroy(ScriptState *pSS);
f32 M03_M03_Actormauser_ShootSingerState_run(ScriptState *pSS);
void M03_M03_Actormauser_WaitBackstageState_on_evm03_lookforlastactor(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Actormauser_WaitBackstageState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Actormauser_WaitBackstageState_run(ScriptState *pSS);
f32 M03_M03_Actormauser_MoveToTargetIfEnabled(ScriptState *pSS);
void M03_M03_Actormauser_StaticImports(ScriptState *pSS);
void M03_M03_Actormauser_Initialize(void);
void M03_M03_Actormauser_UnpackResources(ScriptState *pSS);
void M03_M03_Actormauser_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Actormauser_functions[] = {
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
    &M03_M03_Actormauser_MoveToTargetIfEnabled_fc,
};
enum {
    VSlot_CopyActorToReference = 50
};
static const STATECONTROLLER *const M03_M03_Actormauser_virtual_states[] = {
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
    &M03_M03_Actormauser_InspectPistolsState,
};
const FUNCTIONCONTROLLER M03_M03_Actormauser_AimAtTargetIgnoringSounds_fc = { M03_M03_Actormauser_AimAtTargetIgnoringSounds, sizeof(M03_M03_Actormauser_AimAtTargetIgnoringSounds_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_AimAtTargetIgnoringSounds_Frame, unknown23), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_root_enter_fc = { M03_M03_Actormauser_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_InspectPistolsState_run_fc = { M03_M03_Actormauser_InspectPistolsState_run, sizeof(M03_M03_Actormauser_InspectPistolsState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_InspectPistolsState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_CheckOwnsPistol_fc = { M03_M03_Actormauser_CheckOwnsPistol, sizeof(M03_M03_Actormauser_CheckOwnsPistol_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_PracticeShotState_run_fc = { M03_M03_Actormauser_PracticeShotState_run, sizeof(M03_M03_Actormauser_PracticeShotState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_PracticeShotState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_TurnTowardsObject_fc = { M03_M03_Actormauser_TurnTowardsObject, sizeof(M03_M03_Actormauser_TurnTowardsObject_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_TurnTowardsObject_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_StartFollowPathState_enter_fc = { M03_M03_Actormauser_StartFollowPathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_PutBackPistolState_run_fc = { M03_M03_Actormauser_PutBackPistolState_run, sizeof(M03_M03_Actormauser_PutBackPistolState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_PutBackPistolState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_StartFollowPathState_run_fc = { M03_M03_Actormauser_StartFollowPathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_PlayGladNotRealGunSpeech_fc = { M03_M03_Actormauser_PlayGladNotRealGunSpeech, sizeof(M03_M03_Actormauser_PlayGladNotRealGunSpeech_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_PlayGladNotRealGunSpeech_Frame, firstLineResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_root_run_fc = { M03_M03_Actormauser_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_RehearseState_run_fc = { M03_M03_Actormauser_RehearseState_run, sizeof(M03_M03_Actormauser_RehearseState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_RehearseState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_LeaveStagePerceptionState_enter_fc = { M03_M03_Actormauser_LeaveStagePerceptionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_LeaveStagePerceptionState_destroy_fc = { M03_M03_Actormauser_LeaveStagePerceptionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_ScaredSpeechState_run_fc = { M03_M03_Actormauser_ScaredSpeechState_run, sizeof(M03_M03_Actormauser_ScaredSpeechState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_ScaredSpeechState_run_Frame, firstLineResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_ComeToStageState_run_fc = { M03_M03_Actormauser_ComeToStageState_run, sizeof(M03_M03_Actormauser_ComeToStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_ComeToStageState_run_Frame, farApproachResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_LeaveStageState_enter_fc = { M03_M03_Actormauser_LeaveStageState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_LeaveStageState_run_fc = { M03_M03_Actormauser_LeaveStageState_run, sizeof(M03_M03_Actormauser_LeaveStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_LeaveStageState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_WaitForDialogState_run_fc = { M03_M03_Actormauser_WaitForDialogState_run, sizeof(M03_M03_Actormauser_WaitForDialogState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_WaitForDialogState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_FreakoutState_enter_fc = { M03_M03_Actormauser_FreakoutState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_FreakoutState_run_fc = { M03_M03_Actormauser_FreakoutState_run, sizeof(M03_M03_Actormauser_FreakoutState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_FreakoutState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_ActBoysState_run_fc = { M03_M03_Actormauser_ActBoysState_run, sizeof(M03_M03_Actormauser_ActBoysState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_ActBoysState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_IdleState_run_fc = { M03_M03_Actormauser_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_ShootSingerState_enter_fc = { M03_M03_Actormauser_ShootSingerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_ShootSingerState_destroy_fc = { M03_M03_Actormauser_ShootSingerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_ShootSingerState_run_fc = { M03_M03_Actormauser_ShootSingerState_run, sizeof(M03_M03_Actormauser_ShootSingerState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_ShootSingerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_WaitBackstageState_run_fc = { M03_M03_Actormauser_WaitBackstageState_run, sizeof(M03_M03_Actormauser_WaitBackstageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_WaitBackstageState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Actormauser_MoveToTargetIfEnabled_fc = { M03_M03_Actormauser_MoveToTargetIfEnabled, sizeof(M03_M03_Actormauser_MoveToTargetIfEnabled_Frame), SC_LOCALS_SIZE(M03_M03_Actormauser_MoveToTargetIfEnabled_Frame, firstWalkResult), 0 };
const STATECONTROLLER M03_M03_Actormauser_root = { &M03_M03_Actormauser_root_run_fc, &M03_M03_Actormauser_root_enter_fc, 0, 0, M03_M03_Actormauser_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Actormauser_InspectPistolsState = { &M03_M03_Actormauser_InspectPistolsState_run_fc, 0, 0, 0, M03_M03_Actormauser_functions, 2, 5, &M03_M03_Actormauser_root, 0 };
const STATECONTROLLER M03_M03_Actormauser_PracticeShotState = { &M03_M03_Actormauser_PracticeShotState_run_fc, 0, 0, 0, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_StartFollowPathState, 0 };
const STATECONTROLLER M03_M03_Actormauser_PutBackPistolState = { &M03_M03_Actormauser_PutBackPistolState_run_fc, 0, 0, 0, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_StartFollowPathState, 0 };
const STATECONTROLLER M03_M03_Actormauser_StartFollowPathState = { &M03_M03_Actormauser_StartFollowPathState_run_fc, &M03_M03_Actormauser_StartFollowPathState_enter_fc, 0, 0, M03_M03_Actormauser_functions, 2, 5, &M03_M03_Actormauser_root, 0 };
const STATECONTROLLER M03_M03_Actormauser_RehearseState = { &M03_M03_Actormauser_RehearseState_run_fc, 0, 0, M03_M03_Actormauser_RehearseState_messages, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Actormauser_ScaredSpeechState = { &M03_M03_Actormauser_ScaredSpeechState_run_fc, 0, 0, M03_M03_Actormauser_RehearseState_messages, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Actormauser_ComeToStageState = { &M03_M03_Actormauser_ComeToStageState_run_fc, 0, 0, M03_M03_Actormauser_RehearseState_messages, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Actormauser_LeaveStageState = { &M03_M03_Actormauser_LeaveStageState_run_fc, &M03_M03_Actormauser_LeaveStageState_enter_fc, 0, M03_M03_Actormauser_RehearseState_messages, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Actormauser_WaitForDialogState = { &M03_M03_Actormauser_WaitForDialogState_run_fc, 0, 0, M03_M03_Actormauser_WaitForDialogState_messages, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Actormauser_FreakoutState = { &M03_M03_Actormauser_FreakoutState_run_fc, &M03_M03_Actormauser_FreakoutState_enter_fc, 0, M03_M03_Actormauser_WaitForDialogState_messages, M03_M03_Actormauser_functions, 4, 5, &M03_M03_Actormauser_WaitForDialogState, 0 };
const STATECONTROLLER M03_M03_Actormauser_ActBoysState = { &M03_M03_Actormauser_ActBoysState_run_fc, 0, 0, M03_M03_Actormauser_ActBoysState_messages, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Actormauser_IdleState = { &M03_M03_Actormauser_IdleState_run_fc, 0, 0, M03_M03_Actormauser_RehearseState_messages, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Actormauser_LeaveStagePerceptionState = { &SuspendState_run_fc, &M03_M03_Actormauser_LeaveStagePerceptionState_enter_fc, &M03_M03_Actormauser_LeaveStagePerceptionState_destroy_fc, M03_M03_Actormauser_RehearseState_messages, M03_M03_Actormauser_functions, 2, 5, &M03_M03_Actormauser_root, 0 };
const STATECONTROLLER M03_M03_Actormauser_ShootSingerState = { &M03_M03_Actormauser_ShootSingerState_run_fc, &M03_M03_Actormauser_ShootSingerState_enter_fc, &M03_M03_Actormauser_ShootSingerState_destroy_fc, M03_M03_Actormauser_RehearseState_messages, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Actormauser_WaitBackstageState = { &M03_M03_Actormauser_WaitBackstageState_run_fc, 0, 0, M03_M03_Actormauser_WaitBackstageState_messages, M03_M03_Actormauser_functions, 3, 5, &M03_M03_Actormauser_LeaveStagePerceptionState, 0 };
static const SCRIPTIMPORT M03_M03_Actormauser_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Actormauser_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Actormauser = {
    "M03_M03_Actormauser",
    sizeof(M03_M03_Actormauser_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Actormauser_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Actormauser_virtual_states,
    M03_M03_Actormauser_ProcessMessage,
    M03_M03_Actormauser_Initialize,
    M03_M03_Actormauser_statics,
    M03_M03_Actormauser_Imports,
    M03_M03_Actormauser_StaticImports,
    M03_M03_Actormauser_UnpackResources,
    M03_M03_Actormauser_UnpackStaticResources,
    M03_M03_Actormauser_properties
};

f32 M03_M03_Actormauser_AimAtTargetIgnoringSounds(ScriptState *pSS) {
    Alllevels_Human_AimAtTargetOrPosition_Frame *next;
    volatile Alllevels_Human_AimAtTargetOrPosition_Frame *next2;
    LocalVarEntry *pFrame;
    M03_M03_Actormauser_AimAtTargetIgnoringSounds_Frame *frame;
    const volatile M03_M03_Actormauser_AimAtTargetIgnoringSounds_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Actormauser_AimAtTargetIgnoringSounds_Frame *)pFrame;
    vframe = (const volatile M03_M03_Actormauser_AimAtTargetIgnoringSounds_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Human_AimAtTargetOrPosition_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_AimAtTargetOrPosition_Frame);
        pFrame->m_lExitFunctionIndex = 3;
    case 1:
        pScriptVariables->wantSoundEvents = 0;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        next = (Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables;
        *(volatile sptr *)&next->target = (sptr)vframe->target;
        next->aimTolerance = vframe->maxRange;
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)next)->skipAimCheck = vframe->skipAimCheckByte;
        next2 = (volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables;
        next2->turnToTarget = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    case 2:
        frame->checkFlags = (frame->checkFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        *(s8 *)&frame->resultFlags = *(volatile u8 *)&frame->checkFlags & 1;
        break;
    case 3:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pScriptVariables->wantSoundEvents = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Actormauser_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M03_M03_Actormauser_Variables *pScriptVariables;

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
        pScriptVariables->ambientExecutorAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Ambient_Executor");
        pScriptVariables->shootExecutorAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Shoot_Executor");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        pScriptVariables->moveEnabled = 1;
        pScriptVariables->comeToStageFlag = 0;
        pScriptVariables->inspectAnim = anim;
        pScriptVariables->dialogState = 0;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 0;
        pScriptVariables->currentSpot = 0;
        pScriptVariables->lookingForLastActor = 0;
        pScriptVariables->idleState = &M03_M03_Actormauser_StartFollowPathState;
        ScriptImports.Item__Setvisibletonpcs(pScriptVariables->firstPistol, 0);
        ScriptImports.Item__Setvisibletonpcs(pScriptVariables->secondPistol, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame Alllevels_Human_WalkToAndPickUpItemWithRightHand;
    M03_M03_Actormauser_PlayGladNotRealGunSpeech_Frame M03_M03_Actormauser_PlayGladNotRealGunSpeech;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_InspectPistolsState_run_Children;

f32 M03_M03_Actormauser_InspectPistolsState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { MoveResult_None = 0 } MoveResult;
    struct ActorMauserVars {
        u8 pad_000[0x2B0];
        REF firstPistol;
        REF gunTableSpot;
        REF secondPistol;
        u8 pad_2BC[0x1E];
        anim inspectAnim;
    };
    struct InspectPistolsFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile f32 firstPistolDist;
        volatile f32 secondPistolDist;
        volatile f32 choiceRoll;
        MoveResult moveTableResult;
        volatile MoveResult moveSecondResult;
        volatile MoveResult moveFirstResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        MoveResult result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayGestureArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15;
        anim clip;
    };
    struct TurnToArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        uptr target;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF item;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckActorMauserVars[sizeof(void *) != 4 || sizeof(struct ActorMauserVars) == 0x2DC ? 1 : -1];
    typedef char CheckInspectPistolsFrame[sizeof(void *) != 4 || sizeof(struct InspectPistolsFrame) == 0x30 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Actormauser_InspectPistolsState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Actormauser_Variables *vars = pSS->m_pScriptVariables;
    struct InspectPistolsFrame *frame = (struct InspectPistolsFrame *)pFrame;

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
        args->target = vars->gunTableSpot;
        args->callback = NULL;
        args->moveFlags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveTableResult = ((const struct MoveToArgs *)pFrame->m_pNextVariables)->result;
        frame->firstPistolDist = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->firstPistol);
        frame->secondPistolDist = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->secondPistol);
        if (ScriptImports.Item__Getowner(vars->firstPistol) != 0) {
            frame->firstPistolDist = 1000.0f;
        }
        if (ScriptImports.Item__Getowner(vars->secondPistol) != 0) {
            frame->secondPistolDist = 1000.0f;
        }
        frame->flags.b4 = 0;
        frame->flags.b5 = 0;
        if (frame->firstPistolDist < 200.0f && frame->secondPistolDist < 200.0f) {
            volatile struct PlayGestureArgs *args = (volatile struct PlayGestureArgs *)pFrame->m_pNextVariables;
            args->clip = vars->inspectAnim;
            args->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        case 3:
            frame->choiceRoll = 2.0f * ScriptImports.Engine__Random();
            if (frame->choiceRoll < 1.0f) {
                frame->flags.b4 = 1;
            } else {
                frame->flags.b5 = 1;
            }
        } else if (frame->firstPistolDist < 200.0f) {
            frame->flags.b4 = 1;
        } else if ((f32)frame->flags.b5 < 200.0f) {
            frame->flags.b5 = 1;
        }
        if (frame->flags.b5) {
            if (ScriptImports.Item__Getowner(vars->secondPistol) != pSS->m_rThis &&
                ScriptImports.Item__Getowner(vars->secondPistol) == 0) {
                volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
                args->target = vars->secondPistol;
                args->callback = NULL;
                args->moveFlags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            case 4: {
                volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
                REF pistol = vars->secondPistol;
                frame->moveSecondResult = ((const struct MoveToArgs *)args)->result;
                args->target = pistol;
                args->turnFlags.b0 = 0;
                ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
            case 5: {
                struct PickupItemArgs *args = (struct PickupItemArgs *)pFrame->m_pNextVariables;
                frame->flags.b1 = ((const struct TurnToArgs *)args)->finished.b0;
                args->item = vars->secondPistol;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc);
                return SC_CONTINUE;
            }
            case 6:
                frame->flags.b2 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
                __ob_rt_call(pSS, pFrame, 7, &M03_M03_Actormauser_PlayGladNotRealGunSpeech_fc);
                return SC_CONTINUE;
            case 7:;
            }
        } else if (frame->flags.b4) {
            if (ScriptImports.Item__Getowner(vars->firstPistol) != pSS->m_rThis &&
                ScriptImports.Item__Getowner(vars->firstPistol) == 0) {
                volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
                args->target = vars->firstPistol;
                args->callback = NULL;
                args->moveFlags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            case 8: {
                volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
                REF pistol = vars->firstPistol;
                frame->moveFirstResult = ((const struct MoveToArgs *)args)->result;
                args->target = pistol;
                args->turnFlags.b0 = 0;
                ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
            case 9: {
                struct PickupItemArgs *args = (struct PickupItemArgs *)pFrame->m_pNextVariables;
                frame->flags.b3 = ((const struct TurnToArgs *)args)->finished.b0;
                args->item = vars->firstPistol;
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc);
                return SC_CONTINUE;
            }
            case 10:
                frame->flags.b0 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
                __ob_rt_call(pSS, pFrame, 11, &M03_M03_Actormauser_PlayGladNotRealGunSpeech_fc);
                return SC_CONTINUE;
            case 11:;
            }
        } else {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Actormauser_StartFollowPathState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 12:;
        }
        if (ScriptImports.Item__Getowner(vars->firstPistol) == pSS->m_rThis ||
            ScriptImports.Item__Getowner(vars->secondPistol) == pSS->m_rThis) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Actormauser_ComeToStageState;
            __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 13:;
        } else {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Actormauser_StartFollowPathState;
            __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 14:;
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

f32 M03_M03_Actormauser_CheckOwnsPistol(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 ownsGun;
        u8 padding[3];
    } OwnsGunFrame;
    typedef char check_owns_gun_frame[(sizeof(void *) != 4 || sizeof(OwnsGunFrame) == 0x18) ? 1 : -1];
    OwnsGunFrame *pFrame = (OwnsGunFrame *)__ob_rt_frame(pSS);
    const M03_M03_Actormauser_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(variables->firstPistol) == pSS->m_rThis || ScriptImports.Item__Getowner(variables->secondPistol) == pSS->m_rThis) {
            pFrame->ownsGun = 1;
        } else {
            pFrame->ownsGun = 0;
        }
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Actormauser_Imports(ScriptState *pSS) {
    M03_M03_Actormauser_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->firstPistol, sizeof(pScriptVariables->firstPistol));
    SF.Input(&pScriptVariables->secondPistol, sizeof(pScriptVariables->secondPistol));
    SF.Input(&pScriptVariables->moveTarget, sizeof(pScriptVariables->moveTarget));
    SF.Input(&pScriptVariables->gunTableSpot, sizeof(pScriptVariables->gunTableSpot));
    SF.Input(&pScriptVariables->importedRef2A4, sizeof(pScriptVariables->importedRef2A4));
    SF.Input(&pScriptVariables->importedRef298, sizeof(pScriptVariables->importedRef298));
    SF.Input(&pScriptVariables->stageController, sizeof(pScriptVariables->stageController));
    SF.Input(&pScriptVariables->stagePosition, sizeof(pScriptVariables->stagePosition));
    SF.Input(&pScriptVariables->importedRef2A8, sizeof(pScriptVariables->importedRef2A8));
    SF.Input(&pScriptVariables->importedRef2AC, sizeof(pScriptVariables->importedRef2AC));
    SF.Input(&pScriptVariables->firstSpot, sizeof(pScriptVariables->firstSpot));
    SF.Input(&pScriptVariables->secondSpot, sizeof(pScriptVariables->secondSpot));
    SF.Input(&pScriptVariables->thirdSpot, sizeof(pScriptVariables->thirdSpot));
    SF.Input(&pScriptVariables->importedRef2A0, sizeof(pScriptVariables->importedRef2A0));
    SF.Input(&pScriptVariables->leftHandItem, sizeof(pScriptVariables->leftHandItem));
    SF.Input(&pScriptVariables->importedInt2D4, sizeof(pScriptVariables->importedInt2D4));
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame Alllevels_Human_WalkToAndPickUpItemWithRightHand;
    M03_M03_Actormauser_PlayGladNotRealGunSpeech_Frame M03_M03_Actormauser_PlayGladNotRealGunSpeech;
    M03_M03_Actormauser_TurnTowardsObject_Frame M03_M03_Actormauser_TurnTowardsObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_PracticeShotState_run_Children;

f32 M03_M03_Actormauser_PracticeShotState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { MoveResult_None = 0 } MoveResult;
    struct ActorMauserVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, currentSpot)];
        REF stageMark;
        u8 pad_298[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef2A8) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef298)];
        REF firstPistolSpot;
        u8 pad_2AC[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, firstPistol) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef2AC)];
        REF firstPistol;
        REF gunTableSpot;
        REF secondPistol;
        u8 pad_2BC[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedInt2D4) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, firstSpot)];
        REF gunshotSound;
        u8 pad_2D8[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, inspectAnim) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, ambientExecutorAnim)];
        anim inspectAnim;
        anim shootAnim;
    };
    struct PracticeShotFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15;
        volatile u16 contactFrame;
        volatile f32 firstPistolDist;
        volatile f32 secondPistolDist;
        volatile f32 choiceRoll;
        volatile MoveResult moveStageResult;
        MoveResult moveTableResult;
        volatile MoveResult moveSecondResult;
        volatile MoveResult moveFirstResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        MoveResult result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayGestureArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15;
        anim clip;
    };
    struct TurnToArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        uptr target;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF item;
    };
    struct AlignMarkArgs {
        LocalVarEntry header;
        REF mark;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckActorMauserVars[sizeof(void *) != 4 || sizeof(struct ActorMauserVars) == 0x2E0 ? 1 : -1];
    typedef char CheckPracticeShotFrame[sizeof(void *) != 4 || sizeof(struct PracticeShotFrame) == 0x34 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Actormauser_PracticeShotState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct ActorMauserVars *vars = (const struct ActorMauserVars *)pSS->m_pScriptVariables;
    struct PracticeShotFrame *frame = (struct PracticeShotFrame *)pFrame;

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
        if (ScriptImports.Item__Getowner(vars->firstPistol) != pSS->m_rThis &&
            ScriptImports.Item__Getowner(vars->secondPistol) != pSS->m_rThis) {
            {
                volatile struct PlayGestureArgs *args = (volatile struct PlayGestureArgs *)pFrame->m_pNextVariables;
                args->clip = vars->inspectAnim;
                args->flags.b0 = 0;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        case 2: {
            volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
            args->target = vars->gunTableSpot;
            args->callback = NULL;
            args->moveFlags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        case 3:
            frame->moveTableResult = ((const struct MoveToArgs *)pFrame->m_pNextVariables)->result;
            frame->firstPistolDist = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->firstPistol);
            frame->secondPistolDist = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->secondPistol);
            if (ScriptImports.Item__Getowner(vars->firstPistol) != 0) {
                frame->firstPistolDist = 1000.0f;
            }
            if (ScriptImports.Item__Getowner(vars->secondPistol) != 0) {
                frame->secondPistolDist = 1000.0f;
            }
            frame->flags.b4 = 0;
            frame->flags.b5 = 0;
            if (frame->firstPistolDist < 200.0f && frame->secondPistolDist < 200.0f) {
                volatile struct PlayGestureArgs *args = (volatile struct PlayGestureArgs *)pFrame->m_pNextVariables;
                args->clip = vars->inspectAnim;
                args->flags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            case 4:
                frame->choiceRoll = 2.0f * ScriptImports.Engine__Random();
                if (frame->choiceRoll < 1.0f) {
                    frame->flags.b4 = 1;
                } else {
                    frame->flags.b5 = 1;
                }
            } else if (frame->firstPistolDist < 200.0f) {
                frame->flags.b4 = 1;
            } else if ((f32)frame->flags.b5 < 200.0f) {
                frame->flags.b5 = 1;
            }
            if (frame->flags.b5) {
                volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
                args->target = vars->secondPistol;
                args->callback = NULL;
                args->moveFlags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            case 5: {
                volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
                REF pistol = vars->secondPistol;
                frame->moveSecondResult = ((const struct MoveToArgs *)args)->result;
                args->target = pistol;
                args->turnFlags.b0 = 0;
                ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
            case 6: {
                struct PickupItemArgs *args = (struct PickupItemArgs *)pFrame->m_pNextVariables;
                frame->flags.b2 = ((const struct TurnToArgs *)args)->finished.b0;
                args->item = vars->secondPistol;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc);
                return SC_CONTINUE;
            }
            case 7:
                frame->flags.b3 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
                __ob_rt_call(pSS, pFrame, 8, &M03_M03_Actormauser_PlayGladNotRealGunSpeech_fc);
                return SC_CONTINUE;
            case 8:;
            } else if (frame->flags.b4) {
                volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
                args->target = vars->firstPistolSpot;
                args->callback = NULL;
                args->moveFlags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            case 9: {
                volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
                REF spot = vars->firstPistolSpot;
                frame->moveFirstResult = ((const struct MoveToArgs *)args)->result;
                args->target = spot;
                args->turnFlags.b0 = 0;
                ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
            case 10: {
                struct PickupItemArgs *args = (struct PickupItemArgs *)pFrame->m_pNextVariables;
                frame->flags.b0 = ((const struct TurnToArgs *)args)->finished.b0;
                args->item = vars->firstPistol;
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc);
                return SC_CONTINUE;
            }
            case 11:
                frame->flags.b1 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
                __ob_rt_call(pSS, pFrame, 12, &M03_M03_Actormauser_PlayGladNotRealGunSpeech_fc);
                return SC_CONTINUE;
            case 12:;
            }
        }
        {
            volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
            args->target = vars->stageMark;
            args->callback = NULL;
            args->moveFlags.b0 = 1;
        }
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 13: {
        volatile struct AlignMarkArgs *args = (volatile struct AlignMarkArgs *)pFrame->m_pNextVariables;
        REF mark = vars->stageMark;
        frame->moveStageResult = ((const struct MoveToArgs *)args)->result;
        args->mark = mark;
        __ob_rt_call(pSS, pFrame, 14, &M03_M03_Actormauser_TurnTowardsObject_fc);
        return SC_CONTINUE;
    }
    case 14: {
        volatile ScriptAnimationSegmentFrame *playback;
        frame->contactFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->shootAnim, eMeta_CONTACT);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->shootAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = (f32)(s16)frame->contactFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 15:
        pFrame->m_lFunctionIndex = 16;
        return 0.2f;
    case 16: {
        volatile ScriptAnimationSegmentFrame *playback;
        ScriptImports.Audio__Playsound3D(vars->gunshotSound, pSS->m_rThis);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->shootAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)(s16)frame->contactFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 17:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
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

f32 M03_M03_Actormauser_TurnTowardsObject(ScriptState *pSS) {
    Alllevels_Human_TurnToFaceDirection_Frame *next;
    LocalVarEntry *pFrame;
    M03_M03_Actormauser_TurnTowardsObject_Frame *frame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Actormauser_TurnTowardsObject_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_TurnToFaceDirection_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_TurnToFaceDirection_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->markCopy = *(volatile u32 *)&frame->mark;
        ScriptImports.Zgeom__Getposdir(*(volatile u32 *)&frame->markCopy, &frame->markPosition, (v3 *)&frame->directionX);
        next = (Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&next->direction.x = *(volatile s32 *)&frame->directionX;
        *(volatile s32 *)&next->direction.y = *(volatile s32 *)&frame->directionY;
        *(volatile s32 *)&next->direction.z = *(volatile s32 *)&frame->directionZ;
        ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next)->quickTurnByte & 0xFE;
        *(volatile f32 *)&((Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 2:
        frame->callFlags = (frame->callFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Actormauser_StartFollowPathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Actormauser_StartFollowPathState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaceRightHandItemAtObject_Frame Alllevels_Human_PlaceRightHandItemAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_PutBackPistolState_run_Children;

f32 M03_M03_Actormauser_PutBackPistolState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ActorMauserVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef2A8)];
        REF firstPistolSpot;
        REF secondPistolSpot;
        REF firstPistol;
        u8 pad_2B4[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, secondPistol) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, gunTableSpot)];
        REF secondPistol;
    };
    struct PutBackFrame {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad_15[3];
        s32 moveFirstResult;
        s32 moveSecondResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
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
    struct PlaceItemArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15[3];
        REF item;
        REF spot;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckActorMauserVars[sizeof(void *) != 4 || sizeof(struct ActorMauserVars) == 0x2BC ? 1 : -1];
    typedef char CheckPutBackFrame[sizeof(void *) != 4 || sizeof(struct PutBackFrame) == 0x20 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Actormauser_PutBackPistolState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct ActorMauserVars *vars = (const struct ActorMauserVars *)pSS->m_pScriptVariables;
    struct PutBackFrame *frame = (struct PutBackFrame *)pFrame;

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
        if (ScriptImports.Item__Getowner(vars->firstPistol) == pSS->m_rThis ||
            ScriptImports.Item__Getowner(vars->secondPistol) == pSS->m_rThis) {
            if (ScriptImports.Item__Getowner(vars->firstPistol) == pSS->m_rThis) {
                volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
                args->target = vars->firstPistolSpot;
                args->callback = NULL;
                args->moveFlags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            case 2: {
                volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
                REF spot = vars->firstPistolSpot;
                frame->moveFirstResult = ((const struct MoveToArgs *)args)->result;
                args->target = spot;
                args->turnFlags.b0 = 0;
                ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
            case 3: {
                volatile struct PlaceItemArgs *args = (volatile struct PlaceItemArgs *)pFrame->m_pNextVariables;
                frame->turnFlags.b0 = ((const struct TurnToArgs *)args)->finished.b0;
                args->item = vars->firstPistol;
                args->spot = vars->firstPistolSpot;
                args->flags.b0 = 1;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
                return SC_CONTINUE;
            }
            case 4:;
            } else if (ScriptImports.Item__Getowner(vars->secondPistol) == pSS->m_rThis) {
                volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
                args->target = vars->secondPistolSpot;
                args->callback = NULL;
                args->moveFlags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            case 5: {
                volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
                REF spot = vars->secondPistolSpot;
                frame->moveSecondResult = ((const struct MoveToArgs *)args)->result;
                args->target = spot;
                args->turnFlags.b0 = 0;
                ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
            case 6: {
                volatile struct PlaceItemArgs *args = (volatile struct PlaceItemArgs *)pFrame->m_pNextVariables;
                frame->turnFlags.b1 = ((const struct TurnToArgs *)args)->finished.b0;
                args->item = vars->secondPistol;
                args->spot = vars->secondPistolSpot;
                args->flags.b0 = 1;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
                return SC_CONTINUE;
            }
            case 7:;
            }
        }
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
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

f32 M03_M03_Actormauser_StartFollowPathState_run(ScriptState *pSS) {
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

void M03_M03_Actormauser_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_LeaveStageState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Actormauser_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_LeaveStageState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Actormauser_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Actormauser_Variables *variables = pSS->m_pScriptVariables;
    const ScriptBool *comeToStage = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (variables->perception.level < eInterestlevel_Strange) {
        variables->comeToStageFlag = *comeToStage;
        if (ScriptImports.Item__Getowner(variables->firstPistol) == pSS->m_rThis || ScriptImports.Item__Getowner(variables->secondPistol) == pSS->m_rThis) {
            ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Actormauser_ComeToStageState;
            __ob_rt_call_state(pSS, frame, 2, &__ob_rt_change_state);
        } else {
            ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Actormauser_InspectPistolsState;
            __ob_rt_call_state(pSS, frame, 3, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M03_M03_Actormauser_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_ComeToStageState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Actormauser_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        if (payload->event == 1) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_PracticeShotState;
            pScriptVariables->currentSpot = pScriptVariables->firstSpot;
            __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
        }
        if (payload->event == 2) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_PracticeShotState;
            pScriptVariables->currentSpot = pScriptVariables->secondSpot;
            __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
        }
        if (payload->event == 3) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_PracticeShotState;
            pScriptVariables->currentSpot = pScriptVariables->thirdSpot;
            __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
        }
        if (payload->event == 4) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_PutBackPistolState;
            __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

f32 M03_M03_Actormauser_PlayGladNotRealGunSpeech(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } OnelinerArguments;
    typedef char check_oneliner_arguments[(sizeof(void *) != 4 || sizeof(OnelinerArguments) == 0x1c) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 firstLineResult;
        s32 secondLineResult;
        f32 roll;
    } ProtestFrame;
    typedef char check_protest_frame[(sizeof(void *) != 4 || sizeof(ProtestFrame) == 0x20) ? 1 : -1];
    ProtestFrame *pFrame = (ProtestFrame *)__ob_rt_frame(pSS);

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_pNextVariables = SF.Alloc(sizeof(OnelinerArguments));
        if (pFrame->header.m_pNextVariables == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(OnelinerArguments);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            break;
        }
        pFrame->roll = 2.0f * ScriptImports.Engine__Random();
        if (((volatile ProtestFrame *)pFrame)->roll < 1.0f) {
            ((OnelinerArguments *)pFrame->header.m_pNextVariables)->line = "/M03/Oneliners/ExecutorGladNotRealGun/M03_EGNRG_01OpAct";
            __ob_rt_call(pSS, &pFrame->header, 2, &Alllevels_Human_PlaySpeechLine_fc);
        } else {
            ((OnelinerArguments *)pFrame->header.m_pNextVariables)->line = "/M03/Oneliners/ExecutorGladNotRealGun/M03_EGNRG_02OpAct";
            __ob_rt_call(pSS, &pFrame->header, 3, &Alllevels_Human_PlaySpeechLine_fc);
        }
        return SC_CONTINUE;
    case 2:
        pFrame->firstLineResult = ((OnelinerArguments *)pFrame->header.m_pNextVariables)->result;
        break;
    case 3:
        pFrame->secondLineResult = ((OnelinerArguments *)pFrame->header.m_pNextVariables)->result;
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Actormauser_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_cometostage:
        M03_M03_Actormauser_on_evm03_cometostage(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M03_M03_Actormauser_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_evm03_actorgobackyouarelate:
        M03_M03_Actormauser_on_evm03_actorgobackyouarelate(pSS, msg, pData);
        return;
    case MSG_evm03_actorleavestage:
        M03_M03_Actormauser_on_evm03_actorleavestage(pSS, msg, pData);
        return;
    case MSG_evm03_cometostageagain:
        M03_M03_Actormauser_on_evm03_cometostageagain(pSS, msg, pData);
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

f32 M03_M03_Actormauser_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Actormauser_root_enter_fc);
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

f32 M03_M03_Actormauser_RehearseState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ActorMauserVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, leftHandItem)];
        REF pocketItem;
        u8 pad_2A0[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, moveTarget) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef2A0)];
        REF faceTarget;
        u8 pad_2CC[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, ambientExecutorAnim) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, stageController)];
        anim rehearseAnim;
    };
    struct RehearseFrame {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
    };
    struct TurnToArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        REF target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char CheckActorMauserVars[sizeof(void *) != 4 || sizeof(struct ActorMauserVars) == 0x2DC ? 1 : -1];

    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct ActorMauserVars *vars = (const struct ActorMauserVars *)pSS->m_pScriptVariables;
    struct RehearseFrame *frame = (struct RehearseFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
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
        if (vars->pocketItem != 0 &&
            ScriptImports.Item__Getowner(vars->pocketItem) == pSS->m_rThis &&
            ScriptImports.Item__Getlhanditem(pSS->m_rThis) == 0) {
        case 2:
        case 3:
        case 5:
            if (ScriptImports.Zhm3Actor__Pullitemfromleftpocket(pSS->m_rThis, vars->pocketItem) == 0) {
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            case 4:
                pFrame->m_lFunctionIndex = 5;
                return 0.2f;
            }
        }
    case 6: {
        volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
        args->target = vars->faceTarget;
        args->turnFlags.b0 = 0;
        ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b0 = ((const struct TurnToArgs *)args)->finished.b0;
        args->clip = vars->rehearseAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
        args->target = vars->faceTarget;
        args->turnFlags.b0 = 0;
        ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 9:
        frame->turnFlags.b1 = ((const struct TurnToArgs *)pFrame->m_pNextVariables)->finished.b0;
    case 10:
    case 11:
    case 13:
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->rehearseAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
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

f32 M03_M03_Actormauser_LeaveStagePerceptionState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 priority;
    } PriorityArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Actormauser_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *arguments = SF.Alloc(sizeof(PriorityArguments));
        pFrame->m_pNextVariables = arguments;
        if (arguments == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(PriorityArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->idleState = &M03_M03_Actormauser_LeaveStageState;
        variables->perception.type = ePerceptionType_Sound_FootStep;
        variables->perception.level = eInterestlevel_Interesting;
        ((Alllevels_Perceptionconverter_SetScriptPriority_Frame *)pFrame->m_pNextVariables)->priority = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetScriptPriority_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Actormauser_LeaveStagePerceptionState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Actormauser_Variables *pScriptVariables;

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
        if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
            pScriptVariables->perception.level = eInterestlevel_Neutral;
            pScriptVariables->perception.type = ePerceptionType_InterestPoint;
            __ob_rt_call(pSS, pFrame, 2, &M03_ClearPriorityOverride_fc);
            return SC_CONTINUE;
        }
    case 2:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) == pScriptVariables->leftHandItem) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
            return __ob_rt_return(pSS);
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_ScaredSpeechState_run_Children;

f32 M03_M03_Actormauser_ScaredSpeechState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 firstLineResult;
        s32 secondLineResult;
        s32 thirdLineResult;
        f32 roll;
    } TruthFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } OnelinerArguments;
    typedef char check_truth_layout[(sizeof(void *) != 4 ||
                                        (sizeof(TruthFrame) == 0x24 && sizeof(AmbientArguments) == 0x1c && sizeof(OnelinerArguments) == 0x1c))
            ? 1
            : -1];
    enum { AmbientPlaybackMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TruthFrame *frame = (TruthFrame *)pFrame;
    volatile TruthFrame *vframe = (volatile TruthFrame *)pFrame;
    M03_M03_Actormauser_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M03_M03_Actormauser_ScaredSpeechState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Actormauser_ScaredSpeechState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile AmbientArguments *args = (volatile AmbientArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
        args->mode = AmbientPlaybackMode;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 0.5f;
    case 3:
        frame->roll = ScriptImports.Engine__Random() * 3.0f;
        if (vframe->roll < 2.0f) {
            if (vframe->roll < 1.0f) {
                ((OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/ExecutorRealizesTheAwfulTruth/M03_ERTAT_01OpAct";
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            } else {
                ((OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/ExecutorRealizesTheAwfulTruth/M03_ERTAT_02OpAct";
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            }
        } else {
            ((OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/ExecutorRealizesTheAwfulTruth/M03_ERTAT_03OpAct";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
        }
        return SC_CONTINUE;
    case 4:
        frame->firstLineResult = ((OnelinerArguments *)pFrame->m_pNextVariables)->result;
react:
        ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
        variables->perception.type = ePerceptionType_InterestPoint;
        variables->perception.level = eInterestlevel_Threatening;
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        frame->secondLineResult = ((OnelinerArguments *)pFrame->m_pNextVariables)->result;
        goto react;
    case 6:
        frame->thirdLineResult = ((OnelinerArguments *)pFrame->m_pNextVariables)->result;
        goto react;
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

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_ComeToStageState_run_Children;

f32 M03_M03_Actormauser_ComeToStageState_run(ScriptState *pSS) {
    enum { ComeToStageFlag = 0x2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M03_M03_Actormauser_ComeToStageState_run_Frame *vframe = (volatile M03_M03_Actormauser_ComeToStageState_run_Frame *)pFrame;
    const M03_M03_Actormauser_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M03_M03_Actormauser_ComeToStageState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Actormauser_ComeToStageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((variables->mauserFlags & ComeToStageFlag) && 500.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, variables->stagePosition)) {
            {
                volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = variables->stagePosition;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        } else {
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = variables->stagePosition;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 2:
        vframe->farApproachResult = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
arrived:
        {
            REF sender = pSS->m_rThis;
            SF.SendScriptCommand(variables->stageController, MSG_evm03_actorarrived, &sender, sender);
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.0f;
    case 3:
        vframe->nearApproachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        goto arrived;
    case 5:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Actormauser_WaitBackstageState;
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

f32 M03_M03_Actormauser_LeaveStageState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->comeToStageFlag = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaceRightHandItemAtObject_Frame Alllevels_Human_PlaceRightHandItemAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_LeaveStageState_run_Children;

f32 M03_M03_Actormauser_LeaveStageState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { MoveResult_None = 0 } MoveResult;
    struct ActorMauserVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef2A8)];
        REF firstPistolSpot;
        REF secondPistolSpot;
        REF firstPistol;
        REF gunTableSpot;
        REF secondPistol;
        u8 pad_2BC[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, stageController) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, firstSpot)];
        REF stageCoordinator;
    };
    struct LeaveStageFrame {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad_15[3];
        MoveResult moveTableResult;
        volatile MoveResult moveFirstResult;
        volatile MoveResult moveSecondResult;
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
    struct PlaceItemArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15[3];
        REF item;
        uptr spot;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckActorMauserVars[sizeof(void *) != 4 || sizeof(struct ActorMauserVars) == 0x2D0 ? 1 : -1];
    typedef char CheckLeaveStageFrame[sizeof(void *) != 4 || sizeof(struct LeaveStageFrame) == 0x24 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Actormauser_LeaveStageState_run_Children) };

    REF senderRef;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct ActorMauserVars *vars = (const struct ActorMauserVars *)pSS->m_pScriptVariables;
    struct LeaveStageFrame *frame = (struct LeaveStageFrame *)pFrame;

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
        senderRef = pSS->m_rThis;
        SF.SendScriptCommand(vars->stageCoordinator, MSG_evm03_tellalltoleavestage, &senderRef, senderRef);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        args->target = vars->gunTableSpot;
        args->callback = NULL;
        args->moveFlags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->moveTableResult = ((const struct MoveToArgs *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Item__Getowner(vars->firstPistol) == pSS->m_rThis) {
            volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
            args->target = vars->firstPistolSpot;
            args->callback = NULL;
            args->moveFlags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 4: {
            volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
            REF spot = vars->firstPistolSpot;
            frame->moveFirstResult = ((const struct MoveToArgs *)args)->result;
            args->target = spot;
            args->turnFlags.b0 = 0;
            ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 5: {
            volatile struct PlaceItemArgs *args = (volatile struct PlaceItemArgs *)pFrame->m_pNextVariables;
            frame->turnFlags.b0 = ((const struct TurnToArgs *)args)->finished.b0;
            {
                volatile Alllevels_Human_PlaceRightHandItemAtObject_Frame *vargs = (volatile Alllevels_Human_PlaceRightHandItemAtObject_Frame *)args;
                vargs->item = vars->firstPistol;
                vargs->spot = vars->firstPistolSpot;
                vargs->copyDirection = 1;
            }
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
            return SC_CONTINUE;
        }
        case 6:;
        } else if (ScriptImports.Item__Getowner(vars->secondPistol) == pSS->m_rThis) {
            volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
            args->target = vars->secondPistolSpot;
            args->callback = NULL;
            args->moveFlags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 7: {
            volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
            REF spot = vars->secondPistolSpot;
            frame->moveSecondResult = ((const struct MoveToArgs *)args)->result;
            args->target = spot;
            args->turnFlags.b0 = 0;
            ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 8: {
            volatile struct PlaceItemArgs *args = (volatile struct PlaceItemArgs *)pFrame->m_pNextVariables;
            frame->turnFlags.b1 = ((const struct TurnToArgs *)args)->finished.b0;
            {
                volatile Alllevels_Human_PlaceRightHandItemAtObject_Frame *vargs = (volatile Alllevels_Human_PlaceRightHandItemAtObject_Frame *)args;
                vargs->item = vars->secondPistol;
                vargs->spot = vars->secondPistolSpot;
                vargs->copyDirection = 1;
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
            return SC_CONTINUE;
        }
        case 9:;
        }
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Actormauser_StartFollowPathState;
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

void M03_M03_Actormauser_RehearseState_on_evm03_actorshootingnow(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_ShootSingerState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Actormauser_RehearseState_on_evm03_dialogchoreactor(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_dialogchoreactor_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->dialogState = payload->dialogState;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_FreakoutState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Actormauser_RehearseState_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_rehearsal_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->moveEnabled = payload->moveEnabled;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_ActBoysState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Actormauser_RehearseState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    M03_M03_Actormauser_Variables *pScriptVariables = pSS->m_pScriptVariables;
    u32 messageData;
    u32 self;

    if ((u32)payload->level >= eInterestlevel_Strange) {
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_tellalltoleavestage, &messageData, self);
    }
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

void M03_M03_Actormauser_WaitForDialogState_on_evm03_dialogchoreactor(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_dialogchoreactor_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->dialogState = payload->dialogState;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_FreakoutState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Actormauser_WaitForDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_dialogchoreactor:
        M03_M03_Actormauser_WaitForDialogState_on_evm03_dialogchoreactor(pSS, msg, pData);
        return;
    }
    M03_M03_Actormauser_RehearseState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_WaitForDialogState_run_Children;

f32 M03_M03_Actormauser_WaitForDialogState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Actormauser_WaitForDialogState_run_Frame *frame;
    const volatile M03_M03_Actormauser_WaitForDialogState_run_Frame *vframe;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Actormauser_WaitForDialogState_run_Frame *)pFrame;
    vframe = (const volatile M03_M03_Actormauser_WaitForDialogState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Actormauser_WaitForDialogState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Actormauser_WaitForDialogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->counter = 0;
    case 2:
    case 5:
loop_check:
        if ((s8)vframe->counter < 6) {
            next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            next->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            next->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Actormauser_LeaveStageState;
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

f32 M03_M03_Actormauser_FreakoutState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.type = ePerceptionType_InterestPoint;
        pScriptVariables->perception.level = eInterestlevel_Suspicious;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_FreakoutState_run_Children;

f32 M03_M03_Actormauser_FreakoutState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ActorMauserVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, mauserFlags) + 1];
        s8 dialogLineIndex;
        u8 pad_292[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef298) - (SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, mauserFlags) + 2)];
        REF choreographer;
        u8 pad_29C[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef2A0) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, leftHandItem)];
        REF operaGuard;
        REF singerTarget;
    };
    struct FreakoutDialogFrame {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad_15[3];
        volatile s32 line8Result;
        volatile s32 line9Result;
        volatile s32 line2Result;
        volatile s32 line4Result;
        volatile s32 line6Result;
        volatile s32 line7Result;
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
    struct SetStanceArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct SpeechArgs {
        LocalVarEntry header;
        volatile s32 result;
        const char *speechPath;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef struct {
        s8 value;
    } GuardAlertMessage;
    typedef struct {
        u8 lineIndex;
    } DialogLineMessage;
    typedef char CheckActorMauserVars[sizeof(void *) != 4 || sizeof(struct ActorMauserVars) == 0x2A8 ? 1 : -1];
    typedef char CheckFreakoutDialogFrame[sizeof(void *) != 4 || sizeof(struct FreakoutDialogFrame) == 0x30 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Actormauser_FreakoutState_run_Children) };

    GuardAlertMessage guardAlertStart, guardAlertStop;
    DialogLineMessage lineMsg;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct ActorMauserVars *vars = (struct ActorMauserVars *)pSS->m_pScriptVariables;
    struct FreakoutDialogFrame *frame = (struct FreakoutDialogFrame *)pFrame;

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
        volatile struct TurnToArgs *args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
        args->target = vars->singerTarget;
        args->turnFlags.b0 = 0;
        ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct LookAtArgs *look = (struct LookAtArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b0 = ((const struct TurnToArgs *)look)->finished.b0;
        look->target = vars->choreographer;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct SetStanceArgs *args = (volatile struct SetStanceArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
        switch (vars->dialogLineIndex) {
        case 2:
            ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M03/Dialogue/DeadOperaSingerFreakout/M03_DOSF_02OpAct";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 4:
            guardAlertStart.value = 1;
            SF.SendScriptCommand(vars->operaGuard, MSG_evm03_operaguarddeadoperasinger, &guardAlertStart, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
            goto play_line4;
        case 6:
            ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M03/Dialogue/DeadOperaSingerFreakout/M03_DOSF_06OpAct";
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 7:
            ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M03/Dialogue/DeadOperaSingerFreakout/M03_DOSF_07OpAct";
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 8:
            ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M03/Dialogue/DeadOperaSingerFreakout/M03_DOSF_08OpAct";
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 9:
            ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M03/Dialogue/DeadOperaSingerFreakout/M03_DOSF_09OpAct";
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        default:
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Actormauser_WaitForDialogState;
            __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 6:
play_line4:
        ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
            "/M03/Dialogue/DeadOperaSingerFreakout/M03_DOSF_04OpAct";
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 5:
        frame->line2Result = ((const struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        goto after_speech;
    case 7:
        frame->line4Result = ((const struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        goto after_speech;
    case 8:
        frame->line6Result = ((const struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        goto after_speech;
    case 9:
        frame->line7Result = ((const struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        goto after_speech;
    case 10:
        frame->line8Result = ((const struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        goto after_speech;
    case 11:
        frame->line9Result = ((const struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        guardAlertStop.value = 0;
        SF.SendScriptCommand(vars->operaGuard, MSG_evm03_operaguarddeadoperasinger, &guardAlertStop, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12:
    case 13:
after_speech:
        vars->dialogLineIndex++;
        if (vars->dialogLineIndex >= 10) {
            ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 14:
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Actormauser_ScaredSpeechState;
            __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 15:;
        } else if (vars->dialogLineIndex == 3 || vars->dialogLineIndex == 5) {
            ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 16, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 16:
            lineMsg.lineIndex = (u8)vars->dialogLineIndex;
            SF.SendScriptCommand(vars->choreographer, MSG_evm03_dialogchoreactor, &lineMsg, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 17)) {
                return 0.0f;
            }
        case 17:
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Actormauser_WaitForDialogState;
            __ob_rt_call_state(pSS, pFrame, 18, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 18:;
        }
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = vars->singerTarget;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 19:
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

void M03_M03_Actormauser_RehearseState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Actormauser_RehearseState_on_perception(pSS, msg, pData);
        return;
    case MSG_evm03_rehearsal:
        M03_M03_Actormauser_RehearseState_on_evm03_rehearsal(pSS, msg, pData);
        return;
    case MSG_evm03_actorshootingnow:
        M03_M03_Actormauser_RehearseState_on_evm03_actorshootingnow(pSS, msg, pData);
        return;
    case MSG_evm03_dialogchoreactor:
        M03_M03_Actormauser_RehearseState_on_evm03_dialogchoreactor(pSS, msg, pData);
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

void M03_M03_Actormauser_ActBoysState_on_evm03_actboys(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Actormauser_RehearseState;
    __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Actormauser_ActBoysState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_actboys:
        M03_M03_Actormauser_ActBoysState_on_evm03_actboys(pSS, msg, pData);
        return;
    }
    M03_M03_Actormauser_RehearseState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M03_M03_Actormauser_MoveToTargetIfEnabled_Frame M03_M03_Actormauser_MoveToTargetIfEnabled;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_ActBoysState_run_Children;

f32 M03_M03_Actormauser_ActBoysState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Actormauser_ActBoysState_run_Frame *frame;
    const volatile M03_M03_Actormauser_ActBoysState_run_Frame *vframe;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Actormauser_ActBoysState_run_Frame *)pFrame;
    vframe = (const volatile M03_M03_Actormauser_ActBoysState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Actormauser_ActBoysState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Actormauser_ActBoysState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 3.2f;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M03_M03_Actormauser_MoveToTargetIfEnabled_fc);
        return SC_CONTINUE;
    case 4:
        frame->counter = 0;
    case 5:
    case 8:
loop_check:
        if ((s8)vframe->counter < 0xA) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 9:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Actormauser_LeaveStageState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
    case 7:
        frame->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
        goto loop_check;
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

f32 M03_M03_Actormauser_IdleState_run(ScriptState *pSS) {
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

f32 M03_M03_Actormauser_ShootSingerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Actormauser_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(variables->firstPistol) == pSS->m_rThis) {
            ScriptImports.Zhm3Actor__Setweapon(pSS->m_rThis, variables->firstPistol);
        } else if (ScriptImports.Item__Getowner(variables->secondPistol) == pSS->m_rThis) {
            ScriptImports.Zhm3Actor__Setweapon(pSS->m_rThis, variables->secondPistol);
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Actormauser_ShootSingerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Resetweapon(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M03_M03_Actormauser_AimAtTargetIgnoringSounds_Frame M03_M03_Actormauser_AimAtTargetIgnoringSounds;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_ShootSingerState_run_Children;

f32 M03_M03_Actormauser_ShootSingerState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ActorMauserVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, leftHandItem)];
        REF pocketItem;
        u8 pad_2A0[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef2A4) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef2A0)];
        REF singerTarget;
        u8 pad_2A8[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, firstPistol) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, importedRef2A8)];
        REF firstPistol;
        u8 pad_2B4[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, secondPistol) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, gunTableSpot)];
        REF secondPistol;
        u8 pad_2BC[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, shootExecutorAnim) - SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, firstSpot)];
        anim shootAnim;
    };
    struct ShootSingerFrame {
        LocalVarEntry header;
        volatile FlagBits8 shootFlags;
        u8 pad_15;
        volatile u16 contactFrame;
    };
    struct ShootTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 shootFlags;
        u8 pad_16[2];
        f32 maxRange;
        REF target;
    };
    struct SetStanceArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef struct {
        s8 isRealShot;
    } ShotSingerMessage;
    typedef char CheckActorMauserVars[sizeof(void *) != 4 || sizeof(struct ActorMauserVars) == 0x2E0 ? 1 : -1];
    typedef char CheckShootSingerFrame[sizeof(void *) != 4 || sizeof(struct ShootSingerFrame) == 0x18 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Actormauser_ShootSingerState_run_Children) };

    ShotSingerMessage shotBlank, shotReal, shotDefault;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct ActorMauserVars *vars = (const struct ActorMauserVars *)pSS->m_pScriptVariables;
    struct ShootSingerFrame *frame = (struct ShootSingerFrame *)pFrame;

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
        volatile ScriptAnimationSegmentFrame *playback;
        frame->contactFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->shootAnim, eMeta_CONTACT);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->shootAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = (f32)(s16)frame->contactFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 0.7f;
    case 3:
        if (ScriptImports.Item__Getowner(vars->firstPistol) == pSS->m_rThis) {
            volatile struct ShootTargetArgs *args = (volatile struct ShootTargetArgs *)pFrame->m_pNextVariables;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            args->target = vars->singerTarget;
            args->maxRange = 999.0f;
            args->shootFlags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &M03_M03_Actormauser_AimAtTargetIgnoringSounds_fc);
            return SC_CONTINUE;
        case 4:
            frame->shootFlags.b0 = ((const struct ShootTargetArgs *)pFrame->m_pNextVariables)->result.b0;
            shotBlank.isRealShot = 0;
            SF.SendScriptCommand(vars->singerTarget, MSG_evm03_actorshotsinger, &shotBlank, pSS->m_rThis);
            pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        } else if (ScriptImports.Item__Getowner(vars->secondPistol) == pSS->m_rThis) {
            volatile struct ShootTargetArgs *args = (volatile struct ShootTargetArgs *)pFrame->m_pNextVariables;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            args->target = vars->singerTarget;
            args->maxRange = 999.0f;
            args->shootFlags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 5, &M03_M03_Actormauser_AimAtTargetIgnoringSounds_fc);
            return SC_CONTINUE;
        case 5:
            frame->shootFlags.b1 = ((const struct ShootTargetArgs *)pFrame->m_pNextVariables)->result.b0;
            shotReal.isRealShot = 1;
            SF.SendScriptCommand(vars->singerTarget, MSG_evm03_actorshotsinger, &shotReal, pSS->m_rThis);
            pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        } else {
            shotDefault.isRealShot = 0;
            SF.SendScriptCommand(vars->singerTarget, MSG_evm03_actorshotsinger, &shotDefault, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        }
    case 6: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->shootAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)(s16)frame->contactFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        if (vars->pocketItem != 0 &&
            ScriptImports.Item__Getowner(vars->pocketItem) == pSS->m_rThis &&
            ScriptImports.Item__Getlhanditem(pSS->m_rThis) == vars->pocketItem) {
            ScriptImports.Zhm3Actor__Putiteminleftpocket(pSS->m_rThis, vars->pocketItem);
            pFrame->m_lFunctionIndex = 8;
            return 1.0f;
        }
    case 8: {
        volatile struct SetStanceArgs *args = (volatile struct SetStanceArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 0.7f;
    case 10:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Actormauser_IdleState;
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

void M03_M03_Actormauser_WaitBackstageState_on_evm03_lookforlastactor(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Actormauser_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->lookingForLastActor = 1;
}

void M03_M03_Actormauser_WaitBackstageState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_lookforlastactor:
        M03_M03_Actormauser_WaitBackstageState_on_evm03_lookforlastactor(pSS, msg, pData);
        return;
    }
    M03_M03_Actormauser_RehearseState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Actormauser_WaitBackstageState_run_Children;

f32 M03_M03_Actormauser_WaitBackstageState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ActorMauserVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Actormauser_Variables, mauserFlags)];
        ScriptFlagWord flags;
    };
    struct WaitBackstageFrame {
        LocalVarEntry header;
        volatile u8 loopCount;
    };
    struct PlayGestureArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15;
        anim clip;
    };
    struct IdleActionArgs {
        LocalVarEntry header;
        sptr mode;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckActorMauserVars[sizeof(void *) != 4 || sizeof(struct ActorMauserVars) == 0x294 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Actormauser_WaitBackstageState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct ActorMauserVars *vars = (struct ActorMauserVars *)pSS->m_pScriptVariables;
    struct WaitBackstageFrame *frame = (struct WaitBackstageFrame *)pFrame;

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
        frame->loopCount = 0;
    case 2:
    case 9:
wait_loop:
        if ((s8)frame->loopCount < 20) {
            if (vars->flags.bits.b0) {
                volatile struct PlayGestureArgs *args;
                vars->flags.bits.b0 = 0;
                args = (volatile struct PlayGestureArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                args->flags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            case 3: {
                volatile struct PlayGestureArgs *args = (volatile struct PlayGestureArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                args->flags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            }
            case 4: {
                volatile struct PlayGestureArgs *args = (volatile struct PlayGestureArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                args->flags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            }
            case 5: {
                volatile struct PlayGestureArgs *args = (volatile struct PlayGestureArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                args->flags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            }
            }
        case 6:
            ((struct IdleActionArgs *)pFrame->m_pNextVariables)->mode = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 7:
        case 8:
            frame->loopCount = frame->loopCount + 1;
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
            goto wait_loop;
        }
    case 10:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Actormauser_LeaveStageState;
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

f32 M03_M03_Actormauser_MoveToTargetIfEnabled(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Actormauser_MoveToTargetIfEnabled_Frame *vframe;
    LocalVarEntry *child;
    s8 moveEnabled;
    M03_M03_Actormauser_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Actormauser_MoveToTargetIfEnabled_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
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
        moveEnabled = pScriptVariables->moveEnabled;
        if (moveEnabled == 1) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 2) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 3) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 4) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->firstWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 3:
        vframe->secondWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        vframe->thirdWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 5:
        vframe->fourthWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 6:
        vframe->fifthWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Actormauser_StaticImports(ScriptState *pSS) {
}

void M03_M03_Actormauser_Initialize(void) {
}

void M03_M03_Actormauser_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Actormauser_UnpackStaticResources(ScriptState *pSS) {
}
