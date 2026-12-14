#ifndef OPENBLOOD_SCRIPTS_M10_M10_ARMED_ROOM_H
#define OPENBLOOD_SCRIPTS_M10_M10_ARMED_ROOM_H

#include "M10_M10_Armed.h"
#include "Alllevels/Armed.h"

#define M10_M10_ARMED_ROOM_VARIABLES \
    M10_M10_ARMED_VARIABLES \
    union { \
        u32 flags2A4; \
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
    M10_M10_ARMED_ROOM_VARIABLES
} M10_M10_Armed_Room_Variables;
typedef char check_m10_m10_armed_room_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Armed_Room_Variables) == 0x2c0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 isInArea;
        struct {
            u8 insideArea : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF currentRoom;
    u8 unknown20[12];
} M10_M10_Armed_Room_IsObjectInArea_Frame;
typedef char check_m10_m10_armed_room_isobjectinarea_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Armed_Room_IsObjectInArea_Frame) == 0x2c) ? 1 : -1];

typedef Alllevels_Armed_StateVariables M10_M10_Armed_Room_StateVariables;

#endif
