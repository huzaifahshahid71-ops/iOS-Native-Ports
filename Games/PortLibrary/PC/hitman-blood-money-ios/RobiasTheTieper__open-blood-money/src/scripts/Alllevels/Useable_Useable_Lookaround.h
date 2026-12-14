#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_LOOKAROUND_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_LOOKAROUND_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_LOOKAROUND_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 lookaroundFlags; \
        struct { \
            u8 turnToUseable : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 repeatCount;

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_LOOKAROUND_VARIABLES
} Alllevels_Useable_Useable_Lookaround_Variables;
typedef char check_alllevels_useable_useable_lookaround_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Lookaround_Variables) == 0x8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 turnResults;
    u8 unknown19[3];
    s32 repeats;
    s32 useResult;
} Alllevels_Useable_Useable_Lookaround_F6_Frame;
typedef char check_alllevels_useable_useable_lookaround_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Lookaround_F6_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 turnResults;
    u8 unknown19[3];
    s32 repeats;
    s32 useResult;
} Alllevels_Useable_Useable_Lookaround_UseObject_Frame;
typedef char check_alllevels_useable_useable_lookaround_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Lookaround_UseObject_Frame) == 0x24) ? 1 : -1];

#endif
