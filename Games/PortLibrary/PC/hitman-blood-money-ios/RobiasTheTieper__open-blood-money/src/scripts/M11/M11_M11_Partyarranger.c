#include "openblood/decompiled.h"
#include "M11_M11_Agentcia.h"
#include "payloads.h"
#include "Alllevels/Armed.h"
#include "module-support.h"

#define M11_M11_PARTYARRANGER_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        s32 arrangerFlags; \
        struct { \
            u8 : 1; \
            u8 agentArrived : 1; \
            u8 agentCuddling : 1; \
            u8 hitmanReported : 1; \
            u8 flag2A0_4 : 1; \
            u8 flag2A0_5 : 1; \
            u8 sitDownStarted : 1; \
            u8 pyroEffectsActive : 1; \
            u8 flag2A0_8 : 1; \
            u8 flag2A0_9 : 1; \
            u8 hitmanInProjectorRoom : 1; \
            u8 hitmanAtPyroShow : 1; \
            u8 hitmanInVipRoom : 1; \
            u8 flag2A0_13 : 1; \
            u8 projectorAlertActive : 1; \
            u8 propsDrawn : 1; \
            u8 flag2A0_16 : 1; \
            u8 flag2A0_17 : 1; \
            u8 flag2A0_18 : 1; \
            u8 projectorTurnedOn : 1; \
            u8 flag2A0_20 : 1; \
            u8 pyroValveFixed : 1; \
            u8 flag2A0_22 : 1; \
            u8 agentCuddleReceived : 1; \
            u8 flag2A0_24 : 1; \
            u8 : 7; \
        }; \
    }; \
    s32 unknown2A4; \
    s32 agentDialogLine; \
    s32 damageCount; \
    s32 metakeyframenr2; \
    s32 metakeyframenr3; \
    s32 metakeyframenr; \
    s32 metakeyframenr4; \
    u8 unknown2C0[4]; \
    s32 showReadyProgress; \
    u8 unknown2C8[32]; \
    f32 attackSpeed; \
    f32 agentCheckTime; \
    u8 unknown2F0[4]; \
    f32 attackMaxDist0; \
    f32 attackMaxDist1; \
    f32 attackMaxDist2; \
    f32 attackMaxDist3; \
    f32 attackMaxDist4; \
    f32 attackMaxDist5; \
    f32 attackMaxDist6; \
    u8 unknown310[4]; \
    f32 attackMinDist0; \
    f32 attackMinDist1; \
    f32 attackMinDist2; \
    f32 attackMinDist3; \
    f32 attackMinDist4; \
    f32 attackMinDist5; \
    f32 attackMinDist6; \
    u8 unknown330[4]; \
    f32 markerDistance; \
    f32 hitpoints; \
    REF randomPickList; \
    REF agentciaRef; \
    s32 requiredSuit; \
    REF importedRef348; \
    REF importedRef34C; \
    REF showController; \
    REF pyroScript; \
    REF showGoToSeeList; \
    REF importedRef35C; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    afterShowPrepareState; \
    REF importedRef364; \
    REF importedRef368; \
    REF importedRef36C; \
    s32 geomRef; \
    REF leftPropItem; \
    REF rightPropItem; \
    REF combinedPropItem; \
    s32 entryArea; \
    REF usePoint; \
    REF importedRef388; \
    REF importedRef38C; \
    REF approachTarget; \
    s32 resourceId; \
    const STATECONTROLLER *returnState3; \
    const STATECONTROLLER *attack01State; \
    const STATECONTROLLER *approachAndAttack2State; \
    const STATECONTROLLER *approachAndAttack3State; \
    const STATECONTROLLER *comboFirstStrikeState; \
    const STATECONTROLLER *comboFullAnimationState; \
    const STATECONTROLLER *comboBlendOutState; \
    const STATECONTROLLER *attackState6; \
    uptr unknown3B8; \
    const STATECONTROLLER *returnState2; \
    u32 agentciaScript; \
    u16 attack01Anim; \
    anim attack2; \
    anim attack3; \
    anim attackIdle; \
    u16 comboAnim; \
    u16 combo02Anim; \
    anim cuddleAnim; \
    anim cuddleStartAnim; \
    anim drawPropsAnim; \
    u16 pyroFireballLeftAnim; \
    u16 pyroFireballRightAnim; \
    anim pyroHappyAnim; \
    anim pyroOnFireAnim; \
    anim pyroWaitAnim; \
    anim pyro360Anim; \
    u16 pyroStartAnim; \
    u16 pyroRaiseHellAnim; \
    anim sitDownFrontAnim; \
    u16 standTalkAnim; \
    anim sweepLAnim; \
    anim sweepRAnim; \
    anim activeAnim; \
    REF allowedDisguises; \
    REF listedScripts; \
    REF sceneMarker;

typedef struct {
    M11_M11_PARTYARRANGER_VARIABLES
} M11_M11_Partyarranger_Variables;
typedef char check_m11_m11_partyarranger_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_Variables) == 0x3fc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    u8 callResult;
    u8 unknown19[3];
    f32 distancetoobject;
    ScriptArgumentWord moveResult;
} M11_M11_Partyarranger_ApproachAndFaceTarget_Frame;
typedef char check_m11_m11_partyarranger_approachandfacetarget_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ApproachAndFaceTarget_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 reactionFlags;
    u8 flags;
    u8 unknown16;
    u8 unknown17;
} M11_M11_Partyarranger_IsHitmanSuitAccepted_Frame;
typedef char check_m11_m11_partyarranger_ishitmansuitaccepted_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_IsHitmanSuitAccepted_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptBool found;
    u8 disguiseIndex;
    u8 unknown16;
    u8 unknown17;
} M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame;
typedef char check_m11_m11_partyarranger_iswearingalloweddisguise_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF hitman;
    u8 unknown18[24];
} M11_M11_Partyarranger_MoveSceneMarkerToHitman_Frame;
typedef char check_m11_m11_partyarranger_movescenemarkertohitman_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_MoveSceneMarkerToHitman_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 unknown14;
    REF hitman;
    u8 unknown1C[24];
    f32 x;
    f32 y;
    f32 z;
    u8 unknown40[12];
} M11_M11_Partyarranger_OffsetSceneMarkerFromHitman_Frame;
typedef char check_m11_m11_partyarranger_offsetscenemarkerfromhitman_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_OffsetSceneMarkerFromHitman_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 endFrame;
    s32 blendInFrames;
    s32 blendOutFrames;
    f32 reach;
    anim clip;
    u8 unknown26[2];
    v3 unknown28;
    v3 unknown34;
    REF targetRef;
    u8 unknown44[24];
} M11_M11_Partyarranger_PlayApproachAnimation_Frame;
typedef char check_m11_m11_partyarranger_playapproachanimation_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlayApproachAnimation_Frame) == 0x5c) ? 1 : -1];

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
    s32 cueId;
} M11_M11_Partyarranger_PlayFireballLeftPyro_Frame;
typedef char check_m11_m11_partyarranger_playfireballleftpyro_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlayFireballLeftPyro_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_PlayFireballRightPyro_Frame;
typedef char check_m11_m11_partyarranger_playfireballrightpyro_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlayFireballRightPyro_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_PlayPyro360_Frame;
typedef char check_m11_m11_partyarranger_playpyro360_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlayPyro360_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_PlayPyroStart_Frame;
typedef char check_m11_m11_partyarranger_playpyrostart_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlayPyroStart_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_PlayRaiseHellPyro_Frame;
typedef char check_m11_m11_partyarranger_playraisehellpyro_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlayRaiseHellPyro_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_PlayRaiseHellPyroAlternate_Frame;
typedef char check_m11_m11_partyarranger_playraisehellpyroalternate_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlayRaiseHellPyroAlternate_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 messageData;
} M11_M11_Partyarranger_PlayRaiseHellPyroEarly_Frame;
typedef char check_m11_m11_partyarranger_playraisehellpyroearly_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlayRaiseHellPyroEarly_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_PlaySweepLeftPyro_Frame;
typedef char check_m11_m11_partyarranger_playsweepleftpyro_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlaySweepLeftPyro_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 reactionFlags;
    u8 unknown15[3];
} M11_M11_Partyarranger_ReportHitmanPerception_Frame;
typedef char check_m11_m11_partyarranger_reporthitmanperception_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ReportHitmanPerception_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 count;
    u8 unknown16[2];
    u32 ref;
} M11_M11_Partyarranger_SendCommandToListedScripts_Frame;
typedef char check_m11_m11_partyarranger_sendcommandtolistedscripts_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_SendCommandToListedScripts_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[3];
    u32 ref;
    u32 showGoToSeeList;
} M11_M11_Partyarranger_SendShowGoToSeeToListed_Frame;
typedef char check_m11_m11_partyarranger_sendshowgotoseetolisted_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_SendShowGoToSeeToListed_Frame) == 0x20) ? 1 : -1];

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
    u8 guestIndex;
    u8 unknown19[3];
    REF currentGuest;
    REF guestList;
} M11_M11_Partyarranger_StartGuestsClapping_Frame;
typedef char check_m11_m11_partyarranger_startguestsclapping_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_StartGuestsClapping_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 duration;
    f32 waitUntil;
} M11_M11_Partyarranger_WaitSeconds_Frame;
typedef char check_m11_m11_partyarranger_waitseconds_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_WaitSeconds_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 attachResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 attachResultPad;
    u8 unknown16;
    u8 unknown17;
} M11_M11_Partyarranger_root_enter_Frame;
typedef char check_m11_m11_partyarranger_root_enter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partyarranger_ComboFullAnimationState_run_Frame;
typedef char check_m11_m11_partyarranger_combofullanimationstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ComboFullAnimationState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partyarranger_ComboBlendOutState_run_Frame;
typedef char check_m11_m11_partyarranger_comboblendoutstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ComboBlendOutState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partyarranger_SecondComboState_run_Frame;
typedef char check_m11_m11_partyarranger_secondcombostate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_SecondComboState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partyarranger_TurnToDeadHitmanState_run_Frame;
typedef char check_m11_m11_partyarranger_turntodeadhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_TurnToDeadHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
    u32 usePointRef;
    v3 direction;
    s32 destinationX;
    u32 destinationY;
    s32 destinationZ;
} M11_M11_Partyarranger_SitDownWithAgentState_run_Frame;
typedef char check_m11_m11_partyarranger_sitdownwithagentstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_SitDownWithAgentState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15[3];
    u32 rndref;
    s32 callResult;
    u32 randomPickList;
} M11_M11_Partyarranger_WalkRandomWaypointsState_run_Frame;
typedef char check_m11_m11_partyarranger_walkrandomwaypointsstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_WalkRandomWaypointsState_run_Frame) == 0x24) ? 1 : -1];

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
    REF stageAnchor;
    v3 unknown1C;
    f32 x;
    f32 y;
    f32 z;
    u8 unknown34[12];
} M11_M11_Partyarranger_PyroAccidentState_run_Frame;
typedef char check_m11_m11_partyarranger_pyroaccidentstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PyroAccidentState_run_Frame) == 0x40) ? 1 : -1];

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
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 leftMoveResult;
    s32 rightMoveResult;
    s32 centerReturnResult;
    SC_POINTER_TYPED_WORD(void *)centerEntryResult;
} M11_M11_Partyarranger_PyroShowState_run_Frame;
typedef char check_m11_m11_partyarranger_pyroshowstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PyroShowState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M11_M11_Partyarranger_PrepareShowState_run_Frame;
typedef char check_m11_m11_partyarranger_prepareshowstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PrepareShowState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M11_M11_Partyarranger_ApproachTargetState_run_Frame;
typedef char check_m11_m11_partyarranger_approachtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ApproachTargetState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 moveResult;
} M11_M11_Partyarranger_TalkToCiaAgentState_run_Frame;
typedef char check_m11_m11_partyarranger_talktociaagentstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_TalkToCiaAgentState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M11_M11_Partyarranger_ProjectorAlertState_run_Frame;
typedef char check_m11_m11_partyarranger_projectoralertstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ProjectorAlertState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_DrawPropsState_F187_Frame;
typedef char check_m11_m11_partyarranger_drawpropsstate_f187_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_DrawPropsState_F187_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_DrawPropsState_F188_Frame;
typedef char check_m11_m11_partyarranger_drawpropsstate_f188_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_DrawPropsState_F188_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_DrawPropsState_F189_Frame;
typedef char check_m11_m11_partyarranger_drawpropsstate_f189_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_DrawPropsState_F189_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_DrawPropsState_F190_Frame;
typedef char check_m11_m11_partyarranger_drawpropsstate_f190_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_DrawPropsState_F190_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 messageData;
} M11_M11_Partyarranger_DrawPropsState_F191_Frame;
typedef char check_m11_m11_partyarranger_drawpropsstate_f191_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_DrawPropsState_F191_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 cueId;
} M11_M11_Partyarranger_DrawPropsState_F192_Frame;
typedef char check_m11_m11_partyarranger_drawpropsstate_f192_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_DrawPropsState_F192_Frame) == 0x18) ? 1 : -1];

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
    s32 cueId;
} M11_M11_Partyarranger_DrawPropsState_F193_Frame;
typedef char check_m11_m11_partyarranger_drawpropsstate_f193_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_DrawPropsState_F193_Frame) == 0x1c) ? 1 : -1];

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
} M11_M11_Partyarranger_DrawPropsState_run_Frame;
typedef char check_m11_m11_partyarranger_drawpropsstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_DrawPropsState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim clip;
    u8 unknown16[2];
    u8 unknown18[48];
} M11_M11_Partyarranger_BackStepState_F194_Frame;
typedef char check_m11_m11_partyarranger_backstepstate_f194_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_BackStepState_F194_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distToHitman;
    f32 distToAnchor;
    u8 unknown1C[24];
    REF targetRef;
    f32 x;
    f32 y;
    f32 z;
    u8 unknown44[24];
    f32 x2;
    f32 y2;
    f32 z2;
    u8 unknown68[24];
} M11_M11_Partyarranger_BackStepState_F196_Frame;
typedef char check_m11_m11_partyarranger_backstepstate_f196_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_BackStepState_F196_Frame) == 0x80) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 stepsRemaining;
    u8 unknown15;
    s16 endFrame;
    f32 randomFrame;
    u8 unknown1C[36];
    f32 x;
    f32 y;
    f32 z;
} M11_M11_Partyarranger_BackStepState_run_Frame;
typedef char check_m11_m11_partyarranger_backstepstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_BackStepState_run_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partyarranger_Attack01State_run_Frame;
typedef char check_m11_m11_partyarranger_attack01state_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_Attack01State_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 reachedHitman : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M11_M11_Partyarranger_ApproachAndAttack2State_run_Frame;
typedef char check_m11_m11_partyarranger_approachandattack2state_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ApproachAndAttack2State_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 reachedHitman : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M11_M11_Partyarranger_ApproachAndAttack3State_run_Frame;
typedef char check_m11_m11_partyarranger_approachandattack3state_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ApproachAndAttack3State_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partyarranger_ComboFirstStrikeState_run_Frame;
typedef char check_m11_m11_partyarranger_combofirststrikestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ComboFirstStrikeState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SpeakSeeBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PressButton_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_BeforeItemPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandlePickedUpProjectileWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayRandomSpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetScriptPriority_fc;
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
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
extern anim Alllevels_Human_savedAnim_AI_Point_Direction;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern anim Alllevels_Human_savedAnim_Movement_Walk_Backwards;
extern anim Alllevels_Human_savedAnim_Talk_Listen_Listen_02;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M11_M11_Partyarranger_IsHitmanSuitAccepted_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SendCommandToListedScripts_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_DrawPropsState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_InitializeState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_InitializeState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_BackStepState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ReportHitmanAsDangerous_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_Attack01State_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_Attack01State;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachAndAttack2State_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_ApproachAndAttack2State;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachAndAttack3State_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_ApproachAndAttack3State;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_AttackIdleState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_AttackIdleState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ComboFirstStrikeState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_ComboFirstStrikeState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ComboFullAnimationState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_ComboFullAnimationState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ComboBlendOutState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_ComboBlendOutState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SecondComboState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_SecondComboState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_TurnToDeadHitmanState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_TurnToDeadHitmanState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_CombatState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_CombatState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_F197_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ChooseAttackState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_ChooseAttackState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_OffsetSceneMarkerFromHitman_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_F195_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_CombatState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_CombatState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_F194_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_MoveSceneMarkerToHitman_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayApproachAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_F196_fc;
const STATECONTROLLER M11_M11_Partyarranger_InitializeState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SitDownIgnoreReservationsState_enter_fc;
const STATECONTROLLER M11_M11_Partyarranger_SitDownIgnoreReservationsState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SitDownWithAgentState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SitDownWithAgentState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_SitDownWithAgentState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ReportHitmanPerception_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_IsWearingAllowedDisguise_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_EnterIdle_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_OnStandUp_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WalkRandomWaypointsState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WalkRandomWaypointsState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_WalkRandomWaypointsState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRelaxedStandAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRandomTalkGesture_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayTalkingAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F189_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PyroAccidentState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PyroAccidentState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_PyroAccidentState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PyroHappyEndState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_PyroHappyEndState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PyroShowState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_PyroShowState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_state18_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRaiseHellPyro_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayPyro360_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRaiseHellPyroAlternate_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F192_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayFireballRightPyro_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F193_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayFireballLeftPyro_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayPyroStart_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F188_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F190_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlaySweepLeftPyro_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F187_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRaiseHellPyroEarly_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F191_fc;
const STATECONTROLLER M11_M11_Partyarranger_state18;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PrepareShowState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PrepareShowState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_PrepareShowState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_root_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_root;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_StartGuestsClapping_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SendShowGoToSeeToListed_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitSeconds_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_F184_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_MeetHitmanDialogState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_MeetHitmanDialogState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachTargetState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachTargetState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachTargetState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_ApproachTargetState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_TalkToCiaAgentState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_TalkToCiaAgentState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_TalkToCiaAgentState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ProjectorAlertState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ProjectorAlertState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ProjectorAlertState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_ProjectorAlertState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitForShowWhileWatchingHitman_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitForShowReadyState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitForShowReadyState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitForShowReadyState_run_fc;
const STATECONTROLLER M11_M11_Partyarranger_WaitForShowReadyState;
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachAndFaceTarget_fc;
f32 M11_M11_Partyarranger_IsHitmanSuitAccepted(ScriptState *pSS);
f32 M11_M11_Partyarranger_SendCommandToListedScripts(ScriptState *pSS);
f32 M11_M11_Partyarranger_DrawPropsState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_InitializeState_enter(ScriptState *pSS);
f32 M11_M11_Partyarranger_InitializeState_destroy(ScriptState *pSS);
f32 M11_M11_Partyarranger_BackStepState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ReportHitmanAsDangerous(ScriptState *pSS);
f32 M11_M11_Partyarranger_Attack01State_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ApproachAndAttack2State_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ApproachAndAttack3State_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_AttackIdleState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ComboFirstStrikeState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ComboFullAnimationState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ComboBlendOutState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_SecondComboState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_TurnToDeadHitmanState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_CombatState_enter(ScriptState *pSS);
f32 M11_M11_Partyarranger_CombatState_destroy(ScriptState *pSS);
f32 M11_M11_Partyarranger_BackStepState_F197(ScriptState *pSS);
f32 M11_M11_Partyarranger_ChooseAttackState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_OffsetSceneMarkerFromHitman(ScriptState *pSS);
f32 M11_M11_Partyarranger_BackStepState_F195(ScriptState *pSS);
void M11_M11_Partyarranger_BackStepState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_BackStepState_on_evm11_hitmanviproomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_BackStepState_on_hitmanisdead(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_BackStepState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_BackStepState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_CombatState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_BackStepState_F194(ScriptState *pSS);
f32 M11_M11_Partyarranger_MoveSceneMarkerToHitman(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayApproachAnimation(ScriptState *pSS);
f32 M11_M11_Partyarranger_BackStepState_F196(ScriptState *pSS);
f32 M11_M11_Partyarranger_SitDownIgnoreReservationsState_enter(ScriptState *pSS);
f32 M11_M11_Partyarranger_SitDownWithAgentState_enter(ScriptState *pSS);
void M11_M11_Partyarranger_SitDownWithAgentState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_SitDownWithAgentState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_SitDownWithAgentState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ReportHitmanPerception(ScriptState *pSS);
f32 M11_M11_Partyarranger_root_enter(ScriptState *pSS);
f32 M11_M11_Partyarranger_IsWearingAllowedDisguise(ScriptState *pSS);
void M11_M11_Partyarranger_Imports(ScriptState *pSS);
void M11_M11_Partyarranger_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11hminpyroshow(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11hmoutpyroshow(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_agentarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_agentcuddle(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_agentdialog(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_agentinviproom(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_hitmaninprojectorroomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_hitmaninprojectorroomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_hitmanviproomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_hitmanviproomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_projectorturnedoff(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_pyrodone(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_evm11_pyrovalvefixed(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_ev_m11pyroeffectsactive(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_pausescript(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_on_unpausescript(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_EnterIdle(ScriptState *pSS);
f32 M11_M11_Partyarranger_OnStandUp(ScriptState *pSS);
void M11_M11_Partyarranger_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_WalkRandomWaypointsState_enter(ScriptState *pSS);
void M11_M11_Partyarranger_WalkRandomWaypointsState_on_evm11_agentarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_WalkRandomWaypointsState_on_evm11_hitmanviproomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_WalkRandomWaypointsState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_WalkRandomWaypointsState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayRelaxedStandAnimation(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayRandomTalkGesture(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayTalkingAnimation(ScriptState *pSS);
f32 M11_M11_Partyarranger_DrawPropsState_F189(ScriptState *pSS);
f32 M11_M11_Partyarranger_PyroAccidentState_enter(ScriptState *pSS);
void M11_M11_Partyarranger_PyroAccidentState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_PyroAccidentState_on_evm11hminpyroshow(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_PyroAccidentState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_PyroAccidentState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_PyroAccidentState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_PyroHappyEndState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_PyroShowState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_state18_destroy(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayRaiseHellPyro(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayPyro360(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayRaiseHellPyroAlternate(ScriptState *pSS);
f32 M11_M11_Partyarranger_DrawPropsState_F192(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayFireballRightPyro(ScriptState *pSS);
f32 M11_M11_Partyarranger_DrawPropsState_F193(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayFireballLeftPyro(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayPyroStart(ScriptState *pSS);
f32 M11_M11_Partyarranger_DrawPropsState_F188(ScriptState *pSS);
f32 M11_M11_Partyarranger_DrawPropsState_F190(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlaySweepLeftPyro(ScriptState *pSS);
f32 M11_M11_Partyarranger_DrawPropsState_F187(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlayRaiseHellPyroEarly(ScriptState *pSS);
f32 M11_M11_Partyarranger_DrawPropsState_F191(ScriptState *pSS);
f32 M11_M11_Partyarranger_PrepareShowState_enter(ScriptState *pSS);
f32 M11_M11_Partyarranger_PrepareShowState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_root_run(ScriptState *pSS);
void M11_M11_Partyarranger_StaticImports(ScriptState *pSS);
void M11_M11_Partyarranger_Initialize(void);
f32 M11_M11_Partyarranger_StartGuestsClapping(ScriptState *pSS);
f32 M11_M11_Partyarranger_SendShowGoToSeeToListed(ScriptState *pSS);
f32 M11_M11_Partyarranger_PlaySeatedAnimation(ScriptState *pSS);
f32 M11_M11_Partyarranger_WaitSeconds(ScriptState *pSS);
f32 M11_M11_Partyarranger_F184(ScriptState *pSS);
f32 M11_M11_Partyarranger_MeetHitmanDialogState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ApproachTargetState_enter(ScriptState *pSS);
f32 M11_M11_Partyarranger_ApproachTargetState_destroy(ScriptState *pSS);
void M11_M11_Partyarranger_ApproachTargetState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_ApproachTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_ApproachTargetState_run(ScriptState *pSS);
void M11_M11_Partyarranger_UnpackResources(ScriptState *pSS);
void M11_M11_Partyarranger_UnpackStaticResources(ScriptState *pSS);
f32 M11_M11_Partyarranger_TalkToCiaAgentState_enter(ScriptState *pSS);
void M11_M11_Partyarranger_TalkToCiaAgentState_on_evm11_agentcuddle(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_TalkToCiaAgentState_on_evm11_agentdialog(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_TalkToCiaAgentState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_TalkToCiaAgentState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_TalkToCiaAgentState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ProjectorAlertState_enter(ScriptState *pSS);
f32 M11_M11_Partyarranger_ProjectorAlertState_destroy(ScriptState *pSS);
void M11_M11_Partyarranger_ProjectorAlertState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_ProjectorAlertState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_ProjectorAlertState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_ProjectorAlertState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_WaitForShowWhileWatchingHitman(ScriptState *pSS);
f32 M11_M11_Partyarranger_WaitForShowReadyState_enter(ScriptState *pSS);
f32 M11_M11_Partyarranger_WaitForShowReadyState_destroy(ScriptState *pSS);
void M11_M11_Partyarranger_WaitForShowReadyState_on_evm11_agentinviproom(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_WaitForShowReadyState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partyarranger_WaitForShowReadyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partyarranger_WaitForShowReadyState_run(ScriptState *pSS);
f32 M11_M11_Partyarranger_ApproachAndFaceTarget(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Partyarranger_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M11_M11_Partyarranger_EnterIdle_fc,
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
    &M11_M11_Partyarranger_PlayTalkingAnimation_fc,
    &M11_M11_Partyarranger_PlayRandomTalkGesture_fc,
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
    &M11_M11_Partyarranger_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M11_M11_Partyarranger_OnStandUp_fc,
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
    &M11_M11_Partyarranger_PlayRelaxedStandAnimation_fc,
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
    &M11_M11_Partyarranger_StartGuestsClapping_fc,
    &M11_M11_Partyarranger_F184_fc,
    &M11_M11_Partyarranger_SendCommandToListedScripts_fc,
    &M11_M11_Partyarranger_IsWearingAllowedDisguise_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_WalkToLocation = 20,
    VSlot_RunToLocation = 26,
    VSlot_CopyActorToReference = 50
};
static const FUNCTIONCONTROLLER *const M11_M11_Partyarranger_DrawPropsState_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M11_M11_Partyarranger_EnterIdle_fc,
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
    &M11_M11_Partyarranger_PlayTalkingAnimation_fc,
    &M11_M11_Partyarranger_PlayRandomTalkGesture_fc,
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
    &M11_M11_Partyarranger_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M11_M11_Partyarranger_OnStandUp_fc,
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
    &M11_M11_Partyarranger_PlayRelaxedStandAnimation_fc,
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
    &M11_M11_Partyarranger_StartGuestsClapping_fc,
    &M11_M11_Partyarranger_F184_fc,
    &M11_M11_Partyarranger_SendCommandToListedScripts_fc,
    &M11_M11_Partyarranger_IsWearingAllowedDisguise_fc,
    &M11_M11_Partyarranger_DrawPropsState_F187_fc,
    &M11_M11_Partyarranger_DrawPropsState_F188_fc,
    &M11_M11_Partyarranger_DrawPropsState_F189_fc,
    &M11_M11_Partyarranger_DrawPropsState_F190_fc,
    &M11_M11_Partyarranger_DrawPropsState_F191_fc,
    &M11_M11_Partyarranger_DrawPropsState_F192_fc,
    &M11_M11_Partyarranger_DrawPropsState_F193_fc,
};
static const FUNCTIONCONTROLLER *const M11_M11_Partyarranger_BackStepState_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M11_M11_Partyarranger_EnterIdle_fc,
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
    &M11_M11_Partyarranger_PlayTalkingAnimation_fc,
    &M11_M11_Partyarranger_PlayRandomTalkGesture_fc,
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
    &M11_M11_Partyarranger_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M11_M11_Partyarranger_OnStandUp_fc,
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
    &M11_M11_Partyarranger_PlayRelaxedStandAnimation_fc,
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
    &M11_M11_Partyarranger_StartGuestsClapping_fc,
    &M11_M11_Partyarranger_F184_fc,
    &M11_M11_Partyarranger_SendCommandToListedScripts_fc,
    &M11_M11_Partyarranger_IsWearingAllowedDisguise_fc,
    &M11_M11_Partyarranger_DrawPropsState_F187_fc,
    &M11_M11_Partyarranger_DrawPropsState_F188_fc,
    &M11_M11_Partyarranger_DrawPropsState_F189_fc,
    &M11_M11_Partyarranger_DrawPropsState_F190_fc,
    &M11_M11_Partyarranger_DrawPropsState_F191_fc,
    &M11_M11_Partyarranger_DrawPropsState_F192_fc,
    &M11_M11_Partyarranger_DrawPropsState_F193_fc,
    &M11_M11_Partyarranger_BackStepState_F194_fc,
    &M11_M11_Partyarranger_BackStepState_F195_fc,
    &M11_M11_Partyarranger_BackStepState_F196_fc,
    &M11_M11_Partyarranger_BackStepState_F197_fc,
    &SuspendState_run_fc,
    &M11_M11_Partyarranger_InitializeState_enter_fc,
    &M11_M11_Partyarranger_InitializeState_destroy_fc,
};
static const STATECONTROLLER *const M11_M11_Partyarranger_virtual_states[] = {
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
    &M11_M11_Partyarranger_WalkRandomWaypointsState,
    &M11_M11_Partyarranger_ApproachTargetState,
    &M11_M11_Partyarranger_TalkToCiaAgentState,
    &M11_M11_Partyarranger_InitializeState,
};
const FUNCTIONCONTROLLER M11_M11_Partyarranger_IsHitmanSuitAccepted_fc = { M11_M11_Partyarranger_IsHitmanSuitAccepted, sizeof(M11_M11_Partyarranger_IsHitmanSuitAccepted_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_IsHitmanSuitAccepted_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SendCommandToListedScripts_fc = { M11_M11_Partyarranger_SendCommandToListedScripts, sizeof(M11_M11_Partyarranger_SendCommandToListedScripts_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_SendCommandToListedScripts_Frame, nr), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_run_fc = { M11_M11_Partyarranger_DrawPropsState_run, sizeof(M11_M11_Partyarranger_DrawPropsState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_DrawPropsState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_InitializeState_enter_fc = { M11_M11_Partyarranger_InitializeState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_InitializeState_destroy_fc = { M11_M11_Partyarranger_InitializeState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_run_fc = { M11_M11_Partyarranger_BackStepState_run, sizeof(M11_M11_Partyarranger_BackStepState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_BackStepState_run_Frame, stepsRemaining), 0 };
typedef struct {
    LocalVarEntry header;
    ZSC_EVENT report;
    ePerceptionType type;
    f32 unknown20;
    u8 unknown24[12];
    REF unknown30;
    eInterestlevel level;
    ScriptReference dress;
    f32 time;
    ePerceptionInfo info;
} M11_M11_Partyarranger_ReportHitmanAsDangerous_Frame;
typedef char check_m11_m11_partyarranger_reporthitmanasdangerous_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ReportHitmanAsDangerous_Frame) == 0x44) ? 1 : -1];
static unsigned short M11_M11_Partyarranger_ReportHitmanAsDangerous_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M11_M11_Partyarranger_ReportHitmanAsDangerous_Frame, report), SC_MEMBER_END(M11_M11_Partyarranger_ReportHitmanAsDangerous_Frame, report.pData), FIXUP_END };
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
    s32 randomDist;
    f32 distToHitman;
    f32 randomPick;
    const STATECONTROLLER *chosenState;
} M11_M11_Partyarranger_ChooseAttackState_run_Frame;
typedef char check_m11_m11_partyarranger_chooseattackstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_ChooseAttackState_run_Frame) == 0x28) ? 1 : -1];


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
    f32 deadline;
} M11_M11_Partyarranger_WaitForShowWhileWatchingHitman_Frame;
typedef char check_m11_m11_partyarranger_waitforshowwhilewatchinghitman_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_WaitForShowWhileWatchingHitman_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopIndex;
    u8 unknown15[2];
    u8 unknown17[1];
} M11_M11_Partyarranger_PlaySeatedAnimation_Frame;
typedef char check_m11_m11_partyarranger_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PlaySeatedAnimation_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER M11_M11_Partyarranger_ReportHitmanAsDangerous_fc = { M11_M11_Partyarranger_ReportHitmanAsDangerous, sizeof(M11_M11_Partyarranger_ReportHitmanAsDangerous_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ReportHitmanAsDangerous_Frame, report), M11_M11_Partyarranger_ReportHitmanAsDangerous_fc_strings };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_Attack01State_run_fc = { M11_M11_Partyarranger_Attack01State_run, sizeof(M11_M11_Partyarranger_Attack01State_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_Attack01State_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachAndAttack2State_run_fc = { M11_M11_Partyarranger_ApproachAndAttack2State_run, sizeof(M11_M11_Partyarranger_ApproachAndAttack2State_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ApproachAndAttack2State_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachAndAttack3State_run_fc = { M11_M11_Partyarranger_ApproachAndAttack3State_run, sizeof(M11_M11_Partyarranger_ApproachAndAttack3State_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ApproachAndAttack3State_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_AttackIdleState_run_fc = { M11_M11_Partyarranger_AttackIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ComboFirstStrikeState_run_fc = { M11_M11_Partyarranger_ComboFirstStrikeState_run, sizeof(M11_M11_Partyarranger_ComboFirstStrikeState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ComboFirstStrikeState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ComboFullAnimationState_run_fc = { M11_M11_Partyarranger_ComboFullAnimationState_run, sizeof(M11_M11_Partyarranger_ComboFullAnimationState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ComboFullAnimationState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ComboBlendOutState_run_fc = { M11_M11_Partyarranger_ComboBlendOutState_run, sizeof(M11_M11_Partyarranger_ComboBlendOutState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ComboBlendOutState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SecondComboState_run_fc = { M11_M11_Partyarranger_SecondComboState_run, sizeof(M11_M11_Partyarranger_SecondComboState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_SecondComboState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_TurnToDeadHitmanState_run_fc = { M11_M11_Partyarranger_TurnToDeadHitmanState_run, sizeof(M11_M11_Partyarranger_TurnToDeadHitmanState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_TurnToDeadHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_CombatState_enter_fc = { M11_M11_Partyarranger_CombatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_CombatState_destroy_fc = { M11_M11_Partyarranger_CombatState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_F197_fc = { M11_M11_Partyarranger_BackStepState_F197, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M11_M11_Partyarranger_ChooseAttackState_run_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M11_M11_Partyarranger_ChooseAttackState_run_Frame, chosenState), SC_MEMBER_END(M11_M11_Partyarranger_ChooseAttackState_run_Frame, chosenState), FIXUP_END };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ChooseAttackState_run_fc = { M11_M11_Partyarranger_ChooseAttackState_run, sizeof(M11_M11_Partyarranger_ChooseAttackState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ChooseAttackState_run_Frame, frameFlags), M11_M11_Partyarranger_ChooseAttackState_run_fc_strings };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_OffsetSceneMarkerFromHitman_fc = { M11_M11_Partyarranger_OffsetSceneMarkerFromHitman, sizeof(M11_M11_Partyarranger_OffsetSceneMarkerFromHitman_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_OffsetSceneMarkerFromHitman_Frame, hitman), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_F195_fc = { M11_M11_Partyarranger_BackStepState_F195, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_CombatState_run_fc = { M11_M11_Partyarranger_CombatState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_F194_fc = { M11_M11_Partyarranger_BackStepState_F194, sizeof(M11_M11_Partyarranger_BackStepState_F194_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_BackStepState_F194_Frame, unknown18), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_MoveSceneMarkerToHitman_fc = { M11_M11_Partyarranger_MoveSceneMarkerToHitman, sizeof(M11_M11_Partyarranger_MoveSceneMarkerToHitman_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_MoveSceneMarkerToHitman_Frame, hitman), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayApproachAnimation_fc = { M11_M11_Partyarranger_PlayApproachAnimation, sizeof(M11_M11_Partyarranger_PlayApproachAnimation_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_PlayApproachAnimation_Frame, unknown28), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_BackStepState_F196_fc = { M11_M11_Partyarranger_BackStepState_F196, sizeof(M11_M11_Partyarranger_BackStepState_F196_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_BackStepState_F196_Frame, distToHitman), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SitDownIgnoreReservationsState_enter_fc = { M11_M11_Partyarranger_SitDownIgnoreReservationsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SitDownWithAgentState_enter_fc = { M11_M11_Partyarranger_SitDownWithAgentState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SitDownWithAgentState_run_fc = { M11_M11_Partyarranger_SitDownWithAgentState_run, sizeof(M11_M11_Partyarranger_SitDownWithAgentState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_SitDownWithAgentState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ReportHitmanPerception_fc = { M11_M11_Partyarranger_ReportHitmanPerception, sizeof(M11_M11_Partyarranger_ReportHitmanPerception_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_root_enter_fc = { M11_M11_Partyarranger_root_enter, sizeof(M11_M11_Partyarranger_root_enter_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_IsWearingAllowedDisguise_fc = { M11_M11_Partyarranger_IsWearingAllowedDisguise, sizeof(M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_EnterIdle_fc = { M11_M11_Partyarranger_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_OnStandUp_fc = { M11_M11_Partyarranger_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WalkRandomWaypointsState_enter_fc = { M11_M11_Partyarranger_WalkRandomWaypointsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WalkRandomWaypointsState_run_fc = { M11_M11_Partyarranger_WalkRandomWaypointsState_run, sizeof(M11_M11_Partyarranger_WalkRandomWaypointsState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_WalkRandomWaypointsState_run_Frame, index), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRelaxedStandAnimation_fc = { M11_M11_Partyarranger_PlayRelaxedStandAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRandomTalkGesture_fc = { M11_M11_Partyarranger_PlayRandomTalkGesture, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayTalkingAnimation_fc = { M11_M11_Partyarranger_PlayTalkingAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F189_fc = { M11_M11_Partyarranger_DrawPropsState_F189, sizeof(M11_M11_Partyarranger_DrawPropsState_F189_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PyroAccidentState_enter_fc = { M11_M11_Partyarranger_PyroAccidentState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PyroAccidentState_run_fc = { M11_M11_Partyarranger_PyroAccidentState_run, sizeof(M11_M11_Partyarranger_PyroAccidentState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_PyroAccidentState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PyroHappyEndState_run_fc = { M11_M11_Partyarranger_PyroHappyEndState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PyroShowState_run_fc = { M11_M11_Partyarranger_PyroShowState_run, sizeof(M11_M11_Partyarranger_PyroShowState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_PyroShowState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_state18_destroy_fc = { M11_M11_Partyarranger_state18_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRaiseHellPyro_fc = { M11_M11_Partyarranger_PlayRaiseHellPyro, sizeof(M11_M11_Partyarranger_PlayRaiseHellPyro_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayPyro360_fc = { M11_M11_Partyarranger_PlayPyro360, sizeof(M11_M11_Partyarranger_PlayPyro360_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRaiseHellPyroAlternate_fc = { M11_M11_Partyarranger_PlayRaiseHellPyroAlternate, sizeof(M11_M11_Partyarranger_PlayRaiseHellPyroAlternate_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F192_fc = { M11_M11_Partyarranger_DrawPropsState_F192, sizeof(M11_M11_Partyarranger_DrawPropsState_F192_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayFireballRightPyro_fc = { M11_M11_Partyarranger_PlayFireballRightPyro, sizeof(M11_M11_Partyarranger_PlayFireballRightPyro_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F193_fc = { M11_M11_Partyarranger_DrawPropsState_F193, sizeof(M11_M11_Partyarranger_DrawPropsState_F193_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayFireballLeftPyro_fc = { M11_M11_Partyarranger_PlayFireballLeftPyro, sizeof(M11_M11_Partyarranger_PlayFireballLeftPyro_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayPyroStart_fc = { M11_M11_Partyarranger_PlayPyroStart, sizeof(M11_M11_Partyarranger_PlayPyroStart_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F188_fc = { M11_M11_Partyarranger_DrawPropsState_F188, sizeof(M11_M11_Partyarranger_DrawPropsState_F188_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F190_fc = { M11_M11_Partyarranger_DrawPropsState_F190, sizeof(M11_M11_Partyarranger_DrawPropsState_F190_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlaySweepLeftPyro_fc = { M11_M11_Partyarranger_PlaySweepLeftPyro, sizeof(M11_M11_Partyarranger_PlaySweepLeftPyro_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F187_fc = { M11_M11_Partyarranger_DrawPropsState_F187, sizeof(M11_M11_Partyarranger_DrawPropsState_F187_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlayRaiseHellPyroEarly_fc = { M11_M11_Partyarranger_PlayRaiseHellPyroEarly, sizeof(M11_M11_Partyarranger_PlayRaiseHellPyroEarly_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_DrawPropsState_F191_fc = { M11_M11_Partyarranger_DrawPropsState_F191, sizeof(M11_M11_Partyarranger_DrawPropsState_F191_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PrepareShowState_enter_fc = { M11_M11_Partyarranger_PrepareShowState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PrepareShowState_run_fc = { M11_M11_Partyarranger_PrepareShowState_run, sizeof(M11_M11_Partyarranger_PrepareShowState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_PrepareShowState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_root_run_fc = { M11_M11_Partyarranger_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_StartGuestsClapping_fc = { M11_M11_Partyarranger_StartGuestsClapping, sizeof(M11_M11_Partyarranger_StartGuestsClapping_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_StartGuestsClapping_Frame, guestIndex), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_SendShowGoToSeeToListed_fc = { M11_M11_Partyarranger_SendShowGoToSeeToListed, sizeof(M11_M11_Partyarranger_SendShowGoToSeeToListed_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_SendShowGoToSeeToListed_Frame, nr), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_PlaySeatedAnimation_fc = { M11_M11_Partyarranger_PlaySeatedAnimation, sizeof(M11_M11_Partyarranger_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_PlaySeatedAnimation_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitSeconds_fc = { M11_M11_Partyarranger_WaitSeconds, sizeof(M11_M11_Partyarranger_WaitSeconds_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_WaitSeconds_Frame, waitUntil), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_F184_fc = { M11_M11_Partyarranger_F184, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_MeetHitmanDialogState_run_fc = { M11_M11_Partyarranger_MeetHitmanDialogState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachTargetState_enter_fc = { M11_M11_Partyarranger_ApproachTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachTargetState_destroy_fc = { M11_M11_Partyarranger_ApproachTargetState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachTargetState_run_fc = { M11_M11_Partyarranger_ApproachTargetState_run, sizeof(M11_M11_Partyarranger_ApproachTargetState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ApproachTargetState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_TalkToCiaAgentState_enter_fc = { M11_M11_Partyarranger_TalkToCiaAgentState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_TalkToCiaAgentState_run_fc = { M11_M11_Partyarranger_TalkToCiaAgentState_run, sizeof(M11_M11_Partyarranger_TalkToCiaAgentState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_TalkToCiaAgentState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ProjectorAlertState_enter_fc = { M11_M11_Partyarranger_ProjectorAlertState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ProjectorAlertState_destroy_fc = { M11_M11_Partyarranger_ProjectorAlertState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ProjectorAlertState_run_fc = { M11_M11_Partyarranger_ProjectorAlertState_run, sizeof(M11_M11_Partyarranger_ProjectorAlertState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ProjectorAlertState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitForShowWhileWatchingHitman_fc = { M11_M11_Partyarranger_WaitForShowWhileWatchingHitman, sizeof(M11_M11_Partyarranger_WaitForShowWhileWatchingHitman_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_WaitForShowWhileWatchingHitman_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitForShowReadyState_enter_fc = { M11_M11_Partyarranger_WaitForShowReadyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitForShowReadyState_destroy_fc = { M11_M11_Partyarranger_WaitForShowReadyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_WaitForShowReadyState_run_fc = { M11_M11_Partyarranger_WaitForShowReadyState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partyarranger_ApproachAndFaceTarget_fc = { M11_M11_Partyarranger_ApproachAndFaceTarget, sizeof(M11_M11_Partyarranger_ApproachAndFaceTarget_Frame), SC_LOCALS_SIZE(M11_M11_Partyarranger_ApproachAndFaceTarget_Frame, callResult), 0 };
static unsigned short M11_M11_Partyarranger_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, returnState3), SC_MEMBER_END(M11_M11_Partyarranger_Variables, returnState2), FIXUP_END };
const STATECONTROLLER M11_M11_Partyarranger_root = { &M11_M11_Partyarranger_root_run_fc, &M11_M11_Partyarranger_root_enter_fc, 0, 0, M11_M11_Partyarranger_functions, 1, 6, &Alllevels_Armed_root, M11_M11_Partyarranger_root_strings };
const STATECONTROLLER M11_M11_Partyarranger_DrawPropsState = { &M11_M11_Partyarranger_DrawPropsState_run_fc, 0, 0, 0, M11_M11_Partyarranger_DrawPropsState_functions, 3, 6, &M11_M11_Partyarranger_InitializeState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_BackStepState = { &M11_M11_Partyarranger_BackStepState_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_Attack01State = { &M11_M11_Partyarranger_Attack01State_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_ApproachAndAttack2State = { &M11_M11_Partyarranger_ApproachAndAttack2State_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_ApproachAndAttack3State = { &M11_M11_Partyarranger_ApproachAndAttack3State_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_AttackIdleState = { &M11_M11_Partyarranger_AttackIdleState_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_ComboFirstStrikeState = { &M11_M11_Partyarranger_ComboFirstStrikeState_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_ComboFullAnimationState = { &M11_M11_Partyarranger_ComboFullAnimationState_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_ComboBlendOutState = { &M11_M11_Partyarranger_ComboBlendOutState_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_SecondComboState = { &M11_M11_Partyarranger_SecondComboState_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_TurnToDeadHitmanState = { &M11_M11_Partyarranger_TurnToDeadHitmanState_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_ChooseAttackState = { &M11_M11_Partyarranger_ChooseAttackState_run_fc, 0, 0, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 4, 6, &M11_M11_Partyarranger_CombatState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_CombatState = { &M11_M11_Partyarranger_CombatState_run_fc, &M11_M11_Partyarranger_CombatState_enter_fc, &M11_M11_Partyarranger_CombatState_destroy_fc, M11_M11_Partyarranger_BackStepState_messages, M11_M11_Partyarranger_BackStepState_functions, 3, 6, &M11_M11_Partyarranger_InitializeState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_InitializeState = { &SuspendState_run_fc, &M11_M11_Partyarranger_InitializeState_enter_fc, &M11_M11_Partyarranger_InitializeState_destroy_fc, 0, M11_M11_Partyarranger_DrawPropsState_functions, 2, 6, &M11_M11_Partyarranger_root, 0 };
const STATECONTROLLER M11_M11_Partyarranger_SitDownIgnoreReservationsState = { &SuspendState_run_fc, &M11_M11_Partyarranger_SitDownIgnoreReservationsState_enter_fc, 0, 0, M11_M11_Partyarranger_DrawPropsState_functions, 2, 6, &M11_M11_Partyarranger_root, 0 };
const STATECONTROLLER M11_M11_Partyarranger_SitDownWithAgentState = { &M11_M11_Partyarranger_SitDownWithAgentState_run_fc, &M11_M11_Partyarranger_SitDownWithAgentState_enter_fc, 0, M11_M11_Partyarranger_SitDownWithAgentState_messages, M11_M11_Partyarranger_DrawPropsState_functions, 3, 6, &M11_M11_Partyarranger_SitDownIgnoreReservationsState, 0 };
const STATECONTROLLER M11_M11_Partyarranger_WalkRandomWaypointsState = { &M11_M11_Partyarranger_WalkRandomWaypointsState_run_fc, &M11_M11_Partyarranger_WalkRandomWaypointsState_enter_fc, 0, M11_M11_Partyarranger_WalkRandomWaypointsState_messages, M11_M11_Partyarranger_functions, 2, 6, &M11_M11_Partyarranger_root, 0 };
const STATECONTROLLER M11_M11_Partyarranger_PyroAccidentState = { &M11_M11_Partyarranger_PyroAccidentState_run_fc, &M11_M11_Partyarranger_PyroAccidentState_enter_fc, 0, M11_M11_Partyarranger_PyroAccidentState_messages, M11_M11_Partyarranger_DrawPropsState_functions, 3, 6, &M11_M11_Partyarranger_state18, 0 };
const STATECONTROLLER M11_M11_Partyarranger_PyroHappyEndState = { &M11_M11_Partyarranger_PyroHappyEndState_run_fc, 0, 0, 0, M11_M11_Partyarranger_DrawPropsState_functions, 3, 6, &M11_M11_Partyarranger_state18, 0 };
const STATECONTROLLER M11_M11_Partyarranger_PyroShowState = { &M11_M11_Partyarranger_PyroShowState_run_fc, 0, 0, 0, M11_M11_Partyarranger_DrawPropsState_functions, 3, 6, &M11_M11_Partyarranger_state18, 0 };
const STATECONTROLLER M11_M11_Partyarranger_state18 = { &SuspendState_run_fc, 0, &M11_M11_Partyarranger_state18_destroy_fc, 0, M11_M11_Partyarranger_DrawPropsState_functions, 2, 6, &M11_M11_Partyarranger_root, 0 };
const STATECONTROLLER M11_M11_Partyarranger_PrepareShowState = { &M11_M11_Partyarranger_PrepareShowState_run_fc, &M11_M11_Partyarranger_PrepareShowState_enter_fc, 0, 0, M11_M11_Partyarranger_DrawPropsState_functions, 3, 6, &M11_M11_Partyarranger_state18, 0 };
const STATECONTROLLER M11_M11_Partyarranger_MeetHitmanDialogState = { &M11_M11_Partyarranger_MeetHitmanDialogState_run_fc, 0, 0, 0, M11_M11_Partyarranger_functions, 2, 6, &M11_M11_Partyarranger_root, 0 };
const STATECONTROLLER M11_M11_Partyarranger_ApproachTargetState = { &M11_M11_Partyarranger_ApproachTargetState_run_fc, &M11_M11_Partyarranger_ApproachTargetState_enter_fc, &M11_M11_Partyarranger_ApproachTargetState_destroy_fc, M11_M11_Partyarranger_ApproachTargetState_messages, M11_M11_Partyarranger_DrawPropsState_functions, 2, 6, &M11_M11_Partyarranger_root, 0 };
const STATECONTROLLER M11_M11_Partyarranger_TalkToCiaAgentState = { &M11_M11_Partyarranger_TalkToCiaAgentState_run_fc, &M11_M11_Partyarranger_TalkToCiaAgentState_enter_fc, 0, M11_M11_Partyarranger_TalkToCiaAgentState_messages, M11_M11_Partyarranger_DrawPropsState_functions, 2, 6, &M11_M11_Partyarranger_root, 0 };
const STATECONTROLLER M11_M11_Partyarranger_ProjectorAlertState = { &M11_M11_Partyarranger_ProjectorAlertState_run_fc, &M11_M11_Partyarranger_ProjectorAlertState_enter_fc, &M11_M11_Partyarranger_ProjectorAlertState_destroy_fc, M11_M11_Partyarranger_ProjectorAlertState_messages, M11_M11_Partyarranger_BackStepState_functions, 2, 6, &M11_M11_Partyarranger_root, 0 };
const STATECONTROLLER M11_M11_Partyarranger_WaitForShowReadyState = { &M11_M11_Partyarranger_WaitForShowReadyState_run_fc, &M11_M11_Partyarranger_WaitForShowReadyState_enter_fc, &M11_M11_Partyarranger_WaitForShowReadyState_destroy_fc, M11_M11_Partyarranger_WaitForShowReadyState_messages, M11_M11_Partyarranger_DrawPropsState_functions, 2, 6, &M11_M11_Partyarranger_root, 0 };
static const SCRIPTIMPORT M11_M11_Partyarranger_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Partyarranger_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    u8 flags;
    u8 unknown1[59];
} M11_M11_Partyarranger_PyroAccidentState_Variables;
typedef char check_m11_m11_partyarranger_pyroaccidentstate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_PyroAccidentState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u8 readyFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
        };
    };
    u8 readyFlagsPad[3];
    u8 unknown4[56];
} M11_M11_Partyarranger_WaitForShowReadyState_Variables;
typedef char check_m11_m11_partyarranger_waitforshowreadystate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Partyarranger_WaitForShowReadyState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Partyarranger_PyroAccidentState_Variables pyroAccidentState;
    M11_M11_Partyarranger_WaitForShowReadyState_Variables waitForShowReadyState;
    Alllevels_Armed_StateVariables inherited;
} M11_M11_Partyarranger_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Partyarranger = {
    "M11_M11_Partyarranger",
    sizeof(M11_M11_Partyarranger_Variables),
    sizeof(M11_M11_Partyarranger_StateVariables),
    &M11_M11_Partyarranger_root,
    &__ob_script_Alllevels_Armed,
    M11_M11_Partyarranger_virtual_states,
    M11_M11_Partyarranger_ProcessMessage,
    M11_M11_Partyarranger_Initialize,
    M11_M11_Partyarranger_statics,
    M11_M11_Partyarranger_Imports,
    M11_M11_Partyarranger_StaticImports,
    M11_M11_Partyarranger_UnpackResources,
    M11_M11_Partyarranger_UnpackStaticResources,
    M11_M11_Partyarranger_properties
};



enum { VState_DeadState = 3 };

f32 M11_M11_Partyarranger_IsHitmanSuitAccepted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_IsHitmanSuitAccepted_Frame *frame;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_IsHitmanSuitAccepted_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->arrangerFlags & 0x40000) {
            frame->reactionFlags = 1;
            break;
        }
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partyarranger_IsWearingAllowedDisguise_fc);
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

f32 M11_M11_Partyarranger_SendCommandToListedScripts(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_SendCommandToListedScripts_Frame *frame;
    const volatile M11_M11_Partyarranger_SendCommandToListedScripts_Frame *vframe;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_SendCommandToListedScripts_Frame *)pFrame;
    vframe = (const volatile M11_M11_Partyarranger_SendCommandToListedScripts_Frame *)pFrame;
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_DrawPropsState_run_Children;

f32 M11_M11_Partyarranger_DrawPropsState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef struct {
        u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
        u32 b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
        u32 b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1;
        u32 b24 : 1, b25 : 1, b26 : 1, b27 : 1, b28 : 1, b29 : 1, b30 : 1, b31 : 1;
    } FlagBits32;
    struct PartyArrangerVars {
        u8 pad_000[0x2A0];
        FlagBits32 flags;
        u8 pad_2A4[0xD0];
        REF leftPropItem;
        REF rightPropItem;
        REF combinedPropItem;
        u8 pad_380[0x54];
        anim drawPropsAnim;
    };
    struct DrawPropsFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15;
        volatile s16 pickupFrame;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct PlayRangeAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    };
    struct EquipItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    typedef char check_pa_s2_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x3D8 && sizeof(struct DrawPropsFrame) == 0x18 && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct PlayRangeAnimArgs) == 0x28 && sizeof(struct EquipItemArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *vars = pSS->m_pScriptVariables;
    struct DrawPropsFrame *frame = (struct DrawPropsFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partyarranger_DrawPropsState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_DrawPropsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct FaceTargetArgs *args = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        args->target = Alllevels_Perceptionconverter_savedHitman;
        args->flags.b0 = 0;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlayRangeAnimArgs *args;
        frame->flags.b0 = ((const struct FaceTargetArgs *)pFrame->m_pNextVariables)->result.b0;
        frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->drawPropsAnim, eMeta_PICKUP);
        args = (volatile struct PlayRangeAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->drawPropsAnim;
        args->mode = ANIMCON_StopMatching;
        args->startFrame = 0.0f;
        args->endFrame = frame->pickupFrame;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct EquipItemArgs *args = (struct EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        args->item = vars->combinedPropItem;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 4: {
        struct EquipItemArgs *args;
        frame->flags.b1 = ((const struct EquipItemArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Item__Showitem(vars->leftPropItem);
        ScriptImports.Item__Showitem(vars->rightPropItem);
        ScriptImports.Item__Hideitem(vars->combinedPropItem);
        args = (struct EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->leftPropItem;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 5: {
        struct EquipItemArgs *args = (struct EquipItemArgs *)pFrame->m_pNextVariables;
        frame->flags.b2 = args->result.b0;
        args->actor = pSS->m_rThis;
        args->item = vars->rightPropItem;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile struct PlayRangeAnimArgs *args;
        frame->flags.b3 = ((const struct EquipItemArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->propsDrawn = 1;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        args = (volatile struct PlayRangeAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->drawPropsAnim;
        args->mode = ANIMCON_StopMatching;
        args->startFrame = frame->pickupFrame;
        args->endFrame = -1.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_CombatState;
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

typedef union {
    Alllevels_Perceptionconverter_SetScriptPriority_Frame Alllevels_Perceptionconverter_SetScriptPriority;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_InitializeState_enter_Children;

f32 M11_M11_Partyarranger_InitializeState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_InitializeState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_InitializeState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_SetScriptPriority_Frame *)pFrame->m_pNextVariables)->priority = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetScriptPriority_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Sethitpoints(pSS->m_rThis, pScriptVariables->hitpoints * 4.0f);
        if (!(pScriptVariables->arrangerFlags & 0x8000)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_DrawPropsState;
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

f32 M11_M11_Partyarranger_InitializeState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_BackStepState_run_Children;

f32 M11_M11_Partyarranger_BackStepState_run(ScriptState *pSS) {
    struct BackstepFrame {
        LocalVarEntry header;
        volatile u8 stepsRemaining;
        u8 pad_15;
        volatile s16 endFrame;
        volatile f32 randomFrame;
        u8 pad_1C[0x0C];
        v3 actorDir;
        v3 actorPos;
        v3 endPos;
    };
    struct PlayRangeAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    };
    typedef char check_pa_s4_layout[(sizeof(void *) != 4 || (sizeof(struct BackstepFrame) == 0x4C && sizeof(struct PlayRangeAnimArgs) == 0x28)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BackstepFrame *frame = (struct BackstepFrame *)pFrame;
    const volatile struct BackstepFrame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partyarranger_BackStepState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_BackStepState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Objectisinfront(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) == 0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_ChooseAttackState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        frame->stepsRemaining = (0.5f < ScriptImports.Engine__Random()) ? 1 : 2;
        for (;;) {
        case 3:
        case 4:
        case 6:
            if ((s8)frame->stepsRemaining <= 0) {
                break;
            }
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            frame->stepsRemaining = frame->stepsRemaining - 1;
            ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->actorPos, &frame->actorDir);
            ScriptImports.Zlink__Getanimendpoint(
                pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Walk_Backwards, pSS->m_rThis, &frame->endPos);
            if (ScriptImports.Pathfinder__Isposinside(vframe->endPos.x, vframe->endPos.y, vframe->endPos.z) != 0 &&
                ScriptImports.Pathfinder__Iswallbetweenpoints(&frame->actorPos, &frame->endPos) == 0) {
                volatile struct PlayRangeAnimArgs *args;
                frame->endFrame = -1;
                if ((s8)frame->stepsRemaining == 1) {
                    frame->randomFrame = (f32)ScriptImports.Engine__Randomrange(
                        5, ScriptImports.Zlink__Getnumberofframes(pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Walk_Backwards));
                    frame->endFrame = (s16)(s32)frame->randomFrame;
                }
                args = (volatile struct PlayRangeAnimArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_Movement_Walk_Backwards;
                args->mode = ANIMCON_StopMatching;
                args->startFrame = 0.0f;
                args->endFrame = frame->endFrame;
                args->speed = 1.5f;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                return SC_CONTINUE;
            } else {
                frame->stepsRemaining = 0;
            }
        }
    case 7:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_ChooseAttackState;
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

f32 M11_M11_Partyarranger_ReportHitmanAsDangerous(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ZSC_EVENT report;
        ScriptPerception perception;
    } HitmanReportFrame;
    typedef char check_hitman_report_frame[(sizeof(void *) != 4 || sizeof(HitmanReportFrame) == 0x44) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *variables = pSS->m_pScriptVariables;
    volatile HitmanReportFrame *frame = (volatile HitmanReportFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->hitmanInVipRoom = 0;
        variables->hitmanReported = 1;
        frame->perception.type = ePerceptionType_Radio_TargetLost;
        frame->perception.distance = 0.0f;
        ScriptImports.Scene__Getobjectposition((v3 *)&frame->perception.pos, Alllevels_Perceptionconverter_savedHitman);
        frame->perception.source = Alllevels_Perceptionconverter_savedHitman;
        frame->perception.level = eInterestlevel_Dangerous;
        frame->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        frame->perception.time = ScriptImports.Engine__Gettime();
        frame->perception.info = ePerceptionInfo_NONE;
        frame->report.pData = (void *)&frame->perception;
        frame->report.zmsg = MSG_perception;
        {
            void (*const *sendRadioMessage)(REF rSender, int channel, ScriptEventArgument event) =
                &ScriptImports.Actorcommunication__Sendradiomessage_with_event;
            (*sendRadioMessage)(pSS->m_rThis, 3, frame->report);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partyarranger_BackStepState_F194_Frame M11_M11_Partyarranger_BackStepState_F194;
    M11_M11_Partyarranger_PlayApproachAnimation_Frame M11_M11_Partyarranger_PlayApproachAnimation;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_Attack01State_run_Children;

f32 M11_M11_Partyarranger_Attack01State_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_Attack01State_run_Frame *frame;
    volatile M11_M11_Partyarranger_Attack01State_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_Attack01State_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Partyarranger_Attack01State_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_Attack01State_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_Attack01State_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        typedef volatile struct {
            u8 header[sizeof(LocalVarEntry)];
            u8 resultByte;
            u8 quickTurnByte;
            u16 frameFlagsPad;
            f32 timeout;
            const STATECONTROLLER *target;
        } TurnToHitmanArguments;
        TurnToHitmanArguments *turn = (TurnToHitmanArguments *)pFrame->m_pNextVariables;
        pScriptVariables->returnState3 = (const STATECONTROLLER *)pSS->m_pStateController;
        turn->target = (const STATECONTROLLER *)Alllevels_Perceptionconverter_savedHitman;
        turn->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)turn)->quickTurnByte | 1;
    }
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = (vframe->callResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M11_M11_Partyarranger_BackStepState_F194_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->attack01Anim;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partyarranger_BackStepState_F194_fc);
        return SC_CONTINUE;
    case 3: {
        volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *args = (volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->attack01Anim;
        args->blendOutFrames = 0;
        args->endFrame = -1;
        args->blendInFrames = (s32)pScriptVariables->attackSpeed;
        args->reach = 50.0f;
    }
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_PlayApproachAnimation_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_BackStepState;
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

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partyarranger_BackStepState_F194_Frame M11_M11_Partyarranger_BackStepState_F194;
    M11_M11_Partyarranger_PlayApproachAnimation_Frame M11_M11_Partyarranger_PlayApproachAnimation;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_ApproachAndAttack2State_run_Children;

f32 M11_M11_Partyarranger_ApproachAndAttack2State_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reachedHitman : 1;
    } AttackFrame;
    typedef struct {
        LocalVarEntry header;
        u8 reached : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    typedef struct {
        LocalVarEntry header;
        anim clip;
    } PlacementArguments;
    typedef struct {
        LocalVarEntry header;
        s32 endFrame;
        s32 speed;
        s32 startFrame;
        f32 reach;
        anim clip;
    } StrikeArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *arranger = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Partyarranger_ApproachAndAttack2State_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_ApproachAndAttack2State_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        arranger->returnState3 = pSS->m_pStateController;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 1;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile AttackFrame *)pFrame)->reachedHitman = ((const ApproachPointArguments *)pFrame->m_pNextVariables)->reached;
        ((volatile PlacementArguments *)pFrame->m_pNextVariables)->clip = arranger->attack2;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partyarranger_BackStepState_F194_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->clip = arranger->attack2;
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->startFrame = 0;
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->endFrame = -1;
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->speed = arranger->attackSpeed;
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->reach = 100.0f;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_PlayApproachAnimation_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_BackStepState;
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

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partyarranger_BackStepState_F194_Frame M11_M11_Partyarranger_BackStepState_F194;
    M11_M11_Partyarranger_PlayApproachAnimation_Frame M11_M11_Partyarranger_PlayApproachAnimation;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_ApproachAndAttack3State_run_Children;

f32 M11_M11_Partyarranger_ApproachAndAttack3State_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reachedHitman : 1;
    } AttackFrame;
    typedef struct {
        LocalVarEntry header;
        u8 reached : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    typedef struct {
        LocalVarEntry header;
        anim clip;
    } PlacementArguments;
    typedef struct {
        LocalVarEntry header;
        s32 endFrame;
        s32 speed;
        s32 startFrame;
        f32 reach;
        anim clip;
    } StrikeArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *arranger = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Partyarranger_ApproachAndAttack3State_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_ApproachAndAttack3State_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        arranger->returnState3 = pSS->m_pStateController;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 1;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile AttackFrame *)pFrame)->reachedHitman = ((const ApproachPointArguments *)pFrame->m_pNextVariables)->reached;
        ((volatile PlacementArguments *)pFrame->m_pNextVariables)->clip = arranger->attack3;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partyarranger_BackStepState_F194_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->clip = arranger->attack3;
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->startFrame = 0;
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->endFrame = -1;
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->speed = arranger->attackSpeed;
        ((volatile StrikeArguments *)pFrame->m_pNextVariables)->reach = 75.0f;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_PlayApproachAnimation_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_BackStepState;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_AttackIdleState_run_Children;

f32 M11_M11_Partyarranger_AttackIdleState_run(ScriptState *pSS) {
    enum { LoopPlaybackMode = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Partyarranger_AttackIdleState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_AttackIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->returnState3 = pSS->m_pStateController;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->attackIdle;
            args->playbackMode = LoopPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_CombatState;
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

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partyarranger_BackStepState_F194_Frame M11_M11_Partyarranger_BackStepState_F194;
    M11_M11_Partyarranger_PlayApproachAnimation_Frame M11_M11_Partyarranger_PlayApproachAnimation;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_ComboFirstStrikeState_run_Children;

f32 M11_M11_Partyarranger_ComboFirstStrikeState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_ComboFirstStrikeState_run_Frame *frame;
    volatile M11_M11_Partyarranger_ComboFirstStrikeState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_ComboFirstStrikeState_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Partyarranger_ComboFirstStrikeState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_ComboFirstStrikeState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_ComboFirstStrikeState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = (vframe->callResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M11_M11_Partyarranger_BackStepState_F194_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->comboAnim;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partyarranger_BackStepState_F194_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->comboAnim;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->blendOutFrames = 0;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->endFrame = 0x34;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->blendInFrames = (s32)pScriptVariables->attackSpeed;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->reach = 150.0f;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_PlayApproachAnimation_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_BackStepState;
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

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partyarranger_BackStepState_F194_Frame M11_M11_Partyarranger_BackStepState_F194;
    M11_M11_Partyarranger_PlayApproachAnimation_Frame M11_M11_Partyarranger_PlayApproachAnimation;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_ComboFullAnimationState_run_Children;

f32 M11_M11_Partyarranger_ComboFullAnimationState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_ComboFullAnimationState_run_Frame *frame;
    volatile M11_M11_Partyarranger_ComboFullAnimationState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_ComboFullAnimationState_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Partyarranger_ComboFullAnimationState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_ComboFullAnimationState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_ComboFullAnimationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = (vframe->callResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M11_M11_Partyarranger_BackStepState_F194_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->comboAnim;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partyarranger_BackStepState_F194_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->comboAnim;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->blendOutFrames = 0;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->endFrame = -1;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->blendInFrames = (s32)pScriptVariables->attackSpeed;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->reach = 250.0f;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_PlayApproachAnimation_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_BackStepState;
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

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partyarranger_BackStepState_F194_Frame M11_M11_Partyarranger_BackStepState_F194;
    M11_M11_Partyarranger_PlayApproachAnimation_Frame M11_M11_Partyarranger_PlayApproachAnimation;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_ComboBlendOutState_run_Children;

f32 M11_M11_Partyarranger_ComboBlendOutState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_ComboBlendOutState_run_Frame *frame;
    volatile M11_M11_Partyarranger_ComboBlendOutState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_ComboBlendOutState_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Partyarranger_ComboBlendOutState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_ComboBlendOutState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_ComboBlendOutState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = (vframe->callResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M11_M11_Partyarranger_BackStepState_F194_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->comboAnim;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partyarranger_BackStepState_F194_fc);
        return SC_CONTINUE;
    case 3: {
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->comboAnim;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->blendOutFrames = 53;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->endFrame = 159;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->blendInFrames = (s32)pScriptVariables->attackSpeed;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->reach = 150.0f;
    }
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_PlayApproachAnimation_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_BackStepState;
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

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partyarranger_BackStepState_F194_Frame M11_M11_Partyarranger_BackStepState_F194;
    M11_M11_Partyarranger_PlayApproachAnimation_Frame M11_M11_Partyarranger_PlayApproachAnimation;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_SecondComboState_run_Children;

f32 M11_M11_Partyarranger_SecondComboState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_SecondComboState_run_Frame *frame;
    volatile M11_M11_Partyarranger_SecondComboState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_SecondComboState_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Partyarranger_SecondComboState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_SecondComboState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_SecondComboState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = (vframe->callResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M11_M11_Partyarranger_BackStepState_F194_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->combo02Anim;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partyarranger_BackStepState_F194_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->combo02Anim;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->blendOutFrames = 0;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->endFrame = -1;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->blendInFrames = (s32)pScriptVariables->attackSpeed;
        ((volatile M11_M11_Partyarranger_PlayApproachAnimation_Frame *)pFrame->m_pNextVariables)->reach = 300.0f;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_PlayApproachAnimation_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_ChooseAttackState;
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

f32 M11_M11_Partyarranger_TurnToDeadHitmanState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_TurnToDeadHitmanState_run_Frame *frame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_TurnToDeadHitmanState_run_Frame *)pFrame;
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
    case 1: {
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = (frame->callResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 3, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M11_M11_Partyarranger_CombatState_enter(ScriptState *pSS) {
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
        ScriptImports.M11Levelcontrol__Activatecoliforactor(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partyarranger_BackStepState_F195_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_CombatState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.M11Levelcontrol__Deactivatecoliforactor(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_BackStepState_F197(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        }
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) == 0) {
            break;
        }
        ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Partyarranger_OffsetSceneMarkerFromHitman_Frame M11_M11_Partyarranger_OffsetSceneMarkerFromHitman;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_ChooseAttackState_run_Children;

f32 M11_M11_Partyarranger_ChooseAttackState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyArrangerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2C0)];
        s32 chosenAttackIndex;
        u8 pad_2C4[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2C8) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, showReadyProgress)];
        s32 validAttackIndices[8];
        u8 pad_2E8[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, attackMaxDist0) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, attackSpeed)];
        f32 maxAttackDist[8];
        f32 minAttackDist[8];
        f32 plannedMoveDist;
        u8 pad_338[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, returnState3) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, hitpoints)];
        const STATECONTROLLER *lastState;
        const STATECONTROLLER *attackStates[8];
        u8 pad_3BC[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, sceneMarker) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, returnState2)];
        REF anchorRef;
    };
    struct CombatSelectFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        volatile u8 scanIndex;
        volatile u8 retryCount;
        volatile u8 validCount;
        volatile s32 randomDist;
        volatile f32 distToHitman;
        volatile f32 randomPick;
        const STATECONTROLLER *volatile chosenState;
    };
    struct ObstacleTurnArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF target;
    };
    struct ApproachDistArgs {
        LocalVarEntry header;
        f32 distance;
    };
    typedef char check_pa_s14_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x3FC && sizeof(struct CombatSelectFrame) == 0x28 && sizeof(struct ObstacleTurnArgs) == 0x1C && sizeof(struct ApproachDistArgs) == 0x18)) ? 1 : -1];

    u16 frameSize = sizeof(M11_M11_Partyarranger_ChooseAttackState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyArrangerVars *vars = (struct PartyArrangerVars *)pSS->m_pScriptVariables;
    struct CombatSelectFrame *frame = (struct CombatSelectFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToLocation)->m_lInputSize;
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
        vars->lastState = pSS->m_pStateController;
        frame->distToHitman = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        frame->validCount = 0;
    case 2:
    case 3:
    case 6:
        if (ScriptImports.Zhm3Actor__Calculatestopdistancetoavoidobstacle(pSS->m_rThis) != 0.0f) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            ((struct ObstacleTurnArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToLocation));
            return SC_CONTINUE;
        }
    case 7:
        frame->scanIndex = 0;
        for (;;) {
        case 8:
        case 10:
            if ((s8)frame->scanIndex >= 8) {
                break;
            }
            if (vars->attackStates[(s8)frame->scanIndex] != NULL &&
                vars->minAttackDist[(s8)frame->scanIndex] <= frame->distToHitman &&
                frame->distToHitman <= vars->maxAttackDist[(s8)frame->scanIndex] &&
                vars->attackStates[(s8)frame->scanIndex] != NULL) {
                vars->validAttackIndices[(s8)frame->validCount] = (s8)frame->scanIndex;
                frame->validCount = frame->validCount + 1;
            }
        case 9:
            frame->scanIndex = frame->scanIndex + 1;
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        }
    case 11:
        if ((s8)frame->validCount != 0) {
            s32 pick;
            frame->randomPick = (f32)ScriptImports.Engine__Randomrange(0, (s8)frame->validCount - 1);
            pick = (s32)frame->randomPick;
            vars->plannedMoveDist = 0.0f;
            vars->chosenAttackIndex = pick;
            ScriptImports.Zgeom__Copyobjectposdir(vars->anchorRef, pSS->m_rThis);
            frame->chosenState = vars->attackStates[vars->validAttackIndices[vars->chosenAttackIndex]];
            if (frame->chosenState != NULL) {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = frame->chosenState;
                __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 12:
        if (700.0f < frame->distToHitman) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_SecondComboState;
            __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 13:
        frame->retryCount = 0;
    case 14:
    case 15:
retry_pick_loop:
        if (__ob_rt_check_timeout(pSS, 16)) {
            return 0.0f;
        }
    case 16: {
        s32 pick;
        frame->randomPick = (f32)ScriptImports.Engine__Randomrange(0, 8);
        pick = (s32)frame->randomPick;
        vars->chosenAttackIndex = pick;
        if (vars->attackStates[pick] == NULL && (s8)frame->retryCount < 11) {
            frame->retryCount = frame->retryCount + 1;
            goto retry_pick_loop;
        }
    }
    case 17: {
        s32 idx = vars->chosenAttackIndex;
        f32 dist;
        frame->randomDist = ScriptImports.Engine__Randomrange((s32)vars->minAttackDist[idx], (s32)vars->maxAttackDist[idx]);
        dist = (f32)frame->randomDist;
        vars->plannedMoveDist = dist;
        ((struct ApproachDistArgs *)pFrame->m_pNextVariables)->distance = dist;
        __ob_rt_call(pSS, pFrame, 18, &M11_M11_Partyarranger_OffsetSceneMarkerFromHitman_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->flags.b0 = ((const struct ObstacleTurnArgs *)pFrame->m_pNextVariables)->result.b0;
        pFrame->m_lFunctionIndex = 6;
        return 0.2f;
    case 18:
        frame->chosenState = vars->attackStates[vars->chosenAttackIndex];
        if (frame->chosenState != NULL) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = frame->chosenState;
            __ob_rt_call_state(pSS, pFrame, 19, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

f32 M11_M11_Partyarranger_OffsetSceneMarkerFromHitman(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry resume;
        f32 distance;
        REF hitman;
        v3 direction;
        v3 hitmanPosition;
        v3 markerPosition;
        v3 arrangerPosition;
    } OffsetMarkerFrame;

    OffsetMarkerFrame *frame = (OffsetMarkerFrame *)__ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *variables = pSS->m_pScriptVariables;
    volatile OffsetMarkerFrame *frameReads = frame;

    switch ((u16)(frame->resume.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->resume.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->hitman = Alllevels_Perceptionconverter_savedHitman;
        variables->markerDistance = 0.0f;
        ScriptImports.Zgeom__Getposition(&frame->hitmanPosition, frameReads->hitman);
        ScriptImports.Zgeom__Getposition(&frame->arrangerPosition, pSS->m_rThis);
        ScriptImports.Math__Vsub(&frame->direction, &frame->arrangerPosition, &frame->hitmanPosition);
        ScriptImports.Math__Vnorm(&frame->direction);
        ScriptImports.Math__Vaddscalar(&frame->markerPosition, &frame->hitmanPosition,
            &frame->direction, frameReads->distance);
        ScriptImports.Zgeom__Setposition(variables->sceneMarker, frameReads->markerPosition.x,
            frameReads->markerPosition.y, frameReads->markerPosition.z);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_BackStepState_F195(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *arranger = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        arranger->attackMinDist0 = 180.0f;
        arranger->attackMaxDist0 = 240.0f;
        arranger->attack01State = &M11_M11_Partyarranger_Attack01State;
        arranger->attackMinDist1 = 190.0f;
        arranger->attackMaxDist1 = 260.0f;
        arranger->approachAndAttack2State = &M11_M11_Partyarranger_ApproachAndAttack2State;
        arranger->attackMinDist2 = 190.0f;
        arranger->attackMaxDist2 = 240.0f;
        arranger->approachAndAttack3State = &M11_M11_Partyarranger_ApproachAndAttack3State;
        arranger->attackMinDist3 = 100.0f;
        arranger->attackMaxDist3 = 400.0f;
        arranger->comboFirstStrikeState = &M11_M11_Partyarranger_ComboFirstStrikeState;
        arranger->attackMinDist4 = 600.0f;
        arranger->attackMaxDist4 = 700.0f;
        arranger->comboFullAnimationState = &M11_M11_Partyarranger_ComboFullAnimationState;
        arranger->attackMinDist5 = 300.0f;
        arranger->attackMaxDist5 = 500.0f;
        arranger->comboBlendOutState = &M11_M11_Partyarranger_ComboBlendOutState;
        arranger->attackMinDist6 = 0.0f;
        arranger->attackMaxDist6 = 0.0f;
        arranger->attackState6 = NULL;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    ScriptSendPerceptionFrame SendPerception;
} M11_M11_Partyarranger_BackStepState_on_actordamage_Children;

void M11_M11_Partyarranger_BackStepState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptSendPerceptionFrame *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    s32 damageCount;
    void (*process)(ScriptState *, u16, void *);
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Partyarranger_BackStepState_on_actordamage_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_3:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_3;
        }
    }
    damageCount = pScriptVariables->damageCount + 1;
    pScriptVariables->damageCount = damageCount;
    if (damageCount >= 2) {
        pScriptVariables->hitmanReported = 1;
        __ob_rt_call(pSS, &callFrame->header, 2, &M11_M11_Partyarranger_BackStepState_F197_fc);
        *(s32 *)&callFrame->type = ePerceptionType_HitmanVisible;
        *(s32 *)&callFrame->level = eInterestlevel_Threatening;
        *(volatile s32 *)&callFrame->obj = *(s32 *)&Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&callFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &callFrame->header, 3, &SendPerception_fc);
    }
    SF.Free(callFrame);
}

typedef union {
    LocalVarEntry header;
    M11_M11_Partyarranger_ReportHitmanAsDangerous_Frame M11_M11_Partyarranger_ReportHitmanAsDangerous;
    ScriptSendPerceptionFrame SendPerception;
} M11_M11_Partyarranger_BackStepState_on_evm11_hitmanviproomleave_Children;

void M11_M11_Partyarranger_BackStepState_on_evm11_hitmanviproomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptSendPerceptionFrame *callFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Partyarranger_BackStepState_on_evm11_hitmanviproomleave_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->hitmanInVipRoom = 0;
    pScriptVariables->hitmanReported = 1;
    __ob_rt_call(pSS, &callFrame->header, 4, &M11_M11_Partyarranger_ReportHitmanAsDangerous_fc);
    __ob_rt_call(pSS, &callFrame->header, 5, &M11_M11_Partyarranger_BackStepState_F197_fc);
    *(s32 *)&callFrame->type = ePerceptionType_HitmanVisible;
    *(s32 *)&callFrame->level = eInterestlevel_Threatening;
    *(volatile s32 *)&callFrame->obj = *(s32 *)&Alllevels_Perceptionconverter_savedHitman;
    *(volatile s32 *)&callFrame->info = ePerceptionInfo_NONE;
    __ob_rt_call(pSS, &callFrame->header, 6, &SendPerception_fc);
    SF.Free(callFrame);
}

void M11_M11_Partyarranger_BackStepState_on_hitmanisdead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_TurnToDeadHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_BackStepState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {

    if (((M11_M11_Partyarranger_Variables *)pSS->m_pScriptVariables)->arrangerFlags & 8) {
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

void M11_M11_Partyarranger_BackStepState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hitmanisdead:
        M11_M11_Partyarranger_BackStepState_on_hitmanisdead(pSS, msg, pData);
        return;
    case MSG_evm11_hitmanviproomleave:
        M11_M11_Partyarranger_BackStepState_on_evm11_hitmanviproomleave(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M11_M11_Partyarranger_BackStepState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_perception:
        M11_M11_Partyarranger_BackStepState_on_perception(pSS, msg, pData);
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

f32 M11_M11_Partyarranger_CombatState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_ChooseAttackState;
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

f32 M11_M11_Partyarranger_BackStepState_F194(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry resume;
        anim clip;
        u8 beforeDirection[0x24 - 0x16];
        v3 direction;
        v3 position;
    } PlaceAtAnimationEndFrame;
    PlaceAtAnimationEndFrame *frame = (PlaceAtAnimationEndFrame *)__ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(frame->resume.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->resume.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, ((volatile PlaceAtAnimationEndFrame *)frame)->clip,
            pSS->m_rThis, &frame->position);
        ScriptImports.Math__Vreset(&frame->direction);
        ScriptImports.Zgeom__Setposdir(variables->sceneMarker, &frame->position, &frame->direction);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_MoveSceneMarkerToHitman(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry resume;
        REF hitman;
        v3 direction;
        v3 position;
    } CopyPoseFrame;

    CopyPoseFrame *frame = (CopyPoseFrame *)__ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(frame->resume.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->resume.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->hitman = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposdir(((volatile CopyPoseFrame *)frame)->hitman,
            &frame->position, &frame->direction);
        ScriptImports.Zgeom__Setposdir(variables->sceneMarker,
            &frame->position, &frame->direction);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    M11_M11_Partyarranger_BackStepState_F196_Frame M11_M11_Partyarranger_BackStepState_F196;
} M11_M11_Partyarranger_PlayApproachAnimation_Children;

f32 M11_M11_Partyarranger_PlayApproachAnimation(ScriptState *pSS) {
    typedef union {
        u32 raw;
        struct {
            u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
            u32 b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
            u32 b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1;
            u32 b24 : 1, b25 : 1, b26 : 1, b27 : 1, b28 : 1, b29 : 1, b30 : 1, b31 : 1;
        } bits;
    } FlagBits32;
    struct PartyArrangerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, arrangerFlags)];
        FlagBits32 flags;
        s32 animFrameCount;
        u8 pad_2A8[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2F0) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, agentDialogLine)];
        f32 maxAnchorDistance;
        u8 pad_2F4[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, activeAnim) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, attackMaxDist0)];
        anim activeAnim;
    };
    struct ApproachAnimFrame {
        LocalVarEntry header;
        volatile s32 startFrame;
        volatile s32 blendInFrames;
        volatile s32 blendOutFrames;
        f32 maxAnchorDistance;
        u16 clip;
        u8 pad_26[2];
        v3 dirToHitman;
        v3 hitmanPos;
        volatile REF targetRef;
        u8 pad_44[0x0C];
        v3 actorPos;
    };
    struct PlayMoveAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 endFrame;
        f32 blendInFrames;
        f32 blendOutFrames;
        const FUNCTIONCONTROLLER *updateCallback;
        anim clip;
        u8 pad_2E[2];
        v3 targetDir;
        v3 targetPos;
    };
    typedef char check_pa_e488_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x3F0 && sizeof(struct ApproachAnimFrame) == 0x5C && sizeof(struct PlayMoveAnimArgs) == 0x48)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyArrangerVars *vars = (struct PartyArrangerVars *)pSS->m_pScriptVariables;
    struct ApproachAnimFrame *frame = (struct ApproachAnimFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partyarranger_PlayApproachAnimation_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_PlayApproachAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        f32 maxDist = frame->maxAnchorDistance;
        u16 clip;
        volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *args;
        vars->flags.bits.b0 = 0;
        vars->maxAnchorDistance = maxDist;
        clip = frame->clip;
        vars->activeAnim = (anim)clip;
        vars->animFrameCount = ScriptImports.Zlink__Getnumberofframes(pSS->m_rThis, (anim)clip);
        ScriptImports.Zgeom__Getposition(&frame->actorPos, pSS->m_rThis);
        frame->targetRef = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposition(&frame->hitmanPos, frame->targetRef);
        ScriptImports.Math__Vsub(&frame->dirToHitman, &frame->hitmanPos, &frame->actorPos);
        ScriptImports.Math__Vnorm(&frame->dirToHitman);
        vars->flags.bits.b5 = 1;
        args = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = vars->activeAnim;
        args->pos = *(const volatile v3 *)&frame->hitmanPos;
        args->dir = *(const volatile v3 *)&frame->dirToHitman;
        args->blendOut = -1.0f;
        args->start = (f32)frame->blendOutFrames;
        args->blendIn = (f32)frame->startFrame;
        args->blendInFrames = (f32)frame->blendInFrames;
        args->flags = 1;
        args->followUp = &M11_M11_Partyarranger_BackStepState_F196_fc;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_BackStepState_F196(ScriptState *pSS) {
    struct PartyArrangerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, arrangerFlags)];
        ScriptFlagWord flags;
        s32 animFrameCount;
        u8 pad_2A8[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2F0) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, agentDialogLine)];
        f32 maxAnchorDistance;
        u8 pad_2F4[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, sceneMarker) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, attackMaxDist0)];
        REF anchorRef;
    };
    struct ApproachUpdateFrame {
        LocalVarEntry header;
        volatile f32 distToHitman;
        volatile f32 distToAnchor;
        v3 activeAnimDir;
        v3 activeAnimDest;
        volatile REF targetRef;
        v3 desiredDest;
        u8 pad_44[0x0C];
        v3 dirToHitman;
        v3 clampedAnchorPos;
        v3 actorPos;
        v3 hitmanPos;
    };
    typedef char check_pa_s4_f196_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x3FC && sizeof(struct ApproachUpdateFrame) == 0x80)) ? 1 : -1];

    v3 anchorPos;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyArrangerVars *vars = (struct PartyArrangerVars *)pSS->m_pScriptVariables;
    struct ApproachUpdateFrame *frame = (struct ApproachUpdateFrame *)pFrame;
    const volatile struct ApproachUpdateFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposition(&frame->actorPos, pSS->m_rThis);
        frame->targetRef = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposition(&frame->hitmanPos, frame->targetRef);
        ScriptImports.Math__Vsub(&frame->dirToHitman, &frame->hitmanPos, &frame->actorPos);
        frame->distToHitman = ScriptImports.Math__Vlen(&frame->dirToHitman);
        if (frame->distToHitman < 100.0f) {
            frame->distToHitman = 100.0f;
        }
        ScriptImports.Math__Vnorm(&frame->dirToHitman);
        ScriptImports.Math__Vaddscalar(&frame->desiredDest, &frame->actorPos, &frame->dirToHitman, frame->distToHitman - 100.0f);
        frame->distToAnchor = ScriptImports.Scene__Getdistancebetweenobjects(vars->anchorRef, Alllevels_Perceptionconverter_savedHitman);
        if ((vars->flags.signedWord & 0x20) != 0 && frame->distToAnchor > vars->maxAnchorDistance) {
            ScriptImports.Zgeom__Getposition(&anchorPos, vars->anchorRef);
            ScriptImports.Math__Vsub(&frame->clampedAnchorPos, &anchorPos, &frame->hitmanPos);
            ScriptImports.Math__Vnorm(&frame->clampedAnchorPos);
            if (frame->distToAnchor > vars->maxAnchorDistance) {
                frame->distToAnchor = vars->maxAnchorDistance;
            }
            ScriptImports.Math__Vscalar(&frame->clampedAnchorPos, &frame->clampedAnchorPos, frame->distToAnchor);
            ScriptImports.Math__Vadd(&frame->clampedAnchorPos, &frame->hitmanPos, &frame->clampedAnchorPos);
            ScriptImports.Zgeom__Setposition(vars->anchorRef, vframe->clampedAnchorPos.x, vframe->clampedAnchorPos.y, vframe->clampedAnchorPos.z);
            vars->flags.bits.b5 = 0;
        } else if ((vars->flags.signedWord & 0x20) == 0) {
            ScriptImports.Zgeom__Getposition(&frame->desiredDest, vars->anchorRef);
        }
        ScriptImports.Zlink__Getactiveanimdest(pSS->m_rThis, &frame->activeAnimDest, &frame->activeAnimDir);
        if (100.0f < ScriptImports.Math__Vdist(&frame->activeAnimDest, &frame->desiredDest) &&
            ScriptImports.Pathfinder__Isposinside(vframe->desiredDest.x, vframe->desiredDest.y, vframe->desiredDest.z) != 0) {
            ScriptImports.Zlink__Setactiveanimdest(pSS->m_rThis, &frame->desiredDest, &frame->dirToHitman, (f32)vars->animFrameCount);
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_SitDownIgnoreReservationsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->returnState2 = &M11_M11_Partyarranger_SitDownWithAgentState;
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_SitDownWithAgentState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Partyarranger_SitDownWithAgentState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 updatedArrangerFlags;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    updatedArrangerFlags = pScriptVariables->arrangerFlags | 0x80000;
    pScriptVariables->arrangerFlags = updatedArrangerFlags;
    if ((updatedArrangerFlags & 0x6000) == 0x2000) {
        pScriptVariables->arrangerFlags = updatedArrangerFlags | 0x40000;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_ProjectorAlertState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_SitDownWithAgentState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_projectorturnedon:
        M11_M11_Partyarranger_SitDownWithAgentState_on_evm11_projectorturnedon(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
} M11_M11_Partyarranger_SitDownWithAgentState_run_Children;

f32 M11_M11_Partyarranger_SitDownWithAgentState_run(ScriptState *pSS) {
    LocalVarEntry *position;
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_SitDownWithAgentState_run_Frame *frame;
    volatile M11_M11_Partyarranger_SitDownWithAgentState_run_Frame *vframe;
    Alllevels_Human_SitDownWithAnimations_Frame *next;
    LocalVarEntry *child;
    f32 now;
    v3 *direction;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_SitDownWithAgentState_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Partyarranger_SitDownWithAgentState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_SitDownWithAgentState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_SitDownWithAgentState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->agentciaRef, MSG_evm11_arrangercommingbackforcuddle, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        direction = &frame->direction;
        position = (LocalVarEntry *)&frame->destinationX;
        frame->usePointRef = pScriptVariables->usePoint;
        ScriptImports.Zgeom__Getposdir(vframe->usePointRef, (v3 *)position, direction);
        ScriptImports.Math__Vscalar(direction, direction, -130.0f);
        ScriptImports.Math__Vadd((v3 *)position, (v3 *)position, direction);
        *(volatile s32 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination.x = vframe->destinationX;
        *(volatile u32 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination.y = vframe->destinationY;
        *(volatile s32 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination.z = vframe->destinationZ;
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 3:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        pScriptVariables->idleState = &M11_M11_Partyarranger_PrepareShowState;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        pScriptVariables->sitDownStarted = 1;
        now = ScriptImports.Engine__Gettime();
        next = (Alllevels_Human_SitDownWithAnimations_Frame *)pFrame->m_pNextVariables;
        {
            Alllevels_Human_SitDownWithAnimations_Frame *args = (Alllevels_Human_SitDownWithAnimations_Frame *)next;
            args->duration = 0;
            args->usePoint = pScriptVariables->usePoint;
        }
        pScriptVariables->agentCheckTime = (f32)(now + 60.0f);
        next->bodyPosition = 0;
        *(u8 *)&next->frameFlags = (u8) * (u8 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)next)->result & 0xFE;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_SitDownWithAnimations_fc);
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

typedef union {
    M11_M11_Partyarranger_SendCommandToListedScripts_Frame M11_M11_Partyarranger_SendCommandToListedScripts;
    ScriptSendPerceptionFrame SendPerception;
} M11_M11_Partyarranger_ReportHitmanPerception_Children;

f32 M11_M11_Partyarranger_ReportHitmanPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Partyarranger_ReportHitmanPerception_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Partyarranger_ReportHitmanPerception_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_ReportHitmanPerception_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_ReportHitmanPerception_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->reactionFlags & 1) {
            __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partyarranger_SendCommandToListedScripts_fc);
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
} M11_M11_Partyarranger_root_enter_Children;

f32 M11_M11_Partyarranger_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_root_enter_Frame *frame;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->cuddleStartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cuddle_Start");
        pScriptVariables->cuddleAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cuddle");
        pScriptVariables->sitDownFrontAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitDownFront");
        pScriptVariables->standTalkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Stand_Talk");
        pScriptVariables->drawPropsAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Draw_Sword");
        pScriptVariables->attackIdle = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Attack_Idle");
        pScriptVariables->attack01Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Attack_01");
        pScriptVariables->attack2 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Attack_02");
        pScriptVariables->attack3 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Attack_03");
        pScriptVariables->comboAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Combo");
        pScriptVariables->combo02Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Combo_02");
        pScriptVariables->pyroOnFireAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pyro_OnFire");
        pScriptVariables->pyroFireballLeftAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pyro_Fireball_Left");
        pScriptVariables->pyroFireballRightAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pyro_Fireball_Right");
        pScriptVariables->pyroHappyAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pyro_Happy");
        pScriptVariables->pyroRaiseHellAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pyro_Raise_Hell");
        pScriptVariables->pyroWaitAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pyro_Wait");
        pScriptVariables->sweepLAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sweep_L");
        pScriptVariables->sweepRAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sweep_R");
        pScriptVariables->pyroStartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pyro_Start");
        pScriptVariables->pyro360Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pyro_360");
        pScriptVariables->attackSpeed = 2.0f;
        pScriptVariables->agentciaScript = 0;
        pScriptVariables->returnState2 = 0;
        pScriptVariables->showReadyProgress = 0;
        pScriptVariables->agentDialogLine = 0;
        pScriptVariables->agentCheckTime = 0.0f;
        pScriptVariables->activeAnim = 0;
        pScriptVariables->unknown2A4 = 0;
        pScriptVariables->returnState3 = 0;
        pScriptVariables->agentArrived = 0;
        pScriptVariables->flag2A0_24 = 0;
        pScriptVariables->agentCuddleReceived = 0;
        pScriptVariables->agentCuddling = 0;
        pScriptVariables->pyroValveFixed = 0;
        pScriptVariables->flag2A0_17 = 1;
        pScriptVariables->hitmanInVipRoom = 0;
        pScriptVariables->flag2A0_8 = 0;
        pScriptVariables->sitDownStarted = 1;
        pScriptVariables->flag2A0_20 = 1;
        pScriptVariables->flag2A0_16 = 0;
        pScriptVariables->hitmanAtPyroShow = 0;
        pScriptVariables->projectorTurnedOn = 0;
        pScriptVariables->flag2A0_13 = 0;
        pScriptVariables->projectorAlertActive = 0;
        pScriptVariables->hitmanInProjectorRoom = 0;
        pScriptVariables->flag2A0_18 = 0;
        pScriptVariables->flag2A0_22 = 0;
        pScriptVariables->pyroEffectsActive = 0;
        pScriptVariables->flag2A0_4 = 1;
        pScriptVariables->agentciaScript = SF.FindScriptStateByRef(pScriptVariables->agentciaRef, "m11.m11_agentcia");
        pScriptVariables->ignoreNotoriety = 1;
        pScriptVariables->idleState = &M11_M11_Partyarranger_WalkRandomWaypointsState;
        pScriptVariables->metakeyframenr2 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pyroFireballLeftAnim, eMeta_SHOOT_START);
        pScriptVariables->metakeyframenr3 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pyroFireballRightAnim, eMeta_SHOOT_START);
        pScriptVariables->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pyroRaiseHellAnim, eMeta_SHOOT_START);
        pScriptVariables->metakeyframenr4 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pyroStartAnim, eMeta_SHOOT_START);
        pScriptVariables->hitpoints = ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis);
        pScriptVariables->propsDrawn = 0;
        pScriptVariables->flag2A0_9 = 0;
        ScriptImports.Item__Hideitem(pScriptVariables->leftPropItem);
        ScriptImports.Item__Hideitem(pScriptVariables->rightPropItem);
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->combinedPropItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->attachResult = (frame->attachResult & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.M11Levelcontrol__Setarranger(pSS->m_rThis);
        ScriptImports.M11Levelcontrol__Additemforcolicheck(pScriptVariables->leftPropItem, pSS->m_rThis, 98.145f);
        ScriptImports.M11Levelcontrol__Additemforcolicheck(pScriptVariables->rightPropItem, pSS->m_rThis, 83.554f);
        pScriptVariables->damageCount = 0;
        pScriptVariables->hitmanReported = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_IsWearingAllowedDisguise(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Partyarranger_Variables *variables = pSS->m_pScriptVariables;
    M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame *frame = (M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame *)pFrame;
    volatile M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame *saved = (volatile M11_M11_Partyarranger_IsWearingAllowedDisguise_Frame *)pFrame;
    REF disguise;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->disguiseIndex = 0;
    case 2:
    case 4:
checkDisguise:
        if ((s8)saved->disguiseIndex >= ScriptImports.Zlist__Getcount(variables->allowedDisguises)) {
            goto noDisguise;
        }
        disguise = ScriptImports.Zlist__Getref(variables->allowedDisguises, (s8)saved->disguiseIndex);
        if (disguise == ScriptImports.Silevelcontrol__Getcurrenthitmansuit()) {
            frame->found = 1;
            break;
        }
    case 3:
        frame->disguiseIndex = saved->disguiseIndex + 1;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
        goto checkDisguise;
    case 5:
noDisguise:
        frame->found = 0;
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Partyarranger_Imports(ScriptState *pSS) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->agentciaRef, sizeof(pScriptVariables->agentciaRef));
    SF.Input(&pScriptVariables->importedRef368, sizeof(pScriptVariables->importedRef368));
    SF.Input(&pScriptVariables->importedRef364, sizeof(pScriptVariables->importedRef364));
    SF.Input(&pScriptVariables->importedRef36C, sizeof(pScriptVariables->importedRef36C));
    SF.Input(&pScriptVariables->afterShowPrepareState, sizeof(pScriptVariables->afterShowPrepareState));
    SF.Input(&pScriptVariables->approachTarget, sizeof(pScriptVariables->approachTarget));
    SF.Input(&pScriptVariables->importedRef38C, sizeof(pScriptVariables->importedRef38C));
    SF.Input(&pScriptVariables->randomPickList, sizeof(pScriptVariables->randomPickList));
    SF.Input(&pScriptVariables->usePoint, sizeof(pScriptVariables->usePoint));
    SF.Input(&pScriptVariables->entryArea, sizeof(pScriptVariables->entryArea));
    SF.Input(&pScriptVariables->requiredSuit, sizeof(pScriptVariables->requiredSuit));
    SF.Input(&pScriptVariables->showGoToSeeList, sizeof(pScriptVariables->showGoToSeeList));
    SF.Input(&pScriptVariables->pyroScript, sizeof(pScriptVariables->pyroScript));
    SF.Input(&pScriptVariables->geomRef, sizeof(pScriptVariables->geomRef));
    SF.Input(&pScriptVariables->importedRef388, sizeof(pScriptVariables->importedRef388));
    SF.Input(&pScriptVariables->importedRef35C, sizeof(pScriptVariables->importedRef35C));
    SF.Input(&pScriptVariables->importedRef348, sizeof(pScriptVariables->importedRef348));
    SF.Input(&pScriptVariables->importedRef34C, sizeof(pScriptVariables->importedRef34C));
    SF.Input(&pScriptVariables->showController, sizeof(pScriptVariables->showController));
    SF.Input(&pScriptVariables->resourceId, sizeof(pScriptVariables->resourceId));
    SF.Input(&pScriptVariables->listedScripts, sizeof(pScriptVariables->listedScripts));
    SF.Input(&pScriptVariables->allowedDisguises, sizeof(pScriptVariables->allowedDisguises));
    SF.Input(&pScriptVariables->combinedPropItem, sizeof(pScriptVariables->combinedPropItem));
    SF.Input(&pScriptVariables->leftPropItem, sizeof(pScriptVariables->leftPropItem));
    SF.Input(&pScriptVariables->rightPropItem, sizeof(pScriptVariables->rightPropItem));
    SF.Input(&pScriptVariables->sceneMarker, sizeof(pScriptVariables->sceneMarker));
}

void M11_M11_Partyarranger_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 showReadyProgress;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->area == pScriptVariables->entryArea) && (pScriptVariables->arrangerFlags & 0x10) && (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == pScriptVariables->requiredSuit) && (pScriptVariables->perception.level == eInterestlevel_Neutral) && (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) && (ScriptImports.Dialog__Isplaying() == 0)) {
        if ((pScriptVariables->showReadyProgress == 0) && (pScriptVariables->arrangerFlags & 0x1000)) {
            pScriptVariables->showReadyProgress = 1;
        }
        showReadyProgress = pScriptVariables->showReadyProgress;
        if (((showReadyProgress == 0) && !(pScriptVariables->arrangerFlags & 0x1000)) || ((showReadyProgress > 0) && (pScriptVariables->arrangerFlags & 0x1000))) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_MeetHitmanDialogState;
            __ob_rt_call_state(pSS, stateFrame, 0x10, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 updatedArrangerFlags;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    updatedArrangerFlags = pScriptVariables->arrangerFlags | 0x2000;
    pScriptVariables->arrangerFlags = updatedArrangerFlags;
    if ((updatedArrangerFlags & 0x80000) && ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_ProjectorAlertState;
        __ob_rt_call_state(pSS, stateFrame, 0x12, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->flag2A0_13 = 0;
}

void M11_M11_Partyarranger_on_evm11hminpyroshow(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanAtPyroShow = 1;
}

void M11_M11_Partyarranger_on_evm11hmoutpyroshow(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanAtPyroShow = 0;
}

void M11_M11_Partyarranger_on_evm11_agentarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->agentArrived = 1;
}

void M11_M11_Partyarranger_on_evm11_agentcuddle(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->agentCuddling = 1;
}

void M11_M11_Partyarranger_on_evm11_agentdialog(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm11_agentdialog_Payload *payload = pData;
    ((M11_M11_Partyarranger_Variables *)pSS->m_pScriptVariables)->agentDialogLine = payload->agentDialogLine;
}

void M11_M11_Partyarranger_on_evm11_agentinviproom(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->agentCuddling = 1;
}

void M11_M11_Partyarranger_on_evm11_hitmaninprojectorroomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInProjectorRoom = 1;
}

void M11_M11_Partyarranger_on_evm11_hitmaninprojectorroomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInProjectorRoom = 0;
}

void M11_M11_Partyarranger_on_evm11_hitmanviproomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInVipRoom = 1;
}

void M11_M11_Partyarranger_on_evm11_hitmanviproomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInVipRoom = 0;
}

void M11_M11_Partyarranger_on_evm11_projectorturnedoff(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->arrangerFlags &= 0xFFF7FFFF;
}

void M11_M11_Partyarranger_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 updatedArrangerFlags;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    updatedArrangerFlags = pScriptVariables->arrangerFlags | 0x80000;
    pScriptVariables->arrangerFlags = updatedArrangerFlags;
    if ((pScriptVariables->actorFlags & HUMAN_FLAG_IGNORES_RESERVATIONS) && !(updatedArrangerFlags & 0x4000)) {
        pScriptVariables->arrangerFlags = updatedArrangerFlags | 0x40000;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_ProjectorAlertState;
        __ob_rt_call_state(pSS, stateFrame, 0x11, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_on_evm11_pyrodone(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm11_pyrodone_Payload *payload = pData;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->arrangerFlags = (pScriptVariables->arrangerFlags & 0xFFEFFFFF) | ((payload->isDone & 1) << 0x14);
}

void M11_M11_Partyarranger_on_evm11_pyrovalvefixed(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pyroValveFixed = 1;
}

void M11_M11_Partyarranger_on_ev_m11pyroeffectsactive(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyroeffectsactive_Payload *payload = pData;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pyroEffectsActive = payload->pyroEffectsActive;
}

void M11_M11_Partyarranger_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    struct PartyArrangerVars {
        u8 pad_000[0x2A0];
        u32 flags;
    };
    struct SenderMessage {
        REF sender;
    };
    struct ReactionCallFrame {
        LocalVarEntry header;
        u8 reactionFlags;
        u8 pad_15[3];
    };
    typedef char check_pa_0b0e34_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x2A4 && sizeof(struct SenderMessage) == 4 && sizeof(struct ReactionCallFrame) == 0x18)) ? 1 : -1];

    volatile u8 canReact;
    const M11_M11_Partyarranger_Variables *vars = pSS->m_pScriptVariables;
    LocalVarEntry *callFrame = SF.Alloc(sizeof(struct ReactionCallFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 0x13, &M11_M11_Partyarranger_IsHitmanSuitAccepted_fc);
    canReact = ((M11_M11_Partyarranger_ReportHitmanPerception_Frame *)callFrame)->reactionFlags;
    if (((const struct SenderMessage *)pData)->sender == Alllevels_Perceptionconverter_savedHitman &&
        (vars->arrangerFlags & 0x400U) != 0 &&
        canReact != 0) {
        ((volatile M11_M11_Partyarranger_ReportHitmanPerception_Frame *)callFrame)->reactionFlags |= 1U;
        __ob_rt_call(pSS, callFrame, 0x14, &M11_M11_Partyarranger_ReportHitmanPerception_fc);
    } else if (pSS->m_pMessageHandler != NULL) {
        do {
            const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
            void (*process)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
            pSS->m_pMessageHandler = handler->m_pParentCreator;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        } while (pSS->m_pMessageHandler != NULL);
    }
    SF.Free(callFrame);
}

void M11_M11_Partyarranger_on_pausescript(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M11_M11_Partyarranger_on_unpausescript(ScriptState *pSS, ZMSG msg, void *pData) {
}

typedef union {
    LocalVarEntry header;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
} M11_M11_Partyarranger_EnterIdle_Children;

f32 M11_M11_Partyarranger_EnterIdle(ScriptState *pSS) {
    Alllevels_Human_HolsterWeapon_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_EnterIdle_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_EnterIdle_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->weaponType != 0 && (pScriptVariables->actorFlags & HUMAN_FLAG_WEAPON_DRAWN)) {
            next = (Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables;
            *(u8 *)&next->frameFlags = *(u8 *)&next->frameFlags & 0xFE;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
            return SC_CONTINUE;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armed_EnterIdle_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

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
        pScriptVariables->flag2A0_22 = 0;
        SF.SendScriptCommand(pScriptVariables->agentciaRef, MSG_evm11_arrangerdonecuddle, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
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

void M11_M11_Partyarranger_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M11_M11_Partyarranger_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M11_M11_Partyarranger_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_unpausescript:
        M11_M11_Partyarranger_on_unpausescript(pSS, msg, pData);
        return;
    case MSG_pausescript:
        M11_M11_Partyarranger_on_pausescript(pSS, msg, pData);
        return;
    case MSG_evm11_projectorturnedon:
        M11_M11_Partyarranger_on_evm11_projectorturnedon(pSS, msg, pData);
        return;
    case MSG_checkinsideroomleave:
        M11_M11_Partyarranger_on_checkinsideroomleave(pSS, msg, pData);
        return;
    case MSG_evm11_hitmaninprojectorroomleave:
        M11_M11_Partyarranger_on_evm11_hitmaninprojectorroomleave(pSS, msg, pData);
        return;
    case MSG_evm11_hitmaninprojectorroomenter:
        M11_M11_Partyarranger_on_evm11_hitmaninprojectorroomenter(pSS, msg, pData);
        return;
    case MSG_evm11_projectorturnedoff:
        M11_M11_Partyarranger_on_evm11_projectorturnedoff(pSS, msg, pData);
        return;
    case MSG_checkinsideroomenter:
        M11_M11_Partyarranger_on_checkinsideroomenter(pSS, msg, pData);
        return;
    case MSG_evm11_pyrovalvefixed:
        M11_M11_Partyarranger_on_evm11_pyrovalvefixed(pSS, msg, pData);
        return;
    case MSG_evm11_agentdialog:
        M11_M11_Partyarranger_on_evm11_agentdialog(pSS, msg, pData);
        return;
    case MSG_evm11_agentinviproom:
        M11_M11_Partyarranger_on_evm11_agentinviproom(pSS, msg, pData);
        return;
    case MSG_evm11_agentcuddle:
        M11_M11_Partyarranger_on_evm11_agentcuddle(pSS, msg, pData);
        return;
    case MSG_evm11hminpyroshow:
        M11_M11_Partyarranger_on_evm11hminpyroshow(pSS, msg, pData);
        return;
    case MSG_evm11_hitmanviproomleave:
        M11_M11_Partyarranger_on_evm11_hitmanviproomleave(pSS, msg, pData);
        return;
    case MSG_ev_m11pyroeffectsactive:
        M11_M11_Partyarranger_on_ev_m11pyroeffectsactive(pSS, msg, pData);
        return;
    case MSG_evm11_pyrodone:
        M11_M11_Partyarranger_on_evm11_pyrodone(pSS, msg, pData);
        return;
    case MSG_evm11hmoutpyroshow:
        M11_M11_Partyarranger_on_evm11hmoutpyroshow(pSS, msg, pData);
        return;
    case MSG_evm11_hitmanviproomenter:
        M11_M11_Partyarranger_on_evm11_hitmanviproomenter(pSS, msg, pData);
        return;
    case MSG_evm11_agentarrived:
        M11_M11_Partyarranger_on_evm11_agentarrived(pSS, msg, pData);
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

f32 M11_M11_Partyarranger_WalkRandomWaypointsState_enter(ScriptState *pSS) {
    enum {
        AgentArrived = 1u << 1,
        HitmanInVipRoom = 1u << 12
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partyarranger_Variables *variables = pSS->m_pScriptVariables;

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
        variables->idleState = pSS->m_pStateController;
        variables->returnState2 = pSS->m_pStateController;
        if (variables->arrangerFlags & AgentArrived) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target =
                &M11_M11_Partyarranger_ApproachTargetState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        if (variables->arrangerFlags & HitmanInVipRoom) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target =
                &M11_M11_Partyarranger_ApproachTargetState;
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

void M11_M11_Partyarranger_WalkRandomWaypointsState_on_evm11_agentarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_ApproachTargetState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_WalkRandomWaypointsState_on_evm11_hitmanviproomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->hitmanInVipRoom = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_ApproachTargetState;
    __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_WalkRandomWaypointsState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_agentarrived:
        M11_M11_Partyarranger_WalkRandomWaypointsState_on_evm11_agentarrived(pSS, MSG_evm11_agentarrived, pData);
        return;
    case MSG_evm11_hitmanviproomenter:
        M11_M11_Partyarranger_WalkRandomWaypointsState_on_evm11_hitmanviproomenter(pSS, MSG_evm11_hitmanviproomenter, pData);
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
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_WalkRandomWaypointsState_run_Children;

f32 M11_M11_Partyarranger_WalkRandomWaypointsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Partyarranger_WalkRandomWaypointsState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Partyarranger_WalkRandomWaypointsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_WalkRandomWaypointsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_WalkRandomWaypointsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->index = 0;
    case 2:
    case 6:
loop_check:
        if ((s8)vframe->index < 2) {
            vframe->randomPickList = pScriptVariables->randomPickList;
            vframe->rndref = ScriptImports.Zlist__Getrndref(vframe->randomPickList);
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = vframe->rndref;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_PrepareShowState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        vframe->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
        vframe->index = vframe->index + 1;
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

f32 M11_M11_Partyarranger_PlayRelaxedStandAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        *(u16 *)&next->clip = pScriptVariables->standTalkAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlayTalkingAnimation_Frame Alllevels_Human_PlayTalkingAnimation;
} M11_M11_Partyarranger_PlayRandomTalkGesture_Children;

f32 M11_M11_Partyarranger_PlayRandomTalkGesture(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_PlayRandomTalkGesture_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_PlayRandomTalkGesture_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) == pScriptVariables->combinedPropItem) {
            next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            *(u16 *)&next->clip = pScriptVariables->standTalkAnim;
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlayTalkingAnimation_Frame Alllevels_Human_PlayTalkingAnimation;
} M11_M11_Partyarranger_PlayTalkingAnimation_Children;

f32 M11_M11_Partyarranger_PlayTalkingAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_PlayTalkingAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_PlayTalkingAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) == pScriptVariables->combinedPropItem) {
            next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            next->clip = pScriptVariables->standTalkAnim;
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

f32 M11_M11_Partyarranger_DrawPropsState_F189(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_DrawPropsState_F189_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_DrawPropsState_F189_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pyroStartAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)pScriptVariables->metakeyframenr4;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyrobackburst, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroStartAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr4;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.1f;
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_PyroAccidentState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_PyroAccidentState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->flags &= 0xFE;
        ScriptImports.Silevelcontrol__Incaccidentkill(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Partyarranger_PyroAccidentState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M11_M11_Partyarranger_PyroAccidentState_on_evm11hminpyroshow(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    *(s32 *)&pScriptVariables->arrangerFlags = pScriptVariables->arrangerFlags | 0x800;
    if (((M11_M11_Partyarranger_PyroAccidentState_Variables *)pSS->m_pStateVariables)->flags & 1) {
        SF.SendCommand(Alllevels_Perceptionconverter_savedHitman, MSG_forcedie, NULL, pSS->m_rThis);
    }
}

void M11_M11_Partyarranger_PyroAccidentState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M11_M11_Partyarranger_PyroAccidentState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M11_M11_Partyarranger_PyroAccidentState_on_perception(pSS, msg, pData);
        return;
    case MSG_evm11hminpyroshow:
        M11_M11_Partyarranger_PyroAccidentState_on_evm11hminpyroshow(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M11_M11_Partyarranger_PyroAccidentState_on_actordamage(pSS, msg, pData);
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
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame Alllevels_Basefunc_StartEventCameraWithPosition;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
    M11_M11_Partyarranger_DrawPropsState_F191_Frame M11_M11_Partyarranger_DrawPropsState_F191;
    M11_M11_Partyarranger_StartGuestsClapping_Frame M11_M11_Partyarranger_StartGuestsClapping;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_PyroAccidentState_run_Children;

f32 M11_M11_Partyarranger_PyroAccidentState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyArrangerVars {
        u32 baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, arrangerFlags) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, lastVisualFlags)];
        u32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, importedRef348) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2A4)];
        u32 pyroParamA;
        u32 pyroParamB;
        u8 pad_350[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, pyroScript) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, showController)];
        REF pyroController;
        u8 pad_358[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, importedRef368) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, showGoToSeeList)];
        REF stageAnchor;
        u8 pad_36C[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, pyroOnFireAnim) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, importedRef36C)];
        anim burnAnim;
    };
    struct PyroStateVars {
        u8 flags;
    };
    struct PyroShowFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile REF stageAnchor;
        v3 faceDir;
        v3 stageDir;
        v3 stagePos;
    };
    struct PyroFxArgs {
        LocalVarEntry header;
        s32 mode;
        f32 duration;
        u32 paramA;
        u32 paramB;
        f32 paramC;
    };
    struct StageStepArgs {
        LocalVarEntry header;
        s32 mode;
    };
    struct ClapArgs {
        LocalVarEntry header;
        u8 flags;
    };
    struct FaceDirArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        v3 dir;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_pa_s19_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x3E0 && sizeof(struct PyroShowFrame) == 0x40 && sizeof(struct PyroFxArgs) == 0x28 && sizeof(struct FaceDirArgs) == 0x28 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PartyArrangerVars *vars = (const struct PartyArrangerVars *)pSS->m_pScriptVariables;
    M11_M11_Partyarranger_PyroAccidentState_Variables *stateVars = pSS->m_pStateVariables;
    struct PyroShowFrame *frame = (struct PyroShowFrame *)pFrame;
    volatile struct PyroShowFrame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partyarranger_PyroAccidentState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_PyroAccidentState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->flags.b1 = (0.5f < ScriptImports.Engine__Random()) ? 1 : 0;
        if ((vars->baseFlags & 0x8000U) == 0 && (vars->flags & 0x80U) != 0) {
            volatile struct PyroFxArgs *args = (volatile struct PyroFxArgs *)pFrame->m_pNextVariables;
            args->paramB = vars->pyroParamB;
            args->paramA = vars->pyroParamA;
            args->mode = 1;
            args->duration = 8.0f;
            args->paramC = 0.0f;
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
            return SC_CONTINUE;
        }
    case 2:
        SF.SendScriptCommand(vars->pyroController, MSG_ev_m11pyrofixshow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((struct StageStepArgs *)pFrame->m_pNextVariables)->mode = 1;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_DrawPropsState_F191_fc);
        return SC_CONTINUE;
    case 4:
        stateVars->flags |= 1U;
        if ((vars->flags & 0x800U) != 0) {
            SF.SendCommand(Alllevels_Perceptionconverter_savedHitman, MSG_forcedie, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 5:
        ((struct ClapArgs *)pFrame->m_pNextVariables)->flags |= 1U;
        __ob_rt_call(pSS, pFrame, 6, &M11_M11_Partyarranger_StartGuestsClapping_fc);
        return SC_CONTINUE;
    case 6:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm11_burnarranger, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7: {
        volatile struct FaceDirArgs *args;
        frame->stageAnchor = vars->stageAnchor;
        ScriptImports.Zgeom__Getposdir(frame->stageAnchor, &frame->stagePos, &frame->stageDir);
        if (frame->flags.b1) {
            vframe->faceDir.z = vframe->stageDir.x;
            vframe->faceDir.x = vframe->stageDir.z;
            vframe->faceDir.y = vframe->stageDir.y;
            vframe->faceDir.x = -vframe->faceDir.x;
        } else {
            vframe->faceDir.z = vframe->stageDir.x;
            vframe->faceDir.x = vframe->stageDir.z;
            vframe->faceDir.y = vframe->stageDir.y;
            vframe->faceDir.z = -vframe->faceDir.z;
        }
        args = (volatile struct FaceDirArgs *)pFrame->m_pNextVariables;
        args->dir = *(const volatile v3 *)&frame->faceDir;
        args->flags.b0 = 1;
        ((volatile struct FaceDirArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct PlayAnimArgs *args;
        frame->flags.b0 = ((const struct FaceDirArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Math__Vneg(&frame->faceDir);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, &frame->stagePos, &frame->faceDir);
        stateVars->flags &= (u8)~1U;
        args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->burnAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 9:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            SC_VIRTUAL_STATE(pSS, VState_DeadState);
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    M11_M11_Partyarranger_PlayRaiseHellPyroEarly_Frame M11_M11_Partyarranger_PlayRaiseHellPyroEarly;
    M11_M11_Partyarranger_StartGuestsClapping_Frame M11_M11_Partyarranger_StartGuestsClapping;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_PyroHappyEndState_run_Children;

f32 M11_M11_Partyarranger_PyroHappyEndState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *next;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next2;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_PyroHappyEndState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_PyroHappyEndState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M11_M11_Partyarranger_PlayRaiseHellPyroEarly_Frame *)pFrame->m_pNextVariables)->messageData = 1;
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partyarranger_PlayRaiseHellPyroEarly_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next2->clip = pScriptVariables->pyroHappyAnim;
        next2->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        *(u8 *)&((M11_M11_Partyarranger_StartGuestsClapping_Frame *)next)->frameFlags = (u8) * (u8 *)&((M11_M11_Partyarranger_StartGuestsClapping_Frame *)next)->frameFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_StartGuestsClapping_fc);
        return SC_CONTINUE;
    case 4:
        nextState = pScriptVariables->returnState2;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M11_M11_Partyarranger_DrawPropsState_F187_Frame M11_M11_Partyarranger_DrawPropsState_F187;
    M11_M11_Partyarranger_DrawPropsState_F188_Frame M11_M11_Partyarranger_DrawPropsState_F188;
    M11_M11_Partyarranger_DrawPropsState_F189_Frame M11_M11_Partyarranger_DrawPropsState_F189;
    M11_M11_Partyarranger_DrawPropsState_F190_Frame M11_M11_Partyarranger_DrawPropsState_F190;
    M11_M11_Partyarranger_DrawPropsState_F192_Frame M11_M11_Partyarranger_DrawPropsState_F192;
    M11_M11_Partyarranger_DrawPropsState_F193_Frame M11_M11_Partyarranger_DrawPropsState_F193;
    M11_M11_Partyarranger_PlayFireballLeftPyro_Frame M11_M11_Partyarranger_PlayFireballLeftPyro;
    M11_M11_Partyarranger_PlayFireballRightPyro_Frame M11_M11_Partyarranger_PlayFireballRightPyro;
    M11_M11_Partyarranger_PlayPyro360_Frame M11_M11_Partyarranger_PlayPyro360;
    M11_M11_Partyarranger_PlayPyroStart_Frame M11_M11_Partyarranger_PlayPyroStart;
    M11_M11_Partyarranger_PlayRaiseHellPyro_Frame M11_M11_Partyarranger_PlayRaiseHellPyro;
    M11_M11_Partyarranger_PlayRaiseHellPyroAlternate_Frame M11_M11_Partyarranger_PlayRaiseHellPyroAlternate;
    M11_M11_Partyarranger_PlaySweepLeftPyro_Frame M11_M11_Partyarranger_PlaySweepLeftPyro;
    M11_RunFollowUpAfterMove_Frame Alllevels_Basefunc_WaitForMovementToFinish;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_PyroShowState_run_Children;

f32 M11_M11_Partyarranger_PyroShowState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef union {
        u32 raw;
        struct {
            u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
            u32 b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
            u32 b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1;
            u32 b24 : 1, b25 : 1, b26 : 1, b27 : 1, b28 : 1, b29 : 1, b30 : 1, b31 : 1;
        } bits;
    } FlagBits32;
    struct PartyArrangerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, arrangerFlags)];
        FlagBits32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, importedRef364) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2A4)];
        REF stageLeftSpot;
        REF stageCenterSpot;
        REF stageRightSpot;
        u8 pad_370[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, pyroWaitAnim) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, geomRef)];
        anim bowAnim;
    };
    struct ShowRoutineFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        s32 leftMoveResult;
        s32 rightMoveResult;
        s32 centerReturnResult;
        SC_POINTER_TYPED_WORD(void *)centerEntryResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct ShowCueArgs {
        LocalVarEntry header;
        s32 cueId;
    };
    struct StageLookArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF target;
    };
    struct StageWalkArgs {
        LocalVarEntry header;
        s32 result;
        sptr mode;
    };
    struct FaceSpotArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        REF target;
    };
    struct StageCueFlagsArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        s32 cueId;
    };
    typedef char check_pa_s21_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x3E0 && sizeof(struct ShowRoutineFrame) == 0x28 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct FaceSpotArgs) == 0x20 && sizeof(struct StageCueFlagsArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(M11_M11_Partyarranger_PyroShowState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyArrangerVars *vars = (struct PartyArrangerVars *)pSS->m_pScriptVariables;
    struct ShowRoutineFrame *frame = (struct ShowRoutineFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToLocation)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
        }
        virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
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
        volatile struct MoveToSpotArgs *args = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        args->target = vars->stageCenterSpot;
        args->callback = NULL;
        args->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlayAnimArgs *args;
        frame->centerEntryResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        vars->flags.bits.b4 = 0;
        args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->bowAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->bowAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 0;
        __ob_rt_call(pSS, pFrame, 5, &M11_M11_Partyarranger_DrawPropsState_F189_fc);
        return SC_CONTINUE;
    case 5:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 0;
        __ob_rt_call(pSS, pFrame, 6, &M11_M11_Partyarranger_PlayRaiseHellPyro_fc);
        return SC_CONTINUE;
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
    case 7:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 0;
        __ob_rt_call(pSS, pFrame, 8, &M11_M11_Partyarranger_DrawPropsState_F192_fc);
        return SC_CONTINUE;
    case 8:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 0;
        __ob_rt_call(pSS, pFrame, 9, &M11_M11_Partyarranger_PlayFireballRightPyro_fc);
        return SC_CONTINUE;
    case 9:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 0;
        __ob_rt_call(pSS, pFrame, 10, &M11_M11_Partyarranger_PlayPyroStart_fc);
        return SC_CONTINUE;
    case 10:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 2;
        __ob_rt_call(pSS, pFrame, 11, &M11_M11_Partyarranger_DrawPropsState_F188_fc);
        return SC_CONTINUE;
    case 11:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 1;
        __ob_rt_call(pSS, pFrame, 12, &M11_M11_Partyarranger_PlayPyroStart_fc);
        return SC_CONTINUE;
    case 12:
        ((struct StageLookArgs *)pFrame->m_pNextVariables)->target = vars->stageLeftSpot;
        __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToLocation));
        return SC_CONTINUE;
    case 13: {
        struct StageWalkArgs *args = (struct StageWalkArgs *)pFrame->m_pNextVariables;
        frame->flags.b0 = ((const struct StageLookArgs *)args)->result.b0;
        args->mode = 0;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    }
    case 14: {
        volatile struct FaceSpotArgs *args = (volatile struct FaceSpotArgs *)pFrame->m_pNextVariables;
        REF target = vars->stageLeftSpot;
        frame->leftMoveResult = ((const struct StageWalkArgs *)args)->result;
        args->target = target;
        args->flags.b0 = 1;
        ((volatile struct FaceSpotArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 15, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 15: {
        struct ShowCueArgs *args = (struct ShowCueArgs *)pFrame->m_pNextVariables;
        frame->flags.b1 = ((const struct FaceSpotArgs *)args)->result.b0;
        args->cueId = 0;
        __ob_rt_call(pSS, pFrame, 16, &M11_M11_Partyarranger_PlaySweepLeftPyro_fc);
        return SC_CONTINUE;
    }
    case 16:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 1;
        __ob_rt_call(pSS, pFrame, 17, &M11_M11_Partyarranger_DrawPropsState_F187_fc);
        return SC_CONTINUE;
    case 17:
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->flags.b0 = 0;
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->cueId = 0;
        __ob_rt_call(pSS, pFrame, 18, &M11_M11_Partyarranger_DrawPropsState_F193_fc);
        return SC_CONTINUE;
    case 18:
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->flags.b0 = 0;
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->cueId = 0;
        __ob_rt_call(pSS, pFrame, 19, &M11_M11_Partyarranger_PlayFireballLeftPyro_fc);
        return SC_CONTINUE;
    case 19:
        ((struct StageLookArgs *)pFrame->m_pNextVariables)->target = vars->stageRightSpot;
        __ob_rt_call(pSS, pFrame, 20, SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToLocation));
        return SC_CONTINUE;
    case 20: {
        struct StageWalkArgs *args = (struct StageWalkArgs *)pFrame->m_pNextVariables;
        frame->flags.b2 = ((const struct StageLookArgs *)args)->result.b0;
        args->mode = 0;
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    }
    case 21: {
        volatile struct FaceSpotArgs *args = (volatile struct FaceSpotArgs *)pFrame->m_pNextVariables;
        REF target = vars->stageRightSpot;
        frame->rightMoveResult = ((const struct StageWalkArgs *)args)->result;
        args->target = target;
        args->flags.b0 = 1;
        ((volatile struct FaceSpotArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 22, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 22: {
        volatile struct StageCueFlagsArgs *args = (volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables;
        frame->flags.b3 = ((const struct FaceSpotArgs *)args)->result.b0;
        args->flags.b0 = 1;
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->cueId = 2;
        __ob_rt_call(pSS, pFrame, 23, &M11_M11_Partyarranger_DrawPropsState_F193_fc);
        return SC_CONTINUE;
    }
    case 23:
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->flags.b0 = 1;
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->cueId = 1;
        __ob_rt_call(pSS, pFrame, 24, &M11_M11_Partyarranger_PlayFireballLeftPyro_fc);
        return SC_CONTINUE;
    case 24:
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->flags.b0 = 0;
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->cueId = 0;
        __ob_rt_call(pSS, pFrame, 25, &M11_M11_Partyarranger_PlayFireballLeftPyro_fc);
        return SC_CONTINUE;
    case 25:
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->flags.b0 = 0;
        ((volatile struct StageCueFlagsArgs *)pFrame->m_pNextVariables)->cueId = 0;
        __ob_rt_call(pSS, pFrame, 26, &M11_M11_Partyarranger_DrawPropsState_F193_fc);
        return SC_CONTINUE;
    case 26: {
        volatile struct MoveToSpotArgs *args = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        args->target = vars->stageCenterSpot;
        args->callback = NULL;
        args->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 27, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 27: {
        volatile struct FaceSpotArgs *args = (volatile struct FaceSpotArgs *)pFrame->m_pNextVariables;
        REF target = vars->stageCenterSpot;
        frame->centerReturnResult = (sptr)((const struct MoveToSpotArgs *)args)->result;
        args->target = target;
        args->flags.b0 = 1;
        ((volatile struct FaceSpotArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 28, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 28: {
        struct ShowCueArgs *args = (struct ShowCueArgs *)pFrame->m_pNextVariables;
        frame->flags.b4 = ((const struct FaceSpotArgs *)args)->result.b0;
        args->cueId = 0;
        __ob_rt_call(pSS, pFrame, 29, &M11_M11_Partyarranger_DrawPropsState_F188_fc);
        return SC_CONTINUE;
    }
    case 29:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 1;
        __ob_rt_call(pSS, pFrame, 30, &M11_M11_Partyarranger_PlayPyro360_fc);
        return SC_CONTINUE;
    case 30:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 2;
        __ob_rt_call(pSS, pFrame, 31, &M11_M11_Partyarranger_PlayRaiseHellPyroAlternate_fc);
        return SC_CONTINUE;
    case 31:
        ((struct ShowCueArgs *)pFrame->m_pNextVariables)->cueId = 1;
        __ob_rt_call(pSS, pFrame, 32, &M11_M11_Partyarranger_DrawPropsState_F190_fc);
        return SC_CONTINUE;
    case 32:
        if ((vars->flags.raw & 0x200000U) != 0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_PyroAccidentState;
            __ob_rt_call_state(pSS, pFrame, 33, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_PyroHappyEndState;
            __ob_rt_call_state(pSS, pFrame, 34, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 33:
        goto done33;
    case 34:
done33:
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

f32 M11_M11_Partyarranger_state18_destroy(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        pScriptVariables->flag2A0_4 = 1;
        messageData = 0;
        SF.SendScriptCommand(pScriptVariables->showController, MSG_evm11_pyroshowonnow, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_PlayRaiseHellPyro(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_PlayRaiseHellPyro_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_PlayRaiseHellPyro_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)pScriptVariables->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyrofrontburst, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.1f;
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_PlayPyro360(ScriptState *pSS) {
    s32 messageData;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_PlayPyro360_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_PlayPyro360_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2A0_20 = 0;
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyroburnaround, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->pyro360Anim;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 0.1f;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_PlayRaiseHellPyroAlternate(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_PlayRaiseHellPyroAlternate_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_PlayRaiseHellPyroAlternate_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)pScriptVariables->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyroburstall, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.1f;
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_DrawPropsState_F192(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_DrawPropsState_F192_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_DrawPropsState_F192_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pyroFireballLeftAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)pScriptVariables->metakeyframenr2;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyrobursteven, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroFireballLeftAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr2;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.1f;
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_PlayFireballRightPyro(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_PlayFireballRightPyro_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_PlayFireballRightPyro_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pyroFireballRightAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)pScriptVariables->metakeyframenr3;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyroburstodd, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroFireballRightAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr3;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.1f;
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_DrawPropsState_F193(ScriptState *pSS) {
    volatile s32 cueAfterPlayback;
    volatile s32 cueWithoutPlayback;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    typedef struct {
        u8 unknown[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, pyroScript)];
        REF pyroScript;
    } PartyVariables;
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_DrawPropsState_F193_Frame *frame;
    const volatile M11_M11_Partyarranger_DrawPropsState_F193_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_DrawPropsState_F193_Frame *)pFrame;
    vframe = (const volatile M11_M11_Partyarranger_DrawPropsState_F193_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->arrangerFlags &= 0xFFEFFFFF;
        if (*(volatile u8 *)&frame->frameFlags & 1) {
            next = pFrame->m_pNextVariables;
            {
                volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
                playback->clip = pScriptVariables->pyroFireballRightAnim;
                playback->mode = ANIMCON_StopMatching;
                playback->from = 0.0f;
                playback->to = (f32)pScriptVariables->metakeyframenr3;
                playback->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        {
            REF sender;
            cueWithoutPlayback = vframe->cueId;
            sender = ((const volatile ScriptState *)pSS)->m_rThis;
            SF.SendScriptCommand(((const volatile PartyVariables *)pScriptVariables)->pyroScript, MSG_ev_m11pyrofireleft, (void *)&cueWithoutPlayback, sender);
        }
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 5)) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
            if (pScriptVariables->arrangerFlags & 0x100000) {
                break;
            }
            result = 0.0f;
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            pFrame->m_lFunctionIndex = 9;
            return 0.1f;
        }
        return 0.0f;
    case 2:
        cueAfterPlayback = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyrofireleft, (void *)&cueAfterPlayback, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroFireballRightAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr3;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 10:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_PlayFireballLeftPyro(ScriptState *pSS) {
    volatile s32 cueAfterPlayback;
    volatile s32 cueWithoutPlayback;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    typedef struct {
        u8 unknown[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, pyroScript)];
        REF pyroScript;
    } PartyVariables;
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_PlayFireballLeftPyro_Frame *frame;
    const volatile M11_M11_Partyarranger_PlayFireballLeftPyro_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_PlayFireballLeftPyro_Frame *)pFrame;
    vframe = (const volatile M11_M11_Partyarranger_PlayFireballLeftPyro_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->arrangerFlags &= 0xFFEFFFFF;
        if (*(volatile u8 *)&frame->frameFlags & 1) {
            next = pFrame->m_pNextVariables;
            {
                volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
                playback->clip = pScriptVariables->pyroFireballLeftAnim;
                playback->mode = ANIMCON_StopMatching;
                playback->from = 0.0f;
                playback->to = (f32)pScriptVariables->metakeyframenr2;
                playback->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        {
            REF sender;
            cueWithoutPlayback = vframe->cueId;
            sender = ((const volatile ScriptState *)pSS)->m_rThis;
            SF.SendScriptCommand(((const volatile PartyVariables *)pScriptVariables)->pyroScript, MSG_ev_m11pyrofireright, (void *)&cueWithoutPlayback, sender);
        }
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 5)) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
            if (pScriptVariables->arrangerFlags & 0x100000) {
                break;
            }
            result = 0.0f;
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            pFrame->m_lFunctionIndex = 9;
            return 0.1f;
        }
        return 0.0f;
    case 2:
        cueAfterPlayback = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyrofireright, (void *)&cueAfterPlayback, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroFireballLeftAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr2;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 10:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_PlayPyroStart(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_PlayPyroStart_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_PlayPyroStart_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pyroStartAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)pScriptVariables->metakeyframenr4;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyroinvmoses, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroStartAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr4;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.1f;
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_DrawPropsState_F188(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_DrawPropsState_F188_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_DrawPropsState_F188_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)pScriptVariables->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyromoses, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.1f;
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_DrawPropsState_F190(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_DrawPropsState_F190_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_DrawPropsState_F190_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)pScriptVariables->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyroraisehell, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.1f;
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_PlaySweepLeftPyro(ScriptState *pSS) {
    s32 messageData;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_PlaySweepLeftPyro_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_PlaySweepLeftPyro_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2A0_20 = 0;
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyrosweepleft, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->sweepLAnim;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 0.1f;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_DrawPropsState_F187(ScriptState *pSS) {
    s32 messageData;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_DrawPropsState_F187_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_DrawPropsState_F187_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2A0_20 = 0;
        messageData = vframe->cueId;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyrosweepright, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->sweepRAnim;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (pScriptVariables->arrangerFlags & 0x100000) {
            break;
        }
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 0.1f;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_PlayRaiseHellPyroEarly(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_PlayRaiseHellPyroEarly_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_PlayRaiseHellPyroEarly_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)pScriptVariables->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->messageData;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyrothegrandfinal, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pyroRaiseHellAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)pScriptVariables->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Partyarranger_DrawPropsState_F191(ScriptState *pSS) {
    s32 messageData;
    volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *next;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partyarranger_DrawPropsState_F191_Frame *vframe;
    LocalVarEntry *child;
    f32 result2;
    s32 resume;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partyarranger_DrawPropsState_F191_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        pScriptVariables->flag2A0_20 = 0;
        next = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = pScriptVariables->pyroRaiseHellAnim;
        next->playbackMode = ANIMCON_StopMatching;
        next->from = 0.0f;
        next->to = (f32)pScriptVariables->metakeyframenr;
        next->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        messageData = vframe->messageData;
        SF.SendScriptCommand(pScriptVariables->pyroScript, MSG_ev_m11pyrothegrandfinal, &messageData, pSS->m_rThis);
        result2 = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 3)) {
            break;
        }
        return 0.0f;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result2 = __ob_rt_return(pSS);
    return result2;
}

f32 M11_M11_Partyarranger_PrepareShowState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = pScriptVariables->returnState2;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M11_M11_Partyarranger_SendShowGoToSeeToListed_Frame M11_M11_Partyarranger_SendShowGoToSeeToListed;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_PrepareShowState_run_Children;

f32 M11_M11_Partyarranger_PrepareShowState_run(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_PrepareShowState_run_Frame *frame;
    LocalVarEntry *child;
    s32 resume2;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_PrepareShowState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_PrepareShowState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_PrepareShowState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->afterShowPrepareState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Audio__Playsound3D(pScriptVariables->resourceId, pScriptVariables->geomRef);
        *(volatile u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = (u16)Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 2.0f;
    case 4:
        messageData = 1;
        SF.SendScriptCommand(pScriptVariables->showController, MSG_evm11_pyroshowonnow, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M11_M11_Partyarranger_SendShowGoToSeeToListed_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 9.0f;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_PyroShowState;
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

f32 M11_M11_Partyarranger_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M11_M11_Partyarranger_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partyarranger_root_enter_fc);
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

void M11_M11_Partyarranger_StaticImports(ScriptState *pSS) {
}

void M11_M11_Partyarranger_Initialize(void) {
}

f32 M11_M11_Partyarranger_StartGuestsClapping(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyArrangerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, showGoToSeeList)];
        REF guestList;
    };
    struct StartClapFrame {
        LocalVarEntry header;
        volatile FlagBits8 clapFlags;
        u8 pad_15[3];
        volatile u8 guestIndex;
        u8 pad_19[3];
        volatile REF currentGuest;
        volatile REF guestList;
    };
    struct StartClapPayload {
        _Bool enabled;
        u8 clapFlag;
    };
    typedef char check_pa_f183_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x35C && sizeof(struct StartClapFrame) == 0x24 && sizeof(struct StartClapPayload) == 2)) ? 1 : -1];

    struct StartClapPayload payload;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PartyArrangerVars *vars = (const struct PartyArrangerVars *)pSS->m_pScriptVariables;
    struct StartClapFrame *frame = (struct StartClapFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->guestList = vars->guestList;
        frame->guestIndex = 0;
        for (;;) {
        case 2:
        case 5:
            if ((s8)frame->guestIndex >= ScriptImports.Zlist__Getcount(frame->guestList)) {
                break;
            }
            {
                REF selfRef;
                frame->currentGuest = ScriptImports.Zlist__Getref(frame->guestList, (s8)frame->guestIndex);
                payload.enabled = 1;
                payload.clapFlag = frame->clapFlags.b0;
                selfRef = ((const volatile ScriptState *)pSS)->m_rThis;
                SF.SendCommand(frame->currentGuest, MSG_evm11_startclap, &payload, selfRef);
            }
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            frame->guestIndex = frame->guestIndex + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
        break;
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_SendShowGoToSeeToListed(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Partyarranger_SendShowGoToSeeToListed_Frame *vframe;
    s8 nr2;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Partyarranger_SendShowGoToSeeToListed_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->showGoToSeeList = pScriptVariables->showGoToSeeList;
        vframe->nr = 0;
        for (;;) {
        case 2:
        case 5:
            nr2 = (s8)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(vframe->showGoToSeeList)) {
                return __ob_rt_return(pSS);
            }
            vframe->ref = ScriptImports.Zlist__Getref(vframe->showGoToSeeList, (s32)(s8)vframe->nr);
            SF.SendCommand(vframe->ref, MSG_evm11_showgotosee, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            vframe->nr = vframe->nr + 1;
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_SaveInterruptedState_Frame Alllevels_Human_SaveInterruptedState;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_PlaySeatedAnimation_Children;

f32 M11_M11_Partyarranger_PlaySeatedAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Partyarranger_PlaySeatedAnimation_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    f32 result;
    s32 flagWord;
    u16 animationClip;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Partyarranger_PlaySeatedAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flagWord = (*(ScriptFlagWord *)&pScriptVariables->arrangerFlags).signedWord;
        if (flagWord & 0x40) {
            (*(ScriptFlagWord *)&pScriptVariables->arrangerFlags).signedWord = flagWord & ~0x40;
            {
                volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
                args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
find_seated_agent:
        alien = SF.GetAlienScriptState(pScriptVariables->agentciaScript);
        result = SC_TERMINATE;
        if (alien == NULL) {
            return result;
        }
        if (((M11_M11_Agentcia_Variables *)alien->m_pScriptVariables)->projectorFlags & 0x1000) {
            ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
            SF.SendScriptCommand(pScriptVariables->agentciaRef, MSG_evm11cuddlestart, NULL, pSS->m_rThis);
            result = 0.0f;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return result;
            }
        case 4:
            animationClip = pScriptVariables->cuddleStartAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 13:
        pFrame->m_lFunctionIndex = 14;
        return 1.0f;
    case 2:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        (*(ScriptFlagWord *)&pScriptVariables->arrangerFlags).bits.b22 = 1;
        goto find_seated_agent;
    case 5:
        SF.SendScriptCommand(pScriptVariables->agentciaRef, MSG_evm11cuddleloop, NULL, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return result;
        }
    case 6:
        vframe->loopIndex = 0;
    case 7:
    case 11:
check_animation_repetitions:
        if ((s8)vframe->loopIndex < 4) {
            animationClip = pScriptVariables->cuddleAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 12:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_PrepareShowState;
        __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    case 9:
    case 10:
        vframe->loopIndex = vframe->loopIndex + 1;
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 11)) {
            return result;
        }
        goto check_animation_repetitions;
    case 14:
        if (pScriptVariables->agentCheckTime < ScriptImports.Engine__Gettime()) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_PrepareShowState;
            __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 15:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_WaitSeconds(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_WaitSeconds_Frame *frame;
    const volatile M11_M11_Partyarranger_WaitSeconds_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_WaitSeconds_Frame *)pFrame;
    vframe = (const volatile M11_M11_Partyarranger_WaitSeconds_Frame *)pFrame;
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
        frame->waitUntil = ScriptImports.Engine__Gettime() + vframe->duration;
    case 2:
    case 3:
    case 5:
        if (vframe->waitUntil <= ScriptImports.Engine__Gettime()) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_F184(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_MeetHitmanDialogState_run(ScriptState *pSS) {
    typedef union {
        u32 raw;
        struct {
            u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
            u32 b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
            u32 b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1;
            u32 b24 : 1, b25 : 1, b26 : 1, b27 : 1, b28 : 1, b29 : 1, b30 : 1, b31 : 1;
        } bits;
    } FlagBits32;
    struct PartyArrangerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, arrangerFlags)];
        FlagBits32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, showReadyProgress) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2A4)];
        s32 dialogueStage;
        u8 pad_2C8[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, requiredSuit) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2C8)];
        s32 expectedSuit;
        u8 pad_348[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, entryArea) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, importedRef348)];
        REF stageTriggerRef;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_pa_s23_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x384 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyArrangerVars *vars = (struct PartyArrangerVars *)pSS->m_pScriptVariables;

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
    case 1: {
        s32 stage;
        if (vars->dialogueStage == 0 && (vars->flags.raw & 0x1000U) != 0) {
            vars->dialogueStage = 1;
        }
        stage = vars->dialogueStage;
        if (stage == 0) {
            ScriptImports.Silevelcontrol__Incimpersonations();
            vars->dialogueStage++;
            ScriptImports.Dialog__Startdialog(
                pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
                "/M11/Dialogue/ArrangerMeetsHM//M11_AMH_", "Arranger", "HM");
        case 2:
        case 3:
        case 5:
            if (ScriptImports.Dialog__Isplaying()) {
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            case 4:
                pFrame->m_lFunctionIndex = 5;
                return 0.2f;
            }
        case 6:
            vars->flags.bits.b8 = 1;
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_ApproachTargetState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            switch (stage) {
            case 1:
                goto stage_1;
            case 2:
                goto stage_2;
            case 3:
                goto stage_3;
            case 4:
                goto stage_4;
            default:
                goto after_dialog;
            }
        }
stage_1:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M11/Dialogue/ArrangerSuspectsHM/M11_ASH_01Arranger");
    case 8:
    case 9:
    case 11:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        case 10:
            pFrame->m_lFunctionIndex = 11;
            return 0.2f;
        }
    case 12:
        goto after_dialog;
stage_4:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M11/Dialogue/ArrangerSuspectsHM/M11_ASH_04Arranger");
    case 23:
    case 24:
    case 26:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 25)) {
                return 0.0f;
            }
        case 25:
            pFrame->m_lFunctionIndex = 26;
            return 0.2f;
        }
    case 27:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        SF.SendCommand(vars->stageTriggerRef, MSG_deactivate, NULL, pSS->m_rThis);
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_InitializeState;
        __ob_rt_call_state(pSS, pFrame, 28, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 28:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        goto after_dialog;
stage_3:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M11/Dialogue/ArrangerSuspectsHM/M11_ASH_03Arranger");
    case 18:
    case 19:
    case 21:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 20)) {
                return 0.0f;
            }
        case 20:
            pFrame->m_lFunctionIndex = 21;
            return 0.2f;
        }
    case 22:
        goto after_dialog;
stage_2:
        ScriptImports.Dialog__Startonelinerdialog(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M11/Dialogue/ArrangerSuspectsHM/M11_ASH_02Arranger");
    case 13:
    case 14:
    case 16:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 15)) {
                return 0.0f;
            }
        case 15:
            pFrame->m_lFunctionIndex = 16;
            return 0.2f;
        }
    case 17:
after_dialog:
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            vars->dialogueStage++;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 29, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    }
    case 29:
        pFrame->m_lFunctionIndex = 30;
        return 2.0f;
    case 30:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 250.0f &&
            ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == vars->expectedSuit &&
            vars->dialogueStage < 5) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_MeetHitmanDialogState;
            __ob_rt_call_state(pSS, pFrame, 31, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 31:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_WaitForShowReadyState;
        __ob_rt_call_state(pSS, pFrame, 32, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
    case 32:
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

f32 M11_M11_Partyarranger_ApproachTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        pScriptVariables->returnState2 = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_ApproachTargetState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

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

void M11_M11_Partyarranger_ApproachTargetState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 updatedArrangerFlags;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    updatedArrangerFlags = pScriptVariables->arrangerFlags | 0x80000;
    pScriptVariables->arrangerFlags = updatedArrangerFlags;
    if ((updatedArrangerFlags & 0x6000) == 0x2000) {
        pScriptVariables->arrangerFlags = updatedArrangerFlags | 0x40000;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_ProjectorAlertState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_ApproachTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_projectorturnedon:
        M11_M11_Partyarranger_ApproachTargetState_on_evm11_projectorturnedon(pSS, msg, pData);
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
    M11_M11_Partyarranger_ApproachAndFaceTarget_Frame M11_M11_Partyarranger_ApproachAndFaceTarget;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_ApproachTargetState_run_Children;

f32 M11_M11_Partyarranger_ApproachTargetState_run(ScriptState *pSS) {
    enum {
        ApproachAfterDialogue = 1u << 8,
        ChildFrameSize = sizeof(M11_M11_Partyarranger_ApproachTargetState_run_Children)
    };
    typedef struct {
        LocalVarEntry header;
        REF target;
    } ApproachFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 allowApproachRetry : 1;
        uptr target;
        const FUNCTIONCONTROLLER *alternateController;
    } FollowFrame;
    typedef struct {
        LocalVarEntry header;
        s32 approachResult;
    } RunFrame;

    RunFrame *frame = (RunFrame *)__ob_rt_frame(pSS);
    LocalVarEntry *pFrame = &frame->header;
    LocalVarEntry *nextFrame;
    M11_M11_Partyarranger_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->arrangerFlags & ApproachAfterDialogue) {
            ((volatile ApproachFrame *)pFrame->m_pNextVariables)->target = variables->approachTarget;
            __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partyarranger_ApproachAndFaceTarget_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile FollowFrame *args = (volatile FollowFrame *)pFrame->m_pNextVariables;
        args->target = variables->approachTarget;
        args->alternateController = NULL;
        args->allowApproachRetry = 1;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3: {
        Alllevels_Basefunc_WalkToWaypoint_Frame *follow = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        ScriptStateChangeArguments *transition = (ScriptStateChangeArguments *)follow;
        frame->approachResult = follow->result;
        transition->target = &M11_M11_Partyarranger_WaitForShowReadyState;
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

void M11_M11_Partyarranger_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Partyarranger_UnpackStaticResources(ScriptState *pSS) {
}

f32 M11_M11_Partyarranger_TalkToCiaAgentState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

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

void M11_M11_Partyarranger_TalkToCiaAgentState_on_evm11_agentcuddle(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->agentCuddleReceived = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_SitDownWithAgentState;
    __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_TalkToCiaAgentState_on_evm11_agentdialog(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm11_agentdialog_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    s8 agentDialogLine2;
    void (*process)(ScriptState *, u16, void *);
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    agentDialogLine2 = payload->agentDialogLine;
    if (agentDialogLine2 == 3) {
        pScriptVariables->agentDialogLine = agentDialogLine2;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_TalkToCiaAgentState;
        __ob_rt_call_state(pSS, stateFrame, 0xE, &__ob_rt_change_state);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_5:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_5;
        }
    }
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_TalkToCiaAgentState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 updatedArrangerFlags;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    updatedArrangerFlags = pScriptVariables->arrangerFlags | 0x80000;
    pScriptVariables->arrangerFlags = updatedArrangerFlags;
    if ((updatedArrangerFlags & 0x6000) == 0x2000) {
        pScriptVariables->arrangerFlags = updatedArrangerFlags | 0x40000;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_ProjectorAlertState;
        __ob_rt_call_state(pSS, stateFrame, 0xF, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_TalkToCiaAgentState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_projectorturnedon:
        M11_M11_Partyarranger_TalkToCiaAgentState_on_evm11_projectorturnedon(pSS, msg, pData);
        return;
    case MSG_evm11_agentdialog:
        M11_M11_Partyarranger_TalkToCiaAgentState_on_evm11_agentdialog(pSS, msg, pData);
        return;
    case MSG_evm11_agentcuddle:
        M11_M11_Partyarranger_TalkToCiaAgentState_on_evm11_agentcuddle(pSS, msg, pData);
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partyarranger_TalkToCiaAgentState_run_Children;

f32 M11_M11_Partyarranger_TalkToCiaAgentState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyArrangerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, arrangerFlags)];
        u32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, agentDialogLine) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2A4)];
        s32 talkPhase;
        u8 pad_2AC[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, agentciaRef) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, damageCount)];
        REF ciaGuyRef;
        u8 pad_344[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, importedRef38C) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, requiredSuit)];
        REF talkSpotRef;
    };
    struct TalkCiaFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        volatile u8 listenCount;
        u8 pad_16[2];
        volatile s32 moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct DialogCallArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        const char *dialogPath;
        const char *speakerA;
        const char *speakerB;
        REF partnerState;
    };
    struct ListenAnimArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15;
        anim clip;
    };
    typedef char check_pa_s25_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x390 && sizeof(struct TalkCiaFrame) == 0x1C && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct DialogCallArgs) == 0x28 && sizeof(struct ListenAnimArgs) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyArrangerVars *vars = (struct PartyArrangerVars *)pSS->m_pScriptVariables;
    struct TalkCiaFrame *frame = (struct TalkCiaFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partyarranger_TalkToCiaAgentState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_TalkToCiaAgentState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((vars->flags & 0x800000U) != 0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_SitDownWithAgentState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        s32 phase = vars->talkPhase;
        if (phase == 2) {
            volatile struct MoveToSpotArgs *args = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            args->target = vars->talkSpotRef;
            args->callback = NULL;
            args->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        } else if (phase == 3) {
            vars->talkPhase = 4;
            if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->ciaGuyRef) < 200.0f) {
                volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                {
                    volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
                    vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
                    vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
                }
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
                return SC_CONTINUE;
            }
            vars->flags |= 0x800000U;
        } else if (phase == 4) {
            vars->flags |= 0x800000U;
        }
        goto play_stand;
    }
    case 3:
        frame->moveResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        goto play_stand;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.5f;
    case 5: {
        struct DialogCallArgs *args = (struct DialogCallArgs *)pFrame->m_pNextVariables;
        args->dialogPath = "/M11/Dialogue/HellArrangerCIAGuy3/M11_HACIA3_";
        args->partnerState = SF.FindScriptStateByRef(vars->ciaGuyRef, "alllevels.human");
        ((struct DialogCallArgs *)pFrame->m_pNextVariables)->speakerA = "Arranger";
        ((struct DialogCallArgs *)pFrame->m_pNextVariables)->speakerB = "CIAGuy";
        ((struct DialogCallArgs *)pFrame->m_pNextVariables)->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 6:
        frame->flags.b0 = ((const struct DialogCallArgs *)pFrame->m_pNextVariables)->result.b0;
play_stand:
        {
            volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
                vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
                vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 7:
        frame->listenCount = 0;
    case 8:
    case 11:
listen_loop:
        if ((s8)frame->listenCount < 10) {
            volatile struct ListenAnimArgs *args = (volatile struct ListenAnimArgs *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_Talk_Listen_Listen_02;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 12:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 9:
    case 10:
        frame->listenCount = frame->listenCount + 1;
        if (!__ob_rt_check_timeout(pSS, 11)) {
            goto listen_loop;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Partyarranger_ProjectorAlertState_enter(ScriptState *pSS) {
    volatile Alllevels_Perceptionconverter_StorePerception_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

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
        pScriptVariables->projectorAlertActive = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_ProjectorAlertState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->projectorAlertActive = 0;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Partyarranger_ProjectorAlertState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->projectorTurnedOn = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_ProjectorAlertState;
    __ob_rt_call_state(pSS, stateFrame, 0xE, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_ProjectorAlertState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    struct PartyArrangerVars {
        u8 pad_000[0x2A0];
        u32 flags;
    };
    struct SenderMessage {
        REF sender;
    };
    struct ReactionCallFrame {
        LocalVarEntry header;
        u8 reactionFlags;
        u8 pad_15[3];
    };
    typedef char check_pa_0b69cc_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x2A4 && sizeof(struct SenderMessage) == 4 && sizeof(struct ReactionCallFrame) == 0x18)) ? 1 : -1];

    volatile u8 canReact;
    const M11_M11_Partyarranger_Variables *vars = pSS->m_pScriptVariables;
    LocalVarEntry *callFrame = SF.Alloc(sizeof(struct ReactionCallFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 0xC, &M11_M11_Partyarranger_IsHitmanSuitAccepted_fc);
    canReact = ((M11_M11_Partyarranger_ReportHitmanPerception_Frame *)callFrame)->reactionFlags;
    if (((const struct SenderMessage *)pData)->sender == Alllevels_Perceptionconverter_savedHitman &&
        (vars->arrangerFlags & 0x400U) != 0 &&
        canReact != 0) {
        ((volatile M11_M11_Partyarranger_ReportHitmanPerception_Frame *)callFrame)->reactionFlags &= (u8)~1U;
        __ob_rt_call(pSS, callFrame, 0xD, &M11_M11_Partyarranger_ReportHitmanPerception_fc);
    } else if (pSS->m_pMessageHandler != NULL) {
        do {
            const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
            void (*process)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
            pSS->m_pMessageHandler = handler->m_pParentCreator;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        } while (pSS->m_pMessageHandler != NULL);
    }
    SF.Free(callFrame);
}

void M11_M11_Partyarranger_ProjectorAlertState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M11_M11_Partyarranger_ProjectorAlertState_on_objectvisible(pSS, MSG_objectvisible, pData);
        return;
    case MSG_evm11_projectorturnedon:
        M11_M11_Partyarranger_ProjectorAlertState_on_evm11_projectorturnedon(pSS, MSG_evm11_projectorturnedon, pData);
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
    M11_M11_Partyarranger_SendCommandToListedScripts_Frame M11_M11_Partyarranger_SendCommandToListedScripts;
} M11_M11_Partyarranger_ProjectorAlertState_run_Children;

f32 M11_M11_Partyarranger_ProjectorAlertState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyArrangerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, actorFlags)];
        u32 humanFlags;
        u8 pad_180[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, weaponType) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, seatIndex)];
        REF heldItemRef;
        u8 pad_230[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, importedRef388) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, dropItem)];
        REF alertSpotRef;
    };
    struct AlertSpotFrame {
        LocalVarEntry header;
        s32 moveResult;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 flags;
        u8 pad_19[3];
        REF target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct HolsterArgs {
        LocalVarEntry header;
        u8 flags;
    };
    typedef char check_pa_s26_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x38C && sizeof(struct AlertSpotFrame) == 0x18 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct MoveToSpotArgs) == 0x24)) ? 1 : -1];

    u16 frameSize = sizeof(M11_M11_Partyarranger_ProjectorAlertState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PartyArrangerVars *vars = (const struct PartyArrangerVars *)pSS->m_pScriptVariables;
    M11_M11_Partyarranger_ProjectorAlertState_run_Frame *frame = (M11_M11_Partyarranger_ProjectorAlertState_run_Frame *)pFrame;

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
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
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
        volatile struct MoveToSpotArgs *args = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)args;
            vargs->target = vars->alertSpotRef;
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->moveResult = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        __ob_rt_call(pSS, pFrame, 5, &M11_M11_Partyarranger_SendCommandToListedScripts_fc);
        return SC_CONTINUE;
    case 5:
        if (vars->heldItemRef != 0 && (vars->humanFlags & 0x10000000U) == 0) {
            ((struct HolsterArgs *)pFrame->m_pNextVariables)->flags |= 1U;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
    case 6: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = Alllevels_Human_savedAnim_AI_Point_Direction;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = Alllevels_Human_savedAnim_AI_Point_Direction;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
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

f32 M11_M11_Partyarranger_WaitForShowWhileWatchingHitman(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyArrangerVars {
        u8 pad_000[0x2A0];
        u32 flags;
    };
    struct WaitShowFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile f32 deadline;
    };
    struct FaceHitmanArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF target;
    };
    struct NoticeTargetArgs {
        LocalVarEntry header;
        REF target;
    };
    typedef char check_pa_f348_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x2A4 && sizeof(struct WaitShowFrame) == 0x1C && sizeof(struct FaceHitmanArgs) == 0x1C && sizeof(struct NoticeTargetArgs) == 0x18)) ? 1 : -1];

    u16 frameSize = sizeof(Alllevels_Human_MakeActorVisible_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Partyarranger_Variables *vars = pSS->m_pScriptVariables;
    struct WaitShowFrame *frame = (struct WaitShowFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation)->m_lInputSize;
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
        frame->deadline = ScriptImports.Engine__Gettime() + 15.0f;
    case 2:
    case 3:
    case 7:
wait_loop:
        if ((vars->arrangerFlags & 0x1000U) == 0) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((struct FaceHitmanArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation));
        return SC_CONTINUE;
    case 5:
        frame->flags.b0 = ((const struct FaceHitmanArgs *)pFrame->m_pNextVariables)->result.b0;
        pFrame->m_lFunctionIndex = 6;
        return 0.2f;
    case 6:
        if (frame->deadline < ScriptImports.Engine__Gettime()) {
            ((struct NoticeTargetArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_MakeActorVisible_fc);
            return SC_CONTINUE;
        }
        goto wait_loop;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_WaitForShowReadyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    M11_M11_Partyarranger_WaitForShowReadyState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->readyFlags &= 0xFE;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        if (pScriptVariables->showReadyProgress == 0) {
            pScriptVariables->showReadyProgress = 1;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            pStateVariables->readyFlags |= 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partyarranger_WaitForShowReadyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;
    M11_M11_Partyarranger_WaitForShowReadyState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
check_show_ready_cleanup:
        if (pScriptVariables->showReadyProgress == 1 && (pStateVariables->readyFlags & 1)) {
            pScriptVariables->showReadyProgress = 0;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            pStateVariables->readyFlags &= 0xFE;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
        break;
    case 1:
        goto check_show_ready_cleanup;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Partyarranger_WaitForShowReadyState_on_evm11_agentinviproom(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->agentCuddling = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_TalkToCiaAgentState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_WaitForShowReadyState_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 updatedArrangerFlags;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    updatedArrangerFlags = pScriptVariables->arrangerFlags | 0x80000;
    pScriptVariables->arrangerFlags = updatedArrangerFlags;
    if ((updatedArrangerFlags & 0x6000) == 0x2000) {
        pScriptVariables->arrangerFlags = updatedArrangerFlags | 0x40000;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partyarranger_ProjectorAlertState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Partyarranger_WaitForShowReadyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_agentinviproom:
        M11_M11_Partyarranger_WaitForShowReadyState_on_evm11_agentinviproom(pSS, msg, pData);
        return;
    case MSG_evm11_projectorturnedon:
        M11_M11_Partyarranger_WaitForShowReadyState_on_evm11_projectorturnedon(pSS, msg, pData);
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

f32 M11_M11_Partyarranger_WaitForShowReadyState_run(ScriptState *pSS) {
    struct PartyArrangerVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, arrangerFlags)];
        u32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, agentciaRef) - SC_MEMBER_OFFSET(M11_M11_Partyarranger_Variables, unknown2A4)];
        REF showController;
    };
    struct WaitArgs {
        LocalVarEntry header;
        f32 duration;
    };
    typedef char check_pa_s27_layout[(sizeof(void *) != 4 || (sizeof(struct PartyArrangerVars) == 0x344 && sizeof(struct WaitArgs) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PartyArrangerVars *vars = (const struct PartyArrangerVars *)pSS->m_pScriptVariables;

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
        SF.SendScriptCommand(vars->showController, MSG_evm11_arrangerreadyshow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        if ((vars->flags & 4U) != 0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_TalkToCiaAgentState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if ((vars->flags & 0x1000U) != 0) {
            __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partyarranger_WaitForShowWhileWatchingHitman_fc);
            return SC_CONTINUE;
        } else {
            ((M11_M11_Partyarranger_WaitSeconds_Frame *)pFrame->m_pNextVariables)->duration = 30.0f;
            __ob_rt_call(pSS, pFrame, 5, &M11_M11_Partyarranger_WaitSeconds_fc);
            return SC_CONTINUE;
        }
    case 5:
        SF.SendScriptCommand(vars->showController, MSG_evm11_arrangernotreadyshow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partyarranger_PrepareShowState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        goto done4;
    case 7:
done4:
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
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M11_M11_Partyarranger_ApproachAndFaceTarget_Children;

f32 M11_M11_Partyarranger_ApproachAndFaceTarget(ScriptState *pSS) {
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    M11_M11_Partyarranger_ApproachAndFaceTarget_Frame *frame;
    volatile M11_M11_Partyarranger_ApproachAndFaceTarget_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partyarranger_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partyarranger_ApproachAndFaceTarget_Frame *)pFrame;
    vframe = (volatile M11_M11_Partyarranger_ApproachAndFaceTarget_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partyarranger_ApproachAndFaceTarget_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partyarranger_ApproachAndFaceTarget_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->flag2A0_8 = 0;
    case 2:
    case 3:
check_target_distance:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vframe->target) <= 1000.0f) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 1000.0f);
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->target = vframe->target;
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        if (500.0f < vframe->distancetoobject && ScriptImports.Zhm3Actor__Objectisinfront(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) == 0) {
            next2 = pFrame->m_pNextVariables;
            {
                volatile Alllevels_Human_TurnToFaceObject_Frame *vargs = (volatile Alllevels_Human_TurnToFaceObject_Frame *)next2;
                vargs->target = Alllevels_Perceptionconverter_savedHitman;
                vargs->quickTurnByte &= 0xFE;
            }
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        } else {
            goto check_target_distance;
        }
    case 6:
        vframe->callResult = (frame->callResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        goto check_target_distance;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
