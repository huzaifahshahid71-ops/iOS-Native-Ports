#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_SITDOWN_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_SITDOWN_H

#include "Alllevels/Useable_Useable_Object.h"

enum SitdownFlag {
    SITDOWN_FLAG_USE_HUMAN_SIT_DOWN = 0x1,
    SITDOWN_FLAG_STAY_SEATED = 0x2,
    SITDOWN_FLAG_LEAN_RELAXED = 0x4,
    SITDOWN_FLAG_PULL_CHAIR = 0x8,
    SITDOWN_FLAG_IS_AVAILABLE = 0x10,
    SITDOWN_FLAG_IS_SITTING = 0x20
};

#define ALLLEVELS_USEABLE_USEABLE_SITDOWN_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 sitdownFlags; \
        struct { \
            u8 useHumanSitDown : 1; \
            u8 staySeated : 1; \
            u8 leanRelaxed : 1; \
            u8 pullChair : 1; \
            u8 isAvailable : 1; \
            u8 isSitting : 1; \
            u8 : 2; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 sitDuration; \
    const char *animName; \
    s32 bodyPosition; \
    anim anim; \
    u8 unknown12[2];

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_SITDOWN_VARIABLES
} Alllevels_Useable_Useable_Sitdown_Variables;
typedef char check_alllevels_useable_useable_sitdown_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_Variables) == 0x14) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Sitdown_F0_Frame;
typedef char check_alllevels_useable_useable_sitdown_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F1_ARGUMENTS
    u8 unknown18[4];
} Alllevels_Useable_Useable_Sitdown_F1_Frame;
typedef char check_alllevels_useable_useable_sitdown_f1_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_F1_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F2_ARGUMENTS
} Alllevels_Useable_Useable_Sitdown_F2_Frame;
typedef char check_alllevels_useable_useable_sitdown_f2_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_F2_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 unknown18;
    u8 unknown19[3];
    u32 m_rThis;
} Alllevels_Useable_Useable_Sitdown_F6_Frame;
typedef char check_alllevels_useable_useable_sitdown_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_F6_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 staySeated : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 bodyPosition;
    s32 duration;
    REF usePoint;
    union {
        u32 optionFlags;
        u8 resultFlags;
        struct {
            u8 maySit : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 previousBodyPosition;
} Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame;
typedef char check_alllevels_useable_useable_sitdown_startsittingdown_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_ISRESERVED_ARGUMENTS
} Alllevels_Useable_Useable_Sitdown_IsReserved_Frame;
typedef char check_alllevels_useable_useable_sitdown_isreserved_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_IsReserved_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_RELEASEUSEPOINT_ARGUMENTS
    REF m_rThis;
} Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint_Frame;
typedef char check_alllevels_useable_useable_sitdown_releaseusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_sitdown_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 sitResult;
    u8 unknown19[3];
    u32 m_rThis;
} Alllevels_Useable_Useable_Sitdown_UseObject_Frame;
typedef char check_alllevels_useable_useable_sitdown_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Sitdown_UseObject_Frame) == 0x20) ? 1 : -1];

#endif
