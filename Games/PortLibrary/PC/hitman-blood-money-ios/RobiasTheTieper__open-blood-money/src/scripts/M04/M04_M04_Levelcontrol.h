#ifndef OPENBLOOD_SCRIPTS_M04_M04_LEVELCONTROL_H
#define OPENBLOOD_SCRIPTS_M04_M04_LEVELCONTROL_H

#include "Alllevels/Levelcontrol.h"

#define M04_M04_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    s32 patient;

typedef struct {
    M04_M04_LEVELCONTROL_VARIABLES
} M04_M04_Levelcontrol_Variables;
typedef char check_m04_m04_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Levelcontrol_Variables) == 0x8) ? 1 : -1];

#endif
