#include "openblood/decompiled.h"
#include "M11_M11_Baseguest.h"
#include "module-support.h"

#define M11_M11_CUDDLINGGUEST_VARIABLES \
    M11_M11_BASEGUEST_VARIABLES \
    union { \
        s32 cuddleFlags; \
        struct { \
            u8 showGoToSeeReceived : 1; \
            u8 flag2A0_1 : 1; \
            u8 flag2A0_2 : 1; \
            u8 flag2A0_3 : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF partnerRef; \
    REF partnerScript; \
    REF placedObject; \
    REF usePoint;

typedef struct {
    M11_M11_CUDDLINGGUEST_VARIABLES
} M11_M11_Cuddlingguest_Variables;
typedef char check_m11_m11_cuddlingguest_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Cuddlingguest_Variables) == 0x2b4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M11_M11_Cuddlingguest_AdjustSoundPerceptionLevel_Frame;
typedef char check_m11_m11_cuddlingguest_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Cuddlingguest_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 savedDirX;
    u16 cuddleAnim;
    u16 animation;
    v3 direction;
    f32 dirOffsetX;
    u8 unknown2C[4];
    f32 dirOffsetZ;
    v3 position;
    v3 placedPosition;
} M11_M11_Cuddlingguest_root_enter_Frame;
typedef char check_m11_m11_cuddlingguest_root_enter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Cuddlingguest_root_enter_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
    v3 usePointDirection;
    v3 usePointPosition;
    u32 usePointRef;
    v3 position;
    s32 destinationX;
    u32 destinationY;
    s32 destinationZ;
} M11_M11_Cuddlingguest_SitDownState_run_Frame;
typedef char check_m11_m11_cuddlingguest_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Cuddlingguest_SitDownState_run_Frame) == 0x4c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToOffsetFromObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ShouldReactToVisibleWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDownWithAnimations_fc;
extern const STATECONTROLLER Alllevels_Human_SitState;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayStrikingOutDialogue_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_root_enter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_WonderAboutArranger_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHeavenChatter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHellChatter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayMaleHellChatter_fc;
extern const SCRIPTCREATOR __ob_script_M11_M11_Baseguest;
extern const STATECONTROLLER M11_M11_Baseguest_root;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_ReactToStrikingOutGuy_fc;
extern const FUNCTIONCONTROLLER M11_WalkToViewingSpotWhenLevelControlAllows_fc;
void M11_M11_Baseguest_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
extern anim M11_M11_Cuddlingguest_savedAnim__Special_Cuddle;
extern anim M11_M11_Cuddlingguest_savedAnim__Special_Cuddle_Start;

const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_RestartCuddleAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_SitDownState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_SitDownState_run_fc;
const STATECONTROLLER M11_M11_Cuddlingguest_SitDownState;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_StartState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_StartState_run_fc;
const STATECONTROLLER M11_M11_Cuddlingguest_StartState;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_OnStandUp_fc;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_root_run_fc;
const STATECONTROLLER M11_M11_Cuddlingguest_root;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation_fc;
f32 M11_M11_Cuddlingguest_RestartCuddleAnimation(ScriptState *pSS);
f32 M11_M11_Cuddlingguest_root_enter(ScriptState *pSS);
f32 M11_M11_Cuddlingguest_SitDownState_enter(ScriptState *pSS);
f32 M11_M11_Cuddlingguest_SitDownState_run(ScriptState *pSS);
void M11_M11_Cuddlingguest_Imports(ScriptState *pSS);
f32 M11_M11_Cuddlingguest_StartState_enter(ScriptState *pSS);
f32 M11_M11_Cuddlingguest_StartState_run(ScriptState *pSS);
void M11_M11_Cuddlingguest_on_evm11cuddleinterrupt(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Cuddlingguest_on_evm11_showgotosee(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Cuddlingguest_OnStandUp(ScriptState *pSS);
f32 M11_M11_Cuddlingguest_AdjustSoundPerceptionLevel(ScriptState *pSS);
void M11_M11_Cuddlingguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Cuddlingguest_root_run(ScriptState *pSS);
void M11_M11_Cuddlingguest_StaticImports(ScriptState *pSS);
void M11_M11_Cuddlingguest_Initialize(void);
f32 M11_M11_Cuddlingguest_PlaySeatedAnimation(ScriptState *pSS);
f32 M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation(ScriptState *pSS);
void M11_M11_Cuddlingguest_UnpackResources(ScriptState *pSS);
void M11_M11_Cuddlingguest_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Cuddlingguest_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M11_M11_Cuddlingguest_AdjustSoundPerceptionLevel_fc,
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
    &M11_M11_Cuddlingguest_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M11_M11_Cuddlingguest_OnStandUp_fc,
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
    &M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc,
    &M11_M11_Baseguest_PlayFemaleHellChatter_fc,
    &M11_M11_Baseguest_PlayFemaleHeavenChatter_fc,
    &M11_M11_Baseguest_PlayMaleHellChatter_fc,
    &M11_M11_Baseguest_ReactToStrikingOutGuy_fc,
    &M11_M11_Baseguest_PlayStrikingOutDialogue_fc,
    &M11_M11_Baseguest_WonderAboutArranger_fc,
    &M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation_fc,
};
static const STATECONTROLLER *const M11_M11_Cuddlingguest_virtual_states[] = {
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
    &M11_M11_Cuddlingguest_StartState,
};
enum {
    VState_StartState = 24
};
typedef struct {
    LocalVarEntry header;
    volatile s8 cuddleCount;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Cuddlingguest_PlaySeatedAnimation_Frame;
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_RestartCuddleAnimation_fc = { M11_M11_Cuddlingguest_RestartCuddleAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_root_enter_fc = { M11_M11_Cuddlingguest_root_enter, sizeof(M11_M11_Cuddlingguest_root_enter_Frame), SC_LOCALS_SIZE(M11_M11_Cuddlingguest_root_enter_Frame, savedDirX), 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_SitDownState_enter_fc = { M11_M11_Cuddlingguest_SitDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_SitDownState_run_fc = { M11_M11_Cuddlingguest_SitDownState_run, sizeof(M11_M11_Cuddlingguest_SitDownState_run_Frame), SC_LOCALS_SIZE(M11_M11_Cuddlingguest_SitDownState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_StartState_enter_fc = { M11_M11_Cuddlingguest_StartState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_StartState_run_fc = { M11_M11_Cuddlingguest_StartState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_OnStandUp_fc = { M11_M11_Cuddlingguest_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_AdjustSoundPerceptionLevel_fc = { M11_M11_Cuddlingguest_AdjustSoundPerceptionLevel, sizeof(M11_M11_Cuddlingguest_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_root_run_fc = { M11_M11_Cuddlingguest_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_PlaySeatedAnimation_fc = { M11_M11_Cuddlingguest_PlaySeatedAnimation, sizeof(M11_M11_Cuddlingguest_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M11_M11_Cuddlingguest_PlaySeatedAnimation_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation_fc = { M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Cuddlingguest_root = { &M11_M11_Cuddlingguest_root_run_fc, &M11_M11_Cuddlingguest_root_enter_fc, 0, 0, M11_M11_Cuddlingguest_functions, 1, 6, &M11_M11_Baseguest_root, 0 };
const STATECONTROLLER M11_M11_Cuddlingguest_SitDownState = { &M11_M11_Cuddlingguest_SitDownState_run_fc, &M11_M11_Cuddlingguest_SitDownState_enter_fc, 0, 0, M11_M11_Cuddlingguest_functions, 2, 6, &M11_M11_Cuddlingguest_root, 0 };
const STATECONTROLLER M11_M11_Cuddlingguest_StartState = { &M11_M11_Cuddlingguest_StartState_run_fc, &M11_M11_Cuddlingguest_StartState_enter_fc, 0, 0, M11_M11_Cuddlingguest_functions, 2, 6, &M11_M11_Cuddlingguest_root, 0 };
static const SCRIPTIMPORT M11_M11_Cuddlingguest_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern anim M11_M11_Cuddlingguest_savedAnim__Special_Cuddle_Start;
extern anim M11_M11_Cuddlingguest_savedAnim__Special_Cuddle;
static const SAVEGAMESTATICS M11_M11_Cuddlingguest_statics[] = { { SGST_RAW, sizeof(M11_M11_Cuddlingguest_savedAnim__Special_Cuddle_Start), &M11_M11_Cuddlingguest_savedAnim__Special_Cuddle_Start }, { SGST_RAW, sizeof(M11_M11_Cuddlingguest_savedAnim__Special_Cuddle), &M11_M11_Cuddlingguest_savedAnim__Special_Cuddle }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Cuddlingguest = {
    "M11_M11_Cuddlingguest",
    sizeof(M11_M11_Cuddlingguest_Variables),
    sizeof(M11_M11_Baseguest_StateVariables),
    &M11_M11_Cuddlingguest_root,
    &__ob_script_M11_M11_Baseguest,
    M11_M11_Cuddlingguest_virtual_states,
    M11_M11_Cuddlingguest_ProcessMessage,
    M11_M11_Cuddlingguest_Initialize,
    M11_M11_Cuddlingguest_statics,
    M11_M11_Cuddlingguest_Imports,
    M11_M11_Cuddlingguest_StaticImports,
    M11_M11_Cuddlingguest_UnpackResources,
    M11_M11_Cuddlingguest_UnpackStaticResources,
    M11_M11_Cuddlingguest_properties
};

f32 M11_M11_Cuddlingguest_RestartCuddleAnimation(ScriptState *pSS) {
    volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
        next = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->clip = M11_M11_Cuddlingguest_savedAnim__Special_Cuddle_Start;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_ResolveAnimationId_Frame Alllevels_Basefunc_ResolveAnimationId;
    LocalVarEntry header;
} M11_M11_Cuddlingguest_root_enter_Children;

f32 M11_M11_Cuddlingguest_root_enter(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *calleeController;
    LocalVarEntry *directionOffset;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next;
    LocalVarEntry *pFrame;
    M11_M11_Cuddlingguest_root_enter_Frame *frame;
    volatile M11_M11_Cuddlingguest_root_enter_Frame *vframe;
    LocalVarEntry *child;
    v3 *placedPosition;
    v3 *direction;
    v3 *position;
    M11_M11_Cuddlingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Cuddlingguest_root_enter_Frame *)pFrame;
    vframe = (volatile M11_M11_Cuddlingguest_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Cuddlingguest_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Cuddlingguest_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Baseguest_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->partnerScript = 0;
        pScriptVariables->flag2A0_3 = 0;
        pScriptVariables->flag2A0_1 = 1;
        pScriptVariables->flag2A0_2 = 1;
        pScriptVariables->showGoToSeeReceived = 0;
        {
            volatile Alllevels_Basefunc_ResolveAnimationId_Frame *args = (volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
            args->name = "/_Special/Cuddle";
            args->currentClip = M11_M11_Cuddlingguest_savedAnim__Special_Cuddle;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        calleeController = &Alllevels_Basefunc_ResolveAnimationId_fc;
        next->name = "/_Special/Cuddle_Start";
        vframe->cuddleAnim = (u16)next->result;
        (M11_M11_Cuddlingguest_savedAnim__Special_Cuddle) = vframe->cuddleAnim;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M11_M11_Cuddlingguest_savedAnim__Special_Cuddle_Start;
        __ob_rt_call(pSS, pFrame, 4, calleeController);
        return SC_CONTINUE;
    case 4:
        vframe->animation = ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->result;
        M11_M11_Cuddlingguest_savedAnim__Special_Cuddle_Start = vframe->animation;
        pScriptVariables->partnerScript = SF.FindScriptStateByRef(pScriptVariables->partnerRef, "m11.m11_cuddlingguest");
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->idleState = SC_VIRTUAL_STATE(pSS, VState_StartState);
        if (pScriptVariables->placedObject != 0) {
            direction = &frame->direction;
            position = &frame->position;
            directionOffset = (LocalVarEntry *)&frame->dirOffsetX;
            ScriptImports.Zgeom__Getposdir(pScriptVariables->usePoint, position, direction);
            placedPosition = &frame->placedPosition;
            ScriptImports.Math__Vcpy((v3 *)directionOffset, direction);
            vframe->savedDirX = vframe->dirOffsetX;
            vframe->dirOffsetX = vframe->dirOffsetZ;
            vframe->dirOffsetZ = vframe->savedDirX;
            vframe->dirOffsetX = -vframe->dirOffsetX;
            ScriptImports.Math__Vscalar(placedPosition, (v3 *)directionOffset, -54.7f);
            ScriptImports.Math__Vcpy((v3 *)directionOffset, direction);
            ScriptImports.Math__Vscalar((v3 *)directionOffset, (v3 *)directionOffset, 8.35f);
            ScriptImports.Math__Vadd(placedPosition, placedPosition, (v3 *)directionOffset);
            ScriptImports.Math__Vadd(placedPosition, placedPosition, position);
            ScriptImports.Zgeom__Setposdir(pScriptVariables->placedObject, placedPosition, direction);
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Cuddlingguest_SitDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
} M11_M11_Cuddlingguest_SitDownState_run_Children;

f32 M11_M11_Cuddlingguest_SitDownState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Cuddlingguest_SitDownState_run_Frame *frame;
    const volatile M11_M11_Cuddlingguest_SitDownState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *next;
    Alllevels_Human_SitDownWithAnimations_Frame *next2;
    LocalVarEntry *child;
    v3 *direction;
    v3 *position;
    M11_M11_Cuddlingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Cuddlingguest_SitDownState_run_Frame *)pFrame;
    vframe = (const volatile M11_M11_Cuddlingguest_SitDownState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Cuddlingguest_SitDownState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Cuddlingguest_SitDownState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = &frame->position;
        position = (v3 *)&frame->destinationX;
        frame->usePointRef = pScriptVariables->usePoint;
        ScriptImports.Zgeom__Getposdir(vframe->usePointRef, position, direction);
        ScriptImports.Math__Vscalar(direction, direction, -130.0f);
        ScriptImports.Math__Vadd(position, position, direction);
        next = (Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&next->destination.x = vframe->destinationX;
        *(volatile u32 *)&next->destination.y = vframe->destinationY;
        *(volatile s32 *)&next->destination.z = vframe->destinationZ;
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zgeom__Getposdir(pScriptVariables->usePoint, &frame->usePointPosition, &frame->usePointDirection);
        pScriptVariables->flag2A0_1 = 1;
        pScriptVariables->showGoToSeeReceived = 0;
        next2 = (Alllevels_Human_SitDownWithAnimations_Frame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Human_SitDownWithAnimations_Frame *vargs = (volatile Alllevels_Human_SitDownWithAnimations_Frame *)next2;
            vargs->duration = 0;
            vargs->usePoint = pScriptVariables->usePoint;
            vargs->bodyPosition = 0;
        }
        *(volatile u8 *)&next2->frameFlags = *(volatile u8 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)next2)->result & ~1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDownWithAnimations_fc);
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

void M11_M11_Cuddlingguest_Imports(ScriptState *pSS) {
    M11_M11_Cuddlingguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M11_M11_Baseguest_Imports(pSS);
    SF.Input(&pScriptVariables->usePoint, sizeof(pScriptVariables->usePoint));
    SF.Input(&pScriptVariables->placedObject, sizeof(pScriptVariables->placedObject));
    SF.Input(&pScriptVariables->partnerRef, sizeof(pScriptVariables->partnerRef));
}

f32 M11_M11_Cuddlingguest_StartState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Cuddlingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        __ob_rt_call(pSS, pFrame, 2, &M11_WalkToViewingSpotWhenLevelControlAllows_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Cuddlingguest_StartState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Cuddlingguest_SitDownState;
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

void M11_M11_Cuddlingguest_on_evm11cuddleinterrupt(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Cuddlingguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->actorFlags & 0x100000) {
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_StartState);
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Cuddlingguest_on_evm11_showgotosee(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Cuddlingguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->showGoToSeeReceived = 1;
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

f32 M11_M11_Cuddlingguest_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 cuddleFlags2;
    M11_M11_Cuddlingguest_Variables *pScriptVariables;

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
        cuddleFlags2 = pScriptVariables->cuddleFlags;
        pScriptVariables->cuddleFlags = cuddleFlags2 & ~8;
        if (!(cuddleFlags2 & 1)) {
            SF.SendScriptCommand(pScriptVariables->partnerRef, MSG_evm11cuddleinterrupt, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Cuddlingguest_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    enum { IgnoreQuietFootsteps = 1 << 20 };
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        volatile eInterestlevel level;
        volatile ePerceptionType type;
    } InterestFilterFrame;
    typedef char check_interest_filter_frame[(sizeof(void *) != 4 || sizeof(InterestFilterFrame) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame;
    InterestFilterFrame *filter;
    const M11_M11_Cuddlingguest_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    filter = (InterestFilterFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(variables->actorFlags & IgnoreQuietFootsteps) || filter->level >= eInterestlevel_Strange || filter->type != ePerceptionType_Sound_FootStep) {
            filter->result = filter->level;
        }
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Cuddlingguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11cuddleinterrupt:
        M11_M11_Cuddlingguest_on_evm11cuddleinterrupt(pSS, msg, pData);
        return;
    case MSG_evm11_showgotosee:
        M11_M11_Cuddlingguest_on_evm11_showgotosee(pSS, msg, pData);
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

f32 M11_M11_Cuddlingguest_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M11_M11_Cuddlingguest_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Cuddlingguest_root_enter_fc);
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

void M11_M11_Cuddlingguest_StaticImports(ScriptState *pSS) {
}

void M11_M11_Cuddlingguest_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_SaveInterruptedState_Frame Alllevels_Human_SaveInterruptedState;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry header;
} M11_M11_Cuddlingguest_PlaySeatedAnimation_Children;

f32 M11_M11_Cuddlingguest_PlaySeatedAnimation(ScriptState *pSS) {
    typedef union {
        u32 value;
        struct {
            u8 showGoToSee : 1;
            u8 sitPending : 1;
            u8 : 1;
            u8 seated : 1;
            u8 : 4;
            u8 unused[3];
        } bits;
    } CuddleFlags;
    typedef struct {
        u8 inherited[SC_MEMBER_OFFSET(M11_M11_Cuddlingguest_Variables, cuddleFlags)];
        CuddleFlags flags;
        REF partnerActor;
        REF partnerScript;
        REF placedObject;
        REF cuddleSpot;
    } CuddlingGuestVariables;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef char check_cuddle_layout[(sizeof(void *) != 4 || (sizeof(CuddleFlags) == 4 && sizeof(CuddlingGuestVariables) == 0x2B4 && sizeof(PlaybackArguments) == 0x1C && sizeof(LookAtArguments) == 0x18)) ? 1 : -1];
    enum { SitPending = 1 << 1,
        SitPlaybackMode = 5,
        StartPlaybackMode = 1,
        CuddlesBeforeBreak = 3 };
    const f32 partnerWait = 1.0f;
    const f32 cuddleDuration = 43.039997f;
    LocalVarEntry *pFrame;
    M11_M11_Cuddlingguest_PlaySeatedAnimation_Frame *frame;
    CuddlingGuestVariables *variables;
    LocalVarEntry *allocated;
    volatile PlaybackArguments *playback;
    ScriptState *partner;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Cuddlingguest_PlaySeatedAnimation_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Cuddlingguest_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Cuddlingguest_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags.value & SitPending) {
            variables->flags.bits.sitPending = 0;
            variables->flags.bits.seated = 1;
            {
                volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
                args->mode = SitPlaybackMode;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 3:
        partner = SF.GetAlienScriptState(variables->partnerScript);
        if (partner == NULL) {
            return SC_TERMINATE;
        }
        if (variables->placedObject != 0 && ((const CuddlingGuestVariables *)partner->m_pScriptVariables)->flags.bits.seated) {
            frame->cuddleCount = 0;
            return __ob_rt_alien_call(pSS, variables->partnerScript, pFrame, 4, &M11_M11_Cuddlingguest_RestartCuddleAnimation_fc);
        }
    case 15:
        pFrame->m_lFunctionIndex = 16;
        return partnerWait;
    case 2:
        ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        playback = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
        playback->clip = M11_M11_Cuddlingguest_savedAnim__Special_Cuddle_Start;
        playback->mode = StartPlaybackMode;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        __ob_rt_call(pSS, pFrame, 6, &M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation_fc);
        return SC_CONTINUE;
    case 6:
        return __ob_rt_alien_call(pSS, variables->partnerScript, pFrame, 7, &M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation_fc);
    case 7:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    case 8:
    case 9:
    case 14:
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return cuddleDuration;
    case 11:
        ++frame->cuddleCount;
        if (frame->cuddleCount >= CuddlesBeforeBreak) {
            pSS->m_Flags |= SC_KEEP_RUNNING;
            __ob_rt_call(pSS, pFrame, 12, &M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation_fc);
            return SC_CONTINUE;
        case 12:
            return __ob_rt_alien_call(pSS, variables->partnerScript, pFrame, 13, &M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation_fc);
        case 13:
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            frame->cuddleCount = 0;
        }
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    case 16:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Cuddlingguest_PlaySpecialCuddleAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        *(u16 *)&next->clip = (u16)M11_M11_Cuddlingguest_savedAnim__Special_Cuddle;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Cuddlingguest_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Cuddlingguest_UnpackStaticResources(ScriptState *pSS) {
}
