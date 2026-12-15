#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PLAYONELINER_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_PLAYONELINER_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_PLAYONELINER_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 allowOverlap : 1; \
            u8 onelinerPlayed : 1; \
            u8 randomLine : 1; \
            u8 faceUsepoint : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    u32 volume; \
    s32 chance; \
    const char *onelinerName0; \
    const char *onelinerName1; \
    const char *onelinerName2; \
    const char *onelinerName3; \
    char *activeLines[4];

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_PLAYONELINER_VARIABLES
} Alllevels_Useable_Useable_Playoneliner_Variables;
typedef char check_alllevels_useable_useable_playoneliner_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playoneliner_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Playoneliner_F0_Frame;
typedef char check_alllevels_useable_useable_playoneliner_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playoneliner_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 lineIndex;
    s32 nextIndex;
    s32 chosenIndex;
    s32 lineCount;
    REF selfRef;
    anim idleAnim;
    u8 unknown32[2];
} Alllevels_Useable_Useable_Playoneliner_F6_Frame;
typedef char check_alllevels_useable_useable_playoneliner_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playoneliner_F6_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        s32 playingSource;
        struct {
            u8 changeVolume : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange_Frame;
typedef char check_alllevels_useable_useable_playoneliner_isvolumeinrange_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        s32 lineIndex;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 flag0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    REF speaker;
    REF target;
    s32 alienSource;
    s32 playingSource;
} Alllevels_Useable_Useable_Playoneliner_PlayOneLiner_Frame;
typedef char check_alllevels_useable_useable_playoneliner_playoneliner_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playoneliner_PlayOneLiner_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_playoneliner_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 lineIndex;
    s32 nextIndex;
    s32 chosenIndex;
    s32 lineCount;
    REF selfRef;
    anim idleAnim;
    u8 unknown32[2];
} Alllevels_Useable_Useable_Playoneliner_UseObject_Frame;
typedef char check_alllevels_useable_useable_playoneliner_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Playoneliner_UseObject_Frame) == 0x34) ? 1 : -1];

#endif
