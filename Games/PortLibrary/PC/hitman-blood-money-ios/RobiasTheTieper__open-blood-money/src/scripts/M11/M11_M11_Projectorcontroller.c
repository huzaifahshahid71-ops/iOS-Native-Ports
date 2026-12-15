#include "openblood/decompiled.h"

#define M11_M11_PROJECTORCONTROLLER_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 flag0_0 : 1; \
            u8 projectorTurnedOn : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 soundHandle; \
    REF projector; \
    s32 projectorSound; \
    REF firstGeom; \
    REF secondGeom; \
    REF thirdGeom; \
    s32 soundEmitter; \
    REF lightBeam;

typedef struct {
    M11_M11_PROJECTORCONTROLLER_VARIABLES
} M11_M11_Projectorcontroller_Variables;
typedef char check_m11_m11_projectorcontroller_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Projectorcontroller_Variables) == 0x24) ? 1 : -1];

const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_ProjectorIdleState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_ProjectorIdleState_run_fc;
const STATECONTROLLER M11_M11_Projectorcontroller_ProjectorIdleState;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_LightBeamOffState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_LightBeamOffState_run_fc;
const STATECONTROLLER M11_M11_Projectorcontroller_LightBeamOffState;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_root_run_fc;
const STATECONTROLLER M11_M11_Projectorcontroller_root;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOffProjectorState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOffProjectorState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOffProjectorState_run_fc;
const STATECONTROLLER M11_M11_Projectorcontroller_TurnOffProjectorState;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOnProjectorState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOnProjectorState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOnProjectorState_run_fc;
const STATECONTROLLER M11_M11_Projectorcontroller_TurnOnProjectorState;
f32 M11_M11_Projectorcontroller_root_enter(ScriptState *pSS);
void M11_M11_Projectorcontroller_Imports(ScriptState *pSS);
f32 M11_M11_Projectorcontroller_ProjectorIdleState_enter(ScriptState *pSS);
f32 M11_M11_Projectorcontroller_ProjectorIdleState_run(ScriptState *pSS);
void M11_M11_Projectorcontroller_on_evm11_projectorturnedoff(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Projectorcontroller_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Projectorcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Projectorcontroller_LightBeamOffState_destroy(ScriptState *pSS);
f32 M11_M11_Projectorcontroller_LightBeamOffState_run(ScriptState *pSS);
f32 M11_M11_Projectorcontroller_root_run(ScriptState *pSS);
void M11_M11_Projectorcontroller_StaticImports(ScriptState *pSS);
void M11_M11_Projectorcontroller_Initialize(void);
f32 M11_M11_Projectorcontroller_TurnOffProjectorState_enter(ScriptState *pSS);
f32 M11_M11_Projectorcontroller_TurnOffProjectorState_destroy(ScriptState *pSS);
f32 M11_M11_Projectorcontroller_TurnOffProjectorState_run(ScriptState *pSS);
f32 M11_M11_Projectorcontroller_TurnOnProjectorState_enter(ScriptState *pSS);
f32 M11_M11_Projectorcontroller_TurnOnProjectorState_destroy(ScriptState *pSS);
f32 M11_M11_Projectorcontroller_TurnOnProjectorState_run(ScriptState *pSS);
void M11_M11_Projectorcontroller_UnpackResources(ScriptState *pSS);
void M11_M11_Projectorcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_root_enter_fc = { M11_M11_Projectorcontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_ProjectorIdleState_enter_fc = { M11_M11_Projectorcontroller_ProjectorIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_ProjectorIdleState_run_fc = { M11_M11_Projectorcontroller_ProjectorIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_LightBeamOffState_destroy_fc = { M11_M11_Projectorcontroller_LightBeamOffState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_LightBeamOffState_run_fc = { M11_M11_Projectorcontroller_LightBeamOffState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_root_run_fc = { M11_M11_Projectorcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOffProjectorState_enter_fc = { M11_M11_Projectorcontroller_TurnOffProjectorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOffProjectorState_destroy_fc = { M11_M11_Projectorcontroller_TurnOffProjectorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOffProjectorState_run_fc = { M11_M11_Projectorcontroller_TurnOffProjectorState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOnProjectorState_enter_fc = { M11_M11_Projectorcontroller_TurnOnProjectorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOnProjectorState_destroy_fc = { M11_M11_Projectorcontroller_TurnOnProjectorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Projectorcontroller_TurnOnProjectorState_run_fc = { M11_M11_Projectorcontroller_TurnOnProjectorState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Projectorcontroller_root = { &M11_M11_Projectorcontroller_root_run_fc, &M11_M11_Projectorcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M11_M11_Projectorcontroller_ProjectorIdleState = { &M11_M11_Projectorcontroller_ProjectorIdleState_run_fc, &M11_M11_Projectorcontroller_ProjectorIdleState_enter_fc, 0, 0, 0, 2, 1, &M11_M11_Projectorcontroller_root, 0 };
const STATECONTROLLER M11_M11_Projectorcontroller_LightBeamOffState = { &M11_M11_Projectorcontroller_LightBeamOffState_run_fc, 0, &M11_M11_Projectorcontroller_LightBeamOffState_destroy_fc, 0, 0, 2, 1, &M11_M11_Projectorcontroller_root, 0 };
const STATECONTROLLER M11_M11_Projectorcontroller_TurnOffProjectorState = { &M11_M11_Projectorcontroller_TurnOffProjectorState_run_fc, &M11_M11_Projectorcontroller_TurnOffProjectorState_enter_fc, &M11_M11_Projectorcontroller_TurnOffProjectorState_destroy_fc, 0, 0, 2, 1, &M11_M11_Projectorcontroller_root, 0 };
const STATECONTROLLER M11_M11_Projectorcontroller_TurnOnProjectorState = { &M11_M11_Projectorcontroller_TurnOnProjectorState_run_fc, &M11_M11_Projectorcontroller_TurnOnProjectorState_enter_fc, &M11_M11_Projectorcontroller_TurnOnProjectorState_destroy_fc, 0, 0, 2, 1, &M11_M11_Projectorcontroller_root, 0 };
static const SCRIPTIMPORT M11_M11_Projectorcontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Projectorcontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Projectorcontroller = {
    "M11_M11_Projectorcontroller",
    sizeof(M11_M11_Projectorcontroller_Variables),
    0x0,
    &M11_M11_Projectorcontroller_root,
    0,
    0,
    M11_M11_Projectorcontroller_ProcessMessage,
    M11_M11_Projectorcontroller_Initialize,
    M11_M11_Projectorcontroller_statics,
    M11_M11_Projectorcontroller_Imports,
    M11_M11_Projectorcontroller_StaticImports,
    M11_M11_Projectorcontroller_UnpackResources,
    M11_M11_Projectorcontroller_UnpackStaticResources,
    M11_M11_Projectorcontroller_properties
};

f32 M11_M11_Projectorcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Projectorcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->soundHandle = 0;
        pScriptVariables->projectorTurnedOn = 0;
        pScriptVariables->flag0_0 = 1;
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->firstGeom);
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->secondGeom);
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->thirdGeom);
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->lightBeam);
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Projectorcontroller_Imports(ScriptState *pSS) {
    M11_M11_Projectorcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->projector, sizeof(pScriptVariables->projector));
    SF.Input(&pScriptVariables->firstGeom, sizeof(pScriptVariables->firstGeom));
    SF.Input(&pScriptVariables->secondGeom, sizeof(pScriptVariables->secondGeom));
    SF.Input(&pScriptVariables->thirdGeom, sizeof(pScriptVariables->thirdGeom));
    SF.Input(&pScriptVariables->lightBeam, sizeof(pScriptVariables->lightBeam));
    SF.Input(&pScriptVariables->soundEmitter, sizeof(pScriptVariables->soundEmitter));
    SF.Input(&pScriptVariables->projectorSound, sizeof(pScriptVariables->projectorSound));
}

f32 M11_M11_Projectorcontroller_ProjectorIdleState_enter(ScriptState *pSS) {
    typedef union {
        u32 flags;
        struct {
            u32 operated : 1;
            u32 beamActive : 1;
        } bits;
    } ProjectorControl;
    typedef struct {
        ProjectorControl control;
        s32 projectorSound;
        REF projector;
        s32 soundResource;
        REF projectedGeoms[3];
        REF soundSource;
        REF lightBeam;
    } ProjectorVariables;
    typedef char check_projector_layout[(sizeof(void *) != 4 || sizeof(ProjectorVariables) == 0x24) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ProjectorVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->control.flags & 2) {
            variables->control.bits.beamActive = 0;
            ScriptImports.Zgeom__Makeinactive(variables->lightBeam);
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Projectorcontroller_ProjectorIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return SC_SUSPEND;
    case 2:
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

void M11_M11_Projectorcontroller_on_evm11_projectorturnedoff(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Projectorcontroller_TurnOffProjectorState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Projectorcontroller_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Projectorcontroller_TurnOnProjectorState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Projectorcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_evm11_projectorturnedon:
        M11_M11_Projectorcontroller_on_evm11_projectorturnedon(pSS, MSG_evm11_projectorturnedon, pData);
        return;
    case MSG_evm11_projectorturnedoff:
        M11_M11_Projectorcontroller_on_evm11_projectorturnedoff(pSS, MSG_evm11_projectorturnedoff, pData);
        return;
    }
    return;
}

f32 M11_M11_Projectorcontroller_LightBeamOffState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Projectorcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->lightBeam);
        pScriptVariables->projectorTurnedOn = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Projectorcontroller_LightBeamOffState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 8.0f;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Projectorcontroller_ProjectorIdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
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

f32 M11_M11_Projectorcontroller_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Projectorcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Projectorcontroller_ProjectorIdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M11_M11_Projectorcontroller_StaticImports(ScriptState *pSS) {
}

void M11_M11_Projectorcontroller_Initialize(void) {
}

f32 M11_M11_Projectorcontroller_TurnOffProjectorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Projectorcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->flags & 1) {
            ScriptImports.M11Levelcontrol__Operateprojector(pScriptVariables->projector);
        }
        pScriptVariables->flag0_0 = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Projectorcontroller_TurnOffProjectorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Projectorcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.M11Levelcontrol__Startprojector(0);
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->firstGeom);
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->secondGeom);
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->thirdGeom);
        ScriptImports.Audio__Stopsound(pScriptVariables->soundHandle);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Projectorcontroller_TurnOffProjectorState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 0.8f;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Projectorcontroller_LightBeamOffState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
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

f32 M11_M11_Projectorcontroller_TurnOnProjectorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Projectorcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.M11Levelcontrol__Operateprojector(pScriptVariables->projector);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Projectorcontroller_TurnOnProjectorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Projectorcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.M11Levelcontrol__Startprojector(1);
        ScriptImports.Zgeom__Makeactive(pScriptVariables->firstGeom);
        ScriptImports.Zgeom__Makeactive(pScriptVariables->secondGeom);
        ScriptImports.Zgeom__Makeactive(pScriptVariables->thirdGeom);
        ScriptImports.Zgeom__Makeactive(pScriptVariables->lightBeam);
        pScriptVariables->soundHandle = ScriptImports.Audio__Playsound3D(pScriptVariables->projectorSound, pScriptVariables->soundEmitter);
        pScriptVariables->projectorTurnedOn = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Projectorcontroller_TurnOnProjectorState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 0.8f;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Projectorcontroller_ProjectorIdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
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

void M11_M11_Projectorcontroller_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Projectorcontroller_UnpackStaticResources(ScriptState *pSS) {
}
