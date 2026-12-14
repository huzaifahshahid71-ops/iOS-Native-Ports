#include "openblood/decompiled.h"
#include "payloads.h"

#define M03_M03_STAGECONTROLLER_VARIABLES \
    union { \
        u32 stageFlags; \
        struct { \
            u8 performancesComplete : 1; \
            u8 hitmanInDisguise : 1; \
            u8 musicStarted : 1; \
            u8 singerDead : 1; \
            u8 : 1; \
            u8 rehearsalRunning : 1; \
            u8 : 2; \
            s8 scheduledPerformer0; \
            s8 scheduledPerformer1; \
            s8 scheduledPerformer2; \
        }; \
    }; \
    s8 scheduledPerformer3; \
    s8 scheduledPerformer4; \
    s8 scheduledPerformer5; \
    u8 arrivedPerformers[6]; \
    s8 arrivalChecks; \
    s8 arrivedCount; \
    s8 rehearsalPhase; \
    s32 savedNoiseLevels[20]; \
    REF musicSound; \
    REF performerScripts[6]; \
    REF hitmanSuitActorA; \
    REF hitmanSuitActorB; \
    REF hitmanSuitMauser; \
    REF choreographer; \
    s32 fourthPerformerScript; \
    REF stageTrigger; \
    REF assistant; \
    s32 fifthPerformerScript; \
    s32 sixthPerformerScript; \
    REF operaSinger; \
    REF secretary; \
    REF deafController; \
    s32 importedIntAC; \
    u32 objectList; \
    REF rooms;

typedef struct {
    M03_M03_STAGECONTROLLER_VARIABLES
} M03_M03_Stagecontroller_Variables;
typedef char check_m03_m03_stagecontroller_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_Variables) == 0xb8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 cueTime;
    f32 cueTime2;
} M03_M03_Stagecontroller_ChooseCueTime_Frame;
typedef char check_m03_m03_stagecontroller_choosecuetime_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_ChooseCueTime_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 count;
    u8 unknown16[2];
    u32 ref;
} M03_M03_Stagecontroller_ActivateListedObjects_Frame;
typedef char check_m03_m03_stagecontroller_activatelistedobjects_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_ActivateListedObjects_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 performerIndex;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Stagecontroller_CallArrivedPerformers_Frame;
typedef char check_m03_m03_stagecontroller_callarrivedperformers_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_CallArrivedPerformers_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 performerIndex;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Stagecontroller_CallMissingPerformers_Frame;
typedef char check_m03_m03_stagecontroller_callmissingperformers_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_CallMissingPerformers_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptBool allArrived;
    s8 performer;
    u8 unknown16;
    u8 unknown17;
} M03_M03_Stagecontroller_CheckAllPerformersArrived_Frame;
typedef char check_m03_m03_stagecontroller_checkallperformersarrived_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_CheckAllPerformersArrived_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptBool allArrived;
    s8 performer;
    u8 unknown16;
    u8 unknown17;
} M03_M03_Stagecontroller_CheckPerformersArrivalProgress_Frame;
typedef char check_m03_m03_stagecontroller_checkperformersarrivalprogress_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_CheckPerformersArrivalProgress_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 restoreNoiseLevels : 1;
            u8 : 7;
        };
    };
    s8 restoredRoom;
    s8 silencedRoom;
    s8 roomCount;
} M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_Frame;
typedef char check_m03_m03_stagecontroller_saveorrestoreroomnoiselevels_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 timeoutTime;
    REF singerScript;
} M03_M03_Stagecontroller_StartOperaMusic_Frame;
typedef char check_m03_m03_stagecontroller_startoperamusic_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_StartOperaMusic_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 operaSingerScript;
} M03_M03_Stagecontroller_StopOperaMusic_Frame;
typedef char check_m03_m03_stagecontroller_stopoperamusic_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_StopOperaMusic_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 performerIndex;
    u8 noiseIndex;
    u8 unknown16[2];
} M03_M03_Stagecontroller_root_enter_Frame;
typedef char check_m03_m03_stagecontroller_root_enter_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 performerIndex;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Stagecontroller_ActorsLeaveStageState_run_Frame;
typedef char check_m03_m03_stagecontroller_actorsleavestagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_ActorsLeaveStageState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callIndex;
    u8 checkIndex;
    u8 unknown16[2];
} M03_M03_Stagecontroller_WaitForRehearsalOverState_run_Frame;
typedef char check_m03_m03_stagecontroller_waitforrehearsaloverstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_WaitForRehearsalOverState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 performerIndex;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Stagecontroller_CallActorsToStageState_run_Frame;
typedef char check_m03_m03_stagecontroller_callactorstostagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_CallActorsToStageState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 performer;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Stagecontroller_CallActorsToStageAgainState_run_Frame;
typedef char check_m03_m03_stagecontroller_callactorstostageagainstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_CallActorsToStageAgainState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 startIndex;
    u8 shootIndex;
    u8 unknown16[2];
    f32 rawCueTime;
    f32 cueTime;
} M03_M03_Stagecontroller_PerformanceState_run_Frame;
typedef char check_m03_m03_stagecontroller_performancestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_PerformanceState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 performerIndex;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Stagecontroller_ChoreographerCallsActorsState_run_Frame;
typedef char check_m03_m03_stagecontroller_choreographercallsactorsstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontroller_ChoreographerCallsActorsState_run_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER M03_M03_Operasinger_StopSpeech_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;

const FUNCTIONCONTROLLER M03_M03_Stagecontroller_ChooseCueTime_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CallMissingPerformers_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_WaitForChoreographerNeutralState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_WaitForChoreographerNeutralState_run_fc;
const STATECONTROLLER M03_M03_Stagecontroller_WaitForChoreographerNeutralState;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CheckPerformersArrivalProgress_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CheckAllPerformersArrived_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_ActorsLeaveStageState_run_fc;
const STATECONTROLLER M03_M03_Stagecontroller_ActorsLeaveStageState;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_root_run_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_WaitForRehearsalOverState_run_fc;
const STATECONTROLLER M03_M03_Stagecontroller_WaitForRehearsalOverState;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CallActorsToStageState_run_fc;
const STATECONTROLLER M03_M03_Stagecontroller_CallActorsToStageState;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_RehearsalState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_RehearsalState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CallActorsToStageAgainState_run_fc;
const STATECONTROLLER M03_M03_Stagecontroller_CallActorsToStageAgainState;
const STATECONTROLLER M03_M03_Stagecontroller_RehearsalState;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CallArrivedPerformers_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_PerformanceState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_PerformanceState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_PerformanceState_run_fc;
const STATECONTROLLER M03_M03_Stagecontroller_PerformanceState;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_ChoreographerCallsActorsState_run_fc;
const STATECONTROLLER M03_M03_Stagecontroller_ChoreographerCallsActorsState;
const STATECONTROLLER M03_M03_Stagecontroller_root;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_ActivateListedObjects_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_StartOperaMusic_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_StopOperaMusic_fc;
f32 M03_M03_Stagecontroller_ChooseCueTime(ScriptState *pSS);
f32 M03_M03_Stagecontroller_root_enter(ScriptState *pSS);
f32 M03_M03_Stagecontroller_CallMissingPerformers(ScriptState *pSS);
void M03_M03_Stagecontroller_Imports(ScriptState *pSS);
f32 M03_M03_Stagecontroller_WaitForChoreographerNeutralState_enter(ScriptState *pSS);
void M03_M03_Stagecontroller_WaitForChoreographerNeutralState_on_evm03_choreographeriaminneutralstate(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontroller_WaitForChoreographerNeutralState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Stagecontroller_WaitForChoreographerNeutralState_run(ScriptState *pSS);
f32 M03_M03_Stagecontroller_CheckPerformersArrivalProgress(ScriptState *pSS);
f32 M03_M03_Stagecontroller_CheckAllPerformersArrived(ScriptState *pSS);
f32 M03_M03_Stagecontroller_ActorsLeaveStageState_run(ScriptState *pSS);
void M03_M03_Stagecontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontroller_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontroller_on_evm03_actorarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontroller_on_evm03_operasingerisdead(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontroller_on_msg_soundnotifystarted(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Stagecontroller_root_run(ScriptState *pSS);
f32 M03_M03_Stagecontroller_WaitForRehearsalOverState_run(ScriptState *pSS);
f32 M03_M03_Stagecontroller_CallActorsToStageState_run(ScriptState *pSS);
f32 M03_M03_Stagecontroller_RehearsalState_enter(ScriptState *pSS);
f32 M03_M03_Stagecontroller_RehearsalState_destroy(ScriptState *pSS);
void M03_M03_Stagecontroller_WaitForRehearsalOverState_on_evm03_rehersalover(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontroller_WaitForRehearsalOverState_on_evm03_tellalltoleavestage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontroller_WaitForRehearsalOverState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Stagecontroller_CallActorsToStageAgainState_run(ScriptState *pSS);
f32 M03_M03_Stagecontroller_CallArrivedPerformers(ScriptState *pSS);
f32 M03_M03_Stagecontroller_PerformanceState_enter(ScriptState *pSS);
f32 M03_M03_Stagecontroller_PerformanceState_destroy(ScriptState *pSS);
f32 M03_M03_Stagecontroller_PerformanceState_run(ScriptState *pSS);
f32 M03_M03_Stagecontroller_ChoreographerCallsActorsState_run(ScriptState *pSS);
void M03_M03_Stagecontroller_StaticImports(ScriptState *pSS);
void M03_M03_Stagecontroller_Initialize(void);
f32 M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels(ScriptState *pSS);
f32 M03_M03_Stagecontroller_ActivateListedObjects(ScriptState *pSS);
f32 M03_M03_Stagecontroller_StartOperaMusic(ScriptState *pSS);
f32 M03_M03_Stagecontroller_StopOperaMusic(ScriptState *pSS);
void M03_M03_Stagecontroller_UnpackResources(ScriptState *pSS);
void M03_M03_Stagecontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M03_M03_Stagecontroller_ChooseCueTime_fc = { M03_M03_Stagecontroller_ChooseCueTime, sizeof(M03_M03_Stagecontroller_ChooseCueTime_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_ChooseCueTime_Frame, cueTime2), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_root_enter_fc = { M03_M03_Stagecontroller_root_enter, sizeof(M03_M03_Stagecontroller_root_enter_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_root_enter_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CallMissingPerformers_fc = { M03_M03_Stagecontroller_CallMissingPerformers, sizeof(M03_M03_Stagecontroller_CallMissingPerformers_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_CallMissingPerformers_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_WaitForChoreographerNeutralState_enter_fc = { M03_M03_Stagecontroller_WaitForChoreographerNeutralState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_WaitForChoreographerNeutralState_run_fc = { M03_M03_Stagecontroller_WaitForChoreographerNeutralState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CheckPerformersArrivalProgress_fc = { M03_M03_Stagecontroller_CheckPerformersArrivalProgress, sizeof(M03_M03_Stagecontroller_CheckPerformersArrivalProgress_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_CheckPerformersArrivalProgress_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CheckAllPerformersArrived_fc = { M03_M03_Stagecontroller_CheckAllPerformersArrived, sizeof(M03_M03_Stagecontroller_CheckAllPerformersArrived_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_CheckAllPerformersArrived_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_ActorsLeaveStageState_run_fc = { M03_M03_Stagecontroller_ActorsLeaveStageState_run, sizeof(M03_M03_Stagecontroller_ActorsLeaveStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_ActorsLeaveStageState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_root_run_fc = { M03_M03_Stagecontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_WaitForRehearsalOverState_run_fc = { M03_M03_Stagecontroller_WaitForRehearsalOverState_run, sizeof(M03_M03_Stagecontroller_WaitForRehearsalOverState_run_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_WaitForRehearsalOverState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CallActorsToStageState_run_fc = { M03_M03_Stagecontroller_CallActorsToStageState_run, sizeof(M03_M03_Stagecontroller_CallActorsToStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_CallActorsToStageState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_RehearsalState_enter_fc = { M03_M03_Stagecontroller_RehearsalState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_RehearsalState_destroy_fc = { M03_M03_Stagecontroller_RehearsalState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CallActorsToStageAgainState_run_fc = { M03_M03_Stagecontroller_CallActorsToStageAgainState_run, sizeof(M03_M03_Stagecontroller_CallActorsToStageAgainState_run_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_CallActorsToStageAgainState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_CallArrivedPerformers_fc = { M03_M03_Stagecontroller_CallArrivedPerformers, sizeof(M03_M03_Stagecontroller_CallArrivedPerformers_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_CallArrivedPerformers_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_PerformanceState_enter_fc = { M03_M03_Stagecontroller_PerformanceState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_PerformanceState_destroy_fc = { M03_M03_Stagecontroller_PerformanceState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_PerformanceState_run_fc = { M03_M03_Stagecontroller_PerformanceState_run, sizeof(M03_M03_Stagecontroller_PerformanceState_run_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_PerformanceState_run_Frame, startIndex), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_ChoreographerCallsActorsState_run_fc = { M03_M03_Stagecontroller_ChoreographerCallsActorsState_run, sizeof(M03_M03_Stagecontroller_ChoreographerCallsActorsState_run_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_ChoreographerCallsActorsState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_fc = { M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels, sizeof(M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_Frame, restoredRoom), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_ActivateListedObjects_fc = { M03_M03_Stagecontroller_ActivateListedObjects, sizeof(M03_M03_Stagecontroller_ActivateListedObjects_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_ActivateListedObjects_Frame, nr), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_StartOperaMusic_fc = { M03_M03_Stagecontroller_StartOperaMusic, sizeof(M03_M03_Stagecontroller_StartOperaMusic_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_StartOperaMusic_Frame, timeoutTime), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontroller_StopOperaMusic_fc = { M03_M03_Stagecontroller_StopOperaMusic, sizeof(M03_M03_Stagecontroller_StopOperaMusic_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontroller_StopOperaMusic_Frame, operaSingerScript), 0 };
const STATECONTROLLER M03_M03_Stagecontroller_root = { &M03_M03_Stagecontroller_root_run_fc, &M03_M03_Stagecontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M03_M03_Stagecontroller_WaitForChoreographerNeutralState = { &M03_M03_Stagecontroller_WaitForChoreographerNeutralState_run_fc, &M03_M03_Stagecontroller_WaitForChoreographerNeutralState_enter_fc, 0, M03_M03_Stagecontroller_WaitForChoreographerNeutralState_messages, 0, 2, 1, &M03_M03_Stagecontroller_root, 0 };
const STATECONTROLLER M03_M03_Stagecontroller_ActorsLeaveStageState = { &M03_M03_Stagecontroller_ActorsLeaveStageState_run_fc, 0, 0, 0, 0, 2, 1, &M03_M03_Stagecontroller_root, 0 };
const STATECONTROLLER M03_M03_Stagecontroller_WaitForRehearsalOverState = { &M03_M03_Stagecontroller_WaitForRehearsalOverState_run_fc, 0, 0, M03_M03_Stagecontroller_WaitForRehearsalOverState_messages, 0, 3, 1, &M03_M03_Stagecontroller_RehearsalState, 0 };
const STATECONTROLLER M03_M03_Stagecontroller_CallActorsToStageState = { &M03_M03_Stagecontroller_CallActorsToStageState_run_fc, 0, 0, M03_M03_Stagecontroller_WaitForRehearsalOverState_messages, 0, 3, 1, &M03_M03_Stagecontroller_RehearsalState, 0 };
const STATECONTROLLER M03_M03_Stagecontroller_CallActorsToStageAgainState = { &M03_M03_Stagecontroller_CallActorsToStageAgainState_run_fc, 0, 0, M03_M03_Stagecontroller_WaitForRehearsalOverState_messages, 0, 3, 1, &M03_M03_Stagecontroller_RehearsalState, 0 };
const STATECONTROLLER M03_M03_Stagecontroller_RehearsalState = { &SuspendState_run_fc, &M03_M03_Stagecontroller_RehearsalState_enter_fc, &M03_M03_Stagecontroller_RehearsalState_destroy_fc, M03_M03_Stagecontroller_WaitForRehearsalOverState_messages, 0, 2, 1, &M03_M03_Stagecontroller_root, 0 };
const STATECONTROLLER M03_M03_Stagecontroller_PerformanceState = { &M03_M03_Stagecontroller_PerformanceState_run_fc, &M03_M03_Stagecontroller_PerformanceState_enter_fc, &M03_M03_Stagecontroller_PerformanceState_destroy_fc, M03_M03_Stagecontroller_WaitForRehearsalOverState_messages, 0, 3, 1, &M03_M03_Stagecontroller_RehearsalState, 0 };
const STATECONTROLLER M03_M03_Stagecontroller_ChoreographerCallsActorsState = { &M03_M03_Stagecontroller_ChoreographerCallsActorsState_run_fc, 0, 0, M03_M03_Stagecontroller_WaitForRehearsalOverState_messages, 0, 3, 1, &M03_M03_Stagecontroller_RehearsalState, 0 };
static const SCRIPTIMPORT M03_M03_Stagecontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Stagecontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Stagecontroller = {
    "M03_M03_Stagecontroller",
    sizeof(M03_M03_Stagecontroller_Variables),
    0x0,
    &M03_M03_Stagecontroller_root,
    0,
    0,
    M03_M03_Stagecontroller_ProcessMessage,
    M03_M03_Stagecontroller_Initialize,
    M03_M03_Stagecontroller_statics,
    M03_M03_Stagecontroller_Imports,
    M03_M03_Stagecontroller_StaticImports,
    M03_M03_Stagecontroller_UnpackResources,
    M03_M03_Stagecontroller_UnpackStaticResources,
    M03_M03_Stagecontroller_properties
};

f32 M03_M03_Stagecontroller_ChooseCueTime(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_ChooseCueTime_Frame *frame;
    volatile M03_M03_Stagecontroller_ChooseCueTime_Frame *vframe;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Stagecontroller_ChooseCueTime_Frame *)pFrame;
    vframe = (volatile M03_M03_Stagecontroller_ChooseCueTime_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
choose_rehearsal_cue:
        if (pScriptVariables->rehearsalPhase == 1) {
            vframe->cueTime2 = 171.3f;
            frame->cueTime = vframe->cueTime2;
            break;
        }
        vframe->cueTime2 = 38.5f;
        frame->cueTime = vframe->cueTime2;
        break;
    case 1:
        goto choose_rehearsal_cue;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontroller_root_enter(ScriptState *pSS) {
    typedef struct {
        u8 flags;
        u8 scheduledPerformers[6];
        u8 arrivedPerformers[6];
        u8 unknown[3];
        s32 savedNoiseLevels[20];
        u8 unknown2[4];
        REF performerScripts[6];
    } StageControllerVariables;
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_root_enter_Frame *frame;
    const volatile M03_M03_Stagecontroller_root_enter_Frame *vframe;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Stagecontroller_root_enter_Frame *)pFrame;
    vframe = (const volatile M03_M03_Stagecontroller_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->rehearsalRunning = 0;
        pScriptVariables->performancesComplete = 0;
        pScriptVariables->singerDead = 0;
        pScriptVariables->musicStarted = 0;
        pScriptVariables->hitmanInDisguise = 0;
        pScriptVariables->arrivedCount = 0;
        pScriptVariables->arrivalChecks = 0;
        pScriptVariables->musicSound = 0;
        pScriptVariables->rehearsalPhase = 1;
        frame->performerIndex = 0;
        for (;;) {
        case 2:
        case 4:
            if ((s8)vframe->performerIndex >= 6) {
                break;
            }
            ((StageControllerVariables *)pScriptVariables)->arrivedPerformers[(s8)vframe->performerIndex] = 0;
        case 3:
            frame->performerIndex = vframe->performerIndex + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        pScriptVariables->performerScripts[0] = pScriptVariables->operaSinger;
        pScriptVariables->performerScripts[1] = pScriptVariables->assistant;
        pScriptVariables->performerScripts[2] = pScriptVariables->choreographer;
        pScriptVariables->performerScripts[3] = pScriptVariables->fourthPerformerScript;
        pScriptVariables->performerScripts[4] = pScriptVariables->fifthPerformerScript;
        pScriptVariables->performerScripts[5] = pScriptVariables->sixthPerformerScript;
        pScriptVariables->scheduledPerformer0 = 1;
        pScriptVariables->scheduledPerformer1 = 1;
        pScriptVariables->scheduledPerformer2 = 1;
        pScriptVariables->scheduledPerformer3 = 0;
        pScriptVariables->scheduledPerformer4 = 0;
        pScriptVariables->scheduledPerformer5 = 0;
        frame->noiseIndex = 0;
        for (;;) {
        case 6:
        case 8:
            if ((s8)vframe->noiseIndex >= 0x14) {
                return __ob_rt_return(pSS);
            }
            ((StageControllerVariables *)pScriptVariables)->savedNoiseLevels[(s8)vframe->noiseIndex] = -1;
        case 7:
            frame->noiseIndex = vframe->noiseIndex + 1;
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        }
    case 9:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontroller_CallMissingPerformers(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_CallMissingPerformers_Frame *frame;
    const volatile M03_M03_Stagecontroller_CallMissingPerformers_Frame *vframe;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Stagecontroller_CallMissingPerformers_Frame *)pFrame;
    vframe = (const volatile M03_M03_Stagecontroller_CallMissingPerformers_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->performerIndex = 0;
        for (;;) {
        case 2:
        case 5:
            if ((s8)vframe->performerIndex >= 6) {
                return __ob_rt_return(pSS);
            }
            if (pScriptVariables->arrivedPerformers[(s8)vframe->performerIndex] == 0) {
                SF.SendScriptCommand(pScriptVariables->performerScripts[(s8)vframe->performerIndex], MSG_evm03_actorgobackyouarelate, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
            }
        case 3:
        case 4:
            frame->performerIndex = vframe->performerIndex + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Stagecontroller_Imports(ScriptState *pSS) {
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->operaSinger, sizeof(pScriptVariables->operaSinger));
    SF.Input(&pScriptVariables->assistant, sizeof(pScriptVariables->assistant));
    SF.Input(&pScriptVariables->choreographer, sizeof(pScriptVariables->choreographer));
    SF.Input(&pScriptVariables->fourthPerformerScript, sizeof(pScriptVariables->fourthPerformerScript));
    SF.Input(&pScriptVariables->fifthPerformerScript, sizeof(pScriptVariables->fifthPerformerScript));
    SF.Input(&pScriptVariables->sixthPerformerScript, sizeof(pScriptVariables->sixthPerformerScript));
    SF.Input(&pScriptVariables->secretary, sizeof(pScriptVariables->secretary));
    SF.Input(&pScriptVariables->stageTrigger, sizeof(pScriptVariables->stageTrigger));
    SF.Input(&pScriptVariables->hitmanSuitMauser, sizeof(pScriptVariables->hitmanSuitMauser));
    SF.Input(&pScriptVariables->hitmanSuitActorA, sizeof(pScriptVariables->hitmanSuitActorA));
    SF.Input(&pScriptVariables->hitmanSuitActorB, sizeof(pScriptVariables->hitmanSuitActorB));
    SF.Input(&pScriptVariables->deafController, sizeof(pScriptVariables->deafController));
    SF.Input(&pScriptVariables->rooms, sizeof(pScriptVariables->rooms));
    SF.Input(&pScriptVariables->importedIntAC, sizeof(pScriptVariables->importedIntAC));
    SF.Input(&pScriptVariables->objectList, sizeof(pScriptVariables->objectList));
}

f32 M03_M03_Stagecontroller_WaitForChoreographerNeutralState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->performancesComplete = 0;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Stagecontroller_WaitForChoreographerNeutralState_on_evm03_choreographeriaminneutralstate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Stagecontroller_CallActorsToStageState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Stagecontroller_WaitForChoreographerNeutralState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_choreographeriaminneutralstate:
        M03_M03_Stagecontroller_WaitForChoreographerNeutralState_on_evm03_choreographeriaminneutralstate(pSS, msg, pData);
        return;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            bHandled = 0;
            return;
        }
    }
}

f32 M03_M03_Stagecontroller_WaitForChoreographerNeutralState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 5.0f;
    case 2:
        SF.SendScriptCommand(pScriptVariables->choreographer, MSG_evm03_choreographerareyouinneutralstate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 5.0f;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 30.0f;
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M03_M03_Stagecontroller_CheckPerformersArrivalProgress(ScriptState *pSS) {
    typedef struct {
        u8 performancesComplete : 1;
        u8 hitmanInDisguise : 1;
        u8 soundStarted : 1;
        u8 singerDead : 1;
        u8 singerPerforming : 1;
        u8 rehearsalRunning : 1;
        u8 : 2;
        u8 scheduledPerformers[6];
        u8 arrivedPerformers[6];
        s8 arrivalChecks;
        s8 arrivalCheckLimit;
        s8 performance;
        s32 savedNoiseLevels[20];
        s32 sound;
        REF performerScripts[6];
        REF actor4Suit;
        REF actor5Suit;
        REF mauserActorSuit;
        REF performer2;
        REF performer3;
        REF disguiseArea;
        REF mauserActor;
        REF actor4;
        REF actor5;
        REF singer;
        REF importedReference;
        REF deafActor;
        s32 importedValue;
        REF activationList;
        REF rooms;
    } StageControllerVariables;
    typedef char check_stage_controller_variables[(sizeof(void *) != 4 ||
                                                      sizeof(StageControllerVariables) == 0xB8)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptBool allArrived;
        volatile s8 performer;
    } ArrivalCheckFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    StageControllerVariables *variables = pSS->m_pScriptVariables;
    ArrivalCheckFrame *frame = (ArrivalCheckFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->performance == 1) {
            frame->performer = 0;
            for (;;) {
            case 2:
            case 4:
                if (frame->performer >= 6) {
                    break;
                }
                if (!variables->arrivedPerformers[frame->performer]) {
                    frame->allArrived = 0;
                    return __ob_rt_return(pSS);
                }
            case 3:
                frame->performer++;
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            }
        } else {
            variables->arrivalChecks++;
            if (variables->arrivalChecks < variables->arrivalCheckLimit) {
                frame->allArrived = 0;
                return __ob_rt_return(pSS);
            }
        }
    case 5:
        frame->allArrived = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontroller_CheckAllPerformersArrived(ScriptState *pSS) {
    typedef struct {
        u8 performancesComplete : 1;
        u8 hitmanInDisguise : 1;
        u8 soundStarted : 1;
        u8 singerDead : 1;
        u8 singerPerforming : 1;
        u8 rehearsalRunning : 1;
        u8 : 2;
        u8 scheduledPerformers[6];
        u8 arrivedPerformers[6];
        s8 arrivalChecks;
        s8 arrivalCheckLimit;
        s8 performance;
        s32 savedNoiseLevels[20];
        s32 sound;
        REF performerScripts[6];
        REF actor4Suit;
        REF actor5Suit;
        REF mauserActorSuit;
        REF performer2;
        REF performer3;
        REF disguiseArea;
        REF mauserActor;
        REF actor4;
        REF actor5;
        REF singer;
        REF importedReference;
        REF deafActor;
        s32 importedValue;
        REF activationList;
        REF rooms;
    } StageControllerVariables;
    typedef char check_stage_controller_variables[(sizeof(void *) != 4 ||
                                                      sizeof(StageControllerVariables) == 0xB8)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptBool allArrived;
        volatile s8 performer;
    } ArrivalCheckFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    StageControllerVariables *variables = pSS->m_pScriptVariables;
    ArrivalCheckFrame *frame = (ArrivalCheckFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->performer = 0;
        for (;;) {
        case 2:
        case 4:
            if (frame->performer >= 6) {
                break;
            }
            if (variables->scheduledPerformers[frame->performer] && !variables->arrivedPerformers[frame->performer]) {
                frame->allArrived = 0;
                return __ob_rt_return(pSS);
            }
        case 3:
            frame->performer++;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->allArrived = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontroller_ActorsLeaveStageState_run(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord stageFlags;
    } StageFlagView;
    typedef struct {
        u8 flagByte;
        _Bool scheduledPerformers[6];
        _Bool arrivedPerformers[6];
        s8 reservedCount;
        u8 arrivedCount;
        s8 rehearsalPhase;
        u8 pad10[0x60 - 0x10];
        REF musicSound;
        REF performerScripts[6];
        REF hitmanSuitActorA;
        REF hitmanSuitActorB;
        REF hitmanSuitMauser;
        REF choreographer;
        u8 pad8c[4];
        REF stageTrigger;
        REF assistant;
        u8 pad98[8];
        REF operaSinger;
        REF secretary;
        REF deafController;
    } StageControllerVariables;
    typedef char check_stage_vars_layout[(sizeof(void *) != 4 || (sizeof(StageFlagView) == 4 && sizeof(StageControllerVariables) == 0xac)) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile u8 performerIndex;
    } StageState2Frame;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    StageControllerVariables *vars = (StageControllerVariables *)pSS->m_pScriptVariables;
    StageState2Frame *frame = (StageState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->performerIndex = 0;
    case 2:
    case 5:
clear_loop:
        if ((s8)frame->performerIndex >= 6) {
            goto reset_counts;
        }
        SF.SendScriptCommand(vars->performerScripts[(s8)frame->performerIndex],
            MSG_evm03_actorleavestage, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        vars->arrivedPerformers[(s8)frame->performerIndex] = 0;
    case 4:
        frame->performerIndex = frame->performerIndex + 1;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto clear_loop;
    case 6:
reset_counts:
        vars->arrivedCount = 0;
        vars->reservedCount = 0;
        pFrame->m_lFunctionIndex = 7;
        return 20.0f;
    case 7:
        SF.SendScriptCommand(vars->secretary, MSG_evm03_secrerarygetup, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 60.0f;
    case 9:
        SF.SendScriptCommand(vars->secretary, MSG_evm03_secrerarygetup, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return 40.0f;
    case 11:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_WaitForChoreographerNeutralState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 12:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M03_M03_Stagecontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        ScriptFlagWord stageFlags;
    } StageFlagView;
    typedef struct {
        u8 flagByte;
        u8 scheduledPerformers[6];
        u8 arrivedPerformers[6];
        u8 pad0d[0x7c - 0x0d];
        REF hitmanSuitActorA;
        REF hitmanSuitActorB;
        REF hitmanSuitMauser;
        u8 pad88[0x90 - 0x88];
        REF stageTrigger;
        u8 pad94[0xa0 - 0x94];
        REF operaSinger;
    } StageTriggerVariables;
    typedef struct {
        u8 value;
    } BoolMessage;
    typedef char check_stage_trigger_layout[(sizeof(void *) != 4 || (sizeof(StageFlagView) == 4 && sizeof(StageTriggerVariables) == 0xa4 && sizeof(BoolMessage) == 1)) ? 1 : -1];

    volatile u8 readyMauser;
    volatile u8 readyActorA;
    volatile u8 readyActorB;
    BoolMessage mauserPayload;
    BoolMessage actorAPayload;
    BoolMessage actorBPayload;
    StageFlagView *flagVars = (StageFlagView *)pSS->m_pScriptVariables;
    StageTriggerVariables *vars = (StageTriggerVariables *)pSS->m_pScriptVariables;
    const REF *triggerRef = (const REF *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!flagVars->stageFlags.bits.b5 && *triggerRef == vars->stageTrigger) {
        if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == vars->hitmanSuitMauser) {
            REF operaSinger = vars->operaSinger;
            vars->arrivedPerformers[1] = 1;
            mauserPayload.value = 1;
            SF.SendScriptCommand(operaSinger, MSG_evm03_hmplayingmauseractor,
                &mauserPayload, pSS->m_rThis);
            __ob_rt_call(pSS, frame, 7, &M03_M03_Stagecontroller_CheckPerformersArrivalProgress_fc);
            readyMauser = ((M03_M03_Stagecontroller_CheckPerformersArrivalProgress_Frame *)frame)->allArrived;
            if (readyMauser) {
                ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Stagecontroller_ChoreographerCallsActorsState;
                __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
            }
        } else if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == vars->hitmanSuitActorA) {
            REF operaSinger = vars->operaSinger;
            vars->arrivedPerformers[4] = 1;
            actorAPayload.value = 1;
            SF.SendScriptCommand(operaSinger, MSG_evm03_hmplayingoneoftheactors,
                &actorAPayload, pSS->m_rThis);
            __ob_rt_call(pSS, frame, 9, &M03_M03_Stagecontroller_CheckPerformersArrivalProgress_fc);
            readyActorA = ((M03_M03_Stagecontroller_CheckPerformersArrivalProgress_Frame *)frame)->allArrived;
            if (readyActorA) {
                ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Stagecontroller_ChoreographerCallsActorsState;
                __ob_rt_call_state(pSS, frame, 10, &__ob_rt_change_state);
            }
        } else if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == vars->hitmanSuitActorB) {
            REF operaSinger = vars->operaSinger;
            vars->arrivedPerformers[5] = 1;
            actorBPayload.value = 1;
            SF.SendScriptCommand(operaSinger, MSG_evm03_hmplayingoneoftheactors,
                &actorBPayload, pSS->m_rThis);
            __ob_rt_call(pSS, frame, 11, &M03_M03_Stagecontroller_CheckPerformersArrivalProgress_fc);
            readyActorB = ((M03_M03_Stagecontroller_CheckPerformersArrivalProgress_Frame *)frame)->allArrived;
            if (readyActorB) {
                ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Stagecontroller_ChoreographerCallsActorsState;
                __ob_rt_call_state(pSS, frame, 12, &__ob_rt_change_state);
            }
        }
        flagVars->stageFlags.bits.b1 = 1;
    }
    SF.Free(frame);
}

void M03_M03_Stagecontroller_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 stageFlags;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    stageFlags = pScriptVariables->stageFlags;
    if (((stageFlags & 0x28) == 0x20) && (payload->area == pScriptVariables->stageTrigger)) {
        pScriptVariables->stageFlags = stageFlags & ~2;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Stagecontroller_ActorsLeaveStageState;
        __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

typedef union {
    M03_M03_Stagecontroller_CheckPerformersArrivalProgress_Frame M03_M03_Stagecontroller_CheckPerformersArrivalProgress;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Stagecontroller_on_evm03_actorarrived_Children;

void M03_M03_Stagecontroller_on_evm03_actorarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 performancesComplete : 1;
        u8 hitmanInDisguise : 1;
        u8 soundStarted : 1;
        u8 singerDead : 1;
        u8 singerPerforming : 1;
        u8 rehearsalRunning : 1;
        u8 : 2;
        u8 scheduledPerformers[6];
        u8 arrivedPerformers[6];
        s8 arrivalChecks;
        s8 arrivalCheckLimit;
        s8 performance;
        s32 savedNoiseLevels[20];
        s32 sound;
        REF performerScripts[6];
        REF actor4Suit;
        REF actor5Suit;
        REF mauserActorSuit;
        REF performer2;
        REF performer3;
        REF disguiseArea;
        REF mauserActor;
        REF actor4;
        REF actor5;
        REF singer;
        REF importedReference;
        REF deafActor;
        s32 importedValue;
        REF activationList;
        REF rooms;
    } StageControllerVariables;
    typedef char check_stage_controller_variables[(sizeof(void *) != 4 ||
                                                      sizeof(StageControllerVariables) == 0xB8)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptBool allArrived;
    } ArrivalCheckFrame;
    StageControllerVariables *variables = pSS->m_pScriptVariables;
    const REF *actor = pData;
    ArrivalCheckFrame *frame = SF.Alloc(sizeof(M03_M03_Stagecontroller_on_evm03_actorarrived_Children));
    s8 performer;
    volatile ScriptBool allArrived;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!variables->rehearsalRunning) {
        performer = 0;
next_performer:
        if (performer < 6) {
            if (variables->performerScripts[performer] == *actor) {
                variables->arrivedPerformers[performer] = 1;
            }
            performer++;
            goto next_performer;
        }
        __ob_rt_call(pSS, &frame->header, 14, &M03_M03_Stagecontroller_CheckPerformersArrivalProgress_fc);
        allArrived = ((M03_M03_Stagecontroller_CheckPerformersArrivalProgress_Frame *)frame)->allArrived;
        if (allArrived) {
            ((ScriptStateChangeArguments *)frame)->target = &M03_M03_Stagecontroller_ChoreographerCallsActorsState;
            __ob_rt_call_state(pSS, &frame->header, 15, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M03_M03_Stagecontroller_on_evm03_operasingerisdead(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->singerDead = 1;
}

void M03_M03_Stagecontroller_on_msg_soundnotifystarted(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_msg_soundnotifystarted_Payload *payload = pData;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->musicSound = payload->musicSound;
    pScriptVariables->musicStarted = 1;
}

void M03_M03_Stagecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_checkinsideleave:
        M03_M03_Stagecontroller_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M03_M03_Stagecontroller_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_evm03_actorarrived:
        M03_M03_Stagecontroller_on_evm03_actorarrived(pSS, msg, pData);
        return;
    case MSG_evm03_operasingerisdead:
        M03_M03_Stagecontroller_on_evm03_operasingerisdead(pSS, msg, pData);
        return;
    case MSG_msg_soundnotifystarted:
        M03_M03_Stagecontroller_on_msg_soundnotifystarted(pSS, msg, pData);
        return;
    }
    return;
}

f32 M03_M03_Stagecontroller_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M03_M03_Stagecontroller_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Stagecontroller_root_enter_fc);
        return SC_CONTINUE;
    case 3:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    case 4:
        stateChangeFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = stateChangeFrame;
        if (stateChangeFrame == NULL) {
            pFrame->m_lFunctionIndex = 4;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pSS->m_Flags &= ~(SC_BLOCKS_ASYNC | SC_MESSAGE_CUE);
        pFrame->m_lFunctionIndex = 5;
        return 0.0f;
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_WaitForChoreographerNeutralState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 M03_M03_Stagecontroller_WaitForRehearsalOverState_run(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord stageFlags;
    } StageFlagView;
    typedef struct {
        u8 flagByte;
        _Bool scheduledPerformers[6];
        _Bool arrivedPerformers[6];
        s8 reservedCount;
        u8 arrivedCount;
        s8 rehearsalPhase;
        u8 pad10[0x60 - 0x10];
        REF musicSound;
        REF performerScripts[6];
        REF hitmanSuitActorA;
        REF hitmanSuitActorB;
        REF hitmanSuitMauser;
        REF choreographer;
        u8 pad8c[4];
        REF stageTrigger;
        REF assistant;
        u8 pad98[8];
        REF operaSinger;
        REF secretary;
        REF deafController;
    } StageControllerVariables;
    typedef char check_stage_vars_layout[(sizeof(void *) != 4 || (sizeof(StageFlagView) == 4 && sizeof(StageControllerVariables) == 0xac)) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile u8 callIndex;
        volatile u8 checkIndex;
    } StageState4Frame;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const StageControllerVariables *vars = (const StageControllerVariables *)pSS->m_pScriptVariables;
    StageState4Frame *frame = (StageState4Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Stagecontroller_ActivateListedObjects_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 3.0f;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M03_M03_Stagecontroller_ActivateListedObjects_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 1.0f;
    case 5:
        frame->callIndex = 0;
    case 6:
    case 9:
call_loop:
        if ((s8)frame->callIndex >= 6) {
            goto notify_look;
        }
        if (vars->scheduledPerformers[(s8)frame->callIndex] != 0 &&
            vars->arrivedPerformers[(s8)frame->callIndex] == 0) {
            s8 urgent = 1;
            SF.SendScriptCommand(vars->performerScripts[(s8)frame->callIndex],
                MSG_evm03_cometostage, &urgent, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        }
    case 7:
        frame->callIndex = frame->callIndex + 1;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto call_loop;
    case 8:
        frame->callIndex = frame->callIndex + 1;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto call_loop;
    case 10:
notify_look:
        SF.SendScriptCommand(vars->operaSinger, MSG_evm03_lookforlastactor, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        SF.SendScriptCommand(vars->choreographer, MSG_evm03_lookforlastactor, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12:
        SF.SendScriptCommand(vars->assistant, MSG_evm03_lookforlastactor, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
    case 13:
        pFrame->m_lFunctionIndex = 14;
        return 90.0f;
    case 14:
        frame->checkIndex = 0;
    case 15:
    case 18:
check_loop:
        if ((s8)frame->checkIndex >= 6) {
            goto start_rehearsal;
        }
        if (vars->scheduledPerformers[(s8)frame->checkIndex] != 0 &&
            vars->arrivedPerformers[(s8)frame->checkIndex] == 0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_ActorsLeaveStageState;
            __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 16:
        frame->checkIndex = frame->checkIndex + 1;
        if (__ob_rt_check_timeout(pSS, 18)) {
            return 0.0f;
        }
        goto check_loop;
    case 17:
        frame->checkIndex = frame->checkIndex + 1;
        if (__ob_rt_check_timeout(pSS, 18)) {
            return 0.0f;
        }
        goto check_loop;
    case 19:
start_rehearsal:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_PerformanceState;
        __ob_rt_call_state(pSS, pFrame, 20, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 20:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M03_M03_Stagecontroller_CallActorsToStageState_run(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord stageFlags;
    } StageFlagView;
    typedef struct {
        u8 flagByte;
        _Bool scheduledPerformers[6];
        _Bool arrivedPerformers[6];
        s8 reservedCount;
        u8 arrivedCount;
        s8 rehearsalPhase;
        u8 pad10[0x60 - 0x10];
        REF musicSound;
        REF performerScripts[6];
        REF hitmanSuitActorA;
        REF hitmanSuitActorB;
        REF hitmanSuitMauser;
        REF choreographer;
        u8 pad8c[4];
        REF stageTrigger;
        REF assistant;
        u8 pad98[8];
        REF operaSinger;
        REF secretary;
        REF deafController;
    } StageControllerVariables;
    typedef char check_stage_vars_layout[(sizeof(void *) != 4 || (sizeof(StageFlagView) == 4 && sizeof(StageControllerVariables) == 0xac)) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile u8 performerIndex;
    } StageState5Frame;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const StageControllerVariables *vars = (const StageControllerVariables *)pSS->m_pScriptVariables;
    StageState5Frame *frame = (StageState5Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Stagecontroller_ActivateListedObjects_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 3.0f;
    case 3:
        frame->performerIndex = 0;
    case 4:
    case 7:
summon_loop:
        if ((s8)frame->performerIndex >= 6) {
            goto wait_for_actors;
        }
        if (vars->arrivedPerformers[(s8)frame->performerIndex] == 0) {
            s8 urgent = 0;
            SF.SendScriptCommand(vars->performerScripts[(s8)frame->performerIndex],
                MSG_evm03_cometostage, &urgent, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 5:
        frame->performerIndex = frame->performerIndex + 1;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto summon_loop;
    case 6:
        frame->performerIndex = frame->performerIndex + 1;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto summon_loop;
    case 8:
wait_for_actors:
        pFrame->m_lFunctionIndex = 9;
        return 90.0f;
    case 9:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_WaitForRehearsalOverState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M03_M03_Stagecontroller_RehearsalState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SetPriority(pSS, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontroller_RehearsalState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->rehearsalPhase = 1;
        pScriptVariables->performancesComplete = 1;
        SF.SetPriority(pSS, 6);
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Stagecontroller_WaitForRehearsalOverState_on_evm03_rehersalover(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Stagecontroller_CallActorsToStageAgainState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Stagecontroller_WaitForRehearsalOverState_on_evm03_tellalltoleavestage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Stagecontroller_ActorsLeaveStageState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Stagecontroller_WaitForRehearsalOverState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_rehersalover:
        M03_M03_Stagecontroller_WaitForRehearsalOverState_on_evm03_rehersalover(pSS, MSG_evm03_rehersalover, pData);
        return;
    case MSG_evm03_tellalltoleavestage:
        M03_M03_Stagecontroller_WaitForRehearsalOverState_on_evm03_tellalltoleavestage(pSS, MSG_evm03_tellalltoleavestage, pData);
        return;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            bHandled = 0;
            return;
        }
    }
}

f32 M03_M03_Stagecontroller_CallActorsToStageAgainState_run(ScriptState *pSS) {
    typedef struct {
        u8 performancesComplete : 1;
        u8 hitmanInDisguise : 1;
        u8 soundStarted : 1;
        u8 singerDead : 1;
        u8 singerPerforming : 1;
        u8 rehearsalRunning : 1;
        u8 : 2;
        u8 scheduledPerformers[6];
        u8 arrivedPerformers[6];
        s8 arrivalChecks;
        s8 arrivalCheckLimit;
        s8 performance;
        s32 savedNoiseLevels[20];
        s32 sound;
        REF performerScripts[6];
        REF actor4Suit;
        REF actor5Suit;
        REF mauserActorSuit;
        REF performer2;
        REF performer3;
        REF disguiseArea;
        REF mauserActor;
        REF actor4;
        REF actor5;
        REF singer;
        REF importedReference;
        REF deafActor;
        s32 importedValue;
        REF activationList;
        REF rooms;
    } StageControllerVariables;
    typedef char check_stage_controller_variables[(sizeof(void *) != 4 ||
                                                      sizeof(StageControllerVariables) == 0xB8)
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    StageControllerVariables *variables = pSS->m_pScriptVariables;
    volatile M03_M03_Stagecontroller_CallActorsToStageAgainState_run_Frame *frame = (volatile M03_M03_Stagecontroller_CallActorsToStageAgainState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->performer = 0;
        for (;;) {
        case 2:
        case 5:
            if (frame->performer >= 6) {
                break;
            }
            if (variables->arrivedPerformers[frame->performer]) {
                SF.SendScriptCommand(variables->performerScripts[frame->performer], MSG_evm03_cometostageagain, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
            case 3:;
            } else {
            case 4:;
            }
            frame->performer++;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 60.0f;
    case 7:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_ActorsLeaveStageState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M03_M03_Stagecontroller_CallArrivedPerformers(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_CallArrivedPerformers_Frame *frame;
    const volatile M03_M03_Stagecontroller_CallArrivedPerformers_Frame *vframe;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Stagecontroller_CallArrivedPerformers_Frame *)pFrame;
    vframe = (const volatile M03_M03_Stagecontroller_CallArrivedPerformers_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->performerIndex = 0;
        for (;;) {
        case 2:
        case 5:
            if ((s8)vframe->performerIndex >= 6) {
                return __ob_rt_return(pSS);
            }
            if (pScriptVariables->arrivedPerformers[(s8)vframe->performerIndex] != 0) {
                SF.SendScriptCommand(pScriptVariables->performerScripts[(s8)vframe->performerIndex], MSG_evm03_actboys, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
            }
        case 3:
        case 4:
            frame->performerIndex = vframe->performerIndex + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontroller_PerformanceState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->performancesComplete = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_Frame M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels;
    M03_M03_Stagecontroller_StopOperaMusic_Frame M03_M03_Stagecontroller_StopOperaMusic;
} M03_M03_Stagecontroller_PerformanceState_destroy_Children;

f32 M03_M03_Stagecontroller_PerformanceState_destroy(ScriptState *pSS) {
    typedef struct {
        u8 performancesComplete : 1;
        u8 hitmanInDisguise : 1;
        u8 soundStarted : 1;
        u8 singerDead : 1;
        u8 singerPerforming : 1;
        u8 rehearsalRunning : 1;
        u8 : 2;
        u8 scheduledPerformers[6];
        u8 arrivedPerformers[6];
        s8 arrivalChecks;
        s8 arrivalCheckLimit;
        s8 performance;
        s32 savedNoiseLevels[20];
        s32 sound;
        REF performerScripts[6];
        REF actor4Suit;
        REF actor5Suit;
        REF mauserActorSuit;
        REF performer2;
        REF performer3;
        REF disguiseArea;
        REF mauserActor;
        REF actor4;
        REF actor5;
        REF singer;
        REF importedReference;
        REF deafActor;
        s32 importedValue;
        REF activationList;
        REF rooms;
    } StageControllerVariables;
    typedef char check_stage_controller_variables[(sizeof(void *) != 4 ||
                                                      sizeof(StageControllerVariables) == 0xB8)
            ? 1
            : -1];
    typedef struct { ScriptBool legal; } LegalToShootMessage;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    StageControllerVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M03_M03_Stagecontroller_PerformanceState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Stagecontroller_PerformanceState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        SF.SendScriptCommand(variables->deafActor, MSG_evm03_makeundeaf, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        u8 ignoreWeapons = 0;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm03_ignoreweapons, &ignoreWeapons, pSS->m_rThis);
    }
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        variables->rehearsalRunning = 0;
        if (variables->hitmanInDisguise) {
            variables->arrivalChecks = 1;
        } else {
            variables->arrivalChecks = 0;
        }
        {
            LegalToShootMessage legalToShoot;
            legalToShoot.legal = 0;
            SF.SendScriptCommand(variables->singer, MSG_evm03_legalforhmtoshootnow, &legalToShoot, pSS->m_rThis);
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M03_M03_Stagecontroller_StopOperaMusic_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_Frame *)pFrame->m_pNextVariables)->restoreNoiseLevels = 1;
        __ob_rt_call(pSS, pFrame, 6, &M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_fc);
        return SC_CONTINUE;
    case 6:
        variables->performance++;
        if (variables->performance > 2) {
            variables->performancesComplete = 1;
            variables->performance = 1;
        } else {
            variables->performancesComplete = 0;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontroller_PerformanceState_run(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord stageFlags;
    } StageFlagView;
    typedef struct {
        u8 flagByte;
        _Bool scheduledPerformers[6];
        _Bool arrivedPerformers[6];
        s8 reservedCount;
        u8 arrivedCount;
        s8 rehearsalPhase;
        u8 pad10[0x60 - 0x10];
        REF musicSound;
        REF performerScripts[6];
        REF hitmanSuitActorA;
        REF hitmanSuitActorB;
        REF hitmanSuitMauser;
        REF choreographer;
        u8 pad8c[4];
        REF stageTrigger;
        REF assistant;
        u8 pad98[8];
        REF operaSinger;
        REF secretary;
        REF deafController;
    } StageControllerVariables;
    typedef char check_stage_vars_layout[(sizeof(void *) != 4 || (sizeof(StageFlagView) == 4 && sizeof(StageControllerVariables) == 0xac)) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile u8 startIndex;
        volatile u8 shootIndex;
        u8 pad16[2];
        volatile f32 rawCueTime;
        volatile f32 cueTime;
    } StageState7Frame;
    typedef struct {
        LocalVarEntry header;
        struct { u8 restoreNoiseLevels : 1; } flags;
    } CurtainArguments;
    typedef struct {
        LocalVarEntry header;
        f32 cueTime;
    } CueTimeResult;
    typedef struct {
        ScriptBool value;
    } BoolMessage;
    typedef char check_stage_s7_layout[(sizeof(void *) != 4 || (sizeof(StageState7Frame) == 0x20 && sizeof(BoolMessage) == 1)) ? 1 : -1];

    u8 phasePayload;
    BoolMessage legalOnPayload;
    BoolMessage ignoreOnPayload;
    BoolMessage ignoreOffPayload;
    BoolMessage legalOffPayload;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    StageFlagView *flagVars = (StageFlagView *)pSS->m_pScriptVariables;
    StageControllerVariables *vars = (StageControllerVariables *)pSS->m_pScriptVariables;
    StageState7Frame *frame = (StageState7Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flagVars->stageFlags.bits.b5 = 1;
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Stagecontroller_CallMissingPerformers_fc);
        return SC_CONTINUE;
    case 2:
        frame->startIndex = 0;
    case 3:
    case 6:
start_loop:
        if ((s8)frame->startIndex >= 6) {
            goto wait_for_quiet;
        }
        if (vars->arrivedPerformers[(s8)frame->startIndex] != 0) {
            phasePayload = (u8)vars->rehearsalPhase;
            SF.SendScriptCommand(vars->performerScripts[(s8)frame->startIndex],
                MSG_evm03_rehearsal, &phasePayload, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 4:
        frame->startIndex = frame->startIndex + 1;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto start_loop;
    case 5:
        frame->startIndex = frame->startIndex + 1;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto start_loop;
    case 7:
wait_for_quiet:
        pFrame->m_lFunctionIndex = 8;
        return 19.0f;
    case 8:
        SF.SendScriptCommand(vars->choreographer, MSG_evm03_choreographerwantsquiet, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 2.0f;
    case 10:
        __ob_rt_call(pSS, pFrame, 11, &M03_M03_Stagecontroller_StartOperaMusic_fc);
        return SC_CONTINUE;
    case 11:
        ((volatile CurtainArguments *)pFrame->m_pNextVariables)->flags.restoreNoiseLevels = 0;
        __ob_rt_call(pSS, pFrame, 12, &M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_fc);
        return SC_CONTINUE;
    case 12:
        __ob_rt_call(pSS, pFrame, 13, &M03_M03_Stagecontroller_CallArrivedPerformers_fc);
        return SC_CONTINUE;
    case 13:
        __ob_rt_call(pSS, pFrame, 14, &M03_M03_Stagecontroller_ChooseCueTime_fc);
        return SC_CONTINUE;
    case 14:
        pFrame->m_lFunctionIndex = 15;
        frame->rawCueTime = ((const volatile CueTimeResult *)pFrame->m_pNextVariables)->cueTime;
        frame->cueTime = frame->rawCueTime;
        return 1.0f;
    case 15:
    case 16:
    case 17:
    case 20:
        if (frame->cueTime <= ScriptImports.Audio__Getplayposition(vars->musicSound)) {
            goto begin_shooting;
        }
        if (__ob_rt_check_timeout(pSS, 18)) {
            return 0.0f;
        }
    case 18:
        if (ScriptImports.Audio__Getplayposition(vars->musicSound) == 0.0f) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_ActorsLeaveStageState;
            __ob_rt_call_state(pSS, pFrame, 19, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 19:
        pFrame->m_lFunctionIndex = 20;
        return 0.1f;
    case 21:
begin_shooting:
        frame->shootIndex = 0;
    case 22:
    case 25:
shoot_loop:
        if ((s8)frame->shootIndex >= 6) {
            goto notify_deaf;
        }
        if (vars->arrivedPerformers[(s8)frame->shootIndex] != 0) {
            SF.SendScriptCommand(vars->performerScripts[(s8)frame->shootIndex],
                MSG_evm03_actorshootingnow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 23)) {
                return 0.0f;
            }
        }
    case 23:
        frame->shootIndex = frame->shootIndex + 1;
        if (__ob_rt_check_timeout(pSS, 25)) {
            return 0.0f;
        }
        goto shoot_loop;
    case 24:
        frame->shootIndex = frame->shootIndex + 1;
        if (__ob_rt_check_timeout(pSS, 25)) {
            return 0.0f;
        }
        goto shoot_loop;
    case 26:
notify_deaf:
        SF.SendScriptCommand(vars->deafController, MSG_evm03_makedeaf, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 27)) {
            return 0.0f;
        }
    case 27:
        pFrame->m_lFunctionIndex = 28;
        return 1.5f;
    case 28:
        legalOnPayload.value = 1;
        SF.SendScriptCommand(vars->operaSinger, MSG_evm03_legalforhmtoshootnow,
            &legalOnPayload, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 29)) {
            return 0.0f;
        }
    case 29:
        SF.SendScriptCommand(vars->choreographer, MSG_evm03_legalforhmtoshootnow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 30)) {
            return 0.0f;
        }
    case 30:
        if (flagVars->stageFlags.bits.b1) {
            ignoreOnPayload.value = 1;
            SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(),
                MSG_evm03_ignoreweapons, &ignoreOnPayload, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 31)) {
                return 0.0f;
            }
        } else {
            SF.SendScriptCommand(vars->operaSinger, MSG_evm03_singerstartrehearsalcamera, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 32)) {
                return 0.0f;
            }
        case 32:
            ScriptImports.Hm3Gui__Displaypipinfo("/M03/Info/SingerGetsShot");
        }
    case 31:
        pFrame->m_lFunctionIndex = 33;
        return 4.5f;
    case 33:
        ignoreOffPayload.value = 0;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(),
            MSG_evm03_ignoreweapons, &ignoreOffPayload, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 34)) {
            return 0.0f;
        }
    case 34:
        legalOffPayload.value = 0;
        SF.SendScriptCommand(vars->operaSinger, MSG_evm03_legalforhmtoshootnow,
            &legalOffPayload, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 35)) {
            return 0.0f;
        }
    case 35:
        SF.SendScriptCommand(vars->operaSinger, MSG_evm03_hmshouldhavefiredshootnow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 36)) {
            return 0.0f;
        }
    case 36:
        pFrame->m_lFunctionIndex = 37;
        return 4.5f;
    case 37:
        SF.SendScriptCommand(vars->deafController, MSG_evm03_makeundeaf, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 38)) {
            return 0.0f;
        }
    case 38:
        pFrame->m_lFunctionIndex = 39;
        return 200.0f;
    case 39:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_ActorsLeaveStageState;
        __ob_rt_call_state(pSS, pFrame, 40, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 40:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M03_M03_Stagecontroller_ChoreographerCallsActorsState_run(ScriptState *pSS) {
    typedef struct {
        u8 flagByte;
        _Bool scheduledPerformers[6];
        _Bool arrivedPerformers[6];
        s8 reservedCount;
        u8 arrivedCount;
        s8 rehearsalPhase;
        u8 pad10[0x60 - 0x10];
        REF musicSound;
        REF performerScripts[6];
        REF hitmanSuitActorA;
        REF hitmanSuitActorB;
        REF hitmanSuitMauser;
        REF choreographer;
        u8 pad8c[4];
        REF stageTrigger;
        REF assistant;
        u8 pad98[8];
        REF operaSinger;
        REF secretary;
        REF deafController;
    } StageControllerVariables;
    typedef struct {
        LocalVarEntry header;
        volatile u8 performerIndex;
    } StageState8Frame;
    typedef struct {
        ScriptBool value;
    } BoolMessage;

    BoolMessage askFirstPayload;
    BoolMessage askLaterPayload;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Stagecontroller_Variables *flagVars = pSS->m_pScriptVariables;
    StageControllerVariables *vars = (StageControllerVariables *)pSS->m_pScriptVariables;
    StageState8Frame *frame = (StageState8Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (flagVars->performancesComplete) {
            SF.SendScriptCommand(vars->choreographer, MSG_evm03_choreographercallsfive, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            pFrame->m_lFunctionIndex = 3;
            return 6.0f;
        case 3:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_ActorsLeaveStageState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4:
        if (vars->rehearsalPhase == 1) {
            askFirstPayload.value = 1;
            SF.SendScriptCommand(vars->choreographer, MSG_evm03_choreographerasksactors,
                &askFirstPayload, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 1.0f;
        case 6:
            frame->performerIndex = 0;
        case 7:
        case 9:
count_loop:
            if ((s8)frame->performerIndex >= 6) {
                goto enter_rehearsal;
            }
            if (vars->arrivedPerformers[(s8)frame->performerIndex] != 0) {
                vars->arrivedCount++;
            }
        case 8:
            frame->performerIndex = frame->performerIndex + 1;
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
            goto count_loop;
        case 10:
enter_rehearsal:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_PerformanceState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            pFrame->m_lFunctionIndex = 12;
            return 10.0f;
        case 12:
            askLaterPayload.value = 0;
            SF.SendScriptCommand(vars->choreographer, MSG_evm03_choreographerasksactors,
                &askLaterPayload, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 13)) {
                return 0.0f;
            }
        case 13:
            pFrame->m_lFunctionIndex = 14;
            return 4.0f;
        case 14:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_PerformanceState;
            __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 11:
    case 15:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M03_M03_Stagecontroller_StaticImports(ScriptState *pSS) {
}

void M03_M03_Stagecontroller_Initialize(void) {
}

f32 M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels(ScriptState *pSS) {
    typedef struct {
        u8 performancesComplete : 1;
        u8 hitmanInDisguise : 1;
        u8 soundStarted : 1;
        u8 singerDead : 1;
        u8 singerPerforming : 1;
        u8 rehearsalRunning : 1;
        u8 : 2;
        u8 scheduledPerformers[6];
        u8 arrivedPerformers[6];
        s8 arrivalChecks;
        s8 arrivalCheckLimit;
        s8 performance;
        s32 savedNoiseLevels[20];
        s32 sound;
        REF performerScripts[6];
        REF actor4Suit;
        REF actor5Suit;
        REF mauserActorSuit;
        REF performer2;
        REF performer3;
        REF disguiseArea;
        REF mauserActor;
        REF actor4;
        REF actor5;
        REF singer;
        REF importedReference;
        REF deafActor;
        s32 importedValue;
        REF activationList;
        REF rooms;
    } StageControllerVariables;
    typedef char check_stage_controller_variables[(sizeof(void *) != 4 ||
                                                      sizeof(StageControllerVariables) == 0xB8)
            ? 1
            : -1];
    enum { SavedRooms = 20 };
#define CheckSavedRoom(room) \
    do { \
        if (!((room) < SavedRooms)) { \
        } \
    } while (0)
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    StageControllerVariables *variables = pSS->m_pScriptVariables;
    volatile M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_Frame *frame = (volatile M03_M03_Stagecontroller_SaveOrRestoreRoomNoiseLevels_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->roomCount = ScriptImports.Zlist__Getcount(variables->rooms);
        if (frame->restoreNoiseLevels) {
            frame->restoredRoom = 0;
            for (;;) {
            case 2:
            case 4:
                if (frame->restoredRoom >= frame->roomCount) {
                    return __ob_rt_return(pSS);
                }
                frame->restoredRoom;
                pSS->m_Flags |= SC_KEEP_RUNNING;
                ScriptImports.Scene__Setnoiselevel(ScriptImports.Zlist__Getref(variables->rooms, frame->restoredRoom), variables->savedNoiseLevels[frame->restoredRoom]);
                variables->savedNoiseLevels[frame->restoredRoom] = -1;
                pSS->m_Flags &= ~SC_KEEP_RUNNING;
            case 3:
                frame->restoredRoom++;
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            }
        } else {
            frame->silencedRoom = 0;
            for (;;) {
            case 6:
            case 8:
                if (frame->silencedRoom >= frame->roomCount) {
                    return __ob_rt_return(pSS);
                }
                frame->silencedRoom;
                pSS->m_Flags |= SC_KEEP_RUNNING;
                variables->savedNoiseLevels[frame->silencedRoom] = ScriptImports.Scene__Getnoiselevel(ScriptImports.Zlist__Getref(variables->rooms, frame->silencedRoom));
                ScriptImports.Scene__Setnoiselevel(ScriptImports.Zlist__Getref(variables->rooms, frame->silencedRoom), 3);
                pSS->m_Flags &= ~SC_KEEP_RUNNING;
            case 7:
                frame->silencedRoom++;
                if (__ob_rt_check_timeout(pSS, 8)) {
                    return 0.0f;
                }
            }
        }
    case 5:
    case 9:
        break;
    }
    return __ob_rt_return(pSS);
#undef CheckSavedRoom
}

f32 M03_M03_Stagecontroller_ActivateListedObjects(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_ActivateListedObjects_Frame *frame;
    const volatile M03_M03_Stagecontroller_ActivateListedObjects_Frame *vframe;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Stagecontroller_ActivateListedObjects_Frame *)pFrame;
    vframe = (const volatile M03_M03_Stagecontroller_ActivateListedObjects_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        frame->count = ScriptImports.Zlist__Getcount(pScriptVariables->objectList);
        frame->nr = 0;
        for (;;) {
            if ((s8)vframe->nr >= (s8)vframe->count) {
                break;
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->objectList, (s32)(s8)vframe->nr);
            SF.SendCommand(vframe->ref, MSG_activate, NULL, pSS->m_rThis);
            frame->nr = vframe->nr + 1;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontroller_StartOperaMusic(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord stageFlags;
        u8 beforePhase[0x0f - 4];
        s8 rehearsalPhase;
        u8 pad10[0x60 - 0x10];
        REF musicSound;
        u8 pad64[0xa0 - 0x64];
        REF operaSinger;
    } StageMusicVariables;
    typedef struct {
        _Bool isFirstPhase;
        u8 pad1[3];
        REF operaSinger;
        REF stageController;
    } StartOperaMusicPayload;

    StartOperaMusicPayload firstPhasePayload;
    StartOperaMusicPayload laterPhasePayload;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    StageMusicVariables *vars = (StageMusicVariables *)pSS->m_pScriptVariables;
    M03_M03_Stagecontroller_StartOperaMusic_Frame *frame = (M03_M03_Stagecontroller_StartOperaMusic_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        u32 flags;
        volatile StageMusicVariables *vvars = vars;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        flags = vars->stageFlags.word & ~4U;
        vars->stageFlags.word = flags;
        if (vars->rehearsalPhase == 1) {
            REF singer;
            frame->singerScript = SF.FindScriptStateByRef(vars->operaSinger, "m03.m03_operasinger");
            vvars->stageFlags.word |= 0x10U;
            singer = vvars->operaSinger;
            firstPhasePayload.isFirstPhase = 1;
            firstPhasePayload.operaSinger = singer;
            firstPhasePayload.stageController = pSS->m_rThis;
            SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(),
                MSG_m03_startoperamusic, &firstPhasePayload, pSS->m_rThis);
        } else {
            REF singer;
            vvars->stageFlags.word = flags & ~0x10U;
            singer = vvars->operaSinger;
            laterPhasePayload.isFirstPhase = 0;
            laterPhasePayload.operaSinger = singer;
            laterPhasePayload.stageController = pSS->m_rThis;
            SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(),
                MSG_m03_startoperamusic, &laterPhasePayload, pSS->m_rThis);
        }
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        frame->timeoutTime = ScriptImports.Engine__Gettime() + 15.0f;
    }
    case 2:
    case 3:
    case 6:
        if (vars->stageFlags.word & 4U) {
            goto music_started;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        if (frame->timeoutTime < ScriptImports.Engine__Gettime()) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontroller_ActorsLeaveStageState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 0.1f;
    case 7:
music_started:
        vars->stageFlags.word &= ~4U;
        ScriptImports.Silevelcontrol__Audioaddpauseobject(vars->musicSound);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontroller_StopOperaMusic(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontroller_StopOperaMusic_Frame *frame;
    const volatile M03_M03_Stagecontroller_StopOperaMusic_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Stagecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Stagecontroller_StopOperaMusic_Frame *)pFrame;
    vframe = (const volatile M03_M03_Stagecontroller_StopOperaMusic_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->stageFlags & 0x10) {
            frame->operaSingerScript = SF.FindScriptStateByRef(pScriptVariables->operaSinger, "m03.m03_operasinger");
            pSS->m_Flags |= SC_KEEP_RUNNING;
            ScriptImports.Audio__Stopsound(pScriptVariables->musicSound);
            return __ob_rt_alien_call(pSS, vframe->operaSingerScript, pFrame, 2U, &M03_M03_Operasinger_StopSpeech_fc);
        }
        ScriptImports.Audio__Stopsound(pScriptVariables->musicSound);
        break;
    case 2:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Stagecontroller_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Stagecontroller_UnpackStaticResources(ScriptState *pSS) {
}
