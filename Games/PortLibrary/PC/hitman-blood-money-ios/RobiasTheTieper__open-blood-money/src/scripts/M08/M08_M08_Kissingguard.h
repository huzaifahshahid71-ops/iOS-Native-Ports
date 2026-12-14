#ifndef OPENBLOOD_SCRIPTS_M08_M08_KISSINGGUARD_H
#define OPENBLOOD_SCRIPTS_M08_M08_KISSINGGUARD_H

#include "Alllevels/Guard.h"

#define M08_M08_KISSINGGUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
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
    u8 unknown2FA[2]; \
    REF positionedActor; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    kissSpot;

typedef struct {
    M08_M08_KISSINGGUARD_VARIABLES
} M08_M08_Kissingguard_Variables;
typedef char check_m08_m08_kissingguard_variables[(sizeof(void *) != 4 || sizeof(M08_M08_Kissingguard_Variables) == 0x304) ? 1 : -1];

#endif
