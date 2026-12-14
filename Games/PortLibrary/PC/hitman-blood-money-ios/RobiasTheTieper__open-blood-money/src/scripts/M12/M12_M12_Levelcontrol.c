#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "M12_M12_Levelcontrol.h"
#include "M12_Useable_Marinedrillpoint.h"

typedef struct {
    LocalVarEntry header;
    u32 civilianState;
} M12_M12_Levelcontrol_IdleState_run_Frame;
typedef char check_m12_m12_levelcontrol_idlestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Levelcontrol_IdleState_run_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);
f32 M12_Useable_Marinedrillpoint_IsWearingRequiredSuit(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_fc;
const FUNCTIONCONTROLLER M12_M12_Levelcontrol_IdleState_run_fc;
const STATECONTROLLER M12_M12_Levelcontrol_IdleState;
const FUNCTIONCONTROLLER M12_M12_Levelcontrol_ShowdownState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Levelcontrol_ShowdownState_destroy_fc;
const STATECONTROLLER M12_M12_Levelcontrol_ShowdownState;
const FUNCTIONCONTROLLER M12_M12_Levelcontrol_root_run_fc;
const STATECONTROLLER M12_M12_Levelcontrol_root;
f32 M12_M12_Levelcontrol_root_enter(ScriptState *pSS);
void M12_M12_Levelcontrol_Imports(ScriptState *pSS);
f32 M12_M12_Levelcontrol_IdleState_run(ScriptState *pSS);
void M12_M12_Levelcontrol_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Levelcontrol_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Levelcontrol_on_m12_bombexploded(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Levelcontrol_on_m12_startshowdown(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Levelcontrol_ShowdownState_enter(ScriptState *pSS);
f32 M12_M12_Levelcontrol_ShowdownState_destroy(ScriptState *pSS);
void M12_M12_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Levelcontrol_root_run(ScriptState *pSS);
void M12_M12_Levelcontrol_StaticImports(ScriptState *pSS);
void M12_M12_Levelcontrol_Initialize(void);
void M12_M12_Levelcontrol_UnpackResources(ScriptState *pSS);
void M12_M12_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

static const STATECONTROLLER *const M12_M12_Levelcontrol_virtual_states[] = { &M12_M12_Levelcontrol_ShowdownState };
const FUNCTIONCONTROLLER M12_M12_Levelcontrol_root_enter_fc = { M12_M12_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_fc = { M12_Useable_Marinedrillpoint_IsWearingRequiredSuit, sizeof(M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Levelcontrol_IdleState_run_fc = { M12_M12_Levelcontrol_IdleState_run, sizeof(M12_M12_Levelcontrol_IdleState_run_Frame), SC_LOCALS_SIZE(M12_M12_Levelcontrol_IdleState_run_Frame, civilianState), 0 };
const FUNCTIONCONTROLLER M12_M12_Levelcontrol_ShowdownState_enter_fc = { M12_M12_Levelcontrol_ShowdownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Levelcontrol_ShowdownState_destroy_fc = { M12_M12_Levelcontrol_ShowdownState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Levelcontrol_root_run_fc = { M12_M12_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Levelcontrol_root = { &M12_M12_Levelcontrol_root_run_fc, &M12_M12_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M12_M12_Levelcontrol_IdleState = { &M12_M12_Levelcontrol_IdleState_run_fc, 0, 0, 0, 0, 2, 2, &M12_M12_Levelcontrol_root, 0 };
const STATECONTROLLER M12_M12_Levelcontrol_ShowdownState = { &SuspendState_run_fc, &M12_M12_Levelcontrol_ShowdownState_enter_fc, &M12_M12_Levelcontrol_ShowdownState_destroy_fc, 0, 0, 2, 2, &M12_M12_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M12_M12_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Levelcontrol = {
    "M12_M12_Levelcontrol",
    sizeof(M12_M12_Levelcontrol_Variables),
    0x0,
    &M12_M12_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    M12_M12_Levelcontrol_virtual_states,
    M12_M12_Levelcontrol_ProcessMessage,
    M12_M12_Levelcontrol_Initialize,
    M12_M12_Levelcontrol_statics,
    M12_M12_Levelcontrol_Imports,
    M12_M12_Levelcontrol_StaticImports,
    M12_M12_Levelcontrol_UnpackResources,
    M12_M12_Levelcontrol_UnpackStaticResources,
    M12_M12_Levelcontrol_properties
};

f32 M12_M12_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 civilianRef2;
    M12_M12_Levelcontrol_Variables *pScriptVariables;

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
        pScriptVariables->unknown40 = 0;
        pScriptVariables->secondTargetKilled = 0;
        pScriptVariables->firstTargetKilled = 0;
        pScriptVariables->doorLocked = 1;
        pScriptVariables->flag4_1 = 0;
        SF.SendCommand(pScriptVariables->firstActionMarker, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(pScriptVariables->secondActionMarker, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        SF.SendCommand(pScriptVariables->lockedDoor, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        SF.SendCommand(pScriptVariables->fourthActionMarker, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        civilianRef2 = pScriptVariables->civilianRef;
        if (civilianRef2 != 0) {
            SF.SendScriptCommand(civilianRef2, MSG_actordead, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        }
    case 7:
        ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->firstTarget, 1);
        ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->secondTarget, 2);
        break;
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Levelcontrol_Imports(ScriptState *pSS) {
    M12_M12_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->firstActionMarker, sizeof(pScriptVariables->firstActionMarker));
    SF.Input(&pScriptVariables->secondTarget, sizeof(pScriptVariables->secondTarget));
    SF.Input(&pScriptVariables->firstTarget, sizeof(pScriptVariables->firstTarget));
    SF.Input(&pScriptVariables->civilianRef, sizeof(pScriptVariables->civilianRef));
    SF.Input(&pScriptVariables->itemPlacedListener, sizeof(pScriptVariables->itemPlacedListener));
    SF.Input(&pScriptVariables->importedRef24, sizeof(pScriptVariables->importedRef24));
    SF.Input(&pScriptVariables->secondActionMarker, sizeof(pScriptVariables->secondActionMarker));
    SF.Input(&pScriptVariables->lockedDoor, sizeof(pScriptVariables->lockedDoor));
    SF.Input(&pScriptVariables->thirdActionMarker, sizeof(pScriptVariables->thirdActionMarker));
    SF.Input(&pScriptVariables->importedRef38, sizeof(pScriptVariables->importedRef38));
    SF.Input(&pScriptVariables->fourthActionMarker, sizeof(pScriptVariables->fourthActionMarker));
    SF.Input(&pScriptVariables->requiredSuit, sizeof(pScriptVariables->requiredSuit));
    SF.Input(&pScriptVariables->object1, sizeof(pScriptVariables->object1));
    SF.Input(&pScriptVariables->bombListener, sizeof(pScriptVariables->bombListener));
}

f32 M12_M12_Levelcontrol_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M12_M12_Levelcontrol_IdleState_run_Frame *vframe;
    ScriptState *alien;
    f32 result;
    u16 nextFunctionIndex;
    M12_M12_Levelcontrol_Variables *pScriptVariables;
    Alllevels_Civilian_Variables *alienVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Levelcontrol_IdleState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        nextFunctionIndex = 2;
        if (pScriptVariables->civilianRef != 0) {
            pFrame->m_lFunctionIndex = nextFunctionIndex;
            return 5.0f;
        }
    case 3:
    case 4:
    case 6:
check_idle_timeout:
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return result;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1000.0f;
    case 2:
        vframe->civilianState = SF.FindScriptStateByRef(pScriptVariables->civilianRef, "alllevels.civilian");
        alien = SF.GetAlienScriptState(vframe->civilianState);
        result = SC_TERMINATE;
        if (alien == NULL) {
            return result;
        }
        alienVariables = alien->m_pScriptVariables;
        alienVariables->bodyFoundCounted = 1;
        goto check_idle_timeout;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        result = 0.0f;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return result;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M12_M12_Levelcontrol_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Silevelcontrol__Missioncompleted();
}

void M12_M12_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_characterkilled_Payload *payload = pData;
    s32 killedCharacter;
    M12_M12_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->character == pScriptVariables->secondTarget) {
        pScriptVariables->secondTargetKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(2);
    }
    if (payload->character == pScriptVariables->firstTarget) {
        pScriptVariables->firstTargetKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(1);
    }
    killedCharacter = payload->character;
    if (((killedCharacter == pScriptVariables->secondTarget) || (killedCharacter == pScriptVariables->firstTarget)) && ((pScriptVariables->levelFlags & 5) == 5)) {
        SF.SendCommand(pScriptVariables->firstActionMarker, MSG_actionshow, NULL, pSS->m_rThis);
    }
}

void M12_M12_Levelcontrol_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_itemplaced_Payload *payload = pData;
    struct {
        u32 word0;
        u32 word1;
    } messageData;
    u32 owner;
    M12_M12_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    owner = ScriptImports.Item__Getowner(payload->item);
    messageData.word0 = payload->item;
    messageData.word1 = owner;
    SF.SendScriptCommand(pScriptVariables->itemPlacedListener, MSG_m12_doxray, &messageData, pSS->m_rThis);
}

void M12_M12_Levelcontrol_on_m12_bombexploded(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m12_bombexploded_Payload *payload = pData;
    M12_M12_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (ScriptImports.Scene__Getdistancebetweenobjects(pScriptVariables->object1, payload->object2) < 1000.0f) {
        SF.SendScriptCommand(pScriptVariables->bombListener, MSG_activate, NULL, pSS->m_rThis);
    }
}

void M12_M12_Levelcontrol_on_m12_startshowdown(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Levelcontrol_ShowdownState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

f32 M12_M12_Levelcontrol_ShowdownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Levelcontrol_IdleState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Levelcontrol_ShowdownState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->levelFlags & 8) {
            SF.SendScriptCommand(pScriptVariables->firstTarget, MSG_m12_startshowdown, NULL, pSS->m_rThis);
            if (!__ob_rt_check_timeout(pSS, 2)) {
            case 2:
                pScriptVariables->doorLocked = 0;
unlock_showdown_door:
                SF.SendCommand(pScriptVariables->lockedDoor, MSG_msg_unlockdoor, NULL, pSS->m_rThis);
                if (!__ob_rt_check_timeout(pSS, 3)) {
                case 3:
                    SF.SendCommand(pScriptVariables->lockedDoor, MSG_actionshow, NULL, pSS->m_rThis);
                    if (!__ob_rt_check_timeout(pSS, 4)) {
                    case 4:
                        SF.SendCommand(pScriptVariables->thirdActionMarker, MSG_actionhide, NULL, pSS->m_rThis);
                        if (!__ob_rt_check_timeout(pSS, 5)) {
                            break;
                        }
                    }
                }
            }
            return 0.0f;
        }
        goto unlock_showdown_door;
    case 5:
        break;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_activate:
        M12_M12_Levelcontrol_on_activate(pSS, msg, pData);
        return;
    case MSG_characterkilled:
        M12_M12_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_m12_startshowdown:
        M12_M12_Levelcontrol_on_m12_startshowdown(pSS, msg, pData);
        return;
    case MSG_m12_bombexploded:
        M12_M12_Levelcontrol_on_m12_bombexploded(pSS, msg, pData);
        return;
    case MSG_itemplaced:
        M12_M12_Levelcontrol_on_itemplaced(pSS, msg, pData);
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

f32 M12_M12_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Levelcontrol_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M12_M12_Levelcontrol_Initialize(void) {
}

void M12_M12_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
