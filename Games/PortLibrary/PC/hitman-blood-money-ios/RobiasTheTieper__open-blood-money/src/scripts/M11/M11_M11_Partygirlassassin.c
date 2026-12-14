#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Armed.h"
#include "module-support.h"

#define M11_M11_PARTYGIRLASSASSIN_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        u32 checkAreaFlags; \
        struct { \
            u8 : 1; \
            u8 wasAttacked : 1; \
            u8 flag2A0_2 : 1; \
            u8 : 1; \
            u8 cutsceneEnded : 1; \
            u8 barExitPending : 1; \
            u8 flag2A0_6 : 1; \
            u8 insideCheckArea : 1; \
            u8 flag2A0_8 : 1; \
            u8 isRevealing : 1; \
            u8 insideRoom : 1; \
            u8 soundNotifyStarted : 1; \
            u8 checkAreaOccupied : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    u8 unknown2A4[16]; \
    s32 damageCount; \
    u8 unknown2B8[12]; \
    s32 musicSound; \
    f32 blendInFrames; \
    f32 attackMaxDist0; \
    f32 attackMaxDist1; \
    f32 attackMaxDist2; \
    f32 attackMinDist0; \
    f32 attackMinDist1; \
    f32 attackMinDist2; \
    u8 unknown2E4[4]; \
    f32 triggerDistance; \
    f32 hitpoints; \
    REF cutSequence; \
    s32 spot; \
    u8 unknown2F8[4]; \
    REF karaokeDeactivateTarget; \
    REF firstFriskBox; \
    REF secondFriskBox; \
    REF audience; \
    REF importedRef30C; \
    REF karaokeStopTarget; \
    REF karaokeScriptTarget; \
    REF importedRef318; \
    REF phone; \
    REF importedRef320; \
    REF checkArea; \
    REF lockedDoor; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    phoneWalkNextState; \
    REF waypoint; \
    s32 prayWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    phoneCallNextState; \
    REF chapelObject; \
    REF deathDeactivateObject; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    stageWalkNextState; \
    const STATECONTROLLER *fleeReactionClip3State; \
    const STATECONTROLLER *fleeReactionClip4State; \
    const STATECONTROLLER *fleeReactionClip5State; \
    u16 clip3; \
    u16 clip4; \
    u16 clip5; \
    u16 watchIdleAnim; \
    u8 unknown35C[4]; \
    u16 clip; \
    anim barExit; \
    anim putDownClip; \
    u16 radioLineClip; \
    anim phoneClip; \
    s16 clip2; \
    u8 unknown36C[12]; \
    anim prayer; \
    u8 unknown37A[2]; \
    REF fleeSpots; \
    REF importedRef380; \
    REF triggerList; \
    REF importedRef388; \
    REF marker;

typedef struct {
    M11_M11_PARTYGIRLASSASSIN_VARIABLES
} M11_M11_Partygirlassassin_Variables;
typedef char check_m11_m11_partygirlassassin_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_Variables) == 0x390) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    u8 callResult;
    u8 unknown19[3];
    ScriptArgumentWord moveResult;
} M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame;
typedef char check_m11_m11_partygirlassassin_approachandfacetarget_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 handsFree;
    u8 unknown15[3];
} M11_M11_Partygirlassassin_AreHandsEmpty_Frame;
typedef char check_m11_m11_partygirlassassin_arehandsempty_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_AreHandsEmpty_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 placement;
    s8 spot;
    s8 spotCount;
    s8 bestSpot;
    u8 unknown23;
    f32 distanceToSelf;
    f32 sideDistance;
    f32 alignment;
    f32 score;
    f32 bestDistance;
    f32 distanceToHitman;
    f32 bestScore;
    REF candidate;
    REF hitman;
    u8 unknown48[12];
    v3 destination;
    v3 lineEnd;
    u8 unknown6C[36];
} M11_M11_Partygirlassassin_ChooseFleeSpot_Frame;
typedef char check_m11_m11_partygirlassassin_choosefleespot_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_ChooseFleeSpot_Frame) == 0x90) ? 1 : -1];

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
} M11_M11_Partygirlassassin_ClampApproachToAnchor_Frame;
typedef char check_m11_m11_partygirlassassin_clampapproachtoanchor_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_ClampApproachToAnchor_Frame) == 0x80) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)posX;
    s32 posY;
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)posZ;
    REF hitmanRef;
    f32 x;
    f32 y;
    f32 z2;
    u8 unknown30[36];
    f32 x2;
    f32 y2;
    f32 z;
} M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_Frame;
typedef char check_m11_m11_partygirlassassin_computesiderelativetohitman_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_Frame) == 0x60) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 drawn : 1;
            u8 : 7;
            u8 waitAfterDrawing : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
        struct {
            u8 drawnByte;
            u8 waitAfterDrawingByte;
            u8 frameFlagsPad2;
            u8 frameFlagsPad3;
        };
    };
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
    REF rightHandItem;
} M11_M11_Partygirlassassin_DrawKnife_Frame;
typedef char check_m11_m11_partygirlassassin_drawknife_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_DrawKnife_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 clip;
    u8 unknown16[2];
    v3 lineEnd;
    u8 unknown24[12];
    v3 position;
} M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame;
typedef char check_m11_m11_partygirlassassin_movemarkertoself_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame) == 0x3c) ? 1 : -1];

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
    REF itemRef;
    REF surfaceRef;
    f32 heightDelta;
    f32 clampedHeight;
    u8 unknown28[4];
    f32 y;
    u8 unknown30[8];
    f32 y2;
    u8 unknown3C[4];
} M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Frame;
typedef char check_m11_m11_partygirlassassin_placeitematsurfaceheight_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 m_rThis;
} M11_M11_Partygirlassassin_RevealAsTarget_Frame;
typedef char check_m11_m11_partygirlassassin_revealastarget_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_RevealAsTarget_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[3];
    u32 ref;
    u32 audienceList;
} M11_M11_Partygirlassassin_ShowGoToSeeToAudience_Frame;
typedef char check_m11_m11_partygirlassassin_showgotoseetoaudience_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_ShowGoToSeeToAudience_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 : 8;
            u16 flag14_8 : 1;
            u16 flag14_9 : 1;
            u16 flag14_10 : 1;
            u16 flag14_11 : 1;
            u16 : 4;
        };
    };
    u8 loopIndex;
    u8 unknown17;
} M11_M11_Partygirlassassin_SingKaraoke_Frame;
typedef char check_m11_m11_partygirlassassin_singkaraoke_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_SingKaraoke_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 audienceIndex;
    u8 unknown15[3];
    REF audienceMember;
    REF unknown1C;
} M11_M11_Partygirlassassin_StartAudienceClapping_Frame;
typedef char check_m11_m11_partygirlassassin_startaudienceclapping_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_StartAudienceClapping_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_TURNBYANGLE_ARGUMENTS
    f32 blendInFrames;
    f32 angleCopy;
    v3 unknown24;
    v3 unknown30;
    f32 x;
    f32 y;
    f32 z;
} M11_M11_Partygirlassassin_TurnByAngle_Frame;
typedef char check_m11_m11_partygirlassassin_turnbyangle_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_TurnByAngle_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 itemIndex;
    u8 unknown18[16];
} M11_M11_Partygirlassassin_root_enter_Frame;
typedef union {
    M11_M11_Partygirlassassin_root_enter_Frame view;
    ScriptStateTransitionFrame member0;
} M11_M11_Partygirlassassin_root_enter_FrameCover;
typedef char check_m11_m11_partygirlassassin_root_enter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_root_enter_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partygirlassassin_PutDownPhoneState_destroy_Frame;
typedef char check_m11_m11_partygirlassassin_putdownphonestate_destroy_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_PutDownPhoneState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 itemDetached : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} M11_M11_Partygirlassassin_PutDownPhoneState_run_Frame;
typedef char check_m11_m11_partygirlassassin_putdownphonestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_PutDownPhoneState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 attempts;
    u16 pickupFrame;
    s32 moveResult;
} M11_M11_Partygirlassassin_TalkOnPhoneState_run_Frame;
typedef char check_m11_m11_partygirlassassin_talkonphonestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_TalkOnPhoneState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Partygirlassassin_SpeakRadioLineState_run_Frame;
typedef char check_m11_m11_partygirlassassin_speakradiolinestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_SpeakRadioLineState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Partygirlassassin_WalkBackToPostState_run_Frame;
typedef char check_m11_m11_partygirlassassin_walkbacktopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_WalkBackToPostState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Partygirlassassin_WalkToPhoneState_run_Frame;
typedef char check_m11_m11_partygirlassassin_walktophonestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_WalkToPhoneState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 chapelObject;
    u32 firstFriskBox;
    u32 secondFriskBox;
    f32 x;
    f32 y;
    f32 z;
} M11_M11_Partygirlassassin_WaitInChapelState_destroy_Frame;
typedef char check_m11_m11_partygirlassassin_waitinchapelstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_WaitInChapelState_destroy_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 waitDeadline;
    SC_POINTER_TYPED_WORD(void *)returnMoveResult;
    SC_POINTER_TYPED_WORD(void *)prayMoveResult;
} M11_M11_Partygirlassassin_WaitInChapelState_run_Frame;
typedef char check_m11_m11_partygirlassassin_waitinchapelstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_WaitInChapelState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 disableFrisk;
    u8 unknown15[3];
    f32 distancetoobject;
    f32 distancetoobject2;
    u8 unknown20[4];
    u32 firstFriskBox;
    u32 secondFriskBox;
    u8 unknown2C[12];
} M11_M11_Partygirlassassin_DrawKnifeState_F188_Frame;
typedef char check_m11_m11_partygirlassassin_drawknifestate_f188_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_DrawKnifeState_F188_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partygirlassassin_DrawKnifeState_run_Frame;
typedef char check_m11_m11_partygirlassassin_drawknifestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_DrawKnifeState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF unknown14;
    u8 unknown18[24];
} M11_M11_Partygirlassassin_FleeFromHitmanState_F189_Frame;
typedef char check_m11_m11_partygirlassassin_fleefromhitmanstate_f189_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_F189_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 startFrame;
    s32 blendInFrames;
    const STATECONTROLLER *followUpState;
    f32 maxAnchorDistance;
    u16 clip;
    u8 unknown26[2];
    v3 unknown28;
    v3 unknown34;
    REF targetRef;
    u8 unknown44[24];
} M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame;
typedef char check_m11_m11_partygirlassassin_fleefromhitmanstate_f190_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame) == 0x5c) ? 1 : -1];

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
} M11_M11_Partygirlassassin_FleeFromHitmanState_F191_Frame;
typedef char check_m11_m11_partygirlassassin_fleefromhitmanstate_f191_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_F191_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    v3 placement;
    const STATECONTROLLER *moveResult;
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)targetX;
    s32 targetY;
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)targetZ;
} M11_M11_Partygirlassassin_FleeFromHitmanState_run_Frame;
typedef char check_m11_m11_partygirlassassin_fleefromhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 targetTime;
} M11_M11_Partygirlassassin_PrayState_F187_Frame;
typedef char check_m11_m11_partygirlassassin_praystate_f187_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_PrayState_F187_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
    s32 secondCallResult;
} M11_M11_Partygirlassassin_PrayState_run_Frame;
typedef char check_m11_m11_partygirlassassin_praystate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_PrayState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partygirlassassin_TurnToFaceHitmanState_run_Frame;
typedef char check_m11_m11_partygirlassassin_turntofacehitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_TurnToFaceHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} M11_M11_Partygirlassassin_ThrowKnifeState_run_Frame;
typedef char check_m11_m11_partygirlassassin_throwknifestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_ThrowKnifeState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 weaponDrawn : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_Frame;
typedef char check_m11_m11_partygirlassassin_killhitmancutscenestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M11_M11_Partygirlassassin_LockDoorState_run_Frame;
typedef char check_m11_m11_partygirlassassin_lockdoorstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_LockDoorState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 deadline;
    s32 moveResult;
    REF hitmanRef;
    u8 unknown24[12];
    v3 unknown30;
} M11_M11_Partygirlassassin_SneakBehindHitmanState_run_Frame;
typedef char check_m11_m11_partygirlassassin_sneakbehindhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_SneakBehindHitmanState_run_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run_Frame;
typedef char check_m11_m11_partygirlassassin_approachhitmanforallurestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomRoll;
} M11_M11_Partygirlassassin_AllureOnelinerState_run_Frame;
typedef char check_m11_m11_partygirlassassin_allureonelinerstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_AllureOnelinerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 waitUntil;
    s32 callResult;
} M11_M11_Partygirlassassin_WatchForHitmanState_run_Frame;
typedef char check_m11_m11_partygirlassassin_watchforhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_WatchForHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Partygirlassassin_WalkToStageState_run_Frame;
typedef char check_m11_m11_partygirlassassin_walktostagestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_WalkToStageState_run_Frame) == 0x18) ? 1 : -1];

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
    f32 waitDeadline;
    SC_POINTER_TYPED_WORD(void *)moveResult;
} M11_M11_Partygirlassassin_PickUpMicrophoneState_run_Frame;
typedef char check_m11_m11_partygirlassassin_pickupmicrophonestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_PickUpMicrophoneState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    SC_POINTER_TYPED_WORD(void *)moveResult;
} M11_M11_Partygirlassassin_PutDownMicState_run_Frame;
typedef char check_m11_m11_partygirlassassin_putdownmicstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_PutDownMicState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    SC_POINTER_TYPED_WORD(void *)moveResult;
} M11_M11_Partygirlassassin_SingKaraokeState_run_Frame;
typedef char check_m11_m11_partygirlassassin_singkaraokestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_SingKaraokeState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Partygirlassassin_PhoneCallState_run_Frame;
typedef char check_m11_m11_partygirlassassin_phonecallstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_PhoneCallState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemRightHandDefaultAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetScriptPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SetTriggersActive_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PrayState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_PrayState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_state2_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WatchForHitmanState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WatchForHitmanState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_WatchForHitmanState;
const STATECONTROLLER M11_M11_Partygirlassassin_state2;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkToStageState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_WalkToStageState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KaraokeState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KaraokeState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PickUpMicrophoneState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PickUpMicrophoneState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_PickUpMicrophoneState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PutDownMicState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_PutDownMicState;
const STATECONTROLLER M11_M11_Partygirlassassin_KaraokeState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SingKaraokeState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SingKaraokeState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PrayState_F187_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SingKaraokeState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_SingKaraokeState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SingKaraoke_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_AreHandsEmpty_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PhoneCallState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PhoneCallState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PutDownPhoneState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PutDownPhoneState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_PutDownPhoneState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PhoneCallState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_PhoneCallState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_TalkOnPhoneState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_TalkOnPhoneState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_TalkOnPhoneState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SpeakRadioLineState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_SpeakRadioLineState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkBackToPostState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkBackToPostState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_WalkBackToPostState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkToPhoneState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkToPhoneState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_WalkToPhoneState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_DrawKnifeState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_DrawKnifeState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_RevealAsAssassinState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_RevealAsAssassinState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeReactionClip3State_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_FleeReactionClip3State;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeReactionClip4State_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_FleeReactionClip4State;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeReactionClip5State_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_FleeReactionClip5State;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_TurnToFaceHitmanState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_TurnToFaceHitmanState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KnifeFightState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KnifeFightState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_F192_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_ApproachTargetForAttackState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ChooseFleeSpot_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_F191_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ThrowKnifeState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_ThrowKnifeState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_InitializeFleeSettings_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KnifeFightState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_KnifeFightState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_MoveMarkerToSelf_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_F189_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_F190_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ClampApproachToAnchor_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_state26_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_state26;
const STATECONTROLLER M11_M11_Partygirlassassin_RevealAsAssassinState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_DrawKnifeState_F188_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WaitInChapelState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WaitInChapelState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_KillHitmanCutsceneState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_LockDoorState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_LockDoorState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WaitInChapelState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_WaitInChapelState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ApproachAndFaceTarget_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SneakBehindHitmanState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SneakBehindHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SneakBehindHitmanState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_SneakBehindHitmanState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_HandleDeath_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_DrawKnife_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_root_run_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_RevealAsTarget_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_root;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_StartAudienceClapping_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ShowGoToSeeToAudience_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ReportHitmanAsDangerous_fc;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_ApproachHitmanForAllureState;
const STATECONTROLLER M11_M11_Partygirlassassin_AllureHitmanState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_AllureOnelinerState_run_fc;
const STATECONTROLLER M11_M11_Partygirlassassin_AllureOnelinerState;
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_TurnByAngle_fc;
f32 M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_SetTriggersActive(ScriptState *pSS);
void M11_M11_Partygirlassassin_PrayState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_PrayState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_PrayState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_root_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_state2_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_WatchForHitmanState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_WatchForHitmanState_run(ScriptState *pSS);
void M11_M11_Partygirlassassin_WatchForHitmanState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_WatchForHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_WalkToStageState_run(ScriptState *pSS);
void M11_M11_Partygirlassassin_Imports(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_KaraokeState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_KaraokeState_destroy(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_PickUpMicrophoneState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_PickUpMicrophoneState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_PutDownMicState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_SingKaraokeState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_SingKaraokeState_destroy(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_PrayState_F187(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_SingKaraokeState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_SingKaraoke(ScriptState *pSS);
void M11_M11_Partygirlassassin_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_on_evm11_forcekaraokenow(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_on_msg_soundnotifystarted(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_on_pausescript(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_on_unpausescript(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_AreHandsEmpty(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_PhoneCallState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_PhoneCallState_destroy(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_PutDownPhoneState_destroy(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_PutDownPhoneState_run(ScriptState *pSS);
void M11_M11_Partygirlassassin_PutDownPhoneState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_PutDownPhoneState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_PutDownPhoneState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_PhoneCallState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_TalkOnPhoneState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_TalkOnPhoneState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_SpeakRadioLineState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_WalkBackToPostState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_WalkBackToPostState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_WalkToPhoneState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_WalkToPhoneState_run(ScriptState *pSS);
void M11_M11_Partygirlassassin_DrawKnifeState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_DrawKnifeState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_DrawKnifeState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_RevealAsAssassinState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_RevealAsAssassinState_destroy(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_FleeFromHitmanState_destroy(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_FleeFromHitmanState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_FleeReactionClip3State_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_FleeReactionClip4State_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_FleeReactionClip5State_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_TurnToFaceHitmanState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_ComputeSideRelativeToHitman(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_KnifeFightState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_KnifeFightState_destroy(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_FleeFromHitmanState_F192(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_ApproachTargetForAttackState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_ChooseFleeSpot(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_FleeFromHitmanState_F191(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_ThrowKnifeState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_InitializeFleeSettings(ScriptState *pSS);
void M11_M11_Partygirlassassin_FleeFromHitmanState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_FleeFromHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_FleeFromHitmanState_on_hitmanisdead(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_FleeFromHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_FleeFromHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_KnifeFightState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_MoveMarkerToSelf(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_FleeFromHitmanState_F189(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_FleeFromHitmanState_F190(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_ClampApproachToAnchor(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_state26_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_DrawKnifeState_F188(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_WaitInChapelState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_WaitInChapelState_destroy(ScriptState *pSS);
void M11_M11_Partygirlassassin_KillHitmanCutsceneState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_KillHitmanCutsceneState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_KillHitmanCutsceneState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_KillHitmanCutsceneState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_KillHitmanCutsceneState_run(ScriptState *pSS);
void M11_M11_Partygirlassassin_LockDoorState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_LockDoorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_LockDoorState_run(ScriptState *pSS);
void M11_M11_Partygirlassassin_state26_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_state26_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Partygirlassassin_state26_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_WaitInChapelState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_ApproachAndFaceTarget(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_SneakBehindHitmanState_enter(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_SneakBehindHitmanState_destroy(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_SneakBehindHitmanState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_HandleDeath(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel(ScriptState *pSS);
void M11_M11_Partygirlassassin_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Partygirlassassin_DrawKnife(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_root_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_RevealAsTarget(ScriptState *pSS);
void M11_M11_Partygirlassassin_StaticImports(ScriptState *pSS);
void M11_M11_Partygirlassassin_Initialize(void);
f32 M11_M11_Partygirlassassin_StartAudienceClapping(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_ShowGoToSeeToAudience(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_ReportHitmanAsDangerous(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_AllureOnelinerState_run(ScriptState *pSS);
f32 M11_M11_Partygirlassassin_TurnByAngle(ScriptState *pSS);
void M11_M11_Partygirlassassin_UnpackResources(ScriptState *pSS);
void M11_M11_Partygirlassassin_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Partygirlassassin_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel_fc,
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
    &M11_M11_Partygirlassassin_HandleDeath_fc,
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
    &M11_M11_Partygirlassassin_TurnByAngle_fc,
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
    &M11_M11_Partygirlassassin_RevealAsTarget_fc,
    &M11_M11_Partygirlassassin_AreHandsEmpty_fc,
    &M11_M11_Partygirlassassin_StartAudienceClapping_fc,
    &M11_M11_Partygirlassassin_DrawKnife_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_WalkToLocation = 20
};
static const FUNCTIONCONTROLLER *const M11_M11_Partygirlassassin_PrayState_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel_fc,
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
    &M11_M11_Partygirlassassin_HandleDeath_fc,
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
    &M11_M11_Partygirlassassin_TurnByAngle_fc,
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
    &M11_M11_Partygirlassassin_RevealAsTarget_fc,
    &M11_M11_Partygirlassassin_AreHandsEmpty_fc,
    &M11_M11_Partygirlassassin_StartAudienceClapping_fc,
    &M11_M11_Partygirlassassin_DrawKnife_fc,
    &M11_M11_Partygirlassassin_PrayState_F187_fc,
};
static const FUNCTIONCONTROLLER *const M11_M11_Partygirlassassin_DrawKnifeState_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel_fc,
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
    &M11_M11_Partygirlassassin_HandleDeath_fc,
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
    &M11_M11_Partygirlassassin_TurnByAngle_fc,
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
    &M11_M11_Partygirlassassin_RevealAsTarget_fc,
    &M11_M11_Partygirlassassin_AreHandsEmpty_fc,
    &M11_M11_Partygirlassassin_StartAudienceClapping_fc,
    &M11_M11_Partygirlassassin_DrawKnife_fc,
    &M11_M11_Partygirlassassin_PrayState_F187_fc,
    &M11_M11_Partygirlassassin_DrawKnifeState_F188_fc,
};
static const FUNCTIONCONTROLLER *const M11_M11_Partygirlassassin_FleeFromHitmanState_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel_fc,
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
    &M11_M11_Partygirlassassin_HandleDeath_fc,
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
    &M11_M11_Partygirlassassin_TurnByAngle_fc,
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
    &M11_M11_Partygirlassassin_RevealAsTarget_fc,
    &M11_M11_Partygirlassassin_AreHandsEmpty_fc,
    &M11_M11_Partygirlassassin_StartAudienceClapping_fc,
    &M11_M11_Partygirlassassin_DrawKnife_fc,
    &M11_M11_Partygirlassassin_PrayState_F187_fc,
    &M11_M11_Partygirlassassin_DrawKnifeState_F188_fc,
    &M11_M11_Partygirlassassin_FleeFromHitmanState_F189_fc,
    &M11_M11_Partygirlassassin_FleeFromHitmanState_F190_fc,
    &M11_M11_Partygirlassassin_FleeFromHitmanState_F191_fc,
    &M11_M11_Partygirlassassin_FleeFromHitmanState_F192_fc,
};
static const STATECONTROLLER *const M11_M11_Partygirlassassin_virtual_states[] = {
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
    &M11_M11_Partygirlassassin_KaraokeState,
    &M11_M11_Partygirlassassin_PhoneCallState,
    &M11_M11_Partygirlassassin_AllureHitmanState,
};
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_fc = { M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight, sizeof(M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Frame, heightDelta), 0 };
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
    u8 index;
    u8 unknown19[3];
    ZMSG commandMsg;
    u8 unknown1E[2];
    void *commandData;
} M11_M11_Partygirlassassin_SetTriggersActive_Frame;
typedef char check_m11_m11_partygirlassassin_settriggersactive_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_SetTriggersActive_Frame) == 0x24) ? 1 : -1];
static unsigned short M11_M11_Partygirlassassin_SetTriggersActive_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_SetTriggersActive_Frame, commandMsg), SC_MEMBER_END(M11_M11_Partygirlassassin_SetTriggersActive_Frame, commandData), FIXUP_END };
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel_Frame;
typedef char check_m11_m11_partygirlassassin_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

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
} M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame;
typedef char check_m11_m11_partygirlassassin_reporthitmanasdangerous_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame) == 0x44) ? 1 : -1];


const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SetTriggersActive_fc = { M11_M11_Partygirlassassin_SetTriggersActive, sizeof(M11_M11_Partygirlassassin_SetTriggersActive_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_SetTriggersActive_Frame, index), M11_M11_Partygirlassassin_SetTriggersActive_fc_strings };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PrayState_run_fc = { M11_M11_Partygirlassassin_PrayState_run, sizeof(M11_M11_Partygirlassassin_PrayState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_PrayState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_root_enter_fc = { M11_M11_Partygirlassassin_root_enter, sizeof(M11_M11_Partygirlassassin_root_enter_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_root_enter_Frame, itemIndex), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_state2_enter_fc = { M11_M11_Partygirlassassin_state2_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WatchForHitmanState_enter_fc = { M11_M11_Partygirlassassin_WatchForHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WatchForHitmanState_run_fc = { M11_M11_Partygirlassassin_WatchForHitmanState_run, sizeof(M11_M11_Partygirlassassin_WatchForHitmanState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_WatchForHitmanState_run_Frame, waitUntil), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkToStageState_run_fc = { M11_M11_Partygirlassassin_WalkToStageState_run, sizeof(M11_M11_Partygirlassassin_WalkToStageState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_WalkToStageState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KaraokeState_enter_fc = { M11_M11_Partygirlassassin_KaraokeState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KaraokeState_destroy_fc = { M11_M11_Partygirlassassin_KaraokeState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PickUpMicrophoneState_enter_fc = { M11_M11_Partygirlassassin_PickUpMicrophoneState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PickUpMicrophoneState_run_fc = { M11_M11_Partygirlassassin_PickUpMicrophoneState_run, sizeof(M11_M11_Partygirlassassin_PickUpMicrophoneState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_PickUpMicrophoneState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PutDownMicState_run_fc = { M11_M11_Partygirlassassin_PutDownMicState_run, sizeof(M11_M11_Partygirlassassin_PutDownMicState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_PutDownMicState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SingKaraokeState_enter_fc = { M11_M11_Partygirlassassin_SingKaraokeState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SingKaraokeState_destroy_fc = { M11_M11_Partygirlassassin_SingKaraokeState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PrayState_F187_fc = { M11_M11_Partygirlassassin_PrayState_F187, sizeof(M11_M11_Partygirlassassin_PrayState_F187_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SingKaraokeState_run_fc = { M11_M11_Partygirlassassin_SingKaraokeState_run, sizeof(M11_M11_Partygirlassassin_SingKaraokeState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_SingKaraokeState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SingKaraoke_fc = { M11_M11_Partygirlassassin_SingKaraoke, sizeof(M11_M11_Partygirlassassin_SingKaraoke_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_SingKaraoke_Frame, loopIndex), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_AreHandsEmpty_fc = { M11_M11_Partygirlassassin_AreHandsEmpty, sizeof(M11_M11_Partygirlassassin_AreHandsEmpty_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PhoneCallState_enter_fc = { M11_M11_Partygirlassassin_PhoneCallState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PhoneCallState_destroy_fc = { M11_M11_Partygirlassassin_PhoneCallState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PutDownPhoneState_destroy_fc = { M11_M11_Partygirlassassin_PutDownPhoneState_destroy, sizeof(M11_M11_Partygirlassassin_PutDownPhoneState_destroy_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_PutDownPhoneState_destroy_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PutDownPhoneState_run_fc = { M11_M11_Partygirlassassin_PutDownPhoneState_run, sizeof(M11_M11_Partygirlassassin_PutDownPhoneState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_PutDownPhoneState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_PhoneCallState_run_fc = { M11_M11_Partygirlassassin_PhoneCallState_run, sizeof(M11_M11_Partygirlassassin_PhoneCallState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_PhoneCallState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_TalkOnPhoneState_enter_fc = { M11_M11_Partygirlassassin_TalkOnPhoneState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_TalkOnPhoneState_run_fc = { M11_M11_Partygirlassassin_TalkOnPhoneState_run, sizeof(M11_M11_Partygirlassassin_TalkOnPhoneState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_TalkOnPhoneState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SpeakRadioLineState_run_fc = { M11_M11_Partygirlassassin_SpeakRadioLineState_run, sizeof(M11_M11_Partygirlassassin_SpeakRadioLineState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_SpeakRadioLineState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkBackToPostState_enter_fc = { M11_M11_Partygirlassassin_WalkBackToPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkBackToPostState_run_fc = { M11_M11_Partygirlassassin_WalkBackToPostState_run, sizeof(M11_M11_Partygirlassassin_WalkBackToPostState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_WalkBackToPostState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkToPhoneState_enter_fc = { M11_M11_Partygirlassassin_WalkToPhoneState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WalkToPhoneState_run_fc = { M11_M11_Partygirlassassin_WalkToPhoneState_run, sizeof(M11_M11_Partygirlassassin_WalkToPhoneState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_WalkToPhoneState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_DrawKnifeState_run_fc = { M11_M11_Partygirlassassin_DrawKnifeState_run, sizeof(M11_M11_Partygirlassassin_DrawKnifeState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_DrawKnifeState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_RevealAsAssassinState_enter_fc = { M11_M11_Partygirlassassin_RevealAsAssassinState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_RevealAsAssassinState_destroy_fc = { M11_M11_Partygirlassassin_RevealAsAssassinState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_destroy_fc = { M11_M11_Partygirlassassin_FleeFromHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_run_fc = { M11_M11_Partygirlassassin_FleeFromHitmanState_run, sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_FleeFromHitmanState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeReactionClip3State_run_fc = { M11_M11_Partygirlassassin_FleeReactionClip3State_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeReactionClip4State_run_fc = { M11_M11_Partygirlassassin_FleeReactionClip4State_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeReactionClip5State_run_fc = { M11_M11_Partygirlassassin_FleeReactionClip5State_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_TurnToFaceHitmanState_run_fc = { M11_M11_Partygirlassassin_TurnToFaceHitmanState_run, sizeof(M11_M11_Partygirlassassin_TurnToFaceHitmanState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_TurnToFaceHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_fc = { M11_M11_Partygirlassassin_ComputeSideRelativeToHitman, sizeof(M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_Frame, hitmanRef), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KnifeFightState_enter_fc = { M11_M11_Partygirlassassin_KnifeFightState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KnifeFightState_destroy_fc = { M11_M11_Partygirlassassin_KnifeFightState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_F192_fc = { M11_M11_Partygirlassassin_FleeFromHitmanState_F192, sizeof(LocalVarEntry), 0, 0 };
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
    s32 randomDist;
    f32 distToHitman;
    f32 randomPick;
    const STATECONTROLLER *chosenState;
} M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_Frame;
typedef char check_m11_m11_partygirlassassin_approachtargetforattackstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_Frame) == 0x28) ? 1 : -1];
static unsigned short M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_Frame, chosenState), SC_MEMBER_END(M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_Frame, chosenState), FIXUP_END };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_fc = { M11_M11_Partygirlassassin_ApproachTargetForAttackState_run, sizeof(M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_Frame, frameFlags), M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_fc_strings };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ChooseFleeSpot_fc = { M11_M11_Partygirlassassin_ChooseFleeSpot, sizeof(M11_M11_Partygirlassassin_ChooseFleeSpot_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_ChooseFleeSpot_Frame, spot), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_F191_fc = { M11_M11_Partygirlassassin_FleeFromHitmanState_F191, sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_F191_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_FleeFromHitmanState_F191_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ThrowKnifeState_run_fc = { M11_M11_Partygirlassassin_ThrowKnifeState_run, sizeof(M11_M11_Partygirlassassin_ThrowKnifeState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_ThrowKnifeState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_InitializeFleeSettings_fc = { M11_M11_Partygirlassassin_InitializeFleeSettings, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KnifeFightState_run_fc = { M11_M11_Partygirlassassin_KnifeFightState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_MoveMarkerToSelf_fc = { M11_M11_Partygirlassassin_MoveMarkerToSelf, sizeof(M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame, lineEnd), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_F189_fc = { M11_M11_Partygirlassassin_FleeFromHitmanState_F189, sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_F189_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_FleeFromHitmanState_F189_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState_F190_fc = { M11_M11_Partygirlassassin_FleeFromHitmanState_F190, sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame, unknown28), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ClampApproachToAnchor_fc = { M11_M11_Partygirlassassin_ClampApproachToAnchor, sizeof(M11_M11_Partygirlassassin_ClampApproachToAnchor_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_ClampApproachToAnchor_Frame, distToHitman), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_state26_run_fc = { M11_M11_Partygirlassassin_state26_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_DrawKnifeState_F188_fc = { M11_M11_Partygirlassassin_DrawKnifeState_F188, sizeof(M11_M11_Partygirlassassin_DrawKnifeState_F188_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_DrawKnifeState_F188_Frame, distancetoobject), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WaitInChapelState_enter_fc = { M11_M11_Partygirlassassin_WaitInChapelState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WaitInChapelState_destroy_fc = { M11_M11_Partygirlassassin_WaitInChapelState_destroy, sizeof(M11_M11_Partygirlassassin_WaitInChapelState_destroy_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_WaitInChapelState_destroy_Frame, chapelObject), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_fc = { M11_M11_Partygirlassassin_KillHitmanCutsceneState_run, sizeof(M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_LockDoorState_run_fc = { M11_M11_Partygirlassassin_LockDoorState_run, sizeof(M11_M11_Partygirlassassin_LockDoorState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_LockDoorState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_WaitInChapelState_run_fc = { M11_M11_Partygirlassassin_WaitInChapelState_run, sizeof(M11_M11_Partygirlassassin_WaitInChapelState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_WaitInChapelState_run_Frame, waitDeadline), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ApproachAndFaceTarget_fc = { M11_M11_Partygirlassassin_ApproachAndFaceTarget, sizeof(M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SneakBehindHitmanState_enter_fc = { M11_M11_Partygirlassassin_SneakBehindHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SneakBehindHitmanState_destroy_fc = { M11_M11_Partygirlassassin_SneakBehindHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_SneakBehindHitmanState_run_fc = { M11_M11_Partygirlassassin_SneakBehindHitmanState_run, sizeof(M11_M11_Partygirlassassin_SneakBehindHitmanState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_SneakBehindHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_HandleDeath_fc = { M11_M11_Partygirlassassin_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel_fc = { M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel, sizeof(M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_DrawKnife_fc = { M11_M11_Partygirlassassin_DrawKnife, sizeof(M11_M11_Partygirlassassin_DrawKnife_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_DrawKnife_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_root_run_fc = { M11_M11_Partygirlassassin_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_RevealAsTarget_fc = { M11_M11_Partygirlassassin_RevealAsTarget, sizeof(M11_M11_Partygirlassassin_RevealAsTarget_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_RevealAsTarget_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_StartAudienceClapping_fc = { M11_M11_Partygirlassassin_StartAudienceClapping, sizeof(M11_M11_Partygirlassassin_StartAudienceClapping_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_StartAudienceClapping_Frame, audienceIndex), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ShowGoToSeeToAudience_fc = { M11_M11_Partygirlassassin_ShowGoToSeeToAudience, sizeof(M11_M11_Partygirlassassin_ShowGoToSeeToAudience_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_ShowGoToSeeToAudience_Frame, nr), 0 };
static unsigned short M11_M11_Partygirlassassin_ReportHitmanAsDangerous_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame, report), SC_MEMBER_END(M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame, report.pData), FIXUP_END };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ReportHitmanAsDangerous_fc = { M11_M11_Partygirlassassin_ReportHitmanAsDangerous, sizeof(M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame, report), M11_M11_Partygirlassassin_ReportHitmanAsDangerous_fc_strings };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run_fc = { M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run, sizeof(M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_AllureOnelinerState_run_fc = { M11_M11_Partygirlassassin_AllureOnelinerState_run, sizeof(M11_M11_Partygirlassassin_AllureOnelinerState_run_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_AllureOnelinerState_run_Frame, randomRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Partygirlassassin_TurnByAngle_fc = { M11_M11_Partygirlassassin_TurnByAngle, sizeof(M11_M11_Partygirlassassin_TurnByAngle_Frame), SC_LOCALS_SIZE(M11_M11_Partygirlassassin_TurnByAngle_Frame, blendInFrames), 0 };
static unsigned short M11_M11_Partygirlassassin_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, fleeReactionClip3State), SC_MEMBER_END(M11_M11_Partygirlassassin_Variables, fleeReactionClip5State), FIXUP_END };
const STATECONTROLLER M11_M11_Partygirlassassin_root = { &M11_M11_Partygirlassassin_root_run_fc, &M11_M11_Partygirlassassin_root_enter_fc, 0, 0, M11_M11_Partygirlassassin_functions, 1, 6, &Alllevels_Armed_root, M11_M11_Partygirlassassin_root_strings };
const STATECONTROLLER M11_M11_Partygirlassassin_PrayState = { &M11_M11_Partygirlassassin_PrayState_run_fc, 0, 0, M11_M11_Partygirlassassin_PrayState_messages, M11_M11_Partygirlassassin_PrayState_functions, 2, 6, &M11_M11_Partygirlassassin_root, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_WatchForHitmanState = { &M11_M11_Partygirlassassin_WatchForHitmanState_run_fc, &M11_M11_Partygirlassassin_WatchForHitmanState_enter_fc, 0, M11_M11_Partygirlassassin_WatchForHitmanState_messages, M11_M11_Partygirlassassin_functions, 3, 6, &M11_M11_Partygirlassassin_state2, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_state2 = { &SuspendState_run_fc, &M11_M11_Partygirlassassin_state2_enter_fc, 0, M11_M11_Partygirlassassin_WatchForHitmanState_messages, M11_M11_Partygirlassassin_functions, 2, 6, &M11_M11_Partygirlassassin_root, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_WalkToStageState = { &M11_M11_Partygirlassassin_WalkToStageState_run_fc, 0, 0, M11_M11_Partygirlassassin_WatchForHitmanState_messages, M11_M11_Partygirlassassin_functions, 3, 6, &M11_M11_Partygirlassassin_state2, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_PickUpMicrophoneState = { &M11_M11_Partygirlassassin_PickUpMicrophoneState_run_fc, &M11_M11_Partygirlassassin_PickUpMicrophoneState_enter_fc, 0, 0, M11_M11_Partygirlassassin_functions, 3, 6, &M11_M11_Partygirlassassin_KaraokeState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_PutDownMicState = { &M11_M11_Partygirlassassin_PutDownMicState_run_fc, 0, 0, 0, M11_M11_Partygirlassassin_PrayState_functions, 3, 6, &M11_M11_Partygirlassassin_KaraokeState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_KaraokeState = { &SuspendState_run_fc, &M11_M11_Partygirlassassin_KaraokeState_enter_fc, &M11_M11_Partygirlassassin_KaraokeState_destroy_fc, 0, M11_M11_Partygirlassassin_functions, 2, 6, &M11_M11_Partygirlassassin_root, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_SingKaraokeState = { &M11_M11_Partygirlassassin_SingKaraokeState_run_fc, &M11_M11_Partygirlassassin_SingKaraokeState_enter_fc, &M11_M11_Partygirlassassin_SingKaraokeState_destroy_fc, 0, M11_M11_Partygirlassassin_PrayState_functions, 3, 6, &M11_M11_Partygirlassassin_KaraokeState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_PutDownPhoneState = { &M11_M11_Partygirlassassin_PutDownPhoneState_run_fc, 0, &M11_M11_Partygirlassassin_PutDownPhoneState_destroy_fc, M11_M11_Partygirlassassin_PutDownPhoneState_messages, M11_M11_Partygirlassassin_PrayState_functions, 3, 6, &M11_M11_Partygirlassassin_PhoneCallState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_PhoneCallState = { &M11_M11_Partygirlassassin_PhoneCallState_run_fc, &M11_M11_Partygirlassassin_PhoneCallState_enter_fc, &M11_M11_Partygirlassassin_PhoneCallState_destroy_fc, M11_M11_Partygirlassassin_PutDownPhoneState_messages, M11_M11_Partygirlassassin_PrayState_functions, 2, 6, &M11_M11_Partygirlassassin_root, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_TalkOnPhoneState = { &M11_M11_Partygirlassassin_TalkOnPhoneState_run_fc, &M11_M11_Partygirlassassin_TalkOnPhoneState_enter_fc, 0, M11_M11_Partygirlassassin_PutDownPhoneState_messages, M11_M11_Partygirlassassin_PrayState_functions, 3, 6, &M11_M11_Partygirlassassin_PhoneCallState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_SpeakRadioLineState = { &M11_M11_Partygirlassassin_SpeakRadioLineState_run_fc, 0, 0, M11_M11_Partygirlassassin_PutDownPhoneState_messages, M11_M11_Partygirlassassin_PrayState_functions, 3, 6, &M11_M11_Partygirlassassin_PhoneCallState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_WalkBackToPostState = { &M11_M11_Partygirlassassin_WalkBackToPostState_run_fc, &M11_M11_Partygirlassassin_WalkBackToPostState_enter_fc, 0, M11_M11_Partygirlassassin_PutDownPhoneState_messages, M11_M11_Partygirlassassin_PrayState_functions, 3, 6, &M11_M11_Partygirlassassin_PhoneCallState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_WalkToPhoneState = { &M11_M11_Partygirlassassin_WalkToPhoneState_run_fc, &M11_M11_Partygirlassassin_WalkToPhoneState_enter_fc, 0, M11_M11_Partygirlassassin_PutDownPhoneState_messages, M11_M11_Partygirlassassin_PrayState_functions, 3, 6, &M11_M11_Partygirlassassin_PhoneCallState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_DrawKnifeState = { &M11_M11_Partygirlassassin_DrawKnifeState_run_fc, 0, 0, M11_M11_Partygirlassassin_DrawKnifeState_messages, M11_M11_Partygirlassassin_DrawKnifeState_functions, 4, 6, &M11_M11_Partygirlassassin_RevealAsAssassinState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_FleeFromHitmanState = { &M11_M11_Partygirlassassin_FleeFromHitmanState_run_fc, 0, &M11_M11_Partygirlassassin_FleeFromHitmanState_destroy_fc, M11_M11_Partygirlassassin_FleeFromHitmanState_messages, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 5, 6, &M11_M11_Partygirlassassin_KnifeFightState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_FleeReactionClip3State = { &M11_M11_Partygirlassassin_FleeReactionClip3State_run_fc, 0, 0, M11_M11_Partygirlassassin_FleeFromHitmanState_messages, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 5, 6, &M11_M11_Partygirlassassin_KnifeFightState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_FleeReactionClip4State = { &M11_M11_Partygirlassassin_FleeReactionClip4State_run_fc, 0, 0, M11_M11_Partygirlassassin_FleeFromHitmanState_messages, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 5, 6, &M11_M11_Partygirlassassin_KnifeFightState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_FleeReactionClip5State = { &M11_M11_Partygirlassassin_FleeReactionClip5State_run_fc, 0, 0, M11_M11_Partygirlassassin_FleeFromHitmanState_messages, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 5, 6, &M11_M11_Partygirlassassin_KnifeFightState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_TurnToFaceHitmanState = { &M11_M11_Partygirlassassin_TurnToFaceHitmanState_run_fc, 0, 0, M11_M11_Partygirlassassin_FleeFromHitmanState_messages, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 5, 6, &M11_M11_Partygirlassassin_KnifeFightState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_ApproachTargetForAttackState = { &M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_fc, 0, 0, M11_M11_Partygirlassassin_FleeFromHitmanState_messages, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 5, 6, &M11_M11_Partygirlassassin_KnifeFightState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_ThrowKnifeState = { &M11_M11_Partygirlassassin_ThrowKnifeState_run_fc, 0, 0, M11_M11_Partygirlassassin_FleeFromHitmanState_messages, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 5, 6, &M11_M11_Partygirlassassin_KnifeFightState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_KnifeFightState = { &M11_M11_Partygirlassassin_KnifeFightState_run_fc, &M11_M11_Partygirlassassin_KnifeFightState_enter_fc, &M11_M11_Partygirlassassin_KnifeFightState_destroy_fc, M11_M11_Partygirlassassin_FleeFromHitmanState_messages, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 4, 6, &M11_M11_Partygirlassassin_RevealAsAssassinState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_state26 = { &M11_M11_Partygirlassassin_state26_run_fc, 0, 0, M11_M11_Partygirlassassin_state26_messages, M11_M11_Partygirlassassin_DrawKnifeState_functions, 4, 6, &M11_M11_Partygirlassassin_RevealAsAssassinState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_RevealAsAssassinState = { &SuspendState_run_fc, &M11_M11_Partygirlassassin_RevealAsAssassinState_enter_fc, &M11_M11_Partygirlassassin_RevealAsAssassinState_destroy_fc, M11_M11_Partygirlassassin_state26_messages, M11_M11_Partygirlassassin_DrawKnifeState_functions, 3, 6, &M11_M11_Partygirlassassin_WaitInChapelState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_KillHitmanCutsceneState = { &M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_fc, 0, 0, M11_M11_Partygirlassassin_KillHitmanCutsceneState_messages, M11_M11_Partygirlassassin_DrawKnifeState_functions, 3, 6, &M11_M11_Partygirlassassin_WaitInChapelState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_LockDoorState = { &M11_M11_Partygirlassassin_LockDoorState_run_fc, 0, 0, M11_M11_Partygirlassassin_LockDoorState_messages, M11_M11_Partygirlassassin_DrawKnifeState_functions, 3, 6, &M11_M11_Partygirlassassin_WaitInChapelState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_WaitInChapelState = { &M11_M11_Partygirlassassin_WaitInChapelState_run_fc, &M11_M11_Partygirlassassin_WaitInChapelState_enter_fc, &M11_M11_Partygirlassassin_WaitInChapelState_destroy_fc, M11_M11_Partygirlassassin_state26_messages, M11_M11_Partygirlassassin_DrawKnifeState_functions, 2, 6, &M11_M11_Partygirlassassin_root, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_SneakBehindHitmanState = { &M11_M11_Partygirlassassin_SneakBehindHitmanState_run_fc, &M11_M11_Partygirlassassin_SneakBehindHitmanState_enter_fc, &M11_M11_Partygirlassassin_SneakBehindHitmanState_destroy_fc, M11_M11_Partygirlassassin_state26_messages, M11_M11_Partygirlassassin_DrawKnifeState_functions, 3, 6, &M11_M11_Partygirlassassin_WaitInChapelState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_ApproachHitmanForAllureState = { &M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run_fc, 0, 0, 0, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 3, 6, &M11_M11_Partygirlassassin_AllureHitmanState, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_AllureHitmanState = { &SuspendState_run_fc, 0, 0, 0, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 2, 6, &M11_M11_Partygirlassassin_root, 0 };
const STATECONTROLLER M11_M11_Partygirlassassin_AllureOnelinerState = { &M11_M11_Partygirlassassin_AllureOnelinerState_run_fc, 0, 0, 0, M11_M11_Partygirlassassin_FleeFromHitmanState_functions, 3, 6, &M11_M11_Partygirlassassin_AllureHitmanState, 0 };
static const SCRIPTIMPORT M11_M11_Partygirlassassin_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Partygirlassassin_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s16 metakeyframenr;
    s16 metakeyframenr2;
    f32 deadline;
    u8 unknown8[52];
} M11_M11_Partygirlassassin_SingKaraokeState_Variables;
typedef char check_m11_m11_partygirlassassin_singkaraokestate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_SingKaraokeState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0;
    s8 unknown1;
    u8 unknown2[58];
} M11_M11_Partygirlassassin_KnifeFightState_Variables;
typedef char check_m11_m11_partygirlassassin_knifefightstate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_KnifeFightState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 deactivateOnExit : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M11_M11_Partygirlassassin_state26_Variables;
typedef char check_m11_m11_partygirlassassin_state26_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_state26_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
        };
    };
    u8 flags0Pad[3];
    u8 unknown4[56];
} M11_M11_Partygirlassassin_WaitInChapelState_Variables;
typedef char check_m11_m11_partygirlassassin_waitinchapelstate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Partygirlassassin_WaitInChapelState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Partygirlassassin_SingKaraokeState_Variables singKaraokeState;
    M11_M11_Partygirlassassin_KnifeFightState_Variables knifeFightState;
    M11_M11_Partygirlassassin_state26_Variables state26;
    M11_M11_Partygirlassassin_WaitInChapelState_Variables waitInChapelState;
    Alllevels_Armed_StateVariables inherited;
} M11_M11_Partygirlassassin_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Partygirlassassin = {
    "M11_M11_Partygirlassassin",
    sizeof(M11_M11_Partygirlassassin_Variables),
    sizeof(M11_M11_Partygirlassassin_StateVariables),
    &M11_M11_Partygirlassassin_root,
    &__ob_script_Alllevels_Armed,
    M11_M11_Partygirlassassin_virtual_states,
    M11_M11_Partygirlassassin_ProcessMessage,
    M11_M11_Partygirlassassin_Initialize,
    M11_M11_Partygirlassassin_statics,
    M11_M11_Partygirlassassin_Imports,
    M11_M11_Partygirlassassin_StaticImports,
    M11_M11_Partygirlassassin_UnpackResources,
    M11_M11_Partygirlassassin_UnpackStaticResources,
    M11_M11_Partygirlassassin_properties
};



typedef union {
    Alllevels_Human_PlaceLeftHandItemAtObject100Animation_Frame Alllevels_Human_PlaceLeftHandItemAtObject100Animation;
    Alllevels_Human_PlaceLeftHandItemAtObject120Animation_Frame Alllevels_Human_PlaceLeftHandItemAtObject120Animation;
    Alllevels_Human_PlaceLeftHandItemAtObject75Animation_Frame Alllevels_Human_PlaceLeftHandItemAtObject75Animation;
    Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_Frame Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation;
} M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Children;

f32 M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DropHeightFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile REF itemRef;
        volatile REF surfaceRef;
        volatile f32 heightDelta;
        volatile f32 clampedHeight;
        v3 actorPos;
        v3 surfacePos;
    };
    struct PlaceItemArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        REF itemRef;
        REF surfaceRef;
    };
    typedef char check_pga_5108_layout[(sizeof(void *) != 4 || (sizeof(struct DropHeightFrame) == 0x40 && sizeof(struct PlaceItemArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct DropHeightFrame *frame = (struct DropHeightFrame *)pFrame;
    const volatile struct DropHeightFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(&frame->actorPos, pSS->m_rThis);
        ScriptImports.Scene__Getobjectposition(&frame->surfacePos, frame->surfaceRef);
        frame->heightDelta = vframe->surfacePos.y - vframe->actorPos.y;
        if (150.0f < frame->heightDelta) {
            frame->heightDelta = 150.0f;
        }
        frame->clampedHeight = frame->heightDelta;
        if (frame->clampedHeight < 88.0f) {
            if (frame->clampedHeight < 40.0f) {
                struct PlaceItemArgs *args = (struct PlaceItemArgs *)pFrame->m_pNextVariables;
                args->itemRef = frame->itemRef;
                args->surfaceRef = frame->surfaceRef;
                args->flags.b0 = frame->flags.b0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_fc);
                return SC_CONTINUE;
            case 2:;
            } else {
                struct PlaceItemArgs *args = (struct PlaceItemArgs *)pFrame->m_pNextVariables;
                args->itemRef = frame->itemRef;
                args->surfaceRef = frame->surfaceRef;
                args->flags.b0 = frame->flags.b0;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceLeftHandItemAtObject75Animation_fc);
                return SC_CONTINUE;
            case 3:;
            }
        } else {
            if (frame->clampedHeight < 110.0f) {
                struct PlaceItemArgs *args = (struct PlaceItemArgs *)pFrame->m_pNextVariables;
                args->itemRef = frame->itemRef;
                args->surfaceRef = frame->surfaceRef;
                args->flags.b0 = frame->flags.b0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaceLeftHandItemAtObject100Animation_fc);
                return SC_CONTINUE;
            case 4:;
            } else {
                struct PlaceItemArgs *args = (struct PlaceItemArgs *)pFrame->m_pNextVariables;
                args->itemRef = frame->itemRef;
                args->surfaceRef = frame->surfaceRef;
                args->flags.b0 = frame->flags.b0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceLeftHandItemAtObject120Animation_fc);
                return SC_CONTINUE;
            case 5:;
            }
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_SetTriggersActive(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyGirlVars {
        u8 pad_000[0x384];
        REF triggerList;
    };
    struct ToggleTriggersFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile u8 index;
        u8 pad_19[3];
        volatile ZMSG commandMsg;
        u8 pad_1E[2];
        void *volatile commandData;
    };
    typedef char check_pga_f3c8_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x388 && sizeof(struct ToggleTriggersFrame) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Partygirlassassin_Variables *vars = pSS->m_pScriptVariables;
    struct ToggleTriggersFrame *frame = (struct ToggleTriggersFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->flags.b0) {
            frame->commandData = NULL;
            frame->commandMsg = MSG_activate;
            frame->index = 0;
        } else {
            frame->commandData = NULL;
            frame->commandMsg = MSG_deactivate;
            frame->index = 0;
        }
        for (;;) {
        case 2:
        case 5:
            if ((s8)frame->index >= ScriptImports.Zlist__Getcount(vars->triggerList)) {
                break;
            }
            SF.SendCommand(
                ScriptImports.Zlist__Getref(vars->triggerList, (s8)frame->index),
                frame->commandMsg,
                frame->commandData,
                pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            frame->index = frame->index + 1;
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

void M11_M11_Partygirlassassin_PrayState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        volatile u32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkArea) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2A4)];
        REF stageTriggerRef;
        u8 pad_328[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, deathDeactivateObject) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, lockedDoor)];
        REF allureTriggerRef;
    };
    struct SenderMessage {
        REF sender;
    };
    struct HandsFreeFrame {
        LocalVarEntry header;
        u8 handsFree;
        u8 pad_15[3];
    };
    struct StateChangeFrame {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *volatile target;
    };
    typedef char check_pga_0b79e0_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x344 && sizeof(struct SenderMessage) == 4 && sizeof(struct HandsFreeFrame) == 0x18 && sizeof(struct StateChangeFrame) == 0x20)) ? 1 : -1];

    volatile u8 handsFree;
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    LocalVarEntry *callFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    REF sender;
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    sender = ((const struct SenderMessage *)pData)->sender;
    if (sender == vars->stageTriggerRef) {
        vars->flags |= 0x10C0U;
        ((struct StateChangeFrame *)callFrame)->target = &M11_M11_Partygirlassassin_PhoneCallState;
        __ob_rt_call_state(pSS, callFrame, 7, &__ob_rt_change_state);
    } else if (sender == vars->allureTriggerRef) {
        vars->flags |= 0x40U;
        __ob_rt_call(pSS, callFrame, 8, &M11_M11_Partygirlassassin_AreHandsEmpty_fc);
        handsFree = ((M11_M11_Partygirlassassin_AreHandsEmpty_Frame *)callFrame)->handsFree;
        if ((vars->flags & 4U) != 0 && handsFree != 0) {
            ((ScriptStateTransitionFrame *)callFrame)->target = &M11_M11_Partygirlassassin_ApproachHitmanForAllureState;
            __ob_rt_call_state(pSS, callFrame, 9, &__ob_rt_change_state);
        }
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

void M11_M11_Partygirlassassin_PrayState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M11_M11_Partygirlassassin_PrayState_on_checkinsideenter(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_PrayState_run_Children;

f32 M11_M11_Partygirlassassin_PrayState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Partygirlassassin_PrayState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    sptr waypointTarget;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Partygirlassassin_PrayState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_PrayState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_PrayState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = ((sptr)pScriptVariables->stageWalkNextState);
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user = *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        vframe->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next2;
            vargs->clip = pScriptVariables->prayer;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        waypointTarget = pScriptVariables->prayWaypoint;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user = *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        next = pFrame->m_pNextVariables;
        vframe->secondCallResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = pScriptVariables->prayer;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_PhoneCallState;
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

typedef union {
    LocalVarEntry header;
    M11_M11_Partygirlassassin_SetTriggersActive_Frame M11_M11_Partygirlassassin_SetTriggersActive;
} M11_M11_Partygirlassassin_root_enter_Children;

f32 M11_M11_Partygirlassassin_root_enter(ScriptState *pSS) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, idleState)];
        const STATECONTROLLER *nextState;
        u8 pad_02C[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, moveSet) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, approachSource)];
        s32 sideMode;
        u8 pad_044[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, pathStatus)];
        ScriptFlagWord flags;
        s32 animFrameCount;
        u8 pad_2A8[0x0C];
        s32 hitCount;
        s32 currentKnifeIndex;
        s32 knifeCount;
        u8 pad_2C0[4];
        s32 audioPauseObj;
        f32 initialTimer;
        u8 pad_2CC[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, hitpoints) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, attackMaxDist0)];
        f32 initialHitPoints;
        u8 pad_2F0[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2F8) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, cutSequence)];
        REF activeKnife;
        u8 pad_2FC[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef318) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, karaokeDeactivateTarget)];
        REF micItem;
        u8 pad_31C[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, chapelObject) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, phone)];
        REF deactivateTarget;
        u8 pad_340[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, clip3) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, deathDeactivateObject)];
        anim attackHorizAnim;
        anim attackVertAnim;
        anim attackVertHackAnim;
        anim hangOutBarAnim;
        anim combatAmbientAnim;
        anim combatJuggleAnim;
        anim walkToWaitBarAnim;
        anim waitBarToWalkAnim;
        anim phonePutAwayAnim;
        anim phoneTalkAnim;
        anim phoneTakeOutAnim;
        anim singAnim;
        anim throwKnifeAnim;
        anim turnLeft135Anim;
        anim turnLeft180Anim;
        anim turnLeft45Anim;
        anim turnLeft90Anim;
        anim unlockDoorAnim;
        anim waitPrayAnim;
        anim activeAnim;
        u8 pad_37C[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef380) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, fleeSpots)];
        REF knifeList;
        u8 pad_384[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef388) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, triggerList)];
        REF micAnchor;
    };
    struct RootEnterFrame {
        LocalVarEntry header;
        volatile s32 itemIndex;
    };
    struct ToggleTriggersArgs {
        LocalVarEntry header;
        u8 flags;
    };
    typedef char check_pga_root_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x38C && sizeof(struct RootEnterFrame) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct RootEnterFrame *frame = (struct RootEnterFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partygirlassassin_root_enter_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        vars->singAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sing");
        vars->hangOutBarAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/HangOutBar");
        vars->walkToWaitBarAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Walk_To_Wait_Bar");
        vars->waitBarToWalkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Wait_Bar_To_Walk");
        vars->phoneTakeOutAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Take_Out");
        vars->phonePutAwayAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Put_Away");
        vars->phoneTalkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Phone_Talk");
        vars->waitPrayAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Angel_Wait_Pray");
        vars->unlockDoorAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Hero_Generic/Unlock_Door");
        vars->turnLeft45Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Turn_Left_45_Quick");
        vars->turnLeft90Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Turn_Left_90_Quick");
        vars->turnLeft135Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Turn_Left_135_Quick");
        vars->turnLeft180Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Turn_Left_180_Quick");
        vars->attackHorizAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Attack_Horizontal");
        vars->attackVertAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Attack_Vertical");
        vars->attackVertHackAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Attack_Vertical_Hack");
        vars->combatAmbientAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Combat_Ambient");
        vars->combatJuggleAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Combat_Ambient_Juggle");
        vars->throwKnifeAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Throw_Knife");
        vars->animFrameCount = 0;
        vars->audioPauseObj = 0;
        vars->initialTimer = 2.0f;
        vars->activeAnim = 0;
        vars->flags.bits.b7 = 0;
        vars->flags.bits.b12 = 0;
        vars->flags.bits.b2 = 0;
        vars->flags.bits.b6 = 0;
        vars->flags.bits.b5 = 0;
        vars->flags.bits.b4 = 0;
        vars->flags.bits.b10 = 0;
        vars->flags.bits.b8 = 1;
        vars->flags.bits.b11 = 0;
        vars->nextState = &M11_M11_Partygirlassassin_WatchForHitmanState;
        SF.SendCommand(vars->deactivateTarget, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ScriptImports.Zgeom__Copyobjectposdir(vars->micAnchor, vars->micItem);
        vars->initialHitPoints = ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis);
        vars->hitCount = 0;
        vars->flags.bits.b1 = 0;
        vars->flags.bits.b9 = 0;
        vars->currentKnifeIndex = -1;
        vars->knifeCount = ScriptImports.Zlist__Getcount(vars->knifeList);
        vars->activeKnife = 0;
        frame->itemIndex = 0;
        for (;;) {
        case 4:
        case 6:
            if (frame->itemIndex >= vars->knifeCount) {
                break;
            }
            if (ScriptImports.Item__Getowner(ScriptImports.Zlist__Getref(vars->knifeList, frame->itemIndex)) == 0) {
                ScriptImports.Item__Setowner(pSS->m_rThis, ScriptImports.Zlist__Getref(vars->knifeList, frame->itemIndex));
            }
        case 5:
            frame->itemIndex++;
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        }
    case 7:
        ScriptImports.M11Levelcontrol__Setangel(pSS->m_rThis);
        vars->sideMode = 0;
        ((struct ToggleTriggersArgs *)pFrame->m_pNextVariables)->flags &= (u8)~1U;
        __ob_rt_call(pSS, pFrame, 8, &M11_M11_Partygirlassassin_SetTriggersActive_fc);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_state2_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2A0_2 = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_WatchForHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_WatchForHitmanState_run_Children;

f32 M11_M11_Partygirlassassin_WatchForHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_WatchForHitmanState_run_Frame *frame;
    volatile M11_M11_Partygirlassassin_WatchForHitmanState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *next2;
    LocalVarEntry *child;
    s32 checkAreaFlags;
    u16 animationClip;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_WatchForHitmanState_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Partygirlassassin_WatchForHitmanState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_WatchForHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_WatchForHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->spot);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        frame->waitUntil = (f32)(ScriptImports.Engine__Gettime() + 40.0f);
        pScriptVariables->barExitPending = 1;
        next2 = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables;
        next2->clip = pScriptVariables->clip;
        next2->spot = pScriptVariables->spot;
        next2->landing = 5.0f;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
wait_check:
        if (vframe->waitUntil <= ScriptImports.Engine__Gettime()) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = pScriptVariables->prayer;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        animationClip = pScriptVariables->watchIdleAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        if (!(pScriptVariables->checkAreaFlags & 0x40) && ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) {
            pScriptVariables->flag2A0_6 = 1;
        }
        goto wait_check;
    case 8: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->prayer;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 9:
        checkAreaFlags = pScriptVariables->checkAreaFlags;
        pScriptVariables->checkAreaFlags = checkAreaFlags & ~0x20;
        if ((checkAreaFlags & 0x40) || ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) {
            animationClip = pScriptVariables->barExit;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
            }
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 11:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 10:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_WalkToStageState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M11_M11_Partygirlassassin_WatchForHitmanState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        volatile u32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkArea) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2A4)];
        REF stageTriggerRef;
        u8 pad_328[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, deathDeactivateObject) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, lockedDoor)];
        REF allureTriggerRef;
    };
    struct SenderMessage {
        REF sender;
    };
    struct HandsFreeFrame {
        LocalVarEntry header;
        u8 handsFree;
        u8 pad_15[3];
    };
    struct StateChangeFrame {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *volatile target;
    };
    typedef char check_pga_0b86b4_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x344 && sizeof(struct SenderMessage) == 4 && sizeof(struct HandsFreeFrame) == 0x18 && sizeof(struct StateChangeFrame) == 0x20)) ? 1 : -1];

    volatile u8 handsFree;
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    LocalVarEntry *callFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    REF sender;
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    sender = ((const struct SenderMessage *)pData)->sender;
    if (sender == vars->stageTriggerRef) {
        vars->flags |= 0x10C0U;
        ((struct StateChangeFrame *)callFrame)->target = &M11_M11_Partygirlassassin_PhoneCallState;
        __ob_rt_call_state(pSS, callFrame, 4, &__ob_rt_change_state);
    } else if (sender == vars->allureTriggerRef) {
        vars->flags |= 0x40U;
        __ob_rt_call(pSS, callFrame, 5, &M11_M11_Partygirlassassin_AreHandsEmpty_fc);
        handsFree = ((M11_M11_Partygirlassassin_AreHandsEmpty_Frame *)callFrame)->handsFree;
        if ((vars->flags & 4U) != 0 && handsFree != 0) {
            ((ScriptStateTransitionFrame *)callFrame)->target = &M11_M11_Partygirlassassin_ApproachHitmanForAllureState;
            __ob_rt_call_state(pSS, callFrame, 6, &__ob_rt_change_state);
        }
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

void M11_M11_Partygirlassassin_WatchForHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M11_M11_Partygirlassassin_WatchForHitmanState_on_checkinsideenter(pSS, msg, pData);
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
} M11_M11_Partygirlassassin_WalkToStageState_run_Children;

f32 M11_M11_Partygirlassassin_WalkToStageState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_WalkToStageState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_WalkToStageState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_WalkToStageState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_WalkToStageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->stageWalkNextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M11_M11_Partygirlassassin_PickUpMicrophoneState;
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

void M11_M11_Partygirlassassin_Imports(ScriptState *pSS) {
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef30C, sizeof(pScriptVariables->importedRef30C));
    SF.Input(&pScriptVariables->stageWalkNextState, sizeof(pScriptVariables->stageWalkNextState));
    SF.Input(&pScriptVariables->karaokeDeactivateTarget, sizeof(pScriptVariables->karaokeDeactivateTarget));
    SF.Input(&pScriptVariables->waypoint, sizeof(pScriptVariables->waypoint));
    SF.Input(&pScriptVariables->spot, sizeof(pScriptVariables->spot));
    SF.Input(&pScriptVariables->checkArea, sizeof(pScriptVariables->checkArea));
    SF.Input(&pScriptVariables->audience, sizeof(pScriptVariables->audience));
    SF.Input(&pScriptVariables->deathDeactivateObject, sizeof(pScriptVariables->deathDeactivateObject));
    SF.Input(&pScriptVariables->lockedDoor, sizeof(pScriptVariables->lockedDoor));
    SF.Input(&pScriptVariables->phoneWalkNextState, sizeof(pScriptVariables->phoneWalkNextState));
    SF.Input(&pScriptVariables->phoneCallNextState, sizeof(pScriptVariables->phoneCallNextState));
    SF.Input(&pScriptVariables->importedRef320, sizeof(pScriptVariables->importedRef320));
    SF.Input(&pScriptVariables->importedRef318, sizeof(pScriptVariables->importedRef318));
    SF.Input(&pScriptVariables->phone, sizeof(pScriptVariables->phone));
    SF.Input(&pScriptVariables->karaokeScriptTarget, sizeof(pScriptVariables->karaokeScriptTarget));
    SF.Input(&pScriptVariables->firstFriskBox, sizeof(pScriptVariables->firstFriskBox));
    SF.Input(&pScriptVariables->secondFriskBox, sizeof(pScriptVariables->secondFriskBox));
    SF.Input(&pScriptVariables->chapelObject, sizeof(pScriptVariables->chapelObject));
    SF.Input(&pScriptVariables->prayWaypoint, sizeof(pScriptVariables->prayWaypoint));
    SF.Input(&pScriptVariables->karaokeStopTarget, sizeof(pScriptVariables->karaokeStopTarget));
    SF.Input(&pScriptVariables->cutSequence, sizeof(pScriptVariables->cutSequence));
    SF.Input(&pScriptVariables->importedRef388, sizeof(pScriptVariables->importedRef388));
    SF.Input(&pScriptVariables->triggerList, sizeof(pScriptVariables->triggerList));
    SF.Input(&pScriptVariables->importedRef380, sizeof(pScriptVariables->importedRef380));
    SF.Input(&pScriptVariables->marker, sizeof(pScriptVariables->marker));
    SF.Input(&pScriptVariables->fleeSpots, sizeof(pScriptVariables->fleeSpots));
}

f32 M11_M11_Partygirlassassin_KaraokeState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2A0_2 = 0;
        SF.SendCommand(pScriptVariables->karaokeDeactivateTarget, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_KaraokeState_destroy(ScriptState *pSS) {
    s8 messageData;
    M11_M11_Partygirlassassin_SetTriggersActive_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 result;
    s32 resume;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_SetTriggersActive_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_SetTriggersActive_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2A0_2 = 1;
        messageData = 0;
        SF.SendScriptCommand(pScriptVariables->karaokeScriptTarget, MSG_evm11_karaokeonnow, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        next = (M11_M11_Partygirlassassin_SetTriggersActive_Frame *)pFrame->m_pNextVariables;
        next->frameFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_SetTriggersActive_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M11_M11_Partygirlassassin_SetTriggersActive_Frame M11_M11_Partygirlassassin_SetTriggersActive;
    M11_M11_Partygirlassassin_ShowGoToSeeToAudience_Frame M11_M11_Partygirlassassin_ShowGoToSeeToAudience;
} M11_M11_Partygirlassassin_PickUpMicrophoneState_enter_Children;

f32 M11_M11_Partygirlassassin_PickUpMicrophoneState_enter(ScriptState *pSS) {
    s8 messageData;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    M11_M11_Partygirlassassin_SetTriggersActive_Frame *next2;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 result;
    u32 resume;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_PickUpMicrophoneState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_PickUpMicrophoneState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        *(u16 *)&next->clip = (u16)pScriptVariables->prayer;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_ShowGoToSeeToAudience_fc);
        return SC_CONTINUE;
    case 3:
        messageData = 1;
        SF.SendScriptCommand(pScriptVariables->karaokeScriptTarget, MSG_evm11_karaokeonnow, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 5.0f;
    case 5:
        next2 = (M11_M11_Partygirlassassin_SetTriggersActive_Frame *)pFrame->m_pNextVariables;
        next2->frameFlags |= 1;
        __ob_rt_call(pSS, pFrame, 6, &M11_M11_Partygirlassassin_SetTriggersActive_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemRightHandDefaultAnimation_Frame Alllevels_Human_PickUpItemRightHandDefaultAnimation;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_PickUpMicrophoneState_run_Children;

f32 M11_M11_Partygirlassassin_PickUpMicrophoneState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, idleState)];
        const STATECONTROLLER *nextState;
        u8 pad_02C[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef318) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, approachSource)];
        REF micItem;
        u8 pad_31C[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef388) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, phone)];
        REF micAnchor;
    };
    struct PickupMicFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile f32 waitDeadline;
        SC_POINTER_TYPED_WORD(void *)moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF item;
    };
    typedef char check_pga_s6_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x38C && sizeof(struct PickupMicFrame) == 0x20 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PickupItemArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct PickupMicFrame *frame = (struct PickupMicFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partygirlassassin_PickUpMicrophoneState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_PickUpMicrophoneState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->waitDeadline = ScriptImports.Engine__Gettime() + 4.0f;
    case 2:
    case 3:
    case 5:
        if (!(frame->waitDeadline <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.1f;
        }
    case 6: {
        volatile struct MoveToSpotArgs *args;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
        args = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        args->target = vars->micAnchor;
        args->callback = NULL;
        args->flags &= (u8)~1U;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 7: {
        struct PickupItemArgs *args = (struct PickupItemArgs *)pFrame->m_pNextVariables;
        ((volatile struct PickupMicFrame *)frame)->moveResult = ((const volatile struct MoveToSpotArgs *)args)->result;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ((volatile struct PickupItemArgs *)args)->item = vars->micItem;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PickUpItemRightHandDefaultAnimation_fc);
        return SC_CONTINUE;
    }
    case 8:
        frame->flags.b0 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->nextState = &M11_M11_Partygirlassassin_PutDownMicState;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_SingKaraokeState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 9:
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
    Alllevels_Human_PlaceRightHandItemAtObject_Frame Alllevels_Human_PlaceRightHandItemAtObject;
    M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Frame M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_PutDownMicState_run_Children;

f32 M11_M11_Partygirlassassin_PutDownMicState_run(ScriptState *pSS) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, idleState)];
        const STATECONTROLLER *nextState;
        u8 pad_02C[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef318) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, approachSource)];
        REF micItem;
        u8 pad_31C[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef388) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, phone)];
        REF micAnchor;
    };
    struct PutDownMicFrame {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlaceMicArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        REF item;
        REF anchor;
    };
    typedef char check_pga_s7_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x38C && sizeof(struct PutDownMicFrame) == 0x18 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PlaceMicArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    M11_M11_Partygirlassassin_PutDownMicState_run_Frame *frame = (M11_M11_Partygirlassassin_PutDownMicState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partygirlassassin_PutDownMicState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_PutDownMicState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToSpotArgs *args;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
        args = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = vars->micAnchor;
            vargs->followUp = NULL;
        }
        args->flags &= (u8)~1U;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((SC_POINTER_TYPED_WORD(void *))((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            volatile struct PlaceMicArgs *args = (volatile struct PlaceMicArgs *)pFrame->m_pNextVariables;
            {
                volatile M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Frame *vargs = (volatile M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_Frame *)args;
                vargs->itemRef = vars->micItem;
                vargs->surfaceRef = vars->micAnchor;
            }
            args->flags |= 1U;
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_PlaceItemAtSurfaceHeight_fc);
            return SC_CONTINUE;
        case 3:;
        } else {
            volatile struct PlaceMicArgs *args = (volatile struct PlaceMicArgs *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Human_PlaceRightHandItemAtObject_Frame *vargs = (volatile Alllevels_Human_PlaceRightHandItemAtObject_Frame *)args;
                vargs->item = vars->micItem;
                vargs->spot = vars->micAnchor;
            }
            args->flags |= 1U;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
            return SC_CONTINUE;
        case 4:;
        }
        vars->nextState = &M11_M11_Partygirlassassin_PhoneCallState;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_PrayState;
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

f32 M11_M11_Partygirlassassin_SingKaraokeState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;
    M11_M11_Partygirlassassin_SingKaraokeState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->clip2, eMeta_LEFT_HAND);
        pStateVariables->metakeyframenr2 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->clip2, eMeta_RIGHT_HAND);
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 800.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_SingKaraokeState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        pScriptVariables->checkAreaOccupied = 0;
        SF.SendCommand(pScriptVariables->karaokeStopTarget, MSG_evm11_stopkaraoke, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_PrayState_F187_Children;

f32 M11_M11_Partygirlassassin_PrayState_F187(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Partygirlassassin_PrayState_F187_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_SingKaraokeState_Variables *pStateVariables;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Partygirlassassin_PrayState_F187_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_PrayState_F187_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_PrayState_F187_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = pScriptVariables->prayer;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        if (!(vframe->targetTime != -1.0f)) {
        case 3:
        case 4:
        case 7:
check_karaoke_window:
            if (ScriptImports.M11Levelcontrol__Karoketimeplayed() == 0.0f || 145.0f <= ScriptImports.M11Levelcontrol__Karoketimeplayed()) {
                break;
            }
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.1f;
        } else {
        case 9:
        case 10:
        case 13:
check_prayer_target_time:
            if (vframe->targetTime <= ScriptImports.M11Levelcontrol__Karoketimeplayed()) {
                break;
            }
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
        case 11:
            pFrame->m_lFunctionIndex = 12;
            return 0.1f;
        }
        return 0.0f;
    case 6:
        if (*(f32 *)&pStateVariables->deadline < ScriptImports.Engine__Gettime()) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_PutDownMicState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            goto check_karaoke_window;
        }
    case 12:
        if (*(f32 *)&pStateVariables->deadline < ScriptImports.Engine__Gettime()) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_PutDownMicState;
            __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            goto check_prayer_target_time;
        }
    case 8:
    case 14:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M11_M11_Partygirlassassin_PrayState_F187_Frame M11_M11_Partygirlassassin_PrayState_F187;
    M11_M11_Partygirlassassin_SingKaraoke_Frame M11_M11_Partygirlassassin_SingKaraoke;
    M11_M11_Partygirlassassin_StartAudienceClapping_Frame M11_M11_Partygirlassassin_StartAudienceClapping;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_SingKaraokeState_run_Children;

f32 M11_M11_Partygirlassassin_SingKaraokeState_run(ScriptState *pSS) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        ScriptFlagWord flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, musicSound) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2A4)];
        u32 audioPauseObj;
        u8 pad_2C8[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef30C) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, blendInFrames)];
        REF karaokeSpot;
        REF karaokeSpeakerB;
        REF karaokeSpeakerA;
        u8 pad_318[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, prayer) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef318)];
        anim waitPrayAnim;
    };
    struct KaraokeStateVars {
        s16 swapFrame1;
        s16 swapFrame2;
        f32 deadline;
    };
    struct KaraokeRunFrame {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct WaitKaraokeArgs {
        LocalVarEntry header;
        f32 targetTime;
    };
    struct SingLoopArgs {
        LocalVarEntry header;
        u8 repeatCount;
    };
    struct KaraokeStartMsg {
        REF singer;
    };
    struct KaraokeOnNowMsg {
        s8 enabled;
    };
    typedef char check_pga_s8_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x37C && sizeof(struct KaraokeStateVars) == 8 && sizeof(struct KaraokeRunFrame) == 0x18 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct WaitKaraokeArgs) == 0x18 && sizeof(struct KaraokeStartMsg) == 4 && sizeof(struct KaraokeOnNowMsg) == 1)) ? 1 : -1];

    struct KaraokeStartMsg startMsgA;
    struct KaraokeStartMsg startMsgB;
    struct KaraokeOnNowMsg onNowMsg;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    M11_M11_Partygirlassassin_SingKaraokeState_Variables *stateVars = pSS->m_pStateVariables;
    M11_M11_Partygirlassassin_SingKaraokeState_run_Frame *frame = (M11_M11_Partygirlassassin_SingKaraokeState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partygirlassassin_SingKaraokeState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_SingKaraokeState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToSpotArgs *args = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        args->target = vars->karaokeSpot;
        args->callback = NULL;
        args->flags |= 1U;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        startMsgA.singer = pSS->m_rThis;
        SF.SendCommand(vars->karaokeSpeakerA, MSG_evm11_startkaraoke, &startMsgA, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3: {
        volatile struct PlayAnimArgs *args;
        stateVars->deadline = ScriptImports.Engine__Gettime() + 180.0f;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = vars->waitPrayAnim;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
        vars->flags.bits.b11 = 0;
        ScriptImports.Silevelcontrol__Audioaddpauseobject(vars->audioPauseObj);
        pFrame->m_lFunctionIndex = 5;
        return 5.0f;
    case 5:
        startMsgB.singer = pSS->m_rThis;
        SF.SendCommand(vars->karaokeSpeakerB, MSG_evm11_startkaraoke, &startMsgB, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
    case 7:
    case 8:
    case 11:
wait_karaoke:
        if (!(15.5f <= ScriptImports.M11Levelcontrol__Karoketimeplayed())) {
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            pFrame->m_lFunctionIndex = 10;
            return 0.1f;
        case 10:
            if (stateVars->deadline < ScriptImports.Engine__Gettime()) {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_PutDownMicState;
                __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
            goto wait_karaoke;
        }
    case 12:
        ((M11_M11_Partygirlassassin_PrayState_F187_Frame *)pFrame->m_pNextVariables)->targetTime = 15.5f;
        __ob_rt_call(pSS, pFrame, 13, &M11_M11_Partygirlassassin_PrayState_F187_fc);
        return SC_CONTINUE;
    case 13:
        ((struct SingLoopArgs *)pFrame->m_pNextVariables)->repeatCount = 1;
        __ob_rt_call(pSS, pFrame, 14, &M11_M11_Partygirlassassin_SingKaraoke_fc);
        return SC_CONTINUE;
    case 14:
        ((M11_M11_Partygirlassassin_PrayState_F187_Frame *)pFrame->m_pNextVariables)->targetTime = 79.5f;
        __ob_rt_call(pSS, pFrame, 15, &M11_M11_Partygirlassassin_PrayState_F187_fc);
        return SC_CONTINUE;
    case 15:
        ((struct SingLoopArgs *)pFrame->m_pNextVariables)->repeatCount = 2;
        __ob_rt_call(pSS, pFrame, 16, &M11_M11_Partygirlassassin_SingKaraoke_fc);
        return SC_CONTINUE;
    case 16:
        ((M11_M11_Partygirlassassin_PrayState_F187_Frame *)pFrame->m_pNextVariables)->targetTime = -1.0f;
        __ob_rt_call(pSS, pFrame, 17, &M11_M11_Partygirlassassin_PrayState_F187_fc);
        return SC_CONTINUE;
    case 17: {
        volatile struct PlayAnimArgs *args;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 18:
        __ob_rt_call(pSS, pFrame, 19, &M11_M11_Partygirlassassin_StartAudienceClapping_fc);
        return SC_CONTINUE;
    case 19:
        pFrame->m_lFunctionIndex = 20;
        return 6.0f;
    case 20:
        onNowMsg.enabled = 0;
        SF.SendScriptCommand(vars->karaokeSpeakerA, MSG_evm11_karaokeonnow, &onNowMsg, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 21)) {
            return 0.0f;
        }
    case 21:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_PutDownMicState;
        __ob_rt_call_state(pSS, pFrame, 22, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 22:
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_SingKaraoke_Children;

f32 M11_M11_Partygirlassassin_SingKaraoke(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef318)];
        REF micItem;
        u8 pad_31C[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, clip2) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, phone)];
        anim singAnim;
    };
    struct KaraokeStateVars {
        s16 swapFrame1;
        s16 swapFrame2;
        f32 deadline;
    };
    struct SingLoopFrame {
        LocalVarEntry header;
        volatile u8 repeatCount;
        volatile FlagBits8 flags;
        volatile u8 loopIndex;
        u8 pad_17;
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
    typedef char check_pga_f5c8_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x36C && sizeof(struct KaraokeStateVars) == 8 && sizeof(struct SingLoopFrame) == 0x18 && sizeof(struct PlayRangeAnimArgs) == 0x28 && sizeof(struct EquipItemArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PartyGirlVars *vars = (const struct PartyGirlVars *)pSS->m_pScriptVariables;
    const struct KaraokeStateVars *stateVars = (const struct KaraokeStateVars *)pSS->m_pStateVariables;
    struct SingLoopFrame *frame = (struct SingLoopFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partygirlassassin_SingKaraoke_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_SingKaraoke_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->loopIndex = 0;
    case 2:
    case 12:
sing_loop:
        if ((s8)frame->loopIndex >= (s8)frame->repeatCount) {
            break;
        }
        if (stateVars->deadline < ScriptImports.Engine__Gettime()) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_PutDownMicState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3: {
        volatile struct PlayRangeAnimArgs *args = (volatile struct PlayRangeAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->singAnim;
        args->mode = ANIMCON_StopMatching;
        args->startFrame = 0.0f;
        args->endFrame = stateVars->swapFrame1;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct EquipItemArgs *args = (volatile struct EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->micItem;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile struct EquipItemArgs *args;
        frame->flags.b0 = ((const struct EquipItemArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Item__Setowner(pSS->m_rThis, vars->micItem);
        args = (volatile struct EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->micItem;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile struct PlayRangeAnimArgs *args;
        frame->flags.b1 = ((const struct EquipItemArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Item__Showitem(vars->micItem);
        args = (volatile struct PlayRangeAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->singAnim;
        args->mode = ANIMCON_StopMatching;
        args->startFrame = stateVars->swapFrame1;
        args->endFrame = stateVars->swapFrame2;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct EquipItemArgs *args = (volatile struct EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->micItem;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct EquipItemArgs *args;
        frame->flags.b2 = ((const struct EquipItemArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Item__Setowner(pSS->m_rThis, vars->micItem);
        args = (volatile struct EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->micItem;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile struct PlayRangeAnimArgs *args;
        frame->flags.b3 = ((const struct EquipItemArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Item__Showitem(vars->micItem);
        args = (volatile struct PlayRangeAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->singAnim;
        args->mode = ANIMCON_StopMatching;
        args->startFrame = stateVars->swapFrame2;
        args->endFrame = -1.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
    case 11:
        frame->loopIndex = frame->loopIndex + 1;
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
        goto sing_loop;
    case 13:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Partygirlassassin_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->checkArea) {
        pScriptVariables->insideCheckArea = 1;
        pScriptVariables->checkAreaOccupied = 1;
    }
}

void M11_M11_Partygirlassassin_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->checkArea) {
        pScriptVariables->checkAreaOccupied = 0;
        pScriptVariables->insideCheckArea = 0;
    }
}

void M11_M11_Partygirlassassin_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    v3 position;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideRoom = 1;
    ScriptImports.Zgeom__Getposition(&position, Alllevels_Perceptionconverter_savedHitman);
    if (ScriptImports.Scene__Isposinsidebox(pScriptVariables->checkArea, &position)) {
        pScriptVariables->insideCheckArea = 1;
    }
}

void M11_M11_Partygirlassassin_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideRoom = 0;
}

void M11_M11_Partygirlassassin_on_evm11_forcekaraokenow(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        pScriptVariables->flag2A0_6 = 1;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partygirlassassin_PickUpMicrophoneState;
        __ob_rt_call_state(pSS, stateFrame, 0x18, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Partygirlassassin_on_msg_soundnotifystarted(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_msg_soundnotifystarted_Payload *payload = pData;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->musicSound = payload->musicSound;
    pScriptVariables->soundNotifyStarted = 1;
}

void M11_M11_Partygirlassassin_on_pausescript(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M11_M11_Partygirlassassin_on_unpausescript(ScriptState *pSS, ZMSG msg, void *pData) {
}

f32 M11_M11_Partygirlassassin_AreHandsEmpty(ScriptState *pSS) {
    struct HandsFreeFrame {
        LocalVarEntry header;
        s8 handsFree;
    };
    typedef char check_pga_f184_layout[(sizeof(void *) != 4 || (sizeof(struct HandsFreeFrame) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partygirlassassin_AreHandsEmpty_Frame *frame = (M11_M11_Partygirlassassin_AreHandsEmpty_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->handsFree = (s8)(ScriptImports.Item__Getlhanditem(pSS->m_rThis) == 0 &&
            ScriptImports.Item__Getrhanditem(pSS->m_rThis) == 0);
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_PhoneCallState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        M11_M11_Partygirlassassin_Variables *variables = pScriptVariables;
        variables->idleState = pSS->m_pStateController;
        variables->checkAreaFlags |= 4;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_PhoneCallState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2A0_8 = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_PutDownPhoneState_destroy(ScriptState *pSS) {
    Alllevels_Human_DetachItemFromRightHand_Frame *next;
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_PutDownPhoneState_destroy_Frame *frame;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_PutDownPhoneState_destroy_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_DetachItemFromRightHand_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_DetachItemFromRightHand_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) == pScriptVariables->phone) {
            next = (Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables;
            next->actor = pSS->m_rThis;
            next->item = pScriptVariables->phone;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DetachItemFromRightHand_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        frame->callResult = (frame->callResult & 0xFE) | (((Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Item__Setowner(pSS->m_rThis, pScriptVariables->phone);
        ScriptImports.Item__Hideitem(pScriptVariables->phone);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_PutDownPhoneState_run_Children;

f32 M11_M11_Partygirlassassin_PutDownPhoneState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        struct { u8 itemDetached : 1; } status;
        s16 releaseKeyframe;
    } PutDownFrame;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        REF actor;
        REF item;
    } DetachArguments;
    enum { SegmentPlaybackMode = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Partygirlassassin_Variables *variables = pSS->m_pScriptVariables;
    PutDownFrame *putDown = (PutDownFrame *)pFrame;
    volatile PutDownFrame *livePutDown = (volatile PutDownFrame *)pFrame;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Partygirlassassin_PutDownPhoneState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_PutDownPhoneState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        putDown->releaseKeyframe = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->putDownClip, eMeta_END);
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            playback->clip = variables->putDownClip;
            playback->mode = SegmentPlaybackMode;
            playback->from = 0.0f;
            playback->to = livePutDown->releaseKeyframe;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2: {
        volatile DetachArguments *args = (volatile DetachArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->phone;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    case 3:
        livePutDown->status.itemDetached = ((const DetachArguments *)pFrame->m_pNextVariables)->result;
        ScriptImports.Item__Setowner(pSS->m_rThis, variables->phone);
        ScriptImports.Item__Hideitem(variables->phone);
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            playback->clip = variables->putDownClip;
            playback->mode = SegmentPlaybackMode;
            playback->from = livePutDown->releaseKeyframe;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_WalkBackToPostState;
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

void M11_M11_Partygirlassassin_PutDownPhoneState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        volatile u32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, deathDeactivateObject) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2A4)];
        REF allureTriggerRef;
    };
    struct SenderMessage {
        REF sender;
    };
    struct HandsFreeFrame {
        LocalVarEntry header;
        u8 handsFree;
        u8 pad_15[3];
    };
    typedef char check_pga_0ba94c_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x344 && sizeof(struct SenderMessage) == 4 && sizeof(struct HandsFreeFrame) == 0x18)) ? 1 : -1];

    volatile u8 handsFree;
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    LocalVarEntry *callFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (((const struct SenderMessage *)pData)->sender == vars->allureTriggerRef) {
        vars->flags |= 0x40U;
        __ob_rt_call(pSS, callFrame, 5, &M11_M11_Partygirlassassin_AreHandsEmpty_fc);
        handsFree = ((M11_M11_Partygirlassassin_AreHandsEmpty_Frame *)callFrame)->handsFree;
        if ((vars->flags & 0x484U) == 4U && handsFree != 0) {
            ((ScriptStateTransitionFrame *)callFrame)->target = &M11_M11_Partygirlassassin_ApproachHitmanForAllureState;
            __ob_rt_call_state(pSS, callFrame, 6, &__ob_rt_change_state);
        }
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

void M11_M11_Partygirlassassin_PutDownPhoneState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        u32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, lockedDoor) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2A4)];
        REF chapelDoorRef;
    };
    struct SenderMessage {
        REF sender;
    };
    typedef char check_pga_0baa90_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x32C && sizeof(struct SenderMessage) == 4)) ? 1 : -1];

    volatile s32 closeParam;
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    LocalVarEntry *callFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((vars->flags & 0x480U) == 0x480U &&
        ((const struct SenderMessage *)pData)->sender == Alllevels_Perceptionconverter_savedHitman) {
        REF selfRef;
        closeParam = 0;
        selfRef = ((const volatile ScriptState *)pSS)->m_rThis;
        SF.SendCommand(((volatile struct PartyGirlVars *)vars)->chapelDoorRef, MSG_doorclose, (void *)&closeParam, selfRef);
        SF.SendCommand(vars->chapelDoorRef, MSG_msg_lockdoor, NULL, pSS->m_rThis);
        ((ScriptStateTransitionFrame *)callFrame)->target = &M11_M11_Partygirlassassin_DrawKnifeState;
        __ob_rt_call_state(pSS, callFrame, 4, &__ob_rt_change_state);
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

void M11_M11_Partygirlassassin_PutDownPhoneState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M11_M11_Partygirlassassin_PutDownPhoneState_on_objectvisible(pSS, MSG_objectvisible, pData);
        return;
    case MSG_checkinsideenter:
        M11_M11_Partygirlassassin_PutDownPhoneState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_PhoneCallState_run_Children;

f32 M11_M11_Partygirlassassin_PhoneCallState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Partygirlassassin_PhoneCallState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Partygirlassassin_PhoneCallState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_PhoneCallState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_PhoneCallState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->checkAreaFlags & 0x1000) {
            {
                volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = (uptr)pScriptVariables->phoneCallNextState;
                args->followUp = NULL;
                args->runFollowUp = 0;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        } else {
change_state:
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_WalkToPhoneState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        }
        return SC_CONTINUE;
    case 2:
        vframe->callResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        goto change_state;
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

f32 M11_M11_Partygirlassassin_TalkOnPhoneState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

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

f32 M11_M11_Partygirlassassin_TalkOnPhoneState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeNextState[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, idleState)];
        const STATECONTROLLER *nextState;
        u8 beforePhone[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, phone) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, approachSource)];
        REF phone;
        u8 beforeWaypoint[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, waypoint) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef320)];
        REF waypoint;
        u8 beforePhoneClip[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, phoneClip) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, prayWaypoint)];
        anim phoneClip;
    } PhoneVariables;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 attempts;
        volatile u16 pickupFrame;
        s32 moveResult;
    } PhoneRunFrame;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        REF actor;
        REF item;
    } ItemArguments;
    typedef struct {
        LocalVarEntry header;
        sptr seconds;
    } WaitArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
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
    typedef char check_phone_layout[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(PhoneVariables, phone) == 0x31C &&
                                            SC_MEMBER_OFFSET(PhoneVariables, waypoint) == 0x330 &&
                                            SC_MEMBER_OFFSET(PhoneVariables, phoneClip) == 0x368 &&
                                            SC_MEMBER_OFFSET(PhoneRunFrame, moveResult) == 0x18 &&
                                            SC_MEMBER_OFFSET(ItemArguments, item) == 0x1C))
            ? 1
            : -1];
    enum { ItemAttached = 1,
        PlayOnce = 1,
        MaximumAttempts = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PhoneVariables *variables = pSS->m_pScriptVariables;
    PhoneRunFrame *frame = (PhoneRunFrame *)pFrame;
    volatile PhoneRunFrame *vframe = (volatile PhoneRunFrame *)pFrame;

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
        volatile WaypointArguments *move = (volatile WaypointArguments *)pFrame->m_pNextVariables;
        move->waypoint = variables->waypoint;
        move->followUp = NULL;
        move->faceWaypoint = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        s32 movement = ((const volatile WaypointArguments *)pFrame->m_pNextVariables)->result;
        REF phone = ((const volatile PhoneVariables *)variables)->phone;
        frame->moveResult = movement;
        __typeof__(ScriptImports.Item__Getowner) getOwner = ScriptImports.Item__Getowner;
        REF owner = getOwner(phone);
        if (owner == pSS->m_rThis) {
            frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(owner, variables->phoneClip, eMeta_PICKUP);
            volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->phoneClip;
            segment->mode = PlayOnce;
            segment->from = 0.0f;
            f32 pickupFrame = (s16)frame->pickupFrame;
            {
                volatile ScriptAnimationSegmentFrame *args = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
                args->to = pickupFrame;
                args->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        frame->attempts = 0;
    }
    case 7:
    case 10:
waitForPhone:
        if ((s8)frame->attempts >= MaximumAttempts) {
            ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_WalkBackToPostState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        ((volatile WaitArguments *)pFrame->m_pNextVariables)->seconds = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3: {
        ItemArguments *attachment = (ItemArguments *)pFrame->m_pNextVariables;
        u16 flags = pSS->m_Flags;
        REF owner = pSS->m_rThis;
        attachment->actor = owner;
        pSS->m_Flags = flags | SC_KEEP_RUNNING;
        attachment->item = variables->phone;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 4: {
        vframe->result = (frame->result & ~ItemAttached) |
            (((const volatile ItemArguments *)pFrame->m_pNextVariables)->result & ItemAttached);
        ScriptImports.Item__Showitem(variables->phone);
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        variables->nextState = &M11_M11_Partygirlassassin_PutDownPhoneState;
        segment->clip = variables->phoneClip;
        segment->mode = PlayOnce;
        segment->from = (f32)(s16)frame->pickupFrame;
        {
            volatile ScriptAnimationSegmentFrame *args = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            args->to = -1.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_SpeakRadioLineState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
    case 12:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 8:
    case 9:
        frame->attempts = frame->attempts + 1;
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
        goto waitForPhone;
    case 11:
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_WalkBackToPostState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_SpeakRadioLineState_run_Children;

f32 M11_M11_Partygirlassassin_SpeakRadioLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_SpeakRadioLineState_run_Frame *frame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_SpeakRadioLineState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_SpeakRadioLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_SpeakRadioLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = pScriptVariables->radioLineClip;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M11/Oneliners/PartyGirlAssassinRadio/M11_PGAR_01PGAss";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        next2 = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next2)->target = &M11_M11_Partygirlassassin_PutDownPhoneState;
        frame->callResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next2)->result;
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

f32 M11_M11_Partygirlassassin_WalkBackToPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_WalkBackToPostState_run_Children;

f32 M11_M11_Partygirlassassin_WalkBackToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_WalkBackToPostState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_WalkBackToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_WalkBackToPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_WalkBackToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->phoneCallNextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M11_M11_Partygirlassassin_WatchForHitmanState;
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

f32 M11_M11_Partygirlassassin_WalkToPhoneState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        M11_M11_Partygirlassassin_Variables *variables = pScriptVariables;
        variables->idleState = pSS->m_pStateController;
        variables->checkAreaFlags &= ~0x100;
    }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_WalkToPhoneState_run_Children;

f32 M11_M11_Partygirlassassin_WalkToPhoneState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Partygirlassassin_WalkToPhoneState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Partygirlassassin_WalkToPhoneState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_WalkToPhoneState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_WalkToPhoneState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->phoneWalkNextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_TalkOnPhoneState;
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

void M11_M11_Partygirlassassin_DrawKnifeState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M11_M11_Partygirlassassin_DrawKnifeState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M11_M11_Partygirlassassin_DrawKnifeState_on_perception(pSS, msg, pData);
        return;
    }
    M11_M11_Partygirlassassin_state26_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    M11_M11_Partygirlassassin_DrawKnife_Frame M11_M11_Partygirlassassin_DrawKnife;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_DrawKnifeState_run_Children;

f32 M11_M11_Partygirlassassin_DrawKnifeState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_DrawKnifeState_run_Frame *frame;
    const volatile M11_M11_Partygirlassassin_DrawKnifeState_run_Frame *vframe;
    M11_M11_Partygirlassassin_DrawKnife_Frame *next;
    M11_M11_Partygirlassassin_DrawKnife_Frame *next2;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_DrawKnifeState_run_Frame *)pFrame;
    vframe = (const volatile M11_M11_Partygirlassassin_DrawKnifeState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_DrawKnifeState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_DrawKnifeState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (M11_M11_Partygirlassassin_DrawKnife_Frame *)pFrame->m_pNextVariables;
        next2->waitAfterDrawingByte &= 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partygirlassassin_DrawKnife_fc);
        return SC_CONTINUE;
    case 2:
        next = (M11_M11_Partygirlassassin_DrawKnife_Frame *)pFrame->m_pNextVariables;
        frame->callResult = (vframe->callResult & 0xFE) | (next->frameFlags & 1);
        ((ScriptStateChangeArguments *)next)->target = &M11_M11_Partygirlassassin_KnifeFightState;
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
    Alllevels_Perceptionconverter_SetScriptPriority_Frame Alllevels_Perceptionconverter_SetScriptPriority;
    M11_M11_Partygirlassassin_RevealAsTarget_Frame M11_M11_Partygirlassassin_RevealAsTarget;
} M11_M11_Partygirlassassin_RevealAsAssassinState_enter_Children;

f32 M11_M11_Partygirlassassin_RevealAsAssassinState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_RevealAsAssassinState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_RevealAsAssassinState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_SetScriptPriority_Frame *)pFrame->m_pNextVariables)->priority = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetScriptPriority_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Sethitpoints(pSS->m_rThis, pScriptVariables->hitpoints * 3.0f);
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_RevealAsTarget_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->moveSet = 0xE;
        pScriptVariables->isRevealing = 1;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm11_femaleassassinattacking, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 4)) {
            break;
        }
        return 0.0f;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_RevealAsAssassinState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = eMoveSet_NORMAL;
        pScriptVariables->isRevealing = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_FleeFromHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = 0xE;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partygirlassassin_ChooseFleeSpot_Frame M11_M11_Partygirlassassin_ChooseFleeSpot;
    M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_Frame M11_M11_Partygirlassassin_ComputeSideRelativeToHitman;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_FleeFromHitmanState_run_Children;

f32 M11_M11_Partygirlassassin_FleeFromHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    M11_M11_Partygirlassassin_FleeFromHitmanState_run_Frame *frameView = (M11_M11_Partygirlassassin_FleeFromHitmanState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partygirlassassin_ChooseFleeSpot_fc);
        return SC_CONTINUE;
    case 2: {
        volatile M11_M11_Partygirlassassin_FleeFromHitmanState_run_Frame *frame = (volatile M11_M11_Partygirlassassin_FleeFromHitmanState_run_Frame *)pFrame;
        const M11_M11_Partygirlassassin_ChooseFleeSpot_Frame *result = (const M11_M11_Partygirlassassin_ChooseFleeSpot_Frame *)pFrame->m_pNextVariables;
        frame->placement = result->placement;
    }
        *(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)volatile *)&frameView->targetX = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)volatile *)&frameView->placement.x;
        *(volatile s32 *)&frameView->targetY = *(volatile s32 *)&frameView->placement.y;
        *(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)volatile *)&frameView->targetZ = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)volatile *)&frameView->placement.z;
        ((volatile M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_Frame *)pFrame->m_pNextVariables)->posX = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)volatile *)&frameView->targetX;
        ((volatile M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_Frame *)pFrame->m_pNextVariables)->posY = *(volatile s32 *)&frameView->targetY;
        ((volatile M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_Frame *)pFrame->m_pNextVariables)->posZ = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)volatile *)&frameView->targetZ;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_ComputeSideRelativeToHitman_fc);
        return SC_CONTINUE;
    case 3:
        *(volatile s32 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination.x = *(volatile s32 *)&frameView->targetX;
        *(volatile s32 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination.y = *(volatile s32 *)&frameView->targetY;
        *(volatile s32 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination.z = *(volatile s32 *)&frameView->targetZ;
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 4:
        *(const STATECONTROLLER *volatile *)&frameView->moveResult = (const STATECONTROLLER *)((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        *(volatile u8 *)&frameView->turnResult = (*(volatile u8 *)&frameView->turnResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_ThrowKnifeState;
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

typedef union {
    M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame M11_M11_Partygirlassassin_FleeFromHitmanState_F190;
    M11_M11_Partygirlassassin_FleeFromHitmanState_F191_Frame M11_M11_Partygirlassassin_FleeFromHitmanState_F191;
    M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame M11_M11_Partygirlassassin_MoveMarkerToSelf;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_FleeReactionClip3State_run_Children;

f32 M11_M11_Partygirlassassin_FleeReactionClip3State_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_FleeReactionClip3State_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_FleeReactionClip3State_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partygirlassassin_FleeFromHitmanState_F191_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->clip3;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_MoveMarkerToSelf_fc);
        return SC_CONTINUE;
    case 3: {
        volatile M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame *args = (volatile M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->clip3;
        args->followUpState = NULL;
        args->startFrame = -1;
        args->blendInFrames = (s32)pScriptVariables->blendInFrames;
        args->maxAnchorDistance = 100.0f;
    }
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partygirlassassin_FleeFromHitmanState_F190_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_FleeFromHitmanState;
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
    M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame M11_M11_Partygirlassassin_FleeFromHitmanState_F190;
    M11_M11_Partygirlassassin_FleeFromHitmanState_F191_Frame M11_M11_Partygirlassassin_FleeFromHitmanState_F191;
    M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame M11_M11_Partygirlassassin_MoveMarkerToSelf;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_FleeReactionClip4State_run_Children;

f32 M11_M11_Partygirlassassin_FleeReactionClip4State_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_FleeReactionClip4State_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_FleeReactionClip4State_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partygirlassassin_FleeFromHitmanState_F191_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->clip4;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_MoveMarkerToSelf_fc);
        return SC_CONTINUE;
    case 3: {
        volatile M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame *args = (volatile M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->clip4;
        args->followUpState = NULL;
        args->startFrame = -1;
        args->blendInFrames = (s32)pScriptVariables->blendInFrames;
        args->maxAnchorDistance = 100.0f;
    }
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partygirlassassin_FleeFromHitmanState_F190_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_FleeFromHitmanState;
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
    M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame M11_M11_Partygirlassassin_FleeFromHitmanState_F190;
    M11_M11_Partygirlassassin_FleeFromHitmanState_F191_Frame M11_M11_Partygirlassassin_FleeFromHitmanState_F191;
    M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame M11_M11_Partygirlassassin_MoveMarkerToSelf;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_FleeReactionClip5State_run_Children;

f32 M11_M11_Partygirlassassin_FleeReactionClip5State_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_FleeReactionClip5State_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_FleeReactionClip5State_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partygirlassassin_FleeFromHitmanState_F191_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile M11_M11_Partygirlassassin_MoveMarkerToSelf_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->clip5;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_MoveMarkerToSelf_fc);
        return SC_CONTINUE;
    case 3: {
        volatile M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame *args = (volatile M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->clip5;
        args->followUpState = NULL;
        args->startFrame = -1;
        args->blendInFrames = (s32)pScriptVariables->blendInFrames;
        args->maxAnchorDistance = 150.0f;
    }
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Partygirlassassin_FleeFromHitmanState_F190_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_FleeFromHitmanState;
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

f32 M11_M11_Partygirlassassin_TurnToFaceHitmanState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_TurnToFaceHitmanState_run_Frame *frame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_TurnToFaceHitmanState_run_Frame *)pFrame;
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

f32 M11_M11_Partygirlassassin_ComputeSideRelativeToHitman(ScriptState *pSS) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, moveSet)];
        s32 sideMode;
    };
    struct SideCheckFrame {
        LocalVarEntry header;
        v3 targetPos;
        volatile REF hitmanRef;
        v3 toTargetDir;
        v3 toHitmanDir;
        v3 hitmanPos;
        v3 actorPos;
        v3 perpDir;
    };
    typedef char check_pga_fba8_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x44 && sizeof(struct SideCheckFrame) == 0x60)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct SideCheckFrame *frame = (struct SideCheckFrame *)pFrame;
    volatile struct SideCheckFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->hitmanRef = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposition(&frame->actorPos, pSS->m_rThis);
        ScriptImports.Zgeom__Getposition(&frame->hitmanPos, frame->hitmanRef);
        ScriptImports.Math__Vsub(&frame->toTargetDir, &frame->targetPos, &frame->actorPos);
        ScriptImports.Math__Vnorm(&frame->toTargetDir);
        vframe->perpDir.z = vframe->toTargetDir.x;
        vframe->perpDir.x = vframe->toTargetDir.z;
        vframe->perpDir.y = vframe->toTargetDir.y;
        vframe->perpDir.z = -vframe->perpDir.z;
        ScriptImports.Math__Vsub(&frame->toHitmanDir, &frame->hitmanPos, &frame->actorPos);
        ScriptImports.Math__Vnorm(&frame->toHitmanDir);
        vars->sideMode = (ScriptImports.Math__Vdot(&frame->toHitmanDir, &frame->toTargetDir) > 0.0f) ? 0xD : 0xC;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_KnifeFightState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_KnifeFightState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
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
        pStateVariables->unknown1 = -1;
        ScriptImports.M11Levelcontrol__Activatecoliforactor(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partygirlassassin_InitializeFleeSettings_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_KnifeFightState_destroy(ScriptState *pSS) {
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

f32 M11_M11_Partygirlassassin_FleeFromHitmanState_F192(ScriptState *pSS) {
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
    M11_M11_Partygirlassassin_DrawKnife_Frame M11_M11_Partygirlassassin_DrawKnife;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_Children;

f32 M11_M11_Partygirlassassin_ApproachTargetForAttackState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2A4) + 4];
        s32 validAttackIndices[3];
        u8 pad_2B4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2B8) + 8 - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, damageCount)];
        s32 chosenAttackIndex;
        u8 pad_2C4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, attackMaxDist0) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, musicSound)];
        f32 maxAttackDist[3];
        f32 minAttackDist[3];
        u8 pad_2E4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, triggerDistance) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2E4)];
        f32 plannedMoveDist;
        u8 pad_2EC[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2F8) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, hitpoints)];
        REF activeKnife;
        u8 pad_2FC[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, fleeReactionClip3State) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, karaokeDeactivateTarget)];
        const STATECONTROLLER *attackStates[3];
        u8 pad_354[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, marker) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, clip3)];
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
    struct DrawKnifeArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
    };
    struct ObstacleTurnArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF target;
    };
    typedef char check_pga_s24_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x390 && sizeof(struct CombatSelectFrame) == 0x28 && sizeof(struct ObstacleTurnArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(M11_M11_Partygirlassassin_ApproachTargetForAttackState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct CombatSelectFrame *frame = (struct CombatSelectFrame *)pFrame;

resume:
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
        if (vars->activeKnife == 0) {
            ((volatile struct DrawKnifeArgs *)pFrame->m_pNextVariables)->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partygirlassassin_DrawKnife_fc);
            return SC_CONTINUE;
        }
    case 3:
check_dist:
        frame->distToHitman = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        frame->validCount = 0;
    case 4:
    case 5:
    case 8:
        if (ScriptImports.Zhm3Actor__Calculatestopdistancetoavoidobstacle(pSS->m_rThis) != 0.0f) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            ((struct ObstacleTurnArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation));
            return SC_CONTINUE;
        }
    case 9:
        frame->distToHitman = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        if (100.0f < frame->distToHitman) {
        case 10:
        case 11:
        case 14:
            if (ScriptImports.Zhm3Actor__Calculatestopdistancetoavoidobstacle(pSS->m_rThis) != 0.0f) {
                if (__ob_rt_check_timeout(pSS, 12)) {
                    return 0.0f;
                }
            case 12:
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
                ((struct ObstacleTurnArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
                __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation));
                return SC_CONTINUE;
            }
        }
    case 15:
        frame->scanIndex = 0;
        for (;;) {
        case 16:
        case 18:
            if ((s8)frame->scanIndex >= 3) {
                break;
            }
            if (vars->attackStates[(s8)frame->scanIndex] != NULL &&
                vars->minAttackDist[(s8)frame->scanIndex] <= frame->distToHitman &&
                frame->distToHitman <= vars->maxAttackDist[(s8)frame->scanIndex] &&
                vars->attackStates[(s8)frame->scanIndex] != NULL) {
                vars->validAttackIndices[(s8)frame->validCount] = (s8)frame->scanIndex;
                frame->validCount = frame->validCount + 1;
            }
        case 17:
            frame->scanIndex = frame->scanIndex + 1;
            if (__ob_rt_check_timeout(pSS, 18)) {
                return 0.0f;
            }
        }
    case 19:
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
                __ob_rt_call_state(pSS, pFrame, 20, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 20:
        frame->retryCount = 0;
    case 21:
    case 22:
retry_pick_loop:
        if (__ob_rt_check_timeout(pSS, 23)) {
            return 0.0f;
        }
    case 23: {
        s32 pick;
        frame->randomPick = (f32)ScriptImports.Engine__Randomrange(0, 3);
        pick = (s32)frame->randomPick;
        vars->chosenAttackIndex = pick;
        if (vars->attackStates[pick] == NULL && (s8)frame->retryCount < 11) {
            frame->retryCount = frame->retryCount + 1;
            goto retry_pick_loop;
        }
    }
    case 24: {
        s32 idx = vars->chosenAttackIndex;
        frame->randomDist = ScriptImports.Engine__Randomrange((s32)vars->minAttackDist[idx], (s32)vars->maxAttackDist[idx]);
        vars->plannedMoveDist = (f32)frame->randomDist;
        frame->chosenState = vars->attackStates[vars->chosenAttackIndex];
        if (frame->chosenState != NULL) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = frame->chosenState;
            __ob_rt_call_state(pSS, pFrame, 25, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 25:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 2:
        frame->flags.b1 = ((const struct DrawKnifeArgs *)pFrame->m_pNextVariables)->result.b0;
        frame->flags.b3 = frame->flags.b1;
        if (!frame->flags.b3) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_state26;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto check_dist;
    case 7:
        frame->flags.b2 = ((const struct ObstacleTurnArgs *)pFrame->m_pNextVariables)->result.b0;
        pFrame->m_lFunctionIndex = 8;
        return 0.2f;
    case 13:
        frame->flags.b0 = ((const struct ObstacleTurnArgs *)pFrame->m_pNextVariables)->result.b0;
        pFrame->m_lFunctionIndex = 14;
        return 0.1f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Partygirlassassin_ChooseFleeSpot(ScriptState *pSS) {
    typedef struct {
        u8 stateFlags;
        s8 lastSpot;
    } SpotSearchState;
    typedef struct {
        LocalVarEntry header;
        v3 result;
        volatile s8 spot;
        volatile s8 spotCount;
        volatile s8 bestSpot;
        volatile f32 distanceToSelf;
        volatile f32 sideDistance;
        volatile f32 alignment;
        volatile f32 score;
        volatile f32 bestDistance;
        volatile f32 distanceToHitman;
        volatile f32 bestScore;
        volatile REF candidate;
        volatile REF hitman;
        v3 bestDirection;
        volatile v3 destination;
        volatile v3 lineEnd;
        v3 candidateDirection;
        v3 awayFromHitman;
        v3 hitmanPosition;
    } SpotSearchFrame;
    typedef char check_spot_search_frame[(sizeof(void *) != 4 || sizeof(SpotSearchFrame) == 0x90) ? 1 : -1];
    LocalVarEntry *pFrame;
    SpotSearchFrame *search;
    const M11_M11_Partygirlassassin_Variables *variables;
    SpotSearchState *state;
    v3 position;

    pFrame = __ob_rt_frame(pSS);
    search = (SpotSearchFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        search->hitman = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposition(&search->hitmanPosition, search->hitman);
        ScriptImports.Zgeom__Getposition(&position, pSS->m_rThis);
        ScriptImports.Math__Vsub(&search->awayFromHitman, &position, &search->hitmanPosition);
        ScriptImports.Math__Vnorm(&search->awayFromHitman);
        search->bestSpot = -1;
        search->bestScore = -1000000.0f;
        search->bestDistance = 0.0f;
        search->spotCount = ScriptImports.Zlist__Getcount(variables->fleeSpots);
        search->spot = 0;
        for (;;) {
        case 2:
        case 4:
            if (search->spot >= search->spotCount) {
                break;
            }
            if (search->spot != state->lastSpot) {
                search->candidate = ScriptImports.Zlist__Getref(variables->fleeSpots, search->spot);
                ScriptImports.Zgeom__Getposition(&position, search->candidate);
                ScriptImports.Math__Vsub(&search->candidateDirection, &position, &search->hitmanPosition);
                ScriptImports.Math__Vnorm(&search->candidateDirection);
                search->distanceToHitman = ScriptImports.Scene__Getdistancebetweenobjects(
                    Alllevels_Perceptionconverter_savedHitman, ScriptImports.Zlist__Getref(variables->fleeSpots, search->spot));
                search->distanceToSelf = ScriptImports.Scene__Getdistancebetweenobjects(
                    pSS->m_rThis, ScriptImports.Zlist__Getref(variables->fleeSpots, search->spot));
                search->alignment = ScriptImports.Math__Vdot(&search->candidateDirection, &search->awayFromHitman);
                search->alignment = search->alignment >= 0.0f ? search->alignment : -search->alignment;
                search->sideDistance = search->distanceToHitman * (1.0f - search->alignment);
                search->score = search->distanceToHitman - search->distanceToSelf + search->sideDistance;
                if (search->score > search->bestScore) {
                    search->bestSpot = search->spot;
                    search->bestScore = search->score;
                    search->bestDistance = search->distanceToHitman;
                    ScriptImports.Math__Vcpy(&search->bestDirection, &search->candidateDirection);
                }
            }
        case 3:
            ++search->spot;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        state->lastSpot = search->bestSpot;
        ScriptImports.Math__Vaddscalar((v3 *)&search->destination, &search->hitmanPosition, &search->bestDirection,
            search->bestDistance);
        search->destination.y -= 40.0f;
        search->lineEnd = search->destination;
        search->lineEnd.y += 150.0f;
        ScriptImports.Debugfunctions__Displaypermanentscriptlinefrompos((v3 *)&search->destination, (v3 *)&search->lineEnd, -1);
        search->result = search->destination;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_FleeFromHitmanState_F191(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child2;
    u16 inputSize;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation)->m_lInputSize;
        if (inputSize != 0) {
            child2 = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child2;
            if (child2 == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 6:
        if (ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) <= pScriptVariables->triggerDistance) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
        ((Alllevels_Basefunc_WalkToLocation_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation));
        return SC_CONTINUE;
    case 5: {
        typedef struct {
            LocalVarEntry header;
            u8 reached : 1;
            u8 : 7;
        } ApproachFrame;
        volatile ApproachFrame *frame = (volatile ApproachFrame *)pFrame;
        const ApproachFrame *child = (const ApproachFrame *)pFrame->m_pNextVariables;
        frame->reached = child->reached;
        pFrame->m_lFunctionIndex = 6;
    }
        return 0.1f;
    case 7:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partygirlassassin_DrawKnife_Frame M11_M11_Partygirlassassin_DrawKnife;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_ThrowKnifeState_run_Children;

f32 M11_M11_Partygirlassassin_ThrowKnifeState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2B8)];
        s32 currentKnifeIndex;
        s32 knifeCount;
        u8 pad_2C0[0x38];
        REF activeKnife;
        u8 pad_2FC[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown35C) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, karaokeDeactivateTarget)];
        anim combatAmbientAnim;
        anim combatJuggleAnim;
        u8 pad_360[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown36C) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, clip)];
        anim throwKnifeAnim;
        u8 pad_36E[0x12];
        REF knifeList;
    };
    struct ThrowKnifeFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15;
        volatile s16 putDownFrame;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlayRangeAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    };
    struct DrawKnifeArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
    };
    typedef char check_pga_s25_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x384 && sizeof(struct ThrowKnifeFrame) == 0x18 && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct PlayRangeAnimArgs) == 0x28)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct ThrowKnifeFrame *frame = (struct ThrowKnifeFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partygirlassassin_ThrowKnifeState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_ThrowKnifeState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct FaceTargetArgs *args = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        args->target = Alllevels_Perceptionconverter_savedHitman;
        args->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlayAnimArgs *args;
        frame->flags.b0 = ((const struct FaceTargetArgs *)pFrame->m_pNextVariables)->result.b0;
        if (vars->activeKnife == ScriptImports.Item__Getrhanditem(pSS->m_rThis) &&
            vars->currentKnifeIndex + 1 < vars->knifeCount) {
            args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = vars->combatJuggleAnim;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 3:
            args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = vars->combatJuggleAnim;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 4:;
        } else {
            args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = vars->combatAmbientAnim;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 5:;
        }
        {
            volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
            faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
            faceArgs->flags.b0 = 1;
            ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    }
    case 6:
        frame->flags.b1 = ((const struct FaceTargetArgs *)pFrame->m_pNextVariables)->result.b0;
        if (vars->activeKnife == ScriptImports.Item__Getrhanditem(pSS->m_rThis) &&
            vars->currentKnifeIndex + 1 < vars->knifeCount &&
            150.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
            volatile struct PlayRangeAnimArgs *args;
            frame->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->throwKnifeAnim, eMeta_PUT_DOWN);
            args = (volatile struct PlayRangeAnimArgs *)pFrame->m_pNextVariables;
            args->clip = vars->throwKnifeAnim;
            args->mode = ANIMCON_StopMatching;
            args->startFrame = 0.0f;
            args->endFrame = frame->putDownFrame;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        case 7:
            ScriptImports.M11Levelcontrol__Throwknife(ScriptImports.Zlist__Getref(vars->knifeList, vars->currentKnifeIndex));
            if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) == 0) {
                ScriptImports.M11Levelcontrol__Removeitemforcolicheck(vars->activeKnife);
                vars->activeKnife = 0;
                ((volatile struct DrawKnifeArgs *)pFrame->m_pNextVariables)->flags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 8, &M11_M11_Partygirlassassin_DrawKnife_fc);
                return SC_CONTINUE;
            case 8:
                frame->flags.b2 = ((const struct DrawKnifeArgs *)pFrame->m_pNextVariables)->result.b0;
            }
            {
                volatile struct PlayRangeAnimArgs *args2 = (volatile struct PlayRangeAnimArgs *)pFrame->m_pNextVariables;
                args2->clip = vars->throwKnifeAnim;
                args2->mode = ANIMCON_StopMatching;
                args2->startFrame = frame->putDownFrame;
                args2->endFrame = -1.0f;
                args2->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                return SC_CONTINUE;
            }
        case 9:;
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_ApproachTargetForAttackState;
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

f32 M11_M11_Partygirlassassin_InitializeFleeSettings(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partygirlassassin_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->attackMinDist0 = 180.0f;
        variables->attackMaxDist0 = 180.0f;
        variables->attackMinDist1 = 180.0f;
        variables->attackMaxDist1 = 180.0f;
        variables->attackMinDist2 = 200.0f;
        variables->attackMaxDist2 = 200.0f;
        variables->fleeReactionClip3State = &M11_M11_Partygirlassassin_FleeReactionClip3State;
        variables->fleeReactionClip4State = &M11_M11_Partygirlassassin_FleeReactionClip4State;
        variables->fleeReactionClip5State = &M11_M11_Partygirlassassin_FleeReactionClip5State;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    ScriptSendPerceptionFrame SendPerception;
} M11_M11_Partygirlassassin_FleeFromHitmanState_on_actordamage_Children;

void M11_M11_Partygirlassassin_FleeFromHitmanState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptSendPerceptionFrame *callFrame;
    s32 damageCount;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_on_actordamage_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    M11_M11_Partygirlassassin_state26_messages(pSS, msg, pData);
    damageCount = pScriptVariables->damageCount + 1;
    *(s32 *)&pScriptVariables->damageCount = damageCount;
    if (damageCount >= 2) {
        pScriptVariables->wasAttacked = 1;
        __ob_rt_call(pSS, &callFrame->header, 6, &M11_M11_Partygirlassassin_FleeFromHitmanState_F192_fc);
        *(s32 *)&pScriptVariables->perception.level = eInterestlevel_Dangerous;
        *(s32 *)&callFrame->type = ePerceptionType_HitmanVisible;
        *(s32 *)&callFrame->level = eInterestlevel_Threatening;
        *(volatile s32 *)&callFrame->obj = *(s32 *)&Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&callFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &callFrame->header, 7, &SendPerception_fc);
    }
    SF.Free(callFrame);
}

typedef union {
    LocalVarEntry header;
    M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame M11_M11_Partygirlassassin_ReportHitmanAsDangerous;
    ScriptSendPerceptionFrame SendPerception;
} M11_M11_Partygirlassassin_FleeFromHitmanState_on_checkinsideleave_Children;

void M11_M11_Partygirlassassin_FleeFromHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    ScriptSendPerceptionFrame *callFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_on_checkinsideleave_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->area == pScriptVariables->checkArea) {
        pScriptVariables->insideCheckArea = 0;
        pScriptVariables->checkAreaOccupied = 0;
        pScriptVariables->wasAttacked = 1;
        __ob_rt_call(pSS, &callFrame->header, 8, &M11_M11_Partygirlassassin_ReportHitmanAsDangerous_fc);
        __ob_rt_call(pSS, &callFrame->header, 9, &M11_M11_Partygirlassassin_FleeFromHitmanState_F192_fc);
        *(s32 *)&pScriptVariables->perception.level = eInterestlevel_Dangerous;
        *(s32 *)&callFrame->type = ePerceptionType_HitmanVisible;
        *(s32 *)&callFrame->level = eInterestlevel_Threatening;
        *(volatile s32 *)&callFrame->obj = *(s32 *)&Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&callFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &callFrame->header, 0xA, &SendPerception_fc);
    }
    SF.Free(callFrame);
}

void M11_M11_Partygirlassassin_FleeFromHitmanState_on_hitmanisdead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Partygirlassassin_TurnToFaceHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Partygirlassassin_FleeFromHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    if (((s32)((M11_M11_Partygirlassassin_Variables *)pSS->m_pScriptVariables)->checkAreaFlags) & 2) {
        M11_M11_Partygirlassassin_state26_messages(pSS, msg, pData);
    }
}

void M11_M11_Partygirlassassin_FleeFromHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hitmanisdead:
        M11_M11_Partygirlassassin_FleeFromHitmanState_on_hitmanisdead(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M11_M11_Partygirlassassin_FleeFromHitmanState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_perception:
        M11_M11_Partygirlassassin_FleeFromHitmanState_on_perception(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M11_M11_Partygirlassassin_FleeFromHitmanState_on_checkinsideleave(pSS, msg, pData);
        return;
    }
    M11_M11_Partygirlassassin_state26_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M11_M11_Partygirlassassin_KnifeFightState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_ApproachTargetForAttackState;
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

f32 M11_M11_Partygirlassassin_MoveMarkerToSelf(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 padding[4];
        v3 lineEnd;
        v3 direction;
        v3 position;
    } MarkerFrame;
    typedef char check_marker_frame[(sizeof(void *) != 4 || sizeof(MarkerFrame) == 0x3C) ? 1 : -1];
    enum { DebugLineForever = -1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile MarkerFrame *frame = (volatile MarkerFrame *)pFrame;
    v3 *position = (v3 *)&frame->position;
    const M11_M11_Partygirlassassin_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposition(position, pSS->m_rThis);
        ScriptImports.Math__Vreset((v3 *)&frame->direction);
        ScriptImports.Zgeom__Setposdir(variables->marker, position, (v3 *)&frame->direction);
        frame->lineEnd = frame->position;
        frame->lineEnd.y += 150.0f;
        ScriptImports.Debugfunctions__Displaypermanentscriptlinefrompos(position, (v3 *)&frame->lineEnd, DebugLineForever);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_FleeFromHitmanState_F189(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF source;
        v3 direction;
        v3 position;
    } CopyTransformFrame;
    CopyTransformFrame *frame = (CopyTransformFrame *)__ob_rt_frame(pSS);
    const M11_M11_Partygirlassassin_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->source = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposdir(frame->source, &frame->position, &frame->direction);
        ScriptImports.Zgeom__Setposdir(variables->marker, &frame->position, &frame->direction);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    M11_M11_Partygirlassassin_ClampApproachToAnchor_Frame M11_M11_Partygirlassassin_ClampApproachToAnchor;
} M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Children;

f32 M11_M11_Partygirlassassin_FleeFromHitmanState_F190(ScriptState *pSS) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        ScriptFlagWord flags;
        s32 animFrameCount;
        u8 pad_2A8[0x3C];
        f32 maxAnchorDistance;
        u8 pad_2E8[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown37A) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, triggerDistance)];
        anim activeAnim;
    };
    struct ApproachAnimFrame {
        LocalVarEntry header;
        volatile s32 startFrame;
        volatile s32 blendInFrames;
        volatile sptr blendOutFrames;
        f32 maxAnchorDistance;
        u16 clip;
        u8 pad_26[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame, unknown28) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Frame, unknown26)];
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
    typedef char check_pga_s19_f190_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x37C && sizeof(struct ApproachAnimFrame) == 0x5C && sizeof(struct PlayMoveAnimArgs) == 0x48)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct ApproachAnimFrame *frame = (struct ApproachAnimFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_FleeFromHitmanState_F190_Children);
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
        ScriptImports.Math__Vaddscalar(&frame->hitmanPos, &frame->hitmanPos, &frame->dirToHitman, -100.0f);
        vars->flags.bits.b3 = 1;
        args = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = vars->activeAnim;
        args->pos = *(const volatile v3 *)&frame->hitmanPos;
        args->dir = *(const volatile v3 *)&frame->dirToHitman;
        args->blendOut = -1.0f;
        args->start = (f32)frame->blendOutFrames;
        args->blendIn = (f32)frame->startFrame;
        args->blendInFrames = (f32)frame->blendInFrames;
        args->flags = 1;
        args->followUp = &M11_M11_Partygirlassassin_ClampApproachToAnchor_fc;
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

f32 M11_M11_Partygirlassassin_ClampApproachToAnchor(ScriptState *pSS) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        ScriptFlagWord flags;
        s32 animFrameCount;
        u8 pad_2A8[0x3C];
        f32 maxAnchorDistance;
        u8 pad_2E8[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, marker) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, triggerDistance)];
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
    typedef char check_pga_fce0_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x390 && sizeof(struct ApproachUpdateFrame) == 0x80)) ? 1 : -1];

    v3 anchorPos;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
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
        if ((vars->flags.signedWord & 8) != 0 && frame->distToAnchor > vars->maxAnchorDistance) {
            ScriptImports.Zgeom__Getposition(&anchorPos, vars->anchorRef);
            ScriptImports.Math__Vsub(&frame->clampedAnchorPos, &anchorPos, &frame->hitmanPos);
            ScriptImports.Math__Vnorm(&frame->clampedAnchorPos);
            if (frame->distToAnchor > vars->maxAnchorDistance) {
                frame->distToAnchor = vars->maxAnchorDistance;
            }
            ScriptImports.Math__Vscalar(&frame->clampedAnchorPos, &frame->clampedAnchorPos, frame->distToAnchor);
            ScriptImports.Math__Vneg(&frame->clampedAnchorPos);
            ScriptImports.Zgeom__Getposition(&anchorPos, vars->anchorRef);
            ScriptImports.Math__Vadd(&frame->clampedAnchorPos, &anchorPos, &frame->clampedAnchorPos);
            ScriptImports.Zgeom__Setposition(vars->anchorRef, vframe->clampedAnchorPos.x, vframe->clampedAnchorPos.y, vframe->clampedAnchorPos.z);
            vars->flags.bits.b3 = 0;
        } else if ((vars->flags.signedWord & 8) == 0) {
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

f32 M11_M11_Partygirlassassin_state26_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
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

f32 M11_M11_Partygirlassassin_DrawKnifeState_F188(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Partygirlassassin_DrawKnifeState_F188_Frame *vframe;
    u16 nextFunctionIndex;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Partygirlassassin_DrawKnifeState_F188_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->firstFriskBox = pScriptVariables->firstFriskBox;
        vframe->secondFriskBox = pScriptVariables->secondFriskBox;
        if (vframe->disableFrisk & 1) {
            SF.SendCommand(pScriptVariables->chapelObject, MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            ScriptImports.Friskbox__Setenabled(vframe->firstFriskBox, 0);
            ScriptImports.Friskbox__Setenabled(vframe->secondFriskBox, 0);
            break;
        } else {
            if (!ScriptImports.Friskbox__Isenabled(vframe->firstFriskBox)) {
                nextFunctionIndex = 3;
                if (!ScriptImports.Friskbox__Isenabled(vframe->secondFriskBox)) {
                    pFrame->m_lFunctionIndex = nextFunctionIndex;
                    return 2.0f;
                }
            }
            vframe->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->firstFriskBox);
            vframe->distancetoobject2 = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->secondFriskBox);
            if (400.0f < vframe->distancetoobject && 400.0f < vframe->distancetoobject2) {
                pFrame->m_lFunctionIndex = 4;
                return 2.0f;
            }
            SF.SendCommand(pScriptVariables->chapelObject, MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ScriptImports.Friskbox__Setenabled(vframe->firstFriskBox, 0);
            ScriptImports.Friskbox__Setenabled(vframe->secondFriskBox, 0);
            pFrame->m_lFunctionIndex = 6;
            return 3.0f;
        }
        return 0.0f;
    case 3:
    case 4:
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_WaitInChapelState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_WaitInChapelState_Variables *pStateVariables;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2A0_2 = 0;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        pStateVariables->stateFlags |= 1;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_WaitInChapelState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_WaitInChapelState_destroy_Frame *frame;
    volatile M11_M11_Partygirlassassin_WaitInChapelState_destroy_Frame *vframe;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;
    M11_M11_Partygirlassassin_WaitInChapelState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_WaitInChapelState_destroy_Frame *)pFrame;
    vframe = (volatile M11_M11_Partygirlassassin_WaitInChapelState_destroy_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 1;
        if (!(pStateVariables->stateFlags & 1)) {
            return __ob_rt_return(pSS);
        }
        vframe->chapelObject = pScriptVariables->chapelObject;
        ScriptImports.Zgeom__Getposition((v3 *)&frame->x, vframe->chapelObject);
        vframe->y = (f32)(vframe->y - 1000.0f);
        ScriptImports.Zgeom__Setposition(vframe->chapelObject, vframe->x, vframe->y, vframe->z);
        SF.SendCommand(pScriptVariables->chapelObject, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        vframe->y = (f32)(vframe->y + 1000.0f);
        ScriptImports.Zgeom__Setposition(vframe->chapelObject, vframe->x, vframe->y, vframe->z);
        vframe->firstFriskBox = pScriptVariables->firstFriskBox;
        vframe->secondFriskBox = pScriptVariables->secondFriskBox;
        ScriptImports.Friskbox__Setenabled(vframe->firstFriskBox, 1);
        ScriptImports.Friskbox__Setenabled(vframe->secondFriskBox, 1);
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Partygirlassassin_KillHitmanCutsceneState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M11_M11_Partygirlassassin_KillHitmanCutsceneState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Partygirlassassin_Variables *variables = pSS->m_pScriptVariables;
    variables->cutsceneEnded = 1;
    ScriptImports.Zgeom__Hide(pSS->m_rThis, 1);
    SF.SendCommand(Alllevels_Perceptionconverter_savedHitman, MSG_forcedie, NULL, pSS->m_rThis);
    ScriptImports.Silevelcontrol__Missionfailed("");
}

void M11_M11_Partygirlassassin_KillHitmanCutsceneState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M11_M11_Partygirlassassin_KillHitmanCutsceneState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_cutend:
        M11_M11_Partygirlassassin_KillHitmanCutsceneState_on_cutend(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M11_M11_Partygirlassassin_KillHitmanCutsceneState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_perception:
        M11_M11_Partygirlassassin_KillHitmanCutsceneState_on_perception(pSS, msg, pData);
        return;
    }
    M11_M11_Partygirlassassin_state26_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    M11_M11_Partygirlassassin_DrawKnife_Frame M11_M11_Partygirlassassin_DrawKnife;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_Children;

f32 M11_M11_Partygirlassassin_KillHitmanCutsceneState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 drawn : 1;
        u8 : 7;
        u8 waitAfterDrawing : 1;
        u8 : 7;
    } DrawWeaponArguments;
    typedef struct {
        LocalVarEntry header;
        u8 weaponDrawn : 1;
        u8 : 7;
    } ConfrontFrame;
    enum { SceneFinished = 1 << 4 };
    const f32 waitForEvent = SC_YIELD;
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_KillHitmanCutsceneState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Zhm3Actor__Objectisinfront(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_DrawKnifeState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (150.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_DrawKnifeState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        ((volatile DrawWeaponArguments *)pFrame->m_pNextVariables)->waitAfterDrawing = 0;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_DrawKnife_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ConfrontFrame *)pFrame)->weaponDrawn = ((const DrawWeaponArguments *)pFrame->m_pNextVariables)->drawn;
        pFrame->m_lFunctionIndex = 4;
        return 0.7f;
    case 4: {
        REF self = pSS->m_rThis;
        REF sceneActor = self;
        SF.SendCommand(variables->cutSequence, MSG_cutsequence_startscene, &sceneActor, self);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    }
    case 5:
    case 6:
        if (!(variables->checkAreaFlags & SceneFinished) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 6;
            return waitForEvent;
        }
        SF.SendCommand(Alllevels_Perceptionconverter_savedHitman, MSG_forcedie, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        variables->cutsceneEnded = 0;
        pFrame->m_lFunctionIndex = 8;
        return SC_SUSPEND;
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
    M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame M11_M11_Partygirlassassin_ReportHitmanAsDangerous;
    M11_M11_Partygirlassassin_RevealAsTarget_Frame M11_M11_Partygirlassassin_RevealAsTarget;
    ScriptSendPerceptionFrame SendPerception;
} M11_M11_Partygirlassassin_LockDoorState_on_checkinsideleave_Children;

void M11_M11_Partygirlassassin_LockDoorState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    ScriptSendPerceptionFrame *callFrame;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Partygirlassassin_LockDoorState_on_checkinsideleave_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->area == pScriptVariables->checkArea) {
        __ob_rt_call(pSS, &callFrame->header, 6, &M11_M11_Partygirlassassin_RevealAsTarget_fc);
        pScriptVariables->insideCheckArea = 0;
        pScriptVariables->checkAreaOccupied = 0;
        __ob_rt_call(pSS, &callFrame->header, 7, &M11_M11_Partygirlassassin_ReportHitmanAsDangerous_fc);
        *(s32 *)&pScriptVariables->perception.level = eInterestlevel_Dangerous;
        *(s32 *)&callFrame->type = ePerceptionType_HitmanVisible;
        *(s32 *)&callFrame->level = eInterestlevel_Threatening;
        *(volatile s32 *)&callFrame->obj = *(s32 *)&Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&callFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &callFrame->header, 8, &SendPerception_fc);
    } else {
        M11_M11_Partygirlassassin_state26_messages(pSS, msg, pData);
    }
    SF.Free(callFrame);
}

void M11_M11_Partygirlassassin_LockDoorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M11_M11_Partygirlassassin_LockDoorState_on_checkinsideleave(pSS, msg, pData);
        return;
    }
    M11_M11_Partygirlassassin_state26_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_LockDoorState_run_Children;

f32 M11_M11_Partygirlassassin_LockDoorState_run(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_LockDoorState_run_Frame *frame;
    LocalVarEntry *child;
    s32 resume2;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_LockDoorState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_LockDoorState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_LockDoorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->phoneWalkNextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        messageData = 0;
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pScriptVariables->lockedDoor, MSG_doorclose, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(pScriptVariables->lockedDoor, MSG_msg_lockdoor, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_SneakBehindHitmanState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
        return 0.0f;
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

void M11_M11_Partygirlassassin_state26_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 deactivateOnExit : 1;
        u8 : 7;
    } CheckAreaState;
    typedef struct { REF area; } CheckAreaMessage;
    enum { InsideCheckArea = 1 << 7,
        CheckAreaOccupied = 1 << 12 };
    CheckAreaMessage *message = pData;
    M11_M11_Partygirlassassin_Variables *variables = pSS->m_pScriptVariables;
    CheckAreaState *state = pSS->m_pStateVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (message->area == variables->checkArea) {
        variables->checkAreaFlags |= InsideCheckArea | CheckAreaOccupied;
        state->deactivateOnExit = 0;
        ((ScriptStateTransitionFrame *)frame)->target = &M11_M11_Partygirlassassin_LockDoorState;
        __ob_rt_call_state(pSS, frame, 13, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*process)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (process != NULL) {
                process(pSS, msg, message);
                break;
            }
        }
    }
    SF.Free(frame);
}

typedef union {
    M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame M11_M11_Partygirlassassin_ReportHitmanAsDangerous;
    M11_M11_Partygirlassassin_RevealAsTarget_Frame M11_M11_Partygirlassassin_RevealAsTarget;
    ScriptSendPerceptionFrame SendPerception;
} M11_M11_Partygirlassassin_state26_on_checkinsideleave_Children;

void M11_M11_Partygirlassassin_state26_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF area;
    } CheckAreaMessage;
    M11_M11_Partygirlassassin_Variables *assassin = pSS->m_pScriptVariables;
    const CheckAreaMessage *message = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(M11_M11_Partygirlassassin_state26_on_checkinsideleave_Children));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (message->area == assassin->checkArea) {
        volatile ScriptPerceptionArguments *perception;
        __ob_rt_call(pSS, frame, 0xE, &M11_M11_Partygirlassassin_RevealAsTarget_fc);
        assassin->checkAreaOccupied = 0;
        assassin->insideCheckArea = 0;
        __ob_rt_call(pSS, frame, 0xF, &M11_M11_Partygirlassassin_ReportHitmanAsDangerous_fc);
        assassin->perception.level = eInterestlevel_Dangerous;
        perception = (volatile ScriptPerceptionArguments *)frame;
        perception->type = ePerceptionType_HitmanVisible;
        perception->level = eInterestlevel_Threatening;
        perception->source = Alllevels_Perceptionconverter_savedHitman;
        perception->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, frame, 0x10, &SendPerception_fc);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*processMessage)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (processMessage != NULL) {
                processMessage(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M11_M11_Partygirlassassin_state26_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M11_M11_Partygirlassassin_state26_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M11_M11_Partygirlassassin_state26_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame M11_M11_Partygirlassassin_ApproachAndFaceTarget;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_WaitInChapelState_run_Children;

f32 M11_M11_Partygirlassassin_WaitInChapelState_run(ScriptState *pSS) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        u32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef320) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2A4)];
        REF returnSpot;
        u8 pad_324[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, lockedDoor) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkArea)];
        REF chapelDoor;
        REF praySpot;
        u8 pad_330[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, prayer) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, waypoint)];
        anim waitPrayAnim;
    };
    struct ChapelStateVars {
        u8 flags;
    };
    struct ChapelWaitFrame {
        LocalVarEntry header;
        volatile f32 waitDeadline;
        SC_POINTER_TYPED_WORD(void *)returnMoveResult;
        SC_POINTER_TYPED_WORD(void *)prayMoveResult;
    };
    struct ApproachSpotArgs {
        LocalVarEntry header;
        REF target;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_pga_s15_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x37C && sizeof(struct ChapelWaitFrame) == 0x20 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PartyGirlVars *vars = (const struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct ChapelStateVars *stateVars = (struct ChapelStateVars *)pSS->m_pStateVariables;
    M11_M11_Partygirlassassin_WaitInChapelState_run_Frame *frame = (M11_M11_Partygirlassassin_WaitInChapelState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Partygirlassassin_WaitInChapelState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_WaitInChapelState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame *)pFrame->m_pNextVariables)->target = vars->praySpot;
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partygirlassassin_ApproachAndFaceTarget_fc);
        return SC_CONTINUE;
    case 2: {
        volatile struct MoveToSpotArgs *args = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = vars->praySpot;
            vargs->followUp = NULL;
        }
        args->flags &= (u8)~1U;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->prayMoveResult = ((SC_POINTER_TYPED_WORD(void *))((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        SF.SendCommand(vars->chapelDoor, MSG_msg_unlockdoor, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        frame->waitDeadline = ScriptImports.Engine__Gettime() + 30.0f;
    case 5:
    case 6:
    case 9:
        if (!(frame->waitDeadline <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            if ((vars->flags & 0x80U) != 0 && ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) {
                stateVars->flags &= (u8)~1U;
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_LockDoorState;
                __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 8: {
            volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
                vargs->clip = vars->waitPrayAnim;
                vargs->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        }
    case 10: {
        volatile struct MoveToSpotArgs *args = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = vars->returnSpot;
            vargs->followUp = NULL;
        }
        args->flags &= (u8)~1U;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 11:
        frame->returnMoveResult = ((SC_POINTER_TYPED_WORD(void *))((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_WatchForHitmanState;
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partygirlassassin_DrawKnifeState_F188_Frame M11_M11_Partygirlassassin_DrawKnifeState_F188;
} M11_M11_Partygirlassassin_ApproachAndFaceTarget_Children;

f32 M11_M11_Partygirlassassin_ApproachAndFaceTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame *frame;
    volatile M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame *)pFrame;
    vframe = (volatile M11_M11_Partygirlassassin_ApproachAndFaceTarget_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_ApproachAndFaceTarget_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_ApproachAndFaceTarget_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 1;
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
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = vframe->target;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = &M11_M11_Partygirlassassin_DrawKnifeState_F188_fc;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (500.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) && ScriptImports.Zhm3Actor__Objectisinfront(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) == 0) {
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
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

f32 M11_M11_Partygirlassassin_SneakBehindHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_SneakBehindHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Partygirlassassin_ReportHitmanAsDangerous_Frame M11_M11_Partygirlassassin_ReportHitmanAsDangerous;
    ScriptSendPerceptionFrame SendPerception;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Partygirlassassin_SneakBehindHitmanState_run_Children;

f32 M11_M11_Partygirlassassin_SneakBehindHitmanState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, perception.level)];
        s32 combatMode;
        u8 pad_06C[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, perception.dress)];
        u32 flags;
    };
    struct SneakBehindFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile f32 deadline;
        volatile s32 moveResult;
        volatile REF hitmanRef;
        v3 hitmanDir;
        v3 behindPos;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct ObstacleTurnArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF target;
    };
    struct MoveToPosArgs {
        LocalVarEntry header;
        s32 result;
        sptr mode;
        v3 pos;
    };
    struct AlertAttackArgs {
        LocalVarEntry header;
        REF target;
        s32 info;
        s32 param1C;
        s32 param20;
    };
    typedef char check_pga_s29_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x2A4 && sizeof(struct SneakBehindFrame) == 0x3C && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct MoveToPosArgs) == 0x28 && sizeof(struct AlertAttackArgs) == 0x24)) ? 1 : -1];

    u16 frameSize = sizeof(M11_M11_Partygirlassassin_SneakBehindHitmanState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct SneakBehindFrame *frame = (struct SneakBehindFrame *)pFrame;
    const volatile struct SneakBehindFrame *vframe = frame;

resume:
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
    case 1: {
        volatile struct FaceTargetArgs *args = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        args->target = Alllevels_Perceptionconverter_savedHitman;
        args->flags.b0 = 0;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->flags.b1 = ((const struct FaceTargetArgs *)pFrame->m_pNextVariables)->result.b0;
        frame->deadline = ScriptImports.Engine__Gettime() + 15.0f;
    case 3:
    case 4:
    case 10:
        if (!(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) <= 140.0f &&
                ScriptImports.Zhm3Actor__Calculatestopdistancetoavoidobstacle(pSS->m_rThis) == 0.0f)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ((struct ObstacleTurnArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation));
            return SC_CONTINUE;
        case 6:
            frame->flags.b2 = ((const struct ObstacleTurnArgs *)pFrame->m_pNextVariables)->result.b0;
            if (frame->deadline < ScriptImports.Engine__Gettime()) {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_DrawKnifeState;
                __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 7:
            if ((vars->flags & 0x80U) == 0) {
                __ob_rt_call(pSS, pFrame, 8, &M11_M11_Partygirlassassin_ReportHitmanAsDangerous_fc);
                return SC_CONTINUE;
            case 8: {
                volatile struct AlertAttackArgs *args = (volatile struct AlertAttackArgs *)pFrame->m_pNextVariables;
                vars->combatMode = 5;
                args->param20 = 2;
                args->param1C = 4;
                args->target = Alllevels_Perceptionconverter_savedHitman;
                args->info = 0;
                __ob_rt_call(pSS, pFrame, 9, &SendPerception_fc);
                return SC_CONTINUE;
            }
            case 9:;
            }
            pFrame->m_lFunctionIndex = 10;
            return 0.1f;
        }
    case 11:
        ScriptImports.Zactor__Stoppath(pSS->m_rThis);
        frame->hitmanRef = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposdir(frame->hitmanRef, &frame->behindPos, &frame->hitmanDir);
        ScriptImports.Math__Vscalar(&frame->hitmanDir, &frame->hitmanDir, -100.0f);
        ScriptImports.Math__Vadd(&frame->behindPos, &frame->behindPos, &frame->hitmanDir);
        if (ScriptImports.Pathfinder__Isposinside(vframe->behindPos.x, vframe->behindPos.y, vframe->behindPos.z)) {
            volatile struct MoveToPosArgs *args = (volatile struct MoveToPosArgs *)pFrame->m_pNextVariables;
            args->pos = *(const volatile v3 *)&frame->behindPos;
            args->mode = 0;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        case 12:
            frame->moveResult = ((const struct MoveToPosArgs *)pFrame->m_pNextVariables)->result;
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_DrawKnifeState;
            __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 13:;
        }
        {
            volatile struct FaceTargetArgs *args = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
            args->target = Alllevels_Perceptionconverter_savedHitman;
            args->flags.b0 = 0;
            ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 14:
        frame->flags.b0 = ((const struct FaceTargetArgs *)pFrame->m_pNextVariables)->result.b0;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_KillHitmanCutsceneState;
        __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
        return SC_CONTINUE;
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
    M11_M11_Partygirlassassin_RevealAsTarget_Frame M11_M11_Partygirlassassin_RevealAsTarget;
} M11_M11_Partygirlassassin_HandleDeath_Children;

f32 M11_M11_Partygirlassassin_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Partygirlassassin_HandleDeath_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Partygirlassassin_HandleDeath_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Partygirlassassin_RevealAsTarget_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendCommand(pScriptVariables->deathDeactivateObject, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    enum { IgnoreQuietFootsteps = 1 << 8 };
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        volatile eInterestlevel level;
        volatile ePerceptionType type;
    } InterestFilterFrame;
    typedef char check_interest_filter_frame[(sizeof(void *) != 4 || sizeof(InterestFilterFrame) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame;
    InterestFilterFrame *filter;
    const M11_M11_Partygirlassassin_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    filter = (InterestFilterFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(variables->checkAreaFlags & IgnoreQuietFootsteps) || filter->level >= eInterestlevel_Strange || filter->type != ePerceptionType_Sound_FootStep) {
            filter->result = filter->level;
        }
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Partygirlassassin_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_pausescript:
        M11_M11_Partygirlassassin_on_pausescript(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M11_M11_Partygirlassassin_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_unpausescript:
        M11_M11_Partygirlassassin_on_unpausescript(pSS, msg, pData);
        return;
    case MSG_checkinsideroomenter:
        M11_M11_Partygirlassassin_on_checkinsideroomenter(pSS, msg, pData);
        return;
    case MSG_evm11_forcekaraokenow:
        M11_M11_Partygirlassassin_on_evm11_forcekaraokenow(pSS, msg, pData);
        return;
    case MSG_msg_soundnotifystarted:
        M11_M11_Partygirlassassin_on_msg_soundnotifystarted(pSS, msg, pData);
        return;
    case MSG_checkinsideroomleave:
        M11_M11_Partygirlassassin_on_checkinsideroomleave(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M11_M11_Partygirlassassin_on_checkinsideleave(pSS, msg, pData);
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

f32 M11_M11_Partygirlassassin_DrawKnife(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef union {
        u8 raw;
        FlagBits8 bits;
    } LocalFlagByte;
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown2B8)];
        s32 currentKnifeIndex;
        s32 knifeCount;
        u8 pad_2C0[0x38];
        REF activeKnife;
        u8 pad_2FC[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, importedRef380) - SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, karaokeDeactivateTarget)];
        REF knifeList;
    };
    struct DrawKnifeFrame {
        LocalVarEntry header;
        s8 drewKnife;
        volatile FlagBits8 inputFlags;
        u8 pad_16[2];
        volatile LocalFlagByte localFlags;
        volatile u8 scanIndex;
        u8 pad_1A[2];
        volatile REF rightHandItem;
    };
    typedef char check_pga_f186_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x384 && sizeof(struct DrawKnifeFrame) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PartyGirlVars *vars = (struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct DrawKnifeFrame *frame = (struct DrawKnifeFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->currentKnifeIndex < vars->knifeCount) {
            frame->rightHandItem = ScriptImports.Item__Getrhanditem(pSS->m_rThis);
            if (frame->rightHandItem != 0) {
                frame->localFlags.raw &= (u8)~2U;
                frame->scanIndex = 0;
                for (;;) {
                case 2:
                case 4:
                    if ((s8)frame->scanIndex >= vars->knifeCount) {
                        break;
                    }
                    if (frame->rightHandItem == ScriptImports.Zlist__Getref(vars->knifeList, (s8)frame->scanIndex)) {
                        frame->localFlags.raw |= 2U;
                    }
                case 3:
                    frame->scanIndex = frame->scanIndex + 1;
                    if (__ob_rt_check_timeout(pSS, 4)) {
                        return 0.0f;
                    }
                }
            case 5:
                if ((frame->localFlags.raw & 2U) == 0) {
                    ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
                }
            }
            if ((frame->localFlags.raw & 2U) == 0) {
                pSS->m_Flags |= SC_KEEP_RUNNING;
                frame->localFlags.bits.b0 = 0;
pull_knife_loop:
                if (vars->currentKnifeIndex < vars->knifeCount && !frame->localFlags.bits.b0) {
                    vars->currentKnifeIndex++;
                    if (ScriptImports.Item__Getowner(ScriptImports.Zlist__Getref(vars->knifeList, vars->currentKnifeIndex)) == pSS->m_rThis) {
                        ScriptImports.M11Levelcontrol__Additemforcolicheck(
                            ScriptImports.Zlist__Getref(vars->knifeList, vars->currentKnifeIndex), pSS->m_rThis, 28.0f);
                        ScriptImports.Zhm3Actor__Pullitemfromrightpocket(
                            pSS->m_rThis, ScriptImports.Zlist__Getref(vars->knifeList, vars->currentKnifeIndex));
                        vars->activeKnife = ScriptImports.Zlist__Getref(vars->knifeList, vars->currentKnifeIndex);
                        frame->localFlags.bits.b0 = 1;
                    }
                    goto pull_knife_loop;
                }
                pSS->m_Flags &= ~SC_KEEP_RUNNING;
            }
            if ((frame->localFlags.raw & 2U) == 0 && frame->inputFlags.b0) {
                pFrame->m_lFunctionIndex = 6;
                return 1.6f;
            }
        case 6:
            frame->drewKnife = 1;
        } else {
            frame->drewKnife = 0;
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M11_M11_Partygirlassassin_root_enter_FrameCover));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Partygirlassassin_root_enter_fc);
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

f32 M11_M11_Partygirlassassin_RevealAsTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Partygirlassassin_RevealAsTarget_Frame *frame;
    const volatile M11_M11_Partygirlassassin_RevealAsTarget_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Partygirlassassin_RevealAsTarget_Frame *)pFrame;
    vframe = (const volatile M11_M11_Partygirlassassin_RevealAsTarget_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Unhideobjective(4);
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zhm3Actor__Changemapiconandcharactertype(vframe->m_rThis, eCharacterType_Target, 0);
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Partygirlassassin_StaticImports(ScriptState *pSS) {
}

void M11_M11_Partygirlassassin_Initialize(void) {
}

f32 M11_M11_Partygirlassassin_StartAudienceClapping(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s8 audienceIndex;
        volatile REF audienceMember;
        volatile REF audience;
    } ClapFrame;
    volatile u16 applauseMessage;
    void (*sendCommand)(REF, ZMSG, void *, REF);
    REF sender;
    REF recipient;
    s8 audienceIndex;
    u32 resumeIndex;

    ClapFrame *frame = (ClapFrame *)__ob_rt_frame(pSS);
    const M11_M11_Partygirlassassin_Variables *variables = pSS->m_pScriptVariables;
    resumeIndex = frame->header.m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->audience = variables->audience;
        frame->audienceIndex = 0;
        for (;;) {
        case 2:
        case 5:
            audienceIndex = frame->audienceIndex;
            if (audienceIndex >= ScriptImports.Zlist__Getcount(frame->audience)) {
                break;
            }
            frame->audienceMember = ScriptImports.Zlist__Getref(frame->audience, frame->audienceIndex);
            sendCommand = SF.SendCommand;
            sender = ((const volatile ScriptState *)pSS)->m_rThis;
            recipient = frame->audienceMember;
            applauseMessage = 0;
            sendCommand(recipient, MSG_evm11_startclap, (void *)&applauseMessage, sender);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            frame->audienceIndex++;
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

f32 M11_M11_Partygirlassassin_ShowGoToSeeToAudience(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Partygirlassassin_ShowGoToSeeToAudience_Frame *vframe;
    s8 nr2;
    M11_M11_Partygirlassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Partygirlassassin_ShowGoToSeeToAudience_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->audienceList = pScriptVariables->audience;
        vframe->nr = 0;
        for (;;) {
        case 2:
        case 5:
            nr2 = (s8)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(vframe->audienceList)) {
                return __ob_rt_return(pSS);
            }
            vframe->ref = ScriptImports.Zlist__Getref(vframe->audienceList, (s32)(s8)vframe->nr);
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

f32 M11_M11_Partygirlassassin_ReportHitmanAsDangerous(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ZSC_EVENT report;
        ScriptPerception perception;
    } TargetLostFrame;
    typedef char check_target_lost_frame[(sizeof(void *) != 4 || sizeof(TargetLostFrame) == 0x44) ? 1 : -1];
    enum { RadioChannel = 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile TargetLostFrame *frame = (volatile TargetLostFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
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

            (*sendRadioMessage)(pSS->m_rThis, RadioChannel, frame->report);
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        REF target;
    } FollowArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 waitForArrival : 1;
        u8 : 7;
        f32 radius;
        uptr target;
    } ApproachArguments;
    enum {
        FollowTargetSlot = 20,
        MinimumChildSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame),
        BarExitPending = 1 << 5,
        LoopAnimation = 1,
        FullBodyAnimation = 1 << 15,
        ChildSucceeded = 1,
        FollowSucceeded = 1,
        ApproachSucceeded = 1 << 1
    };
    u16 frameSize = MinimumChildSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Partygirlassassin_Variables *variables = pSS->m_pScriptVariables;
    M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run_Frame *pursuit = (M11_M11_Partygirlassassin_ApproachHitmanForAllureState_run_Frame *)pFrame;
    LocalVarEntry *child;
    u16 followFrameSize;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        followFrameSize = SC_VIRTUAL_FUNCTION(pSS, FollowTargetSlot)->m_lInputSize;
        if (frameSize < followFrameSize) {
            frameSize = followFrameSize;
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
        if (variables->checkAreaFlags & BarExitPending) {
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->barExit;
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation | FullBodyAnimation;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 3:
    case 4:
    case 10:
checkDistance:
        if (600.0f <= ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->prayer;
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (ScriptImports.Dialog__Isplaying()) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_WatchForHitmanState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 6:
        ((volatile Alllevels_Basefunc_WalkToLocation_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, FollowTargetSlot));
        return SC_CONTINUE;
    case 2:
        variables->barExitPending = 0;
        goto checkDistance;
    case 7:
        pursuit->flags = (pursuit->flags & ~FollowSucceeded) |
            (((const volatile FollowArguments *)pFrame->m_pNextVariables)->result & ChildSucceeded);
        if (ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 150.0f) {
            if (ScriptImports.Zhm3Actor__Calculatestopdistancetoavoidobstacle(pSS->m_rThis) == 0.0f) {
                ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
                ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
                ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
        }
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 0.2f;
    case 8:
        pursuit->flags = (pursuit->flags & (u8)~ApproachSucceeded) |
            (((const ApproachArguments *)pFrame->m_pNextVariables)->result & ChildSucceeded) * ApproachSucceeded;
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_AllureOnelinerState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 11:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->prayer;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 12:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_WatchForHitmanState;
        __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 13:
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

f32 M11_M11_Partygirlassassin_AllureOnelinerState_run(ScriptState *pSS) {
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, prayer)];
        anim waitPrayAnim;
    };
    struct AllureDialogFrame {
        LocalVarEntry header;
        volatile f32 randomRoll;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_pga_s32_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x37A && sizeof(struct AllureDialogFrame) == 0x18 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PartyGirlVars *vars = (const struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct AllureDialogFrame *frame = (struct AllureDialogFrame *)pFrame;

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
        if (ScriptImports.Dialog__Isplaying()) {
            volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = vars->waitPrayAnim;
            args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        case 2:
            goto wait_dialog_0;
        }
    case 3:
    case 4:
    case 6:
wait_dialog_0:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.2f;
        }
    case 7:
        frame->randomRoll = ScriptImports.Engine__Random() * 3.0f;
        if (frame->randomRoll < 2.0f) {
            if (frame->randomRoll < 1.0f) {
                ScriptImports.Dialog__Startonelinerdialog(
                    pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
                    "/M11/Oneliners/PartyGirlAssassinAllure/M11_PGAA_01PGAss");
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
            case 12:;
            } else {
                ScriptImports.Dialog__Startonelinerdialog(
                    pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
                    "/M11/Oneliners/PartyGirlAssassinAllure/M11_PGAA_02PGAss");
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
            case 17:;
            }
        } else {
            ScriptImports.Dialog__Startonelinerdialog(
                pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
                "/M11/Oneliners/PartyGirlAssassinAllure/M11_PGAA_03PGAss");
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
        case 22:;
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Partygirlassassin_WaitInChapelState;
        __ob_rt_call_state(pSS, pFrame, 23, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 23:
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

f32 M11_M11_Partygirlassassin_TurnByAngle(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PartyGirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        u32 flags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M11_M11_Partygirlassassin_Variables, unknown36C) + 2 - SC_MEMBER_END(M11_M11_Partygirlassassin_Variables, checkAreaFlags)];
        anim turnLeft135Anim;
        anim turnLeft180Anim;
        anim turnLeft45Anim;
        anim turnLeft90Anim;
    };
    struct QuickTurnFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile f32 turnAngle;
        volatile f32 blendInFrames;
        volatile f32 angleCopy;
        v3 actorDir;
        v3 actorPos;
        v3 rotEuler;
    };
    struct ForwardTurnArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile f32 turnAngle;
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
    typedef char check_pga_f142_layout[(sizeof(void *) != 4 || (sizeof(struct PartyGirlVars) == 0x378 && sizeof(struct QuickTurnFrame) == 0x48 && sizeof(struct ForwardTurnArgs) == 0x1C && sizeof(struct PlayMoveAnimArgs) == 0x48)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PartyGirlVars *vars = (const struct PartyGirlVars *)pSS->m_pScriptVariables;
    struct QuickTurnFrame *frame = (struct QuickTurnFrame *)pFrame;
    volatile struct QuickTurnFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(struct PlayMoveAnimArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct PlayMoveAnimArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((vars->flags & 0x200U) != 0) {
            frame->blendInFrames = 2.0f;
            ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->actorPos, &frame->actorDir);
            vframe->rotEuler.x = 0.0f;
            vframe->rotEuler.y = frame->turnAngle;
            vframe->rotEuler.z = 0.0f;
            ScriptImports.Math__Vrot(&frame->actorDir, &frame->rotEuler);
            ScriptImports.Math__Vneg(&frame->actorDir);
            frame->angleCopy = frame->turnAngle;
            if (frame->angleCopy < 180.0f) {
                if (frame->angleCopy < 112.5f) {
                    if (frame->angleCopy < 67.5f) {
                        if (frame->flags.b0) {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft45Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = frame->blendInFrames;
                            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 2:;
                        } else {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft45Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = 1.0f;
                            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 3:;
                        }
                    } else {
                        if (frame->flags.b0) {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft90Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = frame->blendInFrames;
                            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 4:;
                        } else {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft90Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = 1.0f;
                            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 5:;
                        }
                    }
                } else {
                    if (frame->angleCopy < 157.5f) {
                        if (frame->flags.b0) {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft135Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = frame->blendInFrames;
                            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 6:;
                        } else {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft135Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = 1.0f;
                            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 7:;
                        }
                    } else {
                        if (frame->flags.b0) {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft180Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = frame->blendInFrames;
                            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 8:;
                        } else {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft180Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = 1.0f;
                            args->mode = ANIMCON_StopMatching;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 9:;
                        }
                    }
                }
            } else {
                if (frame->angleCopy < 247.5f) {
                    if (frame->angleCopy < 202.5f) {
                        if (frame->flags.b0) {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft180Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = frame->blendInFrames;
                            args->mode = ANIMCON_StopMatching;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 10:;
                        } else {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft180Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = 1.0f;
                            args->mode = ANIMCON_StopMatching;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 11:;
                        }
                    } else {
                        if (frame->flags.b0) {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft135Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = frame->blendInFrames;
                            args->mode = ANIMCON_StopMatching;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 12:;
                        } else {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft135Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = 1.0f;
                            args->mode = ANIMCON_StopMatching;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 13:;
                        }
                    }
                } else {
                    if (frame->angleCopy < 292.5f) {
                        if (frame->flags.b0) {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft90Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = frame->blendInFrames;
                            args->mode = ANIMCON_StopMatching;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 14:;
                        } else {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft90Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = 1.0f;
                            args->mode = ANIMCON_StopMatching;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 15:;
                        }
                    } else {
                        if (frame->flags.b0) {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft45Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = frame->blendInFrames;
                            args->mode = ANIMCON_StopMatching;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 16:;
                        } else {
                            volatile struct PlayMoveAnimArgs *args = (volatile struct PlayMoveAnimArgs *)pFrame->m_pNextVariables;
                            args->clip = vars->turnLeft45Anim;
                            args->targetPos = *(const volatile v3 *)&frame->actorPos;
                            args->targetDir = *(const volatile v3 *)&frame->actorDir;
                            args->endFrame = -1.0f;
                            args->blendOutFrames = 0.0f;
                            args->startFrame = -1.0f;
                            args->blendInFrames = 1.0f;
                            args->mode = ANIMCON_StopMatching;
                            args->updateCallback = NULL;
                            __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                            return SC_CONTINUE;
                        case 17:;
                        }
                    }
                }
            }
        } else {
            struct ForwardTurnArgs *args = (struct ForwardTurnArgs *)pFrame->m_pNextVariables;
            args->turnAngle = frame->turnAngle;
            args->flags.b0 = frame->flags.b0;
            __ob_rt_call(pSS, pFrame, 18, &Alllevels_Human_TurnByAngle_fc);
            return SC_CONTINUE;
        case 18:;
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Partygirlassassin_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Partygirlassassin_UnpackStaticResources(ScriptState *pSS) {
}
