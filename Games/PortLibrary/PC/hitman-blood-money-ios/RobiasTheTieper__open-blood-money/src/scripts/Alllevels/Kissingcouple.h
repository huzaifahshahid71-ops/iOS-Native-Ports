#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_KISSINGCOUPLE_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_KISSINGCOUPLE_H

#include "Alllevels/Civilian.h"

#define ALLLEVELS_KISSINGCOUPLE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 kissingCoupleFlags; \
        struct { \
            u8 followPath : 1; \
            u8 kissing : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 intervalsBeforePath; \
    REF partner2; \
    const STATECONTROLLER *returnState2 SC_HOST_ALIGN4; \
    REF partnerScript; \
    s32 placementVariant; \
    anim kissEnd; \
    anim kissLoop; \
    anim kissStart; \
    u8 unknown2AE[2]; \
    REF positionedActor; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    kissPoint;

typedef struct {
    ALLLEVELS_KISSINGCOUPLE_VARIABLES
} Alllevels_Kissingcouple_Variables;
typedef char check_alllevels_kissingcouple_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Kissingcouple_Variables) == 0x2b8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F9_ARGUMENTS
} Alllevels_Kissingcouple_F9_Frame;
typedef char check_alllevels_kissingcouple_f9_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Kissingcouple_F9_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 forwardDistance;
    f32 sideDistance;
    f32 x;
    f32 y;
    f32 z;
    u8 unknown28[24];
    f32 x2;
    f32 y2;
    f32 z2;
    u8 unknown4C[12];
} Alllevels_Kissingcouple_root_enter_Frame;
typedef char check_alllevels_kissingcouple_root_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Kissingcouple_root_enter_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} Alllevels_Kissingcouple_WalkToKissPointState_run_Frame;
typedef char check_alllevels_kissingcouple_walktokisspointstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Kissingcouple_WalkToKissPointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Kissingcouple_TurnToHitmanState_run_Frame;
typedef char check_alllevels_kissingcouple_turntohitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Kissingcouple_TurnToHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    u8 unknown20[12];
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    u8 unknown38[12];
} Alllevels_Kissingcouple_InterpolateToKissPointState_run_Frame;
typedef char check_alllevels_kissingcouple_interpolatetokisspointstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Kissingcouple_InterpolateToKissPointState_run_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_Frame;
typedef char check_alllevels_kissingcouple_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    s32 completedKisses;
    s32 intervals;
    u8 unknown8[52];
} Alllevels_Kissingcouple_KissingState_Variables;
typedef char check_alllevels_kissingcouple_kissingstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Kissingcouple_KissingState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    Alllevels_Kissingcouple_KissingState_Variables kissingState;
    Alllevels_Civilian_StateVariables inherited;
} Alllevels_Kissingcouple_StateVariables;

#endif
