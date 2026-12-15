#ifndef OPENBLOOD_SCRIPTS_M06_M06_ARMEDWALKIE_H
#define OPENBLOOD_SCRIPTS_M06_M06_ARMEDWALKIE_H

#include "Alllevels/Armed.h"

#define M06_M06_ARMEDWALKIE_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        s32 walkieFlags; \
        struct { \
            u8 insideRoom : 1; \
            u8 carriesWalkie : 1; \
            u8 mirrorTalk : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF walkieItem; \
    anim talkClip; \
    u8 unknown2AA[2]; \
    REF roomAreas; \
    REF activationList; \
    s32 channel;

typedef struct {
    M06_M06_ARMEDWALKIE_VARIABLES
} M06_M06_Armedwalkie_Variables;
typedef char check_m06_m06_armedwalkie_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_Variables) == 0x2b8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 x;
    f32 y;
    f32 z;
    u16 nr;
    u8 unknown22[2];
    u32 ref;
} M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame;
typedef char check_m06_m06_armedwalkie_activateobjectsatposition_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F11_ARGUMENTS
    u8 unknown4C[3];
    u8 unknown4F;
} M06_M06_Armedwalkie_F11_Frame;
typedef char check_m06_m06_armedwalkie_f11_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_F11_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F9_ARGUMENTS
    u8 unknown44[3];
    u8 unknown47;
} M06_M06_Armedwalkie_F9_Frame;
typedef char check_m06_m06_armedwalkie_f9_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_F9_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 inRoomArea;
    u8 unknown15[3];
    v3 point;
    s32 index;
    REF ref;
} M06_M06_Armedwalkie_IsPointInRoom_Frame;
typedef char check_m06_m06_armedwalkie_ispointinroom_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_IsPointInRoom_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 guardSuit;
    s32 guardWeapon;
    REF levelControl;
} M06_M06_Armedwalkie_root_enter_Frame;
typedef char check_m06_m06_armedwalkie_root_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_root_enter_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 carriesWalkie;
    u8 unknown15[2];
    u8 unknown17;
} M06_M06_Armedwalkie_PickUpWalkieState_run_Frame;
typedef char check_m06_m06_armedwalkie_pickupwalkiestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_PickUpWalkieState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
    u8 unknown4C[3];
    u8 unknown4F;
} M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_Frame;
typedef char check_m06_m06_armedwalkie_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
    u8 inRoomArea;
    u8 unknown45[2];
    u8 unknown47;
} M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_Frame;
typedef char check_m06_m06_armedwalkie_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    union {
        u8 speechFlags;
        struct {
            u8 wait : 1;
            u8 : 7;
        };
    };
    u8 speechFlagsPad[3];
    const char *speech;
} M06_M06_Armedwalkie_PlayWalkieSpeech_Frame;
typedef char check_m06_m06_armedwalkie_playwalkiespeech_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Armedwalkie_PlayWalkieSpeech_Frame) == 0x20) ? 1 : -1];

typedef Alllevels_Armed_StateVariables M06_M06_Armedwalkie_StateVariables;

#endif
