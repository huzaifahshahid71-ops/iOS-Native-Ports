#ifndef OPENBLOOD_SCRIPTS_M05_M05_GUARD_H
#define OPENBLOOD_SCRIPTS_M05_M05_GUARD_H

#include "Alllevels/Guard.h"

#define M05_M05_GUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 guardFlags; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 flag2DC_1 : 1; \
            u8 wifeAlive : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF dog; \
    REF patrolTarget; \
    REF witness; \
    REF lookTarget; \
    REF backupController; \
    REF importedRef2F4; \
    anim upperBodyAnim; \
    u8 unknown2FA[2];

typedef struct {
    M05_M05_GUARD_VARIABLES
} M05_M05_Guard_Variables;
typedef char check_m05_m05_guard_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_Variables) == 0x2fc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    REF actor;
    s8 slot;
    u8 unknown1D[2];
    u8 unknown1F;
} M05_M05_Guard_F204_Frame;
typedef char check_m05_m05_guard_f204_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_F204_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_REPORTDEADBODY_ARGUMENTS
    u8 unknown18[3];
    u8 unknown1B;
} M05_M05_Guard_ReportDeadBody_Frame;
typedef char check_m05_m05_guard_reportdeadbody_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_ReportDeadBody_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
} M05_M05_Guard_SpeakFriskStart_Frame;
typedef char check_m05_m05_guard_speakfriskstart_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_SpeakFriskStart_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_GUARD_SPEAKFRISKWITHGUNAGGRESSIVEWARNING_ARGUMENTS
} M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_Frame;
typedef char check_m05_m05_guard_speakfriskwithgunaggressivewarning_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_GUARD_SPEAKTRESPASSWARNING_ARGUMENTS
} M05_M05_Guard_SpeakTrespassWarning_Frame;
typedef char check_m05_m05_guard_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_SpeakTrespassWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actorIndex;
    u8 unknown15[2];
    u8 unknown17;
} M05_M05_Guard_root_enter_Frame;
typedef char check_m05_m05_guard_root_enter_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim crouchAnim;
    anim waveAnim;
    u8 unknown18[4];
} M05_M05_Guard_state2_run_Frame;
typedef char check_m05_m05_guard_state2_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_state2_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 speechResult;
    ScriptArgumentWord moveResult;
} M05_M05_Guard_RunToDogState_run_Frame;
typedef char check_m05_m05_guard_runtodogstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_RunToDogState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim crouchAnim;
    anim waveAnim;
    u8 unknown18[4];
} M05_M05_Guard_CrouchAndWaveState_run_Frame;
typedef char check_m05_m05_guard_crouchandwavestate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_CrouchAndWaveState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    REF actor;
    s8 slot;
    u8 unknown1D[2];
    u8 unknown1F;
} M05_M05_Guard_IsActorRegistered_Frame;
typedef char check_m05_m05_guard_isactorregistered_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_IsActorRegistered_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    REF actor;
    s8 slot;
    u8 unknown1D[2];
    u8 unknown1F;
} M05_M05_Guard_RegisterActor_Frame;
typedef char check_m05_m05_guard_registeractor_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_RegisterActor_Frame) == 0x20) ? 1 : -1];

typedef struct {
    f32 waitUntil;
    u8 unknown4[56];
} M05_M05_Guard_WatchClownState_Variables;
typedef char check_m05_m05_guard_watchclownstate_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_WatchClownState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    f32 phaseEndTime;
    f32 waitEndTime;
    u8 unknown8[52];
} M05_M05_Guard_CrouchAndWaveState_Variables;
typedef char check_m05_m05_guard_crouchandwavestate_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Guard_CrouchAndWaveState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    M05_M05_Guard_WatchClownState_Variables watchClownState;
    M05_M05_Guard_CrouchAndWaveState_Variables crouchAndWaveState;
    Alllevels_Guard_StateVariables inherited;
} M05_M05_Guard_StateVariables;

#endif
