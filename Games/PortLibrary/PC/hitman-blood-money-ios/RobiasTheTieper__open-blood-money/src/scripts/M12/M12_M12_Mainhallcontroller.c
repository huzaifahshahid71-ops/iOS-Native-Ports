#include "openblood/decompiled.h"

#define M12_M12_MAINHALLCONTROLLER_VARIABLES \
    s32 mainHallMessageCount; \
    s32 activateCount; \
    s32 insideEnterCount; \
    REF firstObjectList; \
    REF secondObjectList;

typedef struct {
    M12_M12_MAINHALLCONTROLLER_VARIABLES
} M12_M12_Mainhallcontroller_Variables;
typedef char check_m12_m12_mainhallcontroller_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Mainhallcontroller_Variables) == 0x14) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad[3];
    s32 nr;
    u32 ref;
    u32 ref2;
} M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame;
typedef char check_m12_m12_mainhallcontroller_sendmainhallcommandstolistedobjects_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame) == 0x24) ? 1 : -1];

const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_IdleState_run_fc;
const STATECONTROLLER M12_M12_Mainhallcontroller_IdleState;
const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_fc;
const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_root_run_fc;
const STATECONTROLLER M12_M12_Mainhallcontroller_root;
const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_InsideMainHallState_run_fc;
const STATECONTROLLER M12_M12_Mainhallcontroller_InsideMainHallState;
f32 M12_M12_Mainhallcontroller_root_enter(ScriptState *pSS);
void M12_M12_Mainhallcontroller_Imports(ScriptState *pSS);
f32 M12_M12_Mainhallcontroller_IdleState_run(ScriptState *pSS);
void M12_M12_Mainhallcontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mainhallcontroller_on_m12_mainhall(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mainhallcontroller_on_m12_mainhallactivate(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects(ScriptState *pSS);
void M12_M12_Mainhallcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Mainhallcontroller_root_run(ScriptState *pSS);
void M12_M12_Mainhallcontroller_StaticImports(ScriptState *pSS);
void M12_M12_Mainhallcontroller_Initialize(void);
void M12_M12_Mainhallcontroller_UnpackResources(ScriptState *pSS);
void M12_M12_Mainhallcontroller_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Mainhallcontroller_InsideMainHallState_run(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_root_enter_fc = { M12_M12_Mainhallcontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_IdleState_run_fc = { M12_M12_Mainhallcontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_fc = { M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects, sizeof(M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame), SC_LOCALS_SIZE(M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame, nr), 0 };
const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_root_run_fc = { M12_M12_Mainhallcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mainhallcontroller_InsideMainHallState_run_fc = { M12_M12_Mainhallcontroller_InsideMainHallState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Mainhallcontroller_root = { &M12_M12_Mainhallcontroller_root_run_fc, &M12_M12_Mainhallcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Mainhallcontroller_IdleState = { &M12_M12_Mainhallcontroller_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Mainhallcontroller_root, 0 };
const STATECONTROLLER M12_M12_Mainhallcontroller_InsideMainHallState = { &M12_M12_Mainhallcontroller_InsideMainHallState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Mainhallcontroller_root, 0 };
static const SCRIPTIMPORT M12_M12_Mainhallcontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Mainhallcontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Mainhallcontroller = {
    "M12_M12_Mainhallcontroller",
    sizeof(M12_M12_Mainhallcontroller_Variables),
    0x0,
    &M12_M12_Mainhallcontroller_root,
    0,
    0,
    M12_M12_Mainhallcontroller_ProcessMessage,
    M12_M12_Mainhallcontroller_Initialize,
    M12_M12_Mainhallcontroller_statics,
    M12_M12_Mainhallcontroller_Imports,
    M12_M12_Mainhallcontroller_StaticImports,
    M12_M12_Mainhallcontroller_UnpackResources,
    M12_M12_Mainhallcontroller_UnpackStaticResources,
    M12_M12_Mainhallcontroller_properties
};

f32 M12_M12_Mainhallcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Mainhallcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->insideEnterCount = 0;
        pScriptVariables->mainHallMessageCount = 0;
        pScriptVariables->activateCount = 0;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Mainhallcontroller_Imports(ScriptState *pSS) {
    M12_M12_Mainhallcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->secondObjectList, sizeof(pScriptVariables->secondObjectList));
    SF.Input(&pScriptVariables->firstObjectList, sizeof(pScriptVariables->firstObjectList));
}

f32 M12_M12_Mainhallcontroller_IdleState_run(ScriptState *pSS) {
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

typedef union {
    M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Mainhallcontroller_on_checkinsideenter_Children;

void M12_M12_Mainhallcontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame *stateFrame;
    s32 insideEnterCount;
    M12_M12_Mainhallcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(M12_M12_Mainhallcontroller_on_checkinsideenter_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    insideEnterCount = pScriptVariables->insideEnterCount + 1;
    pScriptVariables->insideEnterCount = insideEnterCount;
    if (insideEnterCount == 3) {
        stateFrame->frameFlags |= 1;
        __ob_rt_call(pSS, &stateFrame->header, 2, &M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_fc);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Mainhallcontroller_InsideMainHallState;
        __ob_rt_call_state(pSS, &stateFrame->header, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M12_M12_Mainhallcontroller_on_m12_mainhall(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Mainhallcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->mainHallMessageCount++;
}

void M12_M12_Mainhallcontroller_on_m12_mainhallactivate(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame *callFrame;
    s32 activateCount;
    M12_M12_Mainhallcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    activateCount = pScriptVariables->activateCount + 1;
    pScriptVariables->activateCount = activateCount;
    if (activateCount == pScriptVariables->mainHallMessageCount) {
        callFrame->frameFlags &= 0xFE;
        __ob_rt_call(pSS, &callFrame->header, 4, &M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_fc);
    }
    SF.Free(callFrame);
}

f32 M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects(ScriptState *pSS) {
    struct {
        u32 word0;
        u32 word1;
    } messageData;
    LocalVarEntry *pFrame;
    M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame *frame;
    volatile M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame *vframe;
    s32 resume;
    u32 self;
    M12_M12_Mainhallcontroller_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame *)pFrame;
    vframe = (volatile M12_M12_Mainhallcontroller_SendMainHallCommandsToListedObjects_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->nr = 0;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        for (;;) {
            if (vframe->nr >= ScriptImports.Zlist__Getcount(pScriptVariables->secondObjectList)) {
                break;
            }
            vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->firstObjectList, vframe->nr);
            vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->secondObjectList, vframe->nr);
            if (*(volatile u8 *)&frame->frameFlags & 1) {
                self = pSS->m_rThis;
                messageData.word0 = self;
                messageData.word1 = vframe->ref2;
                SF.SendScriptCommand(vframe->ref, MSG_m12_mainhall, &messageData, self);
            } else {
                SF.SendScriptCommand(vframe->ref, MSG_m12_mainhallactivate, NULL, pSS->m_rThis);
            }
            vframe->nr++;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Mainhallcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_checkinsideenter:
        M12_M12_Mainhallcontroller_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m12_mainhallactivate:
        M12_M12_Mainhallcontroller_on_m12_mainhallactivate(pSS, msg, pData);
        return;
    case MSG_m12_mainhall:
        M12_M12_Mainhallcontroller_on_m12_mainhall(pSS, msg, pData);
        return;
    }
    return;
}

f32 M12_M12_Mainhallcontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Mainhallcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Mainhallcontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Mainhallcontroller_StaticImports(ScriptState *pSS) {
}

void M12_M12_Mainhallcontroller_Initialize(void) {
}

void M12_M12_Mainhallcontroller_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Mainhallcontroller_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Mainhallcontroller_InsideMainHallState_run(ScriptState *pSS) {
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
        return 5.0f;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Mainhallcontroller_IdleState;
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
