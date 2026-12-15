#ifndef OPENBLOOD_SCRIPTS_M10_M10_CIVILIAN_ROOM_VARIABLES_H
#define OPENBLOOD_SCRIPTS_M10_M10_CIVILIAN_ROOM_VARIABLES_H

/* The script's variables alone, with only shared headers, so that code every level
   compiles can use them (the port's script patches, docs/development/port/native-scripts.md). */

#include "M10_M10_Civilian_Variables.h"

#define M10_M10_CIVILIAN_ROOM_VARIABLES \
    M10_M10_CIVILIAN_VARIABLES \
    union { \
        u32 flags294; \
        struct { \
            u8 openWhileLevelControlAllows : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF secondArea; \
    REF firstArea; \
    REF thirdRoom; \
    REF secondRoom; \
    REF firstRoom; \
    REF levelControl;

typedef struct {
    M10_M10_CIVILIAN_ROOM_VARIABLES
} M10_M10_Civilian_Room_Variables;
typedef char check_m10_m10_civilian_room_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Civilian_Room_Variables) == 0x2b0) ? 1 : -1];

#endif
