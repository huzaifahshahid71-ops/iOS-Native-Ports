#ifndef OPENBLOOD_SCRIPTS_M11_M11_FRISKGUARD_H
#define OPENBLOOD_SCRIPTS_M11_M11_FRISKGUARD_H

#include "M11_M11_Baseguard.h"

#define M11_M11_FRISKGUARD_VARIABLES \
    M11_M11_BASEGUARD_VARIABLES \
    f32 nextActionTime; \
    u32 guardStation; \
    REF suit5; \
    REF suit0; \
    REF suit1; \
    REF suit3; \
    REF suit4; \
    REF suit2; \
    REF suit6; \
    v3 vector2; \
    v3 vector;

typedef struct {
    M11_M11_FRISKGUARD_VARIABLES
} M11_M11_Friskguard_Variables;
typedef char check_m11_m11_friskguard_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_Variables) == 0x320) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 matchedIndex;
    union {
        u16 callFlags;
        struct {
            u16 flag18_0 : 1;
            u16 flag18_1 : 1;
            u16 flag18_2 : 1;
            u16 flag18_3 : 1;
            u16 flag18_4 : 1;
            u16 flag18_5 : 1;
            u16 flag18_6 : 1;
            u16 : 9;
        };
    };
    u8 unknown1A;
    u8 unknown1B;
} M11_M11_Friskguard_FindMatchingSuit_Frame;
typedef char check_m11_m11_friskguard_findmatchingsuit_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_FindMatchingSuit_Frame) == 0x1c) ? 1 : -1];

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
    REF suit;
    s8 index;
    s8 count;
    u8 unknown1E[2];
} M11_M11_Friskguard_IsWearingListedSuit_Frame;
typedef char check_m11_m11_friskguard_iswearinglistedsuit_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_IsWearingListedSuit_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M11_M11_Friskguard_PlayGarageElevatorOneLiner_Frame;
typedef char check_m11_m11_friskguard_playgarageelevatoroneliner_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_PlayGarageElevatorOneLiner_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M11_M11_Friskguard_PlayHitmanAsGuardRemark_Frame;
typedef char check_m11_m11_friskguard_playhitmanasguardremark_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_PlayHitmanAsGuardRemark_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M11_M11_Friskguard_PlayHitmanAsGuestRemark_Frame;
typedef char check_m11_m11_friskguard_playhitmanasguestremark_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_PlayHitmanAsGuestRemark_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M11_M11_Friskguard_PlayHitmanAsWorkerRemark_Frame;
typedef char check_m11_m11_friskguard_playhitmanasworkerremark_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_PlayHitmanAsWorkerRemark_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M11_M11_Friskguard_PlayHitmanBackstageRemark_Frame;
typedef char check_m11_m11_friskguard_playhitmanbackstageremark_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_PlayHitmanBackstageRemark_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M11_M11_Friskguard_PlaySuitcaseSearchOneLiner_Frame;
typedef char check_m11_m11_friskguard_playsuitcasesearchoneliner_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_PlaySuitcaseSearchOneLiner_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_GUARD_SPEAKTRESPASSWARNING_ARGUMENTS
    f32 randomRoll;
    s32 suitResult;
    s32 suitType;
} M11_M11_Friskguard_SpeakTrespassWarning_Frame;
typedef char check_m11_m11_friskguard_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_SpeakTrespassWarning_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[3];
    s32 secondCallResult;
} M11_M11_Friskguard_WalkToFriskPostState_run_Frame;
typedef char check_m11_m11_friskguard_walktofriskpoststate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguard_WalkToFriskPostState_run_Frame) == 0x1c) ? 1 : -1];

typedef M11_M11_Baseguard_StateVariables M11_M11_Friskguard_StateVariables;

#endif
