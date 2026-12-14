#ifndef OPENBLOOD_SCRIPTS_M04_M04_WARDENBASE_H
#define OPENBLOOD_SCRIPTS_M04_M04_WARDENBASE_H

#include "Alllevels/Guard.h"

#define M04_M04_WARDENBASE_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 wardenFlags; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 flag2DC_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    anim removalUpperBodyAnim; \
    u8 unknown2E2[2];

typedef struct {
    M04_M04_WARDENBASE_VARIABLES
} M04_M04_Wardenbase_Variables;
typedef char check_m04_m04_wardenbase_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Wardenbase_Variables) == 0x2e4) ? 1 : -1];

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
    REF target;
    u8 unknown1C[3];
    u8 unknown1F;
} M04_M04_Wardenbase_AttackWithStunGun_Frame;
typedef char check_m04_m04_wardenbase_attackwithstungun_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Wardenbase_AttackWithStunGun_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 direction;
    s32 leftResult;
    s32 rightResult;
} M04_M04_Wardenbase_StrafeSideways_Frame;
typedef char check_m04_m04_wardenbase_strafesideways_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Wardenbase_StrafeSideways_Frame) == 0x20) ? 1 : -1];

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
} M04_M04_Wardenbase_state1_run_Frame;
typedef char check_m04_m04_wardenbase_state1_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Wardenbase_state1_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distToTarget;
    f32 offsetX;
    f32 offsetZ;
    s32 circleMoveResult;
    s32 approachMoveResult;
} M04_M04_Wardenbase_state2_run_Frame;
typedef char check_m04_m04_wardenbase_state2_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Wardenbase_state2_run_Frame) == 0x2c) ? 1 : -1];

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
} M04_M04_Wardenbase_AimAtTargetState_run_Frame;
typedef char check_m04_m04_wardenbase_aimattargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Wardenbase_AimAtTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distToTarget;
    f32 offsetX;
    f32 offsetZ;
    s32 circleMoveResult;
    s32 approachMoveResult;
} M04_M04_Wardenbase_AttackTargetState_run_Frame;
typedef char check_m04_m04_wardenbase_attacktargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Wardenbase_AttackTargetState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    f32 relX;
    f32 relY;
    f32 relZ;
    REF target;
    const FUNCTIONCONTROLLER *onTick;
    u8 flags;
    u8 unknown2D[3];
    f32 stopRadius;
    f32 offsetLen;
    u8 unknown38[12];
    s32 failedCode;
    REF trackedTarget;
    v3 unknown4C;
    u8 unknown58[12];
    f32 x;
    f32 y;
    f32 z;
} M04_M04_Wardenbase_FollowTargetAtRelativePosition_Frame;
typedef char check_m04_m04_wardenbase_followtargetatrelativeposition_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Wardenbase_FollowTargetAtRelativePosition_Frame) == 0x70) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M04_M04_Wardenbase_StateVariables;

#endif
