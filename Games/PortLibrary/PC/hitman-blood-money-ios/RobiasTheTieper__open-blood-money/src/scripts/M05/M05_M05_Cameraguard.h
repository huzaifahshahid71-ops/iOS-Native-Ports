#ifndef OPENBLOOD_SCRIPTS_M05_M05_CAMERAGUARD_H
#define OPENBLOOD_SCRIPTS_M05_M05_CAMERAGUARD_H

#include "Alllevels/Cameraguard.h"
#include "Alllevels/Guard.h"

#define M05_M05_CAMERAGUARD_VARIABLES \
    ALLLEVELS_CAMERAGUARD_VARIABLES \
    union { \
        u32 flags300; \
        struct { \
            u8 eatingDonuts : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 nextReportTime; \
    s32 checkedItem; \
    REF donutItem; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    target4; \
    REF donutBox; \
    REF importedRef318; \
    REF importedRef31C;

typedef struct {
    M05_M05_CAMERAGUARD_VARIABLES
} M05_M05_Cameraguard_Variables;
typedef char check_m05_m05_cameraguard_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Cameraguard_Variables) == 0x320) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 harmful;
    u8 unknown15[3];
    REF item;
} M05_M05_Cameraguard_IsItemHarmful_Frame;
typedef char check_m05_m05_cameraguard_isitemharmful_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Cameraguard_IsItemHarmful_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 secondSpeechResult;
    s32 firstSpeechResult;
    f32 currentTime;
    f32 speechRoll;
} M05_M05_Cameraguard_PlaySeatedAnimation_Frame;
typedef char check_m05_m05_cameraguard_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Cameraguard_PlaySeatedAnimation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 unknown18;
} M05_M05_Cameraguard_state1_run_Frame;
typedef char check_m05_m05_cameraguard_state1_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Cameraguard_state1_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 resultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 resultFlagsPad[3];
    s32 callResult;
} M05_M05_Cameraguard_EatDonutsState_run_Frame;
typedef char check_m05_m05_cameraguard_eatdonutsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Cameraguard_EatDonutsState_run_Frame) == 0x1c) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M05_M05_Cameraguard_StateVariables;

#endif
