#ifndef OPENBLOOD_SCRIPTS_M09_M09_GUARDFUSEBOX_H
#define OPENBLOOD_SCRIPTS_M09_M09_GUARDFUSEBOX_H

#include "M09_M09_Guard.h"
#include "Alllevels/Guard.h"

#define M09_M09_GUARDFUSEBOX_VARIABLES \
    M09_M09_GUARD_VARIABLES \
    union { \
        u32 fuseBoxFlags; \
        struct { \
            u8 utilityBoxWorking : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF utilityBox; \
    REF returnPostWaypoint; \
    anim scratchHeadAnim; \
    u8 unknown2F6[2];

typedef struct {
    M09_M09_GUARDFUSEBOX_VARIABLES
} M09_M09_Guardfusebox_Variables;
typedef char check_m09_m09_guardfusebox_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Guardfusebox_Variables) == 0x2f8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M09_M09_Guardfusebox_RepairFuseBoxState_run_Frame;
typedef char check_m09_m09_guardfusebox_repairfuseboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardfusebox_RepairFuseBoxState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Guardfusebox_ReturnToPostState_run_Frame;
typedef char check_m09_m09_guardfusebox_returntopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardfusebox_ReturnToPostState_run_Frame) == 0x18) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M09_M09_Guardfusebox_StateVariables;

#endif
