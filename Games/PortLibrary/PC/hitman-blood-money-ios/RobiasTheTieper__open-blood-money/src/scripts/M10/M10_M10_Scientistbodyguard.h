#ifndef OPENBLOOD_SCRIPTS_M10_M10_SCIENTISTBODYGUARD_H
#define OPENBLOOD_SCRIPTS_M10_M10_SCIENTISTBODYGUARD_H

#include "M10_M10_Guard_Room.h"

#define M10_M10_SCIENTISTBODYGUARD_VARIABLES \
    M10_M10_GUARD_ROOM_VARIABLES \
    union { \
        u32 flags2FC; \
        struct { \
            u8 flag2FC_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF runWaypoint; \
    s32 item3; \
    REF propertyItem; \
    REF target3; \
    REF suitcaseCheckWaypoint; \
    REF courierWaypoint; \
    REF courierTarget; \
    sptr rememberedState; \
    anim checkSuitcaseAnim; \
    s16 animation; \
    anim pickUpClip; \
    anim putDownClip; \
    anim putSuitcaseAnim; \
    u8 unknown32A[2]; \
    REF item2; \
    REF formationLeader; \
    REF suitcaseCheckTarget; \
    REF courierReceiver;

typedef struct {
    M10_M10_SCIENTISTBODYGUARD_VARIABLES
} M10_M10_Scientistbodyguard_Variables;
typedef char check_m10_m10_scientistbodyguard_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Scientistbodyguard_Variables) == 0x33c) ? 1 : -1];

#endif
