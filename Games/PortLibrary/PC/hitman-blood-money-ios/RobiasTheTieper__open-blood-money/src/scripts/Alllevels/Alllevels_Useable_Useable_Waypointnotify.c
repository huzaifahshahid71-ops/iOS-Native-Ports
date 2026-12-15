#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Waypointnotify.h"

extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

typedef struct {
    REF waypoint;
    s32 notifyCode;
} WaypointNotifyMessage;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Waypointnotify_IdleState_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Waypointnotify_IdleState;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Waypointnotify_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Waypointnotify_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Waypointnotify_UseObject_fc;
void Alllevels_Useable_Useable_Waypointnotify_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Waypointnotify_IdleState_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Waypointnotify_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Waypointnotify_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Waypointnotify_Initialize(void);
void Alllevels_Useable_Useable_Waypointnotify_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Waypointnotify_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Waypointnotify_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Waypointnotify_functions[] = {
    &Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Waypointnotify_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Waypointnotify_IdleState_run_fc = { Alllevels_Useable_Useable_Waypointnotify_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Waypointnotify_root_run_fc = { Alllevels_Useable_Useable_Waypointnotify_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Waypointnotify_UseObject_fc = { Alllevels_Useable_Useable_Waypointnotify_UseObject, sizeof(Alllevels_Useable_Useable_Waypointnotify_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Waypointnotify_UseObject_Frame, actorGeom), 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Waypointnotify_root = { &Alllevels_Useable_Useable_Waypointnotify_root_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Waypointnotify_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Waypointnotify_IdleState = { &Alllevels_Useable_Useable_Waypointnotify_IdleState_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Waypointnotify_functions, 2, 2, &Alllevels_Useable_Useable_Waypointnotify_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Waypointnotify_properties[] = { { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Waypointnotify_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Waypointnotify = {
    "Alllevels_Useable_Useable_Waypointnotify",
    sizeof(Alllevels_Useable_Useable_Waypointnotify_Variables),
    0x0,
    &Alllevels_Useable_Useable_Waypointnotify_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Waypointnotify_Initialize,
    Alllevels_Useable_Useable_Waypointnotify_statics,
    Alllevels_Useable_Useable_Waypointnotify_Imports,
    Alllevels_Useable_Useable_Waypointnotify_StaticImports,
    Alllevels_Useable_Useable_Waypointnotify_UnpackResources,
    Alllevels_Useable_Useable_Waypointnotify_UnpackStaticResources,
    Alllevels_Useable_Useable_Waypointnotify_properties
};

void Alllevels_Useable_Useable_Waypointnotify_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Waypointnotify_Variables *vars = pSS->m_pScriptVariables;

    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&vars->notifyCode, sizeof(vars->notifyCode));
}

f32 Alllevels_Useable_Useable_Waypointnotify_IdleState_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Waypointnotify_TryReserveUsePoint_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Waypointnotify_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Waypointnotify_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Waypointnotify_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Waypointnotify_Initialize(void) {
}

void Alllevels_Useable_Useable_Waypointnotify_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Waypointnotify_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Waypointnotify_UseObject(ScriptState *pSS) {
    WaypointNotifyMessage messageData;
    LocalVarEntry *pFrame;
    volatile Alllevels_Useable_Useable_Waypointnotify_UseObject_Frame *frame;
    ScriptState *actorState;
    f32 result;
    u16 resumeIndex;
    REF selfRef;
    const Alllevels_Useable_Useable_Waypointnotify_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile Alllevels_Useable_Useable_Waypointnotify_UseObject_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        actorState = SF.GetAlienScriptState(frame->actor);
        result = SC_TERMINATE;
        if (actorState == NULL) {
            return result;
        }
        frame->actorGeom = actorState->m_rThis;
        selfRef = pSS->m_rThis;
        messageData.waypoint = selfRef;
        messageData.notifyCode = vars->notifyCode;
        SF.SendCommand(frame->actorGeom, MSG_waypointnotify, &messageData, selfRef);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 2)) {
            return result;
        }
        break;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}
