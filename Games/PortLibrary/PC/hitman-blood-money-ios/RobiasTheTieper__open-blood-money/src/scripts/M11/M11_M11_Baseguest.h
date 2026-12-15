#ifndef OPENBLOOD_SCRIPTS_M11_M11_BASEGUEST_H
#define OPENBLOOD_SCRIPTS_M11_M11_BASEGUEST_H

#include "Alllevels/Civilian.h"

#define M11_M11_BASEGUEST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 guestFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 flag290_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 target3; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    stateAfterSee; \
    anim danceClip; \
    u8 unknown29E[2];

typedef struct {
    M11_M11_BASEGUEST_VARIABLES
} M11_M11_Baseguest_Variables;
typedef char check_m11_m11_baseguest_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_Variables) == 0x2a0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14;
    u8 unknown15[3];
    s32 unknown18;
} M11_M11_Baseguest_F185_Frame;
typedef char check_m11_m11_baseguest_f185_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_F185_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M11_M11_Baseguest_PlayFemaleHeavenChatter_Frame;
typedef char check_m11_m11_baseguest_playfemaleheavenchatter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_PlayFemaleHeavenChatter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M11_M11_Baseguest_PlayFemaleHellChatter_Frame;
typedef char check_m11_m11_baseguest_playfemalehellchatter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_PlayFemaleHellChatter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M11_M11_Baseguest_PlayHitOnHitmanOneLiner_Frame;
typedef char check_m11_m11_baseguest_playhitonhitmanoneliner_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_PlayHitOnHitmanOneLiner_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M11_M11_Baseguest_PlayMaleHellChatter_Frame;
typedef char check_m11_m11_baseguest_playmalehellchatter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_PlayMaleHellChatter_Frame) == 0x18) ? 1 : -1];

#define M11_M11_BASEGUEST_PLAYSTRIKINGOUTDIALOGUE_ARGUMENTS \
    s8 strikingOutGuy; \
    u8 unknown15[3];

typedef struct {
    LocalVarEntry header;
    M11_M11_BASEGUEST_PLAYSTRIKINGOUTDIALOGUE_ARGUMENTS
    s32 result;
    s32 result2;
    s32 result3;
    s32 result4;
} M11_M11_Baseguest_PlayStrikingOutDialogue_Frame;
typedef char check_m11_m11_baseguest_playstrikingoutdialogue_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_PlayStrikingOutDialogue_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 reachedHitman : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M11_M11_Baseguest_WonderAboutArranger_Frame;
typedef char check_m11_m11_baseguest_wonderaboutarranger_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_WonderAboutArranger_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 timeoutSeconds;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Baseguest_WatchPerformanceState_run_Frame;
typedef char check_m11_m11_baseguest_watchperformancestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_WatchPerformanceState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Baseguest_WalkToViewingSpotState_run_Frame;
typedef char check_m11_m11_baseguest_walktoviewingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_WalkToViewingSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 strikingOutGuy;
    u8 unknown15[3];
    s32 target;
    u8 callResult;
    u8 unknown1D[2];
    u8 unknown1F;
} M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame;
typedef char check_m11_m11_baseguest_facetargetandplaystrikingoutdialogue_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 strikingOutGuy;
    u8 unknown15[3];
    s32 target;
} M11_M11_Baseguest_ReactToStrikingOutGuy_Frame;
typedef char check_m11_m11_baseguest_reacttostrikingoutguy_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_ReactToStrikingOutGuy_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    f32 nextPulseTime;
    u8 unknown4[56];
} M11_M11_Baseguest_WatchPerformanceState_Variables;
typedef char check_m11_m11_baseguest_watchperformancestate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Baseguest_WatchPerformanceState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    M11_M11_Baseguest_WatchPerformanceState_Variables watchPerformanceState;
    Alllevels_Civilian_StateVariables inherited;
} M11_M11_Baseguest_StateVariables;

#endif
