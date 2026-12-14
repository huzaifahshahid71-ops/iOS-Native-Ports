#ifndef OPENBLOOD_SCRIPTS_M04_M04_REHABTARGETBASE_H
#define OPENBLOOD_SCRIPTS_M04_M04_REHABTARGETBASE_H

#include "Alllevels/Civilian.h"

#define M04_M04_REHABTARGETBASE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 rehabFlags; \
        struct { \
            u8 inSession : 1; \
            u8 insideCheckArea : 1; \
            u8 atTherapist : 1; \
            u8 wasAtTherapist : 1; \
            u8 hitmanNearby : 1; \
            u8 flag290_5 : 1; \
            u8 : 2; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 lastTherapistCheck; \
    f32 lastSessionCheck; \
    REF levelControlRef; \
    REF target3; \
    const char *therapistGreeting; \
    const char *dissatisfaction; \
    const char *identification; \
    const char *seekingTherapist; \
    const char *monologue; \
    const STATECONTROLLER *returnState2; \
    const STATECONTROLLER *stateAfterSession; \
    REF levelControlSS; \
    anim closeGlobeAnim; \
    anim cookLoopAnim; \
    anim cookStartAnim; \
    anim cookStopAnim; \
    anim drinkGlobeAnimation; \
    anim drinkSecretFloorAnimation; \
    anim animWeightDrop; \
    anim animGetUpFront; \
    anim grumbleAnim; \
    anim liftWeightAnim; \
    anim lookWatchAnim; \
    anim animWaiting01; \
    anim animWaiting02; \
    anim poolGetUpAnimation; \
    anim poolSitDownAnimation; \
    anim poolLoopAnimation; \
    anim lookMirrorAnim; \
    anim scratchHeadAnim; \
    anim sedatedStandAnim; \
    anim animShrugShoulder; \
    anim animSitDownFront; \
    anim animListen01; \
    anim animListen02; \
    anim animListen04; \
    anim animTherapy01; \
    anim animTherapy02; \
    anim lieAnim; \
    anim lieDownAnim; \
    anim stopAnim; \
    anim yawnAnim; \
    anim animUpperSedated; \
    u8 unknown302[2]; \
    REF escortGuard; \
    REF globeController; \
    REF importedRef30C;

typedef struct {
    M04_M04_REHABTARGETBASE_VARIABLES
} M04_M04_Rehabtargetbase_Variables;
typedef char check_m04_m04_rehabtargetbase_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtargetbase_Variables) == 0x310) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 patientDead : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 now;
    REF patient;
} M04_M04_Rehabtargetbase_CheckAtTherapist_Frame;
typedef char check_m04_m04_rehabtargetbase_checkattherapist_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtargetbase_CheckAtTherapist_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF item;
} M04_M04_Rehabtargetbase_CheckItemInfectionType_Frame;
typedef char check_m04_m04_rehabtargetbase_checkiteminfectiontype_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtargetbase_CheckItemInfectionType_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
    REF item;
    REF seat;
    u8 transferFlags;
    u8 unknown35[3];
    v3 seatDirection;
    v3 seatPosition;
} M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame;
typedef char check_m04_m04_rehabtargetbase_playdrinksecretflooranimation_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[16];
} M04_M04_Rehabtargetbase_PlaySeatedAnimation_Frame;
typedef char check_m04_m04_rehabtargetbase_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtargetbase_PlaySeatedAnimation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 speechResult;
} M04_M04_Rehabtargetbase_TherapistGreetingState_run_Frame;
typedef char check_m04_m04_rehabtargetbase_therapistgreetingstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtargetbase_TherapistGreetingState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 speechResult;
} M04_M04_Rehabtargetbase_SeekTherapistState_run_Frame;
typedef char check_m04_m04_rehabtargetbase_seektherapiststate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtargetbase_SeekTherapistState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitResult;
    u8 unknown15[3];
    s32 walkResult;
} M04_M04_Rehabtargetbase_SitDownState_run_Frame;
typedef char check_m04_m04_rehabtargetbase_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtargetbase_SitDownState_run_Frame) == 0x1c) ? 1 : -1];

typedef Alllevels_Civilian_StateVariables M04_M04_Rehabtargetbase_StateVariables;

#endif
