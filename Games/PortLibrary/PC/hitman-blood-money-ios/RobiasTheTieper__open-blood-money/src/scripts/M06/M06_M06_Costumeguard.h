#ifndef OPENBLOOD_SCRIPTS_M06_M06_COSTUMEGUARD_H
#define OPENBLOOD_SCRIPTS_M06_M06_COSTUMEGUARD_H

#include "Alllevels/Guard.h"

#define M06_M06_COSTUMEGUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 costumeGuardFlags; \
        struct { \
            u8 insideRoom : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF roomAreas; \
    REF activationList;

typedef struct {
    M06_M06_COSTUMEGUARD_VARIABLES
} M06_M06_Costumeguard_Variables;
typedef char check_m06_m06_costumeguard_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Costumeguard_Variables) == 0x2e8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 x;
    f32 y;
    f32 z;
    u16 nr;
    u8 unknown22[2];
    u32 ref;
} M06_M06_Costumeguard_ActivateObjectsAtPosition_Frame;
typedef char check_m06_m06_costumeguard_activateobjectsatposition_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Costumeguard_ActivateObjectsAtPosition_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F11_ARGUMENTS
} M06_M06_Costumeguard_F11_Frame;
typedef char check_m06_m06_costumeguard_f11_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Costumeguard_F11_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 unknown14;
    u8 unknown15[15];
    s32 index;
    REF ref;
} M06_M06_Costumeguard_IsPointInRoom_Frame;
typedef char check_m06_m06_costumeguard_ispointinroom_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Costumeguard_IsPointInRoom_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 guardSuit;
    s32 guardWeapon;
    REF levelControl;
} M06_M06_Costumeguard_root_enter_Frame;
typedef char check_m06_m06_costumeguard_root_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Costumeguard_root_enter_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M06_M06_Costumeguard_AdjustFinalPerceptionLevel_Frame;
typedef char check_m06_m06_costumeguard_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Costumeguard_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M06_M06_Costumeguard_StateVariables;

#endif
