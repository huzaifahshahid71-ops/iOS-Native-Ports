#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_WAYPOINTNOTIFY_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_WAYPOINTNOTIFY_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_WAYPOINTNOTIFY_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    s32 notifyCode;

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_WAYPOINTNOTIFY_VARIABLES
} Alllevels_Useable_Useable_Waypointnotify_Variables;
typedef char check_alllevels_useable_useable_waypointnotify_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Waypointnotify_Variables) == 0x4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
} Alllevels_Useable_Useable_Waypointnotify_F0_Frame;
typedef char check_alllevels_useable_useable_waypointnotify_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Waypointnotify_F0_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    REF actorGeom;
} Alllevels_Useable_Useable_Waypointnotify_F6_Frame;
typedef char check_alllevels_useable_useable_waypointnotify_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Waypointnotify_F6_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
} Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_waypointnotify_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    REF actorGeom;
} Alllevels_Useable_Useable_Waypointnotify_UseObject_Frame;
typedef char check_alllevels_useable_useable_waypointnotify_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Waypointnotify_UseObject_Frame) == 0x1c) ? 1 : -1];

#endif
