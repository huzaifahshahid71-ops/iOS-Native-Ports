#ifndef OPENBLOOD_SCRIPTS_M10_M10_LEVELCONTROL_H
#define OPENBLOOD_SCRIPTS_M10_M10_LEVELCONTROL_H

#include "Alllevels/Levelcontrol.h"

#define M10_M10_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        s32 levelFlags; \
        struct { \
            u8 afrikaanerKilled : 1; \
            u8 flag4_1 : 1; \
            u8 carPathFinished : 1; \
            u8 insideCheckArea : 1; \
            u8 wearingSuitInListB : 1; \
            u8 wearingMatchingOrListSuit : 1; \
            u8 wearingSuitInListA : 1; \
            u8 wearingMatchingSuit : 1; \
            u8 wearingSuitInListC : 1; \
            u8 passengerArrived : 1; \
            u8 scientistKilled : 1; \
            u8 sheikKilled : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 delay; \
    REF eventBox; \
    s32 firstTriggerArea; \
    REF importedRef14; \
    s32 secondTriggerArea; \
    REF importedRef1C; \
    REF importedRef20; \
    REF importedRef24; \
    REF firstCar; \
    REF secondCar; \
    REF thirdCar; \
    s32 firstPath; \
    s32 secondPath; \
    REF target; \
    u32 levelcontrol; \
    s32 matchingSuit; \
    REF activateTarget; \
    ZSC_EVENT event; \
    REF sheikArrivalTarget; \
    REF suitListB; \
    REF recipientList; \
    REF matchingSuitList; \
    REF hiddenObject; \
    REF suitListA; \
    REF secondTarget; \
    REF importedRef70; \
    REF importedRef74; \
    REF firstTarget; \
    REF importedRef7C; \
    REF importedRef80; \
    REF importedRef84; \
    REF importedRef88; \
    REF suitListC; \
    REF firstBodyguard; \
    REF secondBodyguard; \
    REF deactivatedObject;

typedef struct {
    M10_M10_LEVELCONTROL_VARIABLES
} M10_M10_Levelcontrol_Variables;
typedef char check_m10_m10_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Levelcontrol_Variables) == 0x9c) ? 1 : -1];

#endif
