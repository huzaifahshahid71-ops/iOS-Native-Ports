#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_CONSUMEOBJECT_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_CONSUMEOBJECT_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_CONSUMEOBJECT_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 consumeFlags; \
        struct { \
            u8 leaveObjectInPlace : 1; \
            u8 usepointLocked : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 biteCount; \
    s32 biteDelay; \
    REF itemRef; \
    const char *consumeAnimName; \
    REF returnPosRef;

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_CONSUMEOBJECT_VARIABLES
} Alllevels_Useable_Useable_Consumeobject_Variables;
typedef char check_alllevels_useable_useable_consumeobject_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Consumeobject_Variables) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Consumeobject_F0_Frame;
typedef char check_alllevels_useable_useable_consumeobject_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Consumeobject_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 flags;
    u8 unknown19[3];
    s32 approachResult;
    anim savedAnim;
    u8 unknown22[2];
    REF detachItemRef;
    REF unlockSelfRef;
    REF savedActorRef;
} Alllevels_Useable_Useable_Consumeobject_F6_Frame;
typedef char check_alllevels_useable_useable_consumeobject_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Consumeobject_F6_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    REF item;
    REF target;
    f32 verticalOffset;
    f32 animationHeight;
    u8 unknown28[4];
    f32 y;
    u8 unknown30[8];
    f32 y2;
    u8 unknown3C[4];
} Alllevels_Useable_Useable_Consumeobject_PlayConsumeAnimationByHeight_Frame;
typedef char check_alllevels_useable_useable_consumeobject_playconsumeanimationbyheight_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Consumeobject_PlayConsumeAnimationByHeight_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF user;
    f32 unknown18;
    REF target;
} Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_Frame;
typedef char check_alllevels_useable_useable_consumeobject_releaseconsumedobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_consumeobject_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 flags;
    u8 unknown19[3];
    s32 approachResult;
    anim savedAnim;
    u8 unknown22[2];
    REF detachItemRef;
    REF unlockSelfRef;
    REF savedActorRef;
} Alllevels_Useable_Useable_Consumeobject_UseObject_Frame;
typedef char check_alllevels_useable_useable_consumeobject_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Consumeobject_UseObject_Frame) == 0x30) ? 1 : -1];

#endif
