#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_AMBIENTUB_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_AMBIENTUB_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_AMBIENTUB_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u16 ambientFlags; \
        struct { \
            u16 faceUsepoint : 1; \
            u16 : 15; \
        }; \
    }; \
    u16 ambientFlagsPad;

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_AMBIENTUB_VARIABLES
} Alllevels_Useable_Useable_Ambientub_Variables;
typedef char check_alllevels_useable_useable_ambientub_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Ambientub_Variables) == 0x4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 turnRes : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 roll;
    s32 moveRes;
} Alllevels_Useable_Useable_Ambientub_F6_Frame;
typedef char check_alllevels_useable_useable_ambientub_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Ambientub_F6_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 turnRes : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 roll;
    s32 moveRes;
} Alllevels_Useable_Useable_Ambientub_UseObject_Frame;
typedef char check_alllevels_useable_useable_ambientub_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Ambientub_UseObject_Frame) == 0x24) ? 1 : -1];

#endif
