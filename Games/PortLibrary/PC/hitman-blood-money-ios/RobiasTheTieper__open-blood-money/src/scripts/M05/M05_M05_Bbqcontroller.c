#include "openblood/decompiled.h"

#define M05_M05_BBQCONTROLLER_VARIABLES \
    s32 soundHandle; \
    REF activationTarget; \
    s32 geomRef; \
    s32 resourceId;

typedef struct {
    M05_M05_BBQCONTROLLER_VARIABLES
} M05_M05_Bbqcontroller_Variables;
typedef char check_m05_m05_bbqcontroller_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Bbqcontroller_Variables) == 0x10) ? 1 : -1];

const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnLargeState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnLargeState_run_fc;
const STATECONTROLLER M05_M05_Bbqcontroller_BurnLargeState;
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnSmallState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnSmallState_run_fc;
const STATECONTROLLER M05_M05_Bbqcontroller_BurnSmallState;
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnedOutState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnedOutState_run_fc;
const STATECONTROLLER M05_M05_Bbqcontroller_BurnedOutState;
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_root_run_fc;
const STATECONTROLLER M05_M05_Bbqcontroller_root;
f32 M05_M05_Bbqcontroller_BurnLargeState_destroy(ScriptState *pSS);
f32 M05_M05_Bbqcontroller_BurnLargeState_run(ScriptState *pSS);
f32 M05_M05_Bbqcontroller_BurnSmallState_destroy(ScriptState *pSS);
f32 M05_M05_Bbqcontroller_BurnSmallState_run(ScriptState *pSS);
f32 M05_M05_Bbqcontroller_root_enter(ScriptState *pSS);
void M05_M05_Bbqcontroller_Imports(ScriptState *pSS);
f32 M05_M05_Bbqcontroller_BurnedOutState_enter(ScriptState *pSS);
f32 M05_M05_Bbqcontroller_BurnedOutState_run(ScriptState *pSS);
void M05_M05_Bbqcontroller_on_m05_bbqburnlarge(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Bbqcontroller_on_m05_bbqburnsmall(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Bbqcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Bbqcontroller_root_run(ScriptState *pSS);
void M05_M05_Bbqcontroller_StaticImports(ScriptState *pSS);
void M05_M05_Bbqcontroller_Initialize(void);
void M05_M05_Bbqcontroller_UnpackResources(ScriptState *pSS);
void M05_M05_Bbqcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnLargeState_destroy_fc = { M05_M05_Bbqcontroller_BurnLargeState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnLargeState_run_fc = { M05_M05_Bbqcontroller_BurnLargeState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnSmallState_destroy_fc = { M05_M05_Bbqcontroller_BurnSmallState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnSmallState_run_fc = { M05_M05_Bbqcontroller_BurnSmallState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_root_enter_fc = { M05_M05_Bbqcontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnedOutState_enter_fc = { M05_M05_Bbqcontroller_BurnedOutState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_BurnedOutState_run_fc = { M05_M05_Bbqcontroller_BurnedOutState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Bbqcontroller_root_run_fc = { M05_M05_Bbqcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Bbqcontroller_root = { &M05_M05_Bbqcontroller_root_run_fc, &M05_M05_Bbqcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M05_M05_Bbqcontroller_BurnLargeState = { &M05_M05_Bbqcontroller_BurnLargeState_run_fc, 0, &M05_M05_Bbqcontroller_BurnLargeState_destroy_fc, 0, 0, 2, 1, &M05_M05_Bbqcontroller_root, 0 };
const STATECONTROLLER M05_M05_Bbqcontroller_BurnSmallState = { &M05_M05_Bbqcontroller_BurnSmallState_run_fc, 0, &M05_M05_Bbqcontroller_BurnSmallState_destroy_fc, 0, 0, 2, 1, &M05_M05_Bbqcontroller_root, 0 };
const STATECONTROLLER M05_M05_Bbqcontroller_BurnedOutState = { &M05_M05_Bbqcontroller_BurnedOutState_run_fc, &M05_M05_Bbqcontroller_BurnedOutState_enter_fc, 0, 0, 0, 2, 1, &M05_M05_Bbqcontroller_root, 0 };
static const SCRIPTIMPORT M05_M05_Bbqcontroller_properties[] = { { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Bbqcontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Bbqcontroller = {
    "M05_M05_Bbqcontroller",
    sizeof(M05_M05_Bbqcontroller_Variables),
    0x0,
    &M05_M05_Bbqcontroller_root,
    0,
    0,
    M05_M05_Bbqcontroller_ProcessMessage,
    M05_M05_Bbqcontroller_Initialize,
    M05_M05_Bbqcontroller_statics,
    M05_M05_Bbqcontroller_Imports,
    M05_M05_Bbqcontroller_StaticImports,
    M05_M05_Bbqcontroller_UnpackResources,
    M05_M05_Bbqcontroller_UnpackStaticResources,
    M05_M05_Bbqcontroller_properties
};

f32 M05_M05_Bbqcontroller_BurnLargeState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Bbqcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->activationTarget, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pScriptVariables->soundHandle = 0;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Bbqcontroller_BurnLargeState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Bbqcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm05_bbqfire, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pScriptVariables->soundHandle = ScriptImports.Audio__Playsound3D(pScriptVariables->resourceId, pScriptVariables->geomRef);
        pFrame->m_lFunctionIndex = 3;
        return 16.0f;
    case 3:
        ScriptImports.Audio__Stopsound(pScriptVariables->soundHandle);
        SF.SendCommand(pScriptVariables->activationTarget, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 30.0f;
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Bbqcontroller_BurnedOutState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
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

f32 M05_M05_Bbqcontroller_BurnSmallState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Bbqcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->activationTarget, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Bbqcontroller_BurnSmallState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Bbqcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        SF.SendCommand(pScriptVariables->activationTarget, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 15.0f;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Bbqcontroller_BurnedOutState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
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

f32 M05_M05_Bbqcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Bbqcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->soundHandle = 0;
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Bbqcontroller_Imports(ScriptState *pSS) {
    M05_M05_Bbqcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->resourceId, sizeof(pScriptVariables->resourceId));
    SF.Input(&pScriptVariables->geomRef, sizeof(pScriptVariables->geomRef));
    SF.Input(&pScriptVariables->activationTarget, sizeof(pScriptVariables->activationTarget));
}

f32 M05_M05_Bbqcontroller_BurnedOutState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Bbqcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->activationTarget, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Bbqcontroller_BurnedOutState_run(ScriptState *pSS) {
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

void M05_M05_Bbqcontroller_on_m05_bbqburnlarge(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Bbqcontroller_BurnLargeState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M05_M05_Bbqcontroller_on_m05_bbqburnsmall(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Bbqcontroller_BurnSmallState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M05_M05_Bbqcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_m05_bbqburnsmall:
        M05_M05_Bbqcontroller_on_m05_bbqburnsmall(pSS, MSG_m05_bbqburnsmall, pData);
        return;
    case MSG_m05_bbqburnlarge:
        M05_M05_Bbqcontroller_on_m05_bbqburnlarge(pSS, MSG_m05_bbqburnlarge, pData);
        return;
    }
    return;
}

f32 M05_M05_Bbqcontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Bbqcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Bbqcontroller_BurnedOutState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M05_M05_Bbqcontroller_StaticImports(ScriptState *pSS) {
}

void M05_M05_Bbqcontroller_Initialize(void) {
}

void M05_M05_Bbqcontroller_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Bbqcontroller_UnpackStaticResources(ScriptState *pSS) {
}
