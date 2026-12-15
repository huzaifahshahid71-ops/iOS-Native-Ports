#ifndef OPENBLOOD_SCRIPTS_M12_M12_LEVELCONTROL_H
#define OPENBLOOD_SCRIPTS_M12_M12_LEVELCONTROL_H

#include "Alllevels/Levelcontrol.h"

#define M12_M12_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        s32 levelFlags; \
        struct { \
            u8 firstTargetKilled : 1; \
            u8 flag4_1 : 1; \
            u8 secondTargetKilled : 1; \
            u8 doorLocked : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF firstActionMarker; \
    REF firstTarget; \
    REF civilianRef; \
    s32 requiredSuit; \
    REF object1; \
    REF bombListener; \
    s32 secondTarget; \
    REF importedRef24; \
    REF itemPlacedListener; \
    REF secondActionMarker; \
    REF lockedDoor; \
    REF thirdActionMarker; \
    REF importedRef38; \
    REF fourthActionMarker; \
    s16 unknown40; \
    u8 unknown42[2];

typedef struct {
    M12_M12_LEVELCONTROL_VARIABLES
} M12_M12_Levelcontrol_Variables;
typedef char check_m12_m12_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Levelcontrol_Variables) == 0x44) ? 1 : -1];

#endif
