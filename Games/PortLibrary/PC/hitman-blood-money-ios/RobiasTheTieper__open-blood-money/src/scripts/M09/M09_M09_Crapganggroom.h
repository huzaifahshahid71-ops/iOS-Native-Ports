#ifndef OPENBLOOD_SCRIPTS_M09_M09_CRAPGANGGROOM_H
#define OPENBLOOD_SCRIPTS_M09_M09_CRAPGANGGROOM_H

#include "M09_M09_Civilian.h"

#define M09_M09_CRAPGANGGROOM_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    union { \
        s32 groomFlags; \
        struct { \
            u8 sourceNotBride : 1; \
            u8 shootStarted : 1; \
            u8 weddingBellHandled : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 unknown2D0; \
    ScriptReference standSpot; \
    REF bride; \
    REF importedRef2DC; \
    REF fireworkTarget; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state7NextState; \
    REF refObject; \
    REF item2; \
    REF importedRef2F0; \
    REF levelControl; \
    anim kissBrideAnim; \
    anim lickFingerAnimation; \
    anim startAnim; \
    anim stopAnim; \
    anim playPianoAnim; \
    anim shootIntoAirAnim; \
    anim relaxedClip; \
    u8 unknown306[2];

typedef struct {
    M09_M09_CRAPGANGGROOM_VARIABLES
} M09_M09_Crapganggroom_Variables;
typedef char check_m09_m09_crapganggroom_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_Variables) == 0x308) ? 1 : -1];

#endif
