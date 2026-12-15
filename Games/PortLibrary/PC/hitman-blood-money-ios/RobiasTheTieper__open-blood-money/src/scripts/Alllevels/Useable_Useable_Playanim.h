#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PLAYANIM_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PLAYANIM_H

#include "Alllevels/Useable_Useable_Object.h"

enum PlayAnimFlag {
    PLAYANIM_FLAG_DISABLE_HOLD_ANIMS = 0x1,
    PLAYANIM_FLAG_SKIP_ITEM_TRANSITION_ANIM = 0x2,
    PLAYANIM_FLAG_IN_USE = 0x4,
    PLAYANIM_FLAG_CHECK_HITMAN_NEAR = 0x8
};

#define ALLLEVELS_USEABLE_USEABLE_PLAYANIM_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 disableHoldAnims : 1; \
            u8 skipItemTransitionAnim : 1; \
            u8 inUse : 1; \
            u8 checkHitmanNear : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 firstRepeats; \
    s32 secondRepeats; \
    s32 thirdRepeats; \
    f32 hitmanVisibleRange; \
    REF item; \
    const char *firstPath; \
    const char *secondPath; \
    const char *thirdPath; \
    anim firstClip; \
    anim secondClip; \
    anim thirdClip; \
    u8 unknown2A[2];

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_PLAYANIM_VARIABLES
} Alllevels_Useable_Useable_Playanim_Variables;
typedef char check_alllevels_useable_useable_playanim_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    REF selfRef;
} Alllevels_Useable_Useable_Playanim_F0_Frame;
typedef char check_alllevels_useable_useable_playanim_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 outcomes;
    u8 firstPlaybackResult;
    s8 repeatIndex;
    u8 unknown1B;
    REF usePoint;
} Alllevels_Useable_Useable_Playanim_F6_Frame;
typedef char check_alllevels_useable_useable_playanim_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_F6_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 visible;
    u8 flags;
    u8 unknown16[2];
    REF actorScript;
} Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame;
typedef char check_alllevels_useable_useable_playanim_ishitmannearandvisible_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    REF actorScriptRef;
    u16 clip;
    u8 unknown1E[2];
    u8 hitmanVisibleFlags;
    u8 unknown21[3];
    s32 checkCounter;
    v3 direction;
    v3 position;
} Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame;
typedef char check_alllevels_useable_useable_playanim_playinterpolatedanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 loopState;
} Alllevels_Useable_Useable_Playanim_root_enter_Frame;
typedef char check_alllevels_useable_useable_playanim_root_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    REF selfRef;
} Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_playanim_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 outcomes;
    u8 firstPlaybackResult;
    s8 repeatIndex;
    u8 unknown1B;
    REF usePoint;
} Alllevels_Useable_Useable_Playanim_UseObject_Frame;
typedef char check_alllevels_useable_useable_playanim_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playanim_UseObject_Frame) == 0x20) ? 1 : -1];

#endif
