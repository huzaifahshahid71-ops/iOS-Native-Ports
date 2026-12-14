#include "openblood/decompiled.h"
#include "M04_M04_Levelcontrol.h"


extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M04_M04_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Levelcontrol_state1_run_fc;
const STATECONTROLLER M04_M04_Levelcontrol_state1;
const FUNCTIONCONTROLLER M04_M04_Levelcontrol_root_run_fc;
const STATECONTROLLER M04_M04_Levelcontrol_root;
f32 M04_M04_Levelcontrol_root_enter(ScriptState *pSS);
void M04_M04_Levelcontrol_Imports(ScriptState *pSS);
f32 M04_M04_Levelcontrol_state1_run(ScriptState *pSS);
f32 M04_M04_Levelcontrol_root_run(ScriptState *pSS);
void M04_M04_Levelcontrol_StaticImports(ScriptState *pSS);
void M04_M04_Levelcontrol_Initialize(void);
void M04_M04_Levelcontrol_UnpackResources(ScriptState *pSS);
void M04_M04_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M04_M04_Levelcontrol_root_enter_fc = { M04_M04_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Levelcontrol_state1_run_fc = { M04_M04_Levelcontrol_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Levelcontrol_root_run_fc = { M04_M04_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M04_M04_Levelcontrol_root = { &M04_M04_Levelcontrol_root_run_fc, &M04_M04_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M04_M04_Levelcontrol_state1 = { &M04_M04_Levelcontrol_state1_run_fc, 0, 0, 0, 0, 2, 2, &M04_M04_Levelcontrol_root, 0 };
static const SAVEGAMESTATICS M04_M04_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Levelcontrol = {
    "M04_M04_Levelcontrol",
    sizeof(M04_M04_Levelcontrol_Variables),
    0x0,
    &M04_M04_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    0,
    0,
    M04_M04_Levelcontrol_Initialize,
    M04_M04_Levelcontrol_statics,
    M04_M04_Levelcontrol_Imports,
    M04_M04_Levelcontrol_StaticImports,
    M04_M04_Levelcontrol_UnpackResources,
    M04_M04_Levelcontrol_UnpackStaticResources,
    0
};

f32 M04_M04_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Levelcontrol_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->patient = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Levelcontrol_Imports(ScriptState *pSS) {
    Alllevels_Levelcontrol_Imports(pSS);
}

f32 M04_M04_Levelcontrol_state1_run(ScriptState *pSS) {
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

f32 M04_M04_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Levelcontrol_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M04_M04_Levelcontrol_Initialize(void) {
}

void M04_M04_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
