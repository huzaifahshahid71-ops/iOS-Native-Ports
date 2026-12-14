#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "payloads.h"
#include "module-support.h"

#define M03_M03_OPERATOURGUIDE_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 guideFlags; \
        struct { \
            u8 hitmanInside : 1; \
            u8 flag2DC_1 : 1; \
            u8 : 6; \
            s8 deadTourists; \
            s8 followingTourists; \
            u8 : 8; \
        }; \
    }; \
    u16 stopIndex; \
    s16 stopCount; \
    REF tourTarget; \
    s32 watchedArea; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state3NextState; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state5NextState; \
    REF importedRef2F4; \
    REF waitingPoint; \
    REF tourists; \
    REF stops; \
    anim pointDirectionAnim; \
    anim touristGuidePointAnim; \
    anim guideStandClip; \
    u8 unknown30A[2];

typedef struct {
    M03_M03_OPERATOURGUIDE_VARIABLES
} M03_M03_Operatourguide_Variables;
typedef char check_m03_m03_operatourguide_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_Variables) == 0x30c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Operatourguide_FaceHitman_Frame;
typedef char check_m03_m03_operatourguide_facehitman_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_FaceHitman_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M03_M03_Operatourguide_SayCantFindSomething_Frame;
typedef char check_m03_m03_operatourguide_saycantfindsomething_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_SayCantFindSomething_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 speechIndex;
    s8 spokenStop;
    u8 unknown16;
    u8 unknown17;
} M03_M03_Operatourguide_SayTourSpeech_Frame;
typedef char check_m03_m03_operatourguide_saytourspeech_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_SayTourSpeech_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF stop;
} M03_M03_Operatourguide_StartTourState_F204_Frame;
typedef char check_m03_m03_operatourguide_starttourstate_f204_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_StartTourState_F204_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M03_M03_Operatourguide_StartTourState_F205_Frame;
typedef char check_m03_m03_operatourguide_starttourstate_f205_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_StartTourState_F205_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 greetingChoice;
} M03_M03_Operatourguide_StartTourState_F206_Frame;
typedef char check_m03_m03_operatourguide_starttourstate_f206_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_StartTourState_F206_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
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
    v3 targetPosition;
    u32 targetCopy;
} M03_M03_Operatourguide_WalkToTourStopState_F207_Frame;
typedef char check_m03_m03_operatourguide_walktotourstopstate_f207_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_WalkToTourStopState_F207_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Operatourguide_WalkToTourStopState_run_Frame;
typedef char check_m03_m03_operatourguide_walktotourstopstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_WalkToTourStopState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 meetingResult;
    s32 waitingResult;
} M03_M03_Operatourguide_TellTouristsToWaitState_run_Frame;
typedef char check_m03_m03_operatourguide_telltouriststowaitstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_TellTouristsToWaitState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[3];
    s32 walkResult;
} M03_M03_Operatourguide_SendTouristsToLobbyState_run_Frame;
typedef char check_m03_m03_operatourguide_sendtouriststolobbystate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_SendTouristsToLobbyState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 reachedStop : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF destination;
    s32 pathResult;
} M03_M03_Operatourguide_NextTourPointState_run_Frame;
typedef char check_m03_m03_operatourguide_nexttourpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_NextTourPointState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopCount;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Operatourguide_GiveTourSpeechState_run_Frame;
typedef char check_m03_m03_operatourguide_givetourspeechstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operatourguide_GiveTourSpeechState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForMovementToFinish_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_WarnAboutTrespassing_fc;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
extern const STATECONTROLLER Alllevels_Civilian_IdleState;
extern const STATECONTROLLER Alllevels_Civilian_PerceptionReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPoster_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedThreat_fc;
extern const STATECONTROLLER Alllevels_Civilian_ThreatReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToBodyFound_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskHitmanState;
extern const STATECONTROLLER Alllevels_Guard_WalkToBodyToBagState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_FinishQuartersTask_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_DenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetupFriskOperation_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskSearchState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Guard_KeyholeReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RespondToTrespassingHitman_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PutAwaySecurityDevice_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToVisibleBody_fc;
extern const STATECONTROLLER Alllevels_Guard_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_MoveToWarnedActor_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_OnFriskWeaponWaitFailed_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PlayFriskOkAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StartFrisk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RecoverFromUnconsciousness_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleFriskFailure_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_AfterFriskTurn_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakAttackingPain_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakTrespassWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskOk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ShouldDenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskStart_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpProjectileWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskConfiscate_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWontStandStillWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StoreConfiscatedWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportDeadBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportCorpseVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToDroppedWeapon_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Guard;
extern const STATECONTROLLER Alllevels_Guard_root;
extern const STATECONTROLLER Alllevels_Guard_StoreHeldWeaponState;
extern const STATECONTROLLER Alllevels_Guard_DeliverItemToStorageState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomFriendlyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetReactionLevels_fc;
extern const STATECONTROLLER Alllevels_Guard_NotorietyResponseState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleSurrenderWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HolsterWeaponBeforeMovingToHide_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SearchAroundCovers_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAngryMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomHappyMood_fc;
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
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M03_M03_Operatourguide_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SendTouristsBackToLobby_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_root_run_fc;
const STATECONTROLLER M03_M03_Operatourguide_root;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_run_fc;
const STATECONTROLLER M03_M03_Operatourguide_StartTourState;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_BeginTourState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_BeginTourState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_F204_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_WalkToTourStopState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_WalkToTourStopState_run_fc;
const STATECONTROLLER M03_M03_Operatourguide_WalkToTourStopState;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_TellTouristsToWaitState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_TellTouristsToWaitState_run_fc;
const STATECONTROLLER M03_M03_Operatourguide_TellTouristsToWaitState;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SendTouristsToLobbyState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SendTouristsToLobbyState_run_fc;
const STATECONTROLLER M03_M03_Operatourguide_SendTouristsToLobbyState;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_EndTourWhenStopsDone_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SayCantFindSomething_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SayTourSpeech_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_F205_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_F206_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_NextTourPointState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_NextTourPointState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_NextTourPointState_run_fc;
const STATECONTROLLER M03_M03_Operatourguide_NextTourPointState;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_BeginTourState_run_fc;
const STATECONTROLLER M03_M03_Operatourguide_BeginTourState;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_FaceHitman_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_GiveTourSpeechState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_GiveTourSpeechState_run_fc;
const STATECONTROLLER M03_M03_Operatourguide_GiveTourSpeechState;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_WalkToTourStopState_F207_fc;
const FUNCTIONCONTROLLER M03_M03_Operatourguide_RunTourStep_fc;
f32 M03_M03_Operatourguide_root_enter(ScriptState *pSS);
f32 M03_M03_Operatourguide_SendTouristsBackToLobby(ScriptState *pSS);
void M03_M03_Operatourguide_Imports(ScriptState *pSS);
void M03_M03_Operatourguide_on_m03_touristsdied(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operatourguide_on_m03_touristsfollowinghitman(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operatourguide_on_m03_touristsrunorflee(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operatourguide_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operatourguide_root_run(ScriptState *pSS);
void M03_M03_Operatourguide_StaticImports(ScriptState *pSS);
void M03_M03_Operatourguide_Initialize(void);
f32 M03_M03_Operatourguide_StartTourState_enter(ScriptState *pSS);
f32 M03_M03_Operatourguide_StartTourState_run(ScriptState *pSS);
f32 M03_M03_Operatourguide_BeginTourState_enter(ScriptState *pSS);
f32 M03_M03_Operatourguide_BeginTourState_destroy(ScriptState *pSS);
f32 M03_M03_Operatourguide_StartTourState_F204(ScriptState *pSS);
f32 M03_M03_Operatourguide_WalkToTourStopState_enter(ScriptState *pSS);
f32 M03_M03_Operatourguide_WalkToTourStopState_run(ScriptState *pSS);
f32 M03_M03_Operatourguide_TellTouristsToWaitState_enter(ScriptState *pSS);
f32 M03_M03_Operatourguide_TellTouristsToWaitState_run(ScriptState *pSS);
f32 M03_M03_Operatourguide_SendTouristsToLobbyState_enter(ScriptState *pSS);
f32 M03_M03_Operatourguide_SendTouristsToLobbyState_run(ScriptState *pSS);
f32 M03_M03_Operatourguide_EndTourWhenStopsDone(ScriptState *pSS);
void M03_M03_Operatourguide_StartTourState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operatourguide_StartTourState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operatourguide_SayCantFindSomething(ScriptState *pSS);
f32 M03_M03_Operatourguide_SayTourSpeech(ScriptState *pSS);
f32 M03_M03_Operatourguide_StartTourState_F205(ScriptState *pSS);
f32 M03_M03_Operatourguide_StartTourState_F206(ScriptState *pSS);
f32 M03_M03_Operatourguide_NextTourPointState_enter(ScriptState *pSS);
f32 M03_M03_Operatourguide_NextTourPointState_destroy(ScriptState *pSS);
f32 M03_M03_Operatourguide_NextTourPointState_run(ScriptState *pSS);
void M03_M03_Operatourguide_StartTourState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operatourguide_BeginTourState_run(ScriptState *pSS);
f32 M03_M03_Operatourguide_FaceHitman(ScriptState *pSS);
f32 M03_M03_Operatourguide_GiveTourSpeechState_enter(ScriptState *pSS);
f32 M03_M03_Operatourguide_GiveTourSpeechState_run(ScriptState *pSS);
f32 M03_M03_Operatourguide_WalkToTourStopState_F207(ScriptState *pSS);
f32 M03_M03_Operatourguide_RunTourStep(ScriptState *pSS);
void M03_M03_Operatourguide_UnpackResources(ScriptState *pSS);
void M03_M03_Operatourguide_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Operatourguide_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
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
    &Alllevels_Guard_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Human_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Human_SetDefaultSitAnimations_fc,
    &Alllevels_Guard_SetRandomMood_fc,
    &Alllevels_Guard_SetRandomFriendlyMood_fc,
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
    &Alllevels_Guard_HandlePickedUpWeapon_fc,
    &Alllevels_Human_HandleLargeWeaponPickup_fc,
    &Alllevels_Guard_ReactToDroppedWeapon_fc,
    &Alllevels_Guard_HandlePickedUpProjectileWeapon_fc,
    &Alllevels_Human_HandleWeaponPickup_fc,
    &Alllevels_Guard_HandleItemPickedUp_fc,
    &Alllevels_Human_BeforeItemPickup_fc,
    &Alllevels_Human_RetrieveItem_fc,
    &Alllevels_Human_SpeakSeeBody_fc,
    &Alllevels_Civilian_SpeakSeeCorpse_fc,
    &Alllevels_Guard_ReportDeadBody_fc,
    &Alllevels_Guard_ReportCorpseVisible_fc,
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
    &Alllevels_Guard_ReactToIntrusion_fc,
    &Alllevels_Civilian_SpeakStandDown_fc,
    &Alllevels_Civilian_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Guard_ReactToPerceivedEvent_fc,
    &Alllevels_Guard_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Guard_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Guard_InvestigateDistractionSound_fc,
    &Alllevels_Civilian_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Guard_SetReactionLevels_fc,
    &Alllevels_Guard_RespondToTrespassingHitman_fc,
    &Alllevels_Guard_FinishQuartersTask_fc,
    &Alllevels_Guard_StoreConfiscatedWeapon_fc,
    &Alllevels_Guard_SetupFriskOperation_fc,
    &Alllevels_Guard_SpeakFriskWontStandStillWarning_fc,
    &Alllevels_Guard_SpeakFriskStart_fc,
    &Alllevels_Guard_SpeakFriskOk_fc,
    &Alllevels_Guard_SpeakFriskConfiscate_fc,
    &Alllevels_Guard_SpeakAttackingPain_fc,
    &Alllevels_Guard_SpeakFriskWithGunWarning_fc,
    &Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc,
    &Alllevels_Guard_SpeakTrespassWarning_fc,
    &Alllevels_Guard_ShouldDenyAccess_fc,
    &Alllevels_Guard_AfterFriskTurn_fc,
    &Alllevels_Guard_PutAwaySecurityDevice_fc,
    &Alllevels_Guard_MoveToWarnedActor_fc,
    &Alllevels_Guard_StartFrisk_fc,
    &Alllevels_Guard_PlayFriskOkAnimation_fc,
    &Alllevels_Guard_OnFriskWeaponWaitFailed_fc,
    &Alllevels_Guard_HandleFriskFailure_fc,
    &Alllevels_Guard_HandleSurrenderWeapon_fc,
    &Alllevels_Guard_DenyAccess_fc,
};
enum {
    VSlot_WalkToLocation = 20
};
static const FUNCTIONCONTROLLER *const M03_M03_Operatourguide_StartTourState_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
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
    &Alllevels_Guard_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Human_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Human_SetDefaultSitAnimations_fc,
    &Alllevels_Guard_SetRandomMood_fc,
    &Alllevels_Guard_SetRandomFriendlyMood_fc,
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
    &Alllevels_Guard_HandlePickedUpWeapon_fc,
    &Alllevels_Human_HandleLargeWeaponPickup_fc,
    &Alllevels_Guard_ReactToDroppedWeapon_fc,
    &Alllevels_Guard_HandlePickedUpProjectileWeapon_fc,
    &Alllevels_Human_HandleWeaponPickup_fc,
    &Alllevels_Guard_HandleItemPickedUp_fc,
    &Alllevels_Human_BeforeItemPickup_fc,
    &Alllevels_Human_RetrieveItem_fc,
    &Alllevels_Human_SpeakSeeBody_fc,
    &Alllevels_Civilian_SpeakSeeCorpse_fc,
    &Alllevels_Guard_ReportDeadBody_fc,
    &Alllevels_Guard_ReportCorpseVisible_fc,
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
    &Alllevels_Guard_ReactToIntrusion_fc,
    &Alllevels_Civilian_SpeakStandDown_fc,
    &Alllevels_Civilian_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Guard_ReactToPerceivedEvent_fc,
    &Alllevels_Guard_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Guard_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Guard_InvestigateDistractionSound_fc,
    &Alllevels_Civilian_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Guard_SetReactionLevels_fc,
    &Alllevels_Guard_RespondToTrespassingHitman_fc,
    &Alllevels_Guard_FinishQuartersTask_fc,
    &Alllevels_Guard_StoreConfiscatedWeapon_fc,
    &Alllevels_Guard_SetupFriskOperation_fc,
    &Alllevels_Guard_SpeakFriskWontStandStillWarning_fc,
    &Alllevels_Guard_SpeakFriskStart_fc,
    &Alllevels_Guard_SpeakFriskOk_fc,
    &Alllevels_Guard_SpeakFriskConfiscate_fc,
    &Alllevels_Guard_SpeakAttackingPain_fc,
    &Alllevels_Guard_SpeakFriskWithGunWarning_fc,
    &Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc,
    &Alllevels_Guard_SpeakTrespassWarning_fc,
    &Alllevels_Guard_ShouldDenyAccess_fc,
    &Alllevels_Guard_AfterFriskTurn_fc,
    &Alllevels_Guard_PutAwaySecurityDevice_fc,
    &Alllevels_Guard_MoveToWarnedActor_fc,
    &Alllevels_Guard_StartFrisk_fc,
    &Alllevels_Guard_PlayFriskOkAnimation_fc,
    &Alllevels_Guard_OnFriskWeaponWaitFailed_fc,
    &Alllevels_Guard_HandleFriskFailure_fc,
    &Alllevels_Guard_HandleSurrenderWeapon_fc,
    &Alllevels_Guard_DenyAccess_fc,
    &M03_M03_Operatourguide_StartTourState_F204_fc,
    &M03_M03_Operatourguide_StartTourState_F205_fc,
    &M03_M03_Operatourguide_StartTourState_F206_fc,
};
static const FUNCTIONCONTROLLER *const M03_M03_Operatourguide_WalkToTourStopState_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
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
    &Alllevels_Guard_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Human_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Human_SetDefaultSitAnimations_fc,
    &Alllevels_Guard_SetRandomMood_fc,
    &Alllevels_Guard_SetRandomFriendlyMood_fc,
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
    &Alllevels_Guard_HandlePickedUpWeapon_fc,
    &Alllevels_Human_HandleLargeWeaponPickup_fc,
    &Alllevels_Guard_ReactToDroppedWeapon_fc,
    &Alllevels_Guard_HandlePickedUpProjectileWeapon_fc,
    &Alllevels_Human_HandleWeaponPickup_fc,
    &Alllevels_Guard_HandleItemPickedUp_fc,
    &Alllevels_Human_BeforeItemPickup_fc,
    &Alllevels_Human_RetrieveItem_fc,
    &Alllevels_Human_SpeakSeeBody_fc,
    &Alllevels_Civilian_SpeakSeeCorpse_fc,
    &Alllevels_Guard_ReportDeadBody_fc,
    &Alllevels_Guard_ReportCorpseVisible_fc,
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
    &Alllevels_Guard_ReactToIntrusion_fc,
    &Alllevels_Civilian_SpeakStandDown_fc,
    &Alllevels_Civilian_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Guard_ReactToPerceivedEvent_fc,
    &Alllevels_Guard_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Guard_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Guard_InvestigateDistractionSound_fc,
    &Alllevels_Civilian_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Guard_SetReactionLevels_fc,
    &Alllevels_Guard_RespondToTrespassingHitman_fc,
    &Alllevels_Guard_FinishQuartersTask_fc,
    &Alllevels_Guard_StoreConfiscatedWeapon_fc,
    &Alllevels_Guard_SetupFriskOperation_fc,
    &Alllevels_Guard_SpeakFriskWontStandStillWarning_fc,
    &Alllevels_Guard_SpeakFriskStart_fc,
    &Alllevels_Guard_SpeakFriskOk_fc,
    &Alllevels_Guard_SpeakFriskConfiscate_fc,
    &Alllevels_Guard_SpeakAttackingPain_fc,
    &Alllevels_Guard_SpeakFriskWithGunWarning_fc,
    &Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc,
    &Alllevels_Guard_SpeakTrespassWarning_fc,
    &Alllevels_Guard_ShouldDenyAccess_fc,
    &Alllevels_Guard_AfterFriskTurn_fc,
    &Alllevels_Guard_PutAwaySecurityDevice_fc,
    &Alllevels_Guard_MoveToWarnedActor_fc,
    &Alllevels_Guard_StartFrisk_fc,
    &Alllevels_Guard_PlayFriskOkAnimation_fc,
    &Alllevels_Guard_OnFriskWeaponWaitFailed_fc,
    &Alllevels_Guard_HandleFriskFailure_fc,
    &Alllevels_Guard_HandleSurrenderWeapon_fc,
    &Alllevels_Guard_DenyAccess_fc,
    &M03_M03_Operatourguide_StartTourState_F204_fc,
    &M03_M03_Operatourguide_StartTourState_F205_fc,
    &M03_M03_Operatourguide_StartTourState_F206_fc,
    &M03_M03_Operatourguide_WalkToTourStopState_F207_fc,
};
static const STATECONTROLLER *const M03_M03_Operatourguide_virtual_states[] = {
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
    &Alllevels_Guard_KeyholeReactionState,
    &Alllevels_Civilian_RunToDisturbanceState,
    &Alllevels_Civilian_PerceptionReactionState,
    &Alllevels_Civilian_ThreatReactionState,
    &Alllevels_Guard_WalkToBodyToBagState,
    &Alllevels_Guard_DeliverItemToStorageState,
    &Alllevels_Guard_StoreHeldWeaponState,
    &Alllevels_Guard_WalkToSuitcasePlaceState,
    &Alllevels_Guard_NotorietyResponseState,
    &Alllevels_Guard_FriskSearchState,
    &Alllevels_Guard_FriskHitmanState,
};
const FUNCTIONCONTROLLER M03_M03_Operatourguide_root_enter_fc = { M03_M03_Operatourguide_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SendTouristsBackToLobby_fc = { M03_M03_Operatourguide_SendTouristsBackToLobby, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_root_run_fc = { M03_M03_Operatourguide_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_enter_fc = { M03_M03_Operatourguide_StartTourState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_run_fc = { M03_M03_Operatourguide_StartTourState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_BeginTourState_enter_fc = { M03_M03_Operatourguide_BeginTourState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_BeginTourState_destroy_fc = { M03_M03_Operatourguide_BeginTourState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_F204_fc = { M03_M03_Operatourguide_StartTourState_F204, sizeof(M03_M03_Operatourguide_StartTourState_F204_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_WalkToTourStopState_enter_fc = { M03_M03_Operatourguide_WalkToTourStopState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_WalkToTourStopState_run_fc = { M03_M03_Operatourguide_WalkToTourStopState_run, sizeof(M03_M03_Operatourguide_WalkToTourStopState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_WalkToTourStopState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_TellTouristsToWaitState_enter_fc = { M03_M03_Operatourguide_TellTouristsToWaitState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_TellTouristsToWaitState_run_fc = { M03_M03_Operatourguide_TellTouristsToWaitState_run, sizeof(M03_M03_Operatourguide_TellTouristsToWaitState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_TellTouristsToWaitState_run_Frame, meetingResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SendTouristsToLobbyState_enter_fc = { M03_M03_Operatourguide_SendTouristsToLobbyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SendTouristsToLobbyState_run_fc = { M03_M03_Operatourguide_SendTouristsToLobbyState_run, sizeof(M03_M03_Operatourguide_SendTouristsToLobbyState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_SendTouristsToLobbyState_run_Frame, counter), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_EndTourWhenStopsDone_fc = { M03_M03_Operatourguide_EndTourWhenStopsDone, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SayCantFindSomething_fc = { M03_M03_Operatourguide_SayCantFindSomething, sizeof(M03_M03_Operatourguide_SayCantFindSomething_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_SayCantFindSomething_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_SayTourSpeech_fc = { M03_M03_Operatourguide_SayTourSpeech, sizeof(M03_M03_Operatourguide_SayTourSpeech_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_SayTourSpeech_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_F205_fc = { M03_M03_Operatourguide_StartTourState_F205, sizeof(M03_M03_Operatourguide_StartTourState_F205_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_StartTourState_F205_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_StartTourState_F206_fc = { M03_M03_Operatourguide_StartTourState_F206, sizeof(M03_M03_Operatourguide_StartTourState_F206_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_StartTourState_F206_Frame, greetingChoice), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_NextTourPointState_enter_fc = { M03_M03_Operatourguide_NextTourPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_NextTourPointState_destroy_fc = { M03_M03_Operatourguide_NextTourPointState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_NextTourPointState_run_fc = { M03_M03_Operatourguide_NextTourPointState_run, sizeof(M03_M03_Operatourguide_NextTourPointState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_NextTourPointState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_BeginTourState_run_fc = { M03_M03_Operatourguide_BeginTourState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_FaceHitman_fc = { M03_M03_Operatourguide_FaceHitman, sizeof(M03_M03_Operatourguide_FaceHitman_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_FaceHitman_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_GiveTourSpeechState_enter_fc = { M03_M03_Operatourguide_GiveTourSpeechState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_GiveTourSpeechState_run_fc = { M03_M03_Operatourguide_GiveTourSpeechState_run, sizeof(M03_M03_Operatourguide_GiveTourSpeechState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_GiveTourSpeechState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_WalkToTourStopState_F207_fc = { M03_M03_Operatourguide_WalkToTourStopState_F207, sizeof(M03_M03_Operatourguide_WalkToTourStopState_F207_Frame), SC_LOCALS_SIZE(M03_M03_Operatourguide_WalkToTourStopState_F207_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Operatourguide_RunTourStep_fc = { M03_M03_Operatourguide_RunTourStep, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M03_M03_Operatourguide_root = { &M03_M03_Operatourguide_root_run_fc, &M03_M03_Operatourguide_root_enter_fc, 0, 0, M03_M03_Operatourguide_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M03_M03_Operatourguide_StartTourState = { &M03_M03_Operatourguide_StartTourState_run_fc, &M03_M03_Operatourguide_StartTourState_enter_fc, 0, M03_M03_Operatourguide_StartTourState_messages, M03_M03_Operatourguide_StartTourState_functions, 3, 6, &M03_M03_Operatourguide_BeginTourState, 0 };
const STATECONTROLLER M03_M03_Operatourguide_WalkToTourStopState = { &M03_M03_Operatourguide_WalkToTourStopState_run_fc, &M03_M03_Operatourguide_WalkToTourStopState_enter_fc, 0, M03_M03_Operatourguide_StartTourState_messages, M03_M03_Operatourguide_WalkToTourStopState_functions, 3, 6, &M03_M03_Operatourguide_BeginTourState, 0 };
const STATECONTROLLER M03_M03_Operatourguide_TellTouristsToWaitState = { &M03_M03_Operatourguide_TellTouristsToWaitState_run_fc, &M03_M03_Operatourguide_TellTouristsToWaitState_enter_fc, 0, M03_M03_Operatourguide_StartTourState_messages, M03_M03_Operatourguide_WalkToTourStopState_functions, 3, 6, &M03_M03_Operatourguide_BeginTourState, 0 };
const STATECONTROLLER M03_M03_Operatourguide_SendTouristsToLobbyState = { &M03_M03_Operatourguide_SendTouristsToLobbyState_run_fc, &M03_M03_Operatourguide_SendTouristsToLobbyState_enter_fc, 0, M03_M03_Operatourguide_StartTourState_messages, M03_M03_Operatourguide_WalkToTourStopState_functions, 3, 6, &M03_M03_Operatourguide_BeginTourState, 0 };
const STATECONTROLLER M03_M03_Operatourguide_NextTourPointState = { &M03_M03_Operatourguide_NextTourPointState_run_fc, &M03_M03_Operatourguide_NextTourPointState_enter_fc, &M03_M03_Operatourguide_NextTourPointState_destroy_fc, M03_M03_Operatourguide_StartTourState_messages, M03_M03_Operatourguide_StartTourState_functions, 3, 6, &M03_M03_Operatourguide_BeginTourState, 0 };
const STATECONTROLLER M03_M03_Operatourguide_BeginTourState = { &M03_M03_Operatourguide_BeginTourState_run_fc, &M03_M03_Operatourguide_BeginTourState_enter_fc, &M03_M03_Operatourguide_BeginTourState_destroy_fc, M03_M03_Operatourguide_StartTourState_messages, M03_M03_Operatourguide_StartTourState_functions, 2, 6, &M03_M03_Operatourguide_root, 0 };
const STATECONTROLLER M03_M03_Operatourguide_GiveTourSpeechState = { &M03_M03_Operatourguide_GiveTourSpeechState_run_fc, &M03_M03_Operatourguide_GiveTourSpeechState_enter_fc, 0, M03_M03_Operatourguide_StartTourState_messages, M03_M03_Operatourguide_WalkToTourStopState_functions, 3, 6, &M03_M03_Operatourguide_BeginTourState, 0 };
static const SCRIPTIMPORT M03_M03_Operatourguide_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Operatourguide_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Operatourguide = {
    "M03_M03_Operatourguide",
    sizeof(M03_M03_Operatourguide_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M03_M03_Operatourguide_root,
    &__ob_script_Alllevels_Guard,
    M03_M03_Operatourguide_virtual_states,
    M03_M03_Operatourguide_ProcessMessage,
    M03_M03_Operatourguide_Initialize,
    M03_M03_Operatourguide_statics,
    M03_M03_Operatourguide_Imports,
    M03_M03_Operatourguide_StaticImports,
    M03_M03_Operatourguide_UnpackResources,
    M03_M03_Operatourguide_UnpackStaticResources,
    M03_M03_Operatourguide_properties
};

f32 M03_M03_Operatourguide_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Guard_root_enter_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Guard_root_enter_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->touristGuidePointAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuidePoint");
        pScriptVariables->guideStandClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuideStand");
        pScriptVariables->pointDirectionAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
        pScriptVariables->stopCount = 0;
        pScriptVariables->tourTarget = 0;
        pScriptVariables->flag2DC_1 = 1;
        pScriptVariables->hitmanInside = 0;
        pScriptVariables->stopIndex = 0x3E8;
        pScriptVariables->followingTourists = 0;
        pScriptVariables->deadTourists = 0;
        pScriptVariables->idleState = &M03_M03_Operatourguide_BeginTourState;
        pScriptVariables->moveSet = eMoveSet_NORMAL;
        pScriptVariables->stopCount = ScriptImports.Zlist__Getcount(pScriptVariables->stops);
        pScriptVariables->noRagdollDeath = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourguide_SendTouristsBackToLobby(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operatourguide_SendTouristsToLobbyState;
        pScriptVariables->tourTarget = 0;
        pScriptVariables->flag2DC_1 = 1;
        pScriptVariables->hitmanInside = 0;
        pScriptVariables->stopIndex = 0x3E8;
        SF.SendCommand(pScriptVariables->tourists, MSG_m03_touristsreturntolobby, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Operatourguide_Imports(ScriptState *pSS) {
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->stops, sizeof(pScriptVariables->stops));
    SF.Input(&pScriptVariables->tourists, sizeof(pScriptVariables->tourists));
    SF.Input(&pScriptVariables->state5NextState, sizeof(pScriptVariables->state5NextState));
    SF.Input(&pScriptVariables->waitingPoint, sizeof(pScriptVariables->waitingPoint));
    SF.Input(&pScriptVariables->state3NextState, sizeof(pScriptVariables->state3NextState));
    SF.Input(&pScriptVariables->importedRef2F4, sizeof(pScriptVariables->importedRef2F4));
    SF.Input(&pScriptVariables->watchedArea, sizeof(pScriptVariables->watchedArea));
}

void M03_M03_Operatourguide_on_m03_touristsdied(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->deadTourists = (u8)pScriptVariables->deadTourists + 1;
}

void M03_M03_Operatourguide_on_m03_touristsfollowinghitman(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 unknown[SC_MEMBER_OFFSET(M03_M03_Operatourguide_Variables, guideFlags) + 2];
        u8 followingCount;
    } TourVariables;
    typedef struct { u8 following; } FollowingMessage;
    TourVariables *tour = pSS->m_pScriptVariables;
    const FollowingMessage *event = pData;
    if (event->following) {
        ++tour->followingCount;
    } else {
        --tour->followingCount;
    }
}

void M03_M03_Operatourguide_on_m03_touristsrunorflee(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 9, &M03_M03_Operatourguide_SendTouristsBackToLobby_fc);
    pScriptVariables->perception.level = eInterestlevel_Neutral;
    SF.Free(callFrame);
}

void M03_M03_Operatourguide_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m03_touristsrunorflee:
        M03_M03_Operatourguide_on_m03_touristsrunorflee(pSS, msg, pData);
        return;
    case MSG_m03_touristsfollowinghitman:
        M03_M03_Operatourguide_on_m03_touristsfollowinghitman(pSS, msg, pData);
        return;
    case MSG_m03_touristsdied:
        M03_M03_Operatourguide_on_m03_touristsdied(pSS, msg, pData);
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

f32 M03_M03_Operatourguide_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourguide_root_enter_fc);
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

void M03_M03_Operatourguide_StaticImports(ScriptState *pSS) {
}

void M03_M03_Operatourguide_Initialize(void) {
}

f32 M03_M03_Operatourguide_StartTourState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operatourguide_StartTourState;
        pScriptVariables->upperBodyLocked = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourguide_StartTourState_run(ScriptState *pSS) {
    s16 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    M03_M03_Operatourguide_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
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
        messageData = 0;
        SF.SendCommand(pScriptVariables->tourists, MSG_m03_nexttourpoint, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourguide_NextTourPointState;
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

f32 M03_M03_Operatourguide_BeginTourState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M03_M03_Operatourguide_BeginTourState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourguide_BeginTourState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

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

f32 M03_M03_Operatourguide_StartTourState_F204(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operatourguide_StartTourState_F204_Frame *frame = (M03_M03_Operatourguide_StartTourState_F204_Frame *)pFrame;
    M03_M03_Operatourguide_Variables *variables = pSS->m_pScriptVariables;
    u16 index;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        index = variables->stopIndex;
        if ((s16)index < variables->stopCount - 1) {
            variables->stopIndex = index + 1;
        } else {
            variables->stopIndex = 0;
        }
        frame->stop =
            ScriptImports.Zlist__Getref(variables->stops, (s16)variables->stopIndex);
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourguide_WalkToTourStopState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operatourguide_WalkToTourStopState;
        pScriptVariables->upperBodyLocked = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourguide_WalkToTourStopState_run_Children;

f32 M03_M03_Operatourguide_WalkToTourStopState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Operatourguide_WalkToTourStopState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operatourguide_WalkToTourStopState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operatourguide_WalkToTourStopState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourguide_WalkToTourStopState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourguide_EndTourWhenStopsDone_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state3NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M03_M03_Operatourguide_NextTourPointState;
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M03_M03_Operatourguide_TellTouristsToWaitState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operatourguide_TellTouristsToWaitState;
        SF.SendCommand(pScriptVariables->tourists, MSG_m03_waithere, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pScriptVariables->upperBodyLocked = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourguide_TellTouristsToWaitState_run_Children;

f32 M03_M03_Operatourguide_TellTouristsToWaitState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M03_M03_Operatourguide_Variables, idleState)];
        const STATECONTROLLER *returnState;
        uptr beforeGuardFlags;
        u8 beforeGuardFlagsTail[SC_MEMBER_OFFSET(M03_M03_Operatourguide_Variables, actorFlags) - SC_MEMBER_END(M03_M03_Operatourguide_Variables, approachSource)];
        u32 guardFlags;
        u8 beforeSpeech[SC_MEMBER_OFFSET(M03_M03_Operatourguide_Variables, activeSpeechId) - SC_MEMBER_OFFSET(M03_M03_Operatourguide_Variables, seatIndex)];
        s32 speech;
        u8 beforeAreaFlags[SC_MEMBER_OFFSET(M03_M03_Operatourguide_Variables, guideFlags) - SC_MEMBER_OFFSET(M03_M03_Operatourguide_Variables, lastAttackTime)];
        u8 insideArea : 1;
        u8 tourStarted : 1;
        u8 : 6;
        s8 deadTourists;
        s8 followingTourists;
        u8 : 8;
        u16 tourStop;
        s16 tourStopCount;
        REF currentStop;
        REF area;
        REF tourStart;
        REF meetingPoint;
        REF meetingArea;
        REF waitingPoint;
        REF tourists;
        REF tourStops;
        anim pointDirectionClip;
        anim guidePointClip;
        anim guideStandClip;
        u16 : 16;
    } TourGuideScriptVariables;
    typedef char check_tour_guide_layout[(sizeof(void *) != 4 || sizeof(TourGuideScriptVariables) == 0x30c) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 unused[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_layout[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operatourguide_TellTouristsToWaitState_run_Frame *frame = (M03_M03_Operatourguide_TellTouristsToWaitState_run_Frame *)pFrame;
    TourGuideScriptVariables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M03_M03_Operatourguide_TellTouristsToWaitState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourguide_TellTouristsToWaitState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->meetingPoint;
        arguments->callback = NULL;
        arguments->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        frame->meetingResult = arguments->result;
        if (variables->followingTourists == 0) {
            variables->returnState = &M03_M03_Operatourguide_WalkToTourStopState;
        } else {
            variables->returnState = &M03_M03_Operatourguide_TellTouristsToWaitState;
        }
        arguments->target = variables->waitingPoint;
        arguments->callback = NULL;
        arguments->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->waitingResult = ((InteractionArguments *)child)->result;
        if (variables->followingTourists == 0) {
            ((ScriptStateChangeArguments *)child)->target = &M03_M03_Operatourguide_WalkToTourStopState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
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

f32 M03_M03_Operatourguide_SendTouristsToLobbyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operatourguide_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M03_M03_Operatourguide_SendTouristsToLobbyState;
        pScriptVariables->upperBodyLocked = 0;
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourguide_SendTouristsBackToLobby_fc);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourguide_SendTouristsToLobbyState_run_Children;

f32 M03_M03_Operatourguide_SendTouristsToLobbyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Operatourguide_SendTouristsToLobbyState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operatourguide_SendTouristsToLobbyState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operatourguide_SendTouristsToLobbyState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourguide_SendTouristsToLobbyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state5NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        vframe->counter = 0;
    case 3:
    case 6:
loop_check:
        if ((s8)vframe->counter < 0x14) {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourguide_BeginTourState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    case 5:
        vframe->counter = vframe->counter + 1;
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

f32 M03_M03_Operatourguide_EndTourWhenStopsDone(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operatourguide_Variables *pScriptVariables;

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
        if (pScriptVariables->deadTourists >= 4) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourguide_SendTouristsToLobbyState;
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

void M03_M03_Operatourguide_StartTourState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->watchedArea == payload->area) {
        pScriptVariables->hitmanInside = 1;
    }
}

void M03_M03_Operatourguide_StartTourState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->watchedArea == payload->area) {
        pScriptVariables->hitmanInside = 0;
    }
}

f32 M03_M03_Operatourguide_SayCantFindSomething(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_SayCantFindSomething_Frame *frame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operatourguide_SayCantFindSomething_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlaySpeechLine_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlaySpeechLine_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/TourGuideCantFindSomething/M03_TGCFS_01OpGuard";
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 2:
        frame->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourguide_SayTourSpeech(ScriptState *pSS) {
    enum { LastTourStop = 5,
        HoldPlayback = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M03_M03_Operatourguide_SayTourSpeech_Frame *frame = (volatile M03_M03_Operatourguide_SayTourSpeech_Frame *)pFrame;
    M03_M03_Operatourguide_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->spokenStop = frame->speechIndex != 0 ? frame->speechIndex : (s8)variables->stopIndex;
        if (frame->spokenStop > LastTourStop) {
            frame->spokenStop = LastTourStop;
        }
        switch (frame->spokenStop) {
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/TourGuideGivesTour/M03_TGGT_01OpGuard");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/TourGuideGivesTour/M03_TGGT_02OpGuard");
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/TourGuideGivesTour/M03_TGGT_03OpGuard");
            break;
        case 4:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/TourGuideGivesTour/M03_TGGT_04OpGuard");
            break;
        case 5:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/TourGuideGivesTour/M03_TGGT_05OpGuard");
            break;
        }
    case 2:
    case 3:
    case 5:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4: {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->guideStandClip;
            args->playbackMode = HoldPlayback;
        }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourguide_StartTourState_F205(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_StartTourState_F205_Frame *frame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operatourguide_StartTourState_F205_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlaySpeechLine_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlaySpeechLine_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Oneliners/TourGuideHasToWanderOff/M03_TGHTWO_01OpGuard";
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 2:
        frame->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M03_M03_Operatourguide_FaceHitman_Frame M03_M03_Operatourguide_FaceHitman;
} M03_M03_Operatourguide_StartTourState_F206_Children;

f32 M03_M03_Operatourguide_StartTourState_F206(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 greetingChoice;
    } WelcomeFrame;
    typedef char check_welcome_frame[(sizeof(void *) != 4 || sizeof(WelcomeFrame) == 0x18) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef volatile struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    enum { SpeechFinished = 0x400000,
        HoldPlayback = 1,
        AmbientPlayback = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WelcomeFrame *frame = (WelcomeFrame *)pFrame;
    volatile WelcomeFrame *vframe = (volatile WelcomeFrame *)pFrame;
    M03_M03_Operatourguide_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M03_M03_Operatourguide_StartTourState_F206_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourguide_StartTourState_F206_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourguide_FaceHitman_fc);
        return SC_CONTINUE;
    case 2:
        frame->greetingChoice = 2.0f;
        if (vframe->greetingChoice < 1.0f) {
            variables->activeSpeechId = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/TourGuideWelcomesHM/M03_TGWHM_01OpGuard");
            {
                PlaybackArguments *args = (PlaybackArguments *)pFrame->m_pNextVariables;
                args->clip = variables->guideStandClip;
                args->mode = HoldPlayback;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        variables->activeSpeechId = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/TourGuideWelcomesHM/M03_TGWHM_02OpGuard");
        {
            PlaybackArguments *args = (PlaybackArguments *)pFrame->m_pNextVariables;
            args->clip = variables->guideStandClip;
            args->mode = HoldPlayback;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3: {
        PlaybackArguments *args = (PlaybackArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = AmbientPlayback;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.25f;
    case 5: {
        PlaybackArguments *args = (PlaybackArguments *)pFrame->m_pNextVariables;
        args->clip = variables->guideStandClip;
        args->mode = HoldPlayback;
    }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6: {
        PlaybackArguments *args = (PlaybackArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = AmbientPlayback;
    }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 7:
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M03_M03_Operatourguide_FaceHitman_fc);
        return SC_CONTINUE;
    case 8: {
        PlaybackArguments *args = (PlaybackArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = AmbientPlayback;
    }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 10: {
        s32 speech = variables->activeSpeechId;
        variables->actorFlags &= ~SpeechFinished;
        if (speech == 0) {
            break;
        }
        ScriptImports.Audio__Setnotifytarget(pSS->m_rThis, speech);
    }
    case 11:
        if (!(variables->actorFlags & SpeechFinished) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 11;
            return SC_YIELD;
        }
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 12:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourguide_NextTourPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operatourguide_NextTourPointState;
        pScriptVariables->moveSet = eMoveSet_TOURGUIDE;
        pScriptVariables->upperBodyLocked = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourguide_NextTourPointState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = eMoveSet_NORMAL;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M03_CallFollowUpFunction_Frame Alllevels_Basefunc_WaitForMovementToFinish;
    LocalVarEntry header;
    M03_M03_Operatourguide_StartTourState_F204_Frame M03_M03_Operatourguide_StartTourState_F204;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourguide_NextTourPointState_run_Children;

f32 M03_M03_Operatourguide_NextTourPointState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reached;
        u8 : 8;
        u16 : 16;
        REF destination;
    } WalkArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
    } PathWaitArguments;
    enum { ChildFrameSize = sizeof(M03_M03_Operatourguide_NextTourPointState_run_Children) };
    u16 frameSize = ChildFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M03_M03_Operatourguide_NextTourPointState_run_Frame *frame = (volatile M03_M03_Operatourguide_NextTourPointState_run_Frame *)pFrame;
    M03_M03_Operatourguide_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 walkSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation)->m_lInputSize;
        LocalVarEntry *child;
        if (frameSize < walkSize)
            frameSize = walkSize;
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourguide_EndTourWhenStopsDone_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourguide_StartTourState_F204_fc);
        return SC_CONTINUE;
    case 3: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        const FUNCTIONCONTROLLER *walk = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation);
        REF destination;
        frame->destination = ((M03_M03_Operatourguide_StartTourState_F204_Frame *)child)->stop;
        destination = frame->destination;
        variables->tourTarget = destination;
        ((Alllevels_Basefunc_WalkToLocation_Frame *)child)->target = destination;
        __ob_rt_call(pSS, pFrame, 4, walk);
        return SC_CONTINUE;
    }
    case 4:
        frame->reachedStop = ((WalkArguments *)pFrame->m_pNextVariables)->reached;
        pFrame->m_lFunctionIndex = 5;
        return 3.0f;
    case 5: {
        u16 tourStop = variables->stopIndex;
        SF.SendCommand(variables->tourists, MSG_m03_nexttourpoint, &tourStop, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    }
    case 6:
        ((volatile PathWaitArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    case 7: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)child)->target = &M03_M03_Operatourguide_GiveTourSpeechState;
        frame->pathResult = ((PathWaitArguments *)child)->result;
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

void M03_M03_Operatourguide_StartTourState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M03_M03_Operatourguide_StartTourState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M03_M03_Operatourguide_StartTourState_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M03_M03_Operatourguide_BeginTourState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourguide_StartTourState;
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

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M03_M03_Operatourguide_FaceHitman_Children;

f32 M03_M03_Operatourguide_FaceHitman(ScriptState *pSS) {
    Alllevels_Human_TurnToFaceObject_Frame *next;
    volatile Alllevels_Human_TurnToFaceObject_Frame *next2;
    LocalVarEntry *pFrame;
    volatile M03_M03_Operatourguide_FaceHitman_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operatourguide_FaceHitman_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operatourguide_FaceHitman_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourguide_FaceHitman_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        next2->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        next2->quickTurnByte &= 0xFE;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        vframe->turnResult = (vframe->turnResult & 0xFE) | (next->frameFlags & 1);
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)next)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operatourguide_GiveTourSpeechState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
    M03_M03_Operatourguide_SayCantFindSomething_Frame M03_M03_Operatourguide_SayCantFindSomething;
    M03_M03_Operatourguide_SayTourSpeech_Frame M03_M03_Operatourguide_SayTourSpeech;
    M03_M03_Operatourguide_StartTourState_F205_Frame M03_M03_Operatourguide_StartTourState_F205;
    M03_M03_Operatourguide_WalkToTourStopState_F207_Frame M03_M03_Operatourguide_WalkToTourStopState_F207;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operatourguide_GiveTourSpeechState_run_Children;

f32 M03_M03_Operatourguide_GiveTourSpeechState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile u8 loopCount;
    } TourGuideState7Frame;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } TargetArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
    } F207Args;
    typedef struct {
        LocalVarEntry header;
        s8 speechIndex;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } SetAnimArguments;
    enum { CallFrameSize = sizeof(M03_M03_Operatourguide_GiveTourSpeechState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Operatourguide_Variables *vars = pSS->m_pScriptVariables;
    TourGuideState7Frame *frame = (TourGuideState7Frame *)pFrame;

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
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourguide_EndTourWhenStopsDone_fc);
        return SC_CONTINUE;
    case 2: {
        s32 stop = ((s16)vars->stopIndex);
        if (stop == 0) {
            vars->flag2DC_1 = 1;
            ((F207Args *)pFrame->m_pNextVariables)->target = vars->tourTarget;
            __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourguide_WalkToTourStopState_F207_fc);
            return SC_CONTINUE;
        case 3:
            __ob_rt_call(pSS, pFrame, 4, &M03_M03_Operatourguide_RunTourStep_fc);
            return SC_CONTINUE;
        case 4:
            frame->loopCount = 0;
        case 5:
        case 11:
tour_loop:
            if ((s8)frame->loopCount >= 4) {
                goto leave_to_state6;
            }
            if ((s8)frame->loopCount == 2) {
                ((SpeechArguments *)pFrame->m_pNextVariables)->speechIndex = 5;
                __ob_rt_call(pSS, pFrame, 6, &M03_M03_Operatourguide_SayTourSpeech_fc);
                return SC_CONTINUE;
            case 6:
                ((F207Args *)pFrame->m_pNextVariables)->target = vars->tourTarget;
                __ob_rt_call(pSS, pFrame, 7, &M03_M03_Operatourguide_WalkToTourStopState_F207_fc);
                return SC_CONTINUE;
            }
        case 7:
            ((TargetArguments *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 8:
            __ob_rt_call(pSS, pFrame, 9, &M03_M03_Operatourguide_RunTourStep_fc);
            return SC_CONTINUE;
        case 9:
        case 10:
            frame->loopCount = frame->loopCount + 1;
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
            goto tour_loop;
        } else if (stop == 5) {
            ((F207Args *)pFrame->m_pNextVariables)->target = vars->tourTarget;
            __ob_rt_call(pSS, pFrame, 13, &M03_M03_Operatourguide_WalkToTourStopState_F207_fc);
            return SC_CONTINUE;
        case 13:
            ((TargetArguments *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 14:
            ((TargetArguments *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 15:
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechIndex = 0;
            __ob_rt_call(pSS, pFrame, 16, &M03_M03_Operatourguide_SayTourSpeech_fc);
            return SC_CONTINUE;
        case 16: {
            volatile SetAnimArguments *animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = *(const u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        case 17:
            pFrame->m_lFunctionIndex = 18;
            return 2.0f;
        case 18:
            __ob_rt_call(pSS, pFrame, 19, &M03_M03_Operatourguide_SayCantFindSomething_fc);
            return SC_CONTINUE;
        case 19:
            pFrame->m_lFunctionIndex = 20;
            return 0.7f;
        case 20:
            __ob_rt_call(pSS, pFrame, 21, &M03_M03_Operatourguide_StartTourState_F205_fc);
            return SC_CONTINUE;
        case 21:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourguide_TellTouristsToWaitState;
            __ob_rt_call_state(pSS, pFrame, 22, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            ((F207Args *)pFrame->m_pNextVariables)->target = vars->tourTarget;
            __ob_rt_call(pSS, pFrame, 23, &M03_M03_Operatourguide_WalkToTourStopState_F207_fc);
            return SC_CONTINUE;
        case 23:
            ((TargetArguments *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 24, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 24:
            ((TargetArguments *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 25, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 25:
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechIndex = 0;
            __ob_rt_call(pSS, pFrame, 26, &M03_M03_Operatourguide_SayTourSpeech_fc);
            return SC_CONTINUE;
        case 26: {
            volatile SetAnimArguments *animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = *(const u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 27, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        case 27:
            pFrame->m_lFunctionIndex = 28;
            return 2.0f;
        }
    }
    case 12:
    case 22:
    case 28:
leave_to_state6:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Operatourguide_NextTourPointState;
        __ob_rt_call_state(pSS, pFrame, 29, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 29:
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

f32 M03_M03_Operatourguide_WalkToTourStopState_F207(ScriptState *pSS) {
    Alllevels_Human_TurnToFaceDirection_Frame *next;
    LocalVarEntry *pFrame;
    M03_M03_Operatourguide_WalkToTourStopState_F207_Frame *frame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operatourguide_WalkToTourStopState_F207_Frame *)pFrame;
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
        frame->targetCopy = *(volatile u32 *)&frame->target;
        ScriptImports.Zgeom__Getposdir(*(volatile u32 *)&frame->targetCopy, &frame->targetPosition, (v3 *)&frame->directionX);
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

typedef union {
    M03_M03_Operatourguide_StartTourState_F206_Frame M03_M03_Operatourguide_StartTourState_F206;
    M03_M03_Operatourguide_WalkToTourStopState_F207_Frame M03_M03_Operatourguide_WalkToTourStopState_F207;
} M03_M03_Operatourguide_RunTourStep_Children;

f32 M03_M03_Operatourguide_RunTourStep(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Operatourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operatourguide_RunTourStep_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operatourguide_RunTourStep_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((pScriptVariables->guideFlags & 3) == 3 && ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0) {
            __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operatourguide_StartTourState_F206_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        ((M03_M03_Operatourguide_WalkToTourStopState_F207_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->tourTarget;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operatourguide_WalkToTourStopState_F207_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->flag2DC_1 = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Operatourguide_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Operatourguide_UnpackStaticResources(ScriptState *pSS) {
}
