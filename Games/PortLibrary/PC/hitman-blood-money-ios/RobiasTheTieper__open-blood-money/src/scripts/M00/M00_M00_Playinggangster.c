#include "openblood/decompiled.h"
#include "M00_M00_Gangstabase.h"
#include "payloads.h"
#include "module-support.h"
#include "Alllevels/Guard.h"

#define M00_M00_PLAYINGGANGSTER_VARIABLES \
    M00_M00_GANGSTABASE_VARIABLES \
    union { \
        u32 gangsterFlags; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 flag2DC_1 : 1; \
            u8 flag2DC_2 : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF watchedItem; \
    REF useObjectWaypoint; \
    REF importedRef2E8; \
    REF importedRef2EC; \
    anim playAnim; \
    u16 cardsLoseAnim; \
    anim cardsGetCardAnim; \
    u8 unknown2F6[2]; \
    REF partnerRef;

typedef struct {
    M00_M00_PLAYINGGANGSTER_VARIABLES
} M00_M00_Playinggangster_Variables;
typedef char check_m00_m00_playinggangster_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Playinggangster_Variables) == 0x2fc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M00_M00_Playinggangster_AdjustFinalPerceptionLevel_Frame;
typedef char check_m00_m00_playinggangster_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Playinggangster_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} M00_M00_Playinggangster_F205_Frame;
typedef char check_m00_m00_playinggangster_f205_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Playinggangster_F205_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 metakeyframenr;
} M00_M00_Playinggangster_PlayGetCardAnimation_Frame;
typedef char check_m00_m00_playinggangster_playgetcardanimation_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Playinggangster_PlayGetCardAnimation_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 lineIndex;
    s32 res1;
    s32 res2;
    s32 res3;
    s32 res4;
} M00_M00_Playinggangster_PlayPokerImpatienceSpeech_Frame;
typedef char check_m00_m00_playinggangster_playpokerimpatiencespeech_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Playinggangster_PlayPokerImpatienceSpeech_Frame) == 0x28) ? 1 : -1];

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
    s32 turnCount;
    s32 waitRetries;
    REF partnerSS;
} M00_M00_Playinggangster_PlaySeatedAnimation_Frame;
typedef char check_m00_m00_playinggangster_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Playinggangster_PlaySeatedAnimation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M00_M00_Playinggangster_WalkToUseObjectState_run_Frame;
typedef char check_m00_m00_playinggangster_walktouseobjectstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Playinggangster_WalkToUseObjectState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToOffsetFromObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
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
extern const STATECONTROLLER Alllevels_Guard_StoreHeldWeaponState;
extern const STATECONTROLLER Alllevels_Guard_DeliverItemToStorageState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomFriendlyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetReactionLevels_fc;
extern const STATECONTROLLER Alllevels_Guard_NotorietyResponseState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleSurrenderWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M00_M00_Gangstabase_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M00_M00_Gangstabase;
extern const STATECONTROLLER M00_M00_Gangstabase_root;
void M00_M00_Gangstabase_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
extern u8 Alllevels_Human_savedBurstShotLimit;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M00_M00_Gangstabase_savedUrinationSpeechPlayed;
extern u8 M00_M00_Playinggangster_savedHitmanNotYetSeen;
extern u32 M00_M00_Playinggangster_savedImpatienceLineIndex;

const FUNCTIONCONTROLLER M00_M00_Playinggangster_F205_fc;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_PlayPokerImpatienceSpeech_fc;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_root_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_WalkToUseObjectState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_WalkToUseObjectState_run_fc;
const STATECONTROLLER M00_M00_Playinggangster_WalkToUseObjectState;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_PlayCardsLoseAnimation_fc;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_OnStandUp_fc;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_PlayGetCardAnimation_fc;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_root_run_fc;
const STATECONTROLLER M00_M00_Playinggangster_root;
const FUNCTIONCONTROLLER M00_M00_Playinggangster_PlaySeatedAnimation_fc;
f32 M00_M00_Playinggangster_F205(ScriptState *pSS);
f32 M00_M00_Playinggangster_PlayPokerImpatienceSpeech(ScriptState *pSS);
f32 M00_M00_Playinggangster_root_enter(ScriptState *pSS);
f32 M00_M00_Playinggangster_WalkToUseObjectState_enter(ScriptState *pSS);
f32 M00_M00_Playinggangster_WalkToUseObjectState_run(ScriptState *pSS);
void M00_M00_Playinggangster_Imports(ScriptState *pSS);
f32 M00_M00_Playinggangster_PlayCardsLoseAnimation(ScriptState *pSS);
void M00_M00_Playinggangster_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Playinggangster_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Playinggangster_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Playinggangster_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M00_M00_Playinggangster_OnStandUp(ScriptState *pSS);
f32 M00_M00_Playinggangster_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M00_M00_Playinggangster_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Playinggangster_PlayGetCardAnimation(ScriptState *pSS);
f32 M00_M00_Playinggangster_root_run(ScriptState *pSS);
void M00_M00_Playinggangster_StaticImports(ScriptState *pSS);
void M00_M00_Playinggangster_Initialize(void);
f32 M00_M00_Playinggangster_PlaySeatedAnimation(ScriptState *pSS);
void M00_M00_Playinggangster_UnpackResources(ScriptState *pSS);
void M00_M00_Playinggangster_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_M00_Playinggangster_functions[] = {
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
    &M00_M00_Playinggangster_AdjustFinalPerceptionLevel_fc,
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
    &M00_M00_Playinggangster_PlaySeatedAnimation_fc,
    &M00_M00_Playinggangster_DisableUpperBodyHoldAnimations_fc,
    &M00_M00_Playinggangster_OnStandUp_fc,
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
    &M00_M00_Playinggangster_PlayGetCardAnimation_fc,
    &M00_M00_Playinggangster_F205_fc,
};
static const STATECONTROLLER *const M00_M00_Playinggangster_virtual_states[] = {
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
const FUNCTIONCONTROLLER M00_M00_Playinggangster_F205_fc = { M00_M00_Playinggangster_F205, sizeof(M00_M00_Playinggangster_F205_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_PlayPokerImpatienceSpeech_fc = { M00_M00_Playinggangster_PlayPokerImpatienceSpeech, sizeof(M00_M00_Playinggangster_PlayPokerImpatienceSpeech_Frame), SC_LOCALS_SIZE(M00_M00_Playinggangster_PlayPokerImpatienceSpeech_Frame, res1), 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_root_enter_fc = { M00_M00_Playinggangster_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_WalkToUseObjectState_enter_fc = { M00_M00_Playinggangster_WalkToUseObjectState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_WalkToUseObjectState_run_fc = { M00_M00_Playinggangster_WalkToUseObjectState_run, sizeof(M00_M00_Playinggangster_WalkToUseObjectState_run_Frame), SC_LOCALS_SIZE(M00_M00_Playinggangster_WalkToUseObjectState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_PlayCardsLoseAnimation_fc = { M00_M00_Playinggangster_PlayCardsLoseAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_DisableUpperBodyHoldAnimations_fc = { M00_M00_Playinggangster_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_OnStandUp_fc = { M00_M00_Playinggangster_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_AdjustFinalPerceptionLevel_fc = { M00_M00_Playinggangster_AdjustFinalPerceptionLevel, sizeof(M00_M00_Playinggangster_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_PlayGetCardAnimation_fc = { M00_M00_Playinggangster_PlayGetCardAnimation, sizeof(M00_M00_Playinggangster_PlayGetCardAnimation_Frame), SC_LOCALS_SIZE(M00_M00_Playinggangster_PlayGetCardAnimation_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_root_run_fc = { M00_M00_Playinggangster_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Playinggangster_PlaySeatedAnimation_fc = { M00_M00_Playinggangster_PlaySeatedAnimation, sizeof(M00_M00_Playinggangster_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M00_M00_Playinggangster_PlaySeatedAnimation_Frame, frameFlags), 0 };
const STATECONTROLLER M00_M00_Playinggangster_root = { &M00_M00_Playinggangster_root_run_fc, &M00_M00_Playinggangster_root_enter_fc, 0, 0, M00_M00_Playinggangster_functions, 1, 7, &M00_M00_Gangstabase_root, 0 };
const STATECONTROLLER M00_M00_Playinggangster_WalkToUseObjectState = { &M00_M00_Playinggangster_WalkToUseObjectState_run_fc, &M00_M00_Playinggangster_WalkToUseObjectState_enter_fc, 0, 0, M00_M00_Playinggangster_functions, 2, 7, &M00_M00_Playinggangster_root, 0 };
static const SCRIPTIMPORT M00_M00_Playinggangster_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 M00_M00_Playinggangster_savedHitmanNotYetSeen;
extern u32 M00_M00_Playinggangster_savedImpatienceLineIndex;
static const SAVEGAMESTATICS M00_M00_Playinggangster_statics[] = { { SGST_RAW, sizeof(M00_M00_Playinggangster_savedHitmanNotYetSeen), &M00_M00_Playinggangster_savedHitmanNotYetSeen }, { SGST_RAW, sizeof(M00_M00_Playinggangster_savedImpatienceLineIndex), &M00_M00_Playinggangster_savedImpatienceLineIndex }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_M00_Playinggangster = {
    "M00_M00_Playinggangster",
    sizeof(M00_M00_Playinggangster_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M00_M00_Playinggangster_root,
    &__ob_script_M00_M00_Gangstabase,
    M00_M00_Playinggangster_virtual_states,
    M00_M00_Playinggangster_ProcessMessage,
    M00_M00_Playinggangster_Initialize,
    M00_M00_Playinggangster_statics,
    M00_M00_Playinggangster_Imports,
    M00_M00_Playinggangster_StaticImports,
    M00_M00_Playinggangster_UnpackResources,
    M00_M00_Playinggangster_UnpackStaticResources,
    M00_M00_Playinggangster_properties
};

f32 M00_M00_Playinggangster_F205(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Playinggangster_F205_Frame *frame;
    M00_M00_Playinggangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Playinggangster_F205_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((u32)pScriptVariables->gangsterFlags >> 1) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M00_M00_Playinggangster_PlayPokerImpatienceSpeech(ScriptState *pSS) {
    struct SpeechFrame {
        LocalVarEntry header;
        s32 lineIndex;
        s32 res1;
        s32 res2;
        s32 res3;
        s32 res4;
    };
    struct PlaySpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *resource;
    };
    typedef char CheckSpeechFrame[sizeof(void *) != 4 || sizeof(struct SpeechFrame) == 0x28 ? 1 : -1];
    typedef char CheckPlaySpeechArgs[sizeof(void *) != 4 || sizeof(struct PlaySpeechArgs) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct SpeechFrame *frame = (struct SpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(struct PlaySpeechArgs));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct PlaySpeechArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!M00_M00_Gangstabase_savedUrinationSpeechPlayed) {
            break;
        }
        switch (((const volatile struct SpeechFrame *)frame)->lineIndex) {
        case 1:
            ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->resource =
                "/M00/Oneliners/GangBangerPokerImpatience/M00_GBPI_01GB";
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->resource =
                "/M00/Oneliners/GangBangerPokerImpatience/M00_GBPI_03GB";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 3:
            ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->resource =
                "/M00/Oneliners/GangBangerPokerImpatience/M00_GBPI_04GB";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 4:
            ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->resource =
                "/M00/Oneliners/GangBangerPokerImpatience/M00_GBPI_02GB";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        goto clear_flag;
    case 2:
        frame->res1 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto clear_flag;
    case 3:
        frame->res2 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto clear_flag;
    case 4:
        frame->res3 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto clear_flag;
    case 5:
        frame->res4 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
clear_flag:
        M00_M00_Gangstabase_savedUrinationSpeechPlayed = 0;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M00_SetSpeechContext_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M00_M00_Playinggangster_root_enter_Children;

f32 M00_M00_Playinggangster_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Playinggangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_M00_Playinggangster_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Playinggangster_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M00_M00_Gangstabase_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->cardsGetCardAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cards_GetCard");
        pScriptVariables->playAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cards_Bet");
        pScriptVariables->cardsLoseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cards_Lose");
        pScriptVariables->flag2DC_0 = 0;
        pScriptVariables->flag2DC_1 = 1;
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 5;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->idleState = &M00_M00_Playinggangster_WalkToUseObjectState;
        pScriptVariables->visionSuppressed = 1;
        pScriptVariables->hearingSuppressed = 1;
        (Alllevels_Human_savedBurstShotLimit) = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Playinggangster_WalkToUseObjectState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Playinggangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_M00_Playinggangster_WalkToUseObjectState;
    }
    return __ob_rt_return(pSS);
}

f32 M00_M00_Playinggangster_WalkToUseObjectState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M00_M00_Playinggangster_WalkToUseObjectState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *next;
    LocalVarEntry *child;
    M00_M00_Playinggangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M00_M00_Playinggangster_WalkToUseObjectState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->waypoint = SC_ARGUMENT_WORD(pScriptVariables->useObjectWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->callFlags = *(volatile u8 *)&next->callFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        vframe->result = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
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

void M00_M00_Playinggangster_Imports(ScriptState *pSS) {
    u8 importedValue;
    M00_M00_Playinggangster_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M00_M00_Gangstabase_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2EC, sizeof(pScriptVariables->importedRef2EC));
    SF.Input(&pScriptVariables->watchedItem, sizeof(pScriptVariables->watchedItem));
    SF.Input(&pScriptVariables->partnerRef, sizeof(pScriptVariables->partnerRef));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag2DC_2 = importedValue;
    SF.Input(&pScriptVariables->importedRef2E8, sizeof(pScriptVariables->importedRef2E8));
    SF.Input(&pScriptVariables->useObjectWaypoint, sizeof(pScriptVariables->useObjectWaypoint));
}

f32 M00_M00_Playinggangster_PlayCardsLoseAnimation(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Playinggangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            next = pFrame->m_pNextVariables;
            {
                volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
                playback->clip = pScriptVariables->cardsLoseAnim;
                playback->mode = ANIMCON_StopMatching;
                playback->from = 0.0f;
                playback->to = 15.0f;
                playback->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->cardsLoseAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 16.0f;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_M00_Playinggangster_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M00_SetSpeechContext_Frame *callFrame;
    M00_M00_Playinggangster_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M00_SetSpeechContext_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->speechContext = 0;
    __ob_rt_call(pSS, &callFrame->header, 0x1B, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
    pScriptVariables->hearingSuppressed = 0;
    pScriptVariables->visionSuppressed = 0;
    SF.Free(callFrame);
}

void M00_M00_Playinggangster_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;

    if (((M00_M00_Playinggangster_savedHitmanNotYetSeen) & 0xFF) && (payload->subject == Alllevels_Perceptionconverter_savedHitman)) {
        (M00_M00_Playinggangster_savedHitmanNotYetSeen) = 0;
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

void M00_M00_Playinggangster_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if ((payload->type != ePerceptionType_Sound_HitmanThreatening) || !((M00_M00_Playinggangster_savedHitmanNotYetSeen) & 0xFF)) {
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

f32 M00_M00_Playinggangster_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Playinggangster_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M00_M00_Playinggangster_WalkToUseObjectState;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DisableUpperBodyHoldAnimations_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Playinggangster_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 owner;
    M00_M00_Playinggangster_Variables *pScriptVariables;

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
        owner = ScriptImports.Item__Getowner(pScriptVariables->watchedItem);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliprighthanditem(owner);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnStandUp_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Playinggangster_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Playinggangster_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M00_M00_Playinggangster_AdjustFinalPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Playinggangster_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M00_M00_Playinggangster_AdjustFinalPerceptionLevel_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.type == ePerceptionType_HitmanTrespasing) {
            frame->result = 4;
            break;
        }
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

void M00_M00_Playinggangster_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M00_M00_Playinggangster_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_perception:
        M00_M00_Playinggangster_on_perception(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M00_M00_Playinggangster_on_checkinsideenter(pSS, msg, pData);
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
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M00_M00_Playinggangster_PlayGetCardAnimation_Children;

f32 M00_M00_Playinggangster_PlayGetCardAnimation(ScriptState *pSS) {
    Alllevels_Human_AttachItemToRightHand_Frame *next;
    LocalVarEntry *next2;
    Alllevels_Human_AttachItemToRightHand_Frame *next3;
    LocalVarEntry *pFrame;
    volatile M00_M00_Playinggangster_PlayGetCardAnimation_Frame *vframe;
    LocalVarEntry *child;
    M00_M00_Playinggangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M00_M00_Playinggangster_PlayGetCardAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_M00_Playinggangster_PlayGetCardAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Playinggangster_PlayGetCardAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            break;
        }
        vframe->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->cardsGetCardAnim, eMeta_PICKUP);
        if (vframe->metakeyframenr == -1) {
            next2 = pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *playback = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next2;
                playback->clip = pScriptVariables->cardsGetCardAnim;
                playback->playbackMode = ANIMCON_StopMatching;
                playback->from = 0.0f;
                playback->to = (f32)vframe->metakeyframenr;
                playback->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
        next3 = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        next3->actor = pSS->m_rThis;
        next3->item = pScriptVariables->watchedItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        vframe->turnResult = (vframe->turnResult & 0xFE) | (next->frameFlags & 1);
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next;
            vargs->clip = pScriptVariables->cardsGetCardAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = (f32)(vframe->metakeyframenr + 1);
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Playinggangster_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_M00_Playinggangster_root_enter_fc);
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

void M00_M00_Playinggangster_StaticImports(ScriptState *pSS) {
}

void M00_M00_Playinggangster_Initialize(void) {
    M00_M00_Playinggangster_savedImpatienceLineIndex = 0;
    (M00_M00_Playinggangster_savedHitmanNotYetSeen) = 1;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_SaveInterruptedState_Frame Alllevels_Human_SaveInterruptedState;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M00_M00_Playinggangster_F205_Frame M00_M00_Playinggangster_F205;
    LocalVarEntry header;
    M00_M00_Playinggangster_PlayGetCardAnimation_Frame M00_M00_Playinggangster_PlayGetCardAnimation;
    M00_M00_Playinggangster_PlayPokerImpatienceSpeech_Frame M00_M00_Playinggangster_PlayPokerImpatienceSpeech;
} M00_M00_Playinggangster_PlaySeatedAnimation_Children;

f32 M00_M00_Playinggangster_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PlayingVars {
        u8 pad_000[SC_MEMBER_OFFSET(M00_M00_Playinggangster_Variables, seatedClip)];
        anim sitAnim;
        u8 pad_226[SC_MEMBER_OFFSET(M00_M00_Playinggangster_Variables, gangsterFlags) - SC_MEMBER_OFFSET(M00_M00_Playinggangster_Variables, savedClip)];
        ScriptFlagWord pokerFlags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M00_M00_Playinggangster_Variables, playAnim) - SC_MEMBER_OFFSET(M00_M00_Playinggangster_Variables, watchedItem)];
        anim playAnim;
        u8 pad_2F2[SC_MEMBER_OFFSET(M00_M00_Playinggangster_Variables, partnerRef) - SC_MEMBER_OFFSET(M00_M00_Playinggangster_Variables, cardsLoseAnim)];
        REF partnerRef;
    };
    struct PokerFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 turnCount;
        s32 waitRetries;
        REF partnerSS;
    };
    struct BoolResultArgs {
        LocalVarEntry header;
        u8 result;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct SpeechIndexArgs {
        LocalVarEntry header;
        s32 lineIndex;
    };
    struct PlayUbArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    typedef char CheckPlayingVars[sizeof(void *) != 4 || sizeof(struct PlayingVars) == 0x2FC ? 1 : -1];
    typedef char CheckPokerFrame[sizeof(void *) != 4 || sizeof(struct PokerFrame) == 0x24 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PlayingVars *vars = (struct PlayingVars *)pSS->m_pScriptVariables;
    struct PokerFrame *frame = (struct PokerFrame *)pFrame;
    volatile struct PokerFrame *vframe = (volatile struct PokerFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_M00_Playinggangster_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Playinggangster_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vframe->partnerSS = SF.FindScriptStateByRef(vars->partnerRef, "m00.m00_playinggangster");
        vframe->waitRetries = 0;
    case 2:
    case 3:
    case 6:
        return __ob_rt_alien_call(pSS, vframe->partnerSS, pFrame, 4U, &M00_M00_Playinggangster_F205_fc);
    case 4:
        ((volatile FlagBits8 *)&frame->flags)->b0 =
            ((const FlagBits8 *)&((const struct BoolResultArgs *)pFrame->m_pNextVariables)->result)->b0;
        if (!((volatile FlagBits8 *)&frame->flags)->b0 && vframe->waitRetries < 5) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 8.0f;
        }
    case 7:
        return __ob_rt_alien_call(pSS, vframe->partnerSS, pFrame, 8U, &M00_M00_Playinggangster_F205_fc);
    case 8:
        ((volatile FlagBits8 *)&frame->flags)->b1 =
            *(const u8 *)&((M00_M00_Playinggangster_PlayGetCardAnimation_Frame *)pFrame->m_pNextVariables)->turnResult;
        if (((volatile FlagBits8 *)&frame->flags)->b1) {
            __ob_rt_call(pSS, pFrame, 9, &M00_M00_Playinggangster_PlayGetCardAnimation_fc);
            return SC_CONTINUE;
        }
        break;
    case 9:
        vframe->turnCount = 0;
    case 10:
    case 11:
    case 24:
        if (!vars->pokerFlags.bits.b0) {
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        case 12: {
            volatile struct PlayAnimArgs *play = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            play->clip = vars->sitAnim;
            play->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        }
    case 25:
        __ob_rt_call(pSS, pFrame, 26, &M00_M00_Playinggangster_PlayCardsLoseAnimation_fc);
        return SC_CONTINUE;
    case 13:
    case 14: {
        REF partner;
        if (!vars->pokerFlags.bits.b2 && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 14;
            return SC_YIELD;
        }
        partner = vars->partnerRef;
        vars->pokerFlags.bits.b2 = 0;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = partner;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 15:
        ((struct SpeechIndexArgs *)pFrame->m_pNextVariables)->lineIndex = *(s32 *)&M00_M00_Playinggangster_savedImpatienceLineIndex;
        __ob_rt_call(pSS, pFrame, 16, &M00_M00_Playinggangster_PlayPokerImpatienceSpeech_fc);
        return SC_CONTINUE;
    case 16:
        if (*(s32 *)&M00_M00_Playinggangster_savedImpatienceLineIndex >= 5) {
            *(s32 *)&M00_M00_Playinggangster_savedImpatienceLineIndex = 1;
        }
        pFrame->m_lFunctionIndex = 17;
        return 3.0f;
    case 17:
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 18:
        if (ScriptImports.Engine__Randomrange(0, 3) == 0) {
            __ob_rt_call(pSS, pFrame, 19, &M00_M00_Playinggangster_PlayCardsLoseAnimation_fc);
            return SC_CONTINUE;
        }
        pFrame->m_lFunctionIndex = 22;
        return 1.0f;
    case 19: {
        volatile struct PlayUbArgs *ub = (volatile struct PlayUbArgs *)pFrame->m_pNextVariables;
        ub->clip = Alllevels_Human_savedAnim_UpperBody_ScratchHead;
        ((volatile FlagBits8 *)&ub->flags)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 20:
        __ob_rt_call(pSS, pFrame, 21, &M00_M00_Playinggangster_PlayGetCardAnimation_fc);
        return SC_CONTINUE;
    case 22: {
        volatile struct PlayAnimArgs *play = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        play->clip = vars->playAnim;
        play->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 23, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 21:
    case 23: {
        ScriptState *alien;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        *(&M00_M00_Playinggangster_savedImpatienceLineIndex) = *(&M00_M00_Playinggangster_savedImpatienceLineIndex) + 1;
        alien = SF.GetAlienScriptState(frame->partnerSS);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((struct PlayingVars *)alien->m_pScriptVariables)->pokerFlags.bits.b2 = 1;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        __ob_rt_call(pSS, pFrame, 24, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    }
    case 26:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_M00_Playinggangster_UnpackResources(ScriptState *pSS) {
}

void M00_M00_Playinggangster_UnpackStaticResources(ScriptState *pSS) {
}
