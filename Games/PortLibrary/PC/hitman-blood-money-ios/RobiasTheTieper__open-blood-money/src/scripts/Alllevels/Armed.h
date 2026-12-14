#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_ARMED_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_ARMED_H

#include "Alllevels/Civilian.h"

#define ALLLEVELS_ARMED_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 armedFlags; \
        struct { \
            u8 useArmedResponse : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 closeTargetDistance; \
    REF startingWeapon; \
    s32 importedInt29C;

typedef struct {
    ALLLEVELS_ARMED_VARIABLES
} Alllevels_Armed_Variables;
typedef char check_alllevels_armed_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Armed_Variables) == 0x2a0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_WARNABOUTTRESPASSING_ARGUMENTS
    union {
        u32 trespassFlags;
        struct {
            volatile u8 walkToHitmanResult : 1;
            volatile u8 runToHitmanResult : 1;
            volatile u8 turnedToTrespasser : 1;
            volatile u8 turnedBeforeWarning : 1;
            volatile u8 canWarn : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    volatile s32 approachResult;
    volatile s32 closeApproachResult;
    volatile s32 warnings;
    volatile f32 hitmanDistance;
    volatile f32 warningDuration;
    volatile f32 warningStart;
    volatile f32 warningInterval;
    volatile f32 nextWarningTime;
    volatile s32 walkResult;
} Alllevels_Armed_WarnAboutTrespassing_Frame;
typedef char check_alllevels_armed_warnabouttrespassing_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armed_WarnAboutTrespassing_Frame) == 0x64) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnResult;
        struct {
            u8 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 turnResultPad[3];
    u32 owner;
    u32 weapon;
} Alllevels_Armed_PickUpDroppedWeaponState_run_Frame;
typedef char check_alllevels_armed_pickupdroppedweaponstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armed_PickUpDroppedWeaponState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnedFlags;
    u8 unknown15[3];
    f32 startleDuration;
    REF queryTarget;
    sCover candidateCover;
    s32 moveResult;
    s32 retryResult;
} Alllevels_Armed_FightFromCoverState_run_Frame;
typedef char check_alllevels_armed_fightfromcoverstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armed_FightFromCoverState_run_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 audible : 1;
            u16 flag14_1 : 1;
            u16 verifyAudible : 1;
            u16 : 13;
        };
    };
    u8 unknown16;
    u8 unknown17;
} Alllevels_Armed_InterestResponseState_run_Frame;
typedef char check_alllevels_armed_interestresponsestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armed_InterestResponseState_run_Frame) == 0x18) ? 1 : -1];


typedef struct {
    f32 deadline;
    u8 unknown4[56];
} Alllevels_Armed_HolsterAfterCombatState_Variables;
typedef char check_alllevels_armed_holsteraftercombatstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Armed_HolsterAfterCombatState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    Alllevels_Armed_HolsterAfterCombatState_Variables holsterAfterCombatState;
    Alllevels_Civilian_StateVariables inherited;
} Alllevels_Armed_StateVariables;

#endif
