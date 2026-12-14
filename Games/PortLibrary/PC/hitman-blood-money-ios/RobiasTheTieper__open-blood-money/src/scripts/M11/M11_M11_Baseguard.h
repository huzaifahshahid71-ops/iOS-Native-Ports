#ifndef OPENBLOOD_SCRIPTS_M11_M11_BASEGUARD_H
#define OPENBLOOD_SCRIPTS_M11_M11_BASEGUARD_H

#include "Alllevels/Guard.h"

#define M11_M11_BASEGUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 baseGuardFlags; \
        struct { \
            u8 intruderConfronted : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF allowedSuits;

typedef struct {
    M11_M11_BASEGUARD_VARIABLES
} M11_M11_Baseguard_Variables;
typedef char check_m11_m11_baseguard_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguard_Variables) == 0x2e4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 suitAllowed;
    s8 index;
    u8 unknown16;
    u8 unknown17;
} M11_M11_Baseguard_IsHitmanSuitAllowed_Frame;
typedef char check_m11_m11_baseguard_ishitmansuitallowed_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguard_IsHitmanSuitAllowed_Frame) == 0x18) ? 1 : -1];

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
    s32 moveResult;
} M11_M11_Baseguard_state1_run_Frame;
typedef char check_m11_m11_baseguard_state1_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguard_state1_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 moveResult;
} M11_M11_Baseguard_ConfrontIntruderState_run_Frame;
typedef char check_m11_m11_baseguard_confrontintruderstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguard_ConfrontIntruderState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    union {
        s32 stateFlags;
        struct {
            u8 warningSpeaker : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF levelControlScript;
    u8 unknown8[52];
} M11_M11_Baseguard_ConfrontIntruderState_Variables;
typedef char check_m11_m11_baseguard_confrontintruderstate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguard_ConfrontIntruderState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    M11_M11_Baseguard_ConfrontIntruderState_Variables confrontIntruderState;
    Alllevels_Guard_StateVariables inherited;
} M11_M11_Baseguard_StateVariables;

#endif
