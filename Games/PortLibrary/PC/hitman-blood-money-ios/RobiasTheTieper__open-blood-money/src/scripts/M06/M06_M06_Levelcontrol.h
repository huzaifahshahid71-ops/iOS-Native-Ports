#ifndef OPENBLOOD_SCRIPTS_M06_M06_LEVELCONTROL_H
#define OPENBLOOD_SCRIPTS_M06_M06_LEVELCONTROL_H

#include "Alllevels/Levelcontrol.h"

#define M06_M06_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 objective3TargetKilled : 1; \
            u8 objective2TargetKilled : 1; \
            u8 objective1TargetKilled : 1; \
            u8 moneyDelivered : 1; \
            u8 flag4_4 : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF objective2Target; \
    REF objective3Target; \
    REF objective1Target; \
    REF exitAction; \
    s32 guardSuit; \
    REF briefcasePickupTarget; \
    REF failTarget; \
    s32 result;

typedef struct {
    M06_M06_LEVELCONTROL_VARIABLES
} M06_M06_Levelcontrol_Variables;
typedef char check_m06_m06_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Levelcontrol_Variables) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
} M06_M06_Levelcontrol_IsMoneyDelivered_Frame;
typedef char check_m06_m06_levelcontrol_ismoneydelivered_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Levelcontrol_IsMoneyDelivered_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M06_M06_Levelcontrol_F1_Frame;
typedef char check_m06_m06_levelcontrol_f1_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Levelcontrol_F1_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M06_M06_Levelcontrol_GetGuardSuit_Frame;
typedef char check_m06_m06_levelcontrol_getguardsuit_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Levelcontrol_GetGuardSuit_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
} M06_M06_Levelcontrol_IsObjectiveTargetKilled_Frame;
typedef char check_m06_m06_levelcontrol_isobjectivetargetkilled_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Levelcontrol_IsObjectiveTargetKilled_Frame) == 0x18) ? 1 : -1];

#endif
