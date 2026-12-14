#ifndef OPENBLOOD_SCRIPTS_M10_M10_CIVILIAN_VARIABLES_H
#define OPENBLOOD_SCRIPTS_M10_M10_CIVILIAN_VARIABLES_H

/* The script's variables alone, with only shared headers, so that code every level
   compiles can use them (the port's script patches, docs/development/port/native-scripts.md). */

#include "Alllevels/Civilian.h"

#define M10_M10_CIVILIAN_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 flags290; \
        struct { \
            u32 importedSleeping : 1; \
            u32 importedArmedResponse : 1; \
            u32 importedDeaf : 1; \
            u32 importedCivilianPerception : 1; \
            u32 : 28; \
        }; \
    };

typedef struct {
    M10_M10_CIVILIAN_VARIABLES
} M10_M10_Civilian_Variables;
typedef char check_m10_m10_civilian_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Civilian_Variables) == 0x294) ? 1 : -1];

#endif
