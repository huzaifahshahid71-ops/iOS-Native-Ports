#include "openblood/decompiled.h"
#include "Alllevels/Levelcontrol.h"
#include "M03_M03_Levelcontrol_Variables.h"

typedef struct {
    LocalVarEntry header;
    REF explosionSource;
    ZSC_EVENT alarm;
    ePerceptionType type;
    f32 unknown24;
    v3 pos;
    REF unknown34;
    eInterestlevel level;
    ScriptReference dress;
    f32 time;
    ePerceptionInfo info;
    v3 explosivePosition;
} M03_M03_Levelcontrol_RaiseExplosionAlarm_Frame;
typedef char check_m03_m03_levelcontrol_raiseexplosionalarm_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Levelcontrol_RaiseExplosionAlarm_Frame) == 0x54) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M03_M03_Levelcontrol_ChandelierExplosionState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_ChandelierExplosionState_run_fc;
const STATECONTROLLER M03_M03_Levelcontrol_ChandelierExplosionState;
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_IdleState_run_fc;
const STATECONTROLLER M03_M03_Levelcontrol_IdleState;
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_LightRigExplosionState_run_fc;
const STATECONTROLLER M03_M03_Levelcontrol_LightRigExplosionState;
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_root_run_fc;
const STATECONTROLLER M03_M03_Levelcontrol_root;
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_RaiseExplosionAlarm_fc;
f32 M03_M03_Levelcontrol_ChandelierExplosionState_enter(ScriptState *pSS);
f32 M03_M03_Levelcontrol_ChandelierExplosionState_run(ScriptState *pSS);
f32 M03_M03_Levelcontrol_root_enter(ScriptState *pSS);
void M03_M03_Levelcontrol_Imports(ScriptState *pSS);
f32 M03_M03_Levelcontrol_IdleState_run(ScriptState *pSS);
f32 M03_M03_Levelcontrol_LightRigExplosionState_run(ScriptState *pSS);
void M03_M03_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Levelcontrol_on_evm03_chanderlerblownup(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Levelcontrol_on_evm03_exitboxenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Levelcontrol_on_evm03_lightrigblownup(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Levelcontrol_on_evm03_singerdead(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Levelcontrol_root_run(ScriptState *pSS);
void M03_M03_Levelcontrol_StaticImports(ScriptState *pSS);
void M03_M03_Levelcontrol_Initialize(void);
f32 M03_M03_Levelcontrol_RaiseExplosionAlarm(ScriptState *pSS);
void M03_M03_Levelcontrol_UnpackResources(ScriptState *pSS);
void M03_M03_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

static const STATECONTROLLER *const M03_M03_Levelcontrol_virtual_states[] = { &M03_M03_Levelcontrol_ChandelierExplosionState };
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_ChandelierExplosionState_enter_fc = { M03_M03_Levelcontrol_ChandelierExplosionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_ChandelierExplosionState_run_fc = { M03_M03_Levelcontrol_ChandelierExplosionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_root_enter_fc = { M03_M03_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_IdleState_run_fc = { M03_M03_Levelcontrol_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_LightRigExplosionState_run_fc = { M03_M03_Levelcontrol_LightRigExplosionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_root_run_fc = { M03_M03_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M03_M03_Levelcontrol_RaiseExplosionAlarm_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M03_M03_Levelcontrol_RaiseExplosionAlarm_Frame, alarm), SC_MEMBER_END(M03_M03_Levelcontrol_RaiseExplosionAlarm_Frame, alarm.pData), FIXUP_END };
const FUNCTIONCONTROLLER M03_M03_Levelcontrol_RaiseExplosionAlarm_fc = { M03_M03_Levelcontrol_RaiseExplosionAlarm, sizeof(M03_M03_Levelcontrol_RaiseExplosionAlarm_Frame), SC_LOCALS_SIZE(M03_M03_Levelcontrol_RaiseExplosionAlarm_Frame, alarm), M03_M03_Levelcontrol_RaiseExplosionAlarm_fc_strings };
const STATECONTROLLER M03_M03_Levelcontrol_root = { &M03_M03_Levelcontrol_root_run_fc, &M03_M03_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M03_M03_Levelcontrol_ChandelierExplosionState = { &M03_M03_Levelcontrol_ChandelierExplosionState_run_fc, &M03_M03_Levelcontrol_ChandelierExplosionState_enter_fc, 0, 0, 0, 2, 2, &M03_M03_Levelcontrol_root, 0 };
const STATECONTROLLER M03_M03_Levelcontrol_IdleState = { &M03_M03_Levelcontrol_IdleState_run_fc, 0, 0, 0, 0, 2, 2, &M03_M03_Levelcontrol_root, 0 };
const STATECONTROLLER M03_M03_Levelcontrol_LightRigExplosionState = { &M03_M03_Levelcontrol_LightRigExplosionState_run_fc, 0, 0, 0, 0, 2, 2, &M03_M03_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M03_M03_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Levelcontrol = {
    "M03_M03_Levelcontrol",
    sizeof(M03_M03_Levelcontrol_Variables),
    0x0,
    &M03_M03_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    M03_M03_Levelcontrol_virtual_states,
    M03_M03_Levelcontrol_ProcessMessage,
    M03_M03_Levelcontrol_Initialize,
    M03_M03_Levelcontrol_statics,
    M03_M03_Levelcontrol_Imports,
    M03_M03_Levelcontrol_StaticImports,
    M03_M03_Levelcontrol_UnpackResources,
    M03_M03_Levelcontrol_UnpackStaticResources,
    M03_M03_Levelcontrol_properties
};

f32 M03_M03_Levelcontrol_ChandelierExplosionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->chandelierGeom);
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Levelcontrol_ChandelierExplosionState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF source;
        ZSC_EVENT alarm;
        ScriptPerception explosion;
        v3 explosivePosition;
    } ExplosionAlarmFrame;
    typedef char check_explosion_alarm_frame[(sizeof(void *) != 4 || sizeof(ExplosionAlarmFrame) == 0x54) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ExplosionAlarmFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ExplosionAlarmFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 2.0f;
    case 2:
        ((M03_M03_Levelcontrol_RaiseExplosionAlarm_Frame *)pFrame->m_pNextVariables)->explosionSource = variables->chandelier;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Levelcontrol_RaiseExplosionAlarm_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Levelcontrol_IdleState;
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

f32 M03_M03_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Levelcontrol_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->objectiveTwoDone = 0;
        pScriptVariables->objectiveOneDone = 0;
        SF.SendCommand(pScriptVariables->actionReceiver, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->objectiveTwoTarget, 2);
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->objectiveOneTarget, 1);
            break;
        }
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Levelcontrol_Imports(ScriptState *pSS) {
    M03_M03_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->objectiveTwoTarget, sizeof(pScriptVariables->objectiveTwoTarget));
    SF.Input(&pScriptVariables->objectiveOneTarget, sizeof(pScriptVariables->objectiveOneTarget));
    SF.Input(&pScriptVariables->actionReceiver, sizeof(pScriptVariables->actionReceiver));
    SF.Input(&pScriptVariables->alarmBox, sizeof(pScriptVariables->alarmBox));
    SF.Input(&pScriptVariables->chandelier, sizeof(pScriptVariables->chandelier));
    SF.Input(&pScriptVariables->chandelierGeom, sizeof(pScriptVariables->chandelierGeom));
    SF.Input(&pScriptVariables->lightRig, sizeof(pScriptVariables->lightRig));
    SF.Input(&pScriptVariables->sceneTwoCutSequence, sizeof(pScriptVariables->sceneTwoCutSequence));
}

f32 M03_M03_Levelcontrol_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1000.0f;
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

f32 M03_M03_Levelcontrol_LightRigExplosionState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF source;
        ZSC_EVENT alarm;
        ScriptPerception explosion;
        v3 explosivePosition;
    } ExplosionAlarmFrame;
    typedef char check_explosion_alarm_frame[(sizeof(void *) != 4 || sizeof(ExplosionAlarmFrame) == 0x54) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ExplosionAlarmFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ExplosionAlarmFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 2.0f;
    case 2:
        ((M03_M03_Levelcontrol_RaiseExplosionAlarm_Frame *)pFrame->m_pNextVariables)->explosionSource = variables->lightRig;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Levelcontrol_RaiseExplosionAlarm_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Levelcontrol_IdleState;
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

void M03_M03_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u32 beforeObjectives;
        struct {
            u8 objectiveTwoDone : 1;
            u8 objectiveOneDone : 1;
            u8 : 6;
            u8 unused[3];
        } objectives;
        u8 beforeActionReceiver[0x14 - 0x8];
        REF actionReceiver;
        u8 beforeObjectiveTargets[0x1C - 0x18];
        REF objectiveOneTarget;
        REF objectiveTwoTarget;
    } ObjectiveVariables;
    typedef char check_objective_variables[(sizeof(void *) != 4 || sizeof(ObjectiveVariables) == 0x24) ? 1 : -1];
    typedef struct { REF object; } ObjectEvent;
    ObjectiveVariables *variables = pSS->m_pScriptVariables;
    const ObjectEvent *event = pData;
    REF object = event->object;

    if (object == variables->objectiveTwoTarget) {
        variables->objectives.objectiveTwoDone = 1;
        ScriptImports.Silevelcontrol__Completeobjective(2);
    } else if (object == variables->objectiveOneTarget && !variables->objectives.objectiveOneDone) {
        variables->objectives.objectiveOneDone = 1;
        ScriptImports.Silevelcontrol__Completeobjective(1);
    }
    if (variables->objectives.objectiveTwoDone && variables->objectives.objectiveOneDone) {
        SF.SendCommand(variables->actionReceiver, MSG_actionshow, NULL, pSS->m_rThis);
    }
}

void M03_M03_Levelcontrol_on_evm03_chanderlerblownup(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Levelcontrol_ChandelierExplosionState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Levelcontrol_on_evm03_exitboxenter(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 messageData;
    M03_M03_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Silevelcontrol__Remove_Existing_Eventcam();
    messageData = 0;
    SF.SendCommand(pScriptVariables->sceneTwoCutSequence, MSG_cutsequence_startscene2, &messageData, pSS->m_rThis);
}

void M03_M03_Levelcontrol_on_evm03_lightrigblownup(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Levelcontrol_LightRigExplosionState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Levelcontrol_on_evm03_singerdead(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Zhm3Actor__Changemapiconandcharactertype(pScriptVariables->objectiveOneTarget, eCharacterType_Target, 1);
    pScriptVariables->objectiveOneDone = 1;
    ScriptImports.Silevelcontrol__Completeobjective(1);
}

void M03_M03_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_chanderlerblownup:
        M03_M03_Levelcontrol_on_evm03_chanderlerblownup(pSS, msg, pData);
        return;
    case MSG_characterkilled:
        M03_M03_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_evm03_singerdead:
        M03_M03_Levelcontrol_on_evm03_singerdead(pSS, msg, pData);
        return;
    case MSG_evm03_lightrigblownup:
        M03_M03_Levelcontrol_on_evm03_lightrigblownup(pSS, msg, pData);
        return;
    case MSG_evm03_exitboxenter:
        M03_M03_Levelcontrol_on_evm03_exitboxenter(pSS, msg, pData);
        return;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            bHandled = 0;
            return;
        }
    }
}

f32 M03_M03_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Levelcontrol_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M03_M03_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M03_M03_Levelcontrol_Initialize(void) {
}

f32 M03_M03_Levelcontrol_RaiseExplosionAlarm(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF source;
        ZSC_EVENT alarm;
        ScriptPerception explosion;
        v3 explosivePosition;
    } ExplosionAlarmFrame;
    typedef char check_explosion_alarm_frame[(sizeof(void *) != 4 || sizeof(ExplosionAlarmFrame) == 0x54) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    volatile ExplosionAlarmFrame *frame = (volatile ExplosionAlarmFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        void (*const *sendEventToActorsInBox)(REF rBox, ScriptEventArgument event);

        ScriptImports.Scene__Getobjectposition((v3 *)&frame->explosivePosition, frame->source);
        sendEventToActorsInBox = &ScriptImports.Actorcommunication__Sendeventtoactorsinbox_with_event;
        frame->explosion.type = ePerceptionType_Sound_Explosion;
        frame->explosion.distance = 0.0f;
        frame->explosion.pos = frame->explosivePosition;
        frame->explosion.source = frame->source;
        frame->explosion.level = eInterestlevel_Dangerous;
        frame->explosion.dress = 0;
        frame->explosion.time = ScriptImports.Engine__Gettime();
        frame->explosion.info = ePerceptionInfo_NONE;
        frame->alarm.pData = (void *)&frame->explosion;
        frame->alarm.zmsg = MSG_perception;
        (*sendEventToActorsInBox)(variables->alarmBox, frame->alarm);
    }
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
