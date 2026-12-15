#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_SMOKING_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_SMOKING_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_SMOKING_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 disableHoldAnims : 1; \
            u8 defaultUseRightHand : 1; \
            u8 useRightHand : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 maxPauseSeconds; \
    s32 puffCount; \
    REF cigarettePool;

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_SMOKING_VARIABLES
} Alllevels_Useable_Useable_Smoking_Variables;
typedef char check_alllevels_useable_useable_smoking_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_Variables) == 0x10) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        s32 perceptionMode;
        struct {
            u8 : 8;
            u8 quickTurn : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    union {
        REF actor;
        struct {
            u8 turnToTarget : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    u8 flags;
    u8 unknown21[2];
    u8 unknown23;
} Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand_Frame;
typedef char check_alllevels_useable_useable_smoking_attachcigarettetohand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 results;
    u8 unknown19[3];
    s32 puffs;
    s32 idleRepeats;
    REF cigarette;
    REF heldItem;
    REF cigaretteParent;
    REF smoke;
    REF actor2;
    REF civilianScript;
    s32 useResult;
    REF cigarettePool;
    REF smokeToShow;
} Alllevels_Useable_Useable_Smoking_F6_Frame;
typedef char check_alllevels_useable_useable_smoking_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_F6_Frame) == 0x48) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_SMOKING_F7_ARGUMENTS \
    REF smoker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_SMOKING_F7_ARGUMENTS
} Alllevels_Useable_Useable_Smoking_F7_Frame;
typedef char check_alllevels_useable_useable_smoking_f7_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_F7_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_SMOKING_F9_ARGUMENTS \
    REF smoker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_SMOKING_F9_ARGUMENTS
} Alllevels_Useable_Useable_Smoking_F9_Frame;
typedef char check_alllevels_useable_useable_smoking_f9_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_F9_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF cigarette;
    REF returnParent;
    REF mouthEmitter;
    REF smoker;
    REF cigarettePool;
    REF actorScript;
    REF emitterToHide;
} Alllevels_Useable_Useable_Smoking_RemoveCigarette_Frame;
typedef char check_alllevels_useable_useable_smoking_removecigarette_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_RemoveCigarette_Frame) == 0x30) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_SMOKING_TAKEPUFF_ARGUMENTS \
    REF smoker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_SMOKING_TAKEPUFF_ARGUMENTS
    s32 pauseSeconds;
} Alllevels_Useable_Useable_Smoking_TakePuff_Frame;
typedef char check_alllevels_useable_useable_smoking_takepuff_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_TakePuff_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_SMOKING_BEGINSMOKING_ARGUMENTS \
    REF smoker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_SMOKING_BEGINSMOKING_ARGUMENTS
} Alllevels_Useable_Useable_Smoking_BeginSmoking_Frame;
typedef char check_alllevels_useable_useable_smoking_beginsmoking_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_BeginSmoking_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_SMOKING_ENDSMOKING_ARGUMENTS \
    REF smoker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_SMOKING_ENDSMOKING_ARGUMENTS
} Alllevels_Useable_Useable_Smoking_EndSmoking_Frame;
typedef char check_alllevels_useable_useable_smoking_endsmoking_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_EndSmoking_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 results;
    u8 unknown19[3];
    s32 puffs;
    s32 idleRepeats;
    REF cigarette;
    REF heldItem;
    REF cigaretteParent;
    REF smoke;
    REF actor2;
    REF civilianScript;
    s32 useResult;
    REF cigarettePool;
    REF smokeToShow;
} Alllevels_Useable_Useable_Smoking_UseObject_Frame;
typedef char check_alllevels_useable_useable_smoking_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Smoking_UseObject_Frame) == 0x48) ? 1 : -1];

#endif
