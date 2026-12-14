#include "openblood/decompiled.h"

#define M11_M11_PYRORIGCONTROLLER_VARIABLES \
    u32 rig;

typedef struct {
    M11_M11_PYRORIGCONTROLLER_VARIABLES
} M11_M11_Pyrorigcontroller_Variables;
typedef char check_m11_m11_pyrorigcontroller_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrorigcontroller_Variables) == 0x4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 x;
    f32 y;
    f32 z;
} M11_M11_Pyrorigcontroller_ActivateRigState_destroy_Frame;
typedef char check_m11_m11_pyrorigcontroller_activaterigstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrorigcontroller_ActivateRigState_destroy_Frame) == 0x20) ? 1 : -1];

const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_IdleState_run_fc;
const STATECONTROLLER M11_M11_Pyrorigcontroller_IdleState;
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_ActivateRigState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_ActivateRigState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_ActivateRigState_run_fc;
const STATECONTROLLER M11_M11_Pyrorigcontroller_ActivateRigState;
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_root_run_fc;
const STATECONTROLLER M11_M11_Pyrorigcontroller_root;
f32 M11_M11_Pyrorigcontroller_root_enter(ScriptState *pSS);
void M11_M11_Pyrorigcontroller_Imports(ScriptState *pSS);
f32 M11_M11_Pyrorigcontroller_IdleState_run(ScriptState *pSS);
void M11_M11_Pyrorigcontroller_on_message_aeb(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrorigcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Pyrorigcontroller_ActivateRigState_enter(ScriptState *pSS);
f32 M11_M11_Pyrorigcontroller_ActivateRigState_destroy(ScriptState *pSS);
f32 M11_M11_Pyrorigcontroller_ActivateRigState_run(ScriptState *pSS);
f32 M11_M11_Pyrorigcontroller_root_run(ScriptState *pSS);
void M11_M11_Pyrorigcontroller_StaticImports(ScriptState *pSS);
void M11_M11_Pyrorigcontroller_Initialize(void);
void M11_M11_Pyrorigcontroller_UnpackResources(ScriptState *pSS);
void M11_M11_Pyrorigcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_root_enter_fc = { M11_M11_Pyrorigcontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_IdleState_run_fc = { M11_M11_Pyrorigcontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_ActivateRigState_enter_fc = { M11_M11_Pyrorigcontroller_ActivateRigState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_ActivateRigState_destroy_fc = { M11_M11_Pyrorigcontroller_ActivateRigState_destroy, sizeof(M11_M11_Pyrorigcontroller_ActivateRigState_destroy_Frame), SC_LOCALS_SIZE(M11_M11_Pyrorigcontroller_ActivateRigState_destroy_Frame, x), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_ActivateRigState_run_fc = { M11_M11_Pyrorigcontroller_ActivateRigState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrorigcontroller_root_run_fc = { M11_M11_Pyrorigcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Pyrorigcontroller_root = { &M11_M11_Pyrorigcontroller_root_run_fc, &M11_M11_Pyrorigcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M11_M11_Pyrorigcontroller_IdleState = { &M11_M11_Pyrorigcontroller_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrorigcontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrorigcontroller_ActivateRigState = { &M11_M11_Pyrorigcontroller_ActivateRigState_run_fc, &M11_M11_Pyrorigcontroller_ActivateRigState_enter_fc, &M11_M11_Pyrorigcontroller_ActivateRigState_destroy_fc, 0, 0, 2, 1, &M11_M11_Pyrorigcontroller_root, 0 };
static const SCRIPTIMPORT M11_M11_Pyrorigcontroller_properties[] = { { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Pyrorigcontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Pyrorigcontroller = {
    "M11_M11_Pyrorigcontroller",
    sizeof(M11_M11_Pyrorigcontroller_Variables),
    0x0,
    &M11_M11_Pyrorigcontroller_root,
    0,
    0,
    M11_M11_Pyrorigcontroller_ProcessMessage,
    M11_M11_Pyrorigcontroller_Initialize,
    M11_M11_Pyrorigcontroller_statics,
    M11_M11_Pyrorigcontroller_Imports,
    M11_M11_Pyrorigcontroller_StaticImports,
    M11_M11_Pyrorigcontroller_UnpackResources,
    M11_M11_Pyrorigcontroller_UnpackStaticResources,
    M11_M11_Pyrorigcontroller_properties
};

f32 M11_M11_Pyrorigcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Pyrorigcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->rig, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Pyrorigcontroller_Imports(ScriptState *pSS) {
    SF.Input(pSS->m_pScriptVariables, 4);
}

f32 M11_M11_Pyrorigcontroller_IdleState_run(ScriptState *pSS) {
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

void M11_M11_Pyrorigcontroller_on_message_aeb(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrorigcontroller_ActivateRigState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrorigcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_evm11_pyrovalvefixed:
        M11_M11_Pyrorigcontroller_on_message_aeb(pSS, msg, pData);
        return;
    }
}

f32 M11_M11_Pyrorigcontroller_ActivateRigState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Pyrorigcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->rig, MSG_activate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Pyrorigcontroller_ActivateRigState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Pyrorigcontroller_ActivateRigState_destroy_Frame *frame;
    volatile M11_M11_Pyrorigcontroller_ActivateRigState_destroy_Frame *vframe;
    M11_M11_Pyrorigcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Pyrorigcontroller_ActivateRigState_destroy_Frame *)pFrame;
    vframe = (volatile M11_M11_Pyrorigcontroller_ActivateRigState_destroy_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposition((v3 *)&frame->x, pScriptVariables->rig);
        vframe->y = (f32)(vframe->y - 1000.0f);
        ScriptImports.Zgeom__Setposition(pScriptVariables->rig, vframe->x, vframe->y, vframe->z);
        SF.SendCommand(pScriptVariables->rig, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Pyrorigcontroller_ActivateRigState_run(ScriptState *pSS) {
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
        return 3.0f;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrorigcontroller_IdleState;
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

f32 M11_M11_Pyrorigcontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrorigcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrorigcontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M11_M11_Pyrorigcontroller_StaticImports(ScriptState *pSS) {
}

void M11_M11_Pyrorigcontroller_Initialize(void) {
}

void M11_M11_Pyrorigcontroller_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Pyrorigcontroller_UnpackStaticResources(ScriptState *pSS) {
}
