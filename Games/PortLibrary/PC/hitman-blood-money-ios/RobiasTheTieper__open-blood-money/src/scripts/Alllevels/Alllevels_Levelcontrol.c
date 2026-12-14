#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Levelcontrol.h"
#include "Alllevels/Human.h"

const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Levelcontrol_IdleState_run_fc;
const STATECONTROLLER Alllevels_Levelcontrol_IdleState;
const FUNCTIONCONTROLLER Alllevels_Levelcontrol_MissionCompleted_fc;
const FUNCTIONCONTROLLER Alllevels_Levelcontrol_MissionFailed_fc;
const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_run_fc;
const STATECONTROLLER Alllevels_Levelcontrol_root;
f32 Alllevels_Levelcontrol_root_enter(ScriptState *pSS);
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);
f32 Alllevels_Levelcontrol_IdleState_run(ScriptState *pSS);
void Alllevels_Levelcontrol_on_message_857(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Levelcontrol_MissionCompleted(ScriptState *pSS);
f32 Alllevels_Levelcontrol_MissionFailed(ScriptState *pSS);
void Alllevels_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Levelcontrol_root_run(ScriptState *pSS);
void Alllevels_Levelcontrol_StaticImports(ScriptState *pSS);
void Alllevels_Levelcontrol_Initialize(void);
void Alllevels_Levelcontrol_UnpackResources(ScriptState *pSS);
void Alllevels_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc = { Alllevels_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Levelcontrol_IdleState_run_fc = { Alllevels_Levelcontrol_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Levelcontrol_MissionCompleted_fc = { Alllevels_Levelcontrol_MissionCompleted, sizeof(LocalVarEntry), 0, 0 };
static unsigned short Alllevels_Levelcontrol_MissionFailed_fc_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Levelcontrol_MissionFailed_Frame, reason), SC_MEMBER_END(Alllevels_Levelcontrol_MissionFailed_Frame, reason), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Levelcontrol_MissionFailed_fc = { Alllevels_Levelcontrol_MissionFailed, sizeof(Alllevels_Levelcontrol_MissionFailed_Frame), 0, Alllevels_Levelcontrol_MissionFailed_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_run_fc = { Alllevels_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER Alllevels_Levelcontrol_root = { &Alllevels_Levelcontrol_root_run_fc, &Alllevels_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER Alllevels_Levelcontrol_IdleState = { &Alllevels_Levelcontrol_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &Alllevels_Levelcontrol_root, 0 };
static const SAVEGAMESTATICS Alllevels_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol = {
    "Alllevels_Levelcontrol",
    sizeof(Alllevels_Levelcontrol_Variables),
    0x0,
    &Alllevels_Levelcontrol_root,
    0,
    0,
    Alllevels_Levelcontrol_ProcessMessage,
    Alllevels_Levelcontrol_Initialize,
    Alllevels_Levelcontrol_statics,
    Alllevels_Levelcontrol_Imports,
    Alllevels_Levelcontrol_StaticImports,
    Alllevels_Levelcontrol_UnpackResources,
    Alllevels_Levelcontrol_UnpackStaticResources,
    0
};

f32 Alllevels_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Levelcontrol_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->debugLine = -1;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Levelcontrol_Imports(ScriptState *pSS) {
}

f32 Alllevels_Levelcontrol_IdleState_run(ScriptState *pSS) {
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

void Alllevels_Levelcontrol_on_message_857(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { HUMAN_TOGGLING_LIGHT_SWITCH = 1 << 8 };
    enum { LIGHT_SWITCH_OFF = 0,
        LIGHT_SWITCH_BROKEN = 2 };
    const MSG_levelctrl_lightswitchchanged_Payload *change = pData;
    Alllevels_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    REF actor;
    REF lightSwitch;
    s32 i;
    ScriptState *alien;
    const Alllevels_Human_Variables *human;
    ZSC_EVENT event;
    MSG_lightswitchchanged_Payload request;
    MSG_lightbroken_Payload broken;

    i = 0;
    for (;;) {
        if (i >= 8) {
            break;
        }
        switch (i) {
        case 0:
            actor = change->actors[0];
            lightSwitch = change->lightSwitches[0];
            break;
        case 1:
            actor = change->actors[1];
            lightSwitch = change->lightSwitches[1];
            break;
        case 2:
            actor = change->actors[2];
            lightSwitch = change->lightSwitches[2];
            break;
        case 3:
            actor = change->actors[3];
            lightSwitch = change->lightSwitches[3];
            break;
        case 4:
            actor = change->actors[4];
            lightSwitch = change->lightSwitches[4];
            break;
        case 5:
            actor = change->actors[5];
            lightSwitch = change->lightSwitches[5];
            break;
        case 6:
            actor = change->actors[6];
            lightSwitch = change->lightSwitches[6];
            break;
        case 7:
            actor = change->actors[7];
            lightSwitch = change->lightSwitches[7];
            break;
        }
        if (actor == 0) {
            return;
        }
        alien = SF.GetAlienScriptState(SF.FindScriptStateByRef(actor, "alllevels.human"));
        if (alien == NULL) {
            SF.Sleep(-2.0f);
            return;
        }
        human = alien->m_pScriptVariables;
        if (!(human->actorFlags & HUMAN_TOGGLING_LIGHT_SWITCH) && human->perception.level < eInterestlevel_Suspicious) {
            if (variables->debugLine == -1) {
                variables->debugLine = ScriptImports.Debugfunctions__Displaypermanentscriptline(actor, lightSwitch, DEBUG_COLOR_YELLOW);
            } else {
                ScriptImports.Debugfunctions__Modifypermanentscriptline(variables->debugLine, actor, lightSwitch, DEBUG_COLOR_YELLOW);
            }
            if (change->setting == LIGHT_SWITCH_BROKEN) {
                event.pData = &broken;
                broken.lightSwitch = lightSwitch;
                event.zmsg = MSG_lightbroken;
                SF.SendCommand(actor, event.zmsg, event.pData, pSS->m_rThis);
                return;
            } else {
                request.lightSwitch = lightSwitch;
                request.isOn = change->setting;
                event.pData = &request;
                event.zmsg = MSG_lightswitchchanged;
                SF.SendCommand(actor, event.zmsg, event.pData, pSS->m_rThis);
                if (change->setting == LIGHT_SWITCH_OFF) {
                    return;
                }
            }
        }
        i++;
    }
}

f32 Alllevels_Levelcontrol_MissionCompleted(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Missioncompleted();
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Levelcontrol_MissionFailed(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const Alllevels_Levelcontrol_MissionFailed_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (const Alllevels_Levelcontrol_MissionFailed_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Missionfailed(frame->reason);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_levelctrl_lightswitchchanged:
        Alllevels_Levelcontrol_on_message_857(pSS, msg, pData);
        return;
    }
}

f32 Alllevels_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Levelcontrol_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void Alllevels_Levelcontrol_Initialize(void) {
}

void Alllevels_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
