#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PISS_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PISS_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_PISS_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 pissFlags; \
        struct { \
            u8 inUse : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 repeatCount;

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_PISS_VARIABLES
} Alllevels_Useable_Useable_Piss_Variables;
typedef char check_alllevels_useable_useable_piss_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Piss_Variables) == 0x8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    REF selfRef;
} Alllevels_Useable_Useable_Piss_F0_Frame;
typedef char check_alllevels_useable_useable_piss_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Piss_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 turnFlags;
    u8 unknown19[3];
    s32 loopCount;
    REF leftItem;
    REF rightItem;
    REF actorGeom;
    REF civStateRef;
    REF selfRef;
} Alllevels_Useable_Useable_Piss_F6_Frame;
typedef char check_alllevels_useable_useable_piss_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Piss_F6_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    REF selfRef;
} Alllevels_Useable_Useable_Piss_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_piss_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Piss_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 turnFlags;
    u8 unknown19[3];
    s32 loopCount;
    REF leftItem;
    REF rightItem;
    REF actorGeom;
    REF civStateRef;
    REF selfRef;
} Alllevels_Useable_Useable_Piss_UseObject_Frame;
typedef char check_alllevels_useable_useable_piss_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Piss_UseObject_Frame) == 0x34) ? 1 : -1];

#endif
