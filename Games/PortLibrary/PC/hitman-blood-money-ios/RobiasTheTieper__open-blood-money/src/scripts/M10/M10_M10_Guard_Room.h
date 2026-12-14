#ifndef OPENBLOOD_SCRIPTS_M10_M10_GUARD_ROOM_H
#define OPENBLOOD_SCRIPTS_M10_M10_GUARD_ROOM_H

#include "M10_M10_Guard.h"
#include "Alllevels/Guard.h"

#define M10_M10_GUARD_ROOM_VARIABLES \
    M10_M10_GUARD_VARIABLES \
    union { \
        u32 flags2E0; \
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
    M10_M10_GUARD_ROOM_VARIABLES
} M10_M10_Guard_Room_Variables;
typedef char check_m10_m10_guard_room_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Room_Variables) == 0x2fc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 insideArea;
    u8 unknown15[3];
    REF object;
    REF currentRoom;
    u8 unknown20[12];
} M10_M10_Guard_Room_IsObjectInArea_Frame;
typedef char check_m10_m10_guard_room_isobjectinarea_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Room_IsObjectInArea_Frame) == 0x2c) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M10_M10_Guard_Room_StateVariables;

#endif
