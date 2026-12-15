#ifndef OPENBLOOD_SCRIPTS_M10_M10_SCIENTIST_VARIABLES_H
#define OPENBLOOD_SCRIPTS_M10_M10_SCIENTIST_VARIABLES_H

/* The script's variables alone, with only shared headers, so that code every level
   compiles can use them (the port's script patches, docs/development/port/native-scripts.md). */

#include "M10_M10_Civilian_Room_Variables.h"

#define M10_M10_SCIENTIST_VARIABLES \
    M10_M10_CIVILIAN_ROOM_VARIABLES \
    union { \
        s32 scientistFlags; \
        struct { \
            u8 : 1; \
            u8 passengerArrivalSent : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 rejection; \
    s32 lookAt; \
    REF bombCameraLookAt; \
    REF bombCameraSubject; \
    REF dropPos; \
    u32 passengerArrivalTarget; \
    REF suitcase; \
    REF notifyFirstBodyguardWaypoint; \
    REF releaseSecondBodyguardWaypoint; \
    REF arrivalWaypoint; \
    REF releaseFirstBodyguardWaypoint; \
    REF target3; \
    REF deskPos; \
    s32 suitcaseCheckWaypoint; \
    u32 levelControlScript; \
    REF phoneItem; \
    u16 checkSuitcaseAnim; \
    u16 playbackClip; \
    anim phonePutAwayAnim; \
    anim phoneTakeOutAnim; \
    anim phoneAnim; \
    anim pickUpClip; \
    anim putDownClip; \
    u16 putSuitcaseAnim; \
    REF activeSuitcase; \
    REF firstBodyguard; \
    REF secondBodyguard; \
    REF bodyguard; \
    s32 initialSuitcase; \
    REF realSuitcase;

typedef struct {
    M10_M10_SCIENTIST_VARIABLES
} M10_M10_Scientist_Variables;
typedef char check_m10_m10_scientist_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Scientist_Variables) == 0x31c) ? 1 : -1];

#endif
