#ifndef OPENBLOOD_SCRIPTS_M09_M09_M09_PIERSHOOTER_H
#define OPENBLOOD_SCRIPTS_M09_M09_M09_PIERSHOOTER_H

#include "openblood/decompiled.h"

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 pickedUp : 1;
            u8 : 7;
            u8 isRegularDrink : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
        struct {
            u8 pickedUpByte;
            u8 drinkAnimByte;
            u8 frameFlagsPad2;
            u8 frameFlagsPad3;
        };
    };
    REF item;
    union {
        u32 extraFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
    u16 clip;
    u8 unknown26[2];
} M09_M09_Piershooter_PickUpDrink_Frame;
typedef char check_m09_m09_piershooter_pickupdrink_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Piershooter_PickUpDrink_Frame) == 0x28) ? 1 : -1];

#endif
