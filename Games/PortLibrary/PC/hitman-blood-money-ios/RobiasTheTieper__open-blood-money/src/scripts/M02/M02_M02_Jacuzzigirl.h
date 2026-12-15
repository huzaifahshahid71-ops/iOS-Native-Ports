#ifndef OPENBLOOD_SCRIPTS_M02_M02_JACUZZIGIRL_H
#define OPENBLOOD_SCRIPTS_M02_M02_JACUZZIGIRL_H

#include "M02_M02_Jacuzzigirl_Variables.h"
#include "Alllevels/Civilian.h"

typedef struct {
    LocalVarEntry header;
    f32 roll;
    anim clip;
    u8 unknown1A[2];
} M02_M02_Jacuzzigirl_PlaySeatedAnimation_Frame;
typedef char check_m02_m02_jacuzzigirl_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Jacuzzigirl_PlaySeatedAnimation_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 waitTime;
} M02_M02_Jacuzzigirl_SitDownState_enter_Frame;
typedef char check_m02_m02_jacuzzigirl_sitdownstate_enter_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Jacuzzigirl_SitDownState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M02_M02_Jacuzzigirl_SitDownState_run_Frame;
typedef char check_m02_m02_jacuzzigirl_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Jacuzzigirl_SitDownState_run_Frame) == 0x18) ? 1 : -1];

typedef Alllevels_Civilian_StateVariables M02_M02_Jacuzzigirl_StateVariables;

#endif
