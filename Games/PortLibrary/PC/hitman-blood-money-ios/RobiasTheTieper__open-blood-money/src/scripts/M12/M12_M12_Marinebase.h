#ifndef OPENBLOOD_SCRIPTS_M12_M12_MARINEBASE_H
#define OPENBLOOD_SCRIPTS_M12_M12_MARINEBASE_H

#include "M12_M12_Guardbase.h"

#define M12_M12_MARINEBASE_VARIABLES \
    M12_M12_GUARDBASE_VARIABLES \
    union { \
        s32 marineFlags; \
        struct { \
            u8 escorting : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF armDestination; \
    s32 canRespondToArmRequest; \
    REF firstLadyRef; \
    REF destination2; \
    u32 mainHallRef; \
    const STATECONTROLLER *savedMainHallState; \
    const STATECONTROLLER *stateBeforeArming; \
    anim shoulderHold; \
    anim readyHold; \
    anim riverDance; \
    u8 unknown312[2]; \
    s32 useWeaponHold; \
    v3 holdPos;

typedef struct {
    M12_M12_MARINEBASE_VARIABLES
} M12_M12_Marinebase_Variables;
typedef char check_m12_m12_marinebase_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_Variables) == 0x324) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_SETALERTLEVEL_ARGUMENTS
} M12_M12_Marinebase_SetAlertLevel_Frame;
typedef char check_m12_m12_marinebase_setalertlevel_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_SetAlertLevel_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 priority;
} M12_M12_Marinebase_SetScriptPriority_Frame;
typedef char check_m12_m12_marinebase_setscriptpriority_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_SetScriptPriority_Frame) == 0x18) ? 1 : -1];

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
    f32 waitStart;
    u8 unknown1C[4];
} M12_M12_Marinebase_state1_run_Frame;
typedef char check_m12_m12_marinebase_state1_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_state1_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 callResult;
} M12_M12_Marinebase_EscortFirstLadyState_run_Frame;
typedef char check_m12_m12_marinebase_escortfirstladystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_EscortFirstLadyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M12_M12_Marinebase_state3_run_Frame;
typedef char check_m12_m12_marinebase_state3_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_state3_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 waitStart;
    s32 moveResult;
} M12_M12_Marinebase_GuardMainHallState_run_Frame;
typedef char check_m12_m12_marinebase_guardmainhallstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_GuardMainHallState_run_Frame) == 0x1c) ? 1 : -1];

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
    f32 idleRoll;
    u8 unknown1C[4];
} M12_M12_Marinebase_state5_run_Frame;
typedef char check_m12_m12_marinebase_state5_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_state5_run_Frame) == 0x20) ? 1 : -1];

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
    f32 waitStart;
    u8 unknown1C[4];
} M12_M12_Marinebase_FindFirstLadyState_run_Frame;
typedef char check_m12_m12_marinebase_findfirstladystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_FindFirstLadyState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M12_M12_Marinebase_GoToMainHallState_run_Frame;
typedef char check_m12_m12_marinebase_gotomainhallstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_GoToMainHallState_run_Frame) == 0x18) ? 1 : -1];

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
    f32 idleRoll;
    u8 unknown1C[4];
} M12_M12_Marinebase_RespondToAlarmState_run_Frame;
typedef char check_m12_m12_marinebase_respondtoalarmstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinebase_RespondToAlarmState_run_Frame) == 0x20) ? 1 : -1];

typedef M12_M12_Guardbase_StateVariables M12_M12_Marinebase_StateVariables;

#endif
