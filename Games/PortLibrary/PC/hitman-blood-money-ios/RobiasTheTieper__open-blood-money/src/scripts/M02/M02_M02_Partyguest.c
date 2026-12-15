#include "openblood/decompiled.h"
#include "payloads.h"
#include "M02_M02_Partymember.h"
#include "module-support.h"
#include "Alllevels/Civilian.h"

#define M02_M02_PARTYGUEST_VARIABLES \
    M02_M02_PARTYMEMBER_VARIABLES \
    union { \
        u32 guestFlags; \
        struct { \
            u8 pattedPartner : 1; \
            u8 flag2C0_1 : 1; \
            u8 flag2C0_2 : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF controller; \
    REF poseAnchor; \
    REF drinkSpot; \
    REF bartender; \
    anim lapDanceAnim; \
    anim loopClip; \
    anim poseClip; \
    anim leanOnRailingStopAnim; \
    anim patClip; \
    anim startAnim; \
    anim stopAnim; \
    anim pushButtonLeftAnim;

typedef struct {
    M02_M02_PARTYGUEST_VARIABLES
} M02_M02_Partyguest_Variables;
typedef char check_m02_m02_partyguest_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_Variables) == 0x2e4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 roll;
    u8 unknown16[2];
    s32 speechResult1;
    s32 speechResult2;
    s32 speechResult3;
    s32 speechResult4;
    s32 speechResult5;
} M02_M02_Partyguest_PlayRandomVipIdleSpeech_Frame;
typedef char check_m02_m02_partyguest_playrandomvipidlespeech_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_PlayRandomVipIdleSpeech_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M02_M02_Partyguest_SmokeAtSpotState_run_Frame;
typedef char check_m02_m02_partyguest_smokeatspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_SmokeAtSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 waitUntil;
    s32 walkResult;
    u16 clip;
    u8 unknown1E[2];
} M02_M02_Partyguest_WanderToWaypointState_run_Frame;
typedef char check_m02_m02_partyguest_wandertowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_WanderToWaypointState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 clip;
    u8 unknown16[2];
} M02_M02_Partyguest_ActionFinishedIdleState_run_Frame;
typedef char check_m02_m02_partyguest_actionfinishedidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_ActionFinishedIdleState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 vipSpeechResult;
    s32 guestSpeechResult;
    s32 moveResult;
    u16 gestureClip;
    u8 unknown22[2];
} M02_M02_Partyguest_IdleSpeechState_run_Frame;
typedef char check_m02_m02_partyguest_idlespeechstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_IdleSpeechState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M02_M02_Partyguest_LeanOnRailingState_run_Frame;
typedef char check_m02_m02_partyguest_leanonrailingstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_LeanOnRailingState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 callResult;
} M02_M02_Partyguest_ApproachTalkPartnerState_run_Frame;
typedef char check_m02_m02_partyguest_approachtalkpartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_ApproachTalkPartnerState_run_Frame) == 0x1c) ? 1 : -1];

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
} M02_M02_Partyguest_TalkReplyState_run_Frame;
typedef char check_m02_m02_partyguest_talkreplystate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_TalkReplyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult10;
    s32 speechResult11;
    s32 speechResult12;
    s32 speechResult13;
    s32 speechResult14;
    s32 speechResult15;
    s32 speechResult16;
    s32 speechResult17;
    s32 speechResult18;
    s32 speechResult19;
    s32 speechResult8;
    s32 speechResult9;
    u16 replyAnimClipA;
    u16 replyAnimClipB;
    u16 gestureClip;
    u8 unknown4A[2];
} M02_M02_Partyguest_TalkToPartnerState_run_Frame;
typedef char check_m02_m02_partyguest_talktopartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_TalkToPartnerState_run_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 clip;
    u8 unknown16[2];
} M02_M02_Partyguest_ConversationIdleState_run_Frame;
typedef char check_m02_m02_partyguest_conversationidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_ConversationIdleState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstCallResult;
    s32 secondCallResult;
} M02_M02_Partyguest_PushButtonState_run_Frame;
typedef char check_m02_m02_partyguest_pushbuttonstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_PushButtonState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M02_M02_Partyguest_GoToBartenderState_run_Frame;
typedef char check_m02_m02_partyguest_gotobartenderstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_GoToBartenderState_run_Frame) == 0x18) ? 1 : -1];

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
} M02_M02_Partyguest_PickUpDrinkState_run_Frame;
typedef char check_m02_m02_partyguest_pickupdrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_PickUpDrinkState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 pickUpResult;
    u8 unknown15[3];
    ScriptArgumentWord moveResult;
    v3 anchorDirection;
    u32 anchor;
    v3 anchorPosition;
} M02_M02_Partyguest_ConsumeItemState_run_Frame;
typedef char check_m02_m02_partyguest_consumeitemstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_ConsumeItemState_run_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 endTime;
    u16 randomClip;
    u8 unknown1A[2];
} M02_M02_Partyguest_GreetGuestState_run_Frame;
typedef char check_m02_m02_partyguest_greetgueststate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_GreetGuestState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M02_M02_Partyguest_DrinkAtSpotState_run_Frame;
typedef char check_m02_m02_partyguest_drinkatspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_DrinkAtSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    s32 moveResult;
} M02_M02_Partyguest_PatPartnerState_run_Frame;
typedef char check_m02_m02_partyguest_patpartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_PatPartnerState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ConsumeItem_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpDrinkWithLeftHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_root_enter_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_ChooseListenAnimation_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_ChooseTalkAnimation_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_ChooseIdleAnimation_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_GetUpFromFront_fc;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_GetUpFromFrontFast_fc;
extern const SCRIPTCREATOR __ob_script_M02_M02_Partymember;
extern const STATECONTROLLER M02_M02_Partymember_root;
extern const FUNCTIONCONTROLLER M02_M02_Partymember_GreetGuest_fc;
void M02_M02_Partymember_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M02_M02_Partyguest_MoveToRelativePosition_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_GoToBartenderState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_GoToBartenderState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_GoToBartenderState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_PickUpDrinkState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_PickUpDrinkState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_PickUpDrinkState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_DrinkServedState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_DrinkServedState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_DrinkServedState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_WaitForDrinkState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_WaitForDrinkState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_WaitForDrinkState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ConsumeItemState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ConsumeItemState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_ConsumeItemState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ChoosePartyActivityState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ChoosePartyActivityState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_GreetGuestState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_GreetGuestState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_GreetGuestState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_GreetGuestState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_DrinkAtSpotState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_DrinkAtSpotState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_DrinkAtSpotState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_PatPartnerState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_PatPartnerState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_PatPartnerState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_SmokeAtSpotState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_SmokeAtSpotState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_SmokeAtSpotState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_WanderToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_WanderToWaypointState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_WanderToWaypointState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ActionFinishedIdleState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ActionFinishedIdleState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_ActionFinishedIdleState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_IdleSpeechState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_IdleSpeechState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_IdleSpeechState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_LeanOnRailingState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_LeanOnRailingState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_LeanOnRailingState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_LeanOnRailingState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ChoosePartyActivityState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_ChoosePartyActivityState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_GuestTalkState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_GuestTalkState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ApproachTalkPartnerState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ApproachTalkPartnerState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_ApproachTalkPartnerState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_TalkReplyState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_TalkReplyState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_TalkReplyState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_TalkToPartnerState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_TalkToPartnerState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_TalkToPartnerState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ConversationIdleState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_ConversationIdleState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_ConversationIdleState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_PushButtonState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_PushButtonState_run_fc;
const STATECONTROLLER M02_M02_Partyguest_PushButtonState;
const FUNCTIONCONTROLLER M02_M02_Partyguest_PlayRandomVipIdleSpeech_fc;
const FUNCTIONCONTROLLER M02_M02_Partyguest_root_run_fc;
const STATECONTROLLER M02_M02_Partyguest_root;
f32 M02_M02_Partyguest_MoveToRelativePosition(ScriptState *pSS);
f32 M02_M02_Partyguest_root_enter(ScriptState *pSS);
void M02_M02_Partyguest_Imports(ScriptState *pSS);
void M02_M02_Partyguest_on_evm02_partycontroller_init(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_on_evm02_party_changetodrunken(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Partyguest_GoToBartenderState_enter(ScriptState *pSS);
void M02_M02_Partyguest_GoToBartenderState_on_evm02_serveguestdrink(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_GoToBartenderState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Partyguest_GoToBartenderState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_PickUpDrinkState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_PickUpDrinkState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_DrinkServedState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_DrinkServedState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_WaitForDrinkState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_WaitForDrinkState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_ConsumeItemState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_ConsumeItemState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_ChoosePartyActivityState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_ChoosePartyActivityState_destroy(ScriptState *pSS);
f32 M02_M02_Partyguest_GreetGuestState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_GreetGuestState_destroy(ScriptState *pSS);
f32 M02_M02_Partyguest_GreetGuestState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_DrinkAtSpotState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_DrinkAtSpotState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_PatPartnerState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_PatPartnerState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_SmokeAtSpotState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_SmokeAtSpotState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_WanderToWaypointState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_WanderToWaypointState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_ActionFinishedIdleState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_ActionFinishedIdleState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_IdleSpeechState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_IdleSpeechState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_LeanOnRailingState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_LeanOnRailingState_destroy(ScriptState *pSS);
f32 M02_M02_Partyguest_LeanOnRailingState_run(ScriptState *pSS);
void M02_M02_Partyguest_ConsumeItemState_on_message_9a1(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ConsumeItemState_on_message_9a3(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ConsumeItemState_on_message_9a4(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ConsumeItemState_on_message_9a2(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ConsumeItemState_on_message_9a9(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ConsumeItemState_on_message_9a6(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ConsumeItemState_on_message_9a7(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ConsumeItemState_on_message_9a5(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ConsumeItemState_on_message_9a0(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_ConsumeItemState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Partyguest_ChoosePartyActivityState_run(ScriptState *pSS);
void M02_M02_Partyguest_GuestTalkState_on_evm02_guesttalk(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Partyguest_GuestTalkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Partyguest_GuestTalkState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_ApproachTalkPartnerState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_ApproachTalkPartnerState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_TalkReplyState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_TalkReplyState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_TalkToPartnerState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_TalkToPartnerState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_ConversationIdleState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_ConversationIdleState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_PushButtonState_enter(ScriptState *pSS);
f32 M02_M02_Partyguest_PushButtonState_run(ScriptState *pSS);
f32 M02_M02_Partyguest_PlayRandomVipIdleSpeech(ScriptState *pSS);
f32 M02_M02_Partyguest_root_run(ScriptState *pSS);
void M02_M02_Partyguest_StaticImports(ScriptState *pSS);
void M02_M02_Partyguest_Initialize(void);
void M02_M02_Partyguest_UnpackResources(ScriptState *pSS);
void M02_M02_Partyguest_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Partyguest_functions[] = {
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
    &M02_M02_Partymember_ChooseListenAnimation_fc,
    &M02_M02_Partymember_GreetGuest_fc,
    &M02_M02_Partymember_GetUpFromFrontFast_fc,
};
enum {
    VSlot_WalkToPosition = 23
};
static const STATECONTROLLER *const M02_M02_Partyguest_virtual_states[] = {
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
typedef struct {
    LocalVarEntry header;
    s32 result;
    f32 x;
    f32 y;
    f32 z;
    REF relativeTo;
    const FUNCTIONCONTROLLER *followUp;
    u8 outcomes;
    u8 unknown2D[3];
    s32 followUpResult;
    s32 failureResult;
    REF referenceObject;
    v3 destination;
} M02_M02_Partyguest_MoveToRelativePosition_Frame;
typedef char check_m02_m02_partyguest_movetorelativeposition_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_MoveToRelativePosition_Frame) == 0x48) ? 1 : -1];
static unsigned short M02_M02_Partyguest_MoveToRelativePosition_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M02_M02_Partyguest_MoveToRelativePosition_Frame, followUp), SC_MEMBER_END(M02_M02_Partyguest_MoveToRelativePosition_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER M02_M02_Partyguest_MoveToRelativePosition_fc = { M02_M02_Partyguest_MoveToRelativePosition, sizeof(M02_M02_Partyguest_MoveToRelativePosition_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_MoveToRelativePosition_Frame, outcomes), M02_M02_Partyguest_MoveToRelativePosition_fc_strings };
const FUNCTIONCONTROLLER M02_M02_Partyguest_root_enter_fc = { M02_M02_Partyguest_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_GoToBartenderState_enter_fc = { M02_M02_Partyguest_GoToBartenderState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_GoToBartenderState_run_fc = { M02_M02_Partyguest_GoToBartenderState_run, sizeof(M02_M02_Partyguest_GoToBartenderState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_GoToBartenderState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_PickUpDrinkState_enter_fc = { M02_M02_Partyguest_PickUpDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_PickUpDrinkState_run_fc = { M02_M02_Partyguest_PickUpDrinkState_run, sizeof(M02_M02_Partyguest_PickUpDrinkState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_PickUpDrinkState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_DrinkServedState_enter_fc = { M02_M02_Partyguest_DrinkServedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_DrinkServedState_run_fc = { M02_M02_Partyguest_DrinkServedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_WaitForDrinkState_enter_fc = { M02_M02_Partyguest_WaitForDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_WaitForDrinkState_run_fc = { M02_M02_Partyguest_WaitForDrinkState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ConsumeItemState_enter_fc = { M02_M02_Partyguest_ConsumeItemState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ConsumeItemState_run_fc = { M02_M02_Partyguest_ConsumeItemState_run, sizeof(M02_M02_Partyguest_ConsumeItemState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_ConsumeItemState_run_Frame, pickUpResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ChoosePartyActivityState_enter_fc = { M02_M02_Partyguest_ChoosePartyActivityState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ChoosePartyActivityState_destroy_fc = { M02_M02_Partyguest_ChoosePartyActivityState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_GreetGuestState_enter_fc = { M02_M02_Partyguest_GreetGuestState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_GreetGuestState_destroy_fc = { M02_M02_Partyguest_GreetGuestState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_GreetGuestState_run_fc = { M02_M02_Partyguest_GreetGuestState_run, sizeof(M02_M02_Partyguest_GreetGuestState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_GreetGuestState_run_Frame, endTime), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_DrinkAtSpotState_enter_fc = { M02_M02_Partyguest_DrinkAtSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_DrinkAtSpotState_run_fc = { M02_M02_Partyguest_DrinkAtSpotState_run, sizeof(M02_M02_Partyguest_DrinkAtSpotState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_DrinkAtSpotState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_PatPartnerState_enter_fc = { M02_M02_Partyguest_PatPartnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_PatPartnerState_run_fc = { M02_M02_Partyguest_PatPartnerState_run, sizeof(M02_M02_Partyguest_PatPartnerState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_PatPartnerState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_SmokeAtSpotState_enter_fc = { M02_M02_Partyguest_SmokeAtSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_SmokeAtSpotState_run_fc = { M02_M02_Partyguest_SmokeAtSpotState_run, sizeof(M02_M02_Partyguest_SmokeAtSpotState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_SmokeAtSpotState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_WanderToWaypointState_enter_fc = { M02_M02_Partyguest_WanderToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_WanderToWaypointState_run_fc = { M02_M02_Partyguest_WanderToWaypointState_run, sizeof(M02_M02_Partyguest_WanderToWaypointState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_WanderToWaypointState_run_Frame, waitUntil), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ActionFinishedIdleState_enter_fc = { M02_M02_Partyguest_ActionFinishedIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ActionFinishedIdleState_run_fc = { M02_M02_Partyguest_ActionFinishedIdleState_run, sizeof(M02_M02_Partyguest_ActionFinishedIdleState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_ActionFinishedIdleState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_IdleSpeechState_enter_fc = { M02_M02_Partyguest_IdleSpeechState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_IdleSpeechState_run_fc = { M02_M02_Partyguest_IdleSpeechState_run, sizeof(M02_M02_Partyguest_IdleSpeechState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_IdleSpeechState_run_Frame, vipSpeechResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_LeanOnRailingState_enter_fc = { M02_M02_Partyguest_LeanOnRailingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_LeanOnRailingState_destroy_fc = { M02_M02_Partyguest_LeanOnRailingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_LeanOnRailingState_run_fc = { M02_M02_Partyguest_LeanOnRailingState_run, sizeof(M02_M02_Partyguest_LeanOnRailingState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_LeanOnRailingState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ChoosePartyActivityState_run_fc = { M02_M02_Partyguest_ChoosePartyActivityState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_GuestTalkState_run_fc = { M02_M02_Partyguest_GuestTalkState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ApproachTalkPartnerState_enter_fc = { M02_M02_Partyguest_ApproachTalkPartnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ApproachTalkPartnerState_run_fc = { M02_M02_Partyguest_ApproachTalkPartnerState_run, sizeof(M02_M02_Partyguest_ApproachTalkPartnerState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_ApproachTalkPartnerState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_TalkReplyState_enter_fc = { M02_M02_Partyguest_TalkReplyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_TalkReplyState_run_fc = { M02_M02_Partyguest_TalkReplyState_run, sizeof(M02_M02_Partyguest_TalkReplyState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_TalkReplyState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_TalkToPartnerState_enter_fc = { M02_M02_Partyguest_TalkToPartnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_TalkToPartnerState_run_fc = { M02_M02_Partyguest_TalkToPartnerState_run, sizeof(M02_M02_Partyguest_TalkToPartnerState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_TalkToPartnerState_run_Frame, speechResult10), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ConversationIdleState_enter_fc = { M02_M02_Partyguest_ConversationIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_ConversationIdleState_run_fc = { M02_M02_Partyguest_ConversationIdleState_run, sizeof(M02_M02_Partyguest_ConversationIdleState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_ConversationIdleState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_PushButtonState_enter_fc = { M02_M02_Partyguest_PushButtonState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_PushButtonState_run_fc = { M02_M02_Partyguest_PushButtonState_run, sizeof(M02_M02_Partyguest_PushButtonState_run_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_PushButtonState_run_Frame, firstCallResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_PlayRandomVipIdleSpeech_fc = { M02_M02_Partyguest_PlayRandomVipIdleSpeech, sizeof(M02_M02_Partyguest_PlayRandomVipIdleSpeech_Frame), SC_LOCALS_SIZE(M02_M02_Partyguest_PlayRandomVipIdleSpeech_Frame, roll), 0 };
const FUNCTIONCONTROLLER M02_M02_Partyguest_root_run_fc = { M02_M02_Partyguest_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M02_M02_Partyguest_root = { &M02_M02_Partyguest_root_run_fc, &M02_M02_Partyguest_root_enter_fc, 0, 0, M02_M02_Partyguest_functions, 1, 6, &M02_M02_Partymember_root, 0 };
const STATECONTROLLER M02_M02_Partyguest_GoToBartenderState = { &M02_M02_Partyguest_GoToBartenderState_run_fc, &M02_M02_Partyguest_GoToBartenderState_enter_fc, 0, M02_M02_Partyguest_GoToBartenderState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_PickUpDrinkState = { &M02_M02_Partyguest_PickUpDrinkState_run_fc, &M02_M02_Partyguest_PickUpDrinkState_enter_fc, 0, M02_M02_Partyguest_GoToBartenderState_messages, M02_M02_Partyguest_functions, 4, 6, &M02_M02_Partyguest_GoToBartenderState, 0 };
const STATECONTROLLER M02_M02_Partyguest_DrinkServedState = { &M02_M02_Partyguest_DrinkServedState_run_fc, &M02_M02_Partyguest_DrinkServedState_enter_fc, 0, M02_M02_Partyguest_GoToBartenderState_messages, M02_M02_Partyguest_functions, 4, 6, &M02_M02_Partyguest_GoToBartenderState, 0 };
const STATECONTROLLER M02_M02_Partyguest_WaitForDrinkState = { &M02_M02_Partyguest_WaitForDrinkState_run_fc, &M02_M02_Partyguest_WaitForDrinkState_enter_fc, 0, M02_M02_Partyguest_GoToBartenderState_messages, M02_M02_Partyguest_functions, 4, 6, &M02_M02_Partyguest_GoToBartenderState, 0 };
const STATECONTROLLER M02_M02_Partyguest_ConsumeItemState = { &M02_M02_Partyguest_ConsumeItemState_run_fc, &M02_M02_Partyguest_ConsumeItemState_enter_fc, 0, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_GreetGuestState = { &M02_M02_Partyguest_GreetGuestState_run_fc, &M02_M02_Partyguest_GreetGuestState_enter_fc, &M02_M02_Partyguest_GreetGuestState_destroy_fc, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_DrinkAtSpotState = { &M02_M02_Partyguest_DrinkAtSpotState_run_fc, &M02_M02_Partyguest_DrinkAtSpotState_enter_fc, 0, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_PatPartnerState = { &M02_M02_Partyguest_PatPartnerState_run_fc, &M02_M02_Partyguest_PatPartnerState_enter_fc, 0, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_SmokeAtSpotState = { &M02_M02_Partyguest_SmokeAtSpotState_run_fc, &M02_M02_Partyguest_SmokeAtSpotState_enter_fc, 0, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_WanderToWaypointState = { &M02_M02_Partyguest_WanderToWaypointState_run_fc, &M02_M02_Partyguest_WanderToWaypointState_enter_fc, 0, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_ActionFinishedIdleState = { &M02_M02_Partyguest_ActionFinishedIdleState_run_fc, &M02_M02_Partyguest_ActionFinishedIdleState_enter_fc, 0, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_IdleSpeechState = { &M02_M02_Partyguest_IdleSpeechState_run_fc, &M02_M02_Partyguest_IdleSpeechState_enter_fc, 0, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_LeanOnRailingState = { &M02_M02_Partyguest_LeanOnRailingState_run_fc, &M02_M02_Partyguest_LeanOnRailingState_enter_fc, &M02_M02_Partyguest_LeanOnRailingState_destroy_fc, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_ChoosePartyActivityState = { &M02_M02_Partyguest_ChoosePartyActivityState_run_fc, &M02_M02_Partyguest_ChoosePartyActivityState_enter_fc, &M02_M02_Partyguest_ChoosePartyActivityState_destroy_fc, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 2, 6, &M02_M02_Partyguest_root, 0 };
const STATECONTROLLER M02_M02_Partyguest_GuestTalkState = { &M02_M02_Partyguest_GuestTalkState_run_fc, 0, 0, M02_M02_Partyguest_GuestTalkState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
const STATECONTROLLER M02_M02_Partyguest_ApproachTalkPartnerState = { &M02_M02_Partyguest_ApproachTalkPartnerState_run_fc, &M02_M02_Partyguest_ApproachTalkPartnerState_enter_fc, 0, M02_M02_Partyguest_GuestTalkState_messages, M02_M02_Partyguest_functions, 4, 6, &M02_M02_Partyguest_GuestTalkState, 0 };
const STATECONTROLLER M02_M02_Partyguest_TalkReplyState = { &M02_M02_Partyguest_TalkReplyState_run_fc, &M02_M02_Partyguest_TalkReplyState_enter_fc, 0, M02_M02_Partyguest_GuestTalkState_messages, M02_M02_Partyguest_functions, 4, 6, &M02_M02_Partyguest_GuestTalkState, 0 };
const STATECONTROLLER M02_M02_Partyguest_TalkToPartnerState = { &M02_M02_Partyguest_TalkToPartnerState_run_fc, &M02_M02_Partyguest_TalkToPartnerState_enter_fc, 0, M02_M02_Partyguest_GuestTalkState_messages, M02_M02_Partyguest_functions, 4, 6, &M02_M02_Partyguest_GuestTalkState, 0 };
const STATECONTROLLER M02_M02_Partyguest_ConversationIdleState = { &M02_M02_Partyguest_ConversationIdleState_run_fc, &M02_M02_Partyguest_ConversationIdleState_enter_fc, 0, M02_M02_Partyguest_GuestTalkState_messages, M02_M02_Partyguest_functions, 4, 6, &M02_M02_Partyguest_GuestTalkState, 0 };
const STATECONTROLLER M02_M02_Partyguest_PushButtonState = { &M02_M02_Partyguest_PushButtonState_run_fc, &M02_M02_Partyguest_PushButtonState_enter_fc, 0, M02_M02_Partyguest_ConsumeItemState_messages, M02_M02_Partyguest_functions, 3, 6, &M02_M02_Partyguest_ChoosePartyActivityState, 0 };
static const SCRIPTIMPORT M02_M02_Partyguest_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Partyguest_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    REF item;
    REF target;
    u8 unknown8[52];
} M02_M02_Partyguest_GoToBartenderState_Variables;
typedef char check_m02_m02_partyguest_gotobartenderstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_GoToBartenderState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    REF item;
    REF dropTarget;
    u8 unknown8[52];
} M02_M02_Partyguest_PickUpDrinkState_Variables;
typedef char check_m02_m02_partyguest_pickupdrinkstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_PickUpDrinkState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 dialogueIndex;
    u8 unknown4[56];
} M02_M02_Partyguest_GuestTalkState_Variables;
typedef char check_m02_m02_partyguest_guesttalkstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_GuestTalkState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 dialogueIndex;
    u8 unknown4[56];
} M02_M02_Partyguest_TalkReplyState_Variables;
typedef char check_m02_m02_partyguest_talkreplystate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_TalkReplyState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 dialogueIndex;
    s32 turnsRemaining;
    u8 unknown8[52];
} M02_M02_Partyguest_TalkToPartnerState_Variables;
typedef char check_m02_m02_partyguest_talktopartnerstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partyguest_TalkToPartnerState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M02_M02_Partyguest_GoToBartenderState_Variables goToBartenderState;
    M02_M02_Partyguest_PickUpDrinkState_Variables pickUpDrinkState;
    M02_M02_Partyguest_GuestTalkState_Variables guestTalkState;
    M02_M02_Partyguest_TalkReplyState_Variables talkReplyState;
    M02_M02_Partyguest_TalkToPartnerState_Variables talkToPartnerState;
    Alllevels_Civilian_StateVariables inherited;
} M02_M02_Partyguest_StateVariables;

const SCRIPTCREATOR __ob_script_M02_M02_Partyguest = {
    "M02_M02_Partyguest",
    sizeof(M02_M02_Partyguest_Variables),
    sizeof(M02_M02_Partyguest_StateVariables),
    &M02_M02_Partyguest_root,
    &__ob_script_M02_M02_Partymember,
    M02_M02_Partyguest_virtual_states,
    M02_M02_Partyguest_ProcessMessage,
    M02_M02_Partyguest_Initialize,
    M02_M02_Partyguest_statics,
    M02_M02_Partyguest_Imports,
    M02_M02_Partyguest_StaticImports,
    M02_M02_Partyguest_UnpackResources,
    M02_M02_Partyguest_UnpackStaticResources,
    M02_M02_Partyguest_properties
};



f32 M02_M02_Partyguest_MoveToRelativePosition(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        volatile v3 offset;
        REF relativeTo;
        const FUNCTIONCONTROLLER *volatile followUp;
        volatile u8 outcomes;
        volatile s32 followUpResult;
        volatile s32 failureResult;
        volatile REF referenceObject;
        v3 destination;
    } RelativeMoveFrame;
    typedef struct {
        LocalVarEntry header;
        u8 moved;
        v3 destination;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
    } FollowUpArguments;
    enum { MOVED = 1,
        PATH_FAILED = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    RelativeMoveFrame *arguments;
    u16 frameSize;
    u16 requiredSize;

    frameSize = sizeof(FollowUpArguments);
    pFrame = __ob_rt_frame(pSS);
    arguments = (RelativeMoveFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (arguments->followUp != NULL) {
            requiredSize = arguments->followUp->m_lInputSize;
            if (frameSize < requiredSize) {
                frameSize = requiredSize;
            }
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        arguments->referenceObject = arguments->relativeTo;
        ScriptImports.Zgeom__Getobjectrelpos(&arguments->destination, arguments->referenceObject,
            arguments->offset.x, arguments->offset.y, arguments->offset.z);
        ((Alllevels_Basefunc_WalkToPosition_Frame *)pFrame->m_pNextVariables)->destination =
            ((const volatile RelativeMoveFrame *)pFrame)->destination;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition));
        return SC_CONTINUE;
    case 2:
        child = pFrame->m_pNextVariables;
        arguments->outcomes = (arguments->outcomes & ~MOVED) | (((const MoveArguments *)child)->moved & MOVED);
        if (!(arguments->outcomes & MOVED)) {
            arguments->failureResult = PATH_FAILED;
            arguments->result = arguments->failureResult;
            break;
        }
        ((FollowUpArguments *)child)->followUp = arguments->followUp;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    case 3:
        arguments->followUpResult = ((const FollowUpArguments *)pFrame->m_pNextVariables)->result;
        arguments->result = arguments->followUpResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partyguest_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Partyguest_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Partymember_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->loopClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Lean_on_Railing");
        pScriptVariables->poseClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Lean_on_Railing_Start");
        pScriptVariables->leanOnRailingStopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Lean_on_Railing_Stop");
        pScriptVariables->startAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Start");
        pScriptVariables->stopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Stop");
        pScriptVariables->pushButtonLeftAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Hero_Generic/PushButtonLeft");
        pScriptVariables->patClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pat_Bunny");
        pScriptVariables->lapDanceAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/LapDance");
        pScriptVariables->flag2C0_2 = 0;
        pScriptVariables->flag2C0_1 = 0;
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->controller = 0;
        pScriptVariables->drinkSpot = 0;
        pScriptVariables->bartender = 0;
        pScriptVariables->idleState = &M02_M02_Partyguest_ChoosePartyActivityState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Partyguest_Imports(ScriptState *pSS) {
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M02_M02_Partymember_Imports(pSS);
    SF.Input(&pScriptVariables->poseAnchor, sizeof(pScriptVariables->poseAnchor));
}

void M02_M02_Partyguest_on_evm02_partycontroller_init(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_partycontroller_init_Payload *payload = pData;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->flag2C0_2 = payload->partyActive;
    pScriptVariables->controller = payload->controller;
}

void M02_M02_Partyguest_on_evm02_party_changetodrunken(ScriptState *pSS, ZMSG msg, void *pData) {
    ((M02_M02_Partyguest_Variables *)pSS->m_pScriptVariables)->moveSet = eMoveSet_DRUNK;
}

void M02_M02_Partyguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_partycontroller_init:
        M02_M02_Partyguest_on_evm02_partycontroller_init(pSS, MSG_evm02_partycontroller_init, pData);
        return;
    case MSG_evm02_party_changetodrunken:
        M02_M02_Partyguest_on_evm02_party_changetodrunken(pSS, MSG_evm02_party_changetodrunken, pData);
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

f32 M02_M02_Partyguest_GoToBartenderState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Partyguest_GoToBartenderState_on_evm02_serveguestdrink(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF item;
        REF target;
    } DrinkOfferMessage;
    M02_M02_Partyguest_GoToBartenderState_Variables *state = pSS->m_pStateVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (pFrame == NULL) {
        ZDebugBreak();
    }
    if (((const DrinkOfferMessage *)pData)->item == 0) {
        ((ScriptStateTransitionFrame *)pFrame)->target = &M02_M02_Partyguest_DrinkServedState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
    } else {
        state->item = ((const DrinkOfferMessage *)pData)->item;
        state->target = ((const DrinkOfferMessage *)pData)->target;
        ((ScriptStateTransitionFrame *)pFrame)->target = &M02_M02_Partyguest_PickUpDrinkState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M02_M02_Partyguest_GoToBartenderState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_serveguestdrink:
        M02_M02_Partyguest_GoToBartenderState_on_evm02_serveguestdrink(pSS, msg, pData);
        return;
    }
    M02_M02_Partyguest_ConsumeItemState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M02_M02_Partyguest_GoToBartenderState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord moveResult;
    } DrinkRequestFrame;
    typedef struct {
        ScriptBool useRandomOffer;
        REF guest;
    } ServeGuestRequest;
    typedef char check_request_size[(sizeof(void *) != 4 || sizeof(ServeGuestRequest) == 8) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
        u8 outcomes;
        s32 continuationResult;
        s32 failureResult;
        s32 savedResult;
    } WaypointArguments;
    typedef char check_waypoint_layout[(sizeof(void *) != 4 || sizeof(WaypointArguments) == 0x34) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Partyguest_Variables *variables = pSS->m_pScriptVariables;
    DrinkRequestFrame *frame = (DrinkRequestFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(WaypointArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(WaypointArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile WaypointArguments *arguments = (volatile WaypointArguments *)pFrame->m_pNextVariables;
        arguments->waypoint = variables->drinkSpot;
        arguments->followUp = NULL;
        arguments->faceWaypoint = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        ServeGuestRequest request;
        request.useRandomOffer = 1;
        REF guest = pSS->m_rThis;
        request.guest = guest;
        frame->moveResult = ((const WaypointArguments *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(variables->bartender, MSG_evm02_serveguestreq, &request, guest);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    }
    case 3:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_WaitForDrinkState;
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

f32 M02_M02_Partyguest_PickUpDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_PickUpDrinkState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_PickUpDrinkWithLeftHand_Frame Alllevels_Human_PickUpDrinkWithLeftHand;
    Alllevels_Human_PutDownDrinkFromLeftHand_Frame Alllevels_Human_PutDownDrinkFromLeftHand;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_PickUpDrinkState_run_Children;

f32 M02_M02_Partyguest_PickUpDrinkState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 pickedUp;
    } PartyGuestState3Frame;
    typedef struct {
        LocalVarEntry header;
        struct { u8 pickedUp : 1; } succeeded;
        u8 pickupFlags;
        u8 pad16[2];
        REF item;
    } PickupItemArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror;
        u8 pad15;
        u16 clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        u8 dropFlags;
        u8 pad15[3];
        REF item;
        REF destination;
    } DropItemArguments;
    enum { CallFrameSize = sizeof(M02_M02_Partyguest_PickUpDrinkState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;
    const M02_M02_Partyguest_PickUpDrinkState_Variables *state = pSS->m_pStateVariables;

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
        volatile PickupItemArguments *pickup = (volatile PickupItemArguments *)pFrame->m_pNextVariables;
        pickup->item = state->item;
        pickup->pickupFlags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PickUpDrinkWithLeftHand_fc);
        return SC_CONTINUE;
    }
    case 2: {
        PickupItemArguments *prev = (PickupItemArguments *)pFrame->m_pNextVariables;
        ((PartyGuestState3Frame *)pFrame)->pickedUp.b0 = prev->succeeded.pickedUp;
        ((volatile LookArguments *)prev)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 3: {
        u16 clip = vars->drinkClip;
        volatile UpperBodyArguments *ub = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        ub->clip = clip;
        ub->mirror &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile DropItemArguments *drop = (volatile DropItemArguments *)pFrame->m_pNextVariables;
        drop->item = state->item;
        drop->destination = state->dropTarget;
        drop->dropFlags |= 1;
        ((volatile DropItemArguments *)pFrame->m_pNextVariables)->dropFlags &= (u8)~2;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PutDownDrinkFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            &M02_M02_Partyguest_DrinkServedState;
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

f32 M02_M02_Partyguest_DrinkServedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_DrinkServedState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partyguest_DrinkServedState_run(ScriptState *pSS) {
    typedef struct {
        u8 useRandomOffer;
        REF guest;
    } ServeGuestRequest;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M02_M02_Partyguest_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
    case 1: {
        ServeGuestRequest request = { 0, 0 };
        SF.SendCommand(variables->bartender, MSG_evm02_serveguestreq, &request, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    }
    case 2:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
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

f32 M02_M02_Partyguest_WaitForDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_WaitForDrinkState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_WaitForDrinkState_run_Children;

f32 M02_M02_Partyguest_WaitForDrinkState_run(ScriptState *pSS) {
    Alllevels_Human_PlayStandAnimationByTension_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partyguest_WaitForDrinkState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partyguest_WaitForDrinkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables;
        next->duration = (s32)(ScriptImports.Engine__Gettime() + 20.0f);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_DrinkServedState;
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

f32 M02_M02_Partyguest_ConsumeItemState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_ChoosePartyActivityState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaceLeftHandItem75Animation_Frame Alllevels_Human_PlaceLeftHandItem75Animation;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_ConsumeItemState_run_Children;

f32 M02_M02_Partyguest_ConsumeItemState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_ConsumeItemState_run_Frame *frame;
    volatile M02_M02_Partyguest_ConsumeItemState_run_Frame *vframe;
    LocalVarEntry *child;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Partyguest_ConsumeItemState_run_Frame *)pFrame;
    vframe = (volatile M02_M02_Partyguest_ConsumeItemState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partyguest_ConsumeItemState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partyguest_ConsumeItemState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->anchor = pScriptVariables->bartender;
        ScriptImports.Zgeom__Getposdir(vframe->anchor, &frame->anchorPosition, &frame->anchorDirection);
        ((volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->drinkSpot;
        ((volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->followCallback = NULL;
        ((volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->flag18_0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->bartender;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        vframe->pickUpResult = (vframe->pickUpResult & 0xFE) | (((Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->itemArg = pScriptVariables->bartender;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->biteLimit = 2;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->biteDelay = (sptr)(const STATECONTROLLER *)3;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->checkInfection = 1;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->clearAnim = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_ConsumeItem_fc);
        return SC_CONTINUE;
    case 5:
        ScriptImports.Item__Clearfooddrinkinfection(pScriptVariables->bartender);
        ((volatile Alllevels_Human_PlaceLeftHandItem75Animation_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->bartender;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaceLeftHandItem75Animation_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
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

f32 M02_M02_Partyguest_ChoosePartyActivityState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_ChoosePartyActivityState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partyguest_ChoosePartyActivityState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partyguest_GreetGuestState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partyguest_GreetGuestState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Partymember_GetUpFromFrontFast_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partyguest_GreetGuestState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 endTime;
        volatile u16 randomClip;
    } PartyGuestState7Frame;
    typedef struct {
        LocalVarEntry header;
        REF partner;
    } PartnerNotifyArguments;
    typedef struct {
        LocalVarEntry header;
        u16 chosenClip;
    } ChooseClipArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } AnimArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;
    PartyGuestState7Frame *frame = (PartyGuestState7Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile PartnerNotifyArguments *)pFrame->m_pNextVariables)->partner = vars->drinkSpot;
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Partymember_GreetGuest_fc);
        return SC_CONTINUE;
    case 2: {
        f32 baseTime = ScriptImports.Engine__Gettime() + 50.0f;
        frame->endTime = baseTime + ScriptImports.Engine__Random() * 30.0f;
    }
    case 3:
    case 4:
    case 7:
check_timer:
        if (!(frame->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5: {
            u16 clip = vars->standIdle;
            volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = clip;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        }
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M02_M02_Partymember_GetUpFromFront_fc);
        return SC_CONTINUE;
    case 6:
        if (ScriptImports.Engine__Gettime() < frame->endTime) {
            __ob_rt_call(pSS, pFrame, 8, &M02_M02_Partymember_ChooseIdleAnimation_fc);
            return SC_CONTINUE;
        }
        goto check_timer;
    case 8: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        frame->randomClip = ((const volatile ChooseClipArguments *)animArgs)->chosenClip;
        animArgs->clip = frame->randomClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            &M02_M02_Partyguest_ActionFinishedIdleState;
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

f32 M02_M02_Partyguest_DrinkAtSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_DrinkAtSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_DrinkAtSpotState_run_Children;

f32 M02_M02_Partyguest_DrinkAtSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M02_M02_Partyguest_DrinkAtSpotState_run_Frame *vframe;
    LocalVarEntry *child;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M02_M02_Partyguest_DrinkAtSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partyguest_DrinkAtSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partyguest_DrinkAtSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->drinkSpot;
        args->followCallback = NULL;
        args->flag18_0 = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->moveResult = ((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->startAnim;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->stopAnim;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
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

f32 M02_M02_Partyguest_PatPartnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    M02_M02_Partyguest_MoveToRelativePosition_Frame M02_M02_Partyguest_MoveToRelativePosition;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_PatPartnerState_run_Children;

f32 M02_M02_Partyguest_PatPartnerState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
        u8 padding[3];
        s32 moveResult;
    } GuestFrame;
    enum { FaceTarget = 50,
        Turned = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Partyguest_Variables *variables = pSS->m_pScriptVariables;
    M02_M02_Partyguest_PatPartnerState_run_Frame *frame = (M02_M02_Partyguest_PatPartnerState_run_Frame *)pFrame;
    u16 frameSize = sizeof(M02_M02_Partyguest_PatPartnerState_run_Children);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 faceSize = SC_VIRTUAL_FUNCTION(pSS, FaceTarget)->m_lInputSize;
        if (frameSize < faceSize) {
            frameSize = faceSize;
        }
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile M02_M02_Partyguest_MoveToRelativePosition_Frame *move = (volatile M02_M02_Partyguest_MoveToRelativePosition_Frame *)pFrame->m_pNextVariables;
        move->relativeTo = variables->drinkSpot;
        move->x = 46.0f;
        move->y = 0.0f;
        move->z = 36.0f;
        move->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Partyguest_MoveToRelativePosition_fc);
        return SC_CONTINUE;
    }
    case 2: {
        M02_M02_Partyguest_MoveToRelativePosition_Frame *child = (M02_M02_Partyguest_MoveToRelativePosition_Frame *)pFrame->m_pNextVariables;
        volatile Alllevels_Basefunc_CopyActorToReference_Frame *arguments = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)child;
        s32 moveResult = child->result;
        REF partner = variables->drinkSpot;
        frame->moveResult = moveResult;
        arguments->target = partner;
        arguments->quickTurn = 0;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, FaceTarget));
        return SC_CONTINUE;
    }
    case 3:
        frame->turnFlags = (frame->turnFlags & ~Turned) |
            (((const volatile GuestFrame *)pFrame->m_pNextVariables)->turnFlags & Turned);
        SF.SendCommand(variables->drinkSpot, MSG_evm02_slapbuttstart, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *play = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        play->clip = variables->patClip;
        play->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        variables->pattedPartner = 1;
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_GuestTalkState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M02_M02_Partyguest_SmokeAtSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_SmokeAtSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_SmokeAtSpotState_run_Children;

f32 M02_M02_Partyguest_SmokeAtSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M02_M02_Partyguest_SmokeAtSpotState_run_Frame *vframe;
    LocalVarEntry *child;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M02_M02_Partyguest_SmokeAtSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partyguest_SmokeAtSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partyguest_SmokeAtSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->drinkSpot;
        args->followCallback = NULL;
        args->flag18_0 = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->moveResult = ((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->smoking;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->smoking;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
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

f32 M02_M02_Partyguest_WanderToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_WanderToWaypointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_M02_Partymember_ChooseIdleAnimation_Frame M02_M02_Partymember_ChooseIdleAnimation;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_WanderToWaypointState_run_Children;

f32 M02_M02_Partyguest_WanderToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_WanderToWaypointState_run_Frame *frame;
    const volatile M02_M02_Partyguest_WanderToWaypointState_run_Frame *vframe;
    M02_MoveToTarget_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    f32 deadline;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Partyguest_WanderToWaypointState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Partyguest_WanderToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partyguest_WanderToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partyguest_WanderToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->drinkSpot);
        *(volatile sptr *)&next->followCallback = 0;
        *(volatile u8 *)&next->callFlags = *(volatile u8 *)&next->callFlags | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->result;
        deadline = ScriptImports.Engine__Gettime() + 40.0f;
        frame->waitUntil = (f32)(deadline + (ScriptImports.Engine__Random() * 20.0f));
    case 3:
    case 4:
    case 7:
wait_check:
        if (vframe->waitUntil <= ScriptImports.Engine__Gettime()) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
            __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        if (ScriptImports.Engine__Gettime() < vframe->waitUntil) {
            __ob_rt_call(pSS, pFrame, 8, &M02_M02_Partymember_ChooseIdleAnimation_fc);
            return SC_CONTINUE;
        } else {
            goto wait_check;
        }
    case 8:
        next2 = pFrame->m_pNextVariables;
        frame->clip = (u16)((M02_M02_Partymember_ChooseIdleAnimation_Frame *)next2)->chosenClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next2;
            vargs->clip = vframe->clip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 9:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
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

f32 M02_M02_Partyguest_ActionFinishedIdleState_enter(ScriptState *pSS) {
    REF messageSender;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        messageSender = pSS->m_rThis;
        SF.SendCommand(vars->controller, MSG_evm02_actionfinished, &messageSender, messageSender);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        vars->idleState = &M02_M02_Partyguest_ActionFinishedIdleState;
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_M02_Partyguest_PlayRandomVipIdleSpeech_Frame M02_M02_Partyguest_PlayRandomVipIdleSpeech;
    M02_M02_Partymember_ChooseIdleAnimation_Frame M02_M02_Partymember_ChooseIdleAnimation;
} M02_M02_Partyguest_ActionFinishedIdleState_run_Children;

f32 M02_M02_Partyguest_ActionFinishedIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_ActionFinishedIdleState_run_Frame *frame;
    const volatile M02_M02_Partyguest_ActionFinishedIdleState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Partyguest_ActionFinishedIdleState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Partyguest_ActionFinishedIdleState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partyguest_ActionFinishedIdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partyguest_ActionFinishedIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 4, &M02_M02_Partymember_ChooseIdleAnimation_fc);
        return SC_CONTINUE;
    case 3:
        if (0.89f < ScriptImports.Engine__Random()) {
            __ob_rt_call(pSS, pFrame, 5, &M02_M02_Partyguest_PlayRandomVipIdleSpeech_fc);
            return SC_CONTINUE;
        }
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4:
        next = pFrame->m_pNextVariables;
        frame->clip = (u16)((M02_M02_Partymember_ChooseIdleAnimation_Frame *)next)->chosenClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = vframe->clip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M02_M02_Partyguest_IdleSpeechState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_PlayRandomSpeechLine_Frame Alllevels_Human_PlayRandomSpeechLine;
    M02_M02_Partymember_ChooseTalkAnimation_Frame M02_M02_Partymember_ChooseTalkAnimation;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_IdleSpeechState_run_Children;

f32 M02_M02_Partyguest_IdleSpeechState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 vipSpeechResult;
        volatile s32 guestSpeechResult;
        volatile s32 moveResult;
        volatile u16 gestureClip;
    } PartyGuestState13Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        u16 chosenClip;
    } ChooseClipArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } AnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localePath;
    } SpeechArguments;
    enum { CallFrameSize = sizeof(M02_M02_Partyguest_IdleSpeechState_run_Children),
        FlagIsVip = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;
    PartyGuestState13Frame *frame = (PartyGuestState13Frame *)pFrame;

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
        if (vars->drinkSpot != 0) {
            REF partner = vars->drinkSpot;
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = partner;
            move->callback = NULL;
            move->moveFlags |= 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            frame->moveResult = ((const volatile MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        }
        __ob_rt_call(pSS, pFrame, 4, &M02_M02_Partymember_ChooseTalkAnimation_fc);
        return SC_CONTINUE;
    case 4: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        frame->gestureClip = ((const ChooseClipArguments *)animArgs)->chosenClip;
        animArgs->clip = frame->gestureClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (vars->guestFlags & FlagIsVip) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath = "/M02/Oneliners/RandomVIPIdles";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayRandomSpeechLine_fc);
            return SC_CONTINUE;
        }
        ((SpeechArguments *)pFrame->m_pNextVariables)->localePath = "/M02/Oneliners/RandomGuestIdles";
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayRandomSpeechLine_fc);
        return SC_CONTINUE;
    case 5:
        frame->vipSpeechResult = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
after_speech:
        if (vars->drinkSpot == 0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_WanderToWaypointState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
        frame->guestSpeechResult = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto after_speech;
    case 7:
        goto restart_loop;
    case 8:
    default:
restart_loop:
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

f32 M02_M02_Partyguest_LeanOnRailingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partyguest_LeanOnRailingState_destroy(ScriptState *pSS) {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if (ScriptImports.Zhm3Actor__Actorbeingpushed(pSS->m_rThis) == 0) {
            next = (Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
            next->playbackMode = ANIMCON_StopMatching;
            next->clip = pScriptVariables->leanOnRailingStopAnim;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
    case 3:
        if (ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, pScriptVariables->idleAnimation) != 0 && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 3;
            return SC_YIELD;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
} M02_M02_Partyguest_LeanOnRailingState_run_Children;

f32 M02_M02_Partyguest_LeanOnRailingState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 endFrame;
        f32 blendFrames;
        f32 speed;
        s32 alignFlag;
        REF anchor;
        u16 clip;
    } PoseAnimArguments;
    enum { CallFrameSize = sizeof(M02_M02_Partyguest_LeanOnRailingState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M02_M02_Partyguest_LeanOnRailingState_run_Frame *vframe = (volatile M02_M02_Partyguest_LeanOnRailingState_run_Frame *)pFrame;
    const M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;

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
        if (20.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->poseAnchor)) {
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->poseAnchor;
            move->callback = NULL;
            move->moveFlags |= 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
start_pose:
        {
            volatile PoseAnimArguments *pose = (volatile PoseAnimArguments *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame *)pose;
                vargs->clip = vars->poseClip;
                vargs->anchor = vars->poseAnchor;
                vargs->blendFrames = 5.0f;
            }
            pose->alignFlag = 0;
            {
                volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame *)pose;
                vargs->endFrame = -1.0f;
                vargs->speed = 1.0f;
                vargs->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
        vframe->moveResult =
            ((const volatile MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        goto start_pose;
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animArgs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        animArgs->clip = vars->loopClip;
        animArgs->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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

void M02_M02_Partyguest_ConsumeItemState_on_message_9a1(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 isDance;
        u8 pad1[3];
        REF partner;
        REF danceSpot;
        REF drinkSpot;
    } AssignActivityMessage;
    M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;
    const AssignActivityMessage *payload = (const AssignActivityMessage *)pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (pFrame == NULL) {
        ZDebugBreak();
    }
    vars->drinkSpot = payload->partner;
    if (payload->isDance) {
        vars->bartender = payload->danceSpot;
        ((ScriptStateTransitionFrame *)pFrame)->target = &M02_M02_Partyguest_ConsumeItemState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
    } else {
        vars->bartender = payload->drinkSpot;
        ((ScriptStateTransitionFrame *)pFrame)->target = &M02_M02_Partyguest_GoToBartenderState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M02_M02_Partyguest_ConsumeItemState_on_message_9a3(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_idlesit_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->drinkSpot = payload->spot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partyguest_GreetGuestState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partyguest_ConsumeItemState_on_message_9a4(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_idlesmoke_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->drinkSpot = payload->spot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partyguest_SmokeAtSpotState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partyguest_ConsumeItemState_on_message_9a2(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_idlestand_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->drinkSpot = payload->spot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partyguest_WanderToWaypointState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partyguest_ConsumeItemState_on_message_9a9(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_slapgirl_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->drinkSpot = payload->drinkSpot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partyguest_PatPartnerState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partyguest_ConsumeItemState_on_message_9a6(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_talk_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->drinkSpot = payload->drinkSpot;
    pScriptVariables->pattedPartner = payload->pattedPartner;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partyguest_GuestTalkState;
    __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partyguest_ConsumeItemState_on_message_9a7(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_talkidle_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->drinkSpot = payload->drinkSpot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partyguest_IdleSpeechState;
    __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partyguest_ConsumeItemState_on_message_9a5(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_party_toilet_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->drinkSpot = payload->drinkSpot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partyguest_DrinkAtSpotState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partyguest_ConsumeItemState_on_message_9a0(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_walktoparty_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->drinkSpot = payload->drinkSpot;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Partyguest_PushButtonState;
    pScriptVariables->bartender = payload->bartender;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Partyguest_ConsumeItemState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    u16 message;
    void (*process)(ScriptState *, u16, void *);

    message = msg;
    switch (message) {
    case MSG_evm02_walktoparty:
        M02_M02_Partyguest_ConsumeItemState_on_message_9a0(pSS, message, pData);
        return;
    case MSG_evm02_partydrink:
        M02_M02_Partyguest_ConsumeItemState_on_message_9a1(pSS, message, pData);
        return;
    case MSG_evm02_party_idlestand:
        M02_M02_Partyguest_ConsumeItemState_on_message_9a2(pSS, message, pData);
        return;
    case MSG_evm02_party_idlesit:
        M02_M02_Partyguest_ConsumeItemState_on_message_9a3(pSS, message, pData);
        return;
    case MSG_evm02_party_idlesmoke:
        M02_M02_Partyguest_ConsumeItemState_on_message_9a4(pSS, message, pData);
        return;
    case MSG_evm02_party_toilet:
        M02_M02_Partyguest_ConsumeItemState_on_message_9a5(pSS, message, pData);
        return;
    case MSG_evm02_party_talk:
        M02_M02_Partyguest_ConsumeItemState_on_message_9a6(pSS, message, pData);
        return;
    case MSG_evm02_party_talkidle:
        M02_M02_Partyguest_ConsumeItemState_on_message_9a7(pSS, message, pData);
        return;
    default:
        if (pSS->m_pMessageHandler != NULL) {
loop_19:
            handler = pSS->m_pMessageHandler;
            parent = handler->m_pParentCreator;
            process = handler->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (process == NULL) {
                if (parent != NULL) {
                    goto loop_19;
                }
            } else {
                process(pSS, message, pData);
            }
        }
        return;
    case MSG_evm02_party_slapgirl:
        M02_M02_Partyguest_ConsumeItemState_on_message_9a9(pSS, message, pData);
    }
}

f32 M02_M02_Partyguest_ChoosePartyActivityState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->poseAnchor == 0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_LeanOnRailingState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        goto restart_loop;
    case 3:
    default:
restart_loop:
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

void M02_M02_Partyguest_GuestTalkState_on_evm02_guesttalk(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF sender;
        s32 dialogueIndex;
    } GuestTalkMessage;
    M02_M02_Partyguest_GuestTalkState_Variables *state = pSS->m_pStateVariables;
    M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;
    const GuestTalkMessage *payload = (const GuestTalkMessage *)pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (pFrame == NULL) {
        ZDebugBreak();
    }
    state->dialogueIndex = payload->dialogueIndex;
    vars->drinkSpot = payload->sender;
    if (state->dialogueIndex == 0) {
        ((ScriptStateTransitionFrame *)pFrame)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
    } else {
        ((ScriptStateTransitionFrame *)pFrame)->target = &M02_M02_Partyguest_TalkReplyState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M02_M02_Partyguest_GuestTalkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_guesttalk:
        M02_M02_Partyguest_GuestTalkState_on_evm02_guesttalk(pSS, msg, pData);
        return;
    }
    M02_M02_Partyguest_ConsumeItemState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M02_M02_Partyguest_GuestTalkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->drinkSpot == 0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ConversationIdleState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ApproachTalkPartnerState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        goto restart_loop;
    case 3:
    default:
restart_loop:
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

f32 M02_M02_Partyguest_ApproachTalkPartnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_ApproachTalkPartnerState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_ApproachTalkPartnerState_run_Children;

f32 M02_M02_Partyguest_ApproachTalkPartnerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_ApproachTalkPartnerState_run_Frame *frame;
    volatile M02_M02_Partyguest_ApproachTalkPartnerState_run_Frame *vframe;
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Partyguest_ApproachTalkPartnerState_run_Frame *)pFrame;
    vframe = (volatile M02_M02_Partyguest_ApproachTalkPartnerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partyguest_ApproachTalkPartnerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partyguest_ApproachTalkPartnerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -80.0f);
        {
            volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->drinkSpot;
            args->followCallback = NULL;
            args->flag18_0 = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->callResult = ((M02_MoveToTarget_Frame *)next2)->result;
        ((Alllevels_Human_TurnToFaceObject_TargetWord *)next2)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->drinkSpot;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurn = 1;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | (next->frameFlags & 1);
        ((ScriptStateChangeArguments *)next)->target = &M02_M02_Partyguest_TalkToPartnerState;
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

f32 M02_M02_Partyguest_TalkReplyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_TalkReplyState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M02_M02_Partymember_ChooseTalkAnimation_Frame M02_M02_Partymember_ChooseTalkAnimation;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_TalkReplyState_run_Children;

f32 M02_M02_Partyguest_TalkReplyState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turned;
        u8 pad15;
        volatile u16 gestureClip;
    } PartyGuestState17Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 finished;
        u8 turnFlags;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        u16 clip;
    } AnimArguments;
    enum { CallFrameSize = sizeof(M02_M02_Partyguest_TalkReplyState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;
    const M02_M02_Partyguest_TalkReplyState_Variables *state = pSS->m_pStateVariables;
    PartyGuestState17Frame *frame = (PartyGuestState17Frame *)pFrame;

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
        REF partner = vars->drinkSpot;
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = partner;
        turn->turnFlags |= 1;
        ((TurnArguments *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->turned.b0 = ((const TurnArguments *)pFrame->m_pNextVariables)->finished.b0;
        __ob_rt_call(pSS, pFrame, 4, &M02_M02_Partymember_ChooseTalkAnimation_fc);
        return SC_CONTINUE;
    case 4: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        frame->gestureClip = ((u16)((M02_M02_Partymember_ChooseTalkAnimation_Frame *)animArgs)->chosenClip);
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)animArgs;
            vargs->clip = frame->gestureClip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        switch (state->dialogueIndex) {
        case 11:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/BeenGrotto1/M02_BG1_02CPGMB");
            break;
        case 12:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M02/Dialogue/BeenGrotto2/M02_BG2_02CPGMB");
            break;
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ConversationIdleState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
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

f32 M02_M02_Partyguest_TalkToPartnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 randomTurns;
    M02_M02_Partyguest_TalkToPartnerState_Variables *pStateVariables;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        randomTurns = 2.0f * ScriptImports.Engine__Random();
        pScriptVariables->idleState = &M02_M02_Partyguest_TalkToPartnerState;
        pStateVariables->turnsRemaining = (s32)(randomTurns + 1.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partyguest_TalkToPartnerState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 speechResult10;
        volatile s32 speechResult11;
        volatile s32 speechResult12;
        volatile s32 speechResult13;
        volatile s32 speechResult14;
        volatile s32 speechResult15;
        volatile s32 speechResult16;
        volatile s32 speechResult17;
        volatile s32 speechResult18;
        volatile s32 speechResult19;
        volatile s32 speechResult8;
        volatile s32 speechResult9;
        volatile u16 replyAnimClipA;
        volatile u16 replyAnimClipB;
        volatile u16 gestureClip;
    } PartyGuestState18Frame;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localePath;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        u16 chosenClip;
    } ChooseClipArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } AnimArguments;
    typedef struct {
        LocalVarEntry header;
        uptr waitMode;
    } WaitArguments;
    typedef struct {
        REF sender;
        s32 dialogueIndex;
    } GuestTalkMessage;
    enum { FlagWithSweetheart = 1,
        FlagIsVip = 4 };
    GuestTalkMessage message;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Partyguest_Variables *vars = pSS->m_pScriptVariables;
    M02_M02_Partyguest_TalkToPartnerState_Variables *state = pSS->m_pStateVariables;
    PartyGuestState18Frame *frame = (PartyGuestState18Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (180.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->drinkSpot)) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ApproachTalkPartnerState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        goto check_turns;
    case 3:
    case 4:
    case 24:
check_turns:
        state->turnsRemaining--;
        if (state->turnsRemaining != -1) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            if (vars->guestFlags & FlagWithSweetheart) {
                s32 topic = (s32)(ScriptImports.Engine__Random() * 5.0f + 1.0f);
                state->dialogueIndex = topic;
                if (vars->guestFlags & FlagIsVip) {
                    state->dialogueIndex = topic + 5;
                }
            } else {
                state->dialogueIndex = (s32)(2.0f * ScriptImports.Engine__Random() + 10.0f + 1.0f);
            }
            __ob_rt_call(pSS, pFrame, 7, &M02_M02_Partymember_ChooseTalkAnimation_fc);
            return SC_CONTINUE;
        }
    case 26:
        message.sender = pSS->m_rThis;
        message.dialogueIndex = 0;
        SF.SendCommand(vars->drinkSpot, MSG_evm02_guesttalk, &message, message.sender);
        if (__ob_rt_check_timeout(pSS, 27)) {
            return 0.0f;
        }
    case 27:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
        __ob_rt_call_state(pSS, pFrame, 28, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        frame->gestureClip = ((const ChooseClipArguments *)animArgs)->chosenClip;
        animArgs->clip = frame->gestureClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 6:
        switch (state->dialogueIndex) {
        case 1:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartSwimWithVIP1/M02_SSWVIP1_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartSwimWithVIP2/M02_SSWVIP2_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 3:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartSwimWithVIP3/M02_SSWVIP3_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 4:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartSwimWithVIP4/M02_SSWVIP4_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 5:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartSwimWithVIP5/M02_SSWVIP5_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 6:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartWithVIP1/M02_SWVIP1_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 7:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartWithVIP2/M02_SWVIP2_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 8:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartWithVIP3/M02_SWVIP3_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 9:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartWithVIP4/M02_SWVIP4_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 10:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetheartWithVIP5/M02_SWVIP5_01PGMVIP";
            __ob_rt_call(pSS, pFrame, 17, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 11:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/BeenGrotto1/M02_BG1_01CPGMA";
            __ob_rt_call(pSS, pFrame, 18, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 12:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/BeenGrotto2/M02_BG2_01CPGMA";
            __ob_rt_call(pSS, pFrame, 19, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
notify_partner:
        message.sender = pSS->m_rThis;
        message.dialogueIndex = state->dialogueIndex;
        SF.SendCommand(vars->drinkSpot, MSG_evm02_guesttalk, &message, message.sender);
        if (__ob_rt_check_timeout(pSS, 20)) {
            return 0.0f;
        }
    case 20:
        __ob_rt_call(pSS, pFrame, 22, &M02_M02_Partymember_ChooseListenAnimation_fc);
        return SC_CONTINUE;
    case 8:
        frame->speechResult8 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 9:
        frame->speechResult9 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 10:
        frame->speechResult10 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 11:
        frame->speechResult11 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 12:
        frame->speechResult12 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 13:
        frame->speechResult13 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 14:
        frame->speechResult14 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 15:
        frame->speechResult15 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 16:
        frame->speechResult16 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 17:
        frame->speechResult17 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 18:
        frame->speechResult18 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 19:
        frame->speechResult19 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 22: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        frame->replyAnimClipA = ((const ChooseClipArguments *)animArgs)->chosenClip;
        animArgs->clip = frame->replyAnimClipA;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 21:
        ((WaitArguments *)pFrame->m_pNextVariables)->waitMode = 8;
        __ob_rt_call(pSS, pFrame, 23, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 23:
        __ob_rt_call(pSS, pFrame, 25, &M02_M02_Partymember_ChooseIdleAnimation_fc);
        return SC_CONTINUE;
    case 25: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        frame->replyAnimClipB = ((const ChooseClipArguments *)animArgs)->chosenClip;
        animArgs->clip = frame->replyAnimClipB;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 24, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 28:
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

f32 M02_M02_Partyguest_ConversationIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_ConversationIdleState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_M02_Partymember_ChooseIdleAnimation_Frame M02_M02_Partymember_ChooseIdleAnimation;
} M02_M02_Partyguest_ConversationIdleState_run_Children;

f32 M02_M02_Partyguest_ConversationIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_ConversationIdleState_run_Frame *frame;
    const volatile M02_M02_Partyguest_ConversationIdleState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Partyguest_ConversationIdleState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Partyguest_ConversationIdleState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partyguest_ConversationIdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partyguest_ConversationIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 4, &M02_M02_Partymember_ChooseIdleAnimation_fc);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4:
        next = pFrame->m_pNextVariables;
        frame->clip = (u16)((M02_M02_Partymember_ChooseIdleAnimation_Frame *)next)->chosenClip;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = vframe->clip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M02_M02_Partyguest_PushButtonState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Partyguest_PushButtonState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Partyguest_PushButtonState_run_Children;

f32 M02_M02_Partyguest_PushButtonState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M02_M02_Partyguest_PushButtonState_run_Frame *vframe;
    M02_MoveToTarget_Frame *next;
    M02_MoveToTarget_Frame *next2;
    LocalVarEntry *child;
    s32 waypointTarget;
    M02_M02_Partyguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M02_M02_Partyguest_PushButtonState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Partyguest_PushButtonState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Partyguest_PushButtonState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = pScriptVariables->drinkSpot;
        {
            volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
            args->target = waypointTarget;
            args->followCallback = 0;
            args->flag18_0 = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        vframe->firstCallResult = next->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = pScriptVariables->pushButtonLeftAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        waypointTarget = pScriptVariables->bartender;
        {
            volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
            args->target = waypointTarget;
            args->followCallback = 0;
            args->flag18_0 = 1;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        next2 = (M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next2)->target = &M02_M02_Partyguest_ActionFinishedIdleState;
        vframe->secondCallResult = next2->result;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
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

f32 M02_M02_Partyguest_PlayRandomVipIdleSpeech(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile u16 roll;
        u8 pad16[2];
        volatile s32 speechResult1;
        volatile s32 speechResult2;
        volatile s32 speechResult3;
        volatile s32 speechResult4;
        volatile s32 speechResult5;
    } RandomVipIdleFrame;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localePath;
    } SpeechArguments;
    typedef char check_partyguest_vipidle_layout[(sizeof(void *) != 4 || (sizeof(RandomVipIdleFrame) == 0x2c && sizeof(SpeechArguments) == 0x1c)) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    RandomVipIdleFrame *frame = (RandomVipIdleFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(SpeechArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SpeechArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->roll = (u16)(s32)(ScriptImports.Engine__Random() * 5.0f);
        switch ((s16)frame->roll) {
        case 1:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Oneliners/RandomVIPIdles/M02_RVIPI_01CPGMVIP";
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Oneliners/RandomVIPIdles/M02_RVIPI_02CPGMVIP";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 3:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Oneliners/RandomVIPIdles/M02_RVIPI_03CPGMVIP";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 4:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Oneliners/RandomVIPIdles/M02_RVIPI_04CPGMVIP";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 5:
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Oneliners/RandomVIPIdles/M02_RVIPI_05CPGMVIP";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        frame->speechResult1 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 3:
        frame->speechResult2 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 4:
        frame->speechResult3 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 5:
        frame->speechResult4 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 6:
        frame->speechResult5 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Partyguest_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Partyguest_root_enter_fc);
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

void M02_M02_Partyguest_StaticImports(ScriptState *pSS) {
}

void M02_M02_Partyguest_Initialize(void) {
}

void M02_M02_Partyguest_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Partyguest_UnpackStaticResources(ScriptState *pSS) {
}
