#include "openblood/decompiled.h"

#define M12_M12_ENTRANCECONTROLLER_VARIABLES \
    union { \
        u32 entranceFlags; \
        struct { \
            u8 entering : 1; \
            u8 playerInside : 1; \
            u8 informingTourists : 1; \
            u8 : 5; \
            u8 touristCount; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF notifyTarget; \
    REF entrant;

typedef struct {
    M12_M12_ENTRANCECONTROLLER_VARIABLES
} M12_M12_Entrancecontroller_Variables;
typedef char check_m12_m12_entrancecontroller_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Entrancecontroller_Variables) == 0xc) ? 1 : -1];

const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_state1_run_fc;
const STATECONTROLLER M12_M12_Entrancecontroller_state1;
const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_IdleState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_IdleState_run_fc;
const STATECONTROLLER M12_M12_Entrancecontroller_IdleState;
const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_root_run_fc;
const STATECONTROLLER M12_M12_Entrancecontroller_root;
f32 M12_M12_Entrancecontroller_state1_run(ScriptState *pSS);
f32 M12_M12_Entrancecontroller_root_enter(ScriptState *pSS);
void M12_M12_Entrancecontroller_Imports(ScriptState *pSS);
f32 M12_M12_Entrancecontroller_IdleState_enter(ScriptState *pSS);
f32 M12_M12_Entrancecontroller_IdleState_run(ScriptState *pSS);
void M12_M12_Entrancecontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Entrancecontroller_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Entrancecontroller_on_m12_imin(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Entrancecontroller_on_m12_iwanttoenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Entrancecontroller_on_m12_touristcount(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Entrancecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Entrancecontroller_root_run(ScriptState *pSS);
void M12_M12_Entrancecontroller_StaticImports(ScriptState *pSS);
void M12_M12_Entrancecontroller_Initialize(void);
void M12_M12_Entrancecontroller_UnpackResources(ScriptState *pSS);
void M12_M12_Entrancecontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_state1_run_fc = { M12_M12_Entrancecontroller_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_root_enter_fc = { M12_M12_Entrancecontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_IdleState_enter_fc = { M12_M12_Entrancecontroller_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_IdleState_run_fc = { M12_M12_Entrancecontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Entrancecontroller_root_run_fc = { M12_M12_Entrancecontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Entrancecontroller_root = { &M12_M12_Entrancecontroller_root_run_fc, &M12_M12_Entrancecontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Entrancecontroller_state1 = { &M12_M12_Entrancecontroller_state1_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Entrancecontroller_root, 0 };
const STATECONTROLLER M12_M12_Entrancecontroller_IdleState = { &M12_M12_Entrancecontroller_IdleState_run_fc, &M12_M12_Entrancecontroller_IdleState_enter_fc, 0, 0, 0, 2, 1, &M12_M12_Entrancecontroller_root, 0 };
static const SCRIPTIMPORT M12_M12_Entrancecontroller_properties[] = { { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Entrancecontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Entrancecontroller = {
    "M12_M12_Entrancecontroller",
    sizeof(M12_M12_Entrancecontroller_Variables),
    0x0,
    &M12_M12_Entrancecontroller_root,
    0,
    0,
    M12_M12_Entrancecontroller_ProcessMessage,
    M12_M12_Entrancecontroller_Initialize,
    M12_M12_Entrancecontroller_statics,
    M12_M12_Entrancecontroller_Imports,
    M12_M12_Entrancecontroller_StaticImports,
    M12_M12_Entrancecontroller_UnpackResources,
    M12_M12_Entrancecontroller_UnpackStaticResources,
    M12_M12_Entrancecontroller_properties
};

f32 M12_M12_Entrancecontroller_state1_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Entrancecontroller_Variables *pScriptVariables;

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
        pSS->m_Flags |= SC_KEEP_RUNNING;
        pFrame->m_lFunctionIndex = 2;
        return 1.0f;
    case 2:
        SF.SendScriptCommand(pScriptVariables->notifyTarget, MSG_m12_informthetourists, NULL, pSS->m_rThis);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Entrancecontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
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

f32 M12_M12_Entrancecontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Entrancecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->entering = 0;
        pScriptVariables->playerInside = 0;
        pScriptVariables->touristCount = 0;
        pScriptVariables->informingTourists = 0;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Entrancecontroller_Imports(ScriptState *pSS) {
    M12_M12_Entrancecontroller_Variables *pScriptVariables = pSS->m_pScriptVariables;

    SF.Input(&pScriptVariables->notifyTarget, sizeof(pScriptVariables->notifyTarget));
}

f32 M12_M12_Entrancecontroller_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Entrancecontroller_IdleState_run(ScriptState *pSS) {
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

void M12_M12_Entrancecontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Entrancecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->playerInside = 1;
}

void M12_M12_Entrancecontroller_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Entrancecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->playerInside = 0;
}

void M12_M12_Entrancecontroller_on_m12_imin(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Entrancecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->entering = 0;
}

void M12_M12_Entrancecontroller_on_m12_iwanttoenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct SC_GCC_LAYOUT {
        s32 entering : 1;
        s32 playerInside : 1;
        s32 informingTourists : 1;
        u8 touristCount;
        REF tourists;
        REF entrant;
    } EntranceVariables;
    typedef char check_entrance_layout[(sizeof(void *) != 4 || sizeof(EntranceVariables) == 0xc) ? 1 : -1];
    typedef struct {
        REF tourist;
    } EnterRequest;
    typedef union {
        LocalVarEntry header;
        ScriptStateChangeArguments transition;
        ScriptStateTransitionFrame stateChange;
    } EntranceFrame;
    EntranceVariables *variables = pSS->m_pScriptVariables;
    const EnterRequest *request = pData;
    EntranceFrame *frame = SF.Alloc(sizeof(*frame));

    if (frame == NULL)
        ZDebugBreak();
    if (!variables->entering && !variables->playerInside) {
        variables->entrant = request->tourist;
        SF.SendScriptCommand(variables->entrant, MSG_m12_iwanttoenter, NULL, pSS->m_rThis);
        variables->touristCount++;
        variables->entering = 1;
        if (!variables->informingTourists) {
            variables->informingTourists = 1;
            frame->transition.target = &M12_M12_Entrancecontroller_state1;
            __ob_rt_call_state(pSS, &frame->header, 4, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M12_M12_Entrancecontroller_on_m12_touristcount(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct SC_GCC_LAYOUT {
        u8 unknown;
        u8 touristCount;
    } EntranceVariables;
    typedef struct {
        u32 unknown;
        REF replyTo;
    } CountRequest;
    const EntranceVariables *variables = pSS->m_pScriptVariables;
    const CountRequest *request = pData;
    struct {
        u8 count;
        u8 reserved[7];
    } reply = { variables->touristCount };

    SF.SendScriptCommand(request->replyTo, MSG_m12_touristcount, &reply, pSS->m_rThis);
}
void M12_M12_Entrancecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_checkinsideleave:
        M12_M12_Entrancecontroller_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M12_M12_Entrancecontroller_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m12_iwanttoenter:
        M12_M12_Entrancecontroller_on_m12_iwanttoenter(pSS, msg, pData);
        return;
    case MSG_m12_touristcount:
        M12_M12_Entrancecontroller_on_m12_touristcount(pSS, msg, pData);
        return;
    case MSG_m12_imin:
        M12_M12_Entrancecontroller_on_m12_imin(pSS, msg, pData);
        return;
    }
    return;
}

f32 M12_M12_Entrancecontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Entrancecontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Entrancecontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Entrancecontroller_StaticImports(ScriptState *pSS) {
}

void M12_M12_Entrancecontroller_Initialize(void) {
}

void M12_M12_Entrancecontroller_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Entrancecontroller_UnpackStaticResources(ScriptState *pSS) {
}
