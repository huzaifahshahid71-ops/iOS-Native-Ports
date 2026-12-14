#ifndef OPENBLOOD_SCRIPTS_M10_M10_SCIENTISTBODYGUARD2_H
#define OPENBLOOD_SCRIPTS_M10_M10_SCIENTISTBODYGUARD2_H

#include "Alllevels/Guard.h"

#define M10_M10_SCIENTISTBODYGUARD2_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 flags2DC; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 carRef; \
    s32 unknown2E4; \
    REF walkAwayWaypoint; \
    REF target3; \
    const STATECONTROLLER *rememberedState; \
    s16 checkSuitcaseAnim; \
    s16 animation; \
    anim pickUpClip; \
    anim putDownClip; \
    s16 putSuitcaseAnim; \
    u8 unknown2FE[2]; \
    REF item2; \
    REF formationLeader;

typedef struct {
    M10_M10_SCIENTISTBODYGUARD2_VARIABLES
} M10_M10_Scientistbodyguard2_Variables;
typedef char check_m10_m10_scientistbodyguard2_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard2_Variables) == 0x308) ? 1 : -1];

#endif
