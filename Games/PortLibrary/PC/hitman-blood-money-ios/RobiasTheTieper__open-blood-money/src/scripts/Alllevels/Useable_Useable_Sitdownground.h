#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_SITDOWNGROUND_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_SITDOWNGROUND_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_SITDOWNGROUND_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 sitdownGroundFlags; \
        struct { \
            u8 inUse : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 sitDuration;

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_SITDOWNGROUND_VARIABLES
} Alllevels_Useable_Useable_Sitdownground_Variables;
typedef char check_alllevels_useable_useable_sitdownground_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdownground_Variables) == 0x8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Sitdownground_F0_Frame;
typedef char check_alllevels_useable_useable_sitdownground_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdownground_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    REF lockedUsePoint;
} Alllevels_Useable_Useable_Sitdownground_F6_Frame;
typedef char check_alllevels_useable_useable_sitdownground_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdownground_F6_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_sitdownground_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    REF lockedUsePoint;
} Alllevels_Useable_Useable_Sitdownground_UseObject_Frame;
typedef char check_alllevels_useable_useable_sitdownground_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdownground_UseObject_Frame) == 0x1c) ? 1 : -1];

#endif
