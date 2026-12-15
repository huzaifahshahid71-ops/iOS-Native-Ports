#ifndef OPENBLOOD_SCRIPTS_M02_M02_JACUZZIGIRL_VARIABLES_H
#define OPENBLOOD_SCRIPTS_M02_M02_JACUZZIGIRL_VARIABLES_H

/* The script's variables alone, with only shared headers, so that code every level
   compiles can use them (the port's script patches, docs/development/port/native-scripts.md). */

#include "Alllevels/Civilian.h"

#define M02_M02_JACUZZIGIRL_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 jacuzziFlags; \
        struct { \
            u8 jacuzziCrashed : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF partner2; \
    REF sitSpot2; \
    REF sitSpot; \
    anim lookAroundClip; \
    anim sitIdleClip; \
    anim sitLoopClip; \
    anim idleClip; \
    u16 standClip; \
    u8 unknown2AA[2];

typedef struct {
    M02_M02_JACUZZIGIRL_VARIABLES
} M02_M02_Jacuzzigirl_Variables;
typedef char check_m02_m02_jacuzzigirl_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Jacuzzigirl_Variables) == 0x2ac) ? 1 : -1];

#endif
