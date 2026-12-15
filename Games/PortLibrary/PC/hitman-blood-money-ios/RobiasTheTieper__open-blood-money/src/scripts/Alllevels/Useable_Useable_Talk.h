#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_TALK_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_TALK_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_TALK_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 inUse : 1; \
            u8 primaryReady : 1; \
            u8 secondaryReady : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 pauseDuration; \
    REF primaryActor; \
    REF secondaryActor; \
    const char *prefix; \
    const char *speakerPostfix; \
    const char *partnerPostfix; \
    REF talkMarker;

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_TALK_VARIABLES
} Alllevels_Useable_Useable_Talk_Variables;
typedef char check_alllevels_useable_useable_talk_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Talk_Variables) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    REF usePoint;
} Alllevels_Useable_Useable_Talk_F0_Frame;
typedef char check_alllevels_useable_useable_talk_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Talk_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[48];
} Alllevels_Useable_Useable_Talk_F4_Frame;
typedef char check_alllevels_useable_useable_talk_f4_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Talk_F4_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 results;
    u8 unknown19[3];
    f32 pauseUntil;
    REF primaryScript;
    u8 unknown24[4];
    REF usePoint;
} Alllevels_Useable_Useable_Talk_F6_Frame;
typedef char check_alllevels_useable_useable_talk_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Talk_F6_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_GETUSEABLEOBJECT_ARGUMENTS
} Alllevels_Useable_Useable_Talk_GetUseableObject_Frame;
typedef char check_alllevels_useable_useable_talk_getuseableobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Talk_GetUseableObject_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    REF usePoint;
} Alllevels_Useable_Useable_Talk_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_talk_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Talk_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 results;
    u8 unknown19[3];
    f32 pauseUntil;
    REF primaryScript;
    u8 unknown24[4];
    REF usePoint;
} Alllevels_Useable_Useable_Talk_UseObject_Frame;
typedef char check_alllevels_useable_useable_talk_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Talk_UseObject_Frame) == 0x2c) ? 1 : -1];

#endif
