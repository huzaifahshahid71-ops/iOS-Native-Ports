#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_RIFLESTANDGUARD_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_RIFLESTANDGUARD_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_RIFLESTANDGUARD_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 mask; \
        struct { \
            u8 firstStandVariant : 1; \
            u8 inUse : 1; \
            u8 checkHitmanNear : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 idleRounds; \
    f32 triggerDistance; \
    anim standClip; \
    u8 unknownE[2];

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_RIFLESTANDGUARD_VARIABLES
} Alllevels_Useable_Useable_Riflestandguard_Variables;
typedef char check_alllevels_useable_useable_riflestandguard_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Riflestandguard_Variables) == 0x10) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Riflestandguard_F0_Frame;
typedef char check_alllevels_useable_useable_riflestandguard_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Riflestandguard_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 hitmanNoticed : 1;
            u8 stoodGuard : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 round;
    REF useable;
    anim yawnClip;
    u8 unknown26[2];
} Alllevels_Useable_Useable_Riflestandguard_F6_Frame;
typedef char check_alllevels_useable_useable_riflestandguard_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Riflestandguard_F6_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 quickTurn : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 user;
} Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame;
typedef char check_alllevels_useable_useable_riflestandguard_ishitmannearandvisible_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        s32 delaySeconds;
        struct {
            u8 mirror : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF user;
    anim clip;
    u8 unknown1E[2];
    u8 hitmanNearAndVisible;
    u8 unknown21[3];
    s32 iteration;
    v3 direction;
    v3 position;
} Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_Frame;
typedef char check_alllevels_useable_useable_riflestandguard_playinterpolatedanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 initState;
} Alllevels_Useable_Useable_Riflestandguard_root_enter_Frame;
typedef char check_alllevels_useable_useable_riflestandguard_root_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Riflestandguard_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_riflestandguard_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 hitmanNoticed : 1;
            u8 stoodGuard : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 round;
    REF useable;
    anim yawnClip;
    u8 unknown26[2];
} Alllevels_Useable_Useable_Riflestandguard_UseObject_Frame;
typedef char check_alllevels_useable_useable_riflestandguard_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Riflestandguard_UseObject_Frame) == 0x28) ? 1 : -1];

#endif
