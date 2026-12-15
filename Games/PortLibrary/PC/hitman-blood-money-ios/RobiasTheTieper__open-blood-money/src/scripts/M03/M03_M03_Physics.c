#include "openblood/decompiled.h"

#define M03_M03_PHYSICS_VARIABLES \
    u32 releasePositionRef; \
    REF rigidBody; \
    s32 refToBreak;

typedef struct {
    M03_M03_PHYSICS_VARIABLES
} M03_M03_Physics_Variables;
typedef char check_m03_m03_physics_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Physics_Variables) == 0xc) ? 1 : -1];

const FUNCTIONCONTROLLER M03_M03_Physics_state1_run_fc;
const STATECONTROLLER M03_M03_Physics_state1;
const FUNCTIONCONTROLLER M03_M03_Physics_root_run_fc;
const STATECONTROLLER M03_M03_Physics_root;
void M03_M03_Physics_Imports(ScriptState *pSS);
f32 M03_M03_Physics_state1_run(ScriptState *pSS);
void M03_M03_Physics_on_m03_physicvelocity(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Physics_on_physicreleasebone(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Physics_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Physics_root_run(ScriptState *pSS);
void M03_M03_Physics_StaticImports(ScriptState *pSS);
void M03_M03_Physics_Initialize(void);
void M03_M03_Physics_UnpackResources(ScriptState *pSS);
void M03_M03_Physics_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M03_M03_Physics_state1_run_fc = { M03_M03_Physics_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Physics_root_run_fc = { M03_M03_Physics_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M03_M03_Physics_root = { &M03_M03_Physics_root_run_fc, 0, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M03_M03_Physics_state1 = { &M03_M03_Physics_state1_run_fc, 0, 0, 0, 0, 2, 1, &M03_M03_Physics_root, 0 };
static const SCRIPTIMPORT M03_M03_Physics_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Physics_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Physics = {
    "M03_M03_Physics",
    sizeof(M03_M03_Physics_Variables),
    0x0,
    &M03_M03_Physics_root,
    0,
    0,
    M03_M03_Physics_ProcessMessage,
    M03_M03_Physics_Initialize,
    M03_M03_Physics_statics,
    M03_M03_Physics_Imports,
    M03_M03_Physics_StaticImports,
    M03_M03_Physics_UnpackResources,
    M03_M03_Physics_UnpackStaticResources,
    M03_M03_Physics_properties
};

void M03_M03_Physics_Imports(ScriptState *pSS) {
    M03_M03_Physics_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->releasePositionRef, sizeof(pScriptVariables->releasePositionRef));
    SF.Input(&pScriptVariables->refToBreak, sizeof(pScriptVariables->refToBreak));
    SF.Input(&pScriptVariables->rigidBody, sizeof(pScriptVariables->rigidBody));
}

f32 M03_M03_Physics_state1_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1.0f;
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

void M03_M03_Physics_on_m03_physicvelocity(ScriptState *pSS, ZMSG msg, void *pData) {
    const M03_M03_Physics_Variables *variables = pSS->m_pScriptVariables;
    v3 velocity;
    f32 rotationZ;

    ScriptImports.Math__Vreset(&velocity);
    rotationZ = (f32)ScriptImports.Engine__Randomrange(5, 15);
    if (rotationZ < 10.0f) {
        rotationZ = -rotationZ;
    }
    SF.SendCommand(variables->rigidBody, MSG_activate, NULL, pSS->m_rThis);
    ScriptImports.Physics__Setvelocity((s32)variables->rigidBody, 0.0f, 0.0f, rotationZ, &velocity);
}

void M03_M03_Physics_on_physicreleasebone(ScriptState *pSS, ZMSG msg, void *pData) {
    v3 position;
    u32 sourceObject;
    M03_M03_Physics_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    sourceObject = pScriptVariables->releasePositionRef;
    if ((sourceObject != 0) && (pScriptVariables->refToBreak != 0)) {
        ScriptImports.Zgeom__Getposition(&position, sourceObject);
        ScriptImports.Physics__Releasebone(pScriptVariables->refToBreak, &position, 100.0f);
    }
}

void M03_M03_Physics_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_m03_physicvelocity:
        M03_M03_Physics_on_m03_physicvelocity(pSS, msg, pData);
        return;
    case MSG_physicreleasebone:
        M03_M03_Physics_on_physicreleasebone(pSS, msg, pData);
        return;
    }
    return;
}

f32 M03_M03_Physics_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Physics_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M03_M03_Physics_StaticImports(ScriptState *pSS) {
}

void M03_M03_Physics_Initialize(void) {
}

void M03_M03_Physics_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Physics_UnpackStaticResources(ScriptState *pSS) {
}
