#ifndef OPENBLOOD_SCRIPTS_M06_M06_SOCIALIZINGTOURIST_H
#define OPENBLOOD_SCRIPTS_M06_M06_SOCIALIZINGTOURIST_H

#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M06_M06_SOCIALIZINGTOURIST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 socialFlags; \
        struct { \
            u8 needsSpot : 1; \
            u8 flag290_1 : 1; \
            u8 : 6; \
            s8 partnerCount; \
            u8 : 8; \
            s8 spotGroupIndex; \
        }; \
    }; \
    s8 memberBase; \
    s8 alternateBase; \
    s8 partnerIndex; \
    s8 primarySpot; \
    s8 alternateSpot; \
    s8 lastPartner; \
    u8 stallCount; \
    s8 selfIndex; \
    anim talkAnim; \
    u8 unknown29E[2]; \
    REF primarySpotList; \
    REF importedRef2A4; \
    REF alternateSpotList;

typedef struct {
    M06_M06_SOCIALIZINGTOURIST_VARIABLES
} M06_M06_Socializingtourist_Variables;
typedef char check_m06_m06_socializingtourist_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtourist_Variables) == 0x2ac) ? 1 : -1];

#endif
