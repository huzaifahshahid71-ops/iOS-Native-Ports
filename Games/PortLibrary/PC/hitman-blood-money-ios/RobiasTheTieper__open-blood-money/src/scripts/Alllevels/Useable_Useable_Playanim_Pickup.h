#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PLAYANIM_PICKUP_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PLAYANIM_PICKUP_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_PLAYANIM_PICKUP_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 pickupFlags; \
        struct { \
            u8 inUse : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 firstRepeats; \
    s32 secondRepeats; \
    s32 thirdRepeats; \
    REF item; \
    REF destination; \
    const char *firstPath; \
    const char *secondPath; \
    const char *thirdPath; \
    anim firstClip; \
    anim secondClip; \
    anim thirdClip; \
    u8 unknown2A[2];

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_PLAYANIM_PICKUP_VARIABLES
} Alllevels_Useable_Useable_Playanim_Pickup_Variables;
typedef char check_alllevels_useable_useable_playanim_pickup_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_Pickup_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Playanim_Pickup_F0_Frame;
typedef char check_alllevels_useable_useable_playanim_pickup_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_Pickup_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 outcomes;
    u8 unknown19[3];
    s32 repeatIndex;
    REF usePoint;
} Alllevels_Useable_Useable_Playanim_Pickup_F6_Frame;
typedef char check_alllevels_useable_useable_playanim_pickup_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_Pickup_F6_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_playanim_pickup_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 outcomes;
    u8 unknown19[3];
    s32 repeatIndex;
    REF usePoint;
} Alllevels_Useable_Useable_Playanim_Pickup_UseObject_Frame;
typedef char check_alllevels_useable_useable_playanim_pickup_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_Pickup_UseObject_Frame) == 0x24) ? 1 : -1];

#endif
