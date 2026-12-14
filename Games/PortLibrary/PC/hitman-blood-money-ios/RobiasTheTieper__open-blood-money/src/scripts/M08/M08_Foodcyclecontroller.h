#ifndef OPENBLOOD_SCRIPTS_M08_FOODCYCLECONTROLLER_H
#define OPENBLOOD_SCRIPTS_M08_FOODCYCLECONTROLLER_H

#include "openblood/decompiled.h"

#define M08_FOODCYCLECONTROLLER_VARIABLES \
    union { \
        s32 controllerFlags; \
        struct { \
            u8 firstPickupEnabled : 1; \
            u8 secondPickupEnabled : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 firstPickupKey; \
    REF firstTray; \
    REF firstItem; \
    s32 secondPickupKey; \
    REF secondTray; \
    REF secondItem; \
    s32 trackedItem; \
    REF importedRef20; \
    REF objectList; \
    REF itemList;

typedef struct {
    M08_FOODCYCLECONTROLLER_VARIABLES
} M08_Foodcyclecontroller_Variables;
typedef char check_m08_foodcyclecontroller_variables[(sizeof(void *) != 4 || sizeof(M08_Foodcyclecontroller_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pickupKey;
} M08_Foodcyclecontroller_EnablePickupForKey_Frame;
typedef char check_m08_foodcyclecontroller_enablepickupforkey_frame[(sizeof(void *) != 4 || sizeof(M08_Foodcyclecontroller_EnablePickupForKey_Frame) == 0x18) ? 1 : -1];

#endif
