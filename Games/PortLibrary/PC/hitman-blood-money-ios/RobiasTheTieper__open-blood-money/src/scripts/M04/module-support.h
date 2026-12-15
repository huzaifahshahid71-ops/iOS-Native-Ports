#ifndef OPENBLOOD_SCRIPTS_M04_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M04_MODULE_SUPPORT_H

#include "openblood/decompiled.h"
#include "Alllevels/Perceptionconverter.h"

typedef struct {
    LocalVarEntry header;
    s8 notUsingElevator;
    u8 unknown15[3];
    s32 moveState;
    f32 speed;
    eMoveSet moveSet;
    v3 targetPosition;
    s32 result;
} M04_MoveToPositionUnlessUsingElevator_Frame;
typedef char check_m04_movetopositionunlessusingelevator_frame[(sizeof(void *) != 4 || sizeof(M04_MoveToPositionUnlessUsingElevator_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 allowed;
    s32 mode;
    u16 clip;
    u8 unknown1E[2];
} M04_PlayAnimationIfAllowed_Frame;
typedef char check_m04_playanimationifallowed_frame[(sizeof(void *) != 4 || sizeof(M04_PlayAnimationIfAllowed_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 mode;
    f32 end;
    f32 land;
    f32 speed;
    f32 start;
    u16 clip;
    u8 unknown2A[2];
    v3 direction;
    v3 position;
} M04_PlayInterpolatedAnimation_Frame;
typedef char check_m04_playinterpolatedanimation_frame[(sizeof(void *) != 4 || sizeof(M04_PlayInterpolatedAnimation_Frame) == 0x44) ? 1 : -1];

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
} M04_SetAlertLevel_Frame;
typedef char check_m04_setalertlevel_frame[(sizeof(void *) != 4 || sizeof(M04_SetAlertLevel_Frame) == 0x18) ? 1 : -1];


#endif
