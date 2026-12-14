#ifndef OPENBLOOD_SCRIPTS_M08_BASEWAITER_H
#define OPENBLOOD_SCRIPTS_M08_BASEWAITER_H

#include "Alllevels/Civilian.h"

#define M08_BASEWAITER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 waiterFlags; \
        struct { \
            u32 flag290_0 : 1; \
            u32 flag290_1 : 1; \
            u32 : 30; \
        }; \
    };

typedef struct {
    M08_BASEWAITER_VARIABLES
} M08_Basewaiter_Variables;
typedef char check_m08_basewaiter_variables[(sizeof(void *) != 4 || sizeof(M08_Basewaiter_Variables) == 0x294) ? 1 : -1];

typedef Alllevels_Civilian_StateVariables M08_Basewaiter_StateVariables;

#endif
