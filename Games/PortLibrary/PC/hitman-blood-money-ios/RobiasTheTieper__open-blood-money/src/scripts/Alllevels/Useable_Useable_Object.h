#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_OBJECT_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_OBJECT_H

#include "openblood/decompiled.h"

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS \
    s8 result; \
    u8 unknown15[3]; \
    REF speaker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
} Alllevels_Useable_Useable_Object_F0_Frame;
typedef char check_alllevels_useable_useable_object_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_F0_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_F1_ARGUMENTS \
    s8 result; \
    u8 unknown15[3];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F1_ARGUMENTS
} Alllevels_Useable_Useable_Object_F1_Frame;
typedef char check_alllevels_useable_useable_object_f1_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_F1_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_F2_ARGUMENTS \
    s8 result; \
    u8 unknown15[3];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F2_ARGUMENTS
} Alllevels_Useable_Useable_Object_F2_Frame;
typedef char check_alllevels_useable_useable_object_f2_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_F2_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} Alllevels_Useable_Useable_Object_F5_Frame;
typedef char check_alllevels_useable_useable_object_f5_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_F5_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS \
    REF actor;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
} Alllevels_Useable_Useable_Object_F6_Frame;
typedef char check_alllevels_useable_useable_object_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_F6_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_GETUSEABLEOBJECT_ARGUMENTS \
    REF destination; \
    REF speaker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_GETUSEABLEOBJECT_ARGUMENTS
} Alllevels_Useable_Useable_Object_GetUseableObject_Frame;
typedef char check_alllevels_useable_useable_object_getuseableobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_GetUseableObject_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_ISRESERVED_ARGUMENTS \
    s8 result; \
    u8 unknown15[3];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_ISRESERVED_ARGUMENTS
} Alllevels_Useable_Useable_Object_IsReserved_Frame;
typedef char check_alllevels_useable_useable_object_isreserved_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_IsReserved_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_RELEASEUSEPOINT_ARGUMENTS \
    s8 result; \
    u8 unknown15[3];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_RELEASEUSEPOINT_ARGUMENTS
} Alllevels_Useable_Useable_Object_ReleaseUsePoint_Frame;
typedef char check_alllevels_useable_useable_object_releaseusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_ReleaseUsePoint_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS \
    s8 result; \
    u8 unknown15[3]; \
    REF speaker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
} Alllevels_Useable_Useable_Object_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_object_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_TryReserveUsePoint_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS \
    REF actor;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
} Alllevels_Useable_Useable_Object_UseObject_Frame;
typedef char check_alllevels_useable_useable_object_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Object_UseObject_Frame) == 0x18) ? 1 : -1];

#endif
