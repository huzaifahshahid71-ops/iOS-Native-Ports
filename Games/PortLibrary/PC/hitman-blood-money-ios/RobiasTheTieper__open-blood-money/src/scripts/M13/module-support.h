#ifndef OPENBLOOD_SCRIPTS_M13_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M13_MODULE_SUPPORT_H

#include "openblood/decompiled.h"
#include "Alllevels/Perceptionconverter.h"

typedef struct {
    LocalVarEntry header;
    s32 canPlay;
    s32 playbackMode;
    u16 clip;
    u8 unknown1E[2];
} M13_PlayAnimationIfPossible_Frame;
typedef char check_m13_playanimationifpossible_frame[(sizeof(void *) != 4 || sizeof(M13_PlayAnimationIfPossible_Frame) == 0x20) ? 1 : -1];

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
} M13_SetDialogueMode_Frame;
typedef char check_m13_setdialoguemode_frame[(sizeof(void *) != 4 || sizeof(M13_SetDialogueMode_Frame) == 0x18) ? 1 : -1];


#endif
