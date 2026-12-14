#include "openblood/decompiled.h"

#define M12_M12_SPRINKLERCONTROLLER_VARIABLES \
    REF sprinklers;

typedef struct {
    M12_M12_SPRINKLERCONTROLLER_VARIABLES
} M12_M12_Sprinklercontroller_Variables;
typedef char check_m12_m12_sprinklercontroller_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Sprinklercontroller_Variables) == 0x4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 index;
    u8 unknown15[3];
    REF sprinkler;
} M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_Frame;
typedef char check_m12_m12_sprinklercontroller_deactivatesprinklersstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_Frame) == 0x1c) ? 1 : -1];

const FUNCTIONCONTROLLER M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_fc;
const STATECONTROLLER M12_M12_Sprinklercontroller_DeactivateSprinklersState;
const FUNCTIONCONTROLLER M12_M12_Sprinklercontroller_IdleState_run_fc;
const STATECONTROLLER M12_M12_Sprinklercontroller_IdleState;
const FUNCTIONCONTROLLER M12_M12_Sprinklercontroller_root_run_fc;
const STATECONTROLLER M12_M12_Sprinklercontroller_root;
f32 M12_M12_Sprinklercontroller_DeactivateSprinklersState_run(ScriptState *pSS);
void M12_M12_Sprinklercontroller_Imports(ScriptState *pSS);
f32 M12_M12_Sprinklercontroller_IdleState_run(ScriptState *pSS);
void M12_M12_Sprinklercontroller_on_message_868(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Sprinklercontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Sprinklercontroller_root_run(ScriptState *pSS);
void M12_M12_Sprinklercontroller_StaticImports(ScriptState *pSS);
void M12_M12_Sprinklercontroller_Initialize(void);
void M12_M12_Sprinklercontroller_UnpackResources(ScriptState *pSS);
void M12_M12_Sprinklercontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_fc = { M12_M12_Sprinklercontroller_DeactivateSprinklersState_run, sizeof(M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_Frame), SC_LOCALS_SIZE(M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_Frame, index), 0 };
const FUNCTIONCONTROLLER M12_M12_Sprinklercontroller_IdleState_run_fc = { M12_M12_Sprinklercontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Sprinklercontroller_root_run_fc = { M12_M12_Sprinklercontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Sprinklercontroller_root = { &M12_M12_Sprinklercontroller_root_run_fc, 0, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Sprinklercontroller_DeactivateSprinklersState = { &M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Sprinklercontroller_root, 0 };
const STATECONTROLLER M12_M12_Sprinklercontroller_IdleState = { &M12_M12_Sprinklercontroller_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Sprinklercontroller_root, 0 };
static const SCRIPTIMPORT M12_M12_Sprinklercontroller_properties[] = { { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Sprinklercontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Sprinklercontroller = {
    "M12_M12_Sprinklercontroller",
    sizeof(M12_M12_Sprinklercontroller_Variables),
    0x0,
    &M12_M12_Sprinklercontroller_root,
    0,
    0,
    M12_M12_Sprinklercontroller_ProcessMessage,
    M12_M12_Sprinklercontroller_Initialize,
    M12_M12_Sprinklercontroller_statics,
    M12_M12_Sprinklercontroller_Imports,
    M12_M12_Sprinklercontroller_StaticImports,
    M12_M12_Sprinklercontroller_UnpackResources,
    M12_M12_Sprinklercontroller_UnpackStaticResources,
    M12_M12_Sprinklercontroller_properties
};

f32 M12_M12_Sprinklercontroller_DeactivateSprinklersState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M12_M12_Sprinklercontroller_Variables *variables;
    M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_Frame *arguments;
    const volatile M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_Frame *saved;
    s8 index;

    pFrame = __ob_rt_frame(pSS);
    arguments = (M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_Frame *)pFrame;
    saved = (const volatile M12_M12_Sprinklercontroller_DeactivateSprinklersState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        arguments->index = 0;
        for (;;) {
        case 2:
        case 5:
            index = saved->index;
            if (index >= ScriptImports.Zlist__Getcount(variables->sprinklers)) {
                break;
            }
            arguments->sprinkler = ScriptImports.Zlist__Getref(variables->sprinklers, saved->index);
            {
                REF sender = ((const volatile ScriptState *)pSS)->m_rThis;
                REF recipient = saved->sprinkler;
                SF.SendCommand(recipient, MSG_deactivate, NULL, sender);
            }
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            arguments->index = saved->index + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Sprinklercontroller_IdleState;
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

void M12_M12_Sprinklercontroller_Imports(ScriptState *pSS) {
    SF.Input(pSS->m_pScriptVariables, 4);
}

f32 M12_M12_Sprinklercontroller_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 100.0f;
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

void M12_M12_Sprinklercontroller_on_message_868(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Sprinklercontroller_DeactivateSprinklersState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Sprinklercontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_activate:
        M12_M12_Sprinklercontroller_on_message_868(pSS, msg, pData);
        return;
    }
}

f32 M12_M12_Sprinklercontroller_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Sprinklercontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Sprinklercontroller_StaticImports(ScriptState *pSS) {
}

void M12_M12_Sprinklercontroller_Initialize(void) {
}

void M12_M12_Sprinklercontroller_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Sprinklercontroller_UnpackStaticResources(ScriptState *pSS) {
}
