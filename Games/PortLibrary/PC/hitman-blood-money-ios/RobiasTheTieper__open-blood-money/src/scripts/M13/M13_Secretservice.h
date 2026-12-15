#ifndef OPENBLOOD_SCRIPTS_M13_M13_SECRETSERVICE_H
#define OPENBLOOD_SCRIPTS_M13_M13_SECRETSERVICE_H

#include "openblood/decompiled.h"

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 staySeated : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 bodyPosition;
    s32 delaySeconds;
    REF chair;
    union {
        u32 optionFlags;
        struct {
            u8 maySit : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 prevBodyPos;
} M13_Secretservice_SitDown_Frame;
typedef char check_m13_secretservice_sitdown_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_SitDown_Frame) == 0x2c) ? 1 : -1];

#endif
