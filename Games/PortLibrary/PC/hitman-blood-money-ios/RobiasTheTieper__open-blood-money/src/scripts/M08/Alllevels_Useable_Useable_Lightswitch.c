#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Lightswitch.h"

extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_IdleState_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Lightswitch_IdleState;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Lightswitch_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_UseObject_fc;
f32 Alllevels_Useable_Useable_Lightswitch_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Lightswitch_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Lightswitch_IdleState_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Lightswitch_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Lightswitch_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Lightswitch_Initialize(void);
void Alllevels_Useable_Useable_Lightswitch_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Lightswitch_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Lightswitch_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Lightswitch_functions[] = {
    &Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Lightswitch_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_root_enter_fc = { Alllevels_Useable_Useable_Lightswitch_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_IdleState_run_fc = { Alllevels_Useable_Useable_Lightswitch_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_root_run_fc = { Alllevels_Useable_Useable_Lightswitch_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short Alllevels_Useable_Useable_Lightswitch_UseObject_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Lightswitch_UseObject_Frame, zmsg), SC_MEMBER_END(Alllevels_Useable_Useable_Lightswitch_UseObject_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lightswitch_UseObject_fc = { Alllevels_Useable_Useable_Lightswitch_UseObject, sizeof(Alllevels_Useable_Useable_Lightswitch_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Lightswitch_UseObject_Frame, lightSwitch), Alllevels_Useable_Useable_Lightswitch_UseObject_fc_strings };
const STATECONTROLLER Alllevels_Useable_Useable_Lightswitch_root = { &Alllevels_Useable_Useable_Lightswitch_root_run_fc, &Alllevels_Useable_Useable_Lightswitch_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Lightswitch_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Lightswitch_IdleState = { &Alllevels_Useable_Useable_Lightswitch_IdleState_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Lightswitch_functions, 2, 2, &Alllevels_Useable_Useable_Lightswitch_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Lightswitch_properties[] = { { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Lightswitch_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Lightswitch = {
    "Alllevels_Useable_Useable_Lightswitch",
    sizeof(Alllevels_Useable_Useable_Lightswitch_Variables),
    0x0,
    &Alllevels_Useable_Useable_Lightswitch_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Lightswitch_Initialize,
    Alllevels_Useable_Useable_Lightswitch_statics,
    Alllevels_Useable_Useable_Lightswitch_Imports,
    Alllevels_Useable_Useable_Lightswitch_StaticImports,
    Alllevels_Useable_Useable_Lightswitch_UnpackResources,
    Alllevels_Useable_Useable_Lightswitch_UnpackStaticResources,
    Alllevels_Useable_Useable_Lightswitch_properties
};

f32 Alllevels_Useable_Useable_Lightswitch_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Lightswitch_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lightSwitchFlags &= 0xFD;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Lightswitch_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Lightswitch_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->lightSwitchFlags = (pScriptVariables->lightSwitchFlags & 0xFE) | (importedValue & 1);
}

f32 Alllevels_Useable_Useable_Lightswitch_IdleState_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_Frame *frame;
    const volatile Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_Frame *vframe;
    u8 lightSwitchFlags2;
    Alllevels_Useable_Useable_Lightswitch_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile Alllevels_Useable_Useable_Lightswitch_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        lightSwitchFlags2 = pScriptVariables->lightSwitchFlags;
        if (lightSwitchFlags2 & 2) {
            frame->result = 0;
            break;
        }
        pScriptVariables->lightSwitchFlags = lightSwitchFlags2 | 2;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Lightswitch_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Lightswitch_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Lightswitch_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Lightswitch_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Lightswitch_Initialize(void) {
}

void Alllevels_Useable_Useable_Lightswitch_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Lightswitch_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Lightswitch_UseObject(ScriptState *pSS) {
    typedef struct {
        REF lightSwitch;
        u8 on;
    } LightSwitchRequest;
    typedef struct {
        LocalVarEntry header;
        REF user;
        REF lightSwitch;
        ZSC_EVENT toggle;
        LightSwitchRequest request;
        REF usePoint;
    } LightswitchUseFrame;
    typedef char check_lightswitch_use_frame[(sizeof(void *) != 4 || sizeof(LightswitchUseFrame) == 0x30) ? 1 : -1];
    enum { CleanUp = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Useable_Useable_Lightswitch_Variables *variables = pSS->m_pScriptVariables;
    volatile LightswitchUseFrame *frame = (volatile LightswitchUseFrame *)pFrame;
    ScriptState *user;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = CleanUp;
    case 1:
        frame->lightSwitch = 0;
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        frame->lightSwitch = ScriptImports.Zhm3Actor__Findlightswitch(user->m_rThis);
        if (frame->lightSwitch != 0) {
            user = SF.GetAlienScriptState(frame->user);
            if (user == NULL) {
                return SC_TERMINATE;
            }
            if (variables->turnOn != ScriptImports.Zhm3Actor__Getlightswitchstate(user->m_rThis, frame->lightSwitch)) {
                frame->request.lightSwitch = frame->lightSwitch;
                frame->request.on = variables->turnOn;
                frame->toggle.pData = (void *)&frame->request;
                frame->toggle.zmsg = MSG_togglelightswitch;
                user = SF.GetAlienScriptState(frame->user);
                if (user == NULL) {
                    return SC_TERMINATE;
                }
                SF.SendCommand(user->m_rThis, frame->toggle.zmsg, frame->toggle.pData, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 2)) {
                    return 0.0f;
                }
            }
        }
    case 2:
        if (__ob_rt_check_timeout(pSS, CleanUp)) {
            return 0.0f;
        }
    case CleanUp:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        variables->inUse = 0;
        frame->usePoint = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->usePoint);
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}
