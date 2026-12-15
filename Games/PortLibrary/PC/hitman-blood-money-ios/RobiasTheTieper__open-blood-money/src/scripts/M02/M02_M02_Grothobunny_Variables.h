#ifndef OPENBLOOD_SCRIPTS_M02_M02_GROTHOBUNNY_VARIABLES_H
#define OPENBLOOD_SCRIPTS_M02_M02_GROTHOBUNNY_VARIABLES_H

/* The script's variables alone, with only shared headers, so that code every level
   compiles can use them (the port's script patches, docs/development/port/native-scripts.md). */

#include "M02_M02_Jacuzzigirl_Variables.h"

#define M02_M02_GROTHOBUNNY_VARIABLES \
    M02_M02_JACUZZIGIRL_VARIABLES \
    union { \
        u32 grottoFlags; \
        struct { \
            u8 isSeated : 1; \
            u8 lapDanceRequested : 1; \
            u8 grottoCallAnswered : 1; \
            u8 approachSpotReached : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF approachSpot; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    walkToTargetWaypoint; \
    REF grottoDoor; \
    REF grottoSpot; \
    ScriptState *delayedMessageThread; \
    anim waveClip; \
    u16 danceClip; \
    anim grottoIdleClip; \
    anim mournClipA; \
    anim mournClipB; \
    u8 unknown2CE[2];

typedef struct {
    M02_M02_GROTHOBUNNY_VARIABLES
} M02_M02_Grothobunny_Variables;
typedef char check_m02_m02_grothobunny_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Grothobunny_Variables) == 0x2d0) ? 1 : -1];

#endif
