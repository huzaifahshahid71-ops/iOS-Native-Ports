#include "openblood/decompiled.h"
#include "M06_M06_Levelcontrol.h"
#include "M06_M06_Assassinleader.h"



extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);
f32 M06_M06_Levelcontrol_IsObjective3TargetKilled(ScriptState *pSS);

const FUNCTIONCONTROLLER M06_M06_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsObjective3TargetKilled_fc;
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsObjectiveTargetKilled_fc;
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsMoneyDelivered_fc;
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_GetGuardSuit_fc;
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_F1_fc;
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_TeaseTargetsState_run_fc;
const STATECONTROLLER M06_M06_Levelcontrol_TeaseTargetsState;
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_MissionFailedState_run_fc;
const STATECONTROLLER M06_M06_Levelcontrol_MissionFailedState;
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_root_run_fc;
const STATECONTROLLER M06_M06_Levelcontrol_root;
f32 M06_M06_Levelcontrol_root_enter(ScriptState *pSS);
f32 M06_M06_Levelcontrol_IsObjectiveTargetKilled(ScriptState *pSS);
f32 M06_M06_Levelcontrol_IsMoneyDelivered(ScriptState *pSS);
f32 M06_M06_Levelcontrol_GetGuardSuit(ScriptState *pSS);
f32 M06_M06_Levelcontrol_F1(ScriptState *pSS);
void M06_M06_Levelcontrol_Imports(ScriptState *pSS);
f32 M06_M06_Levelcontrol_TeaseTargetsState_run(ScriptState *pSS);
void M06_M06_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Levelcontrol_on_m06_briefcasepickedup(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Levelcontrol_on_m06_exit(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Levelcontrol_on_m06_moneydelivered(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Levelcontrol_MissionFailedState_run(ScriptState *pSS);
f32 M06_M06_Levelcontrol_root_run(ScriptState *pSS);
void M06_M06_Levelcontrol_StaticImports(ScriptState *pSS);
void M06_M06_Levelcontrol_Initialize(void);
void M06_M06_Levelcontrol_UnpackResources(ScriptState *pSS);
void M06_M06_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Levelcontrol_functions[] = { &M06_M06_Levelcontrol_IsObjectiveTargetKilled_fc, &M06_M06_Levelcontrol_F1_fc };
static const STATECONTROLLER *const M06_M06_Levelcontrol_virtual_states[] = { &M06_M06_Levelcontrol_MissionFailedState };
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_root_enter_fc = { M06_M06_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsObjective3TargetKilled_fc = { M06_M06_Levelcontrol_IsObjective3TargetKilled, sizeof(M06_M06_Levelcontrol_IsObjective3TargetKilled_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsObjectiveTargetKilled_fc = { M06_M06_Levelcontrol_IsObjectiveTargetKilled, sizeof(M06_M06_Levelcontrol_IsObjectiveTargetKilled_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsMoneyDelivered_fc = { M06_M06_Levelcontrol_IsMoneyDelivered, sizeof(M06_M06_Levelcontrol_IsMoneyDelivered_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_GetGuardSuit_fc = { M06_M06_Levelcontrol_GetGuardSuit, sizeof(M06_M06_Levelcontrol_GetGuardSuit_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_F1_fc = { M06_M06_Levelcontrol_F1, sizeof(M06_M06_Levelcontrol_F1_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_TeaseTargetsState_run_fc = { M06_M06_Levelcontrol_TeaseTargetsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_MissionFailedState_run_fc = { M06_M06_Levelcontrol_MissionFailedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Levelcontrol_root_run_fc = { M06_M06_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M06_M06_Levelcontrol_root = { &M06_M06_Levelcontrol_root_run_fc, &M06_M06_Levelcontrol_root_enter_fc, 0, 0, M06_M06_Levelcontrol_functions, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M06_M06_Levelcontrol_TeaseTargetsState = { &M06_M06_Levelcontrol_TeaseTargetsState_run_fc, 0, 0, 0, M06_M06_Levelcontrol_functions, 2, 2, &M06_M06_Levelcontrol_root, 0 };
const STATECONTROLLER M06_M06_Levelcontrol_MissionFailedState = { &M06_M06_Levelcontrol_MissionFailedState_run_fc, 0, 0, 0, M06_M06_Levelcontrol_functions, 2, 2, &M06_M06_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M06_M06_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M06_M06_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Levelcontrol = {
    "M06_M06_Levelcontrol",
    sizeof(M06_M06_Levelcontrol_Variables),
    0x0,
    &M06_M06_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    M06_M06_Levelcontrol_virtual_states,
    M06_M06_Levelcontrol_ProcessMessage,
    M06_M06_Levelcontrol_Initialize,
    M06_M06_Levelcontrol_statics,
    M06_M06_Levelcontrol_Imports,
    M06_M06_Levelcontrol_StaticImports,
    M06_M06_Levelcontrol_UnpackResources,
    M06_M06_Levelcontrol_UnpackStaticResources,
    M06_M06_Levelcontrol_properties
};

f32 M06_M06_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M06_M06_Levelcontrol_Variables *pScriptVariables;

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
        pScriptVariables->objective1TargetKilled = 0;
        pScriptVariables->objective2TargetKilled = 0;
        pScriptVariables->objective3TargetKilled = 0;
        pScriptVariables->moneyDelivered = 0;
        pScriptVariables->flag4_4 = 0;
        SF.SendCommand(pScriptVariables->exitAction, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->objective1Target, 1);
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->objective2Target, 2);
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->objective3Target, 3);
            break;
        }
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Levelcontrol_IsObjectiveTargetKilled(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Levelcontrol_IsObjectiveTargetKilled_Frame *frame;
    M06_M06_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Levelcontrol_IsObjectiveTargetKilled_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ((u32)pScriptVariables->flags >> 1) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Levelcontrol_IsMoneyDelivered(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Levelcontrol_IsMoneyDelivered_Frame *frame;
    M06_M06_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Levelcontrol_IsMoneyDelivered_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ((u32)pScriptVariables->flags >> 3) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Levelcontrol_GetGuardSuit(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Levelcontrol_GetGuardSuit_Frame *frame;
    M06_M06_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Levelcontrol_GetGuardSuit_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = pScriptVariables->guardSuit;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Levelcontrol_F1(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Levelcontrol_F1_Frame *frame;
    M06_M06_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Levelcontrol_F1_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = pScriptVariables->result;
    }
    return __ob_rt_return(pSS);
}

void M06_M06_Levelcontrol_Imports(ScriptState *pSS) {
    M06_M06_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->objective2Target, sizeof(pScriptVariables->objective2Target));
    SF.Input(&pScriptVariables->objective3Target, sizeof(pScriptVariables->objective3Target));
    SF.Input(&pScriptVariables->objective1Target, sizeof(pScriptVariables->objective1Target));
    SF.Input(&pScriptVariables->failTarget, sizeof(pScriptVariables->failTarget));
    SF.Input(&pScriptVariables->briefcasePickupTarget, sizeof(pScriptVariables->briefcasePickupTarget));
    SF.Input(&pScriptVariables->exitAction, sizeof(pScriptVariables->exitAction));
    SF.Input(&pScriptVariables->result, sizeof(pScriptVariables->result));
    SF.Input(&pScriptVariables->guardSuit, sizeof(pScriptVariables->guardSuit));
}

f32 M06_M06_Levelcontrol_TeaseTargetsState_run(ScriptState *pSS) {
    enum { Objective3TargetKilled = 1,
        Objective2TargetKilled = 2,
        MoneyDelivered = 8 };
    enum { MinimumTeaseDelay = 30,
        MaximumTeaseDelay = 45 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M06_M06_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags & MoneyDelivered) {
            pFrame->m_lFunctionIndex = 2;
            return (f32)ScriptImports.Engine__Randomrange(MinimumTeaseDelay, MaximumTeaseDelay);
        case 2:
            if (!(variables->flags & Objective2TargetKilled)) {
                SF.SendScriptCommand(variables->objective2Target, MSG_m06_tease, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
            case 3:;
            }
            pFrame->m_lFunctionIndex = 4;
            return (f32)ScriptImports.Engine__Randomrange(MinimumTeaseDelay, MaximumTeaseDelay);
        case 4:
            if (!(variables->flags & Objective3TargetKilled)) {
                SF.SendScriptCommand(variables->objective3Target, MSG_m06_tease, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:;
            }
        } else {
            pFrame->m_lFunctionIndex = 6;
            return 0.0f;
        case 6:;
        }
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

void M06_M06_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { Objective3TargetKilled = 1,
        Objective2TargetKilled = 2,
        Objective1TargetKilled = 4 };
    enum { TargetsObjective = 4 };
    M06_M06_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    const REF *victim = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (*victim == variables->objective2Target) {
        ScriptImports.Silevelcontrol__Completeobjective(2);
        variables->flags |= Objective2TargetKilled;
    } else if (*victim == variables->objective3Target) {
        ScriptImports.Silevelcontrol__Completeobjective(3);
        variables->flags |= Objective3TargetKilled;
    } else if (*victim == variables->objective1Target) {
        ScriptImports.Silevelcontrol__Completeobjective(1);
        variables->flags |= Objective1TargetKilled;
    } else if (*victim == variables->failTarget) {
        ((ScriptStateChangeArguments *)frame)->target = &M06_M06_Levelcontrol_MissionFailedState;
        __ob_rt_call_state(pSS, frame, 2, &__ob_rt_change_state);
    }
    if ((*victim == variables->objective2Target || *victim == variables->objective3Target) && (variables->flags & (Objective2TargetKilled | Objective3TargetKilled)) == (Objective2TargetKilled | Objective3TargetKilled)) {
        ScriptImports.Silevelcontrol__Completeobjective(TargetsObjective);
    }
    if ((*victim == variables->objective1Target || *victim == variables->objective2Target || *victim == variables->objective3Target) && (variables->flags & (Objective1TargetKilled | Objective2TargetKilled | Objective3TargetKilled)) == (Objective1TargetKilled | Objective2TargetKilled | Objective3TargetKilled)) {
        SF.SendCommand(variables->exitAction, MSG_actionshow, NULL, pSS->m_rThis);
    }
    SF.Free(frame);
}

void M06_M06_Levelcontrol_on_m06_briefcasepickedup(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->flags & 8) {
        SF.SendScriptCommand(pScriptVariables->objective1Target, MSG_m06_briefcasepickedup, NULL, pSS->m_rThis);
        SF.SendScriptCommand(pScriptVariables->briefcasePickupTarget, MSG_m06_briefcasepickedup, NULL, pSS->m_rThis);
    }
}

void M06_M06_Levelcontrol_on_m06_exit(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Silevelcontrol__Completeobjective(5);
    ScriptImports.Silevelcontrol__Missioncompleted();
}

void M06_M06_Levelcontrol_on_m06_moneydelivered(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->moneyDelivered = 1;
    SF.SendScriptCommand(pScriptVariables->objective1Target, MSG_m06_moneydelivered, NULL, pSS->m_rThis);
}

void M06_M06_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_characterkilled:
        M06_M06_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_m06_moneydelivered:
        M06_M06_Levelcontrol_on_m06_moneydelivered(pSS, msg, pData);
        return;
    case MSG_m06_exit:
        M06_M06_Levelcontrol_on_m06_exit(pSS, msg, pData);
        return;
    case MSG_m06_briefcasepickedup:
        M06_M06_Levelcontrol_on_m06_briefcasepickedup(pSS, msg, pData);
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

f32 M06_M06_Levelcontrol_MissionFailedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 2.0f;
    case 2:
        ScriptImports.Silevelcontrol__Missionfailed("AllLevels/Interface/MissionFailed/m06_politiciandied");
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

f32 M06_M06_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Levelcontrol_TeaseTargetsState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M06_M06_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M06_M06_Levelcontrol_Initialize(void) {
}

void M06_M06_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
