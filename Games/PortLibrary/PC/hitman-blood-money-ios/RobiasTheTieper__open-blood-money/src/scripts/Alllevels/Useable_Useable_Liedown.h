#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_LIEDOWN_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_LIEDOWN_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_LIEDOWN_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 liedownFlags; \
        struct { \
            u8 fromLeft : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 sleepSeconds;

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_LIEDOWN_VARIABLES
} Alllevels_Useable_Useable_Liedown_Variables;
typedef char check_alllevels_useable_useable_liedown_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Liedown_Variables) == 0x8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
} Alllevels_Useable_Useable_Liedown_F6_Frame;
typedef char check_alllevels_useable_useable_liedown_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Liedown_F6_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
} Alllevels_Useable_Useable_Liedown_UseObject_Frame;
typedef char check_alllevels_useable_useable_liedown_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Liedown_UseObject_Frame) == 0x18) ? 1 : -1];

#endif
