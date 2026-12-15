#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IdleState_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Object_IdleState;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_root_run_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_UseObject_fc;
f32 Alllevels_Useable_Useable_Object_F5(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Object_GetUseableObject(ScriptState *pSS);
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Object_IdleState_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Object_IsReserved(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Object_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Object_root_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Object_F4(ScriptState *pSS);
void Alllevels_Useable_Useable_Object_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Object_Initialize(void);
void Alllevels_Useable_Useable_Object_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Object_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Object_ReleaseUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Object_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Object_functions[] = {
    &Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Object_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc = { Alllevels_Useable_Useable_Object_F5, sizeof(Alllevels_Useable_Useable_Object_F5_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc = { Alllevels_Useable_Useable_Object_GetUseableObject, sizeof(Alllevels_Useable_Useable_Object_GetUseableObject_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IdleState_run_fc = { Alllevels_Useable_Useable_Object_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc = { Alllevels_Useable_Useable_Object_IsReserved, sizeof(Alllevels_Useable_Useable_Object_IsReserved_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Object_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Object_TryReserveUsePoint_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_root_run_fc = { Alllevels_Useable_Useable_Object_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc = { Alllevels_Useable_Useable_Object_F4, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc = { Alllevels_Useable_Useable_Object_ReleaseUsePoint, sizeof(Alllevels_Useable_Useable_Object_ReleaseUsePoint_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_UseObject_fc = { Alllevels_Useable_Useable_Object_UseObject, sizeof(Alllevels_Useable_Useable_Object_UseObject_Frame), 0, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Object_root = { &Alllevels_Useable_Useable_Object_root_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Object_functions, 1, 1, 0, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Object_IdleState = { &Alllevels_Useable_Useable_Object_IdleState_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Object_functions, 2, 1, &Alllevels_Useable_Useable_Object_root, 0 };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Object_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object = {
    "Alllevels_Useable_Useable_Object",
    0x0,
    0x0,
    &Alllevels_Useable_Useable_Object_root,
    0,
    0,
    0,
    Alllevels_Useable_Useable_Object_Initialize,
    Alllevels_Useable_Useable_Object_statics,
    Alllevels_Useable_Useable_Object_Imports,
    Alllevels_Useable_Useable_Object_StaticImports,
    Alllevels_Useable_Useable_Object_UnpackResources,
    Alllevels_Useable_Useable_Object_UnpackStaticResources,
    0
};

f32 Alllevels_Useable_Useable_Object_F5(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Object_F5_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Object_F5_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Object_GetUseableObject(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Object_GetUseableObject_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Object_GetUseableObject_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->destination = pSS->m_rThis;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Object_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_NO_MESSAGES;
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

f32 Alllevels_Useable_Useable_Object_IsReserved(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Object_IsReserved_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Object_IsReserved_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Object_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Object_TryReserveUsePoint_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Object_TryReserveUsePoint_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Object_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Object_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 Alllevels_Useable_Useable_Object_F4(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Object_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Object_Initialize(void) {
}

void Alllevels_Useable_Useable_Object_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Object_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Object_ReleaseUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Object_ReleaseUsePoint_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Object_ReleaseUsePoint_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Object_UseObject(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}
