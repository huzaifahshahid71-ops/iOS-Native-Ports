#ifndef OPENBLOOD_SCRIPTS_M08_M08_KISSINGGUEST_H
#define OPENBLOOD_SCRIPTS_M08_M08_KISSINGGUEST_H

#include "Alllevels/Civilian.h"

#define M08_M08_KISSINGGUEST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 kissingFlags; \
        struct { \
            u8 followPath : 1; \
            u8 kissing : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 intervalsBeforePath; \
    REF partner2; \
    const STATECONTROLLER *returnState2; \
    REF partnerScript; \
    s32 placementVariant; \
    anim kissEnd; \
    anim kissLoop; \
    anim kissStart; \
    u8 unknown2AE[2]; \
    REF positionedActor; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    kissSpot;

typedef struct {
    M08_M08_KISSINGGUEST_VARIABLES
} M08_M08_Kissingguest_Variables;
typedef char check_m08_m08_kissingguest_variables[(sizeof(void *) != 4 || sizeof(M08_M08_Kissingguest_Variables) == 0x2b8) ? 1 : -1];

#endif
