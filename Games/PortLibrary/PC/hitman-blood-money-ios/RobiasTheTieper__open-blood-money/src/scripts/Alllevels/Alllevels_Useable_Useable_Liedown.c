#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Liedown.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Human_LieDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Liedown_state1_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Liedown_state1;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Liedown_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Liedown_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Liedown_UseObject_fc;
void Alllevels_Useable_Useable_Liedown_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Liedown_state1_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Liedown_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Liedown_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Liedown_Initialize(void);
void Alllevels_Useable_Useable_Liedown_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Liedown_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Liedown_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Liedown_functions[] = {
    &Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Liedown_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Liedown_state1_run_fc = { Alllevels_Useable_Useable_Liedown_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Liedown_root_run_fc = { Alllevels_Useable_Useable_Liedown_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Liedown_UseObject_fc = { Alllevels_Useable_Useable_Liedown_UseObject, sizeof(Alllevels_Useable_Useable_Liedown_UseObject_Frame), 0, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Liedown_root = { &Alllevels_Useable_Useable_Liedown_root_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Liedown_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Liedown_state1 = { &Alllevels_Useable_Useable_Liedown_state1_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Liedown_functions, 2, 2, &Alllevels_Useable_Useable_Liedown_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Liedown_properties[] = { { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Liedown_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Liedown = {
    "Alllevels_Useable_Useable_Liedown",
    sizeof(Alllevels_Useable_Useable_Liedown_Variables),
    0x0,
    &Alllevels_Useable_Useable_Liedown_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Liedown_Initialize,
    Alllevels_Useable_Useable_Liedown_statics,
    Alllevels_Useable_Useable_Liedown_Imports,
    Alllevels_Useable_Useable_Liedown_StaticImports,
    Alllevels_Useable_Useable_Liedown_UnpackResources,
    Alllevels_Useable_Useable_Liedown_UnpackStaticResources,
    Alllevels_Useable_Useable_Liedown_properties
};

void Alllevels_Useable_Useable_Liedown_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Liedown_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->sleepSeconds, sizeof(pScriptVariables->sleepSeconds));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->fromLeft = importedValue;
}

f32 Alllevels_Useable_Useable_Liedown_state1_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Liedown_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Liedown_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Liedown_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Liedown_Initialize(void) {
}

void Alllevels_Useable_Useable_Liedown_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Liedown_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Liedown_UseObject(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Useable_Useable_Liedown_UseObject_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    ScriptState *alien2;
    u32 alienActor;
    u32 secondAlienActor;
    Alllevels_Useable_Useable_Liedown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile Alllevels_Useable_Useable_Liedown_UseObject_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Human_LieDown_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_LieDown_Frame);
        pFrame->m_lExitFunctionIndex = 3;
    case 1:
        alien = SF.GetAlienScriptState(vframe->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        alienActor = alien->m_rThis;
        ScriptImports.Zhm3Actor__Disablevision(alienActor, alienActor);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            volatile Alllevels_Human_LieDown_Frame *args = (volatile Alllevels_Human_LieDown_Frame *)pFrame->m_pNextVariables;
            args->sleepSeconds = pScriptVariables->sleepSeconds;
            args->fromLeft_0 = pScriptVariables->liedownFlags;
        }
        return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 2U, &Alllevels_Human_LieDown_fc);
    case 2:
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        alien2 = SF.GetAlienScriptState(vframe->actor);
        if (alien2 == NULL) {
            return SC_TERMINATE;
        }
        secondAlienActor = alien2->m_rThis;
        ScriptImports.Zhm3Actor__Enablevision(secondAlienActor, secondAlienActor);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
