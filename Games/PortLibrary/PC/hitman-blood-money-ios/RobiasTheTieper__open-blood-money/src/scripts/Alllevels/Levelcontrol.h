#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_LEVELCONTROL_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_LEVELCONTROL_H

#include "openblood/decompiled.h"

#define ALLLEVELS_LEVELCONTROL_VARIABLES \
    s32 debugLine;

typedef struct {
    ALLLEVELS_LEVELCONTROL_VARIABLES
} Alllevels_Levelcontrol_Variables;
typedef char check_alllevels_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Levelcontrol_Variables) == 0x4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const char *reason;
} Alllevels_Levelcontrol_MissionFailed_Frame;
typedef char check_alllevels_levelcontrol_missionfailed_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Levelcontrol_MissionFailed_Frame) == 0x18) ? 1 : -1];

#endif
