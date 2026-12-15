#ifndef OPENBLOOD_SCRIPTS_M00_M00_BASEBIRD_H
#define OPENBLOOD_SCRIPTS_M00_M00_BASEBIRD_H

#include "Alllevels/Bird.h"

#define M00_M00_BASEBIRD_VARIABLES \
    ALLLEVELS_BIRD_VARIABLES \
    s32 deathMode; \
    anim flyTakeOffAnim; \
    u8 unknown7E[2];

typedef struct {
    M00_M00_BASEBIRD_VARIABLES
} M00_M00_Basebird_Variables;
typedef char check_m00_m00_basebird_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Basebird_Variables) == 0x80) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF hitmanRef;
    v3 unknown18;
} M00_M00_Basebird_state2_enter_Frame;
typedef char check_m00_m00_basebird_state2_enter_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Basebird_state2_enter_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distbetweenobjectandpos;
} M00_M00_Basebird_FlyAwayFromHitmanState_run_Frame;
typedef char check_m00_m00_basebird_flyawayfromhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Basebird_FlyAwayFromHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF hitmanRef;
    v3 unknown18;
} M00_M00_Basebird_FlyAwayFromHitmanState_enter_Frame;
typedef char check_m00_m00_basebird_flyawayfromhitmanstate_enter_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Basebird_FlyAwayFromHitmanState_enter_Frame) == 0x24) ? 1 : -1];

typedef struct {
    v3 flightDir;
    v3 startPos;
    v3 targetPos;
    u8 unknown24[12];
    v3 birdPos;
} M00_M00_Basebird_FlyAwayFromHitmanState_Variables;
typedef char check_m00_m00_basebird_flyawayfromhitmanstate_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Basebird_FlyAwayFromHitmanState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    M00_M00_Basebird_FlyAwayFromHitmanState_Variables flyAwayFromHitmanState;
    Alllevels_Bird_StateVariables inherited;
} M00_M00_Basebird_StateVariables;

#endif
