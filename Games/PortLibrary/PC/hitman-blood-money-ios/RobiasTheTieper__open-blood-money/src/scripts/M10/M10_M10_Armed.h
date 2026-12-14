#ifndef OPENBLOOD_SCRIPTS_M10_M10_ARMED_H
#define OPENBLOOD_SCRIPTS_M10_M10_ARMED_H

#include "Alllevels/Armed.h"

#define M10_M10_ARMED_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        u32 flags2A0; \
        struct { \
            u32 importedSleeping : 1; \
            u32 importedDeaf : 1; \
            u32 importedCivilianPerception : 1; \
            u32 : 29; \
        }; \
    };

typedef struct {
    M10_M10_ARMED_VARIABLES
} M10_M10_Armed_Variables;
typedef char check_m10_m10_armed_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Armed_Variables) == 0x2a4) ? 1 : -1];

typedef Alllevels_Armed_StateVariables M10_M10_Armed_StateVariables;

#endif
