#ifndef OPENBLOOD_SCRIPTS_M13_M13_GUARD_H
#define OPENBLOOD_SCRIPTS_M13_M13_GUARD_H

#include "Alllevels/Guard.h"

#define M13_M13_GUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    REF bombObject; \
    REF bombPoint; \
    s32 zoneBox; \
    anim uBThrowItemReleaseStraightAnim; \
    u8 unknown2EA[2]; \
    REF zoneLists;

typedef struct {
    M13_M13_GUARD_VARIABLES
} M13_M13_Guard_Variables;
typedef char check_m13_m13_guard_variables[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_Variables) == 0x2f0) ? 1 : -1];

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
            u16 flag14_12 : 1;
            u16 : 3;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M13_M13_Guard_CheckHitmanInAmbushZone_Frame;
typedef char check_m13_m13_guard_checkhitmaninambushzone_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_CheckHitmanInAmbushZone_Frame) == 0x18) ? 1 : -1];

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
    s32 firstCanPlay;
    s32 unknown1C;
    s32 thirdCanPlay;
    s32 unknown24;
    f32 randomValue;
} M13_M13_Guard_F207_Frame;
typedef char check_m13_m13_guard_f207_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_F207_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 isInside;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M13_M13_Guard_IsObjectInsideBox_Frame;
typedef char check_m13_m13_guard_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 isInside;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF actor;
    union {
        u8 boxResultFlags;
        struct {
            u8 flag1C_0 : 1;
            u8 : 7;
        };
    };
    u8 boxResultFlagsPad;
    u8 unknown1E;
    u8 unknown1F;
} M13_M13_Guard_IsObjectInsideZoneBox_Frame;
typedef char check_m13_m13_guard_isobjectinsidezonebox_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_IsObjectInsideZoneBox_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 isInside;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF checkPoint;
    v3 hitmanPos;
} M13_M13_Guard_IsPositionInsideBox_Frame;
typedef char check_m13_m13_guard_ispositioninsidebox_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_IsPositionInsideBox_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 angleToTarget;
} M13_M13_Guard_IsTargetWithinAimAngle_Frame;
typedef char check_m13_m13_guard_istargetwithinaimangle_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_IsTargetWithinAimAngle_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF result;
    REF zoneList;
    s32 count;
    s32 nr;
    u32 ref;
} M13_M13_Guard_PickRandomObjectFromList_Frame;
typedef char check_m13_m13_guard_pickrandomobjectfromlist_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_PickRandomObjectFromList_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF ambushPoint;
    REF zoneList;
} M13_M13_Guard_RemoveShatteredObjectFromList_Frame;
typedef char check_m13_m13_guard_removeshatteredobjectfromlist_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_RemoveShatteredObjectFromList_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 flag14_8 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    REF zoneLists;
    union {
        u32 extraFlags;
        struct {
            u8 flag1C_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 listIndex;
    s32 listCount;
    f32 currentTime;
    REF checkPoint;
    REF currentZoneList;
    v3 unknown34;
} M13_M13_Guard_SearchZoneListsForHitman_Frame;
typedef char check_m13_m13_guard_searchzonelistsforhitman_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_SearchZoneListsForHitman_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    u8 detachResult;
    u8 unknown19[3];
    s32 metakeyframenr;
} M13_M13_Guard_ThrowBombAtTarget_Frame;
typedef char check_m13_m13_guard_throwbombattarget_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_ThrowBombAtTarget_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 postCount;
    s32 moveResult;
} M13_M13_Guard_state1_run_Frame;
typedef char check_m13_m13_guard_state1_run_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_state1_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 faceTargetResult : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 strafeResult;
    s32 unknown1C;
    f32 stopDistance;
    s32 moveResult;
    s32 strafeDirection;
} M13_M13_Guard_AimFromCoverState_run_Frame;
typedef char check_m13_m13_guard_aimfromcoverstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_AimFromCoverState_run_Frame) == 0x2c) ? 1 : -1];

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
    f32 stopDistance;
    REF chosenPoint;
    s32 moveResult;
} M13_M13_Guard_state3_run_Frame;
typedef char check_m13_m13_guard_state3_run_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_state3_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 faceTargetResult : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 moveResult;
} M13_M13_Guard_ReactToBombThrownState_run_Frame;
typedef char check_m13_m13_guard_reacttobombthrownstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_ReactToBombThrownState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 postCount;
    s32 moveResult;
} M13_M13_Guard_GuardPostState_run_Frame;
typedef char check_m13_m13_guard_guardpoststate_run_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_GuardPostState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 direction;
    s32 leftResult;
    s32 rightResult;
    s32 strafeStatus;
} M13_M13_Guard_PlayStrafeAnimation_Frame;
typedef char check_m13_m13_guard_playstrafeanimation_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_PlayStrafeAnimation_Frame) == 0x28) ? 1 : -1];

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
    f32 stopDistance;
    REF chosenPoint;
    s32 moveResult;
} M13_M13_Guard_SearchForHitmanState_run_Frame;
typedef char check_m13_m13_guard_searchforhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_SearchForHitmanState_run_Frame) == 0x24) ? 1 : -1];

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
    ZSC_EVENT packet;
    REF senderRef;
} M13_M13_Guard_ThrowBombState_run_Frame;
typedef char check_m13_m13_guard_throwbombstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_ThrowBombState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 flags14Pad[3];
    s32 firstCanPlay;
    s32 secondCanPlay;
    s32 thirdCanPlay;
    s32 fourthCanPlay;
    f32 randomValue;
} M13_M13_Guard_TurnAndStrafeLeft_Frame;
typedef char check_m13_m13_guard_turnandstrafeleft_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_TurnAndStrafeLeft_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    REF coverObject;
    u8 unknown4[56];
} M13_M13_Guard_AimFromCoverState_Variables;
typedef char check_m13_m13_guard_aimfromcoverstate_variables[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_AimFromCoverState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    REF post;
    u8 unknown4[56];
} M13_M13_Guard_GuardPostState_Variables;
typedef char check_m13_m13_guard_guardpoststate_variables[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_GuardPostState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 atPosition : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF ambushPoint;
    u8 unknown8[52];
} M13_M13_Guard_SearchForHitmanState_Variables;
typedef char check_m13_m13_guard_searchforhitmanstate_variables[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_SearchForHitmanState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    M13_M13_Guard_AimFromCoverState_Variables aimFromCoverState;
    M13_M13_Guard_GuardPostState_Variables guardPostState;
    M13_M13_Guard_SearchForHitmanState_Variables searchForHitmanState;
    Alllevels_Guard_StateVariables inherited;
} M13_M13_Guard_StateVariables;

#endif
