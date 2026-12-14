#include "openblood/decompiled.h"
#include "Alllevels/Levelcontrol.h"

#define M01_M01_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        s32 levelFlags; \
        struct { \
            u8 donKilled : 1; \
            u8 donSonKilled : 1; \
            u8 donSonSniffingCocaine : 1; \
            u8 exitMarkersShown : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF notifyTarget; \
    REF don; \
    REF donSon; \
    REF cutsequenceTarget; \
    REF exitMarkers;

typedef struct {
    M01_M01_LEVELCONTROL_VARIABLES
} M01_M01_Levelcontrol_Variables;
typedef char check_m01_m01_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Levelcontrol_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M01_M01_Levelcontrol_root_enter_Frame;
typedef char check_m01_m01_levelcontrol_root_enter_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Levelcontrol_root_enter_Frame) == 0x1c) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M01_M01_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Levelcontrol_state1_run_fc;
const STATECONTROLLER M01_M01_Levelcontrol_state1;
const FUNCTIONCONTROLLER M01_M01_Levelcontrol_root_run_fc;
const STATECONTROLLER M01_M01_Levelcontrol_root;
f32 M01_M01_Levelcontrol_root_enter(ScriptState *pSS);
void M01_M01_Levelcontrol_Imports(ScriptState *pSS);
f32 M01_M01_Levelcontrol_state1_run(ScriptState *pSS);
void M01_M01_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Levelcontrol_on_m01_donsonsniffscoke(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Levelcontrol_on_m01_exitplane(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Levelcontrol_root_run(ScriptState *pSS);
void M01_M01_Levelcontrol_StaticImports(ScriptState *pSS);
void M01_M01_Levelcontrol_Initialize(void);
void M01_M01_Levelcontrol_UnpackResources(ScriptState *pSS);
void M01_M01_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

static unsigned short M01_M01_Levelcontrol_root_enter_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M01_M01_Levelcontrol_root_enter_Frame, event), SC_MEMBER_END(M01_M01_Levelcontrol_root_enter_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M01_M01_Levelcontrol_root_enter_fc = { M01_M01_Levelcontrol_root_enter, sizeof(M01_M01_Levelcontrol_root_enter_Frame), SC_LOCALS_SIZE(M01_M01_Levelcontrol_root_enter_Frame, event), M01_M01_Levelcontrol_root_enter_fc_strings };
const FUNCTIONCONTROLLER M01_M01_Levelcontrol_state1_run_fc = { M01_M01_Levelcontrol_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Levelcontrol_root_run_fc = { M01_M01_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M01_M01_Levelcontrol_root = { &M01_M01_Levelcontrol_root_run_fc, &M01_M01_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M01_M01_Levelcontrol_state1 = { &M01_M01_Levelcontrol_state1_run_fc, 0, 0, 0, 0, 2, 2, &M01_M01_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M01_M01_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Levelcontrol = {
    "M01_M01_Levelcontrol",
    sizeof(M01_M01_Levelcontrol_Variables),
    0x0,
    &M01_M01_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    0,
    M01_M01_Levelcontrol_ProcessMessage,
    M01_M01_Levelcontrol_Initialize,
    M01_M01_Levelcontrol_statics,
    M01_M01_Levelcontrol_Imports,
    M01_M01_Levelcontrol_StaticImports,
    M01_M01_Levelcontrol_UnpackResources,
    M01_M01_Levelcontrol_UnpackStaticResources,
    M01_M01_Levelcontrol_properties
};

f32 M01_M01_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    M01_M01_Levelcontrol_root_enter_Frame *frame = (M01_M01_Levelcontrol_root_enter_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Levelcontrol_root_enter_fc);
        return SC_CONTINUE;
    case 2: {
        REF markers = variables->exitMarkers;
        variables->donKilled = 0;
        variables->donSonKilled = 0;
        variables->exitMarkersShown = 0;
        variables->donSonSniffingCocaine = 0;
        frame->event.pData = NULL;
        void (*sendEvent)(REF, ScriptEventArgument) = ScriptImports.Zlist__Sendeventtolist_with_event;
        frame->event.zmsg = MSG_actionhide;
        sendEvent(markers, frame->event);
        ScriptImports.Silevelcontrol__Settargetnum(variables->don, 1);
        ScriptImports.Silevelcontrol__Settargetnum(variables->donSon, 2);
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Levelcontrol_Imports(ScriptState *pSS) {
    M01_M01_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->don, sizeof(pScriptVariables->don));
    SF.Input(&pScriptVariables->donSon, sizeof(pScriptVariables->donSon));
    SF.Input(&pScriptVariables->notifyTarget, sizeof(pScriptVariables->notifyTarget));
    SF.Input(&pScriptVariables->exitMarkers, sizeof(pScriptVariables->exitMarkers));
    SF.Input(&pScriptVariables->cutsequenceTarget, sizeof(pScriptVariables->cutsequenceTarget));
}

f32 M01_M01_Levelcontrol_state1_run(ScriptState *pSS) {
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

void M01_M01_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    enum {
        SonEliminatedMsg = MSG_m01_donsondead
    };

    M01_M01_Levelcontrol_Variables *vars = pSS->m_pScriptVariables;
    REF eliminatedActor = *(const REF *)pData;

    if (eliminatedActor == vars->don) {
        vars->donKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(1);
    } else if (eliminatedActor == vars->donSon) {
        SF.SendScriptCommand(vars->notifyTarget, SonEliminatedMsg, NULL, pSS->m_rThis);
        vars->donSonKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(2);
    }
    if (vars->donKilled && vars->donSonKilled) {
        ZSC_EVENT event;
        vars->exitMarkersShown = 1;
        event.pData = NULL;
        event.zmsg = MSG_actionshow;
        ScriptImports.Zlist__Sendeventtolist_with_event(vars->exitMarkers, event);
    }
}

void M01_M01_Levelcontrol_on_m01_donsonsniffscoke(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 levelFlags2;
    M01_M01_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    levelFlags2 = pScriptVariables->levelFlags;
    if (levelFlags2 & 4) {
        pScriptVariables->levelFlags = levelFlags2 & ~4;
        return;
    }
    pScriptVariables->levelFlags = levelFlags2 | 4;
}

void M01_M01_Levelcontrol_on_m01_exitplane(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 messageData;
    M01_M01_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Silevelcontrol__Completeobjective(3);
    ScriptImports.Silevelcontrol__Remove_Existing_Eventcam();
    messageData = 0;
    SF.SendCommand(pScriptVariables->cutsequenceTarget, MSG_cutsequence_startscene2, &messageData, pSS->m_rThis);
}

void M01_M01_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_characterkilled:
        M01_M01_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_m01_donsonsniffscoke:
        M01_M01_Levelcontrol_on_m01_donsonsniffscoke(pSS, msg, pData);
        return;
    case MSG_m01_exitplane:
        M01_M01_Levelcontrol_on_m01_exitplane(pSS, msg, pData);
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

f32 M01_M01_Levelcontrol_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M01_M01_Levelcontrol_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Levelcontrol_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M01_M01_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M01_M01_Levelcontrol_Initialize(void) {
}

void M01_M01_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
