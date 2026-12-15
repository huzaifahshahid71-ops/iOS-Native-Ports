#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PLAYUBANIM_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PLAYUBANIM_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_PLAYUBANIM_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 playubanimFlags; \
        struct { \
            u8 fullBody : 1; \
            u8 isReserved : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 repeat0; \
    s32 repeat1; \
    s32 repeat2; \
    REF pullGunFlag; \
    const char *animName0; \
    const char *animName1; \
    const char *animName2; \
    anim anim0; \
    anim anim1; \
    anim anim2; \
    u8 unknown26[2];

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_PLAYUBANIM_VARIABLES
} Alllevels_Useable_Useable_Playubanim_Variables;
typedef char check_alllevels_useable_useable_playubanim_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playubanim_Variables) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    REF selfRef;
} Alllevels_Useable_Useable_Playubanim_F0_Frame;
typedef char check_alllevels_useable_useable_playubanim_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playubanim_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 flags;
    u8 unknown19[3];
    s32 loopCount;
    REF selfRef;
} Alllevels_Useable_Useable_Playubanim_F6_Frame;
typedef char check_alllevels_useable_useable_playubanim_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playubanim_F6_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    REF selfRef;
} Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_playubanim_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 flags;
    u8 unknown19[3];
    s32 loopCount;
    REF selfRef;
} Alllevels_Useable_Useable_Playubanim_UseObject_Frame;
typedef char check_alllevels_useable_useable_playubanim_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playubanim_UseObject_Frame) == 0x24) ? 1 : -1];

#endif
