#include "openblood/decompiled.h"

#define M12_M12_SUITCASEBASEMENTCONTROLLER_VARIABLES \
    u32 cameraGeom; \
    REF pos;

typedef struct {
    M12_M12_SUITCASEBASEMENTCONTROLLER_VARIABLES
} M12_M12_Suitcasebasementcontroller_Variables;
typedef char check_m12_m12_suitcasebasementcontroller_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Suitcasebasementcontroller_Variables) == 0x8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 id;
    u8 unknown15[2];
    u8 unknown17;
} M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_Frame;
typedef char check_m12_m12_suitcasebasementcontroller_suitcasecamerastate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER M12_M12_Suitcasebasementcontroller_IdleState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Suitcasebasementcontroller_IdleState_run_fc;
const STATECONTROLLER M12_M12_Suitcasebasementcontroller_IdleState;
const FUNCTIONCONTROLLER M12_M12_Suitcasebasementcontroller_root_run_fc;
const STATECONTROLLER M12_M12_Suitcasebasementcontroller_root;
const FUNCTIONCONTROLLER M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_fc;
const STATECONTROLLER M12_M12_Suitcasebasementcontroller_SuitcaseCameraState;
void M12_M12_Suitcasebasementcontroller_Imports(ScriptState *pSS);
f32 M12_M12_Suitcasebasementcontroller_IdleState_enter(ScriptState *pSS);
f32 M12_M12_Suitcasebasementcontroller_IdleState_run(ScriptState *pSS);
void M12_M12_Suitcasebasementcontroller_on_message_831(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Suitcasebasementcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Suitcasebasementcontroller_root_run(ScriptState *pSS);
void M12_M12_Suitcasebasementcontroller_StaticImports(ScriptState *pSS);
void M12_M12_Suitcasebasementcontroller_Initialize(void);
f32 M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run(ScriptState *pSS);
void M12_M12_Suitcasebasementcontroller_UnpackResources(ScriptState *pSS);
void M12_M12_Suitcasebasementcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Suitcasebasementcontroller_IdleState_enter_fc = { M12_M12_Suitcasebasementcontroller_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Suitcasebasementcontroller_IdleState_run_fc = { M12_M12_Suitcasebasementcontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Suitcasebasementcontroller_root_run_fc = { M12_M12_Suitcasebasementcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_fc = { M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run, sizeof(M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_Frame), SC_LOCALS_SIZE(M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_Frame, unknown17), 0 };
const STATECONTROLLER M12_M12_Suitcasebasementcontroller_root = { &M12_M12_Suitcasebasementcontroller_root_run_fc, 0, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Suitcasebasementcontroller_IdleState = { &M12_M12_Suitcasebasementcontroller_IdleState_run_fc, &M12_M12_Suitcasebasementcontroller_IdleState_enter_fc, 0, 0, 0, 2, 1, &M12_M12_Suitcasebasementcontroller_root, 0 };
const STATECONTROLLER M12_M12_Suitcasebasementcontroller_SuitcaseCameraState = { &M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Suitcasebasementcontroller_root, 0 };
static const SCRIPTIMPORT M12_M12_Suitcasebasementcontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Suitcasebasementcontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Suitcasebasementcontroller = {
    "M12_M12_Suitcasebasementcontroller",
    sizeof(M12_M12_Suitcasebasementcontroller_Variables),
    0x0,
    &M12_M12_Suitcasebasementcontroller_root,
    0,
    0,
    M12_M12_Suitcasebasementcontroller_ProcessMessage,
    M12_M12_Suitcasebasementcontroller_Initialize,
    M12_M12_Suitcasebasementcontroller_statics,
    M12_M12_Suitcasebasementcontroller_Imports,
    M12_M12_Suitcasebasementcontroller_StaticImports,
    M12_M12_Suitcasebasementcontroller_UnpackResources,
    M12_M12_Suitcasebasementcontroller_UnpackStaticResources,
    M12_M12_Suitcasebasementcontroller_properties
};

void M12_M12_Suitcasebasementcontroller_Imports(ScriptState *pSS) {
    M12_M12_Suitcasebasementcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->pos, sizeof(pScriptVariables->pos));
    SF.Input(&pScriptVariables->cameraGeom, sizeof(pScriptVariables->cameraGeom));
}

f32 M12_M12_Suitcasebasementcontroller_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Suitcasebasementcontroller_IdleState_run(ScriptState *pSS) {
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

void M12_M12_Suitcasebasementcontroller_on_message_831(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Suitcasebasementcontroller_SuitcaseCameraState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Suitcasebasementcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_checkinsideenter:
        M12_M12_Suitcasebasementcontroller_on_message_831(pSS, msg, pData);
        return;
    }
}

f32 M12_M12_Suitcasebasementcontroller_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Suitcasebasementcontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Suitcasebasementcontroller_StaticImports(ScriptState *pSS) {
}

void M12_M12_Suitcasebasementcontroller_Initialize(void) {
}

f32 M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_Frame *frame;
    const volatile M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Suitcasebasementcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_Frame *)pFrame;
    vframe = (const volatile M12_M12_Suitcasebasementcontroller_SuitcaseCameraState_run_Frame *)pFrame;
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
        if (pScriptVariables->cameraGeom == 0 || pScriptVariables->pos == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Suitcasebasementcontroller_IdleState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        frame->id = ScriptImports.Silevelcontrol__Starteventcameralookatgeom(pScriptVariables->cameraGeom, pScriptVariables->pos, eEventCameraPosition_DefaultPosition);
        pFrame->m_lFunctionIndex = 3;
        return 5.0f;
    case 3:
        ScriptImports.Silevelcontrol__Endeventcamera((s32)(s8)vframe->id);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Suitcasebasementcontroller_IdleState;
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

void M12_M12_Suitcasebasementcontroller_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Suitcasebasementcontroller_UnpackStaticResources(ScriptState *pSS) {
}
