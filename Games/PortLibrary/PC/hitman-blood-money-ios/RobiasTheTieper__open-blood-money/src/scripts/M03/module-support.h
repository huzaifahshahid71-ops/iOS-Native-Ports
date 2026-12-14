#ifndef OPENBLOOD_SCRIPTS_M03_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M03_MODULE_SUPPORT_H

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
} M03_SetAlertLevel_Frame;
typedef char check_m03_setalertlevel_frame[(sizeof(void *) != 4 || sizeof(M03_SetAlertLevel_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 savedPathStatus;
    const FUNCTIONCONTROLLER *calledFunction;
} M03_CallFollowUpFunction_Frame;
typedef char check_m03_callfollowupfunction_frame[(sizeof(void *) != 4 || sizeof(M03_CallFollowUpFunction_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    f32 rawHeight;
    f32 clampedHeight;
    u8 unknown28[4];
    f32 y;
    u8 unknown30[8];
    f32 y2;
    u8 unknown3C[4];
} M03_PutDownItemAtDropPoint_Frame;
typedef char check_m03_putdownitematdroppoint_frame[(sizeof(void *) != 4 || sizeof(M03_PutDownItemAtDropPoint_Frame) == 0x40) ? 1 : -1];

#endif
