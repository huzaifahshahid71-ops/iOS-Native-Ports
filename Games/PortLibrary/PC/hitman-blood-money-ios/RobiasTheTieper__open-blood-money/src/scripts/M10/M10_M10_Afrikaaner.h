#ifndef OPENBLOOD_SCRIPTS_M10_M10_AFRIKAANER_H
#define OPENBLOOD_SCRIPTS_M10_M10_AFRIKAANER_H

#include "openblood/decompiled.h"
#include "payloads.h"
#include "M10_M10_Armed_Room.h"
#include "Alllevels/Armed.h"
#include "module-support.h"

#define M10_M10_AFRIKAANER_VARIABLES \
    M10_M10_ARMED_ROOM_VARIABLES \
    union { \
        u32 scriptFlags; \
        struct { \
            u8 followSuitcaseRoute : 1; \
            u8 insideRouteArea : 1; \
            u8 flag2C0_2 : 1; \
            u8 sheikArrivalPending : 1; \
            u8 sheikArrived : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF importedRef2C4; \
    s32 checkInsideArea; \
    s32 cameraLookAt; \
    s32 cameraSubject; \
    REF placeTarget; \
    REF handItem; \
    REF handItemHolder; \
    REF importedRef2E0; \
    REF importedRef2E4; \
    REF yawnSpot; \
    REF waitingPoint; \
    REF importedRef2F0; \
    REF mirrorSpot; \
    REF suitcaseSpot; \
    REF routeStart; \
    REF routeEnd; \
    REF importedRef304; \
    REF restroom; \
    REF seatWaypoint; \
    REF target3; \
    const STATECONTROLLER *savedSearchState; \
    const STATECONTROLLER *savedInteractionState; \
    REF bartender; \
    REF drinkItem; \
    anim checkSuitcase; \
    anim getSuitcase; \
    anim lookInMirror; \
    anim shrug; \
    anim drinkChampagne; \
    anim yawn; \
    anim pickUpClip; \
    anim restroomStart; \
    anim restroomStop; \
    anim putDownClip; \
    anim putSuitcase; \
    u8 unknown33A[2]; \
    REF suitcase; \
    REF arrivalReceiver; \
    s32 propertySuitcase; \
    REF initialSuitcase;

typedef struct {
    M10_M10_AFRIKAANER_VARIABLES
} M10_M10_Afrikaaner_Variables;
typedef char check_m10_m10_afrikaaner_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Afrikaaner_Variables) == 0x34c) ? 1 : -1];

#endif
