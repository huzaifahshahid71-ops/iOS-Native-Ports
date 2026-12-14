#ifndef OPENBLOOD_SCRIPTS_M10_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M10_MODULE_SUPPORT_H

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
    s32 dialogueMode;
} M10_SetDialogueMode_Frame;
typedef char check_m10_setdialoguemode_frame[(sizeof(void *) != 4 || sizeof(M10_SetDialogueMode_Frame) == 0x18) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} M10_SetRandomMood_Frame;
typedef char check_m10_setrandommood_frame[(sizeof(void *) != 4 || sizeof(M10_SetRandomMood_Frame) == 0x18) ? 1 : -1];

#endif
