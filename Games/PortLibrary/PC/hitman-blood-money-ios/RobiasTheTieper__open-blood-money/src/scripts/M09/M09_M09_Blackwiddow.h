#ifndef OPENBLOOD_SCRIPTS_M09_M09_BLACKWIDDOW_H
#define OPENBLOOD_SCRIPTS_M09_M09_BLACKWIDDOW_H

#include "openblood/decompiled.h"
#include "M09_M09_Levelcontrol.h"
#include "M09_M09_Crapganggroom.h"
#include "M09_M09_Civilian.h"
#include "payloads.h"
#include "module-support.h"

#define M09_M09_BLACKWIDDOW_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    union { \
        u32 widowFlags; \
        struct { \
            u8 flag2CC_0 : 1; \
            u8 weddingStarted : 1; \
            u8 bodyFound : 1; \
            u8 flag2CC_3 : 1; \
            u8 flag2CC_4 : 1; \
            u8 : 3; \
            s8 coupleChatIndex; \
            s8 femaleChatIndex; \
            s8 maleChatIndex; \
        }; \
    }; \
    f32 lastGroomDeathReaction; \
    REF couplePartnerA; \
    REF couplePartnerB; \
    REF importedRef2DC; \
    REF importedRef2E0; \
    REF refObject2; \
    REF refObject; \
    REF continueWalkingTarget; \
    REF levelControl; \
    s16 animation; \
    anim kissGroomAnim; \
    anim standRelaxedAnim; \
    u8 unknown2FA[2];

typedef struct {
    M09_M09_BLACKWIDDOW_VARIABLES
} M09_M09_Blackwiddow_Variables;
typedef char check_m09_m09_blackwiddow_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_Variables) == 0x2fc) ? 1 : -1];

#endif
