#ifndef OPENBLOOD_SCRIPTS_M01_M01_ESCORTGUARD_H
#define OPENBLOOD_SCRIPTS_M01_M01_ESCORTGUARD_H

#include "Alllevels/Guard.h"

#define M01_M01_ESCORTGUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 escortFlags; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 followTarget; \
    REF currentTarget; \
    REF returnSpot; \
    REF waitSpot; \
    REF idlePostUsePoint; \
    anim uBGreeting01Anim; \
    u8 unknown2F6[2];

typedef struct {
    M01_M01_ESCORTGUARD_VARIABLES
} M01_M01_Escortguard_Variables;
typedef char check_m01_m01_escortguard_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Escortguard_Variables) == 0x2f8) ? 1 : -1];

#endif
