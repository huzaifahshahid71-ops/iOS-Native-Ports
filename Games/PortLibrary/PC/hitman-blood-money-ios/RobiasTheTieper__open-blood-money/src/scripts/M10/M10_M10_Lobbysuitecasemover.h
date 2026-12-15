#ifndef OPENBLOOD_SCRIPTS_M10_M10_LOBBYSUITECASEMOVER_H
#define OPENBLOOD_SCRIPTS_M10_M10_LOBBYSUITECASEMOVER_H

#include "Alllevels/Civilian.h"

#define M10_M10_LOBBYSUITECASEMOVER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 flags290; \
        struct { \
            u8 followSuitcaseRoute : 1; \
            u8 forwardRoute : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 suitcaseIndex; \
    REF nextSuitcase; \
    anim checkSuitcase; \
    anim getSuitcase; \
    anim scratchHead; \
    anim pickUpClip; \
    anim putDownClip; \
    anim putSuitcase; \
    REF firstPoints; \
    REF secondPoints; \
    REF suitcases; \
    REF carriedSuitcase;

typedef struct {
    M10_M10_LOBBYSUITECASEMOVER_VARIABLES
} M10_M10_Lobbysuitecasemover_Variables;
typedef char check_m10_m10_lobbysuitecasemover_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Lobbysuitecasemover_Variables) == 0x2b8) ? 1 : -1];

#endif
