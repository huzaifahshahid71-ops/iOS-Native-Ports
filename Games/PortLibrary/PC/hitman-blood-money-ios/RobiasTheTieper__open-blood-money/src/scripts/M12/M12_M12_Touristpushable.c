#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M12_M12_TOURISTPUSHABLE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 pushableFlags; \
        struct { \
            u8 pushable : 1; \
            u8 wasDamaged : 1; \
            u8 : 6; \
            s8 alarmTalkState; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF interactionTarget; \
    REF savedGuardRef; \
    REF alertNotifyTarget; \
    REF pendingGuardRef; \
    s32 escortWaypoints; \
    anim crossArmsClip; \
    anim panicClip; \
    anim anim; \
    anim scratchHeadClip;

typedef struct {
    M12_M12_TOURISTPUSHABLE_VARIABLES
} M12_M12_Touristpushable_Variables;
typedef char check_m12_m12_touristpushable_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Touristpushable_Variables) == 0x2b0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_HANDLEWEAPONPICKUP_ARGUMENTS
} M12_M12_Touristpushable_HandleWeaponPickup_Frame;
typedef char check_m12_m12_touristpushable_handleweaponpickup_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristpushable_HandleWeaponPickup_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M12_M12_Touristpushable_WalkToPushSpotState_run_Frame;
typedef char check_m12_m12_touristpushable_walktopushspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristpushable_WalkToPushSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 gestureRoll;
} M12_M12_Touristpushable_ReactToAlarmState_run_Frame;
typedef char check_m12_m12_touristpushable_reacttoalarmstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristpushable_ReactToAlarmState_run_Frame) == 0x18) ? 1 : -1];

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
    REF guardRef;
} M12_M12_Touristpushable_PushLadyDialogState_run_Frame;
typedef char check_m12_m12_touristpushable_pushladydialogstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristpushable_PushLadyDialogState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 moanAccum;
    u8 unknown18[4];
    REF guardSS;
} M12_M12_Touristpushable_KnockedOutState_run_Frame;
typedef char check_m12_m12_touristpushable_knockedoutstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Touristpushable_KnockedOutState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowWaypointListOnce_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern u32 Alllevels_Basefunc_savedDamageAnesthetic;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M12_M12_Touristpushable_OnKnockedUnconscious_fc;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_WalkToPushSpotState_run_fc;
const STATECONTROLLER M12_M12_Touristpushable_WalkToPushSpotState;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_FollowEscortRouteState_run_fc;
const STATECONTROLLER M12_M12_Touristpushable_FollowEscortRouteState;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_HandleWeaponPickup_fc;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_ReactToAlarmState_run_fc;
const STATECONTROLLER M12_M12_Touristpushable_ReactToAlarmState;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_RecoverFromUnconsciousness_fc;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_root_run_fc;
const STATECONTROLLER M12_M12_Touristpushable_root;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_PushLadyDialogState_run_fc;
const STATECONTROLLER M12_M12_Touristpushable_PushLadyDialogState;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_KnockedOutState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Touristpushable_KnockedOutState_run_fc;
const STATECONTROLLER M12_M12_Touristpushable_KnockedOutState;
f32 M12_M12_Touristpushable_OnKnockedUnconscious(ScriptState *pSS);
f32 M12_M12_Touristpushable_root_enter(ScriptState *pSS);
f32 M12_M12_Touristpushable_WalkToPushSpotState_run(ScriptState *pSS);
f32 M12_M12_Touristpushable_FollowEscortRouteState_run(ScriptState *pSS);
f32 M12_M12_Touristpushable_HandleWeaponPickup(ScriptState *pSS);
void M12_M12_Touristpushable_Imports(ScriptState *pSS);
f32 M12_M12_Touristpushable_ReactToAlarmState_run(ScriptState *pSS);
void M12_M12_Touristpushable_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_on_m12_escortpushladyout(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_on_m12_montrealarm(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_on_m12_montrealarmtalk(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Touristpushable_RecoverFromUnconsciousness(ScriptState *pSS);
void M12_M12_Touristpushable_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Touristpushable_root_run(ScriptState *pSS);
void M12_M12_Touristpushable_StaticImports(ScriptState *pSS);
void M12_M12_Touristpushable_Initialize(void);
f32 M12_M12_Touristpushable_PushLadyDialogState_run(ScriptState *pSS);
void M12_M12_Touristpushable_UnpackResources(ScriptState *pSS);
void M12_M12_Touristpushable_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Touristpushable_KnockedOutState_enter(ScriptState *pSS);
void M12_M12_Touristpushable_KnockedOutState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_KnockedOutState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_KnockedOutState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_KnockedOutState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_KnockedOutState_on_m12_montrealarm(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_KnockedOutState_on_m12_montrealarmtalk(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_KnockedOutState_on_ragdollinwater(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_KnockedOutState_on_revive(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_KnockedOutState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Touristpushable_KnockedOutState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Touristpushable_KnockedOutState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Touristpushable_functions[] = {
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
    &M12_M12_Touristpushable_RecoverFromUnconsciousness_fc,
    &M12_M12_Touristpushable_OnKnockedUnconscious_fc,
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
    &M12_M12_Touristpushable_HandleWeaponPickup_fc,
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
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3,
    VSlot_RecoverFromUnconsciousness = 64,
    VSlot_OnKnockedUnconscious = 65
};
static const STATECONTROLLER *const M12_M12_Touristpushable_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &M12_M12_Touristpushable_KnockedOutState,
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
    &M12_M12_Touristpushable_ReactToAlarmState,
};
enum {
    VState_DeadState = 3,
    VState_WaitForPushEndState = 4
};
const FUNCTIONCONTROLLER M12_M12_Touristpushable_OnKnockedUnconscious_fc = { M12_M12_Touristpushable_OnKnockedUnconscious, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_root_enter_fc = { M12_M12_Touristpushable_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_WalkToPushSpotState_run_fc = { M12_M12_Touristpushable_WalkToPushSpotState_run, sizeof(M12_M12_Touristpushable_WalkToPushSpotState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristpushable_WalkToPushSpotState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_FollowEscortRouteState_run_fc = { M12_M12_Touristpushable_FollowEscortRouteState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_HandleWeaponPickup_fc = { M12_M12_Touristpushable_HandleWeaponPickup, sizeof(M12_M12_Touristpushable_HandleWeaponPickup_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_ReactToAlarmState_run_fc = { M12_M12_Touristpushable_ReactToAlarmState_run, sizeof(M12_M12_Touristpushable_ReactToAlarmState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristpushable_ReactToAlarmState_run_Frame, gestureRoll), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_RecoverFromUnconsciousness_fc = { M12_M12_Touristpushable_RecoverFromUnconsciousness, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_root_run_fc = { M12_M12_Touristpushable_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_PushLadyDialogState_run_fc = { M12_M12_Touristpushable_PushLadyDialogState_run, sizeof(M12_M12_Touristpushable_PushLadyDialogState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristpushable_PushLadyDialogState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_KnockedOutState_enter_fc = { M12_M12_Touristpushable_KnockedOutState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Touristpushable_KnockedOutState_run_fc = { M12_M12_Touristpushable_KnockedOutState_run, sizeof(M12_M12_Touristpushable_KnockedOutState_run_Frame), SC_LOCALS_SIZE(M12_M12_Touristpushable_KnockedOutState_run_Frame, moanAccum), 0 };
const STATECONTROLLER M12_M12_Touristpushable_root = { &M12_M12_Touristpushable_root_run_fc, &M12_M12_Touristpushable_root_enter_fc, 0, 0, M12_M12_Touristpushable_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M12_M12_Touristpushable_WalkToPushSpotState = { &M12_M12_Touristpushable_WalkToPushSpotState_run_fc, 0, 0, 0, M12_M12_Touristpushable_functions, 2, 5, &M12_M12_Touristpushable_root, 0 };
const STATECONTROLLER M12_M12_Touristpushable_FollowEscortRouteState = { &M12_M12_Touristpushable_FollowEscortRouteState_run_fc, 0, 0, 0, M12_M12_Touristpushable_functions, 3, 5, &M12_M12_Touristpushable_WalkToPushSpotState, 0 };
const STATECONTROLLER M12_M12_Touristpushable_ReactToAlarmState = { &M12_M12_Touristpushable_ReactToAlarmState_run_fc, 0, 0, 0, M12_M12_Touristpushable_functions, 2, 5, &M12_M12_Touristpushable_root, 0 };
const STATECONTROLLER M12_M12_Touristpushable_PushLadyDialogState = { &M12_M12_Touristpushable_PushLadyDialogState_run_fc, 0, 0, 0, M12_M12_Touristpushable_functions, 2, 5, &M12_M12_Touristpushable_root, 0 };
const STATECONTROLLER M12_M12_Touristpushable_KnockedOutState = { &M12_M12_Touristpushable_KnockedOutState_run_fc, &M12_M12_Touristpushable_KnockedOutState_enter_fc, 0, M12_M12_Touristpushable_KnockedOutState_messages, M12_M12_Touristpushable_functions, 2, 5, &M12_M12_Touristpushable_root, 0 };
static const SCRIPTIMPORT M12_M12_Touristpushable_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Touristpushable_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        s32 knockoutFlags;
        struct {
            u8 revived : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF guardRef;
    u8 unknown8[52];
} M12_M12_Touristpushable_KnockedOutState_Variables;
typedef char check_m12_m12_touristpushable_knockedoutstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Touristpushable_KnockedOutState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M12_M12_Touristpushable_KnockedOutState_Variables knockedOutState;
    Alllevels_Civilian_StateVariables inherited;
} M12_M12_Touristpushable_StateVariables;

const SCRIPTCREATOR __ob_script_M12_M12_Touristpushable = {
    "M12_M12_Touristpushable",
    sizeof(M12_M12_Touristpushable_Variables),
    sizeof(M12_M12_Touristpushable_StateVariables),
    &M12_M12_Touristpushable_root,
    &__ob_script_Alllevels_Civilian,
    M12_M12_Touristpushable_virtual_states,
    M12_M12_Touristpushable_ProcessMessage,
    M12_M12_Touristpushable_Initialize,
    M12_M12_Touristpushable_statics,
    M12_M12_Touristpushable_Imports,
    M12_M12_Touristpushable_StaticImports,
    M12_M12_Touristpushable_UnpackResources,
    M12_M12_Touristpushable_UnpackStaticResources,
    M12_M12_Touristpushable_properties
};


f32 M12_M12_Touristpushable_OnKnockedUnconscious(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristpushable_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->pushableFlags & 1)) {
            break;
        }
        pScriptVariables->alertTarget = 0;
        SF.SendScriptCommand(pScriptVariables->alertNotifyTarget, MSG_m12_beingpushed, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
            break;
        }
        return 0.0f;
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Touristpushable_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s8 *panicAnimName;
    M12_M12_Touristpushable_Variables *pScriptVariables;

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
        pScriptVariables->pendingGuardRef = 0;
        pScriptVariables->alarmTalkState = -1;
        pScriptVariables->savedGuardRef = 0;
        panicAnimName = "/UpperBody/Panic";
        pScriptVariables->pushable = 1;
        pScriptVariables->panicClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, panicAnimName);
        pScriptVariables->crossArmsClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Cross_Arms");
        pScriptVariables->scratchHeadClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        pScriptVariables->anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, panicAnimName);
        pScriptVariables->wasDamaged = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Touristpushable_WalkToPushSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 playFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 interactionLocals[0x10];
    } InteractionFrame;
    typedef char check_interaction_frame[(sizeof(void *) != 4 || sizeof(InteractionFrame) == 0x34) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Touristpushable_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(InteractionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(InteractionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->pushable = 0;
        variables->idleState = pSS->m_pStateController;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = variables->interactionTarget;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2: {
        ScriptStateTransitionFrame *transition = (ScriptStateTransitionFrame *)pFrame->m_pNextVariables;
        M12_M12_Touristpushable_WalkToPushSpotState_run_Frame *current = (M12_M12_Touristpushable_WalkToPushSpotState_run_Frame *)pFrame;
        transition->target = &M12_M12_Touristpushable_FollowEscortRouteState;
        current->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)transition)->result;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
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

f32 M12_M12_Touristpushable_FollowEscortRouteState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_FollowWaypointListOnce_Frame *next;
    LocalVarEntry *child;
    M12_M12_Touristpushable_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->savedGuardRef, MSG_m12_doneescorting, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        next = (Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
        next->waypoints = pScriptVariables->escortWaypoints;
        next->nextState = (const STATECONTROLLER *)pSS->m_pStateController;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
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

typedef union {
    Alllevels_Human_HandleWeaponPickup_Frame Alllevels_Human_HandleWeaponPickup;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristpushable_HandleWeaponPickup_Children;

f32 M12_M12_Touristpushable_HandleWeaponPickup(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Touristpushable_HandleWeaponPickup_Frame *frame;
    volatile M12_M12_Touristpushable_HandleWeaponPickup_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Touristpushable_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Touristpushable_HandleWeaponPickup_Frame *)pFrame;
    vframe = (volatile M12_M12_Touristpushable_HandleWeaponPickup_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Touristpushable_HandleWeaponPickup_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristpushable_HandleWeaponPickup_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->pushableFlags & 2)) {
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

void M12_M12_Touristpushable_Imports(ScriptState *pSS) {
    M12_M12_Touristpushable_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->interactionTarget, sizeof(pScriptVariables->interactionTarget));
    SF.Input(&pScriptVariables->escortWaypoints, sizeof(pScriptVariables->escortWaypoints));
    SF.Input(&pScriptVariables->alertNotifyTarget, sizeof(pScriptVariables->alertNotifyTarget));
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristpushable_ReactToAlarmState_run_Children;

f32 M12_M12_Touristpushable_ReactToAlarmState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        u8 loop : 1;
        u8 : 7;
        anim clip;
    } UpperBodyAnimationArguments;
    enum { ChildFrameSize = sizeof(M12_M12_Touristpushable_ReactToAlarmState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *next;
    volatile M12_M12_Touristpushable_ReactToAlarmState_run_Frame *frame;
    M12_M12_Touristpushable_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile M12_M12_Touristpushable_ReactToAlarmState_run_Frame *)pFrame;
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
        pFrame->m_lFunctionIndex = 2;
        return ScriptImports.Engine__Random() * 0.3f;
    case 2:
        ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        frame->gestureRoll = ScriptImports.Engine__Random();
        if (frame->gestureRoll < 0.666f) {
            if (frame->gestureRoll < 0.333f) {
                ((volatile UpperBodyAnimationArguments *)pFrame->m_pNextVariables)->clip = variables->scratchHeadClip;
                ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->rightHand = 0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            case 4:;
            } else {
                ((volatile UpperBodyAnimationArguments *)pFrame->m_pNextVariables)->clip = variables->crossArmsClip;
                ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->rightHand = 0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            case 5:;
            }
        } else {
            ((volatile UpperBodyAnimationArguments *)pFrame->m_pNextVariables)->clip = variables->panicClip;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        case 6:;
        }
        ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 7:
        if (variables->idleState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 8:
    default:
nextGesture:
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

void M12_M12_Touristpushable_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Touristpushable_Variables *pScriptVariables;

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

typedef union {
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristpushable_on_actorpushed_Children;

void M12_M12_Touristpushable_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Perceptionconverter_StorePerception_Frame *stateFrame;
    M12_M12_Touristpushable_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(M12_M12_Touristpushable_on_actorpushed_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->pushableFlags & 1) && ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening)) {
        *(s32 *)&stateFrame->type = ePerceptionType_HitmanVisible;
        *(s32 *)&stateFrame->level = eInterestlevel_Threatening;
        *(volatile s32 *)&stateFrame->target = *(s32 *)&Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&stateFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &stateFrame->header, 4, &Alllevels_Perceptionconverter_StorePerception_fc);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_WaitForPushEndState);
    __ob_rt_call_state(pSS, &stateFrame->header, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Touristpushable_on_m12_escortpushladyout(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Touristpushable_WalkToPushSpotState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Touristpushable_on_m12_montrealarm(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Touristpushable_ReactToAlarmState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Touristpushable_on_m12_montrealarmtalk(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m12_montrealarmtalk_Payload *payload = pData;
    M12_M12_Touristpushable_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->alarmTalkState = payload->alarmTalkState;
    pScriptVariables->pendingGuardRef = payload->pendingGuardRef;
}

f32 M12_M12_Touristpushable_RecoverFromUnconsciousness(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Touristpushable_Variables *pScriptVariables;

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
        if (pScriptVariables->pendingGuardRef != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Touristpushable_PushLadyDialogState;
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

void M12_M12_Touristpushable_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actorpushed:
        M12_M12_Touristpushable_on_actorpushed(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M12_M12_Touristpushable_on_actordamage(pSS, msg, pData);
        return;
    case MSG_m12_montrealarm:
        M12_M12_Touristpushable_on_m12_montrealarm(pSS, msg, pData);
        return;
    case MSG_m12_escortpushladyout:
        M12_M12_Touristpushable_on_m12_escortpushladyout(pSS, msg, pData);
        return;
    case MSG_m12_montrealarmtalk:
        M12_M12_Touristpushable_on_m12_montrealarmtalk(pSS, msg, pData);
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

f32 M12_M12_Touristpushable_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Touristpushable_root_enter_fc);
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

void M12_M12_Touristpushable_StaticImports(ScriptState *pSS) {
}

void M12_M12_Touristpushable_Initialize(void) {
}

typedef union {
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Touristpushable_PushLadyDialogState_run_Children;

f32 M12_M12_Touristpushable_PushLadyDialogState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PushableVars {
        u8 pad_000[SC_MEMBER_OFFSET(M12_M12_Touristpushable_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M12_M12_Touristpushable_Variables, pushableFlags) + 1 - SC_MEMBER_OFFSET(M12_M12_Touristpushable_Variables, approachSource)];
        s8 pushCount;
        u8 pad_292[SC_MEMBER_OFFSET(M12_M12_Touristpushable_Variables, savedGuardRef) - (SC_MEMBER_OFFSET(M12_M12_Touristpushable_Variables, pushableFlags) + 2)];
        REF savedGuardRef;
        u8 pad_29C[SC_MEMBER_OFFSET(M12_M12_Touristpushable_Variables, pendingGuardRef) - SC_MEMBER_OFFSET(M12_M12_Touristpushable_Variables, alertNotifyTarget)];
        REF pendingGuardRef;
    };
    struct PushableState4Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        REF guardRef;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct TwoActorDialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *path;
        const char *actor1Name;
        const char *actor2Name;
        REF partnerSS;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct PushableVars) == 0x2A4 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PushableVars *vars = (struct PushableVars *)pSS->m_pScriptVariables;
    struct PushableState4Frame *frame = (struct PushableState4Frame *)pFrame;
    volatile M12_M12_Touristpushable_PushLadyDialogState_run_Frame *vframe = (volatile M12_M12_Touristpushable_PushLadyDialogState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Touristpushable_PushLadyDialogState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Touristpushable_PushLadyDialogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        vframe->guardRef = vars->pendingGuardRef;
        vars->pendingGuardRef = 0;
        vars->returnState = pSS->m_pStateController;
        (void)vframe->guardRef;
        turn->target = vframe->guardRef;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct TwoActorDialogArgs *dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
        ((volatile FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&((struct TurnArgs *)dlg)->result)->b0;
        vars->returnState = &Alllevels_Basefunc_FollowPathState;
        switch (vars->pushCount) {
        case 1: {
            struct TwoActorDialogArgs *dlg2;
            dlg->path = "/M12/Dialogue/HMPushLady1/M12_HMPL1_";
            dlg->partnerSS = SF.FindScriptStateByRef(vframe->guardRef, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg2->actor1Name = "Lady";
            dlg2->actor2Name = "Guard";
            ((FlagBits8 *)&dlg2->options)->b0 = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        case 2: {
            struct TwoActorDialogArgs *dlg2;
            dlg->path = "/M12/Dialogue/HMPushLady2/M12_HMPL2_";
            dlg->partnerSS = SF.FindScriptStateByRef(vframe->guardRef, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg2->actor1Name = "Lady";
            dlg2->actor2Name = "Guard";
            ((FlagBits8 *)&dlg2->options)->b0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        case 3: {
            struct TwoActorDialogArgs *dlg2;
            vars->savedGuardRef = vframe->guardRef;
            vars->returnState = &M12_M12_Touristpushable_WalkToPushSpotState;
            dlg->path = "/M12/Dialogue/HMPushLady3/M12_HMPL3_";
            dlg->partnerSS = SF.FindScriptStateByRef(vframe->guardRef, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg2->actor1Name = "Lady";
            dlg2->actor2Name = "Guard";
            ((FlagBits8 *)&dlg2->options)->b0 = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        }
after_dialog:
        if (vars->returnState != NULL) {
            ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = vars->returnState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 3:
        ((volatile FlagBits8 *)&frame->flags)->b1 = ((FlagBits8 *)&((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        goto after_dialog;
    case 4:
        ((volatile FlagBits8 *)&frame->flags)->b2 = ((FlagBits8 *)&((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        goto after_dialog;
    case 5:
        ((volatile FlagBits8 *)&frame->flags)->b3 = ((FlagBits8 *)&((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        goto after_dialog;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M12_M12_Touristpushable_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Touristpushable_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Touristpushable_KnockedOutState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;
    M12_M12_Touristpushable_KnockedOutState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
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
        pStateVariables->revived = 0;
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Setunconscious(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Touristpushable_KnockedOutState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->idamagetype != Alllevels_Basefunc_savedDamageAnesthetic) {
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, stateFrame, 0xF, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M12_M12_Touristpushable_KnockedOutState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 0xE, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Touristpushable_KnockedOutState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M12_M12_Touristpushable_KnockedOutState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M12_M12_Touristpushable_KnockedOutState_on_m12_montrealarm(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M12_M12_Touristpushable_KnockedOutState_on_m12_montrealarmtalk(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m12_montrealarmtalk_Payload *payload = pData;
    M12_M12_Touristpushable_KnockedOutState_Variables *pStateVariables;
    M12_M12_Touristpushable_Variables *pScriptVariables;

    pStateVariables = pSS->m_pStateVariables;
    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->alarmTalkState = payload->alarmTalkState;
    pScriptVariables->pendingGuardRef = payload->pendingGuardRef;
    *(s32 *)&pStateVariables->knockoutFlags = pStateVariables->knockoutFlags | 1;
}

void M12_M12_Touristpushable_KnockedOutState_on_ragdollinwater(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 0x10, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Touristpushable_KnockedOutState_on_revive(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_revive_Payload *payload = pData;
    M12_M12_Touristpushable_KnockedOutState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->revived = 1;
    pStateVariables->guardRef = payload->revivingActor;
}

void M12_M12_Touristpushable_KnockedOutState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M12_M12_Touristpushable_KnockedOutState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        M12_M12_Touristpushable_KnockedOutState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M12_M12_Touristpushable_KnockedOutState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_scriptlnkubanimend:
        M12_M12_Touristpushable_KnockedOutState_on_scriptlnkubanimend(pSS, msg, pData);
        return;
    case MSG_actordead:
        M12_M12_Touristpushable_KnockedOutState_on_actordead(pSS, msg, pData);
        return;
    case MSG_m12_montrealarm:
        M12_M12_Touristpushable_KnockedOutState_on_m12_montrealarm(pSS, msg, pData);
        return;
    case MSG_m12_montrealarmtalk:
        M12_M12_Touristpushable_KnockedOutState_on_m12_montrealarmtalk(pSS, msg, pData);
        return;
    case MSG_revive:
        M12_M12_Touristpushable_KnockedOutState_on_revive(pSS, msg, pData);
        return;
    case MSG_ragdollinwater:
        M12_M12_Touristpushable_KnockedOutState_on_ragdollinwater(pSS, msg, pData);
        return;
    }
    M12_M12_Touristpushable_KnockedOutState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
} M12_M12_Touristpushable_KnockedOutState_run_Children;

f32 M12_M12_Touristpushable_KnockedOutState_run(ScriptState *pSS) {
    struct PushableState5Vars {
        u8 pad_000[0xEC];
        ScriptFlagWord humanFlags;
        u8 pad_0F0[0x34];
        s32 alertTarget;
        s32 alertReason;
    };
    struct PushableState5State {
        ScriptFlagWord wakeFlags;
        REF guardRef;
    };
    struct PushableState5Frame {
        LocalVarEntry header;
        f32 moanAccum;
        u8 pad_18[4];
        REF guardSS;
    };
    struct ReportAlertArgs {
        LocalVarEntry header;
        s32 reason;
        s32 target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct PushableState5Vars) == 0x12C ? 1 : -1];

    u16 frameSize = sizeof(M12_M12_Touristpushable_KnockedOutState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Touristpushable_Variables *vars = pSS->m_pScriptVariables;
    M12_M12_Touristpushable_KnockedOutState_Variables *state = pSS->m_pStateVariables;
    M12_M12_Touristpushable_KnockedOutState_run_Frame *frame = (M12_M12_Touristpushable_KnockedOutState_run_Frame *)pFrame;
    volatile M12_M12_Touristpushable_KnockedOutState_run_Frame *vframe = (volatile M12_M12_Touristpushable_KnockedOutState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize;
        LocalVarEntry *nextVars;
        slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_RecoverFromUnconsciousness)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_OnKnockedUnconscious)->m_lInputSize;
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
    case 1:
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_OnKnockedUnconscious));
        return SC_CONTINUE;
    case 2:
        vframe->moanAccum = 0.0f;
    case 3:
    case 4:
moan_loop:
        if (!state->revived) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.5f;
        case 6:
            frame->moanAccum = vframe->moanAccum + ScriptImports.Engine__Random();
            if (20.0f < vframe->moanAccum) {
                vframe->moanAccum = 0.0f;
                ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_MOANING, eAudioEvent_MOANING);
            }
            goto moan_loop;
        }
    case 7:
        if (vars->alertTarget != 0) {
            frame->guardSS = SF.FindScriptStateByRef(state->guardRef, "alllevels.guard");
            if (vframe->guardSS != 0) {
                volatile struct ReportAlertArgs *rep = (volatile struct ReportAlertArgs *)pFrame->m_pNextVariables;
                rep->target = vars->alertTarget;
                rep->reason = vars->disguise;
                return __ob_rt_alien_call(pSS, vframe->guardSS, pFrame, 8U, &Alllevels_Perceptionconverter_SetFightTarget_fc);
            case 8: {
                volatile struct ReportAlertArgs *rep2 = (volatile struct ReportAlertArgs *)pFrame->m_pNextVariables;
                rep2->target = vars->alertTarget;
                rep2->reason = vars->disguise;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_SetFightTarget_fc);
                return SC_CONTINUE;
            }
            }
        }
    case 9:
        vars->isRagdollWaiting = 0;
        ScriptImports.Zactor__Setawake(pSS->m_rThis);
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
        if (ScriptImports.Zhm3Actor__Isonback(pSS->m_rThis)) {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Human_savedAnim_Crouch_Rise_From_Back;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        } else {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 10:
        goto after_rise;
    case 11:
after_rise:
        __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, VSlot_RecoverFromUnconsciousness));
        return SC_CONTINUE;
    case 12:
        __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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
