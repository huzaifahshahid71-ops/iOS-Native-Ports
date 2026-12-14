#include "openblood/decompiled.h"
#include "payloads.h"
#include "M08_Foodcyclecontroller.h"

typedef struct {
    LocalVarEntry header;
    s32 nr;
    s32 nr2;
    u32 ref;
    u32 ref2;
} M08_Foodcyclecontroller_root_enter_Frame;
typedef char check_m08_foodcyclecontroller_root_enter_frame[(sizeof(void *) != 4 || sizeof(M08_Foodcyclecontroller_root_enter_Frame) == 0x24) ? 1 : -1];

const FUNCTIONCONTROLLER M08_Foodcyclecontroller_root_enter_fc;
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_EnablePickupForKey_fc;
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_IdleState_run_fc;
const STATECONTROLLER M08_Foodcyclecontroller_IdleState;
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_HideTrays_fc;
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_root_run_fc;
const STATECONTROLLER M08_Foodcyclecontroller_root;
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_ShowEmptyTrays_fc;
f32 M08_Foodcyclecontroller_root_enter(ScriptState *pSS);
f32 M08_Foodcyclecontroller_EnablePickupForKey(ScriptState *pSS);
f32 M08_Foodcyclecontroller_IdleState_run(ScriptState *pSS);
f32 M08_Foodcyclecontroller_HideTrays(ScriptState *pSS);
void M08_Foodcyclecontroller_Imports(ScriptState *pSS);
void M08_Foodcyclecontroller_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Foodcyclecontroller_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Foodcyclecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Foodcyclecontroller_root_run(ScriptState *pSS);
void M08_Foodcyclecontroller_StaticImports(ScriptState *pSS);
void M08_Foodcyclecontroller_Initialize(void);
f32 M08_Foodcyclecontroller_ShowEmptyTrays(ScriptState *pSS);
void M08_Foodcyclecontroller_UnpackResources(ScriptState *pSS);
void M08_Foodcyclecontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M08_Foodcyclecontroller_root_enter_fc = { M08_Foodcyclecontroller_root_enter, sizeof(M08_Foodcyclecontroller_root_enter_Frame), SC_LOCALS_SIZE(M08_Foodcyclecontroller_root_enter_Frame, nr), 0 };
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_EnablePickupForKey_fc = { M08_Foodcyclecontroller_EnablePickupForKey, sizeof(M08_Foodcyclecontroller_EnablePickupForKey_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_IdleState_run_fc = { M08_Foodcyclecontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_HideTrays_fc = { M08_Foodcyclecontroller_HideTrays, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_root_run_fc = { M08_Foodcyclecontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Foodcyclecontroller_ShowEmptyTrays_fc = { M08_Foodcyclecontroller_ShowEmptyTrays, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M08_Foodcyclecontroller_root = { &M08_Foodcyclecontroller_root_run_fc, &M08_Foodcyclecontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M08_Foodcyclecontroller_IdleState = { &M08_Foodcyclecontroller_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M08_Foodcyclecontroller_root, 0 };
static const SCRIPTIMPORT M08_Foodcyclecontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M08_Foodcyclecontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_Foodcyclecontroller = {
    "M08_Foodcyclecontroller",
    sizeof(M08_Foodcyclecontroller_Variables),
    0x0,
    &M08_Foodcyclecontroller_root,
    0,
    0,
    M08_Foodcyclecontroller_ProcessMessage,
    M08_Foodcyclecontroller_Initialize,
    M08_Foodcyclecontroller_statics,
    M08_Foodcyclecontroller_Imports,
    M08_Foodcyclecontroller_StaticImports,
    M08_Foodcyclecontroller_UnpackResources,
    M08_Foodcyclecontroller_UnpackStaticResources,
    M08_Foodcyclecontroller_properties
};

f32 M08_Foodcyclecontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M08_Foodcyclecontroller_root_enter_Frame *vframe;
    LocalVarEntry *child;
    M08_Foodcyclecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M08_Foodcyclecontroller_root_enter_Frame *)pFrame;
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
        pScriptVariables->trackedItem = 0;
        pScriptVariables->firstItem = 0;
        pScriptVariables->controllerFlags |= 3;
        pScriptVariables->secondItem = 0;
        vframe->nr = 0;
        for (;;) {
        case 2:
        case 4:
            if (vframe->nr >= ScriptImports.Zlist__Getcount(pScriptVariables->itemList)) {
                break;
            }
            vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->itemList, vframe->nr);
            ScriptImports.Item__Hideitem(vframe->ref2);
        case 3:
            vframe->nr++;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        vframe->nr2 = 0;
        for (;;) {
        case 6:
        case 8:
            if (vframe->nr2 >= ScriptImports.Zlist__Getcount(pScriptVariables->objectList)) {
                break;
            }
            vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->objectList, vframe->nr2);
            ScriptImports.Item__Hideitem(vframe->ref);
        case 7:
            vframe->nr2++;
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        }
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M08_Foodcyclecontroller_HideTrays_fc);
        return SC_CONTINUE;
    case 10:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Foodcyclecontroller_EnablePickupForKey(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Foodcyclecontroller_Variables *variables = pSS->m_pScriptVariables;
    volatile M08_Foodcyclecontroller_EnablePickupForKey_Frame *frame = (volatile M08_Foodcyclecontroller_EnablePickupForKey_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->pickupKey == variables->firstPickupKey) {
            variables->firstPickupEnabled = 1;
            ScriptImports.Item__Enablepickup(variables->firstItem, 1);
        } else if (frame->pickupKey == variables->secondPickupKey) {
            variables->secondPickupEnabled = 1;
            ScriptImports.Item__Enablepickup(variables->secondItem, 1);
        }
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Foodcyclecontroller_IdleState_run(ScriptState *pSS) {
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

f32 M08_Foodcyclecontroller_HideTrays(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Foodcyclecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->firstTray, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
        case 2:
            SF.SendCommand(pScriptVariables->secondTray, MSG_actionhide, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
            return __ob_rt_return(pSS);
        }
        return 0.0f;
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

void M08_Foodcyclecontroller_Imports(ScriptState *pSS) {
    M08_Foodcyclecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->objectList, sizeof(pScriptVariables->objectList));
    SF.Input(&pScriptVariables->itemList, sizeof(pScriptVariables->itemList));
    SF.Input(&pScriptVariables->firstPickupKey, sizeof(pScriptVariables->firstPickupKey));
    SF.Input(&pScriptVariables->secondPickupKey, sizeof(pScriptVariables->secondPickupKey));
    SF.Input(&pScriptVariables->firstTray, sizeof(pScriptVariables->firstTray));
    SF.Input(&pScriptVariables->secondTray, sizeof(pScriptVariables->secondTray));
    SF.Input(&pScriptVariables->importedRef20, sizeof(pScriptVariables->importedRef20));
}

void M08_Foodcyclecontroller_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_itemplaced_Payload *payload = pData;
    LocalVarEntry *callFrame;
    s32 trayObject;
    M08_Foodcyclecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    trayObject = payload->trayObject;
    if (trayObject == pScriptVariables->firstTray) {
        pScriptVariables->firstItem = payload->item;
        __ob_rt_call(pSS, callFrame, 5, &M08_Foodcyclecontroller_HideTrays_fc);
free_call_frame:
        SF.Free(callFrame);
        return;
    }
    if (trayObject == pScriptVariables->secondTray) {
        pScriptVariables->secondItem = payload->item;
        __ob_rt_call(pSS, callFrame, 6, &M08_Foodcyclecontroller_HideTrays_fc);
    }
    goto free_call_frame;
}

void M08_Foodcyclecontroller_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_itemwatch_Payload *payload = pData;
    LocalVarEntry *callFrame;
    s32 watchedItem;
    s32 item;
    M08_Foodcyclecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    item = payload->item;
    if (item == 0) {
        watchedItem = payload->actor;
        if (watchedItem == pScriptVariables->trackedItem) {
            pScriptVariables->trackedItem = 0;
show_empty_trays:
            __ob_rt_call(pSS, callFrame, 3, &M08_Foodcyclecontroller_ShowEmptyTrays_fc);
free_call_frame:
            SF.Free(callFrame);
            return;
        }
        if (watchedItem == pScriptVariables->firstItem) {
            pScriptVariables->firstItem = 0;
            goto show_empty_trays;
        }
        if (watchedItem == pScriptVariables->secondItem) {
            pScriptVariables->secondItem = 0;
            goto show_empty_trays;
        }
        goto show_empty_trays;
    } else {
        if (item == 1) {
            __ob_rt_call(pSS, callFrame, 4, &M08_Foodcyclecontroller_HideTrays_fc);
        }
    }
    goto free_call_frame;
}

void M08_Foodcyclecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_itemwatch:
        M08_Foodcyclecontroller_on_itemwatch(pSS, MSG_itemwatch, pData);
        return;
    case MSG_itemplaced:
        M08_Foodcyclecontroller_on_itemplaced(pSS, MSG_itemplaced, pData);
        return;
    }
    return;
}

typedef union {
    M08_Foodcyclecontroller_root_enter_Frame M08_Foodcyclecontroller_root_enter;
    ScriptStateTransitionFrame stateChange;
} M08_Foodcyclecontroller_root_run_Children;

f32 M08_Foodcyclecontroller_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M08_Foodcyclecontroller_root_run_Children));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M08_Foodcyclecontroller_root_enter_fc);
        return SC_CONTINUE;
    case 3:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    case 4:
        stateChangeFrame = SF.Alloc(sizeof(M08_Foodcyclecontroller_root_run_Children));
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Foodcyclecontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M08_Foodcyclecontroller_StaticImports(ScriptState *pSS) {
}

void M08_Foodcyclecontroller_Initialize(void) {
}

f32 M08_Foodcyclecontroller_ShowEmptyTrays(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M08_Foodcyclecontroller_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->firstItem == 0) {
            SF.SendCommand(variables->firstTray, MSG_actionshow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        if (variables->secondItem == 0) {
            SF.SendCommand(variables->secondTray, MSG_actionshow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
        break;
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

void M08_Foodcyclecontroller_UnpackResources(ScriptState *pSS) {
}

void M08_Foodcyclecontroller_UnpackStaticResources(ScriptState *pSS) {
}
