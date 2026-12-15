#ifndef OPENBLOOD_SCRIPTS_M09_M09_LEVELCONTROL_H
#define OPENBLOOD_SCRIPTS_M09_M09_LEVELCONTROL_H

#include "Alllevels/Levelcontrol.h"

#define M09_M09_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        s32 listeners; \
        struct { \
            u8 blackWidowArrived : 1; \
            u8 crapgangGroomArrived : 1; \
            u8 firstTargetKilled : 1; \
            u8 cutSceneEnded : 1; \
            u8 flag4_4 : 1; \
            u8 flag4_5 : 1; \
            u8 insideActionArea : 1; \
            u8 insideOtherArea : 1; \
            u8 wearingSuitInList : 1; \
            u8 wearingMatchingSuit : 1; \
            u8 wearingWatchedSuit : 1; \
            u8 wearingSuitInSecondList : 1; \
            u8 priestArrived : 1; \
            u8 weddingTimeoutElapsed : 1; \
            u8 weddingStarted : 1; \
            u8 secondTargetKilled : 1; \
            s8 ceremonyStep; \
            u8 : 8; \
        }; \
    }; \
    s32 time; \
    REF weddingTarget; \
    REF importedRef10; \
    REF actionArea; \
    REF firstTarget; \
    REF firstActionTarget; \
    REF secondActionTarget; \
    u32 hitman; \
    s32 suitToMatch; \
    REF ceremonyAction; \
    REF secondWeddingTarget; \
    REF importedRef34; \
    s32 watchedSuit; \
    REF weddingBellScriptRef; \
    REF cutSequence; \
    REF secondTarget; \
    REF importedRef48; \
    REF importedRef4C; \
    u32 weddingBellScript; \
    s16 unknown54; \
    u8 unknown56[2]; \
    REF suitList; \
    REF importedRef5C; \
    REF secondSuitList;

typedef struct {
    M09_M09_LEVELCONTROL_VARIABLES
} M09_M09_Levelcontrol_Variables;
typedef char check_m09_m09_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Levelcontrol_Variables) == 0x64) ? 1 : -1];

#endif
