#include "openblood/decompiled.h"

#define M12_M12_MONTREALARMCONTROLLER_VARIABLES \
    union { \
        u32 alarmFlags; \
        struct { \
            u8 beingPushed : 1; \
            u8 visitorInside : 1; \
            u8 alarmReady : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF firstGuard; \
    REF secondGuard; \
    REF importedRefC; \
    REF alarmReceiver; \
    REF defaultCulprit; \
    REF pusher; \
    REF culprit; \
    s32 alarmSound;

typedef struct {
    M12_M12_MONTREALARMCONTROLLER_VARIABLES
} M12_M12_Montrealarmcontroller_Variables;
typedef char check_m12_m12_montrealarmcontroller_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Montrealarmcontroller_Variables) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF suspect;
} M12_M12_Montrealarmcontroller_SoundAlarmState_run_Frame;
typedef char check_m12_m12_montrealarmcontroller_soundalarmstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Montrealarmcontroller_SoundAlarmState_run_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_SoundAlarmState_run_fc;
const STATECONTROLLER M12_M12_Montrealarmcontroller_SoundAlarmState;
const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_IdleState_run_fc;
const STATECONTROLLER M12_M12_Montrealarmcontroller_IdleState;
const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_CheckPushState_run_fc;
const STATECONTROLLER M12_M12_Montrealarmcontroller_CheckPushState;
const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_root_run_fc;
const STATECONTROLLER M12_M12_Montrealarmcontroller_root;
f32 M12_M12_Montrealarmcontroller_SoundAlarmState_run(ScriptState *pSS);
f32 M12_M12_Montrealarmcontroller_root_enter(ScriptState *pSS);
f32 M12_M12_Montrealarmcontroller_IdleState_run(ScriptState *pSS);
f32 M12_M12_Montrealarmcontroller_CheckPushState_run(ScriptState *pSS);
void M12_M12_Montrealarmcontroller_Imports(ScriptState *pSS);
void M12_M12_Montrealarmcontroller_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Montrealarmcontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Montrealarmcontroller_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Montrealarmcontroller_on_m12_beingpushed(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Montrealarmcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Montrealarmcontroller_root_run(ScriptState *pSS);
void M12_M12_Montrealarmcontroller_StaticImports(ScriptState *pSS);
void M12_M12_Montrealarmcontroller_Initialize(void);
void M12_M12_Montrealarmcontroller_UnpackResources(ScriptState *pSS);
void M12_M12_Montrealarmcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_SoundAlarmState_run_fc = { M12_M12_Montrealarmcontroller_SoundAlarmState_run, sizeof(M12_M12_Montrealarmcontroller_SoundAlarmState_run_Frame), SC_LOCALS_SIZE(M12_M12_Montrealarmcontroller_SoundAlarmState_run_Frame, suspect), 0 };
const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_root_enter_fc = { M12_M12_Montrealarmcontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_IdleState_run_fc = { M12_M12_Montrealarmcontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_CheckPushState_run_fc = { M12_M12_Montrealarmcontroller_CheckPushState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Montrealarmcontroller_root_run_fc = { M12_M12_Montrealarmcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Montrealarmcontroller_root = { &M12_M12_Montrealarmcontroller_root_run_fc, &M12_M12_Montrealarmcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Montrealarmcontroller_SoundAlarmState = { &M12_M12_Montrealarmcontroller_SoundAlarmState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Montrealarmcontroller_root, 0 };
const STATECONTROLLER M12_M12_Montrealarmcontroller_IdleState = { &M12_M12_Montrealarmcontroller_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Montrealarmcontroller_root, 0 };
const STATECONTROLLER M12_M12_Montrealarmcontroller_CheckPushState = { &M12_M12_Montrealarmcontroller_CheckPushState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Montrealarmcontroller_root, 0 };
static const SCRIPTIMPORT M12_M12_Montrealarmcontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Montrealarmcontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Montrealarmcontroller = {
    "M12_M12_Montrealarmcontroller",
    sizeof(M12_M12_Montrealarmcontroller_Variables),
    0x0,
    &M12_M12_Montrealarmcontroller_root,
    0,
    0,
    M12_M12_Montrealarmcontroller_ProcessMessage,
    M12_M12_Montrealarmcontroller_Initialize,
    M12_M12_Montrealarmcontroller_statics,
    M12_M12_Montrealarmcontroller_Imports,
    M12_M12_Montrealarmcontroller_StaticImports,
    M12_M12_Montrealarmcontroller_UnpackResources,
    M12_M12_Montrealarmcontroller_UnpackStaticResources,
    M12_M12_Montrealarmcontroller_properties
};

f32 M12_M12_Montrealarmcontroller_SoundAlarmState_run(ScriptState *pSS) {
    typedef struct {
        u8 pushed : 1;
        u8 visitorInside : 1;
        u8 alarmReady : 1;
        u8 : 5;
        REF firstGuard;
        REF secondGuard;
        u8 beforeAlarmReceiver[0x10 - 0xC];
        REF alarmReceiver;
        REF defaultCulprit;
        REF pusher;
        REF culprit;
        s32 alarmSound;
    } AlarmVariables;
    typedef char check_alarm_variables[(sizeof(void *) != 4 || sizeof(AlarmVariables) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF suspect;
    } AlarmFrame;
    typedef char check_alarm_frame[(sizeof(void *) != 4 || sizeof(AlarmFrame) == 0x18) ? 1 : -1];
    typedef struct {
        REF culprit;
        REF suspect;
    } AlarmMessage;
    AlarmMessage alarm;
    AlarmFrame *pFrame;
    AlarmVariables *variables;

    pFrame = (AlarmFrame *)__ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->header.m_pNextVariables == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->alarmReady) {
            variables->alarmReady = 0;
            pFrame->suspect = variables->culprit != 0 ? variables->culprit : variables->defaultCulprit;
            alarm.culprit = variables->culprit;
            alarm.suspect = pFrame->suspect;
            SF.SendScriptCommand(variables->alarmReceiver, MSG_m12_montrealarm, &alarm, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            alarm.culprit = variables->culprit;
            alarm.suspect = pFrame->suspect;
            SF.SendCommand(variables->firstGuard, MSG_m12_montrealarm, &alarm, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
            alarm.culprit = variables->culprit;
            alarm.suspect = pFrame->suspect;
            SF.SendCommand(variables->secondGuard, MSG_m12_montrealarm, &alarm, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            ScriptImports.Audio__Playsound3D(variables->alarmSound, pSS->m_rThis);
            ((ScriptStateChangeArguments *)pFrame->header.m_pNextVariables)->target = &M12_M12_Montrealarmcontroller_IdleState;
            __ob_rt_call_state(pSS, &pFrame->header, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
    default:
        pFrame->header.m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->header.m_pNextVariables);
        pFrame->header.m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M12_M12_Montrealarmcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Montrealarmcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->culprit = 0;
        pScriptVariables->visitorInside = 0;
        pScriptVariables->beingPushed = 0;
        pScriptVariables->alarmReady = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Montrealarmcontroller_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Montrealarmcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 10.0f;
    case 2:
        pScriptVariables->alarmReady = 1;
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

f32 M12_M12_Montrealarmcontroller_CheckPushState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Montrealarmcontroller_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->beingPushed && variables->visitorInside) {
            variables->beingPushed = 0;
            variables->culprit = variables->pusher;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Montrealarmcontroller_SoundAlarmState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Montrealarmcontroller_IdleState;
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

void M12_M12_Montrealarmcontroller_Imports(ScriptState *pSS) {
    M12_M12_Montrealarmcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->alarmReceiver, sizeof(pScriptVariables->alarmReceiver));
    SF.Input(&pScriptVariables->firstGuard, sizeof(pScriptVariables->firstGuard));
    SF.Input(&pScriptVariables->secondGuard, sizeof(pScriptVariables->secondGuard));
    SF.Input(&pScriptVariables->pusher, sizeof(pScriptVariables->pusher));
    SF.Input(&pScriptVariables->alarmSound, sizeof(pScriptVariables->alarmSound));
    SF.Input(&pScriptVariables->importedRefC, sizeof(pScriptVariables->importedRefC));
    SF.Input(&pScriptVariables->defaultCulprit, sizeof(pScriptVariables->defaultCulprit));
}

void M12_M12_Montrealarmcontroller_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Montrealarmcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->culprit = 0;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Montrealarmcontroller_SoundAlarmState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Montrealarmcontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Montrealarmcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->visitorInside = 1;
}

void M12_M12_Montrealarmcontroller_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Montrealarmcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->visitorInside = 0;
}

void M12_M12_Montrealarmcontroller_on_m12_beingpushed(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Montrealarmcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->beingPushed = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Montrealarmcontroller_CheckPushState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Montrealarmcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_checkinsideenter:
        M12_M12_Montrealarmcontroller_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m12_beingpushed:
        M12_M12_Montrealarmcontroller_on_m12_beingpushed(pSS, msg, pData);
        return;
    case MSG_activate:
        M12_M12_Montrealarmcontroller_on_activate(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M12_M12_Montrealarmcontroller_on_checkinsideleave(pSS, msg, pData);
        return;
    }
    return;
}

f32 M12_M12_Montrealarmcontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Montrealarmcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Montrealarmcontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Montrealarmcontroller_StaticImports(ScriptState *pSS) {
}

void M12_M12_Montrealarmcontroller_Initialize(void) {
}

void M12_M12_Montrealarmcontroller_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Montrealarmcontroller_UnpackStaticResources(ScriptState *pSS) {
}
