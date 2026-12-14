#include "openblood/decompiled.h"
#include "M11_M11_Agentcia.h"
#include "payloads.h"
#include "module-support.h"
#include "Alllevels/Armed.h"


typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad[3];
    u32 itemincontainer;
    s16 anim;
    s16 anim2;
} M11_M11_Agentcia_ExplodeBombInSuitcase_Frame;
typedef char check_m11_m11_agentcia_explodebombinsuitcase_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_ExplodeBombInSuitcase_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 accepted;
    u8 flags;
    u8 unknown16;
    u8 unknown17;
} M11_M11_Agentcia_IsHitmanSuitAccepted_Frame;
typedef char check_m11_m11_agentcia_ishitmansuitaccepted_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_IsHitmanSuitAccepted_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    union {
        u32 callFlags;
        struct {
            u8 ownerIsSelf : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u32 owner;
} M11_M11_Agentcia_IsHoldingSuitcase_Frame;
typedef char check_m11_m11_agentcia_isholdingsuitcase_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_IsHoldingSuitcase_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M11_M11_Agentcia_IsObjectInsideBox_Frame;
typedef char check_m11_m11_agentcia_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptBool wearsListedSuit;
    s8 suitIndex;
    u8 unknown16;
    u8 unknown17;
} M11_M11_Agentcia_IsWearingListedSuit_Frame;
typedef char check_m11_m11_agentcia_iswearinglistedsuit_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_IsWearingListedSuit_Frame) == 0x18) ? 1 : -1];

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
    s32 pickupKeyFrame;
    f32 backOffset;
    f32 heightOffset;
    SC_POINTER_TYPED_WORD(void *)moveResult;
    f32 x;
    f32 y;
    f32 z;
    f32 x2;
    f32 y2;
    f32 z2;
    f32 x3;
    f32 y3;
    f32 z3;
    f32 x4;
    f32 y4;
    f32 z4;
    REF suitcaseRef;
} M11_M11_Agentcia_PickUpSuitcase_Frame;
typedef char check_m11_m11_agentcia_pickupsuitcase_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_PickUpSuitcase_Frame) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M11_M11_Agentcia_PlayBathroomOneLiner_Frame;
typedef char check_m11_m11_agentcia_playbathroomoneliner_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_PlayBathroomOneLiner_Frame) == 0x18) ? 1 : -1];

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
} M11_M11_Agentcia_PlayIdleOneLiner_Frame;
typedef char check_m11_m11_agentcia_playidleoneliner_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_PlayIdleOneLiner_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 suitcaseFlags;
    u8 unknown15[3];
    s32 putDownFrame;
    f32 forwardOffset;
    f32 heightOffset;
    f32 x;
    f32 y;
    f32 z;
    f32 x2;
    f32 y2;
    f32 z2;
    REF suitcase;
    f32 x3;
    f32 y3;
    f32 z3;
    f32 x4;
    f32 y4;
    f32 z4;
} M11_M11_Agentcia_PutDownSuitcase_Frame;
typedef char check_m11_m11_agentcia_putdownsuitcase_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_PutDownSuitcase_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M11_M11_Agentcia_RandomIntInRange_Frame;
typedef char check_m11_m11_agentcia_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 unknown14;
    u8 unknown15[3];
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
    REF owner;
    s32 moveResult;
} M11_M11_Agentcia_RecoverSuitcase_Frame;
typedef char check_m11_m11_agentcia_recoversuitcase_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_RecoverSuitcase_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 count;
    u8 unknown16[2];
    u32 ref;
} M11_M11_Agentcia_SendCommandToListedScripts_Frame;
typedef char check_m11_m11_agentcia_sendcommandtolistedscripts_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_SendCommandToListedScripts_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
    s32 secondCallResult;
} M11_M11_Agentcia_SpeakToFemaleGuest_Frame;
typedef char check_m11_m11_agentcia_speaktofemaleguest_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_SpeakToFemaleGuest_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 itemincontainer2;
    u8 unknown15[3];
    u32 itemincontainer;
} M11_M11_Agentcia_SuitcaseContainsBomb_Frame;
typedef char check_m11_m11_agentcia_suitcasecontainsbomb_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_SuitcaseContainsBomb_Frame) == 0x1c) ? 1 : -1];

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
    f32 tempX;
    REF anchorRef;
    u8 unknown20[12];
    f32 x;
    u8 unknown30[4];
    f32 z;
    u8 unknown38[24];
} M11_M11_Agentcia_root_enter_Frame;
typedef char check_m11_m11_agentcia_root_enter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_root_enter_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    s32 moveResult;
} M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_Frame;
typedef char check_m11_m11_agentcia_putdownsuitcaseandwaitstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_Frame;
typedef char check_m11_m11_agentcia_retrievebriefcaseaftersearchstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    s32 moveResult;
} M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_Frame;
typedef char check_m11_m11_agentcia_putdownsuitcaseandsearchstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_Frame;
typedef char check_m11_m11_agentcia_walkandlookleftrightbeforesuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Agentcia_WalkToElevatorState_run_Frame;
typedef char check_m11_m11_agentcia_walktoelevatorstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_WalkToElevatorState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Agentcia_SignalArrangerAtElevatorState_run_Frame;
typedef char check_m11_m11_agentcia_signalarrangeratelevatorstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_SignalArrangerAtElevatorState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Agentcia_PickUpSuitcaseState_run_Frame;
typedef char check_m11_m11_agentcia_pickupsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_PickUpSuitcaseState_run_Frame) == 0x18) ? 1 : -1];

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
    SC_POINTER_TYPED_WORD(void *)sitResult;
    REF anchorRef;
    u8 unknown20[12];
    s32 unknown2C;
    s32 unknown30;
    s32 unknown34;
} M11_M11_Agentcia_SitDownState_run_Frame;
typedef char check_m11_m11_agentcia_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_SitDownState_run_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 count;
    u8 unknown16[2];
    s32 callResult;
} M11_M11_Agentcia_SeatedWaitForArrangerState_run_Frame;
typedef char check_m11_m11_agentcia_seatedwaitforarrangerstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_SeatedWaitForArrangerState_run_Frame) == 0x1c) ? 1 : -1];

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
} M11_M11_Agentcia_FirstArrangerDialogueState_run_Frame;
typedef char check_m11_m11_agentcia_firstarrangerdialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_FirstArrangerDialogueState_run_Frame) == 0x18) ? 1 : -1];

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
} M11_M11_Agentcia_SecondArrangerDialogueState_run_Frame;
typedef char check_m11_m11_agentcia_secondarrangerdialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_SecondArrangerDialogueState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Agentcia_SignalArrangerAndWaitState_run_Frame;
typedef char check_m11_m11_agentcia_signalarrangerandwaitstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_SignalArrangerAndWaitState_run_Frame) == 0x18) ? 1 : -1];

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
    u16 putDownKeyFrame;
    u8 unknown1A[2];
    SC_POINTER_TYPED_WORD(void *)moveResult;
} M11_M11_Agentcia_ExchangeWeaponState_run_Frame;
typedef char check_m11_m11_agentcia_exchangeweaponstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_ExchangeWeaponState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M11_M11_Agentcia_ProjectorAlertState_run_Frame;
typedef char check_m11_m11_agentcia_projectoralertstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_ProjectorAlertState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Agentcia_WalkToProjectorSpotState_run_Frame;
typedef char check_m11_m11_agentcia_walktoprojectorspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_WalkToProjectorSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Agentcia_WalkAndLookLeftRightState_run_Frame;
typedef char check_m11_m11_agentcia_walkandlookleftrightstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_WalkAndLookLeftRightState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 reachedContact : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M11_M11_Agentcia_TalkToFemaleGuestState_run_Frame;
typedef char check_m11_m11_agentcia_talktofemalegueststate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_TalkToFemaleGuestState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResultA;
    s32 moveResultB;
} M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_Frame;
typedef char check_m11_m11_agentcia_waittotalktofemalegueststate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Agentcia_RetrieveBriefcaseState_run_Frame;
typedef char check_m11_m11_agentcia_retrievebriefcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_RetrieveBriefcaseState_run_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Armed_root_enter_fc;
extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armed;
extern const STATECONTROLLER Alllevels_Armed_root;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
extern const STATECONTROLLER Alllevels_Armed_InterestResponseState;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_DrawWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDownWithAnimations_fc;
extern const STATECONTROLLER Alllevels_Human_SitState;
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
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Basefunc_savedEventCameraSubject;
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_Grumble;
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
extern anim Alllevels_Human_savedAnim_AI_Point_Direction;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M11_M11_Agentcia_IsHitmanSuitAccepted_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SendCommandToListedScripts_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_RecoverSuitcase_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_ExplodeBombInSuitcase_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_RetrieveBriefcase_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PickUpSuitcaseState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_PickUpSuitcaseState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SpeakToFemaleGuest_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightState;
const STATECONTROLLER M11_M11_Agentcia_state3;
const FUNCTIONCONTROLLER M11_M11_Agentcia_TalkToFemaleGuestState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_TalkToFemaleGuestState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_TalkToFemaleGuestState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_TalkToFemaleGuestState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WaitToTalkToFemaleGuestState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_WaitToTalkToFemaleGuestState;
const STATECONTROLLER M11_M11_Agentcia_state2;
const STATECONTROLLER M11_M11_Agentcia_state7;
const FUNCTIONCONTROLLER M11_M11_Agentcia_RetrieveBriefcaseState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_RetrieveBriefcaseState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_BathroomAnimationState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_BathroomAnimationState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndWaitState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndWaitState;
const STATECONTROLLER M11_M11_Agentcia_state8;
const FUNCTIONCONTROLLER M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndSearchState;
const STATECONTROLLER M11_M11_Agentcia_state12;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SearchAnimationState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_SearchAnimationState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToElevatorState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToElevatorState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToElevatorState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_WalkToElevatorState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_IsWearingListedSuit_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_IsHoldingSuitcase_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SuitcaseContainsBomb_fc;
const STATECONTROLLER M11_M11_Agentcia_state18;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SignalArrangerAtElevatorState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SignalArrangerAtElevatorState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_SignalArrangerAtElevatorState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_DropBriefcaseAndArmState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_DropBriefcaseAndArmState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_HolsterWeaponBeforeHiding_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PlayIdleOneLiner_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PlayBathroomOneLiner_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_EnterIdle_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_HolsterWeaponBeforeMovingToHide_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_OnStandUp_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PickUpSuitcase_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PlayTalkingAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PutDownSuitcase_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_root_run_fc;
const STATECONTROLLER M11_M11_Agentcia_root;
const FUNCTIONCONTROLLER M11_M11_Agentcia_ChangeState_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WaitForProjectorState_enter_fc;
const STATECONTROLLER M11_M11_Agentcia_WaitForProjectorState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_IgnoreReservationsState_enter_fc;
const STATECONTROLLER M11_M11_Agentcia_IgnoreReservationsState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SitDownState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SitDownState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_SitDownState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SeatedWaitForArrangerState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SeatedWaitForArrangerState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_SeatedWaitForArrangerState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_FirstArrangerDialogueState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_FirstArrangerDialogueState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_FirstArrangerDialogueState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SecondArrangerDialogueState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SecondArrangerDialogueState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_SecondArrangerDialogueState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SignalArrangerAndWaitState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_SignalArrangerAndWaitState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_SignalArrangerAndWaitState;
const STATECONTROLLER M11_M11_Agentcia_state26;
const FUNCTIONCONTROLLER M11_M11_Agentcia_StartRelaxedStandState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_StartRelaxedStandState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_StartRelaxedStandState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_ExchangeWeaponState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_ExchangeWeaponState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_ExchangeWeaponState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_ExchangeWeaponState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_ProjectorAlertState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_ProjectorAlertState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_ProjectorAlertState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_ProjectorAlertState;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToProjectorSpotState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToProjectorSpotState_run_fc;
const STATECONTROLLER M11_M11_Agentcia_WalkToProjectorSpotState;
f32 M11_M11_Agentcia_IsHitmanSuitAccepted(ScriptState *pSS);
f32 M11_M11_Agentcia_SendCommandToListedScripts(ScriptState *pSS);
f32 M11_M11_Agentcia_RecoverSuitcase(ScriptState *pSS);
f32 M11_M11_Agentcia_ExplodeBombInSuitcase(ScriptState *pSS);
f32 M11_M11_Agentcia_SendHitmanPerceptionToListedScripts(ScriptState *pSS);
f32 M11_M11_Agentcia_root_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_RetrieveBriefcase(ScriptState *pSS);
f32 M11_M11_Agentcia_PickUpSuitcaseState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_SpeakToFemaleGuest(ScriptState *pSS);
f32 M11_M11_Agentcia_WalkAndLookLeftRightState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_WalkAndLookLeftRightState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_TalkToFemaleGuestState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_TalkToFemaleGuestState_destroy(ScriptState *pSS);
f32 M11_M11_Agentcia_TalkToFemaleGuestState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_WaitToTalkToFemaleGuestState_enter(ScriptState *pSS);
void M11_M11_Agentcia_WaitToTalkToFemaleGuestState_on_evm11_agenttalktofemaleheaven(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_WaitToTalkToFemaleGuestState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_RetrieveBriefcaseState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_BathroomAnimationState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_PutDownSuitcaseAndWaitState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_SearchAnimationState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_WalkToElevatorState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_WalkToElevatorState_destroy(ScriptState *pSS);
void M11_M11_Agentcia_WalkToElevatorState_on_evm11_enteringelevatorheaven(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_WalkToElevatorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Agentcia_WalkToElevatorState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_IsWearingListedSuit(ScriptState *pSS);
void M11_M11_Agentcia_Imports(ScriptState *pSS);
f32 M11_M11_Agentcia_RandomIntInRange(ScriptState *pSS);
f32 M11_M11_Agentcia_IsHoldingSuitcase(ScriptState *pSS);
f32 M11_M11_Agentcia_IsObjectInsideBox(ScriptState *pSS);
f32 M11_M11_Agentcia_SuitcaseContainsBomb(ScriptState *pSS);
void M11_M11_Agentcia_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_evm11cuddleloop(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_evm11cuddlestart(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_evm11_arrangerdonecuddle(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_evm11_arrangernotreadyshow(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_evm11_arrangerreadyshow(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_evm11_hitmaninprojectorroomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_evm11_hitmaninprojectorroomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_evm11_projectorturnedoff(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Agentcia_SignalArrangerAtElevatorState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_SignalArrangerAtElevatorState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_DropBriefcaseAndArmState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_HolsterWeaponBeforeHiding(ScriptState *pSS);
f32 M11_M11_Agentcia_PlayIdleOneLiner(ScriptState *pSS);
f32 M11_M11_Agentcia_PlayBathroomOneLiner(ScriptState *pSS);
f32 M11_M11_Agentcia_EnterIdle(ScriptState *pSS);
f32 M11_M11_Agentcia_HolsterWeaponBeforeMovingToHide(ScriptState *pSS);
f32 M11_M11_Agentcia_OnStandUp(ScriptState *pSS);
void M11_M11_Agentcia_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Agentcia_PickUpSuitcase(ScriptState *pSS);
f32 M11_M11_Agentcia_PlayTalkingAnimation(ScriptState *pSS);
f32 M11_M11_Agentcia_PutDownSuitcase(ScriptState *pSS);
f32 M11_M11_Agentcia_root_run(ScriptState *pSS);
void M11_M11_Agentcia_StaticImports(ScriptState *pSS);
void M11_M11_Agentcia_Initialize(void);
f32 M11_M11_Agentcia_ChangeState(ScriptState *pSS);
f32 M11_M11_Agentcia_PlaySeatedAnimation(ScriptState *pSS);
void M11_M11_Agentcia_UnpackResources(ScriptState *pSS);
void M11_M11_Agentcia_UnpackStaticResources(ScriptState *pSS);
f32 M11_M11_Agentcia_WaitForProjectorState_enter(ScriptState *pSS);
void M11_M11_Agentcia_WaitForProjectorState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_WaitForProjectorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Agentcia_IgnoreReservationsState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_SitDownState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_SitDownState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_SeatedWaitForArrangerState_enter(ScriptState *pSS);
void M11_M11_Agentcia_SeatedWaitForArrangerState_on_evm11_arrangercommingbackforcuddle(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_SeatedWaitForArrangerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Agentcia_SeatedWaitForArrangerState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_FirstArrangerDialogueState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_FirstArrangerDialogueState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_SecondArrangerDialogueState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_SecondArrangerDialogueState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_SignalArrangerAndWaitState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_SignalArrangerAndWaitState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_StartRelaxedStandState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_StartRelaxedStandState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_ExchangeWeaponState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_ExchangeWeaponState_destroy(ScriptState *pSS);
f32 M11_M11_Agentcia_ExchangeWeaponState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_ProjectorAlertState_enter(ScriptState *pSS);
f32 M11_M11_Agentcia_ProjectorAlertState_destroy(ScriptState *pSS);
void M11_M11_Agentcia_ProjectorAlertState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_ProjectorAlertState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_ProjectorAlertState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Agentcia_ProjectorAlertState_run(ScriptState *pSS);
f32 M11_M11_Agentcia_WalkToProjectorSpotState_enter(ScriptState *pSS);
void M11_M11_Agentcia_WalkToProjectorSpotState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Agentcia_WalkToProjectorSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Agentcia_WalkToProjectorSpotState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Agentcia_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M11_M11_Agentcia_EnterIdle_fc,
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
    &M11_M11_Agentcia_PlayTalkingAnimation_fc,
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
    &M11_M11_Agentcia_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M11_M11_Agentcia_OnStandUp_fc,
    &Alllevels_Human_SaveInterruptedState_fc,
    &Alllevels_Human_PressButton_fc,
    &Alllevels_Human_AskForHelp_fc,
    &Alllevels_Human_OnFleeStarted_fc,
    &Alllevels_Human_OnFleeEnded_fc,
    &M11_M11_Agentcia_HolsterWeaponBeforeHiding_fc,
    &M11_M11_Agentcia_HolsterWeaponBeforeMovingToHide_fc,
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
    &M11_M11_Agentcia_IsObjectInsideBox_fc,
    &M11_M11_Agentcia_IsHoldingSuitcase_fc,
    &M11_M11_Agentcia_PickUpSuitcase_fc,
    &M11_M11_Agentcia_SuitcaseContainsBomb_fc,
    &M11_M11_Agentcia_PlayBathroomOneLiner_fc,
    &M11_M11_Agentcia_RetrieveBriefcase_fc,
    &M11_M11_Agentcia_IsHitmanSuitAccepted_fc,
    &M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_WalkToPosition = 23
};
static const STATECONTROLLER *const M11_M11_Agentcia_virtual_states[] = {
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
    &M11_M11_Agentcia_WalkToProjectorSpotState,
    &M11_M11_Agentcia_WaitForProjectorState,
    &M11_M11_Agentcia_PickUpSuitcaseState,
};
const FUNCTIONCONTROLLER M11_M11_Agentcia_IsHitmanSuitAccepted_fc = { M11_M11_Agentcia_IsHitmanSuitAccepted, sizeof(M11_M11_Agentcia_IsHitmanSuitAccepted_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_IsHitmanSuitAccepted_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SendCommandToListedScripts_fc = { M11_M11_Agentcia_SendCommandToListedScripts, sizeof(M11_M11_Agentcia_SendCommandToListedScripts_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_SendCommandToListedScripts_Frame, nr), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_RecoverSuitcase_fc = { M11_M11_Agentcia_RecoverSuitcase, sizeof(M11_M11_Agentcia_RecoverSuitcase_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_RecoverSuitcase_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_ExplodeBombInSuitcase_fc = { M11_M11_Agentcia_ExplodeBombInSuitcase, sizeof(M11_M11_Agentcia_ExplodeBombInSuitcase_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_ExplodeBombInSuitcase_Frame, frameFlags), 0 };
typedef struct {
    LocalVarEntry header;
    sptr newState;
} M11_M11_Agentcia_ChangeState_Frame;
typedef char check_m11_m11_agentcia_changestate_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_ChangeState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 notifyScripts;
    u8 unknown15[3];
} M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Frame;
typedef char check_m11_m11_agentcia_sendhitmanperceptiontolistedscripts_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_fc = { M11_M11_Agentcia_SendHitmanPerceptionToListedScripts, sizeof(M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_root_enter_fc = { M11_M11_Agentcia_root_enter, sizeof(M11_M11_Agentcia_root_enter_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_root_enter_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_RetrieveBriefcase_fc = { M11_M11_Agentcia_RetrieveBriefcase, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PickUpSuitcaseState_run_fc = { M11_M11_Agentcia_PickUpSuitcaseState_run, sizeof(M11_M11_Agentcia_PickUpSuitcaseState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_PickUpSuitcaseState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SpeakToFemaleGuest_fc = { M11_M11_Agentcia_SpeakToFemaleGuest, sizeof(M11_M11_Agentcia_SpeakToFemaleGuest_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_SpeakToFemaleGuest_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightState_enter_fc = { M11_M11_Agentcia_WalkAndLookLeftRightState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightState_run_fc = { M11_M11_Agentcia_WalkAndLookLeftRightState_run, sizeof(M11_M11_Agentcia_WalkAndLookLeftRightState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_WalkAndLookLeftRightState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_TalkToFemaleGuestState_enter_fc = { M11_M11_Agentcia_TalkToFemaleGuestState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_TalkToFemaleGuestState_destroy_fc = { M11_M11_Agentcia_TalkToFemaleGuestState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_TalkToFemaleGuestState_run_fc = { M11_M11_Agentcia_TalkToFemaleGuestState_run, sizeof(M11_M11_Agentcia_TalkToFemaleGuestState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_TalkToFemaleGuestState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WaitToTalkToFemaleGuestState_enter_fc = { M11_M11_Agentcia_WaitToTalkToFemaleGuestState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_fc = { M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run, sizeof(M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_Frame, moveResultA), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_RetrieveBriefcaseState_run_fc = { M11_M11_Agentcia_RetrieveBriefcaseState_run, sizeof(M11_M11_Agentcia_RetrieveBriefcaseState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_RetrieveBriefcaseState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_BathroomAnimationState_run_fc = { M11_M11_Agentcia_BathroomAnimationState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndWaitState_enter_fc = { M11_M11_Agentcia_PutDownSuitcaseAndWaitState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_fc = { M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run, sizeof(M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_fc = { M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run, sizeof(M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_fc = { M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run, sizeof(M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SearchAnimationState_run_fc = { M11_M11_Agentcia_SearchAnimationState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_enter_fc = { M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_fc = { M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run, sizeof(M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToElevatorState_enter_fc = { M11_M11_Agentcia_WalkToElevatorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToElevatorState_destroy_fc = { M11_M11_Agentcia_WalkToElevatorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToElevatorState_run_fc = { M11_M11_Agentcia_WalkToElevatorState_run, sizeof(M11_M11_Agentcia_WalkToElevatorState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_WalkToElevatorState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_IsWearingListedSuit_fc = { M11_M11_Agentcia_IsWearingListedSuit, sizeof(M11_M11_Agentcia_IsWearingListedSuit_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_IsWearingListedSuit_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_RandomIntInRange_fc = { M11_M11_Agentcia_RandomIntInRange, sizeof(M11_M11_Agentcia_RandomIntInRange_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_IsHoldingSuitcase_fc = { M11_M11_Agentcia_IsHoldingSuitcase, sizeof(M11_M11_Agentcia_IsHoldingSuitcase_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_IsHoldingSuitcase_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_IsObjectInsideBox_fc = { M11_M11_Agentcia_IsObjectInsideBox, sizeof(M11_M11_Agentcia_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SuitcaseContainsBomb_fc = { M11_M11_Agentcia_SuitcaseContainsBomb, sizeof(M11_M11_Agentcia_SuitcaseContainsBomb_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_SuitcaseContainsBomb_Frame, itemincontainer), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SignalArrangerAtElevatorState_enter_fc = { M11_M11_Agentcia_SignalArrangerAtElevatorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SignalArrangerAtElevatorState_run_fc = { M11_M11_Agentcia_SignalArrangerAtElevatorState_run, sizeof(M11_M11_Agentcia_SignalArrangerAtElevatorState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_SignalArrangerAtElevatorState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_DropBriefcaseAndArmState_run_fc = { M11_M11_Agentcia_DropBriefcaseAndArmState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_HolsterWeaponBeforeHiding_fc = { M11_M11_Agentcia_HolsterWeaponBeforeHiding, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PlayIdleOneLiner_fc = { M11_M11_Agentcia_PlayIdleOneLiner, sizeof(M11_M11_Agentcia_PlayIdleOneLiner_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PlayBathroomOneLiner_fc = { M11_M11_Agentcia_PlayBathroomOneLiner, sizeof(M11_M11_Agentcia_PlayBathroomOneLiner_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_PlayBathroomOneLiner_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_EnterIdle_fc = { M11_M11_Agentcia_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_HolsterWeaponBeforeMovingToHide_fc = { M11_M11_Agentcia_HolsterWeaponBeforeMovingToHide, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_OnStandUp_fc = { M11_M11_Agentcia_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PickUpSuitcase_fc = { M11_M11_Agentcia_PickUpSuitcase, sizeof(M11_M11_Agentcia_PickUpSuitcase_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_PickUpSuitcase_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PlayTalkingAnimation_fc = { M11_M11_Agentcia_PlayTalkingAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PutDownSuitcase_fc = { M11_M11_Agentcia_PutDownSuitcase, sizeof(M11_M11_Agentcia_PutDownSuitcase_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_PutDownSuitcase_Frame, suitcaseFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_root_run_fc = { M11_M11_Agentcia_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M11_M11_Agentcia_ChangeState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M11_M11_Agentcia_ChangeState_Frame, newState), SC_MEMBER_END(M11_M11_Agentcia_ChangeState_Frame, newState), FIXUP_END };
const FUNCTIONCONTROLLER M11_M11_Agentcia_ChangeState_fc = { M11_M11_Agentcia_ChangeState, sizeof(M11_M11_Agentcia_ChangeState_Frame), 0, M11_M11_Agentcia_ChangeState_fc_strings };
const FUNCTIONCONTROLLER M11_M11_Agentcia_PlaySeatedAnimation_fc = { M11_M11_Agentcia_PlaySeatedAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WaitForProjectorState_enter_fc = { M11_M11_Agentcia_WaitForProjectorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_IgnoreReservationsState_enter_fc = { M11_M11_Agentcia_IgnoreReservationsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SitDownState_enter_fc = { M11_M11_Agentcia_SitDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SitDownState_run_fc = { M11_M11_Agentcia_SitDownState_run, sizeof(M11_M11_Agentcia_SitDownState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_SitDownState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SeatedWaitForArrangerState_enter_fc = { M11_M11_Agentcia_SeatedWaitForArrangerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SeatedWaitForArrangerState_run_fc = { M11_M11_Agentcia_SeatedWaitForArrangerState_run, sizeof(M11_M11_Agentcia_SeatedWaitForArrangerState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_SeatedWaitForArrangerState_run_Frame, nr), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_FirstArrangerDialogueState_enter_fc = { M11_M11_Agentcia_FirstArrangerDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_FirstArrangerDialogueState_run_fc = { M11_M11_Agentcia_FirstArrangerDialogueState_run, sizeof(M11_M11_Agentcia_FirstArrangerDialogueState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_FirstArrangerDialogueState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SecondArrangerDialogueState_enter_fc = { M11_M11_Agentcia_SecondArrangerDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SecondArrangerDialogueState_run_fc = { M11_M11_Agentcia_SecondArrangerDialogueState_run, sizeof(M11_M11_Agentcia_SecondArrangerDialogueState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_SecondArrangerDialogueState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SignalArrangerAndWaitState_enter_fc = { M11_M11_Agentcia_SignalArrangerAndWaitState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_SignalArrangerAndWaitState_run_fc = { M11_M11_Agentcia_SignalArrangerAndWaitState_run, sizeof(M11_M11_Agentcia_SignalArrangerAndWaitState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_SignalArrangerAndWaitState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_StartRelaxedStandState_enter_fc = { M11_M11_Agentcia_StartRelaxedStandState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_StartRelaxedStandState_run_fc = { M11_M11_Agentcia_StartRelaxedStandState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_ExchangeWeaponState_enter_fc = { M11_M11_Agentcia_ExchangeWeaponState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_ExchangeWeaponState_destroy_fc = { M11_M11_Agentcia_ExchangeWeaponState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_ExchangeWeaponState_run_fc = { M11_M11_Agentcia_ExchangeWeaponState_run, sizeof(M11_M11_Agentcia_ExchangeWeaponState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_ExchangeWeaponState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_ProjectorAlertState_enter_fc = { M11_M11_Agentcia_ProjectorAlertState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_ProjectorAlertState_destroy_fc = { M11_M11_Agentcia_ProjectorAlertState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_ProjectorAlertState_run_fc = { M11_M11_Agentcia_ProjectorAlertState_run, sizeof(M11_M11_Agentcia_ProjectorAlertState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_ProjectorAlertState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToProjectorSpotState_enter_fc = { M11_M11_Agentcia_WalkToProjectorSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Agentcia_WalkToProjectorSpotState_run_fc = { M11_M11_Agentcia_WalkToProjectorSpotState_run, sizeof(M11_M11_Agentcia_WalkToProjectorSpotState_run_Frame), SC_LOCALS_SIZE(M11_M11_Agentcia_WalkToProjectorSpotState_run_Frame, callResult), 0 };
const STATECONTROLLER M11_M11_Agentcia_root = { &M11_M11_Agentcia_root_run_fc, &M11_M11_Agentcia_root_enter_fc, 0, 0, M11_M11_Agentcia_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER M11_M11_Agentcia_PickUpSuitcaseState = { &M11_M11_Agentcia_PickUpSuitcaseState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 2, 6, &M11_M11_Agentcia_root, 0 };
const STATECONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightState = { &M11_M11_Agentcia_WalkAndLookLeftRightState_run_fc, &M11_M11_Agentcia_WalkAndLookLeftRightState_enter_fc, 0, 0, M11_M11_Agentcia_functions, 4, 6, &M11_M11_Agentcia_state3, 0 };
const STATECONTROLLER M11_M11_Agentcia_state3 = { &SuspendState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 3, 6, &M11_M11_Agentcia_state2, 0 };
const STATECONTROLLER M11_M11_Agentcia_TalkToFemaleGuestState = { &M11_M11_Agentcia_TalkToFemaleGuestState_run_fc, &M11_M11_Agentcia_TalkToFemaleGuestState_enter_fc, &M11_M11_Agentcia_TalkToFemaleGuestState_destroy_fc, 0, M11_M11_Agentcia_functions, 4, 6, &M11_M11_Agentcia_state3, 0 };
const STATECONTROLLER M11_M11_Agentcia_WaitToTalkToFemaleGuestState = { &M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_fc, &M11_M11_Agentcia_WaitToTalkToFemaleGuestState_enter_fc, 0, M11_M11_Agentcia_WaitToTalkToFemaleGuestState_messages, M11_M11_Agentcia_functions, 4, 6, &M11_M11_Agentcia_state3, 0 };
const STATECONTROLLER M11_M11_Agentcia_state2 = { &SuspendState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 2, 6, &M11_M11_Agentcia_root, 0 };
const STATECONTROLLER M11_M11_Agentcia_state7 = { &SuspendState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 3, 6, &M11_M11_Agentcia_state2, 0 };
const STATECONTROLLER M11_M11_Agentcia_RetrieveBriefcaseState = { &M11_M11_Agentcia_RetrieveBriefcaseState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_state8, 0 };
const STATECONTROLLER M11_M11_Agentcia_BathroomAnimationState = { &M11_M11_Agentcia_BathroomAnimationState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_state8, 0 };
const STATECONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndWaitState = { &M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_fc, &M11_M11_Agentcia_PutDownSuitcaseAndWaitState_enter_fc, 0, 0, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_state8, 0 };
const STATECONTROLLER M11_M11_Agentcia_state8 = { &SuspendState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 4, 6, &M11_M11_Agentcia_state7, 0 };
const STATECONTROLLER M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState = { &M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_state12, 0 };
const STATECONTROLLER M11_M11_Agentcia_PutDownSuitcaseAndSearchState = { &M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_state12, 0 };
const STATECONTROLLER M11_M11_Agentcia_state12 = { &SuspendState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 4, 6, &M11_M11_Agentcia_state7, 0 };
const STATECONTROLLER M11_M11_Agentcia_SearchAnimationState = { &M11_M11_Agentcia_SearchAnimationState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_state12, 0 };
const STATECONTROLLER M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState = { &M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_fc, &M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_enter_fc, 0, 0, M11_M11_Agentcia_functions, 3, 6, &M11_M11_Agentcia_state2, 0 };
const STATECONTROLLER M11_M11_Agentcia_WalkToElevatorState = { &M11_M11_Agentcia_WalkToElevatorState_run_fc, &M11_M11_Agentcia_WalkToElevatorState_enter_fc, &M11_M11_Agentcia_WalkToElevatorState_destroy_fc, M11_M11_Agentcia_WalkToElevatorState_messages, M11_M11_Agentcia_functions, 3, 6, &M11_M11_Agentcia_state2, 0 };
const STATECONTROLLER M11_M11_Agentcia_state18 = { &SuspendState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 2, 6, &M11_M11_Agentcia_root, 0 };
const STATECONTROLLER M11_M11_Agentcia_SignalArrangerAtElevatorState = { &M11_M11_Agentcia_SignalArrangerAtElevatorState_run_fc, &M11_M11_Agentcia_SignalArrangerAtElevatorState_enter_fc, 0, 0, M11_M11_Agentcia_functions, 3, 6, &M11_M11_Agentcia_state18, 0 };
const STATECONTROLLER M11_M11_Agentcia_DropBriefcaseAndArmState = { &M11_M11_Agentcia_DropBriefcaseAndArmState_run_fc, 0, 0, 0, M11_M11_Agentcia_functions, 2, 6, &M11_M11_Agentcia_root, 0 };
const STATECONTROLLER M11_M11_Agentcia_WaitForProjectorState = { &SuspendState_run_fc, &M11_M11_Agentcia_WaitForProjectorState_enter_fc, 0, M11_M11_Agentcia_WaitForProjectorState_messages, M11_M11_Agentcia_functions, 2, 6, &M11_M11_Agentcia_root, 0 };
const STATECONTROLLER M11_M11_Agentcia_IgnoreReservationsState = { &SuspendState_run_fc, &M11_M11_Agentcia_IgnoreReservationsState_enter_fc, 0, M11_M11_Agentcia_WaitForProjectorState_messages, M11_M11_Agentcia_functions, 4, 6, &M11_M11_Agentcia_StartRelaxedStandState, 0 };
const STATECONTROLLER M11_M11_Agentcia_SitDownState = { &M11_M11_Agentcia_SitDownState_run_fc, &M11_M11_Agentcia_SitDownState_enter_fc, 0, M11_M11_Agentcia_WaitForProjectorState_messages, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_IgnoreReservationsState, 0 };
const STATECONTROLLER M11_M11_Agentcia_SeatedWaitForArrangerState = { &M11_M11_Agentcia_SeatedWaitForArrangerState_run_fc, &M11_M11_Agentcia_SeatedWaitForArrangerState_enter_fc, 0, M11_M11_Agentcia_SeatedWaitForArrangerState_messages, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_IgnoreReservationsState, 0 };
const STATECONTROLLER M11_M11_Agentcia_FirstArrangerDialogueState = { &M11_M11_Agentcia_FirstArrangerDialogueState_run_fc, &M11_M11_Agentcia_FirstArrangerDialogueState_enter_fc, 0, M11_M11_Agentcia_WaitForProjectorState_messages, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_state26, 0 };
const STATECONTROLLER M11_M11_Agentcia_SecondArrangerDialogueState = { &M11_M11_Agentcia_SecondArrangerDialogueState_run_fc, &M11_M11_Agentcia_SecondArrangerDialogueState_enter_fc, 0, M11_M11_Agentcia_WaitForProjectorState_messages, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_state26, 0 };
const STATECONTROLLER M11_M11_Agentcia_SignalArrangerAndWaitState = { &M11_M11_Agentcia_SignalArrangerAndWaitState_run_fc, &M11_M11_Agentcia_SignalArrangerAndWaitState_enter_fc, 0, M11_M11_Agentcia_WaitForProjectorState_messages, M11_M11_Agentcia_functions, 5, 6, &M11_M11_Agentcia_state26, 0 };
const STATECONTROLLER M11_M11_Agentcia_state26 = { &SuspendState_run_fc, 0, 0, M11_M11_Agentcia_WaitForProjectorState_messages, M11_M11_Agentcia_functions, 4, 6, &M11_M11_Agentcia_StartRelaxedStandState, 0 };
const STATECONTROLLER M11_M11_Agentcia_StartRelaxedStandState = { &M11_M11_Agentcia_StartRelaxedStandState_run_fc, &M11_M11_Agentcia_StartRelaxedStandState_enter_fc, 0, M11_M11_Agentcia_WaitForProjectorState_messages, M11_M11_Agentcia_functions, 3, 6, &M11_M11_Agentcia_WaitForProjectorState, 0 };
const STATECONTROLLER M11_M11_Agentcia_ExchangeWeaponState = { &M11_M11_Agentcia_ExchangeWeaponState_run_fc, &M11_M11_Agentcia_ExchangeWeaponState_enter_fc, &M11_M11_Agentcia_ExchangeWeaponState_destroy_fc, M11_M11_Agentcia_WaitForProjectorState_messages, M11_M11_Agentcia_functions, 4, 6, &M11_M11_Agentcia_StartRelaxedStandState, 0 };
const STATECONTROLLER M11_M11_Agentcia_ProjectorAlertState = { &M11_M11_Agentcia_ProjectorAlertState_run_fc, &M11_M11_Agentcia_ProjectorAlertState_enter_fc, &M11_M11_Agentcia_ProjectorAlertState_destroy_fc, M11_M11_Agentcia_ProjectorAlertState_messages, M11_M11_Agentcia_functions, 2, 6, &M11_M11_Agentcia_root, 0 };
const STATECONTROLLER M11_M11_Agentcia_WalkToProjectorSpotState = { &M11_M11_Agentcia_WalkToProjectorSpotState_run_fc, &M11_M11_Agentcia_WalkToProjectorSpotState_enter_fc, 0, M11_M11_Agentcia_WalkToProjectorSpotState_messages, M11_M11_Agentcia_functions, 2, 6, &M11_M11_Agentcia_root, 0 };
static const SCRIPTIMPORT M11_M11_Agentcia_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Agentcia_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    f32 talkDeadline;
    u8 unknown4[56];
} M11_M11_Agentcia_TalkToFemaleGuestState_Variables;
typedef char check_m11_m11_agentcia_talktofemalegueststate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_TalkToFemaleGuestState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Agentcia_TalkToFemaleGuestState_Variables talkToFemaleGuestState;
    Alllevels_Armed_StateVariables inherited;
} M11_M11_Agentcia_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Agentcia = {
    "M11_M11_Agentcia",
    sizeof(M11_M11_Agentcia_Variables),
    sizeof(M11_M11_Agentcia_StateVariables),
    &M11_M11_Agentcia_root,
    &__ob_script_Alllevels_Armed,
    M11_M11_Agentcia_virtual_states,
    M11_M11_Agentcia_ProcessMessage,
    M11_M11_Agentcia_Initialize,
    M11_M11_Agentcia_statics,
    M11_M11_Agentcia_Imports,
    M11_M11_Agentcia_StaticImports,
    M11_M11_Agentcia_UnpackResources,
    M11_M11_Agentcia_UnpackStaticResources,
    M11_M11_Agentcia_properties
};



f32 M11_M11_Agentcia_IsHitmanSuitAccepted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_IsHitmanSuitAccepted_Frame *frame;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_IsHitmanSuitAccepted_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_IsWearingListedSuit_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_IsWearingListedSuit_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->projectorFlags & 0x400) {
            frame->accepted = 1;
            break;
        }
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Agentcia_IsWearingListedSuit_fc);
        return SC_CONTINUE;
    case 2: {
        enum { SUIT_IS_EXCLUDED = 1 };
        typedef struct {
            LocalVarEntry header;
            u8 accepted;
            u8 flags;
        } SuitCheckFrame;
        typedef struct {
            LocalVarEntry header;
            volatile u8 found;
        } SuitLookupFrame;
        SuitCheckFrame *check = (SuitCheckFrame *)pFrame;
        const SuitLookupFrame *lookup = (const SuitLookupFrame *)pFrame->m_pNextVariables;
        check->flags = (check->flags & ~SUIT_IS_EXCLUDED) | (lookup->found & SUIT_IS_EXCLUDED);
        if (!(*(const volatile u8 *)&check->flags & SUIT_IS_EXCLUDED)) {
            check->accepted = 1;
        } else {
            check->accepted = 0;
        }
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_SendCommandToListedScripts(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_SendCommandToListedScripts_Frame *frame;
    const volatile M11_M11_Agentcia_SendCommandToListedScripts_Frame *vframe;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_SendCommandToListedScripts_Frame *)pFrame;
    vframe = (const volatile M11_M11_Agentcia_SendCommandToListedScripts_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->count = ScriptImports.Zlist__Getcount(pScriptVariables->listedScripts);
        frame->nr = 0;
        for (;;) {
        case 2:
        case 5:
            if ((s8)vframe->nr >= (s8)vframe->count) {
                return __ob_rt_return(pSS);
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->listedScripts, (s32)(s8)vframe->nr);
            SF.SendScriptCommand(vframe->ref, MSG_evm11projectorturnedonhelparrangerandcia, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
} M11_M11_Agentcia_RecoverSuitcase_Children;

f32 M11_M11_Agentcia_RecoverSuitcase(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[0x324];
        REF currentSuitcase;
    };
    struct RecoverSuitcaseFrame {
        LocalVarEntry header;
        s8 recovered;
        u8 pad_15[3];
        volatile FlagBits8 pickupFlags;
        u8 pad_19[3];
        volatile REF owner;
        s32 moveResult;
    };
    struct MoveToItemArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PickupSuitcaseArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        uptr item;
    };
    struct AlertHitmanArgs {
        LocalVarEntry header;
        REF target;
    };
    typedef char check_agentcia_7c98_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x328 && sizeof(struct RecoverSuitcaseFrame) == 0x24 && sizeof(struct MoveToItemArgs) == 0x24 && sizeof(struct PickupSuitcaseArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Agentcia_Variables *vars = pSS->m_pScriptVariables;
    struct RecoverSuitcaseFrame *frame = (struct RecoverSuitcaseFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Agentcia_RecoverSuitcase_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_RecoverSuitcase_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->owner = ScriptImports.Item__Getowner(vars->currentSuitcase);
        if (frame->owner == pSS->m_rThis) {
            frame->recovered = 1;
            break;
        }
        if (500.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->currentSuitcase)) {
            frame->recovered = 0;
            break;
        }
    case 2:
    case 3:
loop_recover:
        if (ScriptImports.Item__Getowner(vars->currentSuitcase) == 0 &&
            !(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->currentSuitcase) <= 100.0f)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4: {
            volatile struct MoveToItemArgs *moveArgs = (volatile struct MoveToItemArgs *)pFrame->m_pNextVariables;
            moveArgs->target = vars->currentSuitcase;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
        }
    case 6:
        if (ScriptImports.Item__Getowner(vars->currentSuitcase) == 0) {
            ((volatile struct PickupSuitcaseArgs *)pFrame->m_pNextVariables)->item = vars->currentSuitcase;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        }
alert_hitman:
        ((volatile struct AlertHitmanArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_MakeActorVisible_fc);
        return SC_CONTINUE;
    case 8:
        frame->recovered = 0;
        break;
    case 5:
        frame->moveResult = ((const struct MoveToItemArgs *)pFrame->m_pNextVariables)->result;
        goto loop_recover;
    case 7:
        frame->pickupFlags.b0 = ((const struct PickupSuitcaseArgs *)pFrame->m_pNextVariables)->result.b0;
        if (frame->pickupFlags.b0) {
            frame->recovered = 1;
            break;
        }
        goto alert_hitman;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M11_M11_Agentcia_ExplodeBombInSuitcase_Children;

f32 M11_M11_Agentcia_ExplodeBombInSuitcase(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *next3;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next4;
    LocalVarEntry *next5;
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_ExplodeBombInSuitcase_Frame *frame;
    LocalVarEntry *child;
    f32 firstSpeed;
    f32 secondSpeed;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_ExplodeBombInSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_ExplodeBombInSuitcase_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_ExplodeBombInSuitcase_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->anim2 = ScriptImports.Item__Getanim((pScriptVariables->currentSuitcase), "/Movement/Put_Suitcase");
        frame->anim = ScriptImports.Item__Getanim((pScriptVariables->currentSuitcase), "/Movement/Get_Suitcase");
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        ScriptImports.Zactor__Addtoforcedrawoffscreenlist(pSS->m_rThis);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->clip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = 22.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
        *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->currentSuitcase;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        firstSpeed = 1.0f;
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zactor__Removefromforcedrawoffscreenlist(pSS->m_rThis);
        ScriptImports.Item__Playanimsegment((pScriptVariables->currentSuitcase), (s16)(u16) * (volatile s16 *)&frame->anim2, 0x801, 0.0f, -1.0f, firstSpeed);
        next3 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next3;
            playback->clip = pScriptVariables->clip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 23.0f;
            playback->to = 64.0f;
            playback->speed = firstSpeed;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        *(volatile u32 *)&frame->itemincontainer = ScriptImports.Item__Getitemincontainer((pScriptVariables->currentSuitcase), "Equip_Bomb_01");
        next4 = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next4->clip = pScriptVariables->clip6;
        *(volatile s32 *)&next4->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        if (*(volatile u32 *)&frame->itemincontainer != 0) {
            SF.SendCommand(*(volatile u32 *)&frame->itemincontainer, MSG_hm3explodebombnodelay, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        }
    case 6:
        secondSpeed = 1.0f;
        ScriptImports.Item__Playanimsegment((pScriptVariables->currentSuitcase), (s16)(u16) * (volatile s16 *)&frame->anim, 0x801, 0.0f, -1.0f, secondSpeed);
        next5 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next5;
            playback->clip = pScriptVariables->clip2;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = 30.0f;
            playback->speed = secondSpeed;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 7:
        *(volatile u32 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
        *(volatile u32 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->currentSuitcase;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 8:
        next = pFrame->m_pNextVariables;
        *(u8 *)&frame->frameFlags = (*(volatile u8 *)&frame->frameFlags & 0xFD) | ((*(u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)next)->frameFlags & 1) * 2);
        *(volatile u16 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->clip = pScriptVariables->clip2;
        *(volatile u32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->playbackMode = ANIMCON_StopMatching;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->from = 31.0f;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->to = 48.0f;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 9:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Agentcia_SendCommandToListedScripts_Frame M11_M11_Agentcia_SendCommandToListedScripts;
    ScriptSendPerceptionFrame SendPerception;
} M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Children;

f32 M11_M11_Agentcia_SendHitmanPerceptionToListedScripts(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->notifyScripts & 1) {
            __ob_rt_call(pSS, pFrame, 2, &M11_M11_Agentcia_SendCommandToListedScripts_fc);
            return SC_CONTINUE;
        case 2:
        }
        {
            volatile ScriptSendPerceptionFrame *args = (volatile ScriptSendPerceptionFrame *)pFrame->m_pNextVariables;
            args->type = ePerceptionType_HitmanVisible;
            args->level = eInterestlevel_Threatening;
            args->obj = (s32)(Alllevels_Perceptionconverter_savedHitman);
            args->info = ePerceptionInfo_NONE;
        }
        __ob_rt_call(pSS, pFrame, 3, &SendPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M11_M11_Agentcia_root_enter_Children;

f32 M11_M11_Agentcia_root_enter(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, objectInteraction) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, lastVisualFlags)];
        const STATECONTROLLER *alertStateA;
        u8 pad_024[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, idleState) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, turnTowardSource)];
        const STATECONTROLLER *defaultState;
        u8 pad_02C[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, respondToThreat) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, approachSource)];
        const STATECONTROLLER *alertStateB;
        u8 pad_038[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, alertLevel)];
        ScriptFlagWord ciaFlags;
        f32 nextCheckTime;
        u8 pad_2A8[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, arrangerScript) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, signalElevatorWaypoint)];
        REF arrangerRef;
        u8 pad_2CC[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, importedRef2DC) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, watchedVolume)];
        REF tableAnchor;
        u8 pad_2E0[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, unknown2EC) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, importedRef2E0)];
        REF arrangerState;
        anim checkSuitcaseAnim;
        anim getSuitcaseAnim;
        anim cuddleAnim;
        anim cuddleStartAnim;
        anim packSuitcaseAnim;
        anim pissStartAnim;
        anim pissStopAnim;
        anim sitDownAnim;
        anim unpackItemAnim;
        anim washHandsAnim;
        anim pickupSuitcaseAnim;
        anim putDownSuitcaseAnim;
        anim putSuitcaseAnim;
        u8 pad_30A[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, briefcase) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, unknown30A)];
        REF suitcaseItem;
        REF suitcaseOrigin;
        REF seatPoint;
        REF currentSuitcase;
    };
    struct AgentCiaVarsByteFields {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags) + 2];
        s8 checkCounter;
        s8 subState;
    };
    struct RootEnterFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile f32 tempX;
        volatile REF anchorRef;
        v3 anchorDir;
        volatile v3 sideVec;
        v3 anchorPos;
        v3 offsetPos;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    typedef char check_agentcia_root_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x328 && sizeof(struct AgentCiaVarsByteFields) == 0x2A4 && sizeof(struct RootEnterFrame) == 0x50 && sizeof(struct PickupItemArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct AgentCiaVars *vars = (struct AgentCiaVars *)pSS->m_pScriptVariables;
    struct RootEnterFrame *frame = (struct RootEnterFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Agentcia_root_enter_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2: {
        volatile struct PickupItemArgs *pickupArgs;
        struct AgentCiaVarsByteFields *byteVars = (struct AgentCiaVarsByteFields *)vars;
        vars->pickupSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Suitcase_Ground");
        vars->putDownSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Hero_Generic/PutDown_Suitcase");
        vars->currentSuitcase = 0;
        vars->putSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Put_Suitcase");
        vars->checkSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Check_Suitcase");
        vars->getSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Get_Suitcase");
        vars->ciaFlags.bits.b0 = 1;
        vars->pissStartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Start");
        vars->pissStopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Stop");
        vars->washHandsAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Wash_Hands");
        vars->packSuitcaseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/PackSuitcase");
        vars->unpackItemAnim = ScriptImports.Item__Getanim(vars->suitcaseItem, "/Movement/M11_CIA_Unpack");
        vars->cuddleStartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cuddle_Start");
        vars->cuddleAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cuddle");
        vars->sitDownAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitDownFront");
        vars->ciaFlags.bits.b5 = 0;
        vars->nextCheckTime = 0.0f;
        byteVars->checkCounter = 2;
        vars->arrangerState = 0;
        vars->ciaFlags.bits.b1 = 0;
        vars->ciaFlags.bits.b2 = 1;
        vars->ciaFlags.bits.b8 = 0;
        vars->ciaFlags.bits.b4 = 0;
        vars->ciaFlags.bits.b11 = 0;
        vars->ciaFlags.bits.b6 = 0;
        vars->ciaFlags.bits.b7 = 0;
        vars->ciaFlags.bits.b3 = 0;
        vars->ciaFlags.bits.b10 = 0;
        vars->ciaFlags.bits.b12 = 0;
        vars->ciaFlags.bits.b13 = 1;
        byteVars->subState = 0;
        vars->arrangerState = SF.FindScriptStateByRef(vars->arrangerRef, "m11.m11_partyarranger");
        ScriptImports.Zgeom__Copyobjectposdir(vars->suitcaseOrigin, vars->suitcaseItem);
        pickupArgs = (volatile struct PickupItemArgs *)pFrame->m_pNextVariables;
        pickupArgs->actor = pSS->m_rThis;
        pickupArgs->item = vars->suitcaseItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->flags.b0 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->defaultState = &M11_M11_Agentcia_PutDownSuitcaseAndWaitState;
        vars->baseFlags.bits.b7 = 1;
        vars->currentSuitcase = vars->suitcaseItem;
        vars->alertStateB = &M11_M11_Agentcia_DropBriefcaseAndArmState;
        vars->alertStateA = &M11_M11_Agentcia_DropBriefcaseAndArmState;
        ScriptImports.Zhm3Actor__Initializehitpoints(
            pSS->m_rThis,
            (s32)(ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis) * 5.0f));
        if (vars->seatPoint != 0) {
            frame->anchorRef = vars->tableAnchor;
            ScriptImports.Zgeom__Getposdir(frame->anchorRef, &frame->anchorPos, &frame->anchorDir);
            ScriptImports.Math__Vcpy((v3 *)&frame->sideVec, &frame->anchorDir);
            frame->tempX = frame->sideVec.x;
            frame->sideVec.x = frame->sideVec.z;
            frame->sideVec.z = frame->tempX;
            frame->sideVec.x = -frame->sideVec.x;
            ScriptImports.Math__Vscalar(&frame->offsetPos, (v3 *)&frame->sideVec, -54.7f);
            ScriptImports.Math__Vcpy((v3 *)&frame->sideVec, &frame->anchorDir);
            ScriptImports.Math__Vscalar((v3 *)&frame->sideVec, (v3 *)&frame->sideVec, 8.35f);
            ScriptImports.Math__Vadd(&frame->offsetPos, &frame->offsetPos, (v3 *)&frame->sideVec);
            ScriptImports.Math__Vadd(&frame->offsetPos, &frame->offsetPos, &frame->anchorPos);
            ScriptImports.Zgeom__Setposdir(vars->seatPoint, &frame->offsetPos, &frame->anchorDir);
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    M11_M11_Agentcia_PickUpSuitcase_Frame M11_M11_Agentcia_PickUpSuitcase;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_RetrieveBriefcase_Children;

f32 M11_M11_Agentcia_RetrieveBriefcase(ScriptState *pSS) {
    enum { RetrieveBriefcaseFrameSize = sizeof(M11_M11_Agentcia_RetrieveBriefcase_Children),
        TrackDroppedBriefcase = 1 << 13 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Agentcia_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(RetrieveBriefcaseFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = RetrieveBriefcaseFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Item__Getowner(variables->briefcase) == Alllevels_Perceptionconverter_savedHitman ||
            200.0f < ScriptImports.Scene__Getdistancebetweenobjects(
                         pSS->m_rThis, variables->briefcase)) {
            ((Alllevels_Human_MakeActorVisible_Frame *)pFrame->m_pNextVariables)->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_MakeActorVisible_fc);
            return SC_CONTINUE;
        } else {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Agentcia_PickUpSuitcase_fc);
            return SC_CONTINUE;
        }
    case 3: {
        const STATECONTROLLER *returnState = variables->idleState;
        variables->projectorFlags |= TrackDroppedBriefcase;
        if (returnState != NULL) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = returnState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    }
    case 2:
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M11_M11_Agentcia_PickUpSuitcase_Frame M11_M11_Agentcia_PickUpSuitcase;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_PickUpSuitcaseState_run_Children;

f32 M11_M11_Agentcia_PickUpSuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_PickUpSuitcaseState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    sptr idleState;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_PickUpSuitcaseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_PickUpSuitcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_PickUpSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->briefcase);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Agentcia_PickUpSuitcase_fc);
        return SC_CONTINUE;
    case 3:
        idleState = ((sptr)pScriptVariables->idleState);
        pScriptVariables->subState = (u8)pScriptVariables->subState + 1;
        if (idleState != 0) {
            *(sptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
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

f32 M11_M11_Agentcia_SpeakToFemaleGuest(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Agentcia_SpeakToFemaleGuest_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Agentcia_SpeakToFemaleGuest_Frame *)pFrame;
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
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M11/Dialogue/CIAGuyGuestFemale/M11_CGGF_02CIAGuy";
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        vframe->callResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        return 0.3f;
    case 3:
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M11/Dialogue/CIAGuyGuestFemale/M11_CGGF_03CIAGuy";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 4:
        vframe->secondCallResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_WalkAndLookLeftRightState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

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
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_WalkAndLookLeftRightState_run_Children;

f32 M11_M11_Agentcia_WalkAndLookLeftRightState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Agentcia_WalkAndLookLeftRightState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Agentcia_WalkAndLookLeftRightState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_WalkAndLookLeftRightState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_WalkAndLookLeftRightState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->lookLeftRightWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
            args->rightHand = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_WaitToTalkToFemaleGuestState;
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

f32 M11_M11_Agentcia_TalkToFemaleGuestState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 now;
    M11_M11_Agentcia_TalkToFemaleGuestState_Variables *pStateVariables;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        now = ScriptImports.Engine__Gettime();
        pScriptVariables->idleState = &M11_M11_Agentcia_WalkToElevatorState;
        pStateVariables->talkDeadline = (f32)(now + 20.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_TalkToFemaleGuestState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame Alllevels_Basefunc_StartEventCameraWithPosition;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M11_M11_Agentcia_SpeakToFemaleGuest_Frame M11_M11_Agentcia_SpeakToFemaleGuest;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_TalkToFemaleGuestState_run_Children;

f32 M11_M11_Agentcia_TalkToFemaleGuestState_run(ScriptState *pSS) {
    typedef enum { ApproachResultUnset } ApproachOutcome;
    typedef struct {
        LocalVarEntry header;
        u8 reachedContact : 1;
        ApproachOutcome approachResult;
    } MeetingFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 reached : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    enum { AmbientPlaybackMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Agentcia_TalkToFemaleGuestState_run_Frame *vframe = (volatile M11_M11_Agentcia_TalkToFemaleGuestState_run_Frame *)pFrame;
    const M11_M11_Agentcia_Variables *agent = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Agentcia_TalkToFemaleGuestState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_TalkToFemaleGuestState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = agent->contact;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -70.0f);
        {
            volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            approach->target = agent->contact;
            approach->callback = NULL;
            approach->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile MeetingFrame *)pFrame)->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables)->subject = pSS->m_rThis;
        ((volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables)->lookAt = agent->cameraAnchor;
        ((volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables)->priority = 1;
        ((volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables)->duration = 7.0f;
        ((volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables)->position = eEventCameraPosition_DefaultPosition;
        __ob_rt_call_any(pSS, pFrame, 4, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = agent->contact;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 0;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        vframe->reachedContact =
            ((const ApproachPointArguments *)pFrame->m_pNextVariables)->reached;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *ambient = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            ambient->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            ambient->playbackMode = AmbientPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M11_M11_Agentcia_SpeakToFemaleGuest_fc);
        return SC_CONTINUE;
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 2.0f;
    case 8:
        SF.SendScriptCommand(agent->contact, MSG_evm11_agentdonetalking, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_WalkToElevatorState;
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

f32 M11_M11_Agentcia_WaitToTalkToFemaleGuestState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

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

void M11_M11_Agentcia_WaitToTalkToFemaleGuestState_on_evm11_agenttalktofemaleheaven(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Agentcia_TalkToFemaleGuestState;
    __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Agentcia_WaitToTalkToFemaleGuestState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_agenttalktofemaleheaven:
        M11_M11_Agentcia_WaitToTalkToFemaleGuestState_on_evm11_agenttalktofemaleheaven(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M11_M11_Agentcia_PlayIdleOneLiner_Frame M11_M11_Agentcia_PlayIdleOneLiner;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_Children;

f32 M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags) + 2];
        s8 checkCounter;
        u8 pad_2A3[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, signalElevatorWaypoint) - (SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags) + 3)];
        REF waypointB;
        u8 pad_2AC[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, contact) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, lookAt)];
        REF controllerRef;
        REF waypointA;
    };
    struct State6Frame {
        LocalVarEntry header;
        s32 moveResultA;
        s32 moveResultB;
    };
    struct MoveToPointArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        REF target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct SpeechArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    struct LookAnimArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15;
        anim clip;
    };
    typedef char check_agentcia_s6_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x2BC && sizeof(struct State6Frame) == 0x1C && sizeof(struct MoveToPointArgs) == 0x24 && sizeof(struct LookAnimArgs) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct AgentCiaVars *vars = (const struct AgentCiaVars *)pSS->m_pScriptVariables;
    M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_Frame *frame = (M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_WaitToTalkToFemaleGuestState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToPointArgs *moveArgs = (volatile struct MoveToPointArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)moveArgs;
            vargs->target = vars->waypointA;
            vargs->followUp = NULL;
            vargs->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct MoveToPointArgs *moveArgs = (struct MoveToPointArgs *)pFrame->m_pNextVariables;
        frame->moveResultA = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)moveArgs)->result;
        if (vars->checkCounter > 0) {
            ((volatile M11_M11_Agentcia_PlayIdleOneLiner_Frame *)moveArgs)->flag14_0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Agentcia_PlayIdleOneLiner_fc);
            return SC_CONTINUE;
        case 3: {
            volatile struct LookAnimArgs *lookArgs = (volatile struct LookAnimArgs *)pFrame->m_pNextVariables;
            lookArgs->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)lookArgs)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
        case 4:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 5:
        SF.SendScriptCommand(vars->controllerRef, MSG_evm11_agentapproachingfemaleheaven, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((volatile M11_M11_Agentcia_PlayIdleOneLiner_Frame *)pFrame->m_pNextVariables)->flag14_0 = 1;
        __ob_rt_call(pSS, pFrame, 7, &M11_M11_Agentcia_PlayIdleOneLiner_fc);
        return SC_CONTINUE;
    case 7: {
        volatile struct LookAnimArgs *lookArgs = (volatile struct LookAnimArgs *)pFrame->m_pNextVariables;
        lookArgs->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)lookArgs)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct MoveToPointArgs *moveArgs = (volatile struct MoveToPointArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)moveArgs;
            vargs->target = vars->waypointB;
            vargs->followUp = NULL;
            vargs->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 9: {
        struct MoveToPointArgs *moveArgs = (struct MoveToPointArgs *)pFrame->m_pNextVariables;
        ((ScriptStateTransitionFrame *)moveArgs)->target = &M11_M11_Agentcia_WalkToElevatorState;
        frame->moveResultB = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)moveArgs)->result;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
} M11_M11_Agentcia_RetrieveBriefcaseState_run_Children;

f32 M11_M11_Agentcia_RetrieveBriefcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_RetrieveBriefcaseState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_RetrieveBriefcaseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_RetrieveBriefcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_RetrieveBriefcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->waypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M11_M11_Agentcia_PutDownSuitcaseAndSearchState;
        frame->callResult = *(volatile s32 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Agentcia_RetrieveBriefcase_fc);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    M11_M11_Agentcia_PlayBathroomOneLiner_Frame M11_M11_Agentcia_PlayBathroomOneLiner;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_BathroomAnimationState_run_Children;

f32 M11_M11_Agentcia_BathroomAnimationState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 animationClip;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_BathroomAnimationState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_BathroomAnimationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        animationClip = pScriptVariables->bathroomEnterAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Agentcia_PlayBathroomOneLiner_fc);
        return SC_CONTINUE;
    case 3:
        animationClip = pScriptVariables->bathroomExitAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_RetrieveBriefcaseState;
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

f32 M11_M11_Agentcia_PutDownSuitcaseAndWaitState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u8 counter;
    M11_M11_Agentcia_Variables *pScriptVariables;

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
        if (!(pScriptVariables->projectorFlags & 0x20)) {
            break;
        }
        counter = pScriptVariables->projectorCheckCounter;
        if ((s8)counter > 0) {
            pScriptVariables->projectorCheckCounter = counter - 1;
        }
        if (pScriptVariables->projectorFlags & 0x10) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_PutDownSuitcaseAndSearchState;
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
    M11_M11_Agentcia_PutDownSuitcase_Frame M11_M11_Agentcia_PutDownSuitcase;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_Children;

f32 M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeResumeState[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, idleState)];
        const STATECONTROLLER *resumeState;
        u8 beforeRouteFlags[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, approachSource)];
        union {
            u32 routeFlags;
            struct {
                u8 : 8;
                u8 : 5;
                u8 lookingForBomb : 1;
                u8 : 2;
                u8 : 8;
                u8 : 8;
            };
        };
        u8 beforeWaypoint[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, waypoint) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, cuddleResumeTime)];
        REF waypoint;
    } AgentVariables;
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
        u8 padding[3];
        s32 moveResult;
    } RouteFrame;
    enum { FaceTarget = 50,
        Turned = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    AgentVariables *variables = pSS->m_pScriptVariables;
    M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_Frame *frame = (M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_Frame *)pFrame;
    u16 frameSize = sizeof(M11_M11_Agentcia_PutDownSuitcaseAndWaitState_run_Children);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 faceSize = SC_VIRTUAL_FUNCTION(pSS, FaceTarget)->m_lInputSize;
        if (frameSize < faceSize) {
            frameSize = faceSize;
        }
        LocalVarEntry *child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *move = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        const STATECONTROLLER *activeState = pSS->m_pStateController;
        variables->resumeState = activeState;
        REF waypoint = variables->waypoint;
        move->target = waypoint;
        move->followUp = NULL;
        move->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        volatile Alllevels_Basefunc_CopyActorToReference_Frame *arguments = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)child;
        REF waypoint = variables->waypoint;
        s32 moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)child)->result;
        frame->moveResult = moveResult;
        arguments->target = waypoint;
        arguments->quickTurn = 0;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, FaceTarget));
        return SC_CONTINUE;
    }
    case 3: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->turnFlags = (frame->turnFlags & ~Turned) |
            (((const RouteFrame *)child)->turnFlags & Turned);
        enum { InWatchedVolume = 1 << 4 };
        if (variables->routeFlags & InWatchedVolume) {
            ((ScriptStateTransitionFrame *)child)->target = &M11_M11_Agentcia_PutDownSuitcaseAndSearchState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 4: {
        __ob_rt_call(pSS, pFrame, 5, &M11_M11_Agentcia_PutDownSuitcase_fc);
        return SC_CONTINUE;
    }
    case 5:
        variables->lookingForBomb = 0;
        variables->resumeState = &M11_M11_Agentcia_RetrieveBriefcaseState;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_BathroomAnimationState;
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
} M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_Children;

f32 M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->waypoint2);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M11_M11_Agentcia_WalkAndLookLeftRightState;
        frame->callResult = *(volatile s32 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Agentcia_RetrieveBriefcase_fc);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M11_M11_Agentcia_PutDownSuitcase_Frame M11_M11_Agentcia_PutDownSuitcase;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_Children;

f32 M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeResumeState[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, idleState)];
        const STATECONTROLLER *resumeState;
        u8 beforeRouteFlags[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, approachSource)];
        union {
            u32 routeFlags;
            struct {
                u8 : 8;
                u8 : 5;
                u8 lookingForBomb : 1;
                u8 : 2;
                u8 : 8;
                u8 : 8;
            };
        };
        u8 beforeWaypoint[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, waypoint2) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, cuddleResumeTime)];
        REF waypoint;
    } AgentVariables;
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
        u8 padding[3];
        s32 moveResult;
    } RouteFrame;
    enum { FaceTarget = 50,
        Turned = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    AgentVariables *variables = pSS->m_pScriptVariables;
    M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_Frame *frame = (M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_Frame *)pFrame;
    u16 frameSize = sizeof(M11_M11_Agentcia_PutDownSuitcaseAndSearchState_run_Children);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 faceSize = SC_VIRTUAL_FUNCTION(pSS, FaceTarget)->m_lInputSize;
        if (frameSize < faceSize) {
            frameSize = faceSize;
        }
        LocalVarEntry *child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *move = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        const STATECONTROLLER *activeState = pSS->m_pStateController;
        variables->resumeState = activeState;
        REF waypoint = variables->waypoint;
        move->target = waypoint;
        move->followUp = NULL;
        move->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        volatile Alllevels_Basefunc_CopyActorToReference_Frame *arguments = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)child;
        REF waypoint = variables->waypoint;
        s32 moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)child)->result;
        frame->moveResult = moveResult;
        arguments->target = waypoint;
        arguments->quickTurn = 0;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, FaceTarget));
        return SC_CONTINUE;
    }
    case 3: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->turnFlags = (frame->turnFlags & ~Turned) |
            (((const RouteFrame *)child)->turnFlags & Turned);
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Agentcia_PutDownSuitcase_fc);
        return SC_CONTINUE;
    }
    case 4:
        variables->lookingForBomb = 0;
        variables->resumeState = &M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_SearchAnimationState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_SearchAnimationState_run_Children;

f32 M11_M11_Agentcia_SearchAnimationState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_SearchAnimationState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_SearchAnimationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->clip3;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_RetrieveBriefcaseAfterSearchState;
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

f32 M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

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
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_Children;

f32 M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_WalkAndLookLeftRightBeforeSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->preSuitcaseWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
            args->rightHand = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_PutDownSuitcaseAndWaitState;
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

f32 M11_M11_Agentcia_WalkToElevatorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M11_M11_Agentcia_WalkToProjectorSpotState;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_WalkToElevatorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (Alllevels_Basefunc_savedEventCameraSubject != pSS->m_rThis) {
            break;
        }
        SF.SendScriptCommand(Alllevels_Basefunc_savedEventCameraSubject, MSG_canceleventcamera, NULL, Alllevels_Basefunc_savedEventCameraSubject);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Agentcia_WalkToElevatorState_on_evm11_enteringelevatorheaven(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame *callFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_StartEventCameraWithPosition_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    {
        volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)callFrame;
        vargs->subject = pSS->m_rThis;
        vargs->lookAt = pScriptVariables->lookAt;
        vargs->priority = 1;
        vargs->duration = 8.0f;
        vargs->position = eEventCameraPosition_DefaultPosition;
    }
    __ob_rt_call_any(pSS, &callFrame->header, 3, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
    SF.Free(callFrame);
}

void M11_M11_Agentcia_WalkToElevatorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_enteringelevatorheaven:
        M11_M11_Agentcia_WalkToElevatorState_on_evm11_enteringelevatorheaven(pSS, msg, pData);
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
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_WalkToElevatorState_run_Children;

f32 M11_M11_Agentcia_WalkToElevatorState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_WalkToElevatorState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_WalkToElevatorState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_WalkToElevatorState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_WalkToElevatorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->signalElevatorWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M11_M11_Agentcia_SignalArrangerAtElevatorState;
        frame->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M11_M11_Agentcia_IsWearingListedSuit(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Agentcia_Variables *variables = pSS->m_pScriptVariables;
    M11_M11_Agentcia_IsWearingListedSuit_Frame *check = (M11_M11_Agentcia_IsWearingListedSuit_Frame *)pFrame;
    volatile M11_M11_Agentcia_IsWearingListedSuit_Frame *liveCheck = (volatile M11_M11_Agentcia_IsWearingListedSuit_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        check->suitIndex = 0;
    case 2:
    case 4:
next:
        if (liveCheck->suitIndex >= ScriptImports.Zlist__Getcount(variables->suitList)) {
            check->wearsListedSuit = 0;
            break;
        }
        if (ScriptImports.Zlist__Getref(variables->suitList, liveCheck->suitIndex) ==
            ScriptImports.Silevelcontrol__Getcurrenthitmansuit()) {
            check->wearsListedSuit = 1;
            break;
        }
    case 3:
        check->suitIndex = liveCheck->suitIndex + 1;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
        goto next;
    case 5:
        check->wearsListedSuit = 0;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Agentcia_Imports(ScriptState *pSS) {
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->briefcase, sizeof(pScriptVariables->briefcase));
    SF.Input(&pScriptVariables->importedRef2D4, sizeof(pScriptVariables->importedRef2D4));
    SF.Input(&pScriptVariables->importedRef31C, sizeof(pScriptVariables->importedRef31C));
    SF.Input(&pScriptVariables->waypoint, sizeof(pScriptVariables->waypoint));
    SF.Input(&pScriptVariables->waypoint2, sizeof(pScriptVariables->waypoint2));
    SF.Input(&pScriptVariables->projectorWaypoint, sizeof(pScriptVariables->projectorWaypoint));
    SF.Input(&pScriptVariables->importedRef2E4, sizeof(pScriptVariables->importedRef2E4));
    SF.Input(&pScriptVariables->importedRef2DC, sizeof(pScriptVariables->importedRef2DC));
    SF.Input(&pScriptVariables->importedRef320, sizeof(pScriptVariables->importedRef320));
    SF.Input(&pScriptVariables->arrangerScript, sizeof(pScriptVariables->arrangerScript));
    SF.Input(&pScriptVariables->cameraAnchor, sizeof(pScriptVariables->cameraAnchor));
    SF.Input(&pScriptVariables->lookAt, sizeof(pScriptVariables->lookAt));
    SF.Input(&pScriptVariables->signalElevatorWaypoint, sizeof(pScriptVariables->signalElevatorWaypoint));
    SF.Input(&pScriptVariables->importedRef2B8, sizeof(pScriptVariables->importedRef2B8));
    SF.Input(&pScriptVariables->elevatorWaypoint, sizeof(pScriptVariables->elevatorWaypoint));
    SF.Input(&pScriptVariables->contact, sizeof(pScriptVariables->contact));
    SF.Input(&pScriptVariables->preSuitcaseWaypoint, sizeof(pScriptVariables->preSuitcaseWaypoint));
    SF.Input(&pScriptVariables->lookLeftRightWaypoint, sizeof(pScriptVariables->lookLeftRightWaypoint));
    SF.Input(&pScriptVariables->watchedVolume, sizeof(pScriptVariables->watchedVolume));
    SF.Input(&pScriptVariables->importedRef2E0, sizeof(pScriptVariables->importedRef2E0));
    SF.Input(&pScriptVariables->waypointList2, sizeof(pScriptVariables->waypointList2));
    SF.Input(&pScriptVariables->listedScripts, sizeof(pScriptVariables->listedScripts));
    SF.Input(&pScriptVariables->suitList, sizeof(pScriptVariables->suitList));
}

f32 M11_M11_Agentcia_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_RandomIntInRange_Frame *frame;
    const volatile M11_M11_Agentcia_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M11_M11_Agentcia_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minSec2 = vframe->minSec;
        frame->randomValue = (s32)((f32)minSec2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxSec - vframe->minSec) + 1)));
        if (vframe->randomValue > vframe->maxSec) {
            frame->randomValue = vframe->maxSec;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_IsHoldingSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_IsHoldingSuitcase_Frame *frame;
    volatile M11_M11_Agentcia_IsHoldingSuitcase_Frame *vframe;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_IsHoldingSuitcase_Frame *)pFrame;
    vframe = (volatile M11_M11_Agentcia_IsHoldingSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->owner = ScriptImports.Item__Getowner(pScriptVariables->currentSuitcase);
        vframe->ownerIsSelf = vframe->owner == pSS->m_rThis;
        frame->result = *(volatile u8 *)&frame->callFlags & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_IsObjectInsideBox_Frame *frame;
    const volatile M11_M11_Agentcia_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M11_M11_Agentcia_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->result = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_SuitcaseContainsBomb(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_SuitcaseContainsBomb_Frame *frame;
    const volatile M11_M11_Agentcia_SuitcaseContainsBomb_Frame *vframe;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_SuitcaseContainsBomb_Frame *)pFrame;
    vframe = (const volatile M11_M11_Agentcia_SuitcaseContainsBomb_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->itemincontainer = ScriptImports.Item__Getitemincontainer(pScriptVariables->currentSuitcase, "Equip_Bomb_01");
        frame->itemincontainer2 = (s8)vframe->itemincontainer;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Agentcia_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { EnteredWatchedVolume = 0x10,
        EnteredOtherVolume = 0x20 };
    M11_M11_Agentcia_Variables *variables = pSS->m_pScriptVariables;
    const REF *enteredVolume = pData;

    if (*enteredVolume == variables->watchedVolume) {
        variables->projectorFlags |= EnteredWatchedVolume;
    } else {
        variables->projectorFlags |= EnteredOtherVolume;
    }
}

void M11_M11_Agentcia_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->watchedVolume) {
        pScriptVariables->insideArea = 0;
    }
}

void M11_M11_Agentcia_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 updatedProjectorFlags;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    updatedProjectorFlags = pScriptVariables->projectorFlags | 0x40;
    pScriptVariables->projectorFlags = updatedProjectorFlags;
    if ((updatedProjectorFlags & 0x800) && ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Agentcia_ProjectorAlertState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Agentcia_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideRoom = 0;
}

void M11_M11_Agentcia_on_evm11cuddleloop(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *callFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->clip = pScriptVariables->clip4;
    callFrame->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
    __ob_rt_call(pSS, &callFrame->header, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
    SF.Free(callFrame);
}

void M11_M11_Agentcia_on_evm11cuddlestart(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *callFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
    {
        volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)callFrame;
        vargs->clip = pScriptVariables->clip5;
        vargs->playbackMode = ANIMCON_StopMatching;
    }
    __ob_rt_call(pSS, &callFrame->header, 4, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
    SF.Free(callFrame);
}

void M11_M11_Agentcia_on_evm11_arrangerdonecuddle(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *callFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
    callFrame->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
    __ob_rt_call(pSS, &callFrame->header, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
    pScriptVariables->cuddleResumeTime = (f32)(ScriptImports.Engine__Gettime() + 23.0f);
    SF.Free(callFrame);
}

void M11_M11_Agentcia_on_evm11_arrangernotreadyshow(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->arrangerReadyForShow = 0;
}

void M11_M11_Agentcia_on_evm11_arrangerreadyshow(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->arrangerReadyForShow = 1;
}

void M11_M11_Agentcia_on_evm11_hitmaninprojectorroomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInProjectorRoom = 1;
}

void M11_M11_Agentcia_on_evm11_hitmaninprojectorroomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInProjectorRoom = 0;
}

void M11_M11_Agentcia_on_evm11_projectorturnedoff(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->projectorOn = 0;
}

void M11_M11_Agentcia_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 projectorFlags2;
    s32 updatedProjectorFlags;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    projectorFlags2 = pScriptVariables->projectorFlags;
    updatedProjectorFlags = projectorFlags2 | 0x800;
    pScriptVariables->projectorFlags = updatedProjectorFlags;
    if ((pScriptVariables->actorFlags & 0x100000) && !(updatedProjectorFlags & 0x80)) {
        pScriptVariables->projectorFlags = projectorFlags2 | 0xC00;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Agentcia_ProjectorAlertState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    M11_M11_Agentcia_IsHitmanSuitAccepted_Frame M11_M11_Agentcia_IsHitmanSuitAccepted;
    M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Frame M11_M11_Agentcia_SendHitmanPerceptionToListedScripts;
} M11_M11_Agentcia_on_objectvisible_Children;

void M11_M11_Agentcia_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, perception.level)];
        s32 alertTarget;
        u8 pad_06C[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, perception.dress)];
        ScriptFlagWord ciaFlags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, briefcase) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, cuddleResumeTime)];
        REF suitcaseItem;
    };
    struct ActorEventData {
        REF actor;
    };
    struct CheckFlagArgs {
        LocalVarEntry header;
        union {
            u8 rawResult;
            FlagBits8 flags;
            REF target;
        } payload;
    };
    typedef char check_agentcia_08d980_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x31C && sizeof(struct CheckFlagArgs) == 0x18)) ? 1 : -1];

    const struct AgentCiaVars *vars = (const struct AgentCiaVars *)pSS->m_pScriptVariables;
    const struct ActorEventData *eventData = (const struct ActorEventData *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(M11_M11_Agentcia_on_objectvisible_Children));
    volatile u8 checkResult;

    if (frame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, frame, 9, &M11_M11_Agentcia_IsHitmanSuitAccepted_fc);
    checkResult = ((const struct CheckFlagArgs *)frame)->payload.rawResult;
    if (eventData->actor == Alllevels_Perceptionconverter_savedHitman &&
        vars->ciaFlags.bits.b3 &&
        checkResult) {
        ((volatile struct CheckFlagArgs *)frame)->payload.flags.b0 = 1;
        __ob_rt_call(pSS, frame, 10, &M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_fc);
    } else if (eventData->actor == Alllevels_Perceptionconverter_savedHitman &&
        ScriptImports.Item__Getowner(vars->suitcaseItem) == Alllevels_Perceptionconverter_savedHitman &&
        vars->alertTarget == 0) {
        ((struct CheckFlagArgs *)frame)->payload.target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, frame, 11, &Alllevels_Human_MakeActorVisible_fc);
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

f32 M11_M11_Agentcia_SignalArrangerAtElevatorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M11_M11_Agentcia_WalkToProjectorSpotState;
        SF.SendScriptCommand(pScriptVariables->arrangerScript, MSG_evm11_agentarrived, NULL, pSS->m_rThis);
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
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M11_M11_Agentcia_PlayIdleOneLiner_Frame M11_M11_Agentcia_PlayIdleOneLiner;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_SignalArrangerAtElevatorState_run_Children;

f32 M11_M11_Agentcia_SignalArrangerAtElevatorState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_SignalArrangerAtElevatorState_run_Frame *frame;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_SignalArrangerAtElevatorState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_SignalArrangerAtElevatorState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_SignalArrangerAtElevatorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->elevatorWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M11_M11_Agentcia_PlayIdleOneLiner_Frame *)pFrame->m_pNextVariables)->flag14_0 = 0;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Agentcia_PlayIdleOneLiner_fc);
        return SC_CONTINUE;
    case 3: {
        volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
        args->rightHand = 0;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_WalkToProjectorSpotState;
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

f32 M11_M11_Agentcia_DropBriefcaseAndArmState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if ((pScriptVariables->status & BASEFUNC_STATUS_IS_ARMED) && ScriptImports.Item__Getlhanditem(pSS->m_rThis) == pScriptVariables->briefcase) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Armed_InterestResponseState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Armed_InterestResponseState;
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

f32 M11_M11_Agentcia_HolsterWeaponBeforeHiding(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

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
        if ((pScriptVariables->status & BASEFUNC_STATUS_IS_ARMED) && ScriptImports.Item__Getlhanditem(pSS->m_rThis) == pScriptVariables->briefcase) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_HolsterWeaponBeforeHiding_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_HolsterWeaponBeforeHiding_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_PlayIdleOneLiner(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct IdleSpeechFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    typedef char check_agentcia_8148_layout[(sizeof(void *) != 4 ||
                                                sizeof(struct IdleSpeechFrame) == 0x18)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct IdleSpeechFrame *frame = (const struct IdleSpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->flags.b0) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M11/Oneliners/CIAGuyIdles/M11_CGI_01CIAGuy");
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M11/Oneliners/CIAGuyIdles/M11_CGI_02CIAGuy");
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_PlayBathroomOneLiner(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 lineRoll;
    } OnelineFrame;
    typedef char check_oneline_frame[(sizeof(void *) != 4 || sizeof(OnelineFrame) == 0x18) ? 1 : -1];
    OnelineFrame *pFrame = (OnelineFrame *)__ob_rt_frame(pSS);

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->lineRoll = ScriptImports.Engine__Random();
        if (pFrame->lineRoll < 0.5f) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/CIAGuyIdlesBathroom/M11_CGIB_01CIAGuy");
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/CIAGuyIdlesBathroom/M11_CGIB_02CIAGuy");
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_EnterIdle_Children;

f32 M11_M11_Agentcia_EnterIdle(ScriptState *pSS) {
    Alllevels_Human_HolsterWeapon_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_EnterIdle_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_EnterIdle_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->weaponType != 0 && (pScriptVariables->actorFlags & 0x10000000)) {
            next = (Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables;
            *(u8 *)&next->frameFlags = *(u8 *)&next->frameFlags & 0xFE;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
            return SC_CONTINUE;
        }
    case 2:
        if ((pScriptVariables->projectorFlags & 0x2000) && ScriptImports.Item__Getowner(pScriptVariables->briefcase) == 0) {
            if (pScriptVariables->subState < 4) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_PickUpSuitcaseState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Armed_EnterIdle_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_HolsterWeaponBeforeMovingToHide(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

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
        if ((pScriptVariables->status & BASEFUNC_STATUS_IS_ARMED) && ScriptImports.Item__Getlhanditem(pSS->m_rThis) == pScriptVariables->briefcase) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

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
        pScriptVariables->flag2A0_12 = 0;
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Agentcia_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M11_M11_Agentcia_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        M11_M11_Agentcia_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_checkinsideroomenter:
        M11_M11_Agentcia_on_checkinsideroomenter(pSS, msg, pData);
        return;
    case MSG_evm11_projectorturnedon:
        M11_M11_Agentcia_on_evm11_projectorturnedon(pSS, msg, pData);
        return;
    case MSG_checkinsideroomleave:
        M11_M11_Agentcia_on_checkinsideroomleave(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M11_M11_Agentcia_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_evm11cuddlestart:
        M11_M11_Agentcia_on_evm11cuddlestart(pSS, msg, pData);
        return;
    case MSG_evm11_hitmaninprojectorroomenter:
        M11_M11_Agentcia_on_evm11_hitmaninprojectorroomenter(pSS, msg, pData);
        return;
    case MSG_evm11_hitmaninprojectorroomleave:
        M11_M11_Agentcia_on_evm11_hitmaninprojectorroomleave(pSS, msg, pData);
        return;
    case MSG_evm11_arrangerdonecuddle:
        M11_M11_Agentcia_on_evm11_arrangerdonecuddle(pSS, msg, pData);
        return;
    case MSG_evm11_arrangernotreadyshow:
        M11_M11_Agentcia_on_evm11_arrangernotreadyshow(pSS, msg, pData);
        return;
    case MSG_evm11_arrangerreadyshow:
        M11_M11_Agentcia_on_evm11_arrangerreadyshow(pSS, msg, pData);
        return;
    case MSG_evm11cuddleloop:
        M11_M11_Agentcia_on_evm11cuddleloop(pSS, msg, pData);
        return;
    case MSG_evm11_projectorturnedoff:
        M11_M11_Agentcia_on_evm11_projectorturnedoff(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToPositionAndFace_Frame Alllevels_Basefunc_WalkToPositionAndFace;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M11_M11_Agentcia_PickUpSuitcase_Children;

f32 M11_M11_Agentcia_PickUpSuitcase(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, unknown304)];
        anim pickupSuitcaseAnim;
        u8 pad_306[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, currentSuitcase) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, putDownClip)];
        REF currentSuitcase;
    };
    struct PickupSuitcaseFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[SC_MEMBER_OFFSET(M11_M11_Agentcia_PickUpSuitcase_Frame, pickupKeyFrame) - (SC_MEMBER_OFFSET(M11_M11_Agentcia_PickUpSuitcase_Frame, frameFlags) + 1)];
        volatile s32 pickupKeyFrame;
        volatile f32 backOffset;
        volatile f32 heightOffset;
        SC_POINTER_TYPED_WORD(void *volatile) moveResult;
        volatile v3 targetDir;
        volatile v3 targetPos;
        volatile v3 suitcaseDir;
        volatile v3 suitcasePos;
        volatile REF suitcaseRef;
    };
    struct AlignMoveArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        sptr mode;
        v3 dir;
        v3 pos;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    typedef char check_agentcia_f185_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x328 && sizeof(struct PickupSuitcaseFrame) == 0x5C && sizeof(struct AlignMoveArgs) == 0x34 && sizeof(struct PickupItemArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct AgentCiaVars *vars = (const struct AgentCiaVars *)pSS->m_pScriptVariables;
    struct PickupSuitcaseFrame *frame = (struct PickupSuitcaseFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Agentcia_PickUpSuitcase_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_PickUpSuitcase_Children);
        pFrame->m_lExitFunctionIndex = 6;
    case 1: {
        volatile struct AlignMoveArgs *alignArgs;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        frame->suitcaseRef = vars->currentSuitcase;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(
            frame->suitcaseRef,
            (v3 *)&frame->suitcasePos,
            (v3 *)&frame->suitcaseDir);
        alignArgs = (volatile struct AlignMoveArgs *)pFrame->m_pNextVariables;
        frame->backOffset = 30.0f;
        frame->heightOffset = 45.0f;
        frame->suitcaseDir.y = 0.0f;
        frame->targetDir.x = -frame->suitcaseDir.z;
        frame->targetDir.y = frame->suitcaseDir.y;
        frame->targetDir.z = frame->suitcaseDir.x;
        frame->targetPos.x = frame->suitcasePos.x + (-frame->suitcaseDir.x * frame->backOffset);
        frame->targetPos.y = frame->suitcasePos.y - frame->heightOffset;
        frame->targetPos.z = frame->suitcasePos.z + (-frame->suitcaseDir.z * frame->backOffset);
        frame->targetDir.z = -frame->targetDir.z;
        frame->targetDir.x = -frame->targetDir.x;
        ((volatile s32 *)&alignArgs->pos)[0] = ((const volatile s32 *)&frame->targetPos)[0];
        ((volatile s32 *)&alignArgs->pos)[1] = ((const volatile s32 *)&frame->targetPos)[1];
        ((volatile s32 *)&alignArgs->pos)[2] = ((const volatile s32 *)&frame->targetPos)[2];
        ((volatile s32 *)&alignArgs->dir)[0] = ((const volatile s32 *)&frame->targetDir)[0];
        ((volatile s32 *)&alignArgs->dir)[1] = ((const volatile s32 *)&frame->targetDir)[1];
        ((volatile s32 *)&alignArgs->dir)[2] = ((const volatile s32 *)&frame->targetDir)[2];
        alignArgs->mode = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionAndFace_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile ScriptAnimationSegmentFrame *playback;
        frame->moveResult = ((const struct AlignMoveArgs *)pFrame->m_pNextVariables)->result;
        frame->pickupKeyFrame = ScriptImports.Zlink__Getmetakeyframenr(
            pSS->m_rThis, vars->pickupSuitcaseAnim, eMeta_PICKUP);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->pickupSuitcaseAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = (f32)frame->pickupKeyFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct PickupItemArgs *pickupArgs = (volatile struct PickupItemArgs *)pFrame->m_pNextVariables;
        pickupArgs->actor = pSS->m_rThis;
        pickupArgs->item = vars->currentSuitcase;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 4: {
        struct PickupItemArgs *pickupArgs = (struct PickupItemArgs *)pFrame->m_pNextVariables;
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pickupArgs;
        frame->flags.b0 = pickupArgs->result.b0;
        playback->clip = vars->pickupSuitcaseAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)frame->pickupKeyFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlayTalkingAnimation_Frame Alllevels_Human_PlayTalkingAnimation;
} M11_M11_Agentcia_PlayTalkingAnimation_Children;

f32 M11_M11_Agentcia_PlayTalkingAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_PlayTalkingAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_PlayTalkingAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) == pScriptVariables->briefcase) {
            next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            *(volatile s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayTalkingAnimation_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} M11_M11_Agentcia_PutDownSuitcase_Children;

f32 M11_M11_Agentcia_PutDownSuitcase(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 suitcaseFlags;
        s32 putDownFrame;
        f32 forwardOffset;
        f32 heightOffset;
        v3 direction;
        v3 position;
        REF suitcase;
        v3 suitcaseDirection;
        v3 suitcasePosition;
    } PutDownFrame;
    typedef struct {
        LocalVarEntry header;
        u8 transferred : 1;
        REF actor;
        REF item;
    } TransferItemArguments;
    enum { UpperBodySegment = 1,
        PlacedSuitcase = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PutDownFrame *putDown = (PutDownFrame *)pFrame;
    volatile PutDownFrame *live = (volatile PutDownFrame *)pFrame;
    const M11_M11_Agentcia_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    volatile ScriptAnimationSegmentFrame *playback;
    TransferItemArguments *transfer;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        allocated = SF.Alloc(sizeof(M11_M11_Agentcia_PutDownSuitcase_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_PutDownSuitcase_Children);
        pFrame->m_lExitFunctionIndex = 5;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &putDown->position, &putDown->direction);
        live->forwardOffset = 30.0f;
        live->heightOffset = 45.0f;
        live->direction.y = 0.0f;
        live->suitcaseDirection.x = live->direction.z;
        live->suitcaseDirection.y = live->direction.y;
        live->suitcaseDirection.z = -live->direction.x;
        live->suitcasePosition.x = live->position.x + live->direction.z * live->forwardOffset;
        live->suitcasePosition.y = live->position.y + live->heightOffset;
        live->suitcasePosition.z = live->position.z + -live->direction.x * live->forwardOffset;
        live->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->putDownClip, eMeta_PUT_DOWN);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->putDownClip;
        playback->mode = UpperBodySegment;
        playback->from = 0.0f;
        playback->to = (f32)live->putDownFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        transfer = (TransferItemArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = variables->currentSuitcase;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        putDown->suitcaseFlags = (putDown->suitcaseFlags & ~PlacedSuitcase) |
            ((volatile TransferItemArguments *)pFrame->m_pNextVariables)->transferred;
        live->suitcase = variables->currentSuitcase;
        ScriptImports.Zgeom__Setposdir(live->suitcase, &putDown->suitcasePosition, &putDown->suitcaseDirection);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->putDownClip;
        playback->mode = UpperBodySegment;
        playback->from = (f32)live->putDownFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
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

f32 M11_M11_Agentcia_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M11_M11_Agentcia_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Agentcia_root_enter_fc);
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

void M11_M11_Agentcia_StaticImports(ScriptState *pSS) {
}

void M11_M11_Agentcia_Initialize(void) {
}

f32 M11_M11_Agentcia_ChangeState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_M11_Agentcia_ChangeState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Agentcia_ChangeState_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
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
        *(sptr *)&pScriptVariables->idleState = (sptr)vframe->newState;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_PlaySeatedAnimation_Children;

f32 M11_M11_Agentcia_PlaySeatedAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 flagWord;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flagWord = (*(ScriptFlagWord *)&pScriptVariables->projectorFlags).signedWord;
        if (flagWord & 4) {
            (*(ScriptFlagWord *)&pScriptVariables->projectorFlags).signedWord = flagWord & ~4;
            next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            *(u16 *)&next->clip = (u16)Alllevels_Human_savedAnim_Sit_SitRelaxed;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
wait_before_seated_animation:
        pFrame->m_lFunctionIndex = 4;
        return 1.0f;
    case 2:
        *(sptr *)&((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        (*(ScriptFlagWord *)&pScriptVariables->projectorFlags).bits.b12 = 1;
        goto wait_before_seated_animation;
    case 4:
        if (pScriptVariables->cuddleResumeTime < ScriptImports.Engine__Gettime()) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_SeatedWaitForArrangerState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Agentcia_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Agentcia_UnpackStaticResources(ScriptState *pSS) {
}

f32 M11_M11_Agentcia_WaitForProjectorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->arrangerScript, MSG_evm11_agentinviproom, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Agentcia_WaitForProjectorState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeProjectorFlags[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags)];
        volatile u32 projectorFlags;
    } AgentciaProjectorVariables;
    enum {
        InProjectorRoom = 0x40,
        ProjectorReactionActive = 0x80,
        ProjectorReactionRequested = 0x400,
        ProjectorOn = 0x800
    };
    AgentciaProjectorVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }

    u32 flags = variables->projectorFlags;
    u32 activeFlags = flags | ProjectorOn;
    variables->projectorFlags = activeFlags;
    if ((activeFlags & (InProjectorRoom | ProjectorReactionActive)) == InProjectorRoom) {
        variables->projectorFlags = flags | ProjectorReactionRequested | ProjectorOn;
        ((volatile ScriptStateTransitionFrame *)frame)->target = &M11_M11_Agentcia_ProjectorAlertState;
        __ob_rt_call_state(pSS, frame, 13, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M11_M11_Agentcia_WaitForProjectorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_projectorturnedon:
        M11_M11_Agentcia_WaitForProjectorState_on_evm11_projectorturnedon(pSS, msg, pData);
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

f32 M11_M11_Agentcia_IgnoreReservationsState_enter(ScriptState *pSS) {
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

f32 M11_M11_Agentcia_SitDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
    M11_RunFollowUpAfterMove_Frame Alllevels_Basefunc_WaitForMovementToFinish;
} M11_M11_Agentcia_SitDownState_run_Children;

f32 M11_M11_Agentcia_SitDownState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, idleState)];
        const STATECONTROLLER *defaultState;
        u8 pad_02C[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, approachSource)];
        ScriptFlagWord ciaFlags;
        f32 nextCheckTime;
        u8 pad_2A8[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, arrangerScript) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, signalElevatorWaypoint)];
        REF arrangerRef;
        u8 pad_2CC[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, importedRef2DC) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, watchedVolume)];
        REF tableAnchor;
    };
    struct State24Frame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        SC_POINTER_TYPED_WORD(void *volatile) sitResult;
        volatile REF anchorRef;
        v3 anchorDir;
        v3 anchorPos;
    };
    struct MovePosArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        v3 targetPos;
    };
    struct PreSitArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct SitArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        s32 bodyPosition;
        s32 duration;
        REF anchor;
    };
    typedef char check_agentcia_s24_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x2E0 && sizeof(struct State24Frame) == 0x38 && sizeof(struct MovePosArgs) == 0x24 && sizeof(struct PreSitArgs) == 0x1C && sizeof(struct SitArgs) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct AgentCiaVars *vars = (struct AgentCiaVars *)pSS->m_pScriptVariables;
    struct State24Frame *frame = (struct State24Frame *)pFrame;
    u16 frameSize = sizeof(M11_M11_Agentcia_SitDownState_run_Children);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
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
        volatile struct MovePosArgs *moveArgs;
        frame->anchorRef = vars->tableAnchor;
        ScriptImports.Zgeom__Getposdir(frame->anchorRef, &frame->anchorPos, &frame->anchorDir);
        ScriptImports.Math__Vscalar(&frame->anchorDir, &frame->anchorDir, -130.0f);
        ScriptImports.Math__Vadd(&frame->anchorPos, &frame->anchorPos, &frame->anchorDir);
        moveArgs = (volatile struct MovePosArgs *)pFrame->m_pNextVariables;
        ((volatile s32 *)&moveArgs->targetPos)[0] = ((const volatile s32 *)&frame->anchorPos)[0];
        ((volatile s32 *)&moveArgs->targetPos)[1] = ((const volatile s32 *)&frame->anchorPos)[1];
        ((volatile s32 *)&moveArgs->targetPos)[2] = ((const volatile s32 *)&frame->anchorPos)[2];
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition));
        return SC_CONTINUE;
    }
    case 2:
        frame->flags.b0 = ((const struct MovePosArgs *)pFrame->m_pNextVariables)->result.b0;
        pFrame->m_lFunctionIndex = 3;
        return 3.0f;
    case 3:
        SF.SendScriptCommand(vars->arrangerRef, MSG_evm11_agentcuddle, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile struct PreSitArgs *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    case 5: {
        f32 now;
        volatile struct SitArgs *sitArgs;
        frame->sitResult = ((const struct PreSitArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        vars->defaultState = &M11_M11_Agentcia_SeatedWaitForArrangerState;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        vars->ciaFlags.bits.b2 = 1;
        now = ScriptImports.Engine__Gettime();
        sitArgs = (volatile struct SitArgs *)pFrame->m_pNextVariables;
        sitArgs->duration = 0;
        sitArgs->anchor = vars->tableAnchor;
        vars->nextCheckTime = now + 120.0f;
        sitArgs->bodyPosition = 0;
        sitArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_SitDownWithAnimations_fc);
        return SC_CONTINUE;
    }
    case 6:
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

f32 M11_M11_Agentcia_SeatedWaitForArrangerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Agentcia_SeatedWaitForArrangerState_on_evm11_arrangercommingbackforcuddle(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Agentcia_SitDownState;
    __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Agentcia_SeatedWaitForArrangerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_arrangercommingbackforcuddle:
        M11_M11_Agentcia_SeatedWaitForArrangerState_on_evm11_arrangercommingbackforcuddle(pSS, msg, pData);
        return;
    }
    M11_M11_Agentcia_WaitForProjectorState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
} M11_M11_Agentcia_SeatedWaitForArrangerState_run_Children;

f32 M11_M11_Agentcia_SeatedWaitForArrangerState_run(ScriptState *pSS) {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *next;
    LocalVarEntry *pFrame;
    volatile M11_M11_Agentcia_SeatedWaitForArrangerState_run_Frame *vframe;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next2;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *next3;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Agentcia_SeatedWaitForArrangerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_SeatedWaitForArrangerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_SeatedWaitForArrangerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next2->clip = (u16)Alllevels_Human_savedAnim_UpperBody_Grumble;
        *(volatile u8 *)&next2->mirror = *(volatile u8 *)&next2->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        vframe->count = ScriptImports.Zlist__Getcount(pScriptVariables->waypointList2);
    case 3:
    case 4:
    case 10:
check_timeout:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        vframe->nr = 0;
    case 6:
    case 9:
check_next_waypoint:
        if ((s8)vframe->nr < (s8)vframe->count) {
            next = (Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
            next->waypoint = ScriptImports.Zlist__Getref(pScriptVariables->waypointList2, (s32)(s8)vframe->nr);
            next3 = (Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
            *(volatile SC_POINTER_SLOT(s32) *)&next3->followUp = 0;
            *(volatile u8 *)&next3->callFlags = *(volatile u8 *)&next3->callFlags & 0xFE;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
            return SC_CONTINUE;
        }
        goto check_timeout;
    case 7:
        vframe->callResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
    case 8:
        vframe->nr = vframe->nr + 1;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto check_next_waypoint;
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

f32 M11_M11_Agentcia_FirstArrangerDialogueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M11_M11_Agentcia_SecondArrangerDialogueState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_FirstArrangerDialogueState_run_Children;

f32 M11_M11_Agentcia_FirstArrangerDialogueState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, arrangerScript)];
        REF arrangerRef;
    };
    struct State27Frame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    struct StandAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct DialogArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        const char *dialogPath;
        const char *speakerA;
        const char *speakerB;
        u32 partnerState;
    };
    typedef char check_agentcia_s27_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x2CC && sizeof(struct State27Frame) == 0x18 && sizeof(struct StandAnimArgs) == 0x1C && sizeof(struct DialogArgs) == 0x28)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct AgentCiaVars *vars = (const struct AgentCiaVars *)pSS->m_pScriptVariables;
    struct State27Frame *frame = (struct State27Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Agentcia_FirstArrangerDialogueState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_FirstArrangerDialogueState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (200.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->arrangerRef)) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_ExchangeWeaponState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)pFrame->m_pNextVariables;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 0.5f;
    case 4: {
        s8 messageData = 1;
        SF.SendScriptCommand(vars->arrangerRef, MSG_evm11_agentdialog, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 0.5f;
    case 6: {
        struct DialogArgs *dialogArgs = (struct DialogArgs *)pFrame->m_pNextVariables;
        struct DialogArgs *nextArgs;
        dialogArgs->dialogPath = "/M11/Dialogue/HellArrangerCIAGuy1/M11_HACIA1_";
        dialogArgs->partnerState = SF.FindScriptStateByRef(vars->arrangerRef, "alllevels.human");
        nextArgs = (struct DialogArgs *)pFrame->m_pNextVariables;
        nextArgs->speakerA = "CIAGuy";
        nextArgs->speakerB = "Arranger";
        nextArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 7:
        frame->flags.b0 = ((const struct DialogArgs *)pFrame->m_pNextVariables)->result.b0;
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

f32 M11_M11_Agentcia_SecondArrangerDialogueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M11_M11_Agentcia_ExchangeWeaponState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_SecondArrangerDialogueState_run_Children;

f32 M11_M11_Agentcia_SecondArrangerDialogueState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, arrangerScript)];
        REF arrangerRef;
    };
    struct State28Frame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    struct StandAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct DialogArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        const char *dialogPath;
        const char *speakerA;
        const char *speakerB;
        u32 partnerState;
    };
    typedef char check_agentcia_s28_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x2CC && sizeof(struct State28Frame) == 0x18 && sizeof(struct StandAnimArgs) == 0x1C && sizeof(struct DialogArgs) == 0x28)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct AgentCiaVars *vars = (const struct AgentCiaVars *)pSS->m_pScriptVariables;
    struct State28Frame *frame = (struct State28Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Agentcia_SecondArrangerDialogueState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_SecondArrangerDialogueState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (200.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->arrangerRef)) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_ExchangeWeaponState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)pFrame->m_pNextVariables;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 0.5f;
    case 4: {
        s8 messageData = 2;
        SF.SendScriptCommand(vars->arrangerRef, MSG_evm11_agentdialog, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 0.5f;
    case 6: {
        struct DialogArgs *dialogArgs = (struct DialogArgs *)pFrame->m_pNextVariables;
        struct DialogArgs *nextArgs;
        dialogArgs->dialogPath = "/M11/Dialogue/HellArrangerCIAGuy2/M11_HACIA2_";
        dialogArgs->partnerState = SF.FindScriptStateByRef(vars->arrangerRef, "alllevels.human");
        nextArgs = (struct DialogArgs *)pFrame->m_pNextVariables;
        nextArgs->speakerA = "CIAGuy";
        nextArgs->speakerB = "Arranger";
        nextArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 7:
        frame->flags.b0 = ((const struct DialogArgs *)pFrame->m_pNextVariables)->result.b0;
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

f32 M11_M11_Agentcia_SignalArrangerAndWaitState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M11_M11_Agentcia_SitDownState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_SignalArrangerAndWaitState_run_Children;

f32 M11_M11_Agentcia_SignalArrangerAndWaitState_run(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_SignalArrangerAndWaitState_run_Frame *frame;
    const volatile M11_M11_Agentcia_SignalArrangerAndWaitState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 resume2;
    M11_M11_Agentcia_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_SignalArrangerAndWaitState_run_Frame *)pFrame;
    vframe = (const volatile M11_M11_Agentcia_SignalArrangerAndWaitState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_SignalArrangerAndWaitState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_SignalArrangerAndWaitState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        messageData = 3;
        SF.SendScriptCommand(pScriptVariables->arrangerScript, MSG_evm11_agentdialog, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        frame->index = 0;
    case 3:
    case 6:
loop_check:
        if ((s8)vframe->index < 4) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 7:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_SitDownState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    case 5:
        frame->index = vframe->index + 1;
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

f32 M11_M11_Agentcia_StartRelaxedStandState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_StartRelaxedStandState_run_Children;

f32 M11_M11_Agentcia_StartRelaxedStandState_run(ScriptState *pSS) {
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags)];
        ScriptFlagWord ciaFlags;
    };
    struct StandAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_agentcia_s22_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x2A4 && sizeof(struct StandAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct AgentCiaVars *vars = (const struct AgentCiaVars *)pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Agentcia_StartRelaxedStandState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_StartRelaxedStandState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_StartAnimationSegment_Frame *standArgs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
    case 3:
    case 4:
    case 6:
        if (!vars->ciaFlags.bits.b1) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.1f;
        }
    case 7:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_FirstArrangerDialogueState;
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

f32 M11_M11_Agentcia_ExchangeWeaponState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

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

f32 M11_M11_Agentcia_ExchangeWeaponState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_ExchangeWeaponState_run_Children;

f32 M11_M11_Agentcia_ExchangeWeaponState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags)];
        ScriptFlagWord ciaFlags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, arrangerScript) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, cuddleResumeTime)];
        REF arrangerRef;
        u8 pad_2CC[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, importedRef2D4) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, watchedVolume)];
        REF weaponItem;
        u8 pad_2D8[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, importedRef2E4) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorWaypoint)];
        REF exchangeSpot;
        u8 pad_2E8[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, unknown2F8) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, waypoint2)];
        anim packSuitcaseAnim;
        u8 pad_2FA[6];
        anim unpackItemAnim;
        u8 pad_302[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, briefcase) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, clip3)];
        REF suitcaseItem;
        REF suitcaseOrigin;
    };
    struct State30Frame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15;
        volatile u16 startKeyFrame;
        volatile u16 putDownKeyFrame;
        u8 pad_1A[2];
        SC_POINTER_TYPED_WORD(void *volatile) moveResult;
    };
    struct MoveToPointArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PipCameraArgs {
        LocalVarEntry header;
        u32 mode;
        f32 duration;
        REF lookAt;
        REF subject;
        u32 slot;
    };
    struct DropItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    typedef char check_agentcia_s30_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x320 && sizeof(struct State30Frame) == 0x20 && sizeof(struct MoveToPointArgs) == 0x24 && sizeof(struct PipCameraArgs) == 0x28 && sizeof(struct DropItemArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct AgentCiaVars *vars = (struct AgentCiaVars *)pSS->m_pScriptVariables;
    struct State30Frame *frame = (struct State30Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Agentcia_ExchangeWeaponState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_ExchangeWeaponState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToPointArgs *moveArgs = (volatile struct MoveToPointArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->exchangeSpot;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile ScriptAnimationSegmentFrame *playback;
        frame->moveResult = ((const struct MoveToPointArgs *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->arrangerRef) < 200.0f) {
            volatile struct PipCameraArgs *pipArgs = (volatile struct PipCameraArgs *)pFrame->m_pNextVariables;
            pipArgs->subject = pSS->m_rThis;
            pipArgs->slot = 4;
            pipArgs->mode = 1;
            pipArgs->duration = 7.0f;
            pipArgs->lookAt = 0;
            __ob_rt_call_any(pSS, pFrame, 3, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        case 3:
            ScriptImports.Hm3Gui__Displaypipinfo("/M11/Info/ExchangeOfWeapon");
        }
        frame->putDownKeyFrame = (u16)ScriptImports.Zlink__Getmetakeyframenr(
            pSS->m_rThis, vars->packSuitcaseAnim, eMeta_PUT_DOWN);
        frame->startKeyFrame = (u16)ScriptImports.Zlink__Getmetakeyframenr(
            pSS->m_rThis, vars->packSuitcaseAnim, eMeta_START);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->packSuitcaseAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = (f32)(s16)frame->putDownKeyFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct DropItemArgs *dropArgs = (volatile struct DropItemArgs *)pFrame->m_pNextVariables;
        dropArgs->actor = pSS->m_rThis;
        dropArgs->item = vars->suitcaseItem;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile ScriptAnimationSegmentFrame *playback;
        frame->flags.b0 = ((const struct DropItemArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->ciaFlags.bits.b13 = 0;
        ScriptImports.Zgeom__Copyobjectposdir(vars->suitcaseItem, vars->suitcaseOrigin);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->packSuitcaseAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)(s16)frame->putDownKeyFrame;
        playback->to = (f32)(s16)frame->startKeyFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile ScriptAnimationSegmentFrame *playback;
        ScriptImports.Item__Showitem(vars->weaponItem);
        ScriptImports.Item__Playanimsegment(vars->suitcaseItem, vars->unpackItemAnim, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->packSuitcaseAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)(s16)frame->startKeyFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->arrangerRef) < 200.0f) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_SignalArrangerAndWaitState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 8:;
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Agentcia_SitDownState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 9:;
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

f32 M11_M11_Agentcia_ProjectorAlertState_enter(ScriptState *pSS) {
    volatile Alllevels_Perceptionconverter_StorePerception_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_StorePerception_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_StorePerception_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
        next->type = ePerceptionType_InterestPoint;
        next->level = eInterestlevel_Suspicious;
        next->target = 0;
        next->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->inProjectorAlert = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Agentcia_ProjectorAlertState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->inProjectorAlert = 0;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Agentcia_ProjectorAlertState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->projectorOn = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Agentcia_ProjectorAlertState;
    __ob_rt_call_state(pSS, stateFrame, 0xE, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    M11_M11_Agentcia_IsHitmanSuitAccepted_Frame M11_M11_Agentcia_IsHitmanSuitAccepted;
    M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_Frame M11_M11_Agentcia_SendHitmanPerceptionToListedScripts;
} M11_M11_Agentcia_ProjectorAlertState_on_objectvisible_Children;

void M11_M11_Agentcia_ProjectorAlertState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags)];
        ScriptFlagWord ciaFlags;
    };
    struct ActorEventData {
        REF actor;
    };
    struct CheckFlagArgs {
        LocalVarEntry header;
        union {
            u8 rawResult;
            FlagBits8 flags;
        } payload;
    };
    typedef char check_agentcia_090fa8_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x2A4 && sizeof(struct CheckFlagArgs) == 0x18)) ? 1 : -1];

    const struct AgentCiaVars *vars = (const struct AgentCiaVars *)pSS->m_pScriptVariables;
    const struct ActorEventData *eventData = (const struct ActorEventData *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(M11_M11_Agentcia_ProjectorAlertState_on_objectvisible_Children));
    volatile u8 checkResult;

    if (frame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, frame, 12, &M11_M11_Agentcia_IsHitmanSuitAccepted_fc);
    checkResult = ((const struct CheckFlagArgs *)frame)->payload.rawResult;
    if (eventData->actor == Alllevels_Perceptionconverter_savedHitman &&
        vars->ciaFlags.bits.b3 &&
        checkResult) {
        ((volatile struct CheckFlagArgs *)frame)->payload.flags.b0 = 1;
        __ob_rt_call(pSS, frame, 13, &M11_M11_Agentcia_SendHitmanPerceptionToListedScripts_fc);
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

void M11_M11_Agentcia_ProjectorAlertState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M11_M11_Agentcia_ProjectorAlertState_on_objectvisible(pSS, MSG_objectvisible, pData);
        return;
    case MSG_evm11_projectorturnedon:
        M11_M11_Agentcia_ProjectorAlertState_on_evm11_projectorturnedon(pSS, MSG_evm11_projectorturnedon, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    M11_M11_Agentcia_SendCommandToListedScripts_Frame M11_M11_Agentcia_SendCommandToListedScripts;
} M11_M11_Agentcia_ProjectorAlertState_run_Children;

f32 M11_M11_Agentcia_ProjectorAlertState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentCiaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, actorFlags)];
        u32 actorStateFlags;
        u8 pad_180[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, weaponType) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, seatIndex)];
        REF equippedWeapon;
        u8 pad_230[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, importedRef2E0) - SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, dropItem)];
        REF alertSpot;
    };
    struct State31Frame {
        LocalVarEntry header;
        s32 moveResult;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct MoveToPointArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        REF target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct DrawWeaponArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    typedef char check_agentcia_s31_layout[(sizeof(void *) != 4 || (sizeof(struct AgentCiaVars) == 0x2E4 && sizeof(struct State31Frame) == 0x18 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct MoveToPointArgs) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct AgentCiaVars *vars = (const struct AgentCiaVars *)pSS->m_pScriptVariables;
    M11_M11_Agentcia_ProjectorAlertState_run_Frame *frame = (M11_M11_Agentcia_ProjectorAlertState_run_Frame *)pFrame;
    u16 frameSize = sizeof(M11_M11_Agentcia_ProjectorAlertState_run_Children);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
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
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)animArgs;
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 1.5f;
    case 3: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *moveArgs = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        moveArgs->target = vars->alertSpot;
        moveArgs->followUp = NULL;
        moveArgs->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->moveResult = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        __ob_rt_call(pSS, pFrame, 5, &M11_M11_Agentcia_SendCommandToListedScripts_fc);
        return SC_CONTINUE;
    case 5:
        if (vars->equippedWeapon != 0 && !(vars->actorStateFlags & 0x10000000U)) {
            ((volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->waitForLinkAction = 1;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
    case 6: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)animArgs;
            vargs->clip = Alllevels_Human_savedAnim_AI_Point_Direction;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)animArgs;
            vargs->clip = Alllevels_Human_savedAnim_AI_Point_Direction;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)animArgs;
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)animArgs;
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M11_M11_Agentcia_WalkToProjectorSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_Variables *pScriptVariables;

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

void M11_M11_Agentcia_WalkToProjectorSpotState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeProjectorFlags[SC_MEMBER_OFFSET(M11_M11_Agentcia_Variables, projectorFlags)];
        volatile u32 projectorFlags;
    } AgentciaProjectorVariables;
    enum {
        InProjectorRoom = 0x40,
        ProjectorReactionActive = 0x80,
        ProjectorReactionRequested = 0x400,
        ProjectorOn = 0x800
    };
    AgentciaProjectorVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }

    u32 flags = variables->projectorFlags;
    u32 activeFlags = flags | ProjectorOn;
    variables->projectorFlags = activeFlags;
    if ((activeFlags & (InProjectorRoom | ProjectorReactionActive)) == InProjectorRoom) {
        variables->projectorFlags = flags | ProjectorReactionRequested | ProjectorOn;
        ((volatile ScriptStateTransitionFrame *)frame)->target = &M11_M11_Agentcia_ProjectorAlertState;
        __ob_rt_call_state(pSS, frame, 4, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M11_M11_Agentcia_WalkToProjectorSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_projectorturnedon:
        M11_M11_Agentcia_WalkToProjectorSpotState_on_evm11_projectorturnedon(pSS, msg, pData);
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
    ScriptStateTransitionFrame stateChange;
} M11_M11_Agentcia_WalkToProjectorSpotState_run_Children;

f32 M11_M11_Agentcia_WalkToProjectorSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Agentcia_WalkToProjectorSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M11_M11_Agentcia_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Agentcia_WalkToProjectorSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Agentcia_WalkToProjectorSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Agentcia_WalkToProjectorSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->projectorWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M11_M11_Agentcia_StartRelaxedStandState;
        frame->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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
