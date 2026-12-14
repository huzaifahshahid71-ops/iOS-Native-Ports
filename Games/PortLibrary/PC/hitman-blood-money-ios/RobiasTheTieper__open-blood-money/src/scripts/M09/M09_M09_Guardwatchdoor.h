#ifndef OPENBLOOD_SCRIPTS_M09_M09_GUARDWATCHDOOR_H
#define OPENBLOOD_SCRIPTS_M09_M09_GUARDWATCHDOOR_H

#include "M09_M09_Guard.h"
#include "Alllevels/Guard.h"

#define M09_M09_GUARDWATCHDOOR_VARIABLES \
    M09_M09_GUARD_VARIABLES \
    union { \
        u32 watchFlags; \
        struct { \
            u8 hitmanSeenInFirstArea : 1; \
            u8 hitmanSeenInSecondArea : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 watchArea; \
    s32 firstTriggerArea; \
    s32 secondTriggerArea; \
    u32 watchedDoor; \
    REF firstDoor; \
    REF secondDoor;

typedef struct {
    M09_M09_GUARDWATCHDOOR_VARIABLES
} M09_M09_Guardwatchdoor_Variables;
typedef char check_m09_m09_guardwatchdoor_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Guardwatchdoor_Variables) == 0x304) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F11_ARGUMENTS
    u32 inheritedResponse;
} M09_M09_Guardwatchdoor_F11_Frame;
typedef char check_m09_m09_guardwatchdoor_f11_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardwatchdoor_F11_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 doorstatus;
    u32 levelControlScript;
} M09_M09_Guardwatchdoor_WatchDoorState_run_Frame;
typedef char check_m09_m09_guardwatchdoor_watchdoorstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardwatchdoor_WatchDoorState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
    u32 inheritedResponse;
} M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_Frame;
typedef char check_m09_m09_guardwatchdoor_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_Frame) == 0x50) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M09_M09_Guardwatchdoor_StateVariables;

#endif
