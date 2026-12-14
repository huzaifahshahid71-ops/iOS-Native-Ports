#ifndef OPENBLOOD_SCRIPTS_M10_M10_CIVILIAN_ROOM_H
#define OPENBLOOD_SCRIPTS_M10_M10_CIVILIAN_ROOM_H

#include "M10_M10_Civilian.h"
#include "M10_M10_Civilian_Room_Variables.h"
#include "Alllevels/Civilian.h"

typedef struct {
    LocalVarEntry header;
    s8 insideArea;
    u8 unknown15[3];
    REF object;
    REF currentRoom;
    u8 unknown20[12];
} M10_M10_Civilian_Room_IsObjectInArea_Frame;
typedef char check_m10_m10_civilian_room_isobjectinarea_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Civilian_Room_IsObjectInArea_Frame) == 0x2c) ? 1 : -1];

typedef Alllevels_Civilian_StateVariables M10_M10_Civilian_Room_StateVariables;

#endif
