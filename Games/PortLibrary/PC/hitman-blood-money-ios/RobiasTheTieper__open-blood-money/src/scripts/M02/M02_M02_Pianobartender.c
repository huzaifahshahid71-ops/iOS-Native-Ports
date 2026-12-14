#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M02_M02_PIANOBARTENDER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 bartenderFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 flag290_1 : 1; \
            u8 flag290_2 : 1; \
            u8 portRequested : 1; \
            u8 guestServeRequested : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF drinkGuest; \
    REF aphrodisiacDrink; \
    REF barCounterSpot; \
    ScriptReference piano; \
    REF bottle; \
    REF bottleSpot; \
    REF santaSuit; \
    REF waiterSuitA; \
    REF waiterSuitB; \
    REF glass; \
    REF glassSpot; \
    REF actionTarget; \
    anim pourAnimation; \
    u16 standAnim; \
    REF secondMarker; \
    REF firstMarker;

typedef struct {
    M02_M02_PIANOBARTENDER_VARIABLES
} M02_M02_Pianobartender_Variables;
typedef char check_m02_m02_pianobartender_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_Variables) == 0x2d0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptReference target;
    union {
        u8 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
        };
    };
    u8 flags18Pad[3];
    s32 dirX;
    s32 dirY;
    s32 dirZ;
    v3 position;
    u32 targetObject;
} M02_M02_Pianobartender_TurnToFaceObjectDirection_Frame;
typedef char check_m02_m02_pianobartender_turntofaceobjectdirection_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_TurnToFaceObjectDirection_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 idleRoll;
} M02_M02_Pianobartender_ChooseIdleBehavior_Frame;
typedef char check_m02_m02_pianobartender_chooseidlebehavior_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_ChooseIdleBehavior_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptReference target;
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 direction;
    s32 unknown20;
    s32 unknown24;
    v3 position;
    u32 unknown34;
} M02_M02_Pianobartender_F182_Frame;
typedef char check_m02_m02_pianobartender_f182_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_F182_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
    u32 marker;
} M02_M02_Pianobartender_TeleportToFirstMarker_Frame;
typedef char check_m02_m02_pianobartender_teleporttofirstmarker_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_TeleportToFirstMarker_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
    u32 marker;
} M02_M02_Pianobartender_TeleportToSecondMarker_Frame;
typedef char check_m02_m02_pianobartender_teleporttosecondmarker_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_TeleportToSecondMarker_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 progress;
    u8 unknown15[3];
    f32 offerRoll;
    REF placedObject;
} M02_M02_Pianobartender_ServeDrinkState_run_Frame;
typedef char check_m02_m02_pianobartender_servedrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_ServeDrinkState_run_Frame) == 0x20) ? 1 : -1];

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
    f32 randomRoll;
    REF currentSuit;
} M02_M02_Pianobartender_ChatWithHitmanState_run_Frame;
typedef char check_m02_m02_pianobartender_chatwithhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_ChatWithHitmanState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M02_M02_Pianobartender_RespondToPortRequestState_run_Frame;
typedef char check_m02_m02_pianobartender_respondtoportrequeststate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_RespondToPortRequestState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M02_M02_Pianobartender_WalkToPianoState_run_Frame;
typedef char check_m02_m02_pianobartender_walktopianostate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pianobartender_WalkToPianoState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_CopyActorToReference_fc;
extern const STATECONTROLLER Alllevels_Human_UnconsciousState;
extern const STATECONTROLLER Alllevels_Human_ZombieState;
extern const STATECONTROLLER Alllevels_Human_RagdollWaitState;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M02_M02_Pianobartender_BehindBarIdleState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_BehindBarIdleState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_BehindBarIdleState_run_fc;
const STATECONTROLLER M02_M02_Pianobartender_BehindBarIdleState;
const STATECONTROLLER M02_M02_Pianobartender_state1;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ServeDrinkState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ServeDrinkState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ServeDrinkState_run_fc;
const STATECONTROLLER M02_M02_Pianobartender_ServeDrinkState;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ChatWithHitmanState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ChatWithHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ChatWithHitmanState_run_fc;
const STATECONTROLLER M02_M02_Pianobartender_ChatWithHitmanState;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_RespondToPortRequestState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_RespondToPortRequestState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_RespondToPortRequestState_run_fc;
const STATECONTROLLER M02_M02_Pianobartender_RespondToPortRequestState;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_WalkToPianoState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_WalkToPianoState_run_fc;
const STATECONTROLLER M02_M02_Pianobartender_WalkToPianoState;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ChooseIdleBehavior_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_TeleportToFirstMarker_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_TeleportToSecondMarker_fc;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_root_run_fc;
const STATECONTROLLER M02_M02_Pianobartender_root;
const FUNCTIONCONTROLLER M02_M02_Pianobartender_TurnToFaceObjectDirection_fc;
f32 M02_M02_Pianobartender_BehindBarIdleState_enter(ScriptState *pSS);
f32 M02_M02_Pianobartender_BehindBarIdleState_destroy(ScriptState *pSS);
f32 M02_M02_Pianobartender_BehindBarIdleState_run(ScriptState *pSS);
void M02_M02_Pianobartender_BehindBarIdleState_on_evm02_serveguestreq(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pianobartender_BehindBarIdleState_on_evm02_wantport(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pianobartender_BehindBarIdleState_on_m02_talktobartender(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pianobartender_BehindBarIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Pianobartender_ServeDrinkState_enter(ScriptState *pSS);
f32 M02_M02_Pianobartender_ServeDrinkState_destroy(ScriptState *pSS);
f32 M02_M02_Pianobartender_ServeDrinkState_run(ScriptState *pSS);
f32 M02_M02_Pianobartender_ChatWithHitmanState_enter(ScriptState *pSS);
f32 M02_M02_Pianobartender_ChatWithHitmanState_destroy(ScriptState *pSS);
f32 M02_M02_Pianobartender_ChatWithHitmanState_run(ScriptState *pSS);
f32 M02_M02_Pianobartender_RespondToPortRequestState_enter(ScriptState *pSS);
f32 M02_M02_Pianobartender_RespondToPortRequestState_destroy(ScriptState *pSS);
f32 M02_M02_Pianobartender_RespondToPortRequestState_run(ScriptState *pSS);
f32 M02_M02_Pianobartender_WalkToPianoState_enter(ScriptState *pSS);
f32 M02_M02_Pianobartender_WalkToPianoState_run(ScriptState *pSS);
f32 M02_M02_Pianobartender_ChooseIdleBehavior(ScriptState *pSS);
f32 M02_M02_Pianobartender_root_enter(ScriptState *pSS);
void M02_M02_Pianobartender_Imports(ScriptState *pSS);
void M02_M02_Pianobartender_on_evm02_govsoninjacuzzi(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Pianobartender_TeleportToFirstMarker(ScriptState *pSS);
f32 M02_M02_Pianobartender_TeleportToSecondMarker(ScriptState *pSS);
void M02_M02_Pianobartender_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Pianobartender_root_run(ScriptState *pSS);
void M02_M02_Pianobartender_StaticImports(ScriptState *pSS);
void M02_M02_Pianobartender_Initialize(void);
f32 M02_M02_Pianobartender_TurnToFaceObjectDirection(ScriptState *pSS);
void M02_M02_Pianobartender_UnpackResources(ScriptState *pSS);
void M02_M02_Pianobartender_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Pianobartender_functions[] = {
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
    &M02_M02_Pianobartender_TeleportToFirstMarker_fc,
    &M02_M02_Pianobartender_TurnToFaceObjectDirection_fc,
};
static const STATECONTROLLER *const M02_M02_Pianobartender_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M02_M02_Pianobartender_BehindBarIdleState_enter_fc = { M02_M02_Pianobartender_BehindBarIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_BehindBarIdleState_destroy_fc = { M02_M02_Pianobartender_BehindBarIdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_BehindBarIdleState_run_fc = { M02_M02_Pianobartender_BehindBarIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ServeDrinkState_enter_fc = { M02_M02_Pianobartender_ServeDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ServeDrinkState_destroy_fc = { M02_M02_Pianobartender_ServeDrinkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ServeDrinkState_run_fc = { M02_M02_Pianobartender_ServeDrinkState_run, sizeof(M02_M02_Pianobartender_ServeDrinkState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pianobartender_ServeDrinkState_run_Frame, progress), 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ChatWithHitmanState_enter_fc = { M02_M02_Pianobartender_ChatWithHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ChatWithHitmanState_destroy_fc = { M02_M02_Pianobartender_ChatWithHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ChatWithHitmanState_run_fc = { M02_M02_Pianobartender_ChatWithHitmanState_run, sizeof(M02_M02_Pianobartender_ChatWithHitmanState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pianobartender_ChatWithHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_RespondToPortRequestState_enter_fc = { M02_M02_Pianobartender_RespondToPortRequestState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_RespondToPortRequestState_destroy_fc = { M02_M02_Pianobartender_RespondToPortRequestState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_RespondToPortRequestState_run_fc = { M02_M02_Pianobartender_RespondToPortRequestState_run, sizeof(M02_M02_Pianobartender_RespondToPortRequestState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pianobartender_RespondToPortRequestState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_WalkToPianoState_enter_fc = { M02_M02_Pianobartender_WalkToPianoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_WalkToPianoState_run_fc = { M02_M02_Pianobartender_WalkToPianoState_run, sizeof(M02_M02_Pianobartender_WalkToPianoState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pianobartender_WalkToPianoState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_ChooseIdleBehavior_fc = { M02_M02_Pianobartender_ChooseIdleBehavior, sizeof(M02_M02_Pianobartender_ChooseIdleBehavior_Frame), SC_LOCALS_SIZE(M02_M02_Pianobartender_ChooseIdleBehavior_Frame, idleRoll), 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_root_enter_fc = { M02_M02_Pianobartender_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_TeleportToFirstMarker_fc = { M02_M02_Pianobartender_TeleportToFirstMarker, sizeof(M02_M02_Pianobartender_TeleportToFirstMarker_Frame), SC_LOCALS_SIZE(M02_M02_Pianobartender_TeleportToFirstMarker_Frame, direction), 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_TeleportToSecondMarker_fc = { M02_M02_Pianobartender_TeleportToSecondMarker, sizeof(M02_M02_Pianobartender_TeleportToSecondMarker_Frame), SC_LOCALS_SIZE(M02_M02_Pianobartender_TeleportToSecondMarker_Frame, direction), 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_root_run_fc = { M02_M02_Pianobartender_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pianobartender_TurnToFaceObjectDirection_fc = { M02_M02_Pianobartender_TurnToFaceObjectDirection, sizeof(M02_M02_Pianobartender_TurnToFaceObjectDirection_Frame), SC_LOCALS_SIZE(M02_M02_Pianobartender_TurnToFaceObjectDirection_Frame, callFlags), 0 };
const STATECONTROLLER M02_M02_Pianobartender_root = { &M02_M02_Pianobartender_root_run_fc, &M02_M02_Pianobartender_root_enter_fc, 0, 0, M02_M02_Pianobartender_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M02_M02_Pianobartender_BehindBarIdleState = { &M02_M02_Pianobartender_BehindBarIdleState_run_fc, &M02_M02_Pianobartender_BehindBarIdleState_enter_fc, &M02_M02_Pianobartender_BehindBarIdleState_destroy_fc, M02_M02_Pianobartender_BehindBarIdleState_messages, M02_M02_Pianobartender_functions, 3, 5, &M02_M02_Pianobartender_state1, 0 };
const STATECONTROLLER M02_M02_Pianobartender_state1 = { &SuspendState_run_fc, 0, 0, M02_M02_Pianobartender_BehindBarIdleState_messages, M02_M02_Pianobartender_functions, 2, 5, &M02_M02_Pianobartender_root, 0 };
const STATECONTROLLER M02_M02_Pianobartender_ServeDrinkState = { &M02_M02_Pianobartender_ServeDrinkState_run_fc, &M02_M02_Pianobartender_ServeDrinkState_enter_fc, &M02_M02_Pianobartender_ServeDrinkState_destroy_fc, M02_M02_Pianobartender_BehindBarIdleState_messages, M02_M02_Pianobartender_functions, 3, 5, &M02_M02_Pianobartender_state1, 0 };
const STATECONTROLLER M02_M02_Pianobartender_ChatWithHitmanState = { &M02_M02_Pianobartender_ChatWithHitmanState_run_fc, &M02_M02_Pianobartender_ChatWithHitmanState_enter_fc, &M02_M02_Pianobartender_ChatWithHitmanState_destroy_fc, M02_M02_Pianobartender_BehindBarIdleState_messages, M02_M02_Pianobartender_functions, 3, 5, &M02_M02_Pianobartender_state1, 0 };
const STATECONTROLLER M02_M02_Pianobartender_RespondToPortRequestState = { &M02_M02_Pianobartender_RespondToPortRequestState_run_fc, &M02_M02_Pianobartender_RespondToPortRequestState_enter_fc, &M02_M02_Pianobartender_RespondToPortRequestState_destroy_fc, M02_M02_Pianobartender_BehindBarIdleState_messages, M02_M02_Pianobartender_functions, 3, 5, &M02_M02_Pianobartender_state1, 0 };
const STATECONTROLLER M02_M02_Pianobartender_WalkToPianoState = { &M02_M02_Pianobartender_WalkToPianoState_run_fc, &M02_M02_Pianobartender_WalkToPianoState_enter_fc, 0, M02_M02_Pianobartender_BehindBarIdleState_messages, M02_M02_Pianobartender_functions, 3, 5, &M02_M02_Pianobartender_state1, 0 };
static const SCRIPTIMPORT M02_M02_Pianobartender_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Pianobartender_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M02_M02_Pianobartender = {
    "M02_M02_Pianobartender",
    sizeof(M02_M02_Pianobartender_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M02_M02_Pianobartender_root,
    &__ob_script_Alllevels_Civilian,
    M02_M02_Pianobartender_virtual_states,
    M02_M02_Pianobartender_ProcessMessage,
    M02_M02_Pianobartender_Initialize,
    M02_M02_Pianobartender_statics,
    M02_M02_Pianobartender_Imports,
    M02_M02_Pianobartender_StaticImports,
    M02_M02_Pianobartender_UnpackResources,
    M02_M02_Pianobartender_UnpackStaticResources,
    M02_M02_Pianobartender_properties
};

f32 M02_M02_Pianobartender_BehindBarIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Pianobartender_WalkToPianoState;
        if (!(pScriptVariables->bartenderFlags & 2)) {
            break;
        }
        SF.SendCommand(pScriptVariables->actionTarget, MSG_actionshow, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pianobartender_BehindBarIdleState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->actionTarget, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    M02_M02_Pianobartender_ChooseIdleBehavior_Frame M02_M02_Pianobartender_ChooseIdleBehavior;
} M02_M02_Pianobartender_BehindBarIdleState_run_Children;

f32 M02_M02_Pianobartender_BehindBarIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Pianobartender_BehindBarIdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Pianobartender_BehindBarIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->standAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Pianobartender_ChooseIdleBehavior_fc);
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

void M02_M02_Pianobartender_BehindBarIdleState_on_evm02_serveguestreq(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_serveguestreq_Payload *payload = pData;
    s32 drinkGuest;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    drinkGuest = payload->drinkGuest;
    pScriptVariables = pSS->m_pScriptVariables;
    if (drinkGuest != 0) {
        pScriptVariables->drinkGuest = drinkGuest;
        pScriptVariables->guestServeRequested = payload->guestServeRequested;
    }
}

void M02_M02_Pianobartender_BehindBarIdleState_on_evm02_wantport(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->portRequested = 1;
}

void M02_M02_Pianobartender_BehindBarIdleState_on_m02_talktobartender(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Pianobartender_ChatWithHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Pianobartender_BehindBarIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_wantport:
        M02_M02_Pianobartender_BehindBarIdleState_on_evm02_wantport(pSS, msg, pData);
        return;
    case MSG_evm02_serveguestreq:
        M02_M02_Pianobartender_BehindBarIdleState_on_evm02_serveguestreq(pSS, msg, pData);
        return;
    case MSG_m02_talktobartender:
        M02_M02_Pianobartender_BehindBarIdleState_on_m02_talktobartender(pSS, msg, pData);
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

f32 M02_M02_Pianobartender_ServeDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Pianobartender_ServeDrinkState;
        pScriptVariables->upperBodyLocked = 1;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pianobartender_ServeDrinkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->drinkGuest = 0;
        pScriptVariables->upperBodyLocked = 0;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pianobartender_ServeDrinkState_run_Children;

f32 M02_M02_Pianobartender_ServeDrinkState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 progress;
        f32 offerRoll;
        REF placedObject;
    } PianobartenderServeFrame;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        REF actor;
        REF item;
    } ItemTransferArguments;
    typedef struct {
        REF drink;
        REF spot;
    } ServeGuestDrinkMessage;
    enum { TookBottle = 1,
        TookGlass = 2,
        PlacedGlass = 4,
        PlacedBottle = 8 };
    enum { GuestRequestedDrink = 0x10,
        PlaySegment = 1 };
    ServeGuestDrinkMessage message;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PianobartenderServeFrame *serve = (PianobartenderServeFrame *)pFrame;
    const M02_M02_Pianobartender_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    LocalVarEntry *next;
    volatile ScriptAnimationSegmentFrame *segment;
    volatile ItemTransferArguments *transfer;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M02_M02_Pianobartender_ServeDrinkState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Pianobartender_ServeDrinkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile ScriptAnimationSegmentFrame *pourStart;

        if (variables->bartenderFlags & GuestRequestedDrink) {
            serve->offerRoll = ScriptImports.Engine__Random() * 4.0f;
            if (((volatile PianobartenderServeFrame *)serve)->offerRoll < 2.0f) {
                if (((volatile PianobartenderServeFrame *)serve)->offerRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/WaiterOffersDrink/M02_WOD_01Waiter");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/WaiterOffersDrink/M02_WOD_02Waiter");
                }
            } else {
                if (((volatile PianobartenderServeFrame *)serve)->offerRoll < 3.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/WaiterOffersDrink/M02_WOD_03Waiter");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/WaiterWantsOrder/M02_WWO_01Waiter");
                }
            }
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/WaiterOffersDrink/M02_WOD_03Waiter");
        }
        pourStart = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pourStart->clip = variables->pourAnimation;
        pourStart->mode = PlaySegment;
        pourStart->from = 0.0f;
        pourStart->to = 22.0f;
        pourStart->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 2:
        transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = variables->bottle;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        serve->progress = (serve->progress & ~TookBottle) |
            ((const volatile ItemTransferArguments *)next)->succeeded * TookBottle;
        segment = (volatile ScriptAnimationSegmentFrame *)next;
        segment->clip = variables->pourAnimation;
        segment->mode = PlaySegment;
        segment->from = 22.0f;
        segment->to = 30.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = variables->glass;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 5:
        next = pFrame->m_pNextVariables;
        serve->progress = (serve->progress & ~TookGlass) |
            ((const volatile ItemTransferArguments *)next)->succeeded * TookGlass;
        segment = (volatile ScriptAnimationSegmentFrame *)next;
        segment->clip = variables->pourAnimation;
        segment->mode = PlaySegment;
        segment->from = 30.0f;
        segment->to = 126.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 6:
        transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = variables->glass;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 7: {
        volatile ScriptAnimationSegmentFrame *pourGlass;

        serve->progress = (serve->progress & ~PlacedGlass) |
            ((const volatile ItemTransferArguments *)pFrame->m_pNextVariables)->succeeded * PlacedGlass;
        serve->placedObject = variables->glass;
        ScriptImports.Zgeom__Copyobjectposdir(((volatile PianobartenderServeFrame *)serve)->placedObject, variables->glassSpot);
        pourGlass = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pourGlass->clip = variables->pourAnimation;
        pourGlass->mode = PlaySegment;
        pourGlass->from = 126.0f;
        pourGlass->to = 148.0f;
        pourGlass->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = variables->bottle;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    case 9: {
        volatile ScriptAnimationSegmentFrame *pourBottle;

        serve->progress = (serve->progress & ~PlacedBottle) |
            ((const volatile ItemTransferArguments *)pFrame->m_pNextVariables)->succeeded * PlacedBottle;
        serve->placedObject = variables->bottle;
        ScriptImports.Zgeom__Copyobjectposdir(((volatile PianobartenderServeFrame *)serve)->placedObject, variables->bottleSpot);
        pourBottle = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pourBottle->clip = variables->pourAnimation;
        pourBottle->mode = PlaySegment;
        pourBottle->from = 148.0f;
        pourBottle->to = -1.0f;
        pourBottle->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
        message.drink = variables->glass;
        message.spot = variables->glassSpot;
        SF.SendCommand(variables->drinkGuest, MSG_evm02_serveguestdrink, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Pianobartender_BehindBarIdleState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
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

f32 M02_M02_Pianobartender_ChatWithHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Pianobartender_ChatWithHitmanState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pianobartender_ChatWithHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    M02_M02_Pianobartender_TeleportToSecondMarker_Frame M02_M02_Pianobartender_TeleportToSecondMarker;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pianobartender_ChatWithHitmanState_run_Children;

f32 M02_M02_Pianobartender_ChatWithHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 grabSucceeded;
        u8 pad15[3];
        volatile f32 randomRoll;
        volatile REF currentSuit;
    } PianoBartenderState4Frame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } AnimArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 succeeded;
        u8 pad15[3];
        uptr item;
    } GrabItemArguments;
    typedef struct {
        LocalVarEntry header;
        u8 releaseFlags;
        u8 pad15[3];
        REF item;
        REF destination;
    } PlaceItemArguments;
    enum { CallFrameSize = sizeof(M02_M02_Pianobartender_ChatWithHitmanState_run_Children),
        FlagPromotedAphrodisiac = 1,
        FlagAltLine = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Pianobartender_Variables *vars = pSS->m_pScriptVariables;
    PianoBartenderState4Frame *frame = (PianoBartenderState4Frame *)pFrame;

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
    case 1: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->currentSuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        if (frame->currentSuit == vars->santaSuit) {
            __ob_rt_call(pSS, pFrame, 3, &M02_M02_Pianobartender_TeleportToSecondMarker_fc);
            return SC_CONTINUE;
        }
        if (frame->currentSuit == vars->waiterSuitA || frame->currentSuit == vars->waiterSuitB) {
            frame->randomRoll = ScriptImports.Engine__Random();
            if (frame->randomRoll < 0.2f) {
                __ob_rt_call(pSS, pFrame, 9, &M02_M02_Pianobartender_TeleportToSecondMarker_fc);
                return SC_CONTINUE;
            }
            if (vars->bartenderFlags & FlagAltLine) {
                __ob_rt_call(pSS, pFrame, 15, &M02_M02_Pianobartender_TeleportToSecondMarker_fc);
                return SC_CONTINUE;
            }
            __ob_rt_call(pSS, pFrame, 21, &M02_M02_Pianobartender_TeleportToSecondMarker_fc);
            return SC_CONTINUE;
        }
        if (!(vars->bartenderFlags & FlagPromotedAphrodisiac)) {
            __ob_rt_call(pSS, pFrame, 27, &M02_M02_Pianobartender_TeleportToSecondMarker_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 35, &M02_M02_Pianobartender_TeleportToSecondMarker_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M02/Dialogue/SantaWantsPort/M02_SWP_02Wait");
    case 4:
    case 5:
    case 7:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.1f;
        }
    case 8:
    case 14:
    case 20:
    case 26:
    case 52:
return_to_bar:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Pianobartender_BehindBarIdleState;
        __ob_rt_call_state(pSS, pFrame, 53, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 9:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M02/Oneliners/WaiterBehindBar/M02_WBB_01Waiter");
    case 10:
    case 11:
    case 13:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        case 12:
            pFrame->m_lFunctionIndex = 13;
            return 0.1f;
        }
        goto return_to_bar;
    case 15:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M02/Oneliners/WaiterBehindBar/M02_WBB_03Waiter");
    case 16:
    case 17:
    case 19:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 18)) {
                return 0.0f;
            }
        case 18:
            pFrame->m_lFunctionIndex = 19;
            return 0.1f;
        }
        goto return_to_bar;
    case 21:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M02/Oneliners/WaiterBehindBar/M02_WBB_02Waiter");
    case 22:
    case 23:
    case 25:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 24)) {
                return 0.0f;
            }
        case 24:
            pFrame->m_lFunctionIndex = 25;
            return 0.1f;
        }
        goto return_to_bar;
    case 27:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M02/Oneliners/WaiterPromotesAphrodisiac/M02_WPA_01Waiter");
    case 28:
    case 29:
    case 31:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 30)) {
                return 0.0f;
            }
        case 30:
            pFrame->m_lFunctionIndex = 31;
            return 0.1f;
        }
    case 32:
        ((GrabItemArguments *)pFrame->m_pNextVariables)->item = vars->aphrodisiacDrink;
        __ob_rt_call(pSS, pFrame, 33, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 33: {
        GrabItemArguments *grab = (GrabItemArguments *)pFrame->m_pNextVariables;
        volatile PlaceItemArguments *place = (volatile PlaceItemArguments *)grab;
        frame->grabSucceeded.b0 = grab->succeeded.b0;
        place->item = vars->aphrodisiacDrink;
        place->destination = vars->barCounterSpot;
        place->releaseFlags |= 1;
        __ob_rt_call(pSS, pFrame, 34, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 34:
        vars->flag290_0 = 1;
        goto return_to_bar;
    case 35:
        if (0.5f < ScriptImports.Engine__Random()) {
            ScriptImports.Dialog__Startonelinerdialog(
                pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
                "/M02/Oneliners/WaiterBehindBar/M02_WBB_01Waiter");
        case 41:
        case 47:
        case 48:
        case 49:
        case 51:
wait_random_line:
            if (ScriptImports.Dialog__Isplaying()) {
                if (__ob_rt_check_timeout(pSS, 50)) {
                    return 0.0f;
                }
            case 50:
                pFrame->m_lFunctionIndex = 51;
                return 0.1f;
            }
            goto return_to_bar;
        }
        if (vars->bartenderFlags & FlagAltLine) {
            __ob_rt_call(pSS, pFrame, 36, &M02_M02_Pianobartender_TeleportToSecondMarker_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 42, &M02_M02_Pianobartender_TeleportToSecondMarker_fc);
        return SC_CONTINUE;
    case 36:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M02/Oneliners/WaiterBehindBar/M02_WBB_03Waiter");
    case 37:
    case 38:
    case 40:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 39)) {
                return 0.0f;
            }
        case 39:
            pFrame->m_lFunctionIndex = 40;
            return 0.1f;
        }
        goto wait_random_line;
    case 42:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M02/Oneliners/WaiterBehindBar/M02_WBB_02Waiter");
    case 43:
    case 44:
    case 46:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 45)) {
                return 0.0f;
            }
        case 45:
            pFrame->m_lFunctionIndex = 46;
            return 0.1f;
        }
        goto wait_random_line;
    case 53:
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

f32 M02_M02_Pianobartender_RespondToPortRequestState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Pianobartender_RespondToPortRequestState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pianobartender_RespondToPortRequestState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->portRequested = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pianobartender_RespondToPortRequestState_run_Children;

f32 M02_M02_Pianobartender_RespondToPortRequestState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_RespondToPortRequestState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Pianobartender_RespondToPortRequestState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Pianobartender_RespondToPortRequestState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Pianobartender_RespondToPortRequestState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M02/Dialogue/SantaWantsPort/M02_SWP_02Wait";
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M02_M02_Pianobartender_BehindBarIdleState;
        frame->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next)->result;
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

f32 M02_M02_Pianobartender_WalkToPianoState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Pianobartender_WalkToPianoState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M02_M02_Pianobartender_TurnToFaceObjectDirection_Frame M02_M02_Pianobartender_TurnToFaceObjectDirection;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pianobartender_WalkToPianoState_run_Children;

f32 M02_M02_Pianobartender_WalkToPianoState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        SC_POINTER_SLOT(ScriptReference) target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M02_M02_Pianobartender_WalkToPianoState_run_Frame *vframe = (volatile M02_M02_Pianobartender_WalkToPianoState_run_Frame *)pFrame;
    const M02_M02_Pianobartender_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M02_M02_Pianobartender_WalkToPianoState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Pianobartender_WalkToPianoState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = variables->piano;
        approach->callback = NULL;
        approach->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframe->approachResult =
            ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile M02_M02_Pianobartender_TurnToFaceObjectDirection_Frame *)pFrame->m_pNextVariables)->target = variables->piano;
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Pianobartender_TurnToFaceObjectDirection_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Pianobartender_BehindBarIdleState;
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

f32 M02_M02_Pianobartender_ChooseIdleBehavior(ScriptState *pSS) {
    enum { PortWanted = 8 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Pianobartender_ChooseIdleBehavior_Frame *frame = (M02_M02_Pianobartender_ChooseIdleBehavior_Frame *)pFrame;
    volatile M02_M02_Pianobartender_ChooseIdleBehavior_Frame *vframe = (volatile M02_M02_Pianobartender_ChooseIdleBehavior_Frame *)pFrame;
    const M02_M02_Pianobartender_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->bartenderFlags & PortWanted) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Pianobartender_RespondToPortRequestState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (variables->drinkGuest != 0) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Pianobartender_ServeDrinkState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (ScriptImports.Engine__Random() > 0.9f) {
            frame->idleRoll = ScriptImports.Engine__Random() * 3.0f;
            if (vframe->idleRoll < 0.66f) {
                if (vframe->idleRoll < 0.33f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/RandomStaffroomIdles/M02_RSI_01Waiter");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/RandomStaffroomIdles/M02_RSI_02Waiter");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/RandomStaffroomIdles/M02_RSI_03Waiter");
            }
        }
        break;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pianobartender_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Pianobartender_Variables *pScriptVariables;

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
        pScriptVariables->standAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Stand");
        pScriptVariables->pourAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pour_Drink");
        pScriptVariables->drinkGuest = 0;
        pScriptVariables->idleState = &M02_M02_Pianobartender_WalkToPianoState;
        pScriptVariables->flag290_0 = 0;
        pScriptVariables->flag290_1 = 1;
        pScriptVariables->flag290_2 = 1;
        pScriptVariables->portRequested = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Pianobartender_Imports(ScriptState *pSS) {
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->actionTarget, sizeof(pScriptVariables->actionTarget));
    SF.Input(&pScriptVariables->aphrodisiacDrink, sizeof(pScriptVariables->aphrodisiacDrink));
    SF.Input(&pScriptVariables->barCounterSpot, sizeof(pScriptVariables->barCounterSpot));
    SF.Input(&pScriptVariables->piano, sizeof(pScriptVariables->piano));
    SF.Input(&pScriptVariables->santaSuit, sizeof(pScriptVariables->santaSuit));
    SF.Input(&pScriptVariables->waiterSuitA, sizeof(pScriptVariables->waiterSuitA));
    SF.Input(&pScriptVariables->waiterSuitB, sizeof(pScriptVariables->waiterSuitB));
    SF.Input(&pScriptVariables->glass, sizeof(pScriptVariables->glass));
    SF.Input(&pScriptVariables->glassSpot, sizeof(pScriptVariables->glassSpot));
    SF.Input(&pScriptVariables->bottle, sizeof(pScriptVariables->bottle));
    SF.Input(&pScriptVariables->bottleSpot, sizeof(pScriptVariables->bottleSpot));
    SF.Input(&pScriptVariables->secondMarker, sizeof(pScriptVariables->secondMarker));
    SF.Input(&pScriptVariables->firstMarker, sizeof(pScriptVariables->firstMarker));
}

void M02_M02_Pianobartender_on_evm02_govsoninjacuzzi(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_govsoninjacuzzi_Payload *payload = pData;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->bartenderFlags = (pScriptVariables->bartenderFlags & ~4) | ((payload->inJacuzzi & 1) * 4) | 2;
}

f32 M02_M02_Pianobartender_TeleportToFirstMarker(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_TeleportToFirstMarker_Frame *frame;
    const volatile M02_M02_Pianobartender_TeleportToFirstMarker_Frame *vframe;
    v3 *position;
    v3 *direction;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Pianobartender_TeleportToFirstMarker_Frame *)pFrame;
    vframe = (const volatile M02_M02_Pianobartender_TeleportToFirstMarker_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    position = &frame->position;
    direction = &frame->direction;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->marker = pScriptVariables->firstMarker;
        ScriptImports.Zgeom__Getposdir(vframe->marker, position, direction);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, position, direction);
        ScriptImports.Pathfinder__Teleportboid(pSS->m_rThis, position);
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pianobartender_TeleportToSecondMarker(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_TeleportToSecondMarker_Frame *frame;
    const volatile M02_M02_Pianobartender_TeleportToSecondMarker_Frame *vframe;
    v3 *position;
    v3 *direction;
    M02_M02_Pianobartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Pianobartender_TeleportToSecondMarker_Frame *)pFrame;
    vframe = (const volatile M02_M02_Pianobartender_TeleportToSecondMarker_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    position = &frame->position;
    direction = &frame->direction;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->marker = pScriptVariables->secondMarker;
        ScriptImports.Zgeom__Getposdir(vframe->marker, position, direction);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, position, direction);
        ScriptImports.Pathfinder__Teleportboid(pSS->m_rThis, position);
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Pianobartender_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_govsoninjacuzzi:
        M02_M02_Pianobartender_on_evm02_govsoninjacuzzi(pSS, msg, pData);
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

f32 M02_M02_Pianobartender_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Pianobartender_root_enter_fc);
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

void M02_M02_Pianobartender_StaticImports(ScriptState *pSS) {
}

void M02_M02_Pianobartender_Initialize(void) {
}

f32 M02_M02_Pianobartender_TurnToFaceObjectDirection(ScriptState *pSS) {
    Alllevels_Human_TurnToFaceDirection_Frame *next;
    LocalVarEntry *pFrame;
    M02_M02_Pianobartender_F182_Frame *frame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    M02_M02_Pianobartender_TurnToFaceObjectDirection_Frame *frameView = (M02_M02_Pianobartender_TurnToFaceObjectDirection_Frame *)pFrame;
    frame = (M02_M02_Pianobartender_F182_Frame *)pFrame;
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
        frameView->targetObject = *(volatile u32 *)&frameView->target;
        ScriptImports.Zgeom__Getposdir(*(volatile u32 *)&frameView->targetObject, &frame->position, (v3 *)&frame->direction);
        next = (Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&next->direction.x = *(volatile s32 *)&frameView->dirX;
        *(volatile s32 *)&next->direction.y = *(volatile s32 *)&frameView->dirY;
        *(volatile s32 *)&next->direction.z = *(volatile s32 *)&frameView->dirZ;
        ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next)->quickTurnByte & 0xFE;
        *(volatile f32 *)&((Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 2:
        frameView->callFlags = (frameView->callFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Pianobartender_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Pianobartender_UnpackStaticResources(ScriptState *pSS) {
}
