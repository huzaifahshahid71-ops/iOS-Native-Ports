#ifndef OPENBLOOD_SCRIPTS_M03_M03_LEVELCONTROL_VARIABLES_H
#define OPENBLOOD_SCRIPTS_M03_M03_LEVELCONTROL_VARIABLES_H

/* The script's variables alone, with only shared headers, so that code every level
   compiles can use them (the port's script patches, docs/development/port/native-scripts.md). */

#include "Alllevels/Levelcontrol.h"

#define M03_M03_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        u32 levelFlags; \
        struct { \
            u8 objectiveTwoDone : 1; \
            u8 objectiveOneDone : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF alarmBox; \
    REF chandelier; \
    REF sceneTwoCutSequence; \
    REF actionReceiver; \
    REF lightRig; \
    REF objectiveOneTarget; \
    REF objectiveTwoTarget; \
    REF chandelierGeom;

typedef struct {
    M03_M03_LEVELCONTROL_VARIABLES
} M03_M03_Levelcontrol_Variables;
typedef char check_m03_m03_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Levelcontrol_Variables) == 0x28) ? 1 : -1];

#endif
