#include "openblood/decompiled.h"

#define M03_M03_STAGECONTROLLERDEAF_VARIABLES \
    u32 objectList;

typedef struct {
    M03_M03_STAGECONTROLLERDEAF_VARIABLES
} M03_M03_Stagecontrollerdeaf_Variables;
typedef char check_m03_m03_stagecontrollerdeaf_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontrollerdeaf_Variables) == 0x4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 nr;
    u32 ref;
} M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_Frame;
typedef char check_m03_m03_stagecontrollerdeaf_makeobjectsdeaf_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 nr;
    u32 ref;
} M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_Frame;
typedef char check_m03_m03_stagecontrollerdeaf_makeobjectsundeaf_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_Frame) == 0x1c) ? 1 : -1];

const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_state1_run_fc;
const STATECONTROLLER M03_M03_Stagecontrollerdeaf_state1;
const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_root_run_fc;
const STATECONTROLLER M03_M03_Stagecontrollerdeaf_root;
const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_fc;
f32 M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf(ScriptState *pSS);
f32 M03_M03_Stagecontrollerdeaf_root_enter(ScriptState *pSS);
void M03_M03_Stagecontrollerdeaf_Imports(ScriptState *pSS);
f32 M03_M03_Stagecontrollerdeaf_state1_run(ScriptState *pSS);
void M03_M03_Stagecontrollerdeaf_on_evm03_makedeaf(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontrollerdeaf_on_evm03_makeundeaf(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Stagecontrollerdeaf_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Stagecontrollerdeaf_root_run(ScriptState *pSS);
void M03_M03_Stagecontrollerdeaf_StaticImports(ScriptState *pSS);
void M03_M03_Stagecontrollerdeaf_Initialize(void);
void M03_M03_Stagecontrollerdeaf_UnpackResources(ScriptState *pSS);
void M03_M03_Stagecontrollerdeaf_UnpackStaticResources(ScriptState *pSS);
f32 M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf(ScriptState *pSS);

const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_fc = { M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf, sizeof(M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_Frame, nr), 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_root_enter_fc = { M03_M03_Stagecontrollerdeaf_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_state1_run_fc = { M03_M03_Stagecontrollerdeaf_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_root_run_fc = { M03_M03_Stagecontrollerdeaf_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_fc = { M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf, sizeof(M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_Frame), SC_LOCALS_SIZE(M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_Frame, nr), 0 };
const STATECONTROLLER M03_M03_Stagecontrollerdeaf_root = { &M03_M03_Stagecontrollerdeaf_root_run_fc, &M03_M03_Stagecontrollerdeaf_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M03_M03_Stagecontrollerdeaf_state1 = { &M03_M03_Stagecontrollerdeaf_state1_run_fc, 0, 0, 0, 0, 2, 1, &M03_M03_Stagecontrollerdeaf_root, 0 };
static const SCRIPTIMPORT M03_M03_Stagecontrollerdeaf_properties[] = { { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Stagecontrollerdeaf_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Stagecontrollerdeaf = {
    "M03_M03_Stagecontrollerdeaf",
    sizeof(M03_M03_Stagecontrollerdeaf_Variables),
    0x0,
    &M03_M03_Stagecontrollerdeaf_root,
    0,
    0,
    M03_M03_Stagecontrollerdeaf_ProcessMessage,
    M03_M03_Stagecontrollerdeaf_Initialize,
    M03_M03_Stagecontrollerdeaf_statics,
    M03_M03_Stagecontrollerdeaf_Imports,
    M03_M03_Stagecontrollerdeaf_StaticImports,
    M03_M03_Stagecontrollerdeaf_UnpackResources,
    M03_M03_Stagecontrollerdeaf_UnpackStaticResources,
    M03_M03_Stagecontrollerdeaf_properties
};

f32 M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_Frame *frame;
    const volatile M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_Frame *vframe;
    M03_M03_Stagecontrollerdeaf_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_Frame *)pFrame;
    vframe = (const volatile M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->nr = 0;
        for (;;) {
        case 2:
        case 5:
            if (vframe->nr >= ScriptImports.Zlist__Getcount(pScriptVariables->objectList)) {
                return __ob_rt_return(pSS);
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->objectList, vframe->nr);
            SF.SendScriptCommand(vframe->ref, MSG_makedeaf, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Stagecontrollerdeaf_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Stagecontrollerdeaf_Imports(ScriptState *pSS) {
    SF.Input(pSS->m_pScriptVariables, 4);
}

f32 M03_M03_Stagecontrollerdeaf_state1_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1000.0f;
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

void M03_M03_Stagecontrollerdeaf_on_evm03_makedeaf(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 7, &M03_M03_Stagecontrollerdeaf_MakeObjectsDeaf_fc);
    SF.Free(callFrame);
}

void M03_M03_Stagecontrollerdeaf_on_evm03_makeundeaf(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 8, &M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_fc);
    SF.Free(callFrame);
}

void M03_M03_Stagecontrollerdeaf_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_evm03_makedeaf:
        M03_M03_Stagecontrollerdeaf_on_evm03_makedeaf(pSS, MSG_evm03_makedeaf, pData);
        return;
    case MSG_evm03_makeundeaf:
        M03_M03_Stagecontrollerdeaf_on_evm03_makeundeaf(pSS, MSG_evm03_makeundeaf, pData);
        return;
    }
    return;
}

f32 M03_M03_Stagecontrollerdeaf_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Stagecontrollerdeaf_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Stagecontrollerdeaf_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M03_M03_Stagecontrollerdeaf_StaticImports(ScriptState *pSS) {
}

void M03_M03_Stagecontrollerdeaf_Initialize(void) {
}

void M03_M03_Stagecontrollerdeaf_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Stagecontrollerdeaf_UnpackStaticResources(ScriptState *pSS) {
}

f32 M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_Frame *frame;
    const volatile M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_Frame *vframe;
    M03_M03_Stagecontrollerdeaf_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_Frame *)pFrame;
    vframe = (const volatile M03_M03_Stagecontrollerdeaf_MakeObjectsUndeaf_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->nr = 0;
        for (;;) {
        case 2:
        case 5:
            if (vframe->nr >= ScriptImports.Zlist__Getcount(pScriptVariables->objectList)) {
                return __ob_rt_return(pSS);
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->objectList, vframe->nr);
            SF.SendScriptCommand(vframe->ref, MSG_unmakedeaf, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}
