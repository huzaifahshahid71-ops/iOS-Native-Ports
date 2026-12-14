#ifndef OPENBLOOD_SCRIPTS_M11_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M11_MODULE_SUPPORT_H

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
    union {
        u32 initDirPos;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 path;
    s32 endX;
    s32 endY;
    s32 endZ;
} M11_SetCarPathAndDriveToPathEnd_Frame;
typedef char check_m11_setcarpathanddrivetopathend_frame[(sizeof(void *) != 4 || sizeof(M11_SetCarPathAndDriveToPathEnd_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 multiplier;
} M11_SetCarSpeedMultiplier_Frame;
typedef char check_m11_setcarspeedmultiplier_frame[(sizeof(void *) != 4 || sizeof(M11_SetCarSpeedMultiplier_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 dialogueMode;
} M11_SetDialogueMode_Frame;
typedef char check_m11_setdialoguemode_frame[(sizeof(void *) != 4 || sizeof(M11_SetDialogueMode_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 movementVisible;
    u8 unknown15[3];
} M11_IsMovementVisible_Frame;
typedef char check_m11_ismovementvisible_frame[(sizeof(void *) != 4 || sizeof(M11_IsMovementVisible_Frame) == 0x18) ? 1 : -1];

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
    f32 randomRoll;
    SC_POINTER_TYPED_WORD(void *)moveResult;
} M11_RunBartenderRoutine_Frame;
typedef char check_m11_runbartenderroutine_frame[(sizeof(void *) != 4 || sizeof(M11_RunBartenderRoutine_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 savedPathStatus;
    const FUNCTIONCONTROLLER *followUpController;
} M11_RunFollowUpAfterMove_Frame;
typedef char check_m11_runfollowupaftermove_frame[(sizeof(void *) != 4 || sizeof(M11_RunFollowUpAfterMove_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 levelControlState;
} M11_WalkToViewingSpotWhenLevelControlAllows_Frame;
typedef char check_m11_walktoviewingspotwhenlevelcontrolallows_frame[(sizeof(void *) != 4 || sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame) == 0x18) ? 1 : -1];

#endif
