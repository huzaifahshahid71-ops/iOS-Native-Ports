#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_WAIT_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_WAIT_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_WAIT_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 waitFlags; \
        struct { \
            u8 inUse : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 animChance0; \
    f32 animChance1; \
    f32 animChance2; \
    f32 waitDuration; \
    const char *animName0; \
    const char *animName1; \
    const char *animName2; \
    anim anim0; \
    anim anim1; \
    anim anim2; \
    u8 unknown26[2];

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_WAIT_VARIABLES
} Alllevels_Useable_Useable_Wait_Variables;
typedef char check_alllevels_useable_useable_wait_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Wait_Variables) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    REF selfRef;
} Alllevels_Useable_Useable_Wait_F0_Frame;
typedef char check_alllevels_useable_useable_wait_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Wait_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F1_ARGUMENTS
    u8 unknown18[4];
} Alllevels_Useable_Useable_Wait_F1_Frame;
typedef char check_alllevels_useable_useable_wait_f1_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Wait_F1_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F2_ARGUMENTS
} Alllevels_Useable_Useable_Wait_F2_Frame;
typedef char check_alllevels_useable_useable_wait_f2_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Wait_F2_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 flags;
    u8 unknown19[3];
    f32 endTime;
    f32 roll;
    REF selfRef;
} Alllevels_Useable_Useable_Wait_F6_Frame;
typedef char check_alllevels_useable_useable_wait_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Wait_F6_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_ISRESERVED_ARGUMENTS
} Alllevels_Useable_Useable_Wait_IsReserved_Frame;
typedef char check_alllevels_useable_useable_wait_isreserved_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Wait_IsReserved_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_RELEASEUSEPOINT_ARGUMENTS
    REF selfRef;
} Alllevels_Useable_Useable_Wait_ReleaseUsePoint_Frame;
typedef char check_alllevels_useable_useable_wait_releaseusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Wait_ReleaseUsePoint_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    REF selfRef;
} Alllevels_Useable_Useable_Wait_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_wait_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Wait_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 flags;
    u8 unknown19[3];
    f32 endTime;
    f32 roll;
    REF selfRef;
} Alllevels_Useable_Useable_Wait_UseObject_Frame;
typedef char check_alllevels_useable_useable_wait_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Wait_UseObject_Frame) == 0x28) ? 1 : -1];

#endif
