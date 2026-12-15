#include "openblood/decompiled.h"
#include "payloads.h"

#define M12_M12_SECURITYXRAY_VARIABLES \
    REF moveFrom; \
    REF moveTo; \
    REF item; \
    REF carrier; \
    REF checkpointGuard; \
    REF backupGuard; \
    REF importedRef18; \
    REF importedRef1C; \
    REF clearanceReceiver;

typedef struct {
    M12_M12_SECURITYXRAY_VARIABLES
} M12_M12_Securityxray_Variables;
typedef char check_m12_m12_securityxray_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Securityxray_Variables) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 pause;
    REF item;
} M12_M12_Securityxray_ScanItemState_run_Frame;
typedef char check_m12_m12_securityxray_scanitemstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Securityxray_ScanItemState_run_Frame) == 0x1c) ? 1 : -1];

const FUNCTIONCONTROLLER M12_M12_Securityxray_ScanItemState_run_fc;
const STATECONTROLLER M12_M12_Securityxray_ScanItemState;
const FUNCTIONCONTROLLER M12_M12_Securityxray_IdleState_run_fc;
const STATECONTROLLER M12_M12_Securityxray_IdleState;
const FUNCTIONCONTROLLER M12_M12_Securityxray_root_run_fc;
const STATECONTROLLER M12_M12_Securityxray_root;
f32 M12_M12_Securityxray_ScanItemState_run(ScriptState *pSS);
void M12_M12_Securityxray_Imports(ScriptState *pSS);
f32 M12_M12_Securityxray_IdleState_run(ScriptState *pSS);
void M12_M12_Securityxray_on_message_b2d(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Securityxray_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Securityxray_root_run(ScriptState *pSS);
void M12_M12_Securityxray_StaticImports(ScriptState *pSS);
void M12_M12_Securityxray_Initialize(void);
void M12_M12_Securityxray_UnpackResources(ScriptState *pSS);
void M12_M12_Securityxray_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Securityxray_ScanItemState_run_fc = { M12_M12_Securityxray_ScanItemState_run, sizeof(M12_M12_Securityxray_ScanItemState_run_Frame), SC_LOCALS_SIZE(M12_M12_Securityxray_ScanItemState_run_Frame, pause), 0 };
const FUNCTIONCONTROLLER M12_M12_Securityxray_IdleState_run_fc = { M12_M12_Securityxray_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securityxray_root_run_fc = { M12_M12_Securityxray_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Securityxray_root = { &M12_M12_Securityxray_root_run_fc, 0, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Securityxray_ScanItemState = { &M12_M12_Securityxray_ScanItemState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Securityxray_root, 0 };
const STATECONTROLLER M12_M12_Securityxray_IdleState = { &M12_M12_Securityxray_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Securityxray_root, 0 };
static const SCRIPTIMPORT M12_M12_Securityxray_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Securityxray_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Securityxray = {
    "M12_M12_Securityxray",
    sizeof(M12_M12_Securityxray_Variables),
    0x0,
    &M12_M12_Securityxray_root,
    0,
    0,
    M12_M12_Securityxray_ProcessMessage,
    M12_M12_Securityxray_Initialize,
    M12_M12_Securityxray_statics,
    M12_M12_Securityxray_Imports,
    M12_M12_Securityxray_StaticImports,
    M12_M12_Securityxray_UnpackResources,
    M12_M12_Securityxray_UnpackStaticResources,
    M12_M12_Securityxray_properties
};

f32 M12_M12_Securityxray_ScanItemState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    REF suitcase;
    REF clearedItem;
    LocalVarEntry *pFrame;
    volatile M12_M12_Securityxray_ScanItemState_run_Frame *vframe;
    LocalVarEntry *allocated;
    const M12_M12_Securityxray_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Securityxray_ScanItemState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->item = variables->item;
        ScriptImports.Item__Enablepickup(variables->item, 0);
        vframe->pause =
            ScriptImports.Item__Getowner(variables->item) == ScriptImports.Silevelcontrol__Gethitman() ? 0.96f : 0.0f;
        ScriptImports.M12Levelcontrol__Moveobject(variables->item, variables->moveFrom, variables->moveTo, 5.0f,
            vframe->pause);
        pFrame->m_lFunctionIndex = 2;
        return 3.5f;
    case 2:
        if (ScriptImports.Hm3Weapon__Isdetectable(variables->item)) {
            if (ScriptImports.Item__Containmetallicweapons(variables->item)) {
                if (variables->carrier == ScriptImports.Silevelcontrol__Gethitman()) {
                    SF.SendScriptCommand(variables->checkpointGuard, MSG_m12_attackhitman, NULL, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 3)) {
                        return 0.0f;
                    }
                case 3:
                    SF.SendScriptCommand(variables->backupGuard, MSG_m12_attackhitman, NULL, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 4)) {
                        return 0.0f;
                    }
                case 4:;
                } else {
                    SF.SendScriptCommand(variables->checkpointGuard, MSG_m12_busttourist, NULL, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 5)) {
                        return 0.0f;
                    }
                case 5:
                    suitcase = variables->item;
                    SF.SendScriptCommand(variables->backupGuard, MSG_m12_takesuitcase, &suitcase, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 6)) {
                        return 0.0f;
                    }
                case 6:;
                }
            } else if (variables->carrier != ScriptImports.Silevelcontrol__Gethitman()) {
                clearedItem = variables->item;
                SF.SendScriptCommand(variables->clearanceReceiver, MSG_m12_xrayok, &clearedItem, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 7)) {
                    return 0.0f;
                }
            case 7:;
            }
        }
        ScriptImports.Item__Enablepickup(variables->item, 1);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Securityxray_IdleState;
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

void M12_M12_Securityxray_Imports(ScriptState *pSS) {
    M12_M12_Securityxray_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->importedRef18, sizeof(pScriptVariables->importedRef18));
    SF.Input(&pScriptVariables->importedRef1C, sizeof(pScriptVariables->importedRef1C));
    SF.Input(&pScriptVariables->moveFrom, sizeof(pScriptVariables->moveFrom));
    SF.Input(&pScriptVariables->moveTo, sizeof(pScriptVariables->moveTo));
    SF.Input(&pScriptVariables->clearanceReceiver, sizeof(pScriptVariables->clearanceReceiver));
    SF.Input(&pScriptVariables->checkpointGuard, sizeof(pScriptVariables->checkpointGuard));
    SF.Input(&pScriptVariables->backupGuard, sizeof(pScriptVariables->backupGuard));
}

f32 M12_M12_Securityxray_IdleState_run(ScriptState *pSS) {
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

void M12_M12_Securityxray_on_message_b2d(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m12_doxray_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M12_M12_Securityxray_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->item = payload->item;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Securityxray_ScanItemState;
    pScriptVariables->carrier = payload->carrier;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Securityxray_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_m12_doxray:
        M12_M12_Securityxray_on_message_b2d(pSS, msg, pData);
        return;
    }
}

f32 M12_M12_Securityxray_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Securityxray_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Securityxray_StaticImports(ScriptState *pSS) {
}

void M12_M12_Securityxray_Initialize(void) {
}

void M12_M12_Securityxray_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Securityxray_UnpackStaticResources(ScriptState *pSS) {
}
