#include "openblood/decompiled.h"
#include "payloads.h"
#include "M09_M09_Civilian.h"

#define M09_M09_BARFIGHTER_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    union { \
        u32 fighterFlags; \
        struct { \
            u8 spectatorsWatching : 1; \
            u8 : 7; \
            s8 provocationCount; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 distanceBand; \
    s32 importedInt2D4; \
    REF opponent; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state8NextState; \
    anim fightAnimation; \
    anim fightStopAnimation; \
    ScriptReference importedFighterList; \
    ScriptReference importedSpectatorList;

typedef struct {
    M09_M09_BARFIGHTER_VARIABLES
} M09_M09_Barfighter_Variables;
typedef char check_m09_m09_barfighter_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_Variables) == 0x2ec) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 listIndex;
    s8 index;
    u8 unknown16[2];
    REF fighter;
    REF fighterScript;
    REF fighterActor;
    REF opponent;
} M09_M09_Barfighter_PairUpFighters_Frame;
typedef char check_m09_m09_barfighter_pairupfighters_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_PairUpFighters_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    union {
        u8 turnResultFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
        };
    };
    u8 turnResultFlagsPad;
    u8 unknown1A;
    u8 unknown1B;
} M09_M09_Barfighter_PunchTarget_Frame;
typedef char check_m09_m09_barfighter_punchtarget_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_PunchTarget_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_REACTTOPERCEIVEDEVENT_ARGUMENTS
} M09_M09_Barfighter_ReactToPerceivedEvent_Frame;
typedef char check_m09_m09_barfighter_reacttoperceivedevent_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_ReactToPerceivedEvent_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distancetoobject;
} M09_M09_Barfighter_UpdateDistanceBand_Frame;
typedef char check_m09_m09_barfighter_updatedistanceband_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_UpdateDistanceBand_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 retryCount;
    u8 unknown15[3];
    s32 moveResult;
} M09_M09_Barfighter_AnswerReadyToDanceState_run_Frame;
typedef char check_m09_m09_barfighter_answerreadytodancestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_AnswerReadyToDanceState_run_Frame) == 0x1c) ? 1 : -1];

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
} M09_M09_Barfighter_WatchFightState_run_Frame;
typedef char check_m09_m09_barfighter_watchfightstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_WatchFightState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pollCount;
} M09_M09_Barfighter_DamageReactionState_run_Frame;
typedef char check_m09_m09_barfighter_damagereactionstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_DamageReactionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 turnFlagsPad[3];
    ScriptArgumentWord moveResult;
} M09_M09_Barfighter_ApplaudHitmanState_run_Frame;
typedef char check_m09_m09_barfighter_applaudhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_ApplaudHitmanState_run_Frame) == 0x1c) ? 1 : -1];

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
} M09_M09_Barfighter_ChaseAndPunchTargetState_run_Frame;
typedef char check_m09_m09_barfighter_chaseandpunchtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_ChaseAndPunchTargetState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Barfighter_LaughState_run_Frame;
typedef char check_m09_m09_barfighter_laughstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_LaughState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF opponentScript;
} M09_M09_Barfighter_WalkToFightSpotState_enter_Frame;
typedef char check_m09_m09_barfighter_walktofightspotstate_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_WalkToFightSpotState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Barfighter_WalkToFightSpotState_run_Frame;
typedef char check_m09_m09_barfighter_walktofightspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_WalkToFightSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Barfighter_PairUpFightersState_run_Frame;
typedef char check_m09_m09_barfighter_pairupfightersstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_PairUpFightersState_run_Frame) == 0x18) ? 1 : -1];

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
extern const STATECONTROLLER Alllevels_Basefunc_HeldAsHumanShieldState;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetAlertTarget_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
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
extern const FUNCTIONCONTROLLER M09_M09_Civilian_AdjustFinalPerceptionLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_WarnHitmanState;
extern const SCRIPTCREATOR __ob_script_M09_M09_Civilian;
extern const STATECONTROLLER M09_M09_Civilian_root;
extern const STATECONTROLLER M09_M09_Civilian_DrinkState;
extern const STATECONTROLLER M09_M09_Civilian_WeddingGuestState;
void M09_M09_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_01_A;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_01_B;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_02_A;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_02_B;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_01_A_Stop;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_01_B_Stop;
extern anim M09_M09_Barfighter_savedAnim__Special_Clap;
extern anim M09_M09_Barfighter_savedAnim_Crouch_Rise_From_Back_Fast;
extern u8 M09_M09_Barfighter_savedHitmanInside;
extern u8 M09_M09_Barfighter_savedFightInProgress;
extern u32 M09_M09_Barfighter_savedFighterList;
extern u32 M09_M09_Barfighter_savedSpectatorList;
extern u8 M09_M09_Barfighter_savedNextFighter;
extern u32 M09_M09_Barfighter_savedStatic15;
extern u32 M09_M09_Barfighter_savedCurrentFighter;
extern u32 M09_M09_Barfighter_savedCurrentOpponent;
extern anim M09_M09_Civilian_savedAnim_AI_Point_Direction;

const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_FallingAfterPushState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_FallingAfterPushState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_FallingAfterPushState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_GetUpAfterKnockoutState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_GetUpAfterKnockoutState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_BarFightState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_UpdateDistanceBand_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_ReactToPerceivedEvent_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_RespondToSuspiciousSound_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_ApplaudHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_ApplaudHitmanState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_ApplaudHitmanState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState2_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState2_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState2_run_fc;
const STATECONTROLLER M09_M09_Barfighter_BarFightState2;
const FUNCTIONCONTROLLER M09_M09_Barfighter_ChaseAndPunchTargetState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_PunchTarget_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_ChaseAndPunchTargetState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_ChaseAndPunchTargetState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_PlayGestureAnimations_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_LaughState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_LaughState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_WalkToFightSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_WalkToFightSpotState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_WalkToFightSpotState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_root_run_fc;
const STATECONTROLLER M09_M09_Barfighter_root;
const FUNCTIONCONTROLLER M09_M09_Barfighter_PairUpFightersState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_PairUpFightersState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_PairUpFightersState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_PairUpFighters_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_WaitForPartnerReadyState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_WaitForPartnerReadyState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_AnswerReadyToDanceState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_AnswerReadyToDanceState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_WatchFightState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_WatchFightState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_WatchFightState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_WatchFightState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_DamageReactionState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_DamageReactionState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Barfighter_DamageReactionState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_DamageReactionState;
const FUNCTIONCONTROLLER M09_M09_Barfighter_HurtReactionAnimationState_run_fc;
const STATECONTROLLER M09_M09_Barfighter_HurtReactionAnimationState;
f32 M09_M09_Barfighter_BarFightState_enter(ScriptState *pSS);
f32 M09_M09_Barfighter_FallingAfterPushState_enter(ScriptState *pSS);
void M09_M09_Barfighter_FallingAfterPushState_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_FallingAfterPushState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_FallingAfterPushState_run(ScriptState *pSS);
void M09_M09_Barfighter_GetUpAfterKnockoutState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_GetUpAfterKnockoutState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_GetUpAfterKnockoutState_run(ScriptState *pSS);
void M09_M09_Barfighter_BarFightState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState_on_actorhurt(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState_on_disarm(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState_on_ragdollinwater(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_BarFightState_run(ScriptState *pSS);
f32 M09_M09_Barfighter_UpdateDistanceBand(ScriptState *pSS);
f32 M09_M09_Barfighter_root_enter(ScriptState *pSS);
f32 M09_M09_Barfighter_ReactToPerceivedEvent(ScriptState *pSS);
f32 M09_M09_Barfighter_RespondToSuspiciousSound(ScriptState *pSS);
f32 M09_M09_Barfighter_ApplaudHitmanState_destroy(ScriptState *pSS);
f32 M09_M09_Barfighter_ApplaudHitmanState_run(ScriptState *pSS);
f32 M09_M09_Barfighter_BarFightState2_enter(ScriptState *pSS);
f32 M09_M09_Barfighter_BarFightState2_destroy(ScriptState *pSS);
void M09_M09_Barfighter_BarFightState2_on_m09_begindance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState2_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState2_on_m09_stopdancing(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState2_on_m09_waspushed(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_BarFightState2_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_BarFightState2_run(ScriptState *pSS);
f32 M09_M09_Barfighter_ChaseAndPunchTargetState_enter(ScriptState *pSS);
f32 M09_M09_Barfighter_ChaseAndPunchTargetState_destroy(ScriptState *pSS);
void M09_M09_Barfighter_ChaseAndPunchTargetState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_ChaseAndPunchTargetState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_ChaseAndPunchTargetState_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_ChaseAndPunchTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_PunchTarget(ScriptState *pSS);
f32 M09_M09_Barfighter_ChaseAndPunchTargetState_run(ScriptState *pSS);
void M09_M09_Barfighter_Imports(ScriptState *pSS);
f32 M09_M09_Barfighter_PlayGestureAnimations(ScriptState *pSS);
void M09_M09_Barfighter_LaughState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_LaughState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_LaughState_run(ScriptState *pSS);
void M09_M09_Barfighter_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_on_m09_exithmboat(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_WalkToFightSpotState_enter(ScriptState *pSS);
f32 M09_M09_Barfighter_WalkToFightSpotState_run(ScriptState *pSS);
f32 M09_M09_Barfighter_root_run(ScriptState *pSS);
void M09_M09_Barfighter_StaticImports(ScriptState *pSS);
void M09_M09_Barfighter_Initialize(void);
f32 M09_M09_Barfighter_PairUpFightersState_enter(ScriptState *pSS);
void M09_M09_Barfighter_PairUpFightersState_on_m09_getreadytodance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_PairUpFightersState_on_m09_gofight(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_PairUpFightersState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_PairUpFightersState_run(ScriptState *pSS);
f32 M09_M09_Barfighter_PairUpFighters(ScriptState *pSS);
void M09_M09_Barfighter_UnpackResources(ScriptState *pSS);
void M09_M09_Barfighter_UnpackStaticResources(ScriptState *pSS);
void M09_M09_Barfighter_WaitForPartnerReadyState_on_m09_readytodance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_WaitForPartnerReadyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_WaitForPartnerReadyState_run(ScriptState *pSS);
void M09_M09_Barfighter_AnswerReadyToDanceState_on_m09_begindance(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_AnswerReadyToDanceState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_AnswerReadyToDanceState_run(ScriptState *pSS);
f32 M09_M09_Barfighter_WatchFightState_enter(ScriptState *pSS);
f32 M09_M09_Barfighter_WatchFightState_destroy(ScriptState *pSS);
void M09_M09_Barfighter_WatchFightState_on_m09_stopwatchfight(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_WatchFightState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_WatchFightState_run(ScriptState *pSS);
f32 M09_M09_Barfighter_DamageReactionState_enter(ScriptState *pSS);
f32 M09_M09_Barfighter_DamageReactionState_destroy(ScriptState *pSS);
void M09_M09_Barfighter_DamageReactionState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_actorhurt(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_disarm(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_enterzombiestate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_on_resumefromzombie(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_DamageReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_DamageReactionState_run(ScriptState *pSS);
void M09_M09_Barfighter_HurtReactionAnimationState_on_enterhumanshieldstate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Barfighter_HurtReactionAnimationState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Barfighter_HurtReactionAnimationState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Barfighter_functions[] = {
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
    &M09_M09_Barfighter_ReactToPerceivedEvent_fc,
    &Alllevels_Civilian_ReactToVisibleBody_fc,
    &M09_M09_Barfighter_RespondToSuspiciousSound_fc,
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
    &M09_M09_Barfighter_PlayGestureAnimations_fc,
    &M09_M09_Civilian_PlayStandAnimation_fc,
    &M09_M09_Civilian_LookAtTargetUnlessFighting_fc,
    &M09_M09_Barfighter_UpdateDistanceBand_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_StartHurtReaction = 68
};
static const STATECONTROLLER *const M09_M09_Barfighter_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Human_UnconsciousState,
    &Alllevels_Basefunc_DeadState,
    &M09_M09_Barfighter_BarFightState,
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
    &M09_M09_Barfighter_DamageReactionState,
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
    &M09_M09_Barfighter_WatchFightState,
    &M09_M09_Barfighter_WaitForPartnerReadyState,
    &M09_M09_Barfighter_BarFightState2,
    &M09_M09_Barfighter_LaughState,
};
enum {
    VState_DeadState = 3,
    VState_BarFightState = 4
};
const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState_enter_fc = { M09_M09_Barfighter_BarFightState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_FallingAfterPushState_enter_fc = { M09_M09_Barfighter_FallingAfterPushState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_FallingAfterPushState_run_fc = { M09_M09_Barfighter_FallingAfterPushState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_GetUpAfterKnockoutState_run_fc = { M09_M09_Barfighter_GetUpAfterKnockoutState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState_run_fc = { M09_M09_Barfighter_BarFightState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_UpdateDistanceBand_fc = { M09_M09_Barfighter_UpdateDistanceBand, sizeof(M09_M09_Barfighter_UpdateDistanceBand_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_UpdateDistanceBand_Frame, distancetoobject), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_root_enter_fc = { M09_M09_Barfighter_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_ReactToPerceivedEvent_fc = { M09_M09_Barfighter_ReactToPerceivedEvent, sizeof(M09_M09_Barfighter_ReactToPerceivedEvent_Frame), 0, 0 };
typedef struct {
    LocalVarEntry header;
    ZSC_EVENT unknown14;
} M09_M09_Barfighter_BarFightState2_run_Frame;
typedef char check_m09_m09_barfighter_barfightstate2_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_BarFightState2_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame;
typedef char check_m09_m09_barfighter_chaseandpunchtargetstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT watchEvent;
} M09_M09_Barfighter_ChaseAndPunchTargetState_enter_Frame;
typedef char check_m09_m09_barfighter_chaseandpunchtargetstate_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_ChaseAndPunchTargetState_enter_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT watchEvent;
} M09_M09_Barfighter_PairUpFightersState_enter_Frame;
typedef char check_m09_m09_barfighter_pairupfightersstate_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_PairUpFightersState_enter_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_RESPONDTOSUSPICIOUSSOUND_ARGUMENTS
} M09_M09_Barfighter_RespondToSuspiciousSound_Frame;
typedef char check_m09_m09_barfighter_respondtosuspicioussound_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_RespondToSuspiciousSound_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} M09_M09_Barfighter_WatchFightState_destroy_Frame;
typedef char check_m09_m09_barfighter_watchfightstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_WatchFightState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 barFight01A;
    u16 barFight01B;
    u16 barFight02A;
    u16 barFight02B;
    u16 barFight01AStop;
    u16 barFight01BStop;
    u16 clap;
    u16 riseFromBackFast;
} M09_M09_Barfighter_PlayGestureAnimations_Frame;
typedef char check_m09_m09_barfighter_playgestureanimations_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_PlayGestureAnimations_Frame) == 0x24) ? 1 : -1];

const FUNCTIONCONTROLLER M09_M09_Barfighter_RespondToSuspiciousSound_fc = { M09_M09_Barfighter_RespondToSuspiciousSound, sizeof(M09_M09_Barfighter_RespondToSuspiciousSound_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_ApplaudHitmanState_destroy_fc = { M09_M09_Barfighter_ApplaudHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_ApplaudHitmanState_run_fc = { M09_M09_Barfighter_ApplaudHitmanState_run, sizeof(M09_M09_Barfighter_ApplaudHitmanState_run_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_ApplaudHitmanState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState2_enter_fc = { M09_M09_Barfighter_BarFightState2_enter, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} M09_M09_Barfighter_BarFightState2_destroy_Frame;
typedef char check_m09_m09_barfighter_barfightstate2_destroy_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_BarFightState2_destroy_Frame) == 0x18) ? 1 : -1];
static unsigned short M09_M09_Barfighter_BarFightState2_destroy_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M09_M09_Barfighter_BarFightState2_destroy_Frame, nextState), SC_MEMBER_END(M09_M09_Barfighter_BarFightState2_destroy_Frame, nextState), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState2_destroy_fc = { M09_M09_Barfighter_BarFightState2_destroy, sizeof(M09_M09_Barfighter_BarFightState2_destroy_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_BarFightState2_destroy_Frame, nextState), M09_M09_Barfighter_BarFightState2_destroy_fc_strings };
static unsigned short M09_M09_Barfighter_BarFightState2_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Barfighter_BarFightState2_run_Frame, unknown14), SC_MEMBER_END(M09_M09_Barfighter_BarFightState2_run_Frame, unknown14.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Barfighter_BarFightState2_run_fc = { M09_M09_Barfighter_BarFightState2_run, sizeof(M09_M09_Barfighter_BarFightState2_run_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_BarFightState2_run_Frame, unknown14), M09_M09_Barfighter_BarFightState2_run_fc_strings };
static unsigned short M09_M09_Barfighter_ChaseAndPunchTargetState_enter_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Barfighter_ChaseAndPunchTargetState_enter_Frame, watchEvent), SC_MEMBER_END(M09_M09_Barfighter_ChaseAndPunchTargetState_enter_Frame, watchEvent.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Barfighter_ChaseAndPunchTargetState_enter_fc = { M09_M09_Barfighter_ChaseAndPunchTargetState_enter, sizeof(M09_M09_Barfighter_ChaseAndPunchTargetState_enter_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_ChaseAndPunchTargetState_enter_Frame, watchEvent), M09_M09_Barfighter_ChaseAndPunchTargetState_enter_fc_strings };
static unsigned short M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame, nextState), SC_MEMBER_END(M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame, nextState), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_fc = { M09_M09_Barfighter_ChaseAndPunchTargetState_destroy, sizeof(M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame, nextState), M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Barfighter_PunchTarget_fc = { M09_M09_Barfighter_PunchTarget, sizeof(M09_M09_Barfighter_PunchTarget_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_PunchTarget_Frame, unknown1B), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_ChaseAndPunchTargetState_run_fc = { M09_M09_Barfighter_ChaseAndPunchTargetState_run, sizeof(M09_M09_Barfighter_ChaseAndPunchTargetState_run_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_ChaseAndPunchTargetState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_PlayGestureAnimations_fc = { M09_M09_Barfighter_PlayGestureAnimations, sizeof(M09_M09_Barfighter_PlayGestureAnimations_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_PlayGestureAnimations_Frame, barFight01A), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_LaughState_run_fc = { M09_M09_Barfighter_LaughState_run, sizeof(M09_M09_Barfighter_LaughState_run_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_LaughState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_WalkToFightSpotState_enter_fc = { M09_M09_Barfighter_WalkToFightSpotState_enter, sizeof(M09_M09_Barfighter_WalkToFightSpotState_enter_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_WalkToFightSpotState_enter_Frame, opponentScript), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_WalkToFightSpotState_run_fc = { M09_M09_Barfighter_WalkToFightSpotState_run, sizeof(M09_M09_Barfighter_WalkToFightSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_WalkToFightSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_root_run_fc = { M09_M09_Barfighter_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Barfighter_PairUpFightersState_enter_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Barfighter_PairUpFightersState_enter_Frame, watchEvent), SC_MEMBER_END(M09_M09_Barfighter_PairUpFightersState_enter_Frame, watchEvent.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Barfighter_PairUpFightersState_enter_fc = { M09_M09_Barfighter_PairUpFightersState_enter, sizeof(M09_M09_Barfighter_PairUpFightersState_enter_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_PairUpFightersState_enter_Frame, watchEvent), M09_M09_Barfighter_PairUpFightersState_enter_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Barfighter_PairUpFightersState_run_fc = { M09_M09_Barfighter_PairUpFightersState_run, sizeof(M09_M09_Barfighter_PairUpFightersState_run_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_PairUpFightersState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_PairUpFighters_fc = { M09_M09_Barfighter_PairUpFighters, sizeof(M09_M09_Barfighter_PairUpFighters_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_PairUpFighters_Frame, listIndex), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_WaitForPartnerReadyState_run_fc = { M09_M09_Barfighter_WaitForPartnerReadyState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_AnswerReadyToDanceState_run_fc = { M09_M09_Barfighter_AnswerReadyToDanceState_run, sizeof(M09_M09_Barfighter_AnswerReadyToDanceState_run_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_AnswerReadyToDanceState_run_Frame, retryCount), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_WatchFightState_enter_fc = { M09_M09_Barfighter_WatchFightState_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Barfighter_WatchFightState_destroy_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M09_M09_Barfighter_WatchFightState_destroy_Frame, nextState), SC_MEMBER_END(M09_M09_Barfighter_WatchFightState_destroy_Frame, nextState), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Barfighter_WatchFightState_destroy_fc = { M09_M09_Barfighter_WatchFightState_destroy, sizeof(M09_M09_Barfighter_WatchFightState_destroy_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_WatchFightState_destroy_Frame, nextState), M09_M09_Barfighter_WatchFightState_destroy_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Barfighter_WatchFightState_run_fc = { M09_M09_Barfighter_WatchFightState_run, sizeof(M09_M09_Barfighter_WatchFightState_run_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_WatchFightState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_DamageReactionState_enter_fc = { M09_M09_Barfighter_DamageReactionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_DamageReactionState_destroy_fc = { M09_M09_Barfighter_DamageReactionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_DamageReactionState_run_fc = { M09_M09_Barfighter_DamageReactionState_run, sizeof(M09_M09_Barfighter_DamageReactionState_run_Frame), SC_LOCALS_SIZE(M09_M09_Barfighter_DamageReactionState_run_Frame, pollCount), 0 };
const FUNCTIONCONTROLLER M09_M09_Barfighter_HurtReactionAnimationState_run_fc = { M09_M09_Barfighter_HurtReactionAnimationState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Barfighter_root = { &M09_M09_Barfighter_root_run_fc, &M09_M09_Barfighter_root_enter_fc, 0, 0, M09_M09_Barfighter_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_FallingAfterPushState = { &M09_M09_Barfighter_FallingAfterPushState_run_fc, &M09_M09_Barfighter_FallingAfterPushState_enter_fc, 0, M09_M09_Barfighter_FallingAfterPushState_messages, M09_M09_Barfighter_functions, 3, 7, &M09_M09_Barfighter_BarFightState, 0 };
const STATECONTROLLER M09_M09_Barfighter_GetUpAfterKnockoutState = { &M09_M09_Barfighter_GetUpAfterKnockoutState_run_fc, 0, 0, M09_M09_Barfighter_GetUpAfterKnockoutState_messages, M09_M09_Barfighter_functions, 3, 7, &M09_M09_Barfighter_BarFightState, 0 };
const STATECONTROLLER M09_M09_Barfighter_BarFightState = { &M09_M09_Barfighter_BarFightState_run_fc, &M09_M09_Barfighter_BarFightState_enter_fc, 0, M09_M09_Barfighter_BarFightState_messages, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_ApplaudHitmanState = { &M09_M09_Barfighter_ApplaudHitmanState_run_fc, 0, &M09_M09_Barfighter_ApplaudHitmanState_destroy_fc, 0, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_BarFightState2 = { &M09_M09_Barfighter_BarFightState2_run_fc, &M09_M09_Barfighter_BarFightState2_enter_fc, &M09_M09_Barfighter_BarFightState2_destroy_fc, M09_M09_Barfighter_BarFightState2_messages, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_ChaseAndPunchTargetState = { &M09_M09_Barfighter_ChaseAndPunchTargetState_run_fc, &M09_M09_Barfighter_ChaseAndPunchTargetState_enter_fc, &M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_fc, M09_M09_Barfighter_ChaseAndPunchTargetState_messages, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_LaughState = { &M09_M09_Barfighter_LaughState_run_fc, 0, 0, M09_M09_Barfighter_LaughState_messages, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_WalkToFightSpotState = { &M09_M09_Barfighter_WalkToFightSpotState_run_fc, &M09_M09_Barfighter_WalkToFightSpotState_enter_fc, 0, 0, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_PairUpFightersState = { &M09_M09_Barfighter_PairUpFightersState_run_fc, &M09_M09_Barfighter_PairUpFightersState_enter_fc, 0, M09_M09_Barfighter_PairUpFightersState_messages, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_WaitForPartnerReadyState = { &M09_M09_Barfighter_WaitForPartnerReadyState_run_fc, 0, 0, M09_M09_Barfighter_WaitForPartnerReadyState_messages, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_AnswerReadyToDanceState = { &M09_M09_Barfighter_AnswerReadyToDanceState_run_fc, 0, 0, M09_M09_Barfighter_AnswerReadyToDanceState_messages, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_WatchFightState = { &M09_M09_Barfighter_WatchFightState_run_fc, &M09_M09_Barfighter_WatchFightState_enter_fc, &M09_M09_Barfighter_WatchFightState_destroy_fc, M09_M09_Barfighter_WatchFightState_messages, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_DamageReactionState = { &M09_M09_Barfighter_DamageReactionState_run_fc, &M09_M09_Barfighter_DamageReactionState_enter_fc, &M09_M09_Barfighter_DamageReactionState_destroy_fc, M09_M09_Barfighter_DamageReactionState_messages, M09_M09_Barfighter_functions, 2, 7, &M09_M09_Barfighter_root, 0 };
const STATECONTROLLER M09_M09_Barfighter_HurtReactionAnimationState = { &M09_M09_Barfighter_HurtReactionAnimationState_run_fc, 0, 0, M09_M09_Barfighter_HurtReactionAnimationState_messages, M09_M09_Barfighter_functions, 3, 7, &M09_M09_Barfighter_DamageReactionState, 0 };
static const SCRIPTIMPORT M09_M09_Barfighter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_01_A;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_01_B;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_02_A;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_02_B;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_01_A_Stop;
extern anim M09_M09_Barfighter_savedAnim__Special_BarFight_01_B_Stop;
extern anim M09_M09_Barfighter_savedAnim__Special_Clap;
extern anim M09_M09_Barfighter_savedAnim_Crouch_Rise_From_Back_Fast;
extern u32 M09_M09_Barfighter_savedFighterList;
extern u32 M09_M09_Barfighter_savedSpectatorList;
extern u8 M09_M09_Barfighter_savedFightInProgress;
extern u8 M09_M09_Barfighter_savedNextFighter;
extern u32 M09_M09_Barfighter_savedCurrentFighter;
extern u32 M09_M09_Barfighter_savedCurrentOpponent;
extern u8 M09_M09_Barfighter_savedHitmanInside;
extern u32 M09_M09_Barfighter_savedStatic15;
static const SAVEGAMESTATICS M09_M09_Barfighter_statics[] = { { SGST_RAW, sizeof(M09_M09_Barfighter_savedAnim__Special_BarFight_01_A), &M09_M09_Barfighter_savedAnim__Special_BarFight_01_A }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedAnim__Special_BarFight_01_B), &M09_M09_Barfighter_savedAnim__Special_BarFight_01_B }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedAnim__Special_BarFight_02_A), &M09_M09_Barfighter_savedAnim__Special_BarFight_02_A }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedAnim__Special_BarFight_02_B), &M09_M09_Barfighter_savedAnim__Special_BarFight_02_B }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedAnim__Special_BarFight_01_A_Stop), &M09_M09_Barfighter_savedAnim__Special_BarFight_01_A_Stop }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedAnim__Special_BarFight_01_B_Stop), &M09_M09_Barfighter_savedAnim__Special_BarFight_01_B_Stop }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedAnim__Special_Clap), &M09_M09_Barfighter_savedAnim__Special_Clap }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedAnim_Crouch_Rise_From_Back_Fast), &M09_M09_Barfighter_savedAnim_Crouch_Rise_From_Back_Fast }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedFighterList), &M09_M09_Barfighter_savedFighterList }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedSpectatorList), &M09_M09_Barfighter_savedSpectatorList }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedFightInProgress), &M09_M09_Barfighter_savedFightInProgress }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedNextFighter), &M09_M09_Barfighter_savedNextFighter }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedCurrentFighter), &M09_M09_Barfighter_savedCurrentFighter }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedCurrentOpponent), &M09_M09_Barfighter_savedCurrentOpponent }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedHitmanInside), &M09_M09_Barfighter_savedHitmanInside }, { SGST_RAW, sizeof(M09_M09_Barfighter_savedStatic15), &M09_M09_Barfighter_savedStatic15 }, { SGST_END, 0, 0 } };
typedef struct {
    union {
        s32 fallFlags;
        struct {
            u8 : 1;
            u8 ragdollHandled : 1;
            u8 resumed : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 fallDamage;
    f32 fallDistance;
    v3 endPosition;
    v3 startPosition;
    u8 unknown24[24];
} M09_M09_Barfighter_FallingAfterPushState_Variables;
typedef char check_m09_m09_barfighter_fallingafterpushstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_FallingAfterPushState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 ragdollInWater : 1;
            u8 flag0_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 damageTaken;
    u8 unknown8[52];
} M09_M09_Barfighter_BarFightState_Variables;
typedef char check_m09_m09_barfighter_barfightstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_BarFightState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u8 reactionFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
        };
    };
    u8 reactionFlagsPad[3];
    u8 unknown4[56];
} M09_M09_Barfighter_DamageReactionState_Variables;
typedef char check_m09_m09_barfighter_damagereactionstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Barfighter_DamageReactionState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M09_M09_Barfighter_FallingAfterPushState_Variables fallingAfterPushState;
    M09_M09_Barfighter_BarFightState_Variables barFightState;
    M09_M09_Barfighter_DamageReactionState_Variables damageReactionState;
    M09_M09_Civilian_StateVariables inherited;
} M09_M09_Barfighter_StateVariables;

const SCRIPTCREATOR __ob_script_M09_M09_Barfighter = {
    "M09_M09_Barfighter",
    sizeof(M09_M09_Barfighter_Variables),
    sizeof(M09_M09_Barfighter_StateVariables),
    &M09_M09_Barfighter_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Barfighter_virtual_states,
    M09_M09_Barfighter_ProcessMessage,
    M09_M09_Barfighter_Initialize,
    M09_M09_Barfighter_statics,
    M09_M09_Barfighter_Imports,
    M09_M09_Barfighter_StaticImports,
    M09_M09_Barfighter_UnpackResources,
    M09_M09_Barfighter_UnpackStaticResources,
    M09_M09_Barfighter_properties
};



f32 M09_M09_Barfighter_BarFightState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_BarFightState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->damageTaken = 0;
        pStateVariables->flag0_2 = 0;
        pStateVariables->ragdollInWater = 0;
        pStateVariables->flag0_0 = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Barfighter_FallingAfterPushState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_FallingAfterPushState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->fallDistance = 0.0f;
        ScriptImports.Zgeom__Getposition(&pStateVariables->startPosition, pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Barfighter_FallingAfterPushState_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData) {
    f32 fallDistance;
    s32 characterType;
    M09_M09_Barfighter_FallingAfterPushState_Variables *pStateVariables;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pStateVariables = pSS->m_pStateVariables;
    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Zgeom__Getposition(&pStateVariables->endPosition, pSS->m_rThis);
    fallDistance = pStateVariables->startPosition.y - pStateVariables->endPosition.y;
    pStateVariables->fallDistance = fallDistance;
    pStateVariables->fallDamage = (s32)((f32)pStateVariables->fallDamage + (fallDistance * 0.05f));
    if (200.0f < fallDistance) {
        characterType = pScriptVariables->characterType;
        if ((characterType == eCharacterType_Enemy) || (characterType == eCharacterType_Target) || (characterType == eCharacterType_Policeman)) {
            ScriptImports.Silevelcontrol__Incpusheddeath();
        }
        ScriptImports.Silevelcontrol__Incaccidentkill(pSS->m_rThis);
        pStateVariables->fallDamage += 0x3E8;
    }
    pStateVariables->resumed = 1;
    M09_M09_Barfighter_BarFightState_messages(pSS, msg, pData);
}

void M09_M09_Barfighter_FallingAfterPushState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_resumescript:
        M09_M09_Barfighter_FallingAfterPushState_on_resumescript(pSS, msg, pData);
        return;
    }
    M09_M09_Barfighter_BarFightState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M09_M09_Barfighter_FallingAfterPushState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 result;
    u32 self;
    M09_M09_Barfighter_FallingAfterPushState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (!ScriptImports.Zactor__Isragdollactive(pSS->m_rThis, pSS->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.05f;
        }
check_ragdoll_fall:
        if (ScriptImports.Zactor__Isragdollactive(pSS->m_rThis, pSS->m_rThis) != 0 && !(pStateVariables->fallFlags & 2)) {
            if (!(200.0f <= pStateVariables->fallDistance)) {
                if (__ob_rt_check_timeout(pSS, 9)) {
                    return 0.0f;
                }
            case 9:
                ScriptImports.Zgeom__Getposition(&pStateVariables->endPosition, pSS->m_rThis);
                pFrame->m_lFunctionIndex = 10;
                pStateVariables->fallDistance = pStateVariables->startPosition.y - pStateVariables->endPosition.y;
                return 0.05f;
            }
        case 11:
resume_script:
            self = pSS->m_rThis;
            SF.SendScriptCommand(self, MSG_resumescript, NULL, self);
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        case 12:
        case 13:
        case 14:
        case 16:
            if (__ob_rt_check_timeout(pSS, 15)) {
                return 0.0f;
            }
        case 15:
            result = 1e+07f;
            pFrame->m_lFunctionIndex = 16;
            return result;
            return 0.0f;
        }
        goto resume_script;
        return 0.0f;
    case 6:
    case 7:
    case 8:
        goto check_ragdoll_fall;
    case 10:
        if (ScriptImports.Silevelcontrol__Isactorinwaterbox(pSS->m_rThis)) {
            pStateVariables->ragdollHandled = 1;
        }
        goto check_ragdoll_fall;
    case 17:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M09_M09_Barfighter_GetUpAfterKnockoutState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_GetUpAfterKnockoutState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actorunconscious:
        M09_M09_Barfighter_GetUpAfterKnockoutState_on_actorunconscious(pSS, msg, pData);
        return;
    }
    M09_M09_Barfighter_BarFightState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Barfighter_GetUpAfterKnockoutState_run_Children;

f32 M09_M09_Barfighter_GetUpAfterKnockoutState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Barfighter_GetUpAfterKnockoutState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Barfighter_GetUpAfterKnockoutState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = M09_M09_Barfighter_savedAnim_Crouch_Rise_From_Back_Fast;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Barfighter_ChaseAndPunchTargetState;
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

void M09_M09_Barfighter_BarFightState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Barfighter_BarFightState_Variables *state = pSS->m_pStateVariables;
    const ScriptActorDamage *damage = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    f32 totalDamage = (f32)(state->damageTaken += damage->idamage);
    if (ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis) < totalDamage) {
        ((ScriptStateChangeArguments *)frame)->target =
            SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, frame, 0x14, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M09_M09_Barfighter_BarFightState_on_actorhurt(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_actorhurt_Payload *payload = pData;

    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_StartHurtReaction)->m_lInputSize;
    Alllevels_Basefunc_StartHurtReaction_Frame *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    frame->anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, payload->animName);
    __ob_rt_call(pSS, &frame->header, 0x15, SC_VIRTUAL_FUNCTION(pSS, VSlot_StartHurtReaction));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

typedef union {
    Alllevels_Basefunc_SetAlertTarget_Frame Alllevels_Basefunc_SetAlertTarget;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Barfighter_BarFightState_on_actorunconscious_Children;

void M09_M09_Barfighter_BarFightState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(M09_M09_Barfighter_BarFightState_on_actorunconscious_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->provocationCount < 2) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_GetUpAfterKnockoutState;
        __ob_rt_call_state(pSS, stateFrame, 0x12, &__ob_rt_change_state);
        pScriptVariables->provocationCount = (s8)((u8)pScriptVariables->provocationCount + 1);
    } else {
        pScriptVariables->provocationCount = 0;
        ((Alllevels_Basefunc_SetAlertTarget_Frame *)stateFrame)->actor = (s32)(Alllevels_Perceptionconverter_savedHitman);
        __ob_rt_call(pSS, stateFrame, 0x13, &Alllevels_Basefunc_SetAlertTarget_fc);
    }
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_BarFightState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_BarFightState_on_disarm(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Barfighter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->isArmed = 0;
}

void M09_M09_Barfighter_BarFightState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M09_M09_Barfighter_BarFightState_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_BarFightState_on_ragdollinwater(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Barfighter_BarFightState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->ragdollInWater = 1;
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_SetAlertTarget_Frame Alllevels_Basefunc_SetAlertTarget;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Barfighter_BarFightState_on_resumescript_Children;

void M09_M09_Barfighter_BarFightState_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData) {
    struct BarfighterVars {
        u8 pad_000[0x120];
        REF killer;
    };
    struct BarfighterState1Vars {
        ScriptFlagWord flags;
        s32 damageAmount;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct AlertTargetArgs {
        LocalVarEntry header;
        REF target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_bf_dmg_layout[(sizeof(void *) != 4 || (sizeof(struct BarfighterVars) == 0x124 && sizeof(struct BarfighterState1Vars) == 0x8 && sizeof(struct StateChangeArgs) == 0x20 && sizeof(struct AlertTargetArgs) == 0x18 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Barfighter_BarFightState_on_resumescript_Children) };

    M09_M09_Barfighter_Variables *vars = pSS->m_pScriptVariables;
    const struct BarfighterState1Vars *state = (const struct BarfighterState1Vars *)pSS->m_pStateVariables;
    LocalVarEntry *frame = SF.Alloc(CallFrameSize);
    if (frame == NULL) {
        ZDebugBreak();
    }
    if ((s32)ScriptImports.Zhm3Actor__Takedamage(pSS->m_rThis, (f32)state->damageAmount) < 0) {
        vars->killer = Alllevels_Perceptionconverter_savedHitman;
        ((struct StateChangeArgs *)frame)->state =
            SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, frame, 0x16, &__ob_rt_change_state);
    } else if (state->flags.bits.b2) {
        if (state->flags.bits.b1) {
            vars->killer = Alllevels_Perceptionconverter_savedHitman;
            ScriptImports.Silevelcontrol__Incaccidentkill(pSS->m_rThis);
            ((struct StateChangeArgs *)frame)->state =
                SC_VIRTUAL_STATE(pSS, VState_DeadState);
            __ob_rt_call_state(pSS, frame, 0x17, &__ob_rt_change_state);
        } else {
            ((volatile Alllevels_Basefunc_SetAlertTarget_Frame *)frame)->actor =
                Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, frame, 0x18, &Alllevels_Basefunc_SetAlertTarget_fc);
        }
    } else {
        struct PlayAnimArgs *animArgs = (struct PlayAnimArgs *)frame;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, frame, 0x19, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        ((struct StateChangeArgs *)frame)->state = &M09_M09_Barfighter_ChaseAndPunchTargetState;
        __ob_rt_call_state(pSS, frame, 0x1A, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M09_M09_Barfighter_BarFightState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        M09_M09_Barfighter_BarFightState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_ragdollinwater:
        M09_M09_Barfighter_BarFightState_on_ragdollinwater(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M09_M09_Barfighter_BarFightState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_actorhurt:
        M09_M09_Barfighter_BarFightState_on_actorhurt(pSS, msg, pData);
        return;
    case MSG_m09_startwatchfight:
        M09_M09_Barfighter_BarFightState_on_m09_startwatchfight(pSS, msg, pData);
        return;
    case MSG_resumescript:
        M09_M09_Barfighter_BarFightState_on_resumescript(pSS, msg, pData);
        return;
    case MSG_disarm:
        M09_M09_Barfighter_BarFightState_on_disarm(pSS, msg, pData);
        return;
    case MSG_actorunconscious:
        M09_M09_Barfighter_BarFightState_on_actorunconscious(pSS, msg, pData);
        return;
    }
    M09_M09_Barfighter_BarFightState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M09_M09_Barfighter_BarFightState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (ScriptImports.Zhm3Actor__Actorbeingpushed(pSS->m_rThis) != 0) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 1.0f;
        } else {
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 1.0f;
        }
    case 7:
        SF.SendScriptCommand(pSS->m_rThis, MSG_resumescript, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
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

f32 M09_M09_Barfighter_UpdateDistanceBand(ScriptState *pSS) {
    enum DistanceBand { DISTANCE_NEAR,
        DISTANCE_MIDDLE,
        DISTANCE_FAR,
        DISTANCE_OUT_OF_RANGE };
    typedef struct {
        u8 beforeDistanceBand[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, distanceBand)];
        enum DistanceBand distanceBand;
    } BrawlerVariables;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BrawlerVariables *variables = pSS->m_pScriptVariables;
    M09_M09_Barfighter_UpdateDistanceBand_Frame *frame = (M09_M09_Barfighter_UpdateDistanceBand_Frame *)pFrame;
    const volatile M09_M09_Barfighter_UpdateDistanceBand_Frame *saved = (const volatile M09_M09_Barfighter_UpdateDistanceBand_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        if (saved->distancetoobject <= 100.0f) {
            variables->distanceBand = DISTANCE_NEAR;
            break;
        }
        if (saved->distancetoobject <= 200.0f) {
            variables->distanceBand = DISTANCE_MIDDLE;
            break;
        }
        if (saved->distancetoobject <= 500.0f) {
            variables->distanceBand = DISTANCE_FAR;
            break;
        }
        variables->distanceBand = DISTANCE_OUT_OF_RANGE;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M09_M09_Barfighter_PlayGestureAnimations_Frame M09_M09_Barfighter_PlayGestureAnimations;
    LocalVarEntry header;
} M09_M09_Barfighter_root_enter_Children;

f32 M09_M09_Barfighter_root_enter(ScriptState *pSS) {
    typedef struct SC_GCC_LAYOUT {
        u8 beforeIdleState[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, idleState)];
        const STATECONTROLLER *idleState;
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, fighterFlags) - SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, approachSource)];
        u32 spectatorsWatching : 1;
        u32 : 7;
        s8 provocationCount;
        u8 padding[2];
        s32 distanceBand;
        u8 beforeFighterList[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, importedFighterList) - SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, importedInt2D4)];
        ScriptReference importedFighterList;
        ScriptReference importedSpectatorList;
    } BarfighterVariables;
    typedef char check_barfighter_variables[(sizeof(void *) != 4 || sizeof(BarfighterVariables) == 0x2EC) ? 1 : -1];
    enum { EnterIdle = 3 };
    REF *const fighterList = (REF *)&M09_M09_Barfighter_savedFighterList;
    REF *const spectatorList = (REF *)&M09_M09_Barfighter_savedSpectatorList;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BarfighterVariables *variables = pSS->m_pScriptVariables;
    u16 frameSize = sizeof(M09_M09_Barfighter_root_enter_Children);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child;
        if (frameSize < SC_VIRTUAL_FUNCTION(pSS, EnterIdle)->m_lInputSize) {
            frameSize = SC_VIRTUAL_FUNCTION(pSS, EnterIdle)->m_lInputSize;
        }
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->distanceBand = 0;
        variables->spectatorsWatching = 0;
        variables->provocationCount = 0;
        if (*fighterList == 0 && variables->importedFighterList != 0) {
            *fighterList = variables->importedFighterList;
            *spectatorList = variables->importedSpectatorList;
        }
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Barfighter_PlayGestureAnimations_fc);
        return SC_CONTINUE;
    case 3:
        variables->idleState = &M09_M09_Barfighter_PairUpFightersState;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, EnterIdle));
        return SC_CONTINUE;
    case 4:
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Barfighter_ReactToPerceivedEvent(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Barfighter_ReactToPerceivedEvent_Frame *frame = (M09_M09_Barfighter_ReactToPerceivedEvent_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(Alllevels_Civilian_ReactToPerceivedEvent_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Civilian_ReactToPerceivedEvent_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (frame->perception.type == ePerceptionType_BloodStain) {
            break;
        }
        ((Alllevels_Civilian_ReactToPerceivedEvent_Frame *)pFrame->m_pNextVariables)->perception = frame->perception;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToPerceivedEvent_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Barfighter_RespondToSuspiciousSound(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M09_M09_Barfighter_ApplaudHitmanState_destroy_Children;

f32 M09_M09_Barfighter_ApplaudHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Barfighter_ApplaudHitmanState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Barfighter_ApplaudHitmanState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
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

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M09_M09_Barfighter_ApplaudHitmanState_run_Children;

f32 M09_M09_Barfighter_ApplaudHitmanState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_ApplaudHitmanState_run_Frame *frame;
    Alllevels_Human_PlayStandAnimationByTension_Frame *next;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *next2;
    LocalVarEntry *next3;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Barfighter_ApplaudHitmanState_run_Children);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Barfighter_ApplaudHitmanState_run_Frame *)pFrame;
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
        next2 = (Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next2->clip = (u16)M09_M09_Barfighter_savedAnim__Special_Clap;
        *(volatile u8 *)&next2->frameFlags = *(volatile u8 *)&next2->frameFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte & 0xFE;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 4:
        frame->turnFlags = (frame->turnFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -200.0f);
        next3 = pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)next3)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)next3)->followUp = 0;
        *(volatile u8 *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)next3)->seatIndex = *(volatile u8 *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)next3)->seatIndex & ~1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte & 0xFE;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        next = (Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables;
        frame->turnFlags = (*(volatile u8 *)&frame->turnFlags & 0xFD) | (((u8)((Alllevels_Human_TurnToFaceObject_Frame *)next)->frameFlags & 1) * 2);
        next->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 7:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 8, virtualFunction);
        return SC_CONTINUE;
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
        }
        goto resume;
    }
    return 0.0f;
}

f32 M09_M09_Barfighter_BarFightState2_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Barfighter_BarFightState2_destroy(ScriptState *pSS) {
    enum { PushedStateSlot = 4 };
#define fightInProgress (*(ScriptBool *)&M09_M09_Barfighter_savedFightInProgress)
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Barfighter_Variables *variables = pSS->m_pScriptVariables;
    volatile M09_M09_Barfighter_BarFightState2_destroy_Frame *frame = (volatile M09_M09_Barfighter_BarFightState2_destroy_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->lookAtEnabled = 1;
        frame->nextState = pSS->m_pNextStateController;
        if (frame->nextState == &M09_M09_Barfighter_BarFightState2) {
            break;
        }
        if (frame->nextState != &M09_M09_Barfighter_ChaseAndPunchTargetState) {
            fightInProgress = 0;
        }
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        if (frame->nextState == SC_VIRTUAL_STATE(pSS, PushedStateSlot)) {
            SF.SendScriptCommand(variables->opponent, MSG_m09_waspushed, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        } else {
            SF.SendScriptCommand(variables->opponent, MSG_m09_stopdancing, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
        break;
    case 3:
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
#undef fightInProgress
}

void M09_M09_Barfighter_BarFightState2_on_m09_begindance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_BarFightState2;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_BarFightState2_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_BarFightState2_on_m09_stopdancing(ScriptState *pSS, ZMSG msg, void *pData) {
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
    __ob_rt_call(pSS, frame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Barfighter_BarFightState2_on_m09_waspushed(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_ChaseAndPunchTargetState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_BarFightState2_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_stopdancing:
        M09_M09_Barfighter_BarFightState2_on_m09_stopdancing(pSS, msg, pData);
        return;
    case MSG_m09_waspushed:
        M09_M09_Barfighter_BarFightState2_on_m09_waspushed(pSS, msg, pData);
        return;
    case MSG_m09_startwatchfight:
        M09_M09_Barfighter_BarFightState2_on_m09_startwatchfight(pSS, msg, pData);
        return;
    case MSG_m09_begindance:
        M09_M09_Barfighter_BarFightState2_on_m09_begindance(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M09_M09_Barfighter_BarFightState2_run_Children;

f32 M09_M09_Barfighter_BarFightState2_run(ScriptState *pSS) {
    struct BarfighterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, fighterFlags)];
        ScriptFlagWord flags;
        u8 pad_2D0[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, opponent) - SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, distanceBand)];
        REF fightPartner;
        REF fightSpot;
        anim fightClip;
        anim stopClip;
    };
    struct FightRunFrame {
        LocalVarEntry header;
        union {
            struct {
                volatile ZMSG zmsg;
                void *volatile pData;
            } fields;
            ZSC_EVENT value;
        } watchEvent;
    };
    struct FacePartnerArgs {
        LocalVarEntry header;
        REF partner;
    };
    struct PlayFightAnimArgs {
        LocalVarEntry header;
        s32 mode;
        s32 startFrame;
        anim clip;
        u8 pad_1E[2];
        uptr spot;
    };
    struct PlayStopAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_bf_s5_layout[(sizeof(void *) != 4 || (sizeof(struct BarfighterVars) == 0x2E4 && sizeof(struct FightRunFrame) == 0x1C && sizeof(struct FacePartnerArgs) == 0x18 && sizeof(struct PlayFightAnimArgs) == 0x24 && sizeof(struct PlayStopAnimArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Barfighter_BarFightState2_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BarfighterVars *vars = (struct BarfighterVars *)pSS->m_pScriptVariables;
    struct FightRunFrame *frame = (struct FightRunFrame *)pFrame;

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
        if (vars->flags.bits.b0) {
            frame->watchEvent.fields.pData = NULL;
            frame->watchEvent.fields.zmsg = MSG_m09_startwatchfight;
            ScriptImports.Zlist__Sendeventtolist_with_event(M09_M09_Barfighter_savedSpectatorList, frame->watchEvent.value);
        }
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = vars->fightPartner;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2: {
        volatile struct PlayFightAnimArgs *args = (volatile struct PlayFightAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)args;
            vargs->clip = vars->fightClip;
            vargs->spot = vars->fightSpot;
        }
        args->startFrame = 0;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)args)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (vars->flags.bits.b0) {
            SF.SendCommand(vars->fightPartner, MSG_m09_begindance, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4: {
            volatile struct PlayFightAnimArgs *args = (volatile struct PlayFightAnimArgs *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)args;
                vargs->clip = vars->fightClip;
                vargs->spot = vars->fightSpot;
            }
            args->startFrame = 0;
            ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)args)->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
            return SC_CONTINUE;
        }
        }
    case 5: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *stopArgs;
        if (vars->flags.bits.b0) {
            frame->watchEvent.fields.pData = NULL;
            frame->watchEvent.fields.zmsg = MSG_m09_stopwatchfight;
            ScriptImports.Zlist__Sendeventtolist_with_event(M09_M09_Barfighter_savedSpectatorList, frame->watchEvent.value);
            vars->flags.bits.b0 = 0;
        }
        M09_M09_Barfighter_savedFightInProgress = 0;
        stopArgs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        stopArgs->clip = vars->stopClip;
        stopArgs->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M09_M09_Barfighter_ChaseAndPunchTargetState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT watchEvent;
    } WatchFrame;
#define fightInProgress (*(ScriptBool *)&M09_M09_Barfighter_savedFightInProgress)
#define currentFighter (*(REF *)&M09_M09_Barfighter_savedCurrentFighter)
#define currentOpponent (*(REF *)&M09_M09_Barfighter_savedCurrentOpponent)
#define spectatorList M09_M09_Barfighter_savedSpectatorList
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Barfighter_Variables *variables = pSS->m_pScriptVariables;
    WatchFrame *frame = (WatchFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->spectatorsWatching = 1;
        fightInProgress = 1;
        currentFighter = pSS->m_rThis;
        currentOpponent = Alllevels_Perceptionconverter_savedHitman;
        frame->watchEvent.pData = NULL;
        frame->watchEvent.zmsg = MSG_m09_startwatchfight;
        ScriptImports.Zlist__Sendeventtolist_with_event(spectatorList, frame->watchEvent);
        variables->distanceBand = 0;
    }
    return __ob_rt_return(pSS);
#undef fightInProgress
#undef currentFighter
#undef currentOpponent
#undef spectatorList
}

f32 M09_M09_Barfighter_ChaseAndPunchTargetState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame *frame;
    const volatile M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame *)pFrame;
    vframe = (const volatile M09_M09_Barfighter_ChaseAndPunchTargetState_destroy_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->nextState = (const STATECONTROLLER *)pSS->m_pNextStateController;
        if (vframe->nextState != &M09_M09_Barfighter_BarFightState2 && vframe->nextState != &M09_M09_Barfighter_ChaseAndPunchTargetState) {
            M09_M09_Barfighter_savedFightInProgress = 0;
        }
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Barfighter_ChaseAndPunchTargetState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_ChaseAndPunchTargetState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parentCreator;
    void (*parentProcessMessage)(ScriptState *, u16, void *);

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_3:
        parentCreator = pSS->m_pMessageHandler->m_pParentCreator;
        parentProcessMessage = pSS->m_pMessageHandler->ProcessMessage;
        pSS->m_pMessageHandler = parentCreator;
        if (parentProcessMessage != NULL) {
            parentProcessMessage(pSS, msg, pData);
        } else if (parentCreator != NULL) {
            goto loop_3;
        }
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_LaughState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_ChaseAndPunchTargetState_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_ChaseAndPunchTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M09_M09_Barfighter_ChaseAndPunchTargetState_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_m09_startwatchfight:
        M09_M09_Barfighter_ChaseAndPunchTargetState_on_m09_startwatchfight(pSS, msg, pData);
        return;
    case MSG_actorunconscious:
        M09_M09_Barfighter_ChaseAndPunchTargetState_on_actorunconscious(pSS, msg, pData);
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

f32 M09_M09_Barfighter_PunchTarget(ScriptState *pSS) {
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_PunchTarget_Frame *frame;
    volatile M09_M09_Barfighter_PunchTarget_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Barfighter_PunchTarget_Frame *)pFrame;
    vframe = (volatile M09_M09_Barfighter_PunchTarget_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_TurnToFaceObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        *(volatile sptr *)&next->target = (sptr)vframe->target;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next)->quickTurnByte | 1;
        *(volatile f32 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnResultFlags = (frame->turnResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zhm3Actor__Punch(pSS->m_rThis);
        pFrame->m_lFunctionIndex = 3;
        return 1.0f;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M09_M09_Barfighter_PunchTarget_Frame M09_M09_Barfighter_PunchTarget;
    M09_M09_Barfighter_UpdateDistanceBand_Frame M09_M09_Barfighter_UpdateDistanceBand;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Barfighter_ChaseAndPunchTargetState_run_Children;

f32 M09_M09_Barfighter_ChaseAndPunchTargetState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BarfighterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, distanceBand)];
        s32 fightPhase;
    };
    struct CombatRunFrame {
        LocalVarEntry header;
        volatile FlagBits8 lookFlags;
        u8 pad_15[3];
        volatile s32 approachResult;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct AttackTargetArgs {
        LocalVarEntry header;
        REF target;
    };
    struct ApproachTargetArgs {
        LocalVarEntry header;
        s32 result;
        f32 moveSpeed;
        f32 stopDist;
        REF target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct LookAtTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    typedef char check_bf_s6_layout[(sizeof(void *) != 4 || (sizeof(struct BarfighterVars) == 0x2D4 && sizeof(struct CombatRunFrame) == 0x1C && sizeof(struct StateChangeArgs) == 0x20 && sizeof(struct AttackTargetArgs) == 0x18 && sizeof(struct ApproachTargetArgs) == 0x28 && sizeof(struct LookAtTargetArgs) == 0x20)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Barfighter_ChaseAndPunchTargetState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BarfighterVars *vars = (const struct BarfighterVars *)pSS->m_pScriptVariables;
    struct CombatRunFrame *frame = (struct CombatRunFrame *)pFrame;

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
        if (!M09_M09_Barfighter_savedHitmanInside) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M09_M09_Barfighter_LaughState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Barfighter_UpdateDistanceBand_fc);
        return SC_CONTINUE;
    case 3: {
        s32 phase = vars->fightPhase;
        if (phase == 0) {
            ((struct AttackTargetArgs *)pFrame->m_pNextVariables)->target =
                Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 4, &M09_M09_Barfighter_PunchTarget_fc);
            return SC_CONTINUE;
        } else if (phase == 1 || phase == 2) {
            volatile struct ApproachTargetArgs *args =
                (volatile struct ApproachTargetArgs *)pFrame->m_pNextVariables;
            args->target = Alllevels_Perceptionconverter_savedHitman;
            args->stopDist = -100.0f;
            args->callback = NULL;
            args->moveSpeed = 20.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        } else {
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    }
    case 5: {
        struct ApproachTargetArgs *approachArgs = (struct ApproachTargetArgs *)pFrame->m_pNextVariables;
        volatile struct LookAtTargetArgs *lookArgs = (volatile struct LookAtTargetArgs *)approachArgs;
        frame->approachResult = approachArgs->result;
        lookArgs->target = Alllevels_Perceptionconverter_savedHitman;
        lookArgs->flags.b0 = 1;
        ((struct LookAtTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 6:
        frame->lookFlags.b0 = ((const struct LookAtTargetArgs *)pFrame->m_pNextVariables)->result.b0;
    case 4:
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

void M09_M09_Barfighter_Imports(ScriptState *pSS) {
    M09_M09_Barfighter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->state8NextState, sizeof(pScriptVariables->state8NextState));
    SF.Input(&pScriptVariables->opponent, sizeof(pScriptVariables->opponent));
    SF.Input(&pScriptVariables->importedInt2D4, sizeof(pScriptVariables->importedInt2D4));
    SF.Input(&pScriptVariables->importedFighterList, sizeof(pScriptVariables->importedFighterList));
    SF.Input(&pScriptVariables->importedSpectatorList, sizeof(pScriptVariables->importedSpectatorList));
}


f32 M09_M09_Barfighter_PlayGestureAnimations(ScriptState *pSS) {
    Alllevels_Basefunc_ResolveAnimationId_Frame *next;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next2;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next3;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next4;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next5;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next6;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next7;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next8;
    LocalVarEntry *pFrame;
    volatile M09_M09_Barfighter_PlayGestureAnimations_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M09_M09_Barfighter_PlayGestureAnimations_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next8 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        *(const char **)&next8->name = "/_Special/BarFight_01_A";
        next8->currentClip = M09_M09_Barfighter_savedAnim__Special_BarFight_01_A;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        *(const char **)&next->name = "/_Special/BarFight_01_B";
        vframe->barFight01A = (u16)next->result;
        M09_M09_Barfighter_savedAnim__Special_BarFight_01_A = vframe->barFight01A;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Barfighter_savedAnim__Special_BarFight_01_B;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        *(const char **)&next2->name = "/_Special/BarFight_02_A";
        vframe->barFight01B = next2->result;
        M09_M09_Barfighter_savedAnim__Special_BarFight_01_B = vframe->barFight01B;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Barfighter_savedAnim__Special_BarFight_02_A;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 4:
        next3 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        *(const char **)&next3->name = "/_Special/BarFight_02_B";
        vframe->barFight02A = next3->result;
        M09_M09_Barfighter_savedAnim__Special_BarFight_02_A = vframe->barFight02A;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Barfighter_savedAnim__Special_BarFight_02_B;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 5:
        next4 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        *(const char **)&next4->name = "/_Special/BarFight_01_A_Stop";
        vframe->barFight02B = next4->result;
        M09_M09_Barfighter_savedAnim__Special_BarFight_02_B = vframe->barFight02B;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Barfighter_savedAnim__Special_BarFight_01_A_Stop;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 6:
        next5 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        *(const char **)&next5->name = "/_Special/BarFight_01_B_Stop";
        vframe->barFight01AStop = next5->result;
        M09_M09_Barfighter_savedAnim__Special_BarFight_01_A_Stop = vframe->barFight01AStop;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Barfighter_savedAnim__Special_BarFight_01_B_Stop;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 7:
        next6 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        *(const char **)&next6->name = "/_Special/Clap";
        vframe->barFight01BStop = next6->result;
        M09_M09_Barfighter_savedAnim__Special_BarFight_01_B_Stop = vframe->barFight01BStop;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Barfighter_savedAnim__Special_Clap;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 8:
        next7 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        *(const char **)&next7->name = "/Crouch_Rise/From_Back_Fast";
        vframe->clap = next7->result;
        M09_M09_Barfighter_savedAnim__Special_Clap = vframe->clap;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Barfighter_savedAnim_Crouch_Rise_From_Back_Fast;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 9:
        vframe->riseFromBackFast = ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->result;
        M09_M09_Barfighter_savedAnim_Crouch_Rise_From_Back_Fast = vframe->riseFromBackFast;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Barfighter_LaughState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_LaughState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actorunconscious:
        M09_M09_Barfighter_LaughState_on_actorunconscious(pSS, msg, pData);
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
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Barfighter_LaughState_run_Children;

f32 M09_M09_Barfighter_LaughState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_LaughState_run_Frame *frame;
    volatile M09_M09_Barfighter_LaughState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Barfighter_LaughState_run_Children);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Barfighter_LaughState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Barfighter_LaughState_run_Frame *)pFrame;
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
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        vframe->turnFlags = (frame->turnFlags & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M09/Oneliners/RandomRedneckLaughs/M09_RRL_01WGM");
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->clip = M09_M09_Civilian_savedAnim_AI_Point_Direction;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->from = 0.0f;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->to = 35.0f;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 4, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

void M09_M09_Barfighter_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_BarFightState);
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_FallingAfterPushState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Barfighter_savedHitmanInside = 1;
}

void M09_M09_Barfighter_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Barfighter_savedHitmanInside = 0;
}

void M09_M09_Barfighter_on_m09_exithmboat(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_ApplaudHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_WatchFightState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    s32 perceptionType;

    perceptionType = payload->type;
    if ((perceptionType != ePerceptionType_Sound_FootStep) && (perceptionType != ePerceptionType_BloodStain) && (perceptionType != ePerceptionType_Sound_HitmanSuspicious)) {
        if (perceptionType != ePerceptionType_Sound_HitmanThreatening) {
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
}

void M09_M09_Barfighter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M09_M09_Barfighter_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m09_exithmboat:
        M09_M09_Barfighter_on_m09_exithmboat(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M09_M09_Barfighter_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_actorpushed:
        M09_M09_Barfighter_on_actorpushed(pSS, msg, pData);
        return;
    case MSG_m09_startwatchfight:
        M09_M09_Barfighter_on_m09_startwatchfight(pSS, msg, pData);
        return;
    case MSG_actorpushedfalling:
        M09_M09_Barfighter_on_actorpushedfalling(pSS, msg, pData);
        return;
    case MSG_perception:
        M09_M09_Barfighter_on_perception(pSS, msg, pData);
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

f32 M09_M09_Barfighter_WalkToFightSpotState_enter(ScriptState *pSS) {
    typedef struct SC_GCC_LAYOUT {
        u8 beforeOpponent[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, opponent)];
        REF opponent;
        u8 beforeFightAnimation[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, fightAnimation) - SC_MEMBER_END(M09_M09_Barfighter_Variables, opponent)];
        anim fightAnimation;
        anim fightStopAnimation;
    } BarfighterVariables;
    typedef char check_barfighter_variables[(sizeof(void *) != 4 || sizeof(BarfighterVariables) == 0x2E4) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Barfighter_Variables *variables = pSS->m_pScriptVariables;
    M09_M09_Barfighter_WalkToFightSpotState_enter_Frame *frame = (M09_M09_Barfighter_WalkToFightSpotState_enter_Frame *)pFrame;
    ScriptState *opponentState;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->opponentScript = SF.FindScriptStateByRef(variables->opponent, "m09.m09_barfighter");
        if (ScriptImports.Engine__Random() < 0.5f) {
            variables->fightAnimation = M09_M09_Barfighter_savedAnim__Special_BarFight_01_A;
            opponentState = SF.GetAlienScriptState(frame->opponentScript);
            if (opponentState == NULL) {
                return SC_TERMINATE;
            }
            ((BarfighterVariables *)opponentState->m_pScriptVariables)->fightAnimation = M09_M09_Barfighter_savedAnim__Special_BarFight_01_B;
        } else {
            variables->fightAnimation = M09_M09_Barfighter_savedAnim__Special_BarFight_02_A;
            opponentState = SF.GetAlienScriptState(frame->opponentScript);
            if (opponentState == NULL) {
                return SC_TERMINATE;
            }
            ((BarfighterVariables *)opponentState->m_pScriptVariables)->fightAnimation = M09_M09_Barfighter_savedAnim__Special_BarFight_02_B;
        }
        variables->fightStopAnimation = M09_M09_Barfighter_savedAnim__Special_BarFight_01_A_Stop;
        opponentState = SF.GetAlienScriptState(frame->opponentScript);
        if (opponentState == NULL) {
            return SC_TERMINATE;
        }
        ((BarfighterVariables *)opponentState->m_pScriptVariables)->fightStopAnimation = M09_M09_Barfighter_savedAnim__Special_BarFight_01_B_Stop;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Barfighter_WalkToFightSpotState_run_Children;

f32 M09_M09_Barfighter_WalkToFightSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_WalkToFightSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Barfighter_WalkToFightSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Barfighter_WalkToFightSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Barfighter_WalkToFightSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->opponent;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state8NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Barfighter_WaitForPartnerReadyState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M09_M09_Barfighter_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Barfighter_root_enter_fc);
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

void M09_M09_Barfighter_StaticImports(ScriptState *pSS) {
}

void M09_M09_Barfighter_Initialize(void) {
    M09_M09_Barfighter_savedAnim__Special_BarFight_01_A = 0;
    M09_M09_Barfighter_savedAnim__Special_BarFight_01_B = 0;
    M09_M09_Barfighter_savedAnim__Special_BarFight_02_A = 0;
    M09_M09_Barfighter_savedAnim__Special_BarFight_02_B = 0;
    M09_M09_Barfighter_savedAnim__Special_BarFight_01_A_Stop = 0;
    M09_M09_Barfighter_savedAnim__Special_BarFight_01_B_Stop = 0;
    M09_M09_Barfighter_savedAnim__Special_Clap = 0;
    M09_M09_Barfighter_savedAnim_Crouch_Rise_From_Back_Fast = 0;
    M09_M09_Barfighter_savedFightInProgress = 0;
    M09_M09_Barfighter_savedNextFighter = 0;
    M09_M09_Barfighter_savedHitmanInside = 0;
    M09_M09_Barfighter_savedStatic15 = 0;
}

f32 M09_M09_Barfighter_PairUpFightersState_enter(ScriptState *pSS) {
    void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
        &ScriptImports.Zlist__Sendeventtolist_with_event;
#define spectatorList (*(REF *)&M09_M09_Barfighter_savedSpectatorList)
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Barfighter_Variables *variables = pSS->m_pScriptVariables;
    M09_M09_Barfighter_PairUpFightersState_enter_Frame *frame = (M09_M09_Barfighter_PairUpFightersState_enter_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->spectatorsWatching) {
            frame->watchEvent.pData = NULL;
            frame->watchEvent.zmsg = MSG_m09_stopwatchfight;
            (*sendEventToList)(spectatorList, frame->watchEvent);
            variables->spectatorsWatching = 0;
        }
    }
    return __ob_rt_return(pSS);
#undef spectatorList
}

void M09_M09_Barfighter_PairUpFightersState_on_m09_getreadytodance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_AnswerReadyToDanceState;
    __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_PairUpFightersState_on_m09_gofight(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_WalkToFightSpotState;
    __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_PairUpFightersState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_gofight:
        M09_M09_Barfighter_PairUpFightersState_on_m09_gofight(pSS, msg, pData);
        return;
    case MSG_m09_getreadytodance:
        M09_M09_Barfighter_PairUpFightersState_on_m09_getreadytodance(pSS, msg, pData);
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
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M09_M09_Barfighter_PairUpFighters_Frame M09_M09_Barfighter_PairUpFighters;
} M09_M09_Barfighter_PairUpFightersState_run_Children;

f32 M09_M09_Barfighter_PairUpFightersState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_PairUpFightersState_run_Frame *frame;
    LocalVarEntry *next;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    LocalVarEntry *child;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Barfighter_PairUpFightersState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Barfighter_PairUpFightersState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Barfighter_PairUpFightersState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next2->target = SC_ARGUMENT_WORD(pScriptVariables->loungeSpot);
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user | 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (!(M09_M09_Barfighter_savedFightInProgress & 0xFF)) {
            M09_M09_Barfighter_savedFightInProgress = 1;
            __ob_rt_call(pSS, pFrame, 5, &M09_M09_Barfighter_PairUpFighters_fc);
            return SC_CONTINUE;
        }
    case 5:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    case 6:
    case 7:
    case 9:
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M09_M09_Barfighter_PairUpFighters(ScriptState *pSS) {
    typedef struct SC_GCC_LAYOUT {
        u8 beforeOpponent[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, opponent)];
        REF opponent;
    } BarfighterVariables;
#define pairingFighterList M09_M09_Barfighter_savedFighterList
#define pairingNextFighter M09_M09_Barfighter_savedNextFighter
#define pairingFighter M09_M09_Barfighter_savedCurrentFighter
#define pairingOpponent M09_M09_Barfighter_savedCurrentOpponent
    LocalVarEntry *pFrame;
    volatile M09_M09_Barfighter_PairUpFighters_Frame *frame;
    ScriptState *fighterState;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile M09_M09_Barfighter_PairUpFighters_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->fighter = 0;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        frame->index = pairingNextFighter;
        frame->listIndex = 0;
        for (;;) {
            if (frame->listIndex >= ScriptImports.Zlist__Getcount(pairingFighterList)) {
                break;
            }
            frame->fighter = ScriptImports.Zlist__Getref(pairingFighterList, frame->index);
            frame->fighterActor = frame->fighter;
            if (frame->fighter != 0 && ScriptImports.Zactor__Isdead(frame->fighterActor) == 0 && ScriptImports.Zactor__Isunconscious(frame->fighterActor) == 0) {
                frame->fighterScript = SF.FindScriptStateByRef(frame->fighter, "m09.m09_barfighter");
                fighterState = SF.GetAlienScriptState(frame->fighterScript);
                if (fighterState == NULL) {
                    return SC_TERMINATE;
                }
                frame->opponent = ((const BarfighterVariables *)fighterState->m_pScriptVariables)->opponent;
                if (((const BarfighterVariables *)fighterState->m_pScriptVariables)->opponent != 0 && ScriptImports.Zactor__Isdead(frame->opponent) == 0 && ScriptImports.Zactor__Isunconscious(frame->opponent) == 0) {
                    break;
                }
            }
            frame->fighter = 0;
            frame->index++;
            if (frame->index == ScriptImports.Zlist__Getcount(pairingFighterList)) {
                frame->index = 0;
            }
            frame->listIndex++;
        }
        if (frame->fighter != 0) {
            pairingFighter = frame->fighter;
            frame->fighterScript = SF.FindScriptStateByRef(frame->fighter, "m09.m09_barfighter");
            fighterState = SF.GetAlienScriptState(frame->fighterScript);
            if (fighterState == NULL) {
                return SC_TERMINATE;
            }
            pairingOpponent = ((const BarfighterVariables *)fighterState->m_pScriptVariables)->opponent;
            if ((s8)++pairingNextFighter >= ScriptImports.Zlist__Getcount(pairingFighterList)) {
                pairingNextFighter = 0;
            }
            SF.SendScriptCommand(pairingFighter, MSG_m09_gofight, NULL, pSS->m_rThis);
            SF.SendScriptCommand(pairingOpponent, MSG_m09_getreadytodance, NULL, pSS->m_rThis);
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
#undef pairingFighterList
#undef pairingNextFighter
#undef pairingFighter
#undef pairingOpponent
}

void M09_M09_Barfighter_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Barfighter_UnpackStaticResources(ScriptState *pSS) {
}

void M09_M09_Barfighter_WaitForPartnerReadyState_on_m09_readytodance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    SF.SendScriptCommand(pScriptVariables->opponent, MSG_m09_begindance, NULL, pSS->m_rThis);
    pScriptVariables->spectatorsWatching = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_BarFightState2;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_WaitForPartnerReadyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_readytodance:
        M09_M09_Barfighter_WaitForPartnerReadyState_on_m09_readytodance(pSS, msg, pData);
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

f32 M09_M09_Barfighter_WaitForPartnerReadyState_run(ScriptState *pSS) {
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

void M09_M09_Barfighter_AnswerReadyToDanceState_on_m09_begindance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_BarFightState2;
    __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_AnswerReadyToDanceState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_begindance:
        M09_M09_Barfighter_AnswerReadyToDanceState_on_m09_begindance(pSS, msg, pData);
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M09_M09_Barfighter_AnswerReadyToDanceState_run_Children;

f32 M09_M09_Barfighter_AnswerReadyToDanceState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BarfighterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Barfighter_Variables, opponent)];
        REF fightPartner;
        REF fightSpot;
    };
    struct WaitForFightFrame {
        LocalVarEntry header;
        volatile u8 retryCount;
        u8 pad_15[3];
        volatile s32 moveResult;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_bf_s11_layout[(sizeof(void *) != 4 || (sizeof(struct BarfighterVars) == 0x2E0 && sizeof(struct WaitForFightFrame) == 0x1C && sizeof(struct FaceTargetArgs) == 0x18 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Barfighter_AnswerReadyToDanceState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BarfighterVars *vars = (const struct BarfighterVars *)pSS->m_pScriptVariables;
    struct WaitForFightFrame *frame = (struct WaitForFightFrame *)pFrame;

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
        ((struct FaceTargetArgs *)pFrame->m_pNextVariables)->target = vars->fightPartner;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2: {
        volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->spot = vars->fightSpot;
        moveArgs->callback = NULL;
        moveArgs->moveFlags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct MoveToSpotArgs *moveArgs = (struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)moveArgs;
        frame->moveResult = moveArgs->result;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->retryCount = 0;
    case 5:
    case 9:
retry_loop:
        if ((s8)frame->retryCount < 20) {
            SF.SendScriptCommand(vars->fightPartner, MSG_m09_readytodance, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.25f;
        }
    case 10:
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 7:
    case 8:
        frame->retryCount++;
        if (!__ob_rt_check_timeout(pSS, 9)) {
            goto retry_loop;
        }
        return 0.0f;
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

f32 M09_M09_Barfighter_WatchFightState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->spectatorsWatching = 0;
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Barfighter_WatchFightState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_WatchFightState_destroy_Frame *frame;
    const volatile M09_M09_Barfighter_WatchFightState_destroy_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Barfighter_WatchFightState_destroy_Frame *)pFrame;
    vframe = (const volatile M09_M09_Barfighter_WatchFightState_destroy_Frame *)pFrame;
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
        pScriptVariables->lookAtEnabled = 1;
        frame->nextState = (const STATECONTROLLER *)pSS->m_pNextStateController;
        if (vframe->nextState != &M09_M09_Barfighter_WatchFightState) {
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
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

void M09_M09_Barfighter_WatchFightState_on_m09_stopwatchfight(ScriptState *pSS, ZMSG msg, void *pData) {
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

void M09_M09_Barfighter_WatchFightState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_stopwatchfight:
        M09_M09_Barfighter_WatchFightState_on_m09_stopwatchfight(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M09_M09_Barfighter_WatchFightState_run_Children;

f32 M09_M09_Barfighter_WatchFightState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct WatchFightFrame {
        LocalVarEntry header;
        volatile FlagBits8 watchFlags;
    };
    struct EnableWatchArgs {
        LocalVarEntry header;
        FlagBits8 flags;
    };
    struct ClapAnimArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15;
        anim clip;
    };
    struct FaceFighterArgs {
        LocalVarEntry header;
        uptr fighter;
    };
    struct LookAtFighterArgs {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr fighter;
    };
    typedef char check_bf_s12_layout[(sizeof(void *) != 4 || (sizeof(struct WatchFightFrame) == 0x18 && sizeof(struct EnableWatchArgs) == 0x18 && sizeof(struct ClapAnimArgs) == 0x18 && sizeof(struct FaceFighterArgs) == 0x18 && sizeof(struct LookAtFighterArgs) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Barfighter_WatchFightState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct WatchFightFrame *frame = (struct WatchFightFrame *)pFrame;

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
        ((volatile struct EnableWatchArgs *)pFrame->m_pNextVariables)->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 2: {
        volatile struct ClapAnimArgs *clapArgs = (volatile struct ClapAnimArgs *)pFrame->m_pNextVariables;
        clapArgs->clip = M09_M09_Barfighter_savedAnim__Special_Clap;
        clapArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 4:
    case 5:
    case 11:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        if (ScriptImports.Engine__Random() < 0.5f) {
            ((struct FaceFighterArgs *)pFrame->m_pNextVariables)->fighter = M09_M09_Barfighter_savedCurrentFighter;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 7: {
            volatile struct LookAtFighterArgs *lookArgs =
                (volatile struct LookAtFighterArgs *)pFrame->m_pNextVariables;
            lookArgs->fighter = M09_M09_Barfighter_savedCurrentFighter;
            lookArgs->flags.b0 = 0;
            ((struct LookAtFighterArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 8:
            frame->watchFlags.b1 = ((const struct LookAtFighterArgs *)pFrame->m_pNextVariables)->result.b0;
        } else {
            ((struct FaceFighterArgs *)pFrame->m_pNextVariables)->fighter = M09_M09_Barfighter_savedCurrentOpponent;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 9: {
            volatile struct LookAtFighterArgs *lookArgs =
                (volatile struct LookAtFighterArgs *)pFrame->m_pNextVariables;
            lookArgs->fighter = M09_M09_Barfighter_savedCurrentOpponent;
            lookArgs->flags.b0 = 0;
            ((struct LookAtFighterArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 10:
            frame->watchFlags.b0 = ((const struct LookAtFighterArgs *)pFrame->m_pNextVariables)->result.b0;
        }
        pFrame->m_lFunctionIndex = 11;
        return 5.0f;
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

f32 M09_M09_Barfighter_DamageReactionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_DamageReactionState_Variables *pStateVariables;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->reactionFlags |= 1;
        pScriptVariables->isRagdollWaiting = 1;
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        if (ScriptImports.Zhm3Actor__Enableubholdanim(pSS->m_rThis) != 0) {
            ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
        } else {
            pStateVariables->reactionFlags &= 0xFE;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Barfighter_DamageReactionState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Barfighter_DamageReactionState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        if (!(pStateVariables->reactionFlags & 1)) {
            break;
        }
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Barfighter_DamageReactionState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->idamage > 0) {
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_DamageReactionState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_DamageReactionState_on_actorhurt(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_actorhurt_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->reactionAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, payload->animName);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_HurtReactionAnimationState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_DamageReactionState_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_BarFightState);
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_DamageReactionState_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_FallingAfterPushState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_DamageReactionState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_DamageReactionState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_DamageReactionState_on_disarm(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Barfighter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->isArmed = 0;
}

void M09_M09_Barfighter_DamageReactionState_on_enterzombiestate(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Barfighter_DamageReactionState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M09_M09_Barfighter_DamageReactionState_on_m09_startwatchfight(ScriptState *pSS, ZMSG msg, void *pData) {
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Barfighter_DamageReactionState_on_resumefromzombie_Children;

void M09_M09_Barfighter_DamageReactionState_on_resumefromzombie(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(M09_M09_Barfighter_DamageReactionState_on_resumefromzombie_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    {
        Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *args = (Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)stateFrame;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->playbackMode = ANIMCON_StopMatching;
    }
    __ob_rt_call(pSS, stateFrame, 7, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Barfighter_ChaseAndPunchTargetState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_DamageReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordamage:
        M09_M09_Barfighter_DamageReactionState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_lnkanimend:
        M09_M09_Barfighter_DamageReactionState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_actorpushedfalling:
        M09_M09_Barfighter_DamageReactionState_on_actorpushedfalling(pSS, msg, pData);
        return;
    case MSG_actorpushed:
        M09_M09_Barfighter_DamageReactionState_on_actorpushed(pSS, msg, pData);
        return;
    case MSG_enterzombiestate:
        M09_M09_Barfighter_DamageReactionState_on_enterzombiestate(pSS, msg, pData);
        return;
    case MSG_actorhurt:
        M09_M09_Barfighter_DamageReactionState_on_actorhurt(pSS, msg, pData);
        return;
    case MSG_actordead:
        M09_M09_Barfighter_DamageReactionState_on_actordead(pSS, msg, pData);
        return;
    case MSG_m09_startwatchfight:
        M09_M09_Barfighter_DamageReactionState_on_m09_startwatchfight(pSS, msg, pData);
        return;
    case MSG_disarm:
        M09_M09_Barfighter_DamageReactionState_on_disarm(pSS, msg, pData);
        return;
    case MSG_resumefromzombie:
        M09_M09_Barfighter_DamageReactionState_on_resumefromzombie(pSS, msg, pData);
        return;
    case MSG_actorunconscious:
        M09_M09_Barfighter_DamageReactionState_on_actorunconscious(pSS, msg, pData);
        return;
    }
    M09_M09_Barfighter_DamageReactionState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Barfighter_DamageReactionState_run_Children;

f32 M09_M09_Barfighter_DamageReactionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Barfighter_DamageReactionState_run_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Barfighter_DamageReactionState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Barfighter_DamageReactionState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Barfighter_DamageReactionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        frame->pollCount = 0;
    case 3:
    case 4:
poll_ragdoll:
        if (frame->pollCount >= 20 &&
            ScriptImports.Zactor__Isragdollactive(pSS->m_rThis, pSS->m_rThis) == 0) {
            goto leave_ragdoll;
        }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1.0f;
    case 6:
        ++frame->pollCount;
        goto poll_ragdoll;
    case 7:
leave_ragdoll:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target =
            SC_VIRTUAL_STATE(pSS, VState_DeadState);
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

void M09_M09_Barfighter_HurtReactionAnimationState_on_enterhumanshieldstate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_HeldAsHumanShieldState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Barfighter_HurtReactionAnimationState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_enterhumanshieldstate:
        M09_M09_Barfighter_HurtReactionAnimationState_on_enterhumanshieldstate(pSS, msg, pData);
        return;
    }
    M09_M09_Barfighter_DamageReactionState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Barfighter_HurtReactionAnimationState_run_Children;

f32 M09_M09_Barfighter_HurtReactionAnimationState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *calleeController;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 reactionAnimation2;
    M09_M09_Barfighter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Barfighter_HurtReactionAnimationState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Barfighter_HurtReactionAnimationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        reactionAnimation2 = pScriptVariables->reactionAnimation;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = reactionAnimation2;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        calleeController = &Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, calleeController);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Barfighter_ChaseAndPunchTargetState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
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
