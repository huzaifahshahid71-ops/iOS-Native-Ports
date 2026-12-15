#ifndef OPENBLOOD_SCRIPTS_M10_M10_GUARD_H
#define OPENBLOOD_SCRIPTS_M10_M10_GUARD_H

#include "Alllevels/Guard.h"

#define M10_M10_GUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 flags2DC; \
        struct { \
            u32 importedSleeping : 1; \
            u32 importedDeaf : 1; \
            u32 importedCivilianPerception : 1; \
            u32 : 29; \
        }; \
    };

typedef struct {
    M10_M10_GUARD_VARIABLES
} M10_M10_Guard_Variables;
typedef char check_m10_m10_guard_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Variables) == 0x2e0) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M10_M10_Guard_StateVariables;

#endif
