#ifndef OPENBLOOD_SCRIPTS_M00_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M00_MODULE_SUPPORT_H

#include "openblood/decompiled.h"
#include "Alllevels/Perceptionconverter.h"

typedef struct {
    LocalVarEntry header;
    s8 pickedUp;
    u8 unknown15[3];
    u32 targetObject;
    union {
        u32 extraFlags;
        struct {
            u8 playedDefault : 1;
            u8 playedLow : 1;
            u8 playedMedium : 1;
            u8 playedHigh : 1;
            u8 playedResult : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 heightDifference;
    f32 clampedHeight;
    v3 actorPosition;
    v3 objectPosition;
} M00_PlayInteractionAnimationByHeight_Frame;
typedef char check_m00_playinteractionanimationbyheight_frame[(sizeof(void *) != 4 || sizeof(M00_PlayInteractionAnimationByHeight_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF damageSource;
    eInterestlevel interest;
    ScriptPerception perception;
} SendDamagePerception_Frame;
typedef char check_senddamageperception_frame[(sizeof(void *) != 4 || sizeof(SendDamagePerception_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechContext;
} M00_SetSpeechContext_Frame;
typedef char check_m00_setspeechcontext_frame[(sizeof(void *) != 4 || sizeof(M00_SetSpeechContext_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} M00_HasVisibleFlagsBit18_Frame;
typedef char check_m00_hasvisibleflagsbit18_frame[(sizeof(void *) != 4 || sizeof(M00_HasVisibleFlagsBit18_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 movementVisible;
    u8 unknown15[3];
} M00_IsMovementVisible_Frame;
typedef char check_m00_ismovementvisible_frame[(sizeof(void *) != 4 || sizeof(M00_IsMovementVisible_Frame) == 0x18) ? 1 : -1];


#endif
