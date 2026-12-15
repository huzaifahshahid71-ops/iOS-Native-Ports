#include "openblood/decompiled.h"

#define M11_M11_KAROKECONTROLLER_VARIABLES

const FUNCTIONCONTROLLER M11_M11_Karokecontroller_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_IdleState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_IdleState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_IdleState_run_fc;
const STATECONTROLLER M11_M11_Karokecontroller_IdleState;
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_KaraokeRunningState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_KaraokeRunningState_run_fc;
const STATECONTROLLER M11_M11_Karokecontroller_KaraokeRunningState;
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_root_run_fc;
const STATECONTROLLER M11_M11_Karokecontroller_root;
f32 M11_M11_Karokecontroller_root_enter(ScriptState *pSS);
void M11_M11_Karokecontroller_Imports(ScriptState *pSS);
f32 M11_M11_Karokecontroller_IdleState_enter(ScriptState *pSS);
f32 M11_M11_Karokecontroller_IdleState_destroy(ScriptState *pSS);
f32 M11_M11_Karokecontroller_IdleState_run(ScriptState *pSS);
f32 M11_M11_Karokecontroller_KaraokeRunningState_destroy(ScriptState *pSS);
void M11_M11_Karokecontroller_KaraokeRunningState_on_evm11_stopkaraoke(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Karokecontroller_KaraokeRunningState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Karokecontroller_KaraokeRunningState_run(ScriptState *pSS);
void M11_M11_Karokecontroller_on_evm11_startkaraoke(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Karokecontroller_on_evm11_stopkaraoke(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Karokecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Karokecontroller_root_run(ScriptState *pSS);
void M11_M11_Karokecontroller_StaticImports(ScriptState *pSS);
void M11_M11_Karokecontroller_Initialize(void);
void M11_M11_Karokecontroller_UnpackResources(ScriptState *pSS);
void M11_M11_Karokecontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M11_M11_Karokecontroller_root_enter_fc = { M11_M11_Karokecontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_IdleState_enter_fc = { M11_M11_Karokecontroller_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_IdleState_destroy_fc = { M11_M11_Karokecontroller_IdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_IdleState_run_fc = { M11_M11_Karokecontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_KaraokeRunningState_destroy_fc = { M11_M11_Karokecontroller_KaraokeRunningState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_KaraokeRunningState_run_fc = { M11_M11_Karokecontroller_KaraokeRunningState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Karokecontroller_root_run_fc = { M11_M11_Karokecontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Karokecontroller_root = { &M11_M11_Karokecontroller_root_run_fc, &M11_M11_Karokecontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M11_M11_Karokecontroller_IdleState = { &M11_M11_Karokecontroller_IdleState_run_fc, &M11_M11_Karokecontroller_IdleState_enter_fc, &M11_M11_Karokecontroller_IdleState_destroy_fc, 0, 0, 2, 1, &M11_M11_Karokecontroller_root, 0 };
const STATECONTROLLER M11_M11_Karokecontroller_KaraokeRunningState = { &M11_M11_Karokecontroller_KaraokeRunningState_run_fc, 0, &M11_M11_Karokecontroller_KaraokeRunningState_destroy_fc, M11_M11_Karokecontroller_KaraokeRunningState_messages, 0, 2, 1, &M11_M11_Karokecontroller_root, 0 };
static const SAVEGAMESTATICS M11_M11_Karokecontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Karokecontroller = {
    "M11_M11_Karokecontroller",
    0x0,
    0x0,
    &M11_M11_Karokecontroller_root,
    0,
    0,
    M11_M11_Karokecontroller_ProcessMessage,
    M11_M11_Karokecontroller_Initialize,
    M11_M11_Karokecontroller_statics,
    M11_M11_Karokecontroller_Imports,
    M11_M11_Karokecontroller_StaticImports,
    M11_M11_Karokecontroller_UnpackResources,
    M11_M11_Karokecontroller_UnpackStaticResources,
    0
};

f32 M11_M11_Karokecontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Karokecontroller_Imports(ScriptState *pSS) {
}

f32 M11_M11_Karokecontroller_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Karokecontroller_IdleState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Karokecontroller_IdleState_run(ScriptState *pSS) {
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

f32 M11_M11_Karokecontroller_KaraokeRunningState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm11_stopkaraoke, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Karokecontroller_KaraokeRunningState_on_evm11_stopkaraoke(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Karokecontroller_IdleState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Karokecontroller_KaraokeRunningState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_stopkaraoke:
        M11_M11_Karokecontroller_KaraokeRunningState_on_evm11_stopkaraoke(pSS, msg, pData);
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

f32 M11_M11_Karokecontroller_KaraokeRunningState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (!(ScriptImports.M11Levelcontrol__Karoketimeplayed() >= 145.0f)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.2f;
        }
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Karokecontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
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

void M11_M11_Karokecontroller_on_evm11_startkaraoke(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Karokecontroller_KaraokeRunningState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Karokecontroller_on_evm11_stopkaraoke(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm11_stopkaraoke, NULL, pSS->m_rThis);
}

void M11_M11_Karokecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_evm11_startkaraoke:
        M11_M11_Karokecontroller_on_evm11_startkaraoke(pSS, MSG_evm11_startkaraoke, pData);
        return;
    case MSG_evm11_stopkaraoke:
        M11_M11_Karokecontroller_on_evm11_stopkaraoke(pSS, MSG_evm11_stopkaraoke, pData);
        return;
    }
    return;
}

f32 M11_M11_Karokecontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Karokecontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Karokecontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M11_M11_Karokecontroller_StaticImports(ScriptState *pSS) {
}

void M11_M11_Karokecontroller_Initialize(void) {
}

void M11_M11_Karokecontroller_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Karokecontroller_UnpackStaticResources(ScriptState *pSS) {
}
