#ifndef OPENBLOOD_SCRIPTS_M02_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M02_MODULE_SUPPORT_H

#include "openblood/decompiled.h"
#include "Alllevels/Perceptionconverter.h"

typedef struct {
    LocalVarEntry header;
    s32 result;
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    uptr target;
    const FUNCTIONCONTROLLER *followCallback;
    union {
        u32 optionFlags;
        struct {
            u8 flag24_0 : 1;
            u8 flag24_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 moveResult;
    s32 fallbackResult;
    s32 finalResult;
} M02_MoveToTarget_Frame;
typedef char check_m02_movetotarget_frame[(sizeof(void *) != 4 || sizeof(M02_MoveToTarget_Frame) == 0x34) ? 1 : -1];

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
} M02_SetAlertLevel_Frame;
typedef char check_m02_setalertlevel_frame[(sizeof(void *) != 4 || sizeof(M02_SetAlertLevel_Frame) == 0x18) ? 1 : -1];


#endif
