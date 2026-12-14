#ifndef OPENBLOOD_SCRIPTS_M12_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M12_MODULE_SUPPORT_H

#include "openblood/decompiled.h"
#include "Alllevels/Perceptionconverter.h"

typedef struct {
    LocalVarEntry header;
    uptr refObject;
} M12_LookAtTarget_Frame;
typedef char check_m12_lookattarget_frame[(sizeof(void *) != 4 || sizeof(M12_LookAtTarget_Frame) == 0x18) ? 1 : -1];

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
} M12_SetDialogueMode_Frame;
typedef char check_m12_setdialoguemode_frame[(sizeof(void *) != 4 || sizeof(M12_SetDialogueMode_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
} M12_SetRequestedTarget_Frame;
typedef char check_m12_setrequestedtarget_frame[(sizeof(void *) != 4 || sizeof(M12_SetRequestedTarget_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isBelowLimit;
    u8 unknown15[3];
    u32 perceptionValue;
    u8 unknown1C[36];
} M12_IsPerceptionBelowLimit_Frame;
typedef char check_m12_isperceptionbelowlimit_frame[(sizeof(void *) != 4 || sizeof(M12_IsPerceptionBelowLimit_Frame) == 0x40) ? 1 : -1];


#endif
