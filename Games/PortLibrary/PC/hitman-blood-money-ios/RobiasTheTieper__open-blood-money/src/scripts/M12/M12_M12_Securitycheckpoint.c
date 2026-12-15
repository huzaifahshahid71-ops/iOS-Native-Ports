#include "openblood/decompiled.h"
#include "M12_M12_Marinexray.h"

#define M12_M12_SECURITYCHECKPOINT_VARIABLES \
    union { \
        u32 checkpointFlags; \
        struct { \
            u8 checkStarted : 1; \
            u8 insideCheckpoint : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF checkpointArea; \
    REF exitArea; \
    REF firstNotifyTarget; \
    REF secondNotifyTarget;

typedef struct {
    M12_M12_SECURITYCHECKPOINT_VARIABLES
} M12_M12_Securitycheckpoint_Variables;
typedef char check_m12_m12_securitycheckpoint_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpoint_Variables) == 0x14) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 resultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u32 lhanditem;
    union {
        u8 containerFlags;
        struct {
            u8 flag1C_0 : 1;
            u8 : 7;
        };
    };
    u8 containerFlagsPad;
    u8 unknown1E;
    u8 unknown1F;
} M12_M12_Securitycheckpoint_IsContainerItem_Frame;
typedef char check_m12_m12_securitycheckpoint_iscontaineritem_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpoint_IsContainerItem_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 flags14Pad[3];
    u32 hitman;
} M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_Frame;
typedef char check_m12_m12_securitycheckpoint_checkhitmanitemsstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_Frame) == 0x1c) ? 1 : -1];

f32 M12_M12_Marinexray_IsFirstFlagSet(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpoint_CheckHitmanItemsState;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_IsContainerItem_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_IsFirstFlagSet_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_IdleState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpoint_IdleState;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_root_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpoint_root;
f32 M12_M12_Securitycheckpoint_CheckHitmanItemsState_run(ScriptState *pSS);
f32 M12_M12_Securitycheckpoint_IsContainerItem(ScriptState *pSS);
f32 M12_M12_Securitycheckpoint_root_enter(ScriptState *pSS);
void M12_M12_Securitycheckpoint_Imports(ScriptState *pSS);
f32 M12_M12_Securitycheckpoint_IdleState_run(ScriptState *pSS);
void M12_M12_Securitycheckpoint_on_message_831(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Securitycheckpoint_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Securitycheckpoint_root_run(ScriptState *pSS);
void M12_M12_Securitycheckpoint_StaticImports(ScriptState *pSS);
void M12_M12_Securitycheckpoint_Initialize(void);
void M12_M12_Securitycheckpoint_UnpackResources(ScriptState *pSS);
void M12_M12_Securitycheckpoint_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_fc = { M12_M12_Securitycheckpoint_CheckHitmanItemsState_run, sizeof(M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_Frame), SC_LOCALS_SIZE(M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_IsContainerItem_fc = { M12_M12_Securitycheckpoint_IsContainerItem, sizeof(M12_M12_Securitycheckpoint_IsContainerItem_Frame), SC_LOCALS_SIZE(M12_M12_Securitycheckpoint_IsContainerItem_Frame, unknown1F), 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_root_enter_fc = { M12_M12_Securitycheckpoint_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_IsFirstFlagSet_fc = { M12_M12_Marinexray_IsFirstFlagSet, sizeof(M12_M12_Marinexray_IsFirstFlagSet_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_IdleState_run_fc = { M12_M12_Securitycheckpoint_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpoint_root_run_fc = { M12_M12_Securitycheckpoint_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Securitycheckpoint_root = { &M12_M12_Securitycheckpoint_root_run_fc, &M12_M12_Securitycheckpoint_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Securitycheckpoint_CheckHitmanItemsState = { &M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Securitycheckpoint_root, 0 };
const STATECONTROLLER M12_M12_Securitycheckpoint_IdleState = { &M12_M12_Securitycheckpoint_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Securitycheckpoint_root, 0 };
static const SCRIPTIMPORT M12_M12_Securitycheckpoint_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Securitycheckpoint_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Securitycheckpoint = {
    "M12_M12_Securitycheckpoint",
    sizeof(M12_M12_Securitycheckpoint_Variables),
    0x0,
    &M12_M12_Securitycheckpoint_root,
    0,
    0,
    M12_M12_Securitycheckpoint_ProcessMessage,
    M12_M12_Securitycheckpoint_Initialize,
    M12_M12_Securitycheckpoint_statics,
    M12_M12_Securitycheckpoint_Imports,
    M12_M12_Securitycheckpoint_StaticImports,
    M12_M12_Securitycheckpoint_UnpackResources,
    M12_M12_Securitycheckpoint_UnpackStaticResources,
    M12_M12_Securitycheckpoint_properties
};

typedef union {
    M12_M12_Securitycheckpoint_IsContainerItem_Frame M12_M12_Securitycheckpoint_IsContainerItem;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_Children;

f32 M12_M12_Securitycheckpoint_CheckHitmanItemsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_Frame *frame;
    LocalVarEntry *child;
    M12_M12_Securitycheckpoint_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Securitycheckpoint_CheckHitmanItemsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        frame->hitman = ScriptImports.Silevelcontrol__Gethitman();
        ((volatile M12_M12_Securitycheckpoint_IsContainerItem_Frame *)pFrame->m_pNextVariables)->lhanditem = ScriptImports.Item__Getlhanditem(*(volatile u32 *)&frame->hitman);
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Securitycheckpoint_IsContainerItem_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile u8 *)&frame->frameFlags = (frame->frameFlags & 0xFE) | (*(volatile u8 *)&((M12_M12_Securitycheckpoint_IsContainerItem_Frame *)pFrame->m_pNextVariables)->resultFlags & 1);
        ((volatile M12_M12_Securitycheckpoint_IsContainerItem_Frame *)pFrame->m_pNextVariables)->lhanditem = ScriptImports.Item__Getrhanditem(*(volatile u32 *)&frame->hitman);
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Securitycheckpoint_IsContainerItem_fc);
        return SC_CONTINUE;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~2) | ((*(volatile u8 *)&((M12_M12_Securitycheckpoint_IsContainerItem_Frame *)pFrame->m_pNextVariables)->resultFlags & 1) << 1);
        if ((*(volatile u8 *)&frame->frameFlags & 1) || (*(volatile u8 *)&frame->frameFlags & 2)) {
            SF.SendScriptCommand(pScriptVariables->firstNotifyTarget, MSG_m12_attackhitman, NULL, pSS->m_rThis);
            SF.SendScriptCommand(pScriptVariables->secondNotifyTarget, MSG_m12_attackhitman, NULL, pSS->m_rThis);
        }
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Securitycheckpoint_IdleState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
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

f32 M12_M12_Securitycheckpoint_IsContainerItem(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpoint_IsContainerItem_Frame *frame;
    const volatile M12_M12_Securitycheckpoint_IsContainerItem_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Securitycheckpoint_IsContainerItem_Frame *)pFrame;
    vframe = (const volatile M12_M12_Securitycheckpoint_IsContainerItem_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->lhanditem == 0) {
            *(s8 *)&frame->resultFlags = 0;
            break;
        }
        {
            u8 isContainer = ScriptImports.Item__Isitemcontainer(vframe->lhanditem);
            frame->containerFlags = (frame->containerFlags & ~1) | (isContainer & 1);
        }
        if (*(volatile u8 *)&frame->containerFlags & 1) {
            *(s8 *)&frame->resultFlags = 1;
            break;
        }
        *(s8 *)&frame->resultFlags = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Securitycheckpoint_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpoint_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->insideCheckpoint = 0;
        pScriptVariables->checkStarted = 0;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Securitycheckpoint_Imports(ScriptState *pSS) {
    M12_M12_Securitycheckpoint_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->firstNotifyTarget, sizeof(pScriptVariables->firstNotifyTarget));
    SF.Input(&pScriptVariables->secondNotifyTarget, sizeof(pScriptVariables->secondNotifyTarget));
    SF.Input(&pScriptVariables->checkpointArea, sizeof(pScriptVariables->checkpointArea));
    SF.Input(&pScriptVariables->exitArea, sizeof(pScriptVariables->exitArea));
}

f32 M12_M12_Securitycheckpoint_IdleState_run(ScriptState *pSS) {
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

void M12_M12_Securitycheckpoint_on_message_831(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        s32 checkStarted : 1;
        s32 insideCheckpoint : 1;
        s32 : 30;
        REF checkpointArea;
        REF exitArea;
        REF alarmReceivers[2];
    } SecurityCheckpointVariables;
    typedef char check_checkpoint_variables[(sizeof(void *) != 4 || sizeof(SecurityCheckpointVariables) == 0x14) ? 1 : -1];
    typedef struct {
        REF area;
    } CheckInsideMessage;
    SecurityCheckpointVariables *variables = pSS->m_pScriptVariables;
    const CheckInsideMessage *entered = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    if (entered->area == variables->checkpointArea) {
        variables->checkStarted = !variables->insideCheckpoint;
        variables->insideCheckpoint = 1;
        if (variables->checkStarted) {
            transition->target = &M12_M12_Securitycheckpoint_CheckHitmanItemsState;
            __ob_rt_call_state(pSS, &transition->header, 5, &__ob_rt_change_state);
        }
    } else if (entered->area == variables->exitArea) {
        variables->checkStarted = 0;
        variables->insideCheckpoint = 0;
    }
    SF.Free(transition);
}

void M12_M12_Securitycheckpoint_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_checkinsideenter:
        M12_M12_Securitycheckpoint_on_message_831(pSS, msg, pData);
        return;
    }
}

f32 M12_M12_Securitycheckpoint_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Securitycheckpoint_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Securitycheckpoint_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Securitycheckpoint_StaticImports(ScriptState *pSS) {
}

void M12_M12_Securitycheckpoint_Initialize(void) {
}

void M12_M12_Securitycheckpoint_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Securitycheckpoint_UnpackStaticResources(ScriptState *pSS) {
}
