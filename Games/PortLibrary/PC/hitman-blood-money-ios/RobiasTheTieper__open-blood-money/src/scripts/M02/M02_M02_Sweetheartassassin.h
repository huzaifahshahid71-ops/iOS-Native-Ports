#ifndef OPENBLOOD_SCRIPTS_M02_M02_SWEETHEARTASSASSIN_H
#define OPENBLOOD_SCRIPTS_M02_M02_SWEETHEARTASSASSIN_H

#include "Alllevels/Armed.h"

#define M02_M02_SWEETHEARTASSASSIN_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        s32 assassinFlags; \
        struct { \
            u8 isConscious : 1; \
            u8 hitmanInRoom : 1; \
            u8 waitingForCutscene : 1; \
            u8 kissPathFollowing : 1; \
            u8 killCutsceneEnded : 1; \
            u8 pullCutsceneEnded : 1; \
            u8 flag2A0_6 : 1; \
            u8 flag2A0_7 : 1; \
            u8 isKissing : 1; \
            u8 flag2A0_9 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 maxCycles; \
    REF importedRef2A8; \
    REF importedRef2AC; \
    REF firstCutsceneTarget; \
    REF secondCutsceneTarget; \
    REF waypoint; \
    REF levelControl; \
    REF item2; \
    REF marker; \
    REF pos; \
    REF spotUsePoint; \
    REF partner2; \
    REF insideCheckTarget; \
    REF lookTarget; \
    u32 couplePartnerScript; \
    s32 importedInt2E0; \
    anim idleClip; \
    anim kissEndAnim; \
    anim kissLoopAnim; \
    anim kissStartAnim; \
    u16 standRelaxedAnim; \
    u8 unknown2EE[2]; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    kissPoint; \
    REF importedRef2F4; \
    s32 watchedActor;

typedef struct {
    M02_M02_SWEETHEARTASSASSIN_VARIABLES
} M02_M02_Sweetheartassassin_Variables;
typedef char check_m02_m02_sweetheartassassin_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_Variables) == 0x2fc) ? 1 : -1];

#endif
