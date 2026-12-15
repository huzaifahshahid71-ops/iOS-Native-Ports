#ifndef OPENBLOOD_SCRIPTS_M10_M10_SHEIKBODYGUARD_H
#define OPENBLOOD_SCRIPTS_M10_M10_SHEIKBODYGUARD_H

#include "Alllevels/Guard.h"

#define M10_M10_SHEIKBODYGUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 guardFlags; \
        struct { \
            u8 hasExitedCar : 1; \
            u8 flag2DC_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 carSeat; \
    REF car; \
    REF target3; \
    REF target4; \
    sptr rememberedState; \
    anim warningClip; \
    u8 unknown2F6[2]; \
    REF formationLeader; \
    REF keycard; \
    REF checkpointArea;

typedef struct {
    M10_M10_SHEIKBODYGUARD_VARIABLES
} M10_M10_Sheikbodyguard_Variables;
typedef char check_m10_m10_sheikbodyguard_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_Variables) == 0x304) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F9_ARGUMENTS
} M10_M10_Sheikbodyguard_F9_Frame;
typedef char check_m10_m10_sheikbodyguard_f9_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_F9_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Sheikbodyguard_IsObjectInsideBox_Frame;
typedef char check_m10_m10_sheikbodyguard_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Sheikbodyguard_RandomIntInRange_Frame;
typedef char check_m10_m10_sheikbodyguard_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 carState;
} M10_M10_Sheikbodyguard_RideInCarState_run_Frame;
typedef char check_m10_m10_sheikbodyguard_rideincarstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_RideInCarState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[3];
    s32 warnings;
} M10_M10_Sheikbodyguard_WarnHitmanNotWelcomeState_run_Frame;
typedef char check_m10_m10_sheikbodyguard_warnhitmannotwelcomestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_WarnHitmanNotWelcomeState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Sheikbodyguard_FollowFormationState_run_Frame;
typedef char check_m10_m10_sheikbodyguard_followformationstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_FollowFormationState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M10_M10_Sheikbodyguard_state4_run_Frame;
typedef char check_m10_m10_sheikbodyguard_state4_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_state4_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Sheikbodyguard_RunAfterExitingCarState_run_Frame;
typedef char check_m10_m10_sheikbodyguard_runafterexitingcarstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_RunAfterExitingCarState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Sheikbodyguard_WalkToPostState_run_Frame;
typedef char check_m10_m10_sheikbodyguard_walktopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_WalkToPostState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} M10_M10_Sheikbodyguard_SearchAroundForHitmanState_run_Frame;
typedef char check_m10_m10_sheikbodyguard_searcharoundforhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_SearchAroundForHitmanState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M10_M10_Sheikbodyguard_AdjustSoundPerceptionLevel_Frame;
typedef char check_m10_m10_sheikbodyguard_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M10_M10_Sheikbodyguard_MoveToFormationPositionState_run_Frame;
typedef char check_m10_m10_sheikbodyguard_movetoformationpositionstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_MoveToFormationPositionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sptr idleState;
} M10_M10_Sheikbodyguard_RememberStateAndSetIdle_Frame;
typedef char check_m10_m10_sheikbodyguard_rememberstateandsetidle_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_RememberStateAndSetIdle_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} M10_M10_Sheikbodyguard_SetIdleState_Frame;
typedef char check_m10_m10_sheikbodyguard_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_SetIdleState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    union {
        s32 positionFlags;
        struct {
            u8 positionUpdated : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 x;
    f32 y;
    f32 z;
    u8 unknown10[44];
} M10_M10_Sheikbodyguard_FollowFormationState_Variables;
typedef char check_m10_m10_sheikbodyguard_followformationstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_FollowFormationState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 formationPosX;
    s32 formationPosY;
    s32 formationPosZ;
    u8 unknown10[44];
} M10_M10_Sheikbodyguard_SetFormationIdleState_Variables;
typedef char check_m10_m10_sheikbodyguard_setformationidlestate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_SetFormationIdleState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[4];
    v3 formationPosition;
    u8 unknown10[44];
} M10_M10_Sheikbodyguard_MoveToFormationPositionState_Variables;
typedef char check_m10_m10_sheikbodyguard_movetoformationpositionstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Sheikbodyguard_MoveToFormationPositionState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    M10_M10_Sheikbodyguard_FollowFormationState_Variables followFormationState;
    M10_M10_Sheikbodyguard_SetFormationIdleState_Variables setFormationIdleState;
    M10_M10_Sheikbodyguard_MoveToFormationPositionState_Variables moveToFormationPositionState;
    Alllevels_Guard_StateVariables inherited;
} M10_M10_Sheikbodyguard_StateVariables;

#endif
