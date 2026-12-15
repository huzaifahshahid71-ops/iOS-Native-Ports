#ifndef OPENBLOOD_SCRIPTS_M09_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M09_MODULE_SUPPORT_H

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
    u8 beforeTarget[SC_MEMBER_OFFSET(ScriptSendPerceptionFrame, level)];
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)target;
} M09_SendPerception_TargetWord;

typedef struct {
    LocalVarEntry header;
    s32 alertLevel;
} M09_SetAlertLevel_Frame;
typedef char check_m09_setalertlevel_frame[(sizeof(void *) != 4 || sizeof(M09_SetAlertLevel_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M09_AbortWeddingCeremony_Frame;
typedef char check_m09_abortweddingceremony_frame[(sizeof(void *) != 4 || sizeof(M09_AbortWeddingCeremony_Frame) == 0x1c) ? 1 : -1];

#endif
