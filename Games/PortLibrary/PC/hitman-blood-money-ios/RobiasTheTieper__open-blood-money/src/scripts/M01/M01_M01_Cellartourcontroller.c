#include "openblood/decompiled.h"
#include "payloads.h"

#define M01_M01_CELLARTOURCONTROLLER_VARIABLES \
    s32 touristCount;

typedef struct {
    M01_M01_CELLARTOURCONTROLLER_VARIABLES
} M01_M01_Cellartourcontroller_Variables;
typedef char check_m01_m01_cellartourcontroller_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourcontroller_Variables) == 0x4) ? 1 : -1];

const FUNCTIONCONTROLLER M01_M01_Cellartourcontroller_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourcontroller_state1_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourcontroller_state1_run_fc;
const STATECONTROLLER M01_M01_Cellartourcontroller_state1;
const FUNCTIONCONTROLLER M01_M01_Cellartourcontroller_root_run_fc;
const STATECONTROLLER M01_M01_Cellartourcontroller_root;
f32 M01_M01_Cellartourcontroller_root_enter(ScriptState *pSS);
void M01_M01_Cellartourcontroller_Imports(ScriptState *pSS);
f32 M01_M01_Cellartourcontroller_state1_enter(ScriptState *pSS);
f32 M01_M01_Cellartourcontroller_state1_run(ScriptState *pSS);
void M01_M01_Cellartourcontroller_on_m01_resettouristcount(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellartourcontroller_on_m01_touristcount(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellartourcontroller_on_m01_touristready(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellartourcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellartourcontroller_root_run(ScriptState *pSS);
void M01_M01_Cellartourcontroller_StaticImports(ScriptState *pSS);
void M01_M01_Cellartourcontroller_Initialize(void);
void M01_M01_Cellartourcontroller_UnpackResources(ScriptState *pSS);
void M01_M01_Cellartourcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M01_M01_Cellartourcontroller_root_enter_fc = { M01_M01_Cellartourcontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourcontroller_state1_enter_fc = { M01_M01_Cellartourcontroller_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourcontroller_state1_run_fc = { M01_M01_Cellartourcontroller_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourcontroller_root_run_fc = { M01_M01_Cellartourcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M01_M01_Cellartourcontroller_root = { &M01_M01_Cellartourcontroller_root_run_fc, &M01_M01_Cellartourcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M01_M01_Cellartourcontroller_state1 = { &M01_M01_Cellartourcontroller_state1_run_fc, &M01_M01_Cellartourcontroller_state1_enter_fc, 0, 0, 0, 2, 1, &M01_M01_Cellartourcontroller_root, 0 };
static const SAVEGAMESTATICS M01_M01_Cellartourcontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Cellartourcontroller = {
    "M01_M01_Cellartourcontroller",
    sizeof(M01_M01_Cellartourcontroller_Variables),
    0x0,
    &M01_M01_Cellartourcontroller_root,
    0,
    0,
    M01_M01_Cellartourcontroller_ProcessMessage,
    M01_M01_Cellartourcontroller_Initialize,
    M01_M01_Cellartourcontroller_statics,
    M01_M01_Cellartourcontroller_Imports,
    M01_M01_Cellartourcontroller_StaticImports,
    M01_M01_Cellartourcontroller_UnpackResources,
    M01_M01_Cellartourcontroller_UnpackStaticResources,
    0
};

f32 M01_M01_Cellartourcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->touristCount = 0;
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Cellartourcontroller_Imports(ScriptState *pSS) {
}

f32 M01_M01_Cellartourcontroller_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourcontroller_state1_run(ScriptState *pSS) {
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

void M01_M01_Cellartourcontroller_on_m01_resettouristcount(ScriptState *pSS, ZMSG msg, void *pData) {
    ((M01_M01_Cellartourcontroller_Variables *)pSS->m_pScriptVariables)->touristCount = 0;
}

void M01_M01_Cellartourcontroller_on_m01_touristcount(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m01_touristcount_Payload *payload = pData;
    struct {
        s32 count;
        u32 reserved;
    } message = { 0 };

    message.count = ((M01_M01_Cellartourcontroller_Variables *)pSS->m_pScriptVariables)->touristCount;
    SF.SendScriptCommand(payload->receiver, MSG_m01_touristcount, &message, pSS->m_rThis);
}

void M01_M01_Cellartourcontroller_on_m01_touristready(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Cellartourcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->touristCount++;
}

void M01_M01_Cellartourcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_m01_touristcount:
        M01_M01_Cellartourcontroller_on_m01_touristcount(pSS, msg, pData);
        return;
    case MSG_m01_resettouristcount:
        M01_M01_Cellartourcontroller_on_m01_resettouristcount(pSS, msg, pData);
        return;
    case MSG_m01_touristready:
        M01_M01_Cellartourcontroller_on_m01_touristready(pSS, msg, pData);
        return;
    }
    return;
}

f32 M01_M01_Cellartourcontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cellartourcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cellartourcontroller_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M01_M01_Cellartourcontroller_StaticImports(ScriptState *pSS) {
}

void M01_M01_Cellartourcontroller_Initialize(void) {
}

void M01_M01_Cellartourcontroller_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Cellartourcontroller_UnpackStaticResources(ScriptState *pSS) {
}
