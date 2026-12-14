#ifndef OPENBLOOD_SCRIPTS_M12_M12_MARINEXRAY_H
#define OPENBLOOD_SCRIPTS_M12_M12_MARINEXRAY_H

#include "M12_M12_Marinebase.h"
#include "M12_M12_Guardbase.h"

#define M12_M12_MARINEXRAY_VARIABLES \
    M12_M12_MARINEBASE_VARIABLES \
    union { \
        s32 xrayFlags; \
        struct { \
            u8 atXray : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF escortTarget; \
    REF checkpointRef; \
    REF allowedSuitsList; \
    v3 storedHitmanPosition;

typedef struct {
    M12_M12_MARINEXRAY_VARIABLES
} M12_M12_Marinexray_Variables;
typedef char check_m12_m12_marinexray_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_Variables) == 0x340) ? 1 : -1];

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
    u32 unknown1C;
} M12_M12_Marinexray_F204_Frame;
typedef char check_m12_m12_marinexray_f204_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_F204_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 dist;
} M12_M12_Marinexray_F206_Frame;
typedef char check_m12_m12_marinexray_f206_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_F206_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 dist;
    f32 dist2;
    s32 hitmanX;
    s32 hitmanY;
    s32 hitmanZ;
} M12_M12_Marinexray_GetDistanceToHitman_Frame;
typedef char check_m12_m12_marinexray_getdistancetohitman_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_GetDistanceToHitman_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 notAllowed;
    u8 index;
    u8 unknown16;
    u8 unknown17;
} M12_M12_Marinexray_IsSuitNotAllowed_Frame;
typedef char check_m12_m12_marinexray_issuitnotallowed_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_IsSuitNotAllowed_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 moveResult;
} M12_M12_Marinexray_MoveToWarnedActor_Frame;
typedef char check_m12_m12_marinexray_movetowarnedactor_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_MoveToWarnedActor_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF friskBox;
} M12_M12_Marinexray_PlayFriskOkAnimation_Frame;
typedef char check_m12_m12_marinexray_playfriskokanimation_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_PlayFriskOkAnimation_Frame) == 0x18) ? 1 : -1];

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
    s32 followResult;
    f32 distToHitman;
} M12_M12_Marinexray_StartFrisk_Frame;
typedef char check_m12_m12_marinexray_startfrisk_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_StartFrisk_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 hitmanRef;
    v3 hitmanDirection;
} M12_M12_Marinexray_StoreHitmanPosition_Frame;
typedef char check_m12_m12_marinexray_storehitmanposition_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_StoreHitmanPosition_Frame) == 0x24) ? 1 : -1];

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
} M12_M12_Marinexray_state1_run_Frame;
typedef char check_m12_m12_marinexray_state1_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_state1_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
} M12_M12_Marinexray_WaitForVisitorState_run_Frame;
typedef char check_m12_m12_marinexray_waitforvisitorstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_WaitForVisitorState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
} M12_M12_Marinexray_IsFirstFlagSet_Frame;
typedef char check_m12_m12_marinexray_isfirstflagset_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_IsFirstFlagSet_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
} M12_M12_Marinexray_IsSecondFlagSet_Frame;
typedef char check_m12_m12_marinexray_issecondflagset_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_IsSecondFlagSet_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 dist;
} M12_M12_Marinexray_NoticeHitmanWhenFarAway_Frame;
typedef char check_m12_m12_marinexray_noticehitmanwhenfaraway_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_NoticeHitmanWhenFarAway_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[3];
    union {
        u8 queryFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
        };
    };
    u8 queryFlagsPad[3];
    u32 checkpointScript;
} M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame;
typedef char check_m12_m12_marinexray_querycheckpointfirstflag_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 callResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    union {
        u8 queryFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
        };
    };
    u8 queryFlagsPad[3];
    u32 checkpointScript;
} M12_M12_Marinexray_QueryCheckpointSecondFlag_Frame;
typedef char check_m12_m12_marinexray_querycheckpointsecondflag_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_QueryCheckpointSecondFlag_Frame) == 0x20) ? 1 : -1];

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
    u8 flags14Pad;
    u8 unknown16;
    u8 unknown17;
} M12_M12_Marinexray_ScreenVisitorState_run_Frame;
typedef char check_m12_m12_marinexray_screenvisitorstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinexray_ScreenVisitorState_run_Frame) == 0x18) ? 1 : -1];

typedef M12_M12_Guardbase_StateVariables M12_M12_Marinexray_StateVariables;

#endif
