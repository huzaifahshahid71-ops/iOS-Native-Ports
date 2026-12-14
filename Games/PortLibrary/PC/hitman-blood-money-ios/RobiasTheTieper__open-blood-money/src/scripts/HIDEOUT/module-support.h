#ifndef OPENBLOOD_SCRIPTS_HIDEOUT_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_HIDEOUT_MODULE_SUPPORT_H

#include "openblood/decompiled.h"
#include "Alllevels/Perceptionconverter.h"

typedef struct {
    LocalVarEntry header;
    u16 clip;
    u8 unknown16[2];
} HIDEOUT_PlayAnimationSegmentAndWait_Frame;
typedef char check_hideout_playanimationsegmentandwait_frame[(sizeof(void *) != 4 || sizeof(HIDEOUT_PlayAnimationSegmentAndWait_Frame) == 0x18) ? 1 : -1];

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
} HIDEOUT_SetSpeechContext_Frame;
typedef char check_hideout_setspeechcontext_frame[(sizeof(void *) != 4 || sizeof(HIDEOUT_SetSpeechContext_Frame) == 0x18) ? 1 : -1];


#endif
