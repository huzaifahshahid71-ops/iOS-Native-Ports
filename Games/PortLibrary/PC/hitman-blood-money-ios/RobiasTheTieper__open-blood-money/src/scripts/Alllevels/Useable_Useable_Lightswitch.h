#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_LIGHTSWITCH_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_LIGHTSWITCH_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_LIGHTSWITCH_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u8 lightSwitchFlags; \
        struct { \
            u8 turnOn : 1; \
            u8 inUse : 1; \
            u8 : 6; \
        }; \
    };

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_LIGHTSWITCH_VARIABLES
} Alllevels_Useable_Useable_Lightswitch_Variables;
typedef char check_alllevels_useable_useable_lightswitch_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Lightswitch_Variables) == 0x1) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Lightswitch_F0_Frame;
typedef char check_alllevels_useable_useable_lightswitch_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Lightswitch_F0_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_lightswitch_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    REF lightSwitch;
    ZMSG zmsg;
    u8 unknown1E[2];
    void *pData;
    REF lightSwitch2;
    u8 on;
    u8 unknown29[3];
    REF usePoint;
} Alllevels_Useable_Useable_Lightswitch_UseObject_Frame;
typedef char check_alllevels_useable_useable_lightswitch_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Lightswitch_UseObject_Frame) == 0x30) ? 1 : -1];

#endif
