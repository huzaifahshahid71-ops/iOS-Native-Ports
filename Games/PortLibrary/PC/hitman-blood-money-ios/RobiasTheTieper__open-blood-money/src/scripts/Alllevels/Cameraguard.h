#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_CAMERAGUARD_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_CAMERAGUARD_H

#include "Alllevels/Guard.h"

#define ALLLEVELS_CAMERAGUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 cameraGuardFlags; \
        struct { \
            u8 secondary : 1; \
            u8 reportDirectly : 1; \
            u8 flag2DC_2 : 1; \
            u8 watchingCameras : 1; \
            u8 flag2DC_4 : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    primaryState; \
    u8 unknown2E4[4]; \
    REF fallbackState; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    secondaryState; \
    s32 target3; \
    anim getUpFrontAnim; \
    anim sitDownFrontAnim; \
    anim sitRelaxedAnim; \
    anim standAlertAnim; \
    anim standTenseAnim; \
    u8 unknown2FE[2];

typedef struct {
    ALLLEVELS_CAMERAGUARD_VARIABLES
} Alllevels_Cameraguard_Variables;
typedef char check_alllevels_cameraguard_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Cameraguard_Variables) == 0x300) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 results;
    u8 unknown15[3];
    s32 savedResult;
    s32 savedSecond;
} Alllevels_Cameraguard_SitDownState_run_Frame;
typedef char check_alllevels_cameraguard_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Cameraguard_SitDownState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *newIdleState;
    union {
        u32 callFlags;
        struct {
            u8 wasIdle : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    const STATECONTROLLER *previousState;
} Alllevels_Cameraguard_ChangeIdleState_Frame;
typedef char check_alllevels_cameraguard_changeidlestate_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Cameraguard_ChangeIdleState_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF camera;
    s32 radioChannel;
    REF brokenCamera;
    ZSC_EVENT report;
    ePerceptionType type;
    f32 unknown2C;
    v3 pos;
    REF unknown3C;
    eInterestlevel level;
    ScriptReference dress;
    f32 time;
    ePerceptionInfo info;
    v3 footPoint;
} Alllevels_Cameraguard_ReportBrokenCamera_Frame;
typedef char check_alllevels_cameraguard_reportbrokencamera_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Cameraguard_ReportBrokenCamera_Frame) == 0x5c) ? 1 : -1];

#endif
