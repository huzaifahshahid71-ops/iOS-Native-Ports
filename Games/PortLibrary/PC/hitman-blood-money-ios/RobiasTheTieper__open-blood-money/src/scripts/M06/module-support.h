#ifndef OPENBLOOD_SCRIPTS_M06_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M06_MODULE_SUPPORT_H

#include "openblood/decompiled.h"
#include "Alllevels/Perceptionconverter.h"

typedef struct {
    LocalVarEntry header;
    REF damageSource;
    eInterestlevel interest;
    ScriptPerception perception;
} SendDamagePerception_Frame;
typedef char check_senddamageperception_frame[(sizeof(void *) != 4 || sizeof(SendDamagePerception_Frame) == 0x44) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    s32 alertLevel;
} M06_SetAlertLevel_Frame;
typedef char check_m06_setalertlevel_frame[(sizeof(void *) != 4 || sizeof(M06_SetAlertLevel_Frame) == 0x18) ? 1 : -1];

#endif
