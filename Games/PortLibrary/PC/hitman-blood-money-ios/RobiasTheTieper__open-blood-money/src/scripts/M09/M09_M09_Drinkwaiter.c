#include "openblood/decompiled.h"
#include "M09_M09_Levelcontrol.h"
#include "payloads.h"
#include "M09_M09_Civilian.h"
#include "module-support.h"
#include "Alllevels/Civilian.h"

#define M09_M09_DRINKWAITER_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    s8 emptyCount; \
    s8 drinksLeft; \
    s8 maxDrinks; \
    u8 unknown2CF[1]; \
    REF importedRef2D0; \
    REF currentTray; \
    REF trayA; \
    REF importedRef2DC; \
    REF importedRef2E0; \
    REF importedRef2E4; \
    REF currentTarget; \
    REF drink; \
    REF importedRef2F0; \
    REF levelControl; \
    REF declinedDrinkList; \
    REF occupantList; \
    REF emptyGlassList; \
    anim pickupPlateClip; \
    anim putPlateClip; \
    REF currentTrayList; \
    REF trayAList; \
    REF importedRef310; \
    REF activeGlassList; \
    REF initialGlassList;

typedef struct {
    M09_M09_DRINKWAITER_VARIABLES
} M09_M09_Drinkwaiter_Variables;
typedef char check_m09_m09_drinkwaiter_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_Variables) == 0x31c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZMSG zmsg;
    u8 unknown16[2];
    void *pData;
    REF sender;
} M09_M09_Drinkwaiter_CallGuestForGlassState_enter_Frame;
typedef char check_m09_m09_drinkwaiter_callguestforglassstate_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_CallGuestForGlassState_enter_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZMSG zmsg;
    u8 unknown16[2];
    void *pData;
    REF sender;
} M09_M09_Drinkwaiter_OfferDrinkState_enter_Frame;
typedef char check_m09_m09_drinkwaiter_offerdrinkstate_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_OfferDrinkState_enter_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResults;
    s8 drinkIndex;
    u8 unknown16[2];
    REF candidate;
    u16 message;
    u8 unknown1E[2];
    void *messageData;
    REF sender;
    REF drink;
    u8 unknown2C[4];
} M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_Frame;
typedef char check_m09_m09_drinkwaiter_walktoguestwithdrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF tray;
    union {
        u8 callResultFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
        };
    };
    u8 callResultFlagsPad[3];
    s32 metakeyframenr;
} M09_M09_Drinkwaiter_PickUpPlate_Frame;
typedef char check_m09_m09_drinkwaiter_pickupplate_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_PickUpPlate_Frame) == 0x20) ? 1 : -1];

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
    REF tray;
    REF placeSpot;
    union {
        u32 checkFlags;
        struct {
            u8 flag20_0 : 1;
            u8 flag20_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF placedTray;
} M09_M09_Drinkwaiter_PlaceTray_Frame;
typedef char check_m09_m09_drinkwaiter_placetray_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_PlaceTray_Frame) == 0x28) ? 1 : -1];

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
} M09_M09_Drinkwaiter_root_enter_Frame;
typedef char check_m09_m09_drinkwaiter_root_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 geom;
    u32 levelControlScript;
} M09_M09_Drinkwaiter_FindNextGuestState_destroy_Frame;
typedef char check_m09_m09_drinkwaiter_findnextgueststate_destroy_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_FindNextGuestState_destroy_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopIndex;
    u8 guestCount;
    u8 unknown16[2];
    REF guestRef;
    REF glassOwner;
    REF glassRef;
    s32 moveResult;
} M09_M09_Drinkwaiter_FindNextGuestState_run_Frame;
typedef char check_m09_m09_drinkwaiter_findnextgueststate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_FindNextGuestState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopIndex;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_Frame;
typedef char check_m09_m09_drinkwaiter_waitforemptyglassstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_Frame) == 0x18) ? 1 : -1];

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
    REF civilianScript;
    SC_POINTER_TYPED_WORD(void *)looseMoveResult;
    SC_POINTER_TYPED_WORD(void *)heldMoveResult;
} M09_M09_Drinkwaiter_FetchEmptyGlassState_run_Frame;
typedef char check_m09_m09_drinkwaiter_fetchemptyglassstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_FetchEmptyGlassState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    ScriptArgumentWord moveResult;
} M09_M09_Drinkwaiter_PickUpTrayState_run_Frame;
typedef char check_m09_m09_drinkwaiter_pickuptraystate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_PickUpTrayState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopIndex;
    u8 glassCount;
    u8 unknown16[2];
    REF glassRef;
    SC_POINTER_TYPED_WORD(void *)moveResult;
} M09_M09_Drinkwaiter_RefillTrayState_run_Frame;
typedef char check_m09_m09_drinkwaiter_refilltraystate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_RefillTrayState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopIndex;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_Frame;
typedef char check_m09_m09_drinkwaiter_waitfordrinkanswerstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_Frame) == 0x18) ? 1 : -1];

extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_CoupleChatState;
extern const STATECONTROLLER M09_M09_Civilian_DeclineDrinkState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtTargetUnlessFighting_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayStandAnimation_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_root_enter_fc;
extern const STATECONTROLLER M09_M09_Civilian_WalkToToiletState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayGestureAnimations_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_AdjustFinalPerceptionLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_WarnHitmanState;
extern const SCRIPTCREATOR __ob_script_M09_M09_Civilian;
extern const STATECONTROLLER M09_M09_Civilian_root;
extern const STATECONTROLLER M09_M09_Civilian_DrinkState;
extern const STATECONTROLLER M09_M09_Civilian_WeddingGuestState;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M09_M09_Civilian_Imports(ScriptState *pSS);
extern u8 M09_M09_Civilian_savedWalkingToToilet;

const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_CallGuestForGlassState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_CallGuestForGlassState_destroy_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_CallGuestForGlassState;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_WaitForEmptyGlassState;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_FetchEmptyGlassState_run_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_FetchEmptyGlassState;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_CarryTrayState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_CarryTrayState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_PickUpTrayState_run_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_PickUpTrayState;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_RefillTrayState_run_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_RefillTrayState;
const STATECONTROLLER M09_M09_Drinkwaiter_CarryTrayState;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_OfferDrinkState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_OfferDrinkState_destroy_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_OfferDrinkState;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_WaitForDrinkAnswerState;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_WalkToGuestWithDrinkState;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_FindNextGuestState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_FindNextGuestState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_FindNextGuestState_run_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_FindNextGuestState;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_EnterIdle_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_PickUpPlate_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_PlaceTray_fc;
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_root_run_fc;
const STATECONTROLLER M09_M09_Drinkwaiter_root;
f32 M09_M09_Drinkwaiter_root_enter(ScriptState *pSS);
void M09_M09_Drinkwaiter_Imports(ScriptState *pSS);
void M09_M09_Drinkwaiter_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Drinkwaiter_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Drinkwaiter_on_m09_comegetemptyglass(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Drinkwaiter_CallGuestForGlassState_enter(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_CallGuestForGlassState_destroy(ScriptState *pSS);
void M09_M09_Drinkwaiter_CallGuestForGlassState_on_m09_nevermind(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Drinkwaiter_CallGuestForGlassState_messages(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Drinkwaiter_WaitForEmptyGlassState_on_m09_hereisemptyglass(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Drinkwaiter_WaitForEmptyGlassState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Drinkwaiter_WaitForEmptyGlassState_run(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_FetchEmptyGlassState_run(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_CarryTrayState_enter(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_CarryTrayState_destroy(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_PickUpTrayState_run(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_RefillTrayState_run(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_OfferDrinkState_enter(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_OfferDrinkState_destroy(ScriptState *pSS);
void M09_M09_Drinkwaiter_OfferDrinkState_on_m09_nevermind(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Drinkwaiter_OfferDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Drinkwaiter_WaitForDrinkAnswerState_on_m09_nothanks(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Drinkwaiter_WaitForDrinkAnswerState_on_m09_yesplease(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Drinkwaiter_WaitForDrinkAnswerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_FindNextGuestState_enter(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_FindNextGuestState_destroy(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_FindNextGuestState_run(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_EnterIdle(ScriptState *pSS);
void M09_M09_Drinkwaiter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Drinkwaiter_PickUpPlate(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_PlaceTray(ScriptState *pSS);
f32 M09_M09_Drinkwaiter_root_run(ScriptState *pSS);
void M09_M09_Drinkwaiter_StaticImports(ScriptState *pSS);
void M09_M09_Drinkwaiter_Initialize(void);
void M09_M09_Drinkwaiter_UnpackResources(ScriptState *pSS);
void M09_M09_Drinkwaiter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Drinkwaiter_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M09_M09_Drinkwaiter_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M09_M09_Civilian_AdjustFinalPerceptionLevel_fc,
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
    &M09_M09_Civilian_PlayGestureAnimations_fc,
    &M09_M09_Civilian_PlayStandAnimation_fc,
    &M09_M09_Civilian_LookAtTargetUnlessFighting_fc,
    &M09_M09_Drinkwaiter_PickUpPlate_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M09_M09_Drinkwaiter_virtual_states[] = {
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
    &M09_M09_Civilian_WeddingGuestState,
    &M09_M09_Civilian_DrinkState,
    &M09_M09_Civilian_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
};
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_root_enter_fc = { M09_M09_Drinkwaiter_root_enter, sizeof(M09_M09_Drinkwaiter_root_enter_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_root_enter_Frame, unknown17), 0 };
static unsigned short M09_M09_Drinkwaiter_CallGuestForGlassState_enter_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_CallGuestForGlassState_enter_Frame, zmsg), SC_MEMBER_END(M09_M09_Drinkwaiter_CallGuestForGlassState_enter_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_CallGuestForGlassState_enter_fc = { M09_M09_Drinkwaiter_CallGuestForGlassState_enter, sizeof(M09_M09_Drinkwaiter_CallGuestForGlassState_enter_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_CallGuestForGlassState_enter_Frame, zmsg), M09_M09_Drinkwaiter_CallGuestForGlassState_enter_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_CallGuestForGlassState_destroy_fc = { M09_M09_Drinkwaiter_CallGuestForGlassState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_fc = { M09_M09_Drinkwaiter_WaitForEmptyGlassState_run, sizeof(M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_FetchEmptyGlassState_run_fc = { M09_M09_Drinkwaiter_FetchEmptyGlassState_run, sizeof(M09_M09_Drinkwaiter_FetchEmptyGlassState_run_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_FetchEmptyGlassState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_CarryTrayState_enter_fc = { M09_M09_Drinkwaiter_CarryTrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_CarryTrayState_destroy_fc = { M09_M09_Drinkwaiter_CarryTrayState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_PickUpTrayState_run_fc = { M09_M09_Drinkwaiter_PickUpTrayState_run, sizeof(M09_M09_Drinkwaiter_PickUpTrayState_run_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_PickUpTrayState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_RefillTrayState_run_fc = { M09_M09_Drinkwaiter_RefillTrayState_run, sizeof(M09_M09_Drinkwaiter_RefillTrayState_run_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_RefillTrayState_run_Frame, loopIndex), 0 };
static unsigned short M09_M09_Drinkwaiter_OfferDrinkState_enter_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_OfferDrinkState_enter_Frame, zmsg), SC_MEMBER_END(M09_M09_Drinkwaiter_OfferDrinkState_enter_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_OfferDrinkState_enter_fc = { M09_M09_Drinkwaiter_OfferDrinkState_enter, sizeof(M09_M09_Drinkwaiter_OfferDrinkState_enter_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_OfferDrinkState_enter_Frame, zmsg), M09_M09_Drinkwaiter_OfferDrinkState_enter_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_OfferDrinkState_destroy_fc = { M09_M09_Drinkwaiter_OfferDrinkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_fc = { M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run, sizeof(M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_Frame, unknown17), 0 };
static unsigned short M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_Frame, message), SC_MEMBER_END(M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_Frame, messageData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_fc = { M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run, sizeof(M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_Frame, turnResults), M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_FindNextGuestState_enter_fc = { M09_M09_Drinkwaiter_FindNextGuestState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_FindNextGuestState_destroy_fc = { M09_M09_Drinkwaiter_FindNextGuestState_destroy, sizeof(M09_M09_Drinkwaiter_FindNextGuestState_destroy_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_FindNextGuestState_destroy_Frame, geom), 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_FindNextGuestState_run_fc = { M09_M09_Drinkwaiter_FindNextGuestState_run, sizeof(M09_M09_Drinkwaiter_FindNextGuestState_run_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_FindNextGuestState_run_Frame, loopIndex), 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_EnterIdle_fc = { M09_M09_Drinkwaiter_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_PickUpPlate_fc = { M09_M09_Drinkwaiter_PickUpPlate, sizeof(M09_M09_Drinkwaiter_PickUpPlate_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_PickUpPlate_Frame, callResultFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_PlaceTray_fc = { M09_M09_Drinkwaiter_PlaceTray, sizeof(M09_M09_Drinkwaiter_PlaceTray_Frame), SC_LOCALS_SIZE(M09_M09_Drinkwaiter_PlaceTray_Frame, checkFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Drinkwaiter_root_run_fc = { M09_M09_Drinkwaiter_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_root = { &M09_M09_Drinkwaiter_root_run_fc, &M09_M09_Drinkwaiter_root_enter_fc, 0, 0, M09_M09_Drinkwaiter_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_CallGuestForGlassState = { &SuspendState_run_fc, &M09_M09_Drinkwaiter_CallGuestForGlassState_enter_fc, &M09_M09_Drinkwaiter_CallGuestForGlassState_destroy_fc, M09_M09_Drinkwaiter_CallGuestForGlassState_messages, M09_M09_Drinkwaiter_functions, 3, 7, &M09_M09_Drinkwaiter_CarryTrayState, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_WaitForEmptyGlassState = { &M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_fc, 0, 0, M09_M09_Drinkwaiter_WaitForEmptyGlassState_messages, M09_M09_Drinkwaiter_functions, 4, 7, &M09_M09_Drinkwaiter_CallGuestForGlassState, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_FetchEmptyGlassState = { &M09_M09_Drinkwaiter_FetchEmptyGlassState_run_fc, 0, 0, M09_M09_Drinkwaiter_CallGuestForGlassState_messages, M09_M09_Drinkwaiter_functions, 4, 7, &M09_M09_Drinkwaiter_CallGuestForGlassState, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_PickUpTrayState = { &M09_M09_Drinkwaiter_PickUpTrayState_run_fc, 0, 0, 0, M09_M09_Drinkwaiter_functions, 3, 7, &M09_M09_Drinkwaiter_CarryTrayState, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_RefillTrayState = { &M09_M09_Drinkwaiter_RefillTrayState_run_fc, 0, 0, 0, M09_M09_Drinkwaiter_functions, 3, 7, &M09_M09_Drinkwaiter_CarryTrayState, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_CarryTrayState = { &SuspendState_run_fc, &M09_M09_Drinkwaiter_CarryTrayState_enter_fc, &M09_M09_Drinkwaiter_CarryTrayState_destroy_fc, 0, M09_M09_Drinkwaiter_functions, 2, 7, &M09_M09_Drinkwaiter_root, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_OfferDrinkState = { &SuspendState_run_fc, &M09_M09_Drinkwaiter_OfferDrinkState_enter_fc, &M09_M09_Drinkwaiter_OfferDrinkState_destroy_fc, M09_M09_Drinkwaiter_OfferDrinkState_messages, M09_M09_Drinkwaiter_functions, 3, 7, &M09_M09_Drinkwaiter_CarryTrayState, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_WaitForDrinkAnswerState = { &M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_fc, 0, 0, M09_M09_Drinkwaiter_WaitForDrinkAnswerState_messages, M09_M09_Drinkwaiter_functions, 4, 7, &M09_M09_Drinkwaiter_OfferDrinkState, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_WalkToGuestWithDrinkState = { &M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_fc, 0, 0, M09_M09_Drinkwaiter_OfferDrinkState_messages, M09_M09_Drinkwaiter_functions, 4, 7, &M09_M09_Drinkwaiter_OfferDrinkState, 0 };
const STATECONTROLLER M09_M09_Drinkwaiter_FindNextGuestState = { &M09_M09_Drinkwaiter_FindNextGuestState_run_fc, &M09_M09_Drinkwaiter_FindNextGuestState_enter_fc, &M09_M09_Drinkwaiter_FindNextGuestState_destroy_fc, 0, M09_M09_Drinkwaiter_functions, 3, 7, &M09_M09_Drinkwaiter_CarryTrayState, 0 };
static const SCRIPTIMPORT M09_M09_Drinkwaiter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Drinkwaiter_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 guestAnswered : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M09_M09_Drinkwaiter_CallGuestForGlassState_Variables;
typedef char check_m09_m09_drinkwaiter_callguestforglassstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_CallGuestForGlassState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M09_M09_Drinkwaiter_WaitForEmptyGlassState_Variables;
typedef char check_m09_m09_drinkwaiter_waitforemptyglassstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_WaitForEmptyGlassState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M09_M09_Drinkwaiter_FetchEmptyGlassState_Variables;
typedef char check_m09_m09_drinkwaiter_fetchemptyglassstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_FetchEmptyGlassState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 guestAnswered : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M09_M09_Drinkwaiter_OfferDrinkState_Variables;
typedef char check_m09_m09_drinkwaiter_offerdrinkstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_OfferDrinkState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u8 answerFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
        };
    };
    u8 answerFlagsPad[3];
    u8 unknown4[56];
} M09_M09_Drinkwaiter_WaitForDrinkAnswerState_Variables;
typedef char check_m09_m09_drinkwaiter_waitfordrinkanswerstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Drinkwaiter_WaitForDrinkAnswerState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M09_M09_Drinkwaiter_CallGuestForGlassState_Variables callGuestForGlassState;
    M09_M09_Drinkwaiter_WaitForEmptyGlassState_Variables waitForEmptyGlassState;
    M09_M09_Drinkwaiter_FetchEmptyGlassState_Variables fetchEmptyGlassState;
    M09_M09_Drinkwaiter_OfferDrinkState_Variables offerDrinkState;
    M09_M09_Drinkwaiter_WaitForDrinkAnswerState_Variables waitForDrinkAnswerState;
    M09_M09_Civilian_StateVariables inherited;
} M09_M09_Drinkwaiter_StateVariables;

const SCRIPTCREATOR __ob_script_M09_M09_Drinkwaiter = {
    "M09_M09_Drinkwaiter",
    sizeof(M09_M09_Drinkwaiter_Variables),
    sizeof(M09_M09_Drinkwaiter_StateVariables),
    &M09_M09_Drinkwaiter_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Drinkwaiter_virtual_states,
    M09_M09_Drinkwaiter_ProcessMessage,
    M09_M09_Drinkwaiter_Initialize,
    M09_M09_Drinkwaiter_statics,
    M09_M09_Drinkwaiter_Imports,
    M09_M09_Drinkwaiter_StaticImports,
    M09_M09_Drinkwaiter_UnpackResources,
    M09_M09_Drinkwaiter_UnpackStaticResources,
    M09_M09_Drinkwaiter_properties
};



typedef union {
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    LocalVarEntry header;
} M09_M09_Drinkwaiter_root_enter_Children;

f32 M09_M09_Drinkwaiter_root_enter(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DrinkWaiterVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *defaultState;
        u8 pad_02C[0x2A0];
        s8 emptyCount;
        s8 drinksLeft;
        s8 maxDrinks;
        u8 pad_2CF[5];
        REF currentTray;
        REF trayA;
        u8 pad_2DC[0xC];
        REF currentTarget;
        REF extraTarget;
        u8 pad_2F0[4];
        REF levelControl;
        u8 pad_2F8[0xC];
        anim pickupPlateClip;
        anim putPlateClip;
        REF currentTrayList;
        REF trayAList;
        u8 pad_310[4];
        REF activeGlassList;
        REF initialGlassList;
    };
    struct RootEnterFrame {
        LocalVarEntry header;
        volatile FlagBits8 attachFlags;
    };
    struct AttachTrayArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF actor;
        REF tray;
    };
    typedef char check_dw_root_layout[(sizeof(void *) != 4 || (sizeof(struct DrinkWaiterVars) == 0x31C && sizeof(struct RootEnterFrame) == 0x18 && sizeof(struct AttachTrayArgs) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Drinkwaiter_root_enter_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Drinkwaiter_Variables *vars = pSS->m_pScriptVariables;
    struct RootEnterFrame *frame = (struct RootEnterFrame *)pFrame;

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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2: {
        s32 drinkCount;
        volatile struct AttachTrayArgs *attachArgs;
        vars->maxDrinks = 0;
        vars->activeGlassList = vars->initialGlassList;
        vars->drinksLeft = 0;
        vars->emptyCount = 0;
        vars->levelControl = 0;
        vars->currentTarget = 0;
        vars->drink = 0;
        vars->putPlateClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Put_Plate_100");
        vars->pickupPlateClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Pickup_plate_100");
        vars->levelControl = ScriptImports.Silevelcontrol__Getlevelcontrol();
        vars->currentTray = vars->trayA;
        vars->currentTrayList = vars->trayAList;
        drinkCount = ScriptImports.Zlist__Getcount(vars->trayAList);
        vars->maxDrinks = drinkCount;
        vars->drinksLeft = drinkCount;
        attachArgs = (volatile struct AttachTrayArgs *)pFrame->m_pNextVariables;
        attachArgs->actor = pSS->m_rThis;
        attachArgs->tray = vars->currentTray;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->attachFlags.b0 = ((const struct AttachTrayArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->idleState = &M09_M09_Drinkwaiter_FindNextGuestState;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Drinkwaiter_Imports(ScriptState *pSS) {
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->trayA, sizeof(pScriptVariables->trayA));
    SF.Input(&pScriptVariables->importedRef2DC, sizeof(pScriptVariables->importedRef2DC));
    SF.Input(&pScriptVariables->trayAList, sizeof(pScriptVariables->trayAList));
    SF.Input(&pScriptVariables->importedRef310, sizeof(pScriptVariables->importedRef310));
    SF.Input(&pScriptVariables->importedRef2D0, sizeof(pScriptVariables->importedRef2D0));
    SF.Input(&pScriptVariables->importedRef2F0, sizeof(pScriptVariables->importedRef2F0));
    SF.Input(&pScriptVariables->occupantList, sizeof(pScriptVariables->occupantList));
    SF.Input(&pScriptVariables->declinedDrinkList, sizeof(pScriptVariables->declinedDrinkList));
    SF.Input(&pScriptVariables->emptyGlassList, sizeof(pScriptVariables->emptyGlassList));
    SF.Input(&pScriptVariables->importedRef2E0, sizeof(pScriptVariables->importedRef2E0));
    SF.Input(&pScriptVariables->importedRef2E4, sizeof(pScriptVariables->importedRef2E4));
    SF.Input(&pScriptVariables->initialGlassList, sizeof(pScriptVariables->initialGlassList));
}

void M09_M09_Drinkwaiter_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    ScriptImports.Zlist__Add(((M09_M09_Drinkwaiter_Variables *)pSS->m_pScriptVariables)->occupantList, payload->object);
}

void M09_M09_Drinkwaiter_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    u32 currentTarget;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    ScriptImports.Zlist__Remove(pScriptVariables->occupantList, payload->object);
    currentTarget = pScriptVariables->currentTarget;
    if (currentTarget == payload->object) {
        SF.SendScriptCommand(currentTarget, MSG_m09_nevermind, NULL, pSS->m_rThis);
        pScriptVariables->currentTarget = 0;
        if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
            __ob_rt_call(pSS, frame, 0xB, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        }
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Drinkwaiter_on_m09_comegetemptyglass(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m09_comegetemptyglass_Payload *payload = pData;
    ScriptImports.Zlist__Add(((M09_M09_Drinkwaiter_Variables *)pSS->m_pScriptVariables)->emptyGlassList, payload->geom);
}

f32 M09_M09_Drinkwaiter_CallGuestForGlassState_enter(ScriptState *pSS) {
    typedef struct {
        u8 guestAnswered : 1;
        u8 : 7;
    } WaitForGuestState;
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT waitEvent;
        volatile REF sender;
    } WaitForGuestFrame;
    typedef char check_wait_for_guest_frame[(sizeof(void *) != 4 || sizeof(WaitForGuestFrame) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WaitForGuestFrame *frame = (WaitForGuestFrame *)pFrame;
    M09_M09_Drinkwaiter_Variables *variables = pSS->m_pScriptVariables;
    WaitForGuestState *state = pSS->m_pStateVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        state->guestAnswered = 0;
        frame->sender = pSS->m_rThis;
        frame->waitEvent.pData = (void *)&frame->sender;
        frame->waitEvent.zmsg = MSG_m09_waitforme;
        SF.SendScriptCommand(variables->currentTarget, frame->waitEvent.zmsg, frame->waitEvent.pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, variables->currentTarget);
        variables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Drinkwaiter_CallGuestForGlassState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;
    M09_M09_Drinkwaiter_CallGuestForGlassState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(*(u8 *)&pStateVariables->stateFlags & 1)) {
            SF.SendScriptCommand(pScriptVariables->currentTarget, MSG_m09_nevermind, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Drinkwaiter_CallGuestForGlassState_on_m09_nevermind(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Drinkwaiter_CallGuestForGlassState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_nevermind:
        M09_M09_Drinkwaiter_CallGuestForGlassState_on_m09_nevermind(pSS, msg, pData);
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

void M09_M09_Drinkwaiter_WaitForEmptyGlassState_on_m09_hereisemptyglass(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DrinkWaiterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, emptyCount)];
        u8 emptyCount;
        u8 pad_2CD[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTray) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, drinksLeft)];
        REF currentTray;
        u8 pad_2D8[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTarget) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, trayA)];
        REF currentTarget;
        u8 pad_2EC[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, declinedDrinkList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, drink)];
        REF servedList;
        u8 pad_2FC[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, emptyGlassList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, occupantList)];
        REF pickupQueue;
        u8 pad_304[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTrayList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, pickupPlateClip)];
        REF currentTrayList;
        u8 pad_30C[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, activeGlassList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, trayAList)];
        REF activeGlassList;
    };
    struct PickupStateVars {
        volatile FlagBits8 flags;
    };
    struct CivilianVars {
        u8 pad_000[SC_MEMBER_OFFSET(Alllevels_Civilian_Variables, gender)];
        s32 bladderState;
    };
    typedef char check_dw_empty_layout[(sizeof(void *) != 4 || (sizeof(struct DrinkWaiterVars) == 0x318 && sizeof(struct PickupStateVars) == 0x1 && sizeof(struct CivilianVars) == 0x290)) ? 1 : -1];

    struct DrinkWaiterVars *vars = (struct DrinkWaiterVars *)pSS->m_pScriptVariables;
    u16 callSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    struct PickupStateVars *state = (struct PickupStateVars *)pSS->m_pStateVariables;
    LocalVarEntry *frame;
    const REF *pGlass = (const REF *)pData;

    if (callSize != 0) {
        frame = SF.Alloc(callSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    ScriptImports.Item__Insertitemincontainer(*pGlass, vars->currentTray);
    ScriptImports.Zlist__Add(vars->currentTrayList, *pGlass);
    ScriptImports.Zlist__Remove(vars->activeGlassList, *pGlass);
    vars->emptyCount++;
    ScriptImports.Zlist__Remove(vars->pickupQueue, vars->currentTarget);
    ScriptImports.Zlist__Remove(vars->servedList, vars->currentTarget);
    state->flags.b0 = 1;
    if (!M09_M09_Civilian_savedWalkingToToilet) {
        ScriptState *civ = SF.GetAlienScriptState(
            SF.FindScriptStateByRef(vars->currentTarget, "alllevels.civilian"));
        if (civ == NULL) {
            SF.Sleep(-2.0f);
            return;
        }
        if (((const struct CivilianVars *)civ->m_pScriptVariables)->bladderState == 0) {
            SF.SendCommand(vars->currentTarget, MSG_m09_youshouldtakeapiss, NULL, pSS->m_rThis);
        }
    }
    __ob_rt_call(pSS, frame, 9, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (callSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Drinkwaiter_WaitForEmptyGlassState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_hereisemptyglass:
        M09_M09_Drinkwaiter_WaitForEmptyGlassState_on_m09_hereisemptyglass(pSS, msg, pData);
        return;
    }
    M09_M09_Drinkwaiter_CallGuestForGlassState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M09_M09_Drinkwaiter_WaitForEmptyGlassState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_Frame *frame;
    const volatile M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
    u16 inputSize;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_Frame *)pFrame;
    vframe = (const volatile M09_M09_Drinkwaiter_WaitForEmptyGlassState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        frame->loopIndex = 0;
    case 2:
    case 5:
loop_check:
        if ((s8)vframe->loopIndex < 5) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 6:
        SF.SendScriptCommand(pScriptVariables->currentTarget, MSG_m09_nevermind, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        ScriptImports.Zlist__Remove(pScriptVariables->emptyGlassList, pScriptVariables->currentTarget);
        ScriptImports.Zlist__Add(pScriptVariables->emptyGlassList, pScriptVariables->currentTarget);
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 8, virtualFunction);
        return SC_CONTINUE;
    case 3:
    case 4:
        frame->loopIndex = vframe->loopIndex + 1;
        if (!__ob_rt_check_timeout(pSS, 5)) {
            goto loop_check;
        }
        return 0.0f;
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Drinkwaiter_FetchEmptyGlassState_run_Children;

f32 M09_M09_Drinkwaiter_FetchEmptyGlassState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DrinkWaiterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, emptyCount)];
        u8 emptyCount;
        u8 pad_2CD[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTray) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, drinksLeft)];
        REF currentTray;
        u8 pad_2D8[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTarget) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, trayA)];
        REF currentTarget;
        u8 pad_2EC[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, emptyGlassList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, drink)];
        REF pickupQueue;
        u8 pad_304[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTrayList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, pickupPlateClip)];
        REF currentTrayList;
        u8 pad_30C[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, activeGlassList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, trayAList)];
        REF activeGlassList;
    };
    struct PickupStateVars {
        volatile FlagBits8 flags;
    };
    struct PickupGlassFrame {
        LocalVarEntry header;
        volatile FlagBits8 actionFlags;
        u8 pad_15[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_FetchEmptyGlassState_run_Frame, civilianScript) - (SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_FetchEmptyGlassState_run_Frame, frameFlags) + 1)];
        volatile REF civilianScript;
        SC_POINTER_TYPED_WORD(void *volatile) looseMoveResult;
        SC_POINTER_TYPED_WORD(void *volatile) heldMoveResult;
    };
    struct MoveToTargetArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct LookAtTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        volatile uptr target;
    };
    struct CheckPickupArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF target;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char check_dw_s4_layout[(sizeof(void *) != 4 || (sizeof(struct DrinkWaiterVars) == 0x318 && sizeof(struct PickupStateVars) == 0x1 && sizeof(struct PickupGlassFrame) == 0x24 && sizeof(struct MoveToTargetArgs) == 0x24 && sizeof(struct LookAtTargetArgs) == 0x20 && sizeof(struct CheckPickupArgs) == 0x1C && sizeof(struct PickupItemArgs) == 0x20 && sizeof(struct StateChangeArgs) == 0x20)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Drinkwaiter_FetchEmptyGlassState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct DrinkWaiterVars *vars = (struct DrinkWaiterVars *)pSS->m_pScriptVariables;
    struct PickupStateVars *state = (struct PickupStateVars *)pSS->m_pStateVariables;
    struct PickupGlassFrame *frame = (struct PickupGlassFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        frame->civilianScript = SF.FindScriptStateByRef(vars->currentTarget, "m09.m09_civilian");
        if (frame->civilianScript == 0) {
            volatile struct MoveToTargetArgs *moveArgs;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
            moveArgs = (volatile struct MoveToTargetArgs *)pFrame->m_pNextVariables;
            moveArgs->target = vars->currentTarget;
            moveArgs->callback = NULL;
            moveArgs->moveFlags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2: {
            struct MoveToTargetArgs *moveArgs = (struct MoveToTargetArgs *)pFrame->m_pNextVariables;
            struct LookAtTargetArgs *lookArgs = (struct LookAtTargetArgs *)moveArgs;
            frame->looseMoveResult = moveArgs->result;
            lookArgs->target = vars->currentTarget;
            lookArgs->flags.b0 = 0;
            ((struct LookAtTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 3: {
            struct LookAtTargetArgs *lookArgs = (struct LookAtTargetArgs *)pFrame->m_pNextVariables;
            frame->actionFlags.b0 = lookArgs->result.b0;
            ((struct CheckPickupArgs *)lookArgs)->target = vars->currentTarget;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithRightHand_fc);
            return SC_CONTINUE;
        }
        case 4: {
            volatile struct PickupItemArgs *pickupArgs;
            frame->actionFlags.b1 = ((const struct CheckPickupArgs *)pFrame->m_pNextVariables)->result.b0;
            if (!frame->actionFlags.b1) {
                __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
                return SC_CONTINUE;
            }
        case 5:
            pickupArgs = (volatile struct PickupItemArgs *)pFrame->m_pNextVariables;
            pickupArgs->actor = pSS->m_rThis;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            pickupArgs->item = vars->currentTarget;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_DetachItemFromRightHand_fc);
            return SC_CONTINUE;
        }
        case 6:
            frame->actionFlags.b2 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
            ScriptImports.Item__Insertitemincontainer(vars->currentTarget, vars->currentTray);
            ScriptImports.Zlist__Add(vars->currentTrayList, vars->currentTarget);
            ScriptImports.Zlist__Remove(vars->activeGlassList, vars->currentTarget);
            vars->emptyCount++;
            ScriptImports.Zlist__Remove(vars->pickupQueue, vars->currentTarget);
            pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
            state->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    case 7: {
        volatile struct MoveToTargetArgs *moveArgs;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
        moveArgs = (volatile struct MoveToTargetArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->currentTarget;
        moveArgs->callback = NULL;
        moveArgs->moveFlags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 8: {
        struct MoveToTargetArgs *moveArgs = (struct MoveToTargetArgs *)pFrame->m_pNextVariables;
        struct LookAtTargetArgs *lookArgs = (struct LookAtTargetArgs *)moveArgs;
        frame->heldMoveResult = moveArgs->result;
        lookArgs->target = vars->currentTarget;
        lookArgs->flags.b0 = 0;
        ((struct LookAtTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 9:
        frame->actionFlags.b3 = ((const struct LookAtTargetArgs *)pFrame->m_pNextVariables)->result.b0;
        SF.SendCommand(vars->currentTarget, MSG_m09_heretopickupemptyglass, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M09_M09_Drinkwaiter_WaitForEmptyGlassState;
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

typedef union {
    M09_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Drinkwaiter_CarryTrayState_enter_Children;

f32 M09_M09_Drinkwaiter_CarryTrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Drinkwaiter_CarryTrayState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Drinkwaiter_CarryTrayState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != pScriptVariables->currentTray) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Drinkwaiter_PickUpTrayState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Drinkwaiter_CarryTrayState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        if ((u32)pScriptVariables->perception.level >= eInterestlevel_Suspicious) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M09_M09_Drinkwaiter_PickUpPlate_Frame M09_M09_Drinkwaiter_PickUpPlate;
} M09_M09_Drinkwaiter_PickUpTrayState_run_Children;

f32 M09_M09_Drinkwaiter_PickUpTrayState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Drinkwaiter_PickUpTrayState_run_Frame *frame;
    volatile M09_M09_Drinkwaiter_PickUpTrayState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Drinkwaiter_PickUpTrayState_run_Children);
    u16 inputSize;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Drinkwaiter_PickUpTrayState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Drinkwaiter_PickUpTrayState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
        {
            const M09_M09_Drinkwaiter_Variables *variables = pScriptVariables;
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            arguments->target = variables->currentTray;
            arguments->followUp = NULL;
            arguments->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->currentTray;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnFlags = (vframe->turnFlags & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M09_M09_Drinkwaiter_PickUpPlate_Frame *)pFrame->m_pNextVariables)->tray = pScriptVariables->currentTray;
        __ob_rt_call(pSS, pFrame, 4, &M09_M09_Drinkwaiter_PickUpPlate_fc);
        return SC_CONTINUE;
    case 4:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 5, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M09_M09_Drinkwaiter_PickUpPlate_Frame M09_M09_Drinkwaiter_PickUpPlate;
    M09_M09_Drinkwaiter_PlaceTray_Frame M09_M09_Drinkwaiter_PlaceTray;
} M09_M09_Drinkwaiter_RefillTrayState_run_Children;

f32 M09_M09_Drinkwaiter_RefillTrayState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DrinkWaiterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, emptyCount)];
        s8 emptyCount;
        u8 drinksLeft;
        u8 maxDrinks;
        u8 pad_2CF[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTray) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, unknown2CF)];
        REF currentTray;
        REF trayA;
        REF trayB;
        REF trayASpot;
        REF trayBSpot;
        u8 pad_2E8[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, importedRef2F0) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTarget)];
        REF refillSpot;
        u8 pad_2F4[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, declinedDrinkList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, levelControl)];
        REF servedList;
        u8 pad_2FC[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTrayList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, occupantList)];
        REF currentTrayList;
        REF trayAList;
        REF trayBList;
    };
    struct RefillTrayFrame {
        LocalVarEntry header;
        volatile u8 loopIndex;
        volatile u8 glassCount;
        u8 pad_16[2];
        volatile REF glassRef;
        SC_POINTER_TYPED_WORD(void *)moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlaceTrayArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15[3];
        REF tray;
        REF placeSpot;
    };
    struct PickupTrayArgs {
        LocalVarEntry header;
        REF tray;
    };
    typedef char check_dw_s6_layout[(sizeof(void *) != 4 || (sizeof(struct DrinkWaiterVars) == 0x314 && sizeof(struct RefillTrayFrame) == 0x20 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PlaceTrayArgs) == 0x20 && sizeof(struct PickupTrayArgs) == 0x18)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Drinkwaiter_RefillTrayState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct DrinkWaiterVars *vars = (struct DrinkWaiterVars *)pSS->m_pScriptVariables;
    struct RefillTrayFrame *frame = (struct RefillTrayFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        volatile struct MoveToSpotArgs *moveArgs;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
        moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->spot = vars->refillSpot;
        moveArgs->callback = NULL;
        moveArgs->moveFlags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct MoveToSpotArgs *moveArgs = (struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        volatile struct PlaceTrayArgs *placeArgs = (volatile struct PlaceTrayArgs *)moveArgs;
        REF tray = vars->currentTray;
        frame->moveResult = moveArgs->result;
        if (tray == vars->trayA) {
            placeArgs->tray = tray;
            placeArgs->placeSpot = vars->trayASpot;
            placeArgs->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &M09_M09_Drinkwaiter_PlaceTray_fc);
            return SC_CONTINUE;
        case 3:;
        } else {
            placeArgs->tray = tray;
            placeArgs->placeSpot = vars->trayBSpot;
            placeArgs->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &M09_M09_Drinkwaiter_PlaceTray_fc);
            return SC_CONTINUE;
        case 4:;
        }
        frame->glassCount = (u8)ScriptImports.Zlist__Getcount(vars->currentTrayList);
        frame->loopIndex = 0;
    }
    case 5:
    case 6:
refill_loop:
        if ((s8)frame->loopIndex < (s8)frame->glassCount) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            frame->glassRef = ScriptImports.Zlist__Getref(vars->currentTrayList, (s8)frame->loopIndex);
            ScriptImports.Zhm3Actor__Restoreitembites(pSS->m_rThis, frame->glassRef, 0);
            frame->loopIndex++;
            goto refill_loop;
        }
    case 8:
        ScriptImports.Zlist__Clear(vars->servedList);
        vars->emptyCount = 0;
        vars->drinksLeft = vars->maxDrinks;
        if (vars->currentTray == vars->trayA) {
            vars->currentTray = vars->trayB;
            vars->currentTrayList = vars->trayBList;
        } else {
            vars->currentTray = vars->trayA;
            vars->currentTrayList = vars->trayAList;
        }
        ((struct PickupTrayArgs *)pFrame->m_pNextVariables)->tray = vars->currentTray;
        __ob_rt_call(pSS, pFrame, 9, &M09_M09_Drinkwaiter_PickUpPlate_fc);
        return SC_CONTINUE;
    case 9:
        __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M09_M09_Drinkwaiter_OfferDrinkState_enter(ScriptState *pSS) {
    typedef struct {
        u8 guestAnswered : 1;
        u8 : 7;
    } WaitForGuestState;
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT waitEvent;
        volatile REF sender;
    } WaitForGuestFrame;
    typedef char check_wait_for_guest_frame[(sizeof(void *) != 4 || sizeof(WaitForGuestFrame) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WaitForGuestFrame *frame = (WaitForGuestFrame *)pFrame;
    M09_M09_Drinkwaiter_Variables *variables = pSS->m_pScriptVariables;
    WaitForGuestState *state = pSS->m_pStateVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        state->guestAnswered = 0;
        frame->sender = pSS->m_rThis;
        frame->waitEvent.pData = (void *)&frame->sender;
        frame->waitEvent.zmsg = MSG_m09_waitforme;
        SF.SendScriptCommand(variables->currentTarget, frame->waitEvent.zmsg, frame->waitEvent.pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, variables->currentTarget);
        variables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Drinkwaiter_OfferDrinkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;
    M09_M09_Drinkwaiter_OfferDrinkState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(*(u8 *)&pStateVariables->stateFlags & 1)) {
            SF.SendScriptCommand(pScriptVariables->currentTarget, MSG_m09_nevermind, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Drinkwaiter_OfferDrinkState_on_m09_nevermind(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Drinkwaiter_OfferDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_nevermind:
        M09_M09_Drinkwaiter_OfferDrinkState_on_m09_nevermind(pSS, msg, pData);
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

void M09_M09_Drinkwaiter_WaitForDrinkAnswerState_on_m09_nothanks(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Drinkwaiter_Variables *pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Drinkwaiter_WaitForDrinkAnswerState_Variables *pStateVariables = pSS->m_pStateVariables;

    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    ScriptImports.Zlist__Add(pScriptVariables->declinedDrinkList, pScriptVariables->currentTarget);
    pStateVariables->answerFlags |= 1;
    __ob_rt_call(pSS, frame, 0xA, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Drinkwaiter_WaitForDrinkAnswerState_on_m09_yesplease(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Drinkwaiter_Variables *pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Drinkwaiter_WaitForDrinkAnswerState_Variables *pStateVariables = pSS->m_pStateVariables;

    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    ScriptImports.Item__Removeitemfromcontainer(pScriptVariables->drink, pScriptVariables->currentTray);
    ScriptImports.Zlist__Remove(pScriptVariables->currentTrayList, pScriptVariables->drink);
    ScriptImports.Zlist__Add(pScriptVariables->activeGlassList, pScriptVariables->drink);
    pScriptVariables->drinksLeft--;
    ScriptImports.Zlist__Add(pScriptVariables->declinedDrinkList, pScriptVariables->currentTarget);
    SF.SendCommand(pScriptVariables->currentTarget, MSG_m09_takethedrink, NULL, pSS->m_rThis);
    pStateVariables->answerFlags |= 1;
    __ob_rt_call(pSS, frame, 9, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Drinkwaiter_WaitForDrinkAnswerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_yesplease:
        M09_M09_Drinkwaiter_WaitForDrinkAnswerState_on_m09_yesplease(pSS, MSG_m09_yesplease, pData);
        return;
    case MSG_m09_nothanks:
        M09_M09_Drinkwaiter_WaitForDrinkAnswerState_on_m09_nothanks(pSS, MSG_m09_nothanks, pData);
        return;
    }
    M09_M09_Drinkwaiter_OfferDrinkState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_Frame *frame;
    const volatile M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
    u16 inputSize;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_Frame *)pFrame;
    vframe = (const volatile M09_M09_Drinkwaiter_WaitForDrinkAnswerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        frame->loopIndex = 0;
    case 2:
    case 5:
loop_check:
        if ((s8)vframe->loopIndex < 5) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 6:
        SF.SendScriptCommand(pScriptVariables->currentTarget, MSG_m09_nevermind, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 8, virtualFunction);
        return SC_CONTINUE;
    case 3:
    case 4:
        frame->loopIndex = vframe->loopIndex + 1;
        if (!__ob_rt_check_timeout(pSS, 5)) {
            goto loop_check;
        }
        return 0.0f;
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_Children;

f32 M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run(ScriptState *pSS) {
    typedef struct {
        REF sender;
        REF drink;
    } DrinkOffer;
    typedef struct {
        LocalVarEntry header;
        u8 turnResults;
        s8 drinkIndex;
        REF candidate;
        u16 message;
        void *messageData;
        DrinkOffer offer;
        ScriptArgumentWord approachResult;
    } OfferFrame;
    typedef char check_offer_frame[(sizeof(void *) != 4 || sizeof(OfferFrame) == 0x30) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 unknown[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef char check_approach_arguments[(sizeof(void *) != 4 || sizeof(ApproachArguments) == 0x24) ? 1 : -1];
    enum { Turned = 1 };
    LocalVarEntry *pFrame;
    volatile OfferFrame *frame;
    M09_M09_Drinkwaiter_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile OfferFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Drinkwaiter_WalkToGuestWithDrinkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = variables->currentTarget;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->approachResult = ((ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = variables->currentTarget;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile OfferFrame *)pFrame)->turnResults = (((OfferFrame *)pFrame)->turnResults & ~Turned) |
            (((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->result);
        variables->drink = 0;
        frame->drinkIndex = 0;
    case 4:
    case 5:
nextDrink:
        if (frame->drinkIndex < ScriptImports.Zlist__Getcount(variables->currentTrayList)) {
            if (!__ob_rt_check_timeout(pSS, 6)) {
            case 6:
                frame->candidate = ScriptImports.Zlist__Getref(variables->currentTrayList, frame->drinkIndex);
                if (ScriptImports.Zhm3Actor__Getitemnumbites(pSS->m_rThis, frame->candidate) > 0) {
                    variables->drink = frame->candidate;
                case 7:
offerDrink:
                    frame->offer.sender = pSS->m_rThis;
                    frame->offer.drink = variables->drink;
                    frame->messageData = (void *)&frame->offer;
                    frame->message = MSG_m09_drinkoffer;
                    SF.SendCommand(variables->currentTarget, frame->message, frame->messageData, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 8)) {
                        return 0.0f;
                    }
                case 8:
                    ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Drinkwaiter_WaitForDrinkAnswerState;
                    __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
                    return SC_CONTINUE;
                } else {
                    frame->drinkIndex++;
                    goto nextDrink;
                }
            }
            return 0.0f;
        }
        goto offerDrink;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 9:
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

f32 M09_M09_Drinkwaiter_FindNextGuestState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Drinkwaiter_FindNextGuestState;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Drinkwaiter_FindNextGuestState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Drinkwaiter_FindNextGuestState_destroy_Frame *frame;
    const volatile M09_M09_Drinkwaiter_FindNextGuestState_destroy_Frame *vframe;
    ScriptState *alien;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Drinkwaiter_FindNextGuestState_destroy_Frame *)pFrame;
    vframe = (const volatile M09_M09_Drinkwaiter_FindNextGuestState_destroy_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->levelControlScript = SF.FindScriptStateByRef(pScriptVariables->levelControl, "m09.m09_levelcontrol");
        alien = SF.GetAlienScriptState(vframe->levelControlScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        frame->geom = ((M09_M09_Levelcontrol_Variables *)alien->m_pScriptVariables)->secondWeddingTarget;
        if (ScriptImports.Zlist__Contains(pScriptVariables->declinedDrinkList, vframe->geom) == 0) {
            break;
        }
        ScriptImports.Zlist__Remove(pScriptVariables->declinedDrinkList, vframe->geom);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Drinkwaiter_FindNextGuestState_run_Children;

f32 M09_M09_Drinkwaiter_FindNextGuestState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DrinkWaiterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, emptyCount)];
        s8 emptyCount;
        s8 drinksLeft;
        s8 maxDrinks;
        u8 pad_2CF;
        REF idleSpot;
        u8 pad_2D4[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTarget) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTray)];
        REF currentTarget;
        u8 pad_2EC[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, declinedDrinkList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, drink)];
        REF servedList;
        REF guestList;
        REF pickupQueue;
        u8 pad_304[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, currentTrayList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, pickupPlateClip)];
        REF currentTrayList;
        u8 pad_30C[SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, activeGlassList) - SC_MEMBER_OFFSET(M09_M09_Drinkwaiter_Variables, trayAList)];
        REF activeGlassList;
    };
    struct WaiterDispatchFrame {
        LocalVarEntry header;
        volatile u8 loopIndex;
        volatile u8 guestCount;
        u8 pad_16[2];
        volatile REF guestRef;
        volatile REF glassOwner;
        volatile REF glassRef;
        volatile s32 moveResult;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct WaitIdleArgs {
        LocalVarEntry header;
        sptr mode;
    };
    typedef char check_dw_s10_layout[(sizeof(void *) != 4 || (sizeof(struct DrinkWaiterVars) == 0x318 && sizeof(struct WaiterDispatchFrame) == 0x28 && sizeof(struct StateChangeArgs) == 0x20 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct WaitIdleArgs) == 0x18)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Drinkwaiter_FindNextGuestState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct DrinkWaiterVars *vars = (struct DrinkWaiterVars *)pSS->m_pScriptVariables;
    struct WaiterDispatchFrame *frame = (struct WaiterDispatchFrame *)pFrame;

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
        if (ScriptImports.Zlist__Getcount(vars->pickupQueue) > 0) {
            vars->currentTarget = ScriptImports.Zlist__Getref(vars->pickupQueue, 0);
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M09_M09_Drinkwaiter_FetchEmptyGlassState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (vars->drinksLeft > 0) {
            frame->guestCount = (u8)ScriptImports.Zlist__Getcount(vars->guestList);
            frame->loopIndex = 0;
        case 3:
        case 4:
guest_loop:
            if ((s8)frame->loopIndex < (s8)frame->guestCount) {
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                frame->guestRef = ScriptImports.Zlist__Getref(vars->guestList, (s8)frame->loopIndex);
                if (ScriptImports.Zlist__Contains(vars->servedList, frame->guestRef) == 0) {
                    vars->currentTarget = frame->guestRef;
                    ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M09_M09_Drinkwaiter_WalkToGuestWithDrinkState;
                    __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
                    return SC_CONTINUE;
                }
            case 6:
                frame->loopIndex++;
                goto guest_loop;
            }
        case 7:;
        } else if (vars->emptyCount == vars->maxDrinks &&
            ScriptImports.Zlist__Getcount(vars->currentTrayList) == vars->maxDrinks) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M09_M09_Drinkwaiter_RefillTrayState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 8:
        frame->loopIndex = 0;
    case 9:
    case 10:
glass_loop:
        if ((s8)frame->loopIndex < ScriptImports.Zlist__Getcount(vars->activeGlassList)) {
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
        case 11:
            frame->glassRef = ScriptImports.Zlist__Getref(vars->activeGlassList, (s8)frame->loopIndex);
            frame->glassOwner = ScriptImports.Item__Getowner(frame->glassRef);
            if (frame->glassOwner == 0) {
                ScriptImports.Zlist__Add(vars->pickupQueue, frame->glassRef);
                vars->currentTarget = frame->glassRef;
                ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M09_M09_Drinkwaiter_FetchEmptyGlassState;
                __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 12:
            frame->loopIndex++;
            goto glass_loop;
        }
    case 13: {
        volatile struct MoveToSpotArgs *moveArgs =
            (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->spot = vars->idleSpot;
        moveArgs->callback = NULL;
        moveArgs->moveFlags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 14: {
        struct MoveToSpotArgs *moveArgs = (struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        frame->moveResult = moveArgs->result;
        ((struct WaitIdleArgs *)moveArgs)->mode = 0;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    }
    case 2:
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
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Drinkwaiter_EnterIdle_Children;

f32 M09_M09_Drinkwaiter_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Drinkwaiter_EnterIdle_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Drinkwaiter_EnterIdle_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != pScriptVariables->currentTray) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Drinkwaiter_PickUpTrayState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armed_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Drinkwaiter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M09_M09_Drinkwaiter_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m09_comegetemptyglass:
        M09_M09_Drinkwaiter_on_m09_comegetemptyglass(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M09_M09_Drinkwaiter_on_checkinsideleave(pSS, msg, pData);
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
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M09_M09_Drinkwaiter_PickUpPlate_Children;

f32 M09_M09_Drinkwaiter_PickUpPlate(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *next2;
    Alllevels_Human_AttachItemToLeftHand_Frame *next3;
    LocalVarEntry *pFrame;
    M09_M09_Drinkwaiter_PickUpPlate_Frame *frame;
    const volatile M09_M09_Drinkwaiter_PickUpPlate_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Drinkwaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Drinkwaiter_PickUpPlate_Frame *)pFrame;
    vframe = (const volatile M09_M09_Drinkwaiter_PickUpPlate_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(M09_M09_Drinkwaiter_PickUpPlate_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Drinkwaiter_PickUpPlate_Children);
        pFrame->m_lExitFunctionIndex = 5;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pickupPlateClip, eMeta_PICKUP);
        if (vframe->metakeyframenr == -1) {
            frame->metakeyframenr = 0xE;
        }
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pickupPlateClip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        next3 = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next3->actor = pSS->m_rThis;
        next3->item = vframe->tray;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        frame->callResultFlags = (frame->callResultFlags & ~1) | (next->frameFlags & 1);
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pickupPlateClip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Drinkwaiter_PlaceTray_Children;

f32 M09_M09_Drinkwaiter_PlaceTray(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DrinkWaiterVars {
        u8 pad_000[0x306];
        anim putPlateClip;
    };
    struct PlaceTrayFrame {
        LocalVarEntry header;
        volatile FlagBits8 alignFlags;
        u8 pad_15[3];
        volatile REF tray;
        volatile REF placeSpot;
        volatile FlagBits8 stepFlags;
        u8 pad_21[3];
        volatile REF placedTray;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct DetachTrayArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF actor;
        REF tray;
    };
    typedef char check_dw_place_layout[(sizeof(void *) != 4 || (sizeof(struct DrinkWaiterVars) == 0x308 && sizeof(struct PlaceTrayFrame) == 0x28 && sizeof(struct LookAtArgs) == 0x20 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct DetachTrayArgs) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Drinkwaiter_PlaceTray_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Drinkwaiter_Variables *vars = pSS->m_pScriptVariables;
    struct PlaceTrayFrame *frame = (struct PlaceTrayFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = 5;
    case 1: {
        REF spot;
        volatile struct LookAtArgs *lookArgs;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        pSS->m_Flags &= (u16)~1;
        spot = frame->placeSpot;
        lookArgs = (volatile struct LookAtArgs *)pFrame->m_pNextVariables;
        lookArgs->target = spot;
        lookArgs->flags.b0 = 0;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlayAnimArgs *animArgs;
        frame->stepFlags.b0 = ((const struct LookAtArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->putPlateClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct DetachTrayArgs *detachArgs =
            (volatile struct DetachTrayArgs *)pFrame->m_pNextVariables;
        detachArgs->actor = pSS->m_rThis;
        detachArgs->tray = frame->tray;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->stepFlags.b1 = ((const struct DetachTrayArgs *)pFrame->m_pNextVariables)->result.b0;
        frame->placedTray = frame->tray;
        if (frame->alignFlags.b0) {
            ScriptImports.Zgeom__Copyobjectposdir(frame->placedTray, frame->placeSpot);
        } else {
            ScriptImports.Zgeom__Copyobjectpos(frame->placedTray, frame->placeSpot);
        }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Drinkwaiter_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M09_M09_Drinkwaiter_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Drinkwaiter_root_enter_fc);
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

void M09_M09_Drinkwaiter_StaticImports(ScriptState *pSS) {
}

void M09_M09_Drinkwaiter_Initialize(void) {
}

void M09_M09_Drinkwaiter_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Drinkwaiter_UnpackStaticResources(ScriptState *pSS) {
}
