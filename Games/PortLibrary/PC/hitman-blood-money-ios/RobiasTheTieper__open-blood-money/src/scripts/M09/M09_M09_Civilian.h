#ifndef OPENBLOOD_SCRIPTS_M09_M09_CIVILIAN_H
#define OPENBLOOD_SCRIPTS_M09_M09_CIVILIAN_H

#include "Alllevels/Armed.h"

#define M09_M09_CIVILIAN_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        s32 civilianWeddingFlags; \
        struct { \
            u8 reactionEnabled : 1; \
            u8 weddingBellReceived : 1; \
            u8 : 6; \
            u8 : 8; \
            s8 conversation; \
            s8 chatLine; \
        }; \
    }; \
    s8 complaintCount; \
    u8 unknown2A5[3]; \
    f32 lastComplaintTime; \
    f32 reactionChance; \
    REF lookAtTarget; \
    REF emptyGlass; \
    REF loungeSpot; \
    REF shootingTarget; \
    REF drinkWaiter; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    spot; \
    sptr savedResult;

typedef struct {
    M09_M09_CIVILIAN_VARIABLES
} M09_M09_Civilian_Variables;
typedef char check_m09_m09_civilian_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_Variables) == 0x2cc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F11_ARGUMENTS
    s32 flagsMask;
} M09_M09_Civilian_F11_Frame;
typedef char check_m09_m09_civilian_f11_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_F11_Frame) == 0x50) ? 1 : -1];

#define M09_M09_CIVILIAN_PLAYGESTUREANIMATIONS_ARGUMENTS \
    anim shrug;

typedef struct {
    LocalVarEntry header;
    M09_M09_CIVILIAN_PLAYGESTUREANIMATIONS_ARGUMENTS
    u16 clapAnim;
    u16 drinkAnim;
    u8 unknown1A[2];
} M09_M09_Civilian_PlayGestureAnimations_Frame;
typedef char check_m09_m09_civilian_playgestureanimations_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_PlayGestureAnimations_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstChatResult;
    s32 secondChatResult;
    f32 timeSinceLastChat;
} M09_M09_Civilian_StartPriestGuestChat_Frame;
typedef char check_m09_m09_civilian_startpriestguestchat_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_StartPriestGuestChat_Frame) == 0x20) ? 1 : -1];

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
    s32 speechResult1;
    s32 speechResult2;
    f32 speechRoll;
} M09_M09_Civilian_WarnHitman_Frame;
typedef char check_m09_m09_civilian_warnhitman_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_WarnHitman_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 loopIndex;
    u8 unknown16[2];
} M09_M09_Civilian_WaitForWaiterState_run_Frame;
typedef char check_m09_m09_civilian_waitforwaiterstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_WaitForWaiterState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Civilian_WaitAtWeddingSpotState_run_Frame;
typedef char check_m09_m09_civilian_waitatweddingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_WaitAtWeddingSpotState_run_Frame) == 0x18) ? 1 : -1];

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
} M09_M09_Civilian_state16_run_Frame;
typedef char check_m09_m09_civilian_state16_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_state16_run_Frame) == 0x18) ? 1 : -1];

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
    f32 speechRoll;
} M09_M09_Civilian_state1_run_Frame;
typedef char check_m09_m09_civilian_state1_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_state1_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
} M09_M09_Civilian_state3_run_Frame;
typedef char check_m09_m09_civilian_state3_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_state3_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M09_M09_Civilian_WalkToToiletState_run_Frame;
typedef char check_m09_m09_civilian_walktotoiletstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_WalkToToiletState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Civilian_LookAtHitmanState_run_Frame;
typedef char check_m09_m09_civilian_lookathitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_LookAtHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16[2];
} M09_M09_Civilian_state7_run_Frame;
typedef char check_m09_m09_civilian_state7_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_state7_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 returnMoveResult;
    REF usableScript;
    s32 approachMoveResult;
} M09_M09_Civilian_state9_run_Frame;
typedef char check_m09_m09_civilian_state9_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_state9_run_Frame) == 0x20) ? 1 : -1];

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
    f32 speechRoll;
} M09_M09_Civilian_AcceptDrinkState_run_Frame;
typedef char check_m09_m09_civilian_acceptdrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_AcceptDrinkState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
    s32 flagsMask;
} M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame;
typedef char check_m09_m09_civilian_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZMSG zmsg;
    u8 unknown16[2];
    void *pData;
    s32 line;
    s32 conversation;
} M09_M09_Civilian_CoupleChatState_destroy_Frame;
typedef char check_m09_m09_civilian_couplechatstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_CoupleChatState_destroy_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult2_0;
    s32 speechResult2_1;
    s32 speechResult2_2;
    s32 speechResult4;
    s32 speechResult0_0;
    s32 speechResult0_1;
    s32 speechResult0_2;
    ZMSG msgId;
    u8 unknown32[2];
    void *msgData;
    s32 phase;
    s32 chatIndex;
    s32 phase2;
    s32 chatIndex2;
    s32 phase3;
    s32 chatIndex3;
} M09_M09_Civilian_CoupleChatState_run_Frame;
typedef char check_m09_m09_civilian_couplechatstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_CoupleChatState_run_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
} M09_M09_Civilian_DeclineDrinkState_run_Frame;
typedef char check_m09_m09_civilian_declinedrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_DeclineDrinkState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 handedOver : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    ZSC_EVENT glassEvent;
    REF glass;
} M09_M09_Civilian_HandOverEmptyGlassState_run_Frame;
typedef char check_m09_m09_civilian_handoveremptyglassstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_HandOverEmptyGlassState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    sptr sendResult;
    s16 message;
    u8 unknown1E[2];
    s32 messageData;
} M09_M09_Civilian_LookAtTargetUnlessFighting_Frame;
typedef char check_m09_m09_civilian_lookattargetunlessfighting_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_LookAtTargetUnlessFighting_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZMSG zmsg;
    u8 unknown16[2];
    void *pData;
    REF glass;
    u8 unknown20[4];
} M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_Frame;
typedef char check_m09_m09_civilian_returnglassandwalktospotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 returnMoveResult;
    REF usableScript;
    s32 approachMoveResult;
} M09_M09_Civilian_UseObjectState_run_Frame;
typedef char check_m09_m09_civilian_useobjectstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_UseObjectState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16[2];
} M09_M09_Civilian_WatchCheerState_run_Frame;
typedef char check_m09_m09_civilian_watchcheerstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_WatchCheerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 turnResultFlagsPad;
    u8 unknown16;
    u8 unknown17;
} M09_M09_Civilian_WatchShootingTargetState_run_Frame;
typedef char check_m09_m09_civilian_watchshootingtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_WatchShootingTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    union {
        u32 useFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M09_M09_Civilian_UseObjectState_Variables;
typedef char check_m09_m09_civilian_useobjectstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Civilian_UseObjectState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    M09_M09_Civilian_UseObjectState_Variables useObjectState;
    Alllevels_Armed_StateVariables inherited;
} M09_M09_Civilian_StateVariables;

#endif
