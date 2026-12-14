#include "openblood/decompiled.h"
#include "M09_M09_Blackwiddow.h"
#include "M09_M09_Levelcontrol.h"
#include "M09_M09_Crapganggroom.h"

#define M09_M09_WEDDINGBELLSCRIPT_VARIABLES \
    union { \
        s32 bellScriptFlags; \
        struct { \
            u8 bellRung : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF listeners;

typedef struct {
    M09_M09_WEDDINGBELLSCRIPT_VARIABLES
} M09_M09_Weddingbellscript_Variables;
typedef char check_m09_m09_weddingbellscript_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Weddingbellscript_Variables) == 0x8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M09_M09_Weddingbellscript_EndWeddingState_run_Frame;
typedef char check_m09_m09_weddingbellscript_endweddingstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddingbellscript_EndWeddingState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M09_M09_Weddingbellscript_FireworksState_run_Frame;
typedef char check_m09_m09_weddingbellscript_fireworksstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddingbellscript_FireworksState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 groomDead : 1;
            u8 widowDead : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF groom;
    REF widow;
    ZSC_EVENT bellEvent;
    REF levelControlScript;
    REF groomScript;
    REF widowScript;
} M09_M09_Weddingbellscript_WeddingBellActiveState_run_Frame;
typedef char check_m09_m09_weddingbellscript_weddingbellactivestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddingbellscript_WeddingBellActiveState_run_Frame) == 0x34) ? 1 : -1];

const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_IdleState_run_fc;
const STATECONTROLLER M09_M09_Weddingbellscript_IdleState;
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_root_run_fc;
const STATECONTROLLER M09_M09_Weddingbellscript_root;
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_FireworksState_run_fc;
const STATECONTROLLER M09_M09_Weddingbellscript_FireworksState;
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_WeddingBellActiveState_run_fc;
const STATECONTROLLER M09_M09_Weddingbellscript_WeddingBellActiveState;
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_EndWeddingState_run_fc;
const STATECONTROLLER M09_M09_Weddingbellscript_EndWeddingState;
f32 M09_M09_Weddingbellscript_root_enter(ScriptState *pSS);
void M09_M09_Weddingbellscript_Imports(ScriptState *pSS);
f32 M09_M09_Weddingbellscript_IdleState_run(ScriptState *pSS);
void M09_M09_Weddingbellscript_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddingbellscript_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddingbellscript_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Weddingbellscript_root_run(ScriptState *pSS);
void M09_M09_Weddingbellscript_StaticImports(ScriptState *pSS);
void M09_M09_Weddingbellscript_Initialize(void);
void M09_M09_Weddingbellscript_FireworksState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddingbellscript_FireworksState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Weddingbellscript_FireworksState_run(ScriptState *pSS);
void M09_M09_Weddingbellscript_WeddingBellActiveState_on_deactivate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddingbellscript_WeddingBellActiveState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Weddingbellscript_WeddingBellActiveState_run(ScriptState *pSS);
void M09_M09_Weddingbellscript_UnpackResources(ScriptState *pSS);
void M09_M09_Weddingbellscript_UnpackStaticResources(ScriptState *pSS);
f32 M09_M09_Weddingbellscript_EndWeddingState_run(ScriptState *pSS);

const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_root_enter_fc = { M09_M09_Weddingbellscript_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_IdleState_run_fc = { M09_M09_Weddingbellscript_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_root_run_fc = { M09_M09_Weddingbellscript_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Weddingbellscript_FireworksState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Weddingbellscript_FireworksState_run_Frame, event), SC_MEMBER_END(M09_M09_Weddingbellscript_FireworksState_run_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_FireworksState_run_fc = { M09_M09_Weddingbellscript_FireworksState_run, sizeof(M09_M09_Weddingbellscript_FireworksState_run_Frame), SC_LOCALS_SIZE(M09_M09_Weddingbellscript_FireworksState_run_Frame, event), M09_M09_Weddingbellscript_FireworksState_run_fc_strings };
static unsigned short M09_M09_Weddingbellscript_WeddingBellActiveState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Weddingbellscript_WeddingBellActiveState_run_Frame, bellEvent), SC_MEMBER_END(M09_M09_Weddingbellscript_WeddingBellActiveState_run_Frame, bellEvent.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_WeddingBellActiveState_run_fc = { M09_M09_Weddingbellscript_WeddingBellActiveState_run, sizeof(M09_M09_Weddingbellscript_WeddingBellActiveState_run_Frame), SC_LOCALS_SIZE(M09_M09_Weddingbellscript_WeddingBellActiveState_run_Frame, frameFlags), M09_M09_Weddingbellscript_WeddingBellActiveState_run_fc_strings };
static unsigned short M09_M09_Weddingbellscript_EndWeddingState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Weddingbellscript_EndWeddingState_run_Frame, event), SC_MEMBER_END(M09_M09_Weddingbellscript_EndWeddingState_run_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Weddingbellscript_EndWeddingState_run_fc = { M09_M09_Weddingbellscript_EndWeddingState_run, sizeof(M09_M09_Weddingbellscript_EndWeddingState_run_Frame), SC_LOCALS_SIZE(M09_M09_Weddingbellscript_EndWeddingState_run_Frame, event), M09_M09_Weddingbellscript_EndWeddingState_run_fc_strings };
const STATECONTROLLER M09_M09_Weddingbellscript_root = { &M09_M09_Weddingbellscript_root_run_fc, &M09_M09_Weddingbellscript_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M09_M09_Weddingbellscript_IdleState = { &M09_M09_Weddingbellscript_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M09_M09_Weddingbellscript_root, 0 };
const STATECONTROLLER M09_M09_Weddingbellscript_FireworksState = { &M09_M09_Weddingbellscript_FireworksState_run_fc, 0, 0, M09_M09_Weddingbellscript_FireworksState_messages, 0, 2, 1, &M09_M09_Weddingbellscript_root, 0 };
const STATECONTROLLER M09_M09_Weddingbellscript_WeddingBellActiveState = { &M09_M09_Weddingbellscript_WeddingBellActiveState_run_fc, 0, 0, M09_M09_Weddingbellscript_WeddingBellActiveState_messages, 0, 2, 1, &M09_M09_Weddingbellscript_root, 0 };
const STATECONTROLLER M09_M09_Weddingbellscript_EndWeddingState = { &M09_M09_Weddingbellscript_EndWeddingState_run_fc, 0, 0, 0, 0, 2, 1, &M09_M09_Weddingbellscript_root, 0 };
static const SCRIPTIMPORT M09_M09_Weddingbellscript_properties[] = { { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Weddingbellscript_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Weddingbellscript = {
    "M09_M09_Weddingbellscript",
    sizeof(M09_M09_Weddingbellscript_Variables),
    0x0,
    &M09_M09_Weddingbellscript_root,
    0,
    0,
    M09_M09_Weddingbellscript_ProcessMessage,
    M09_M09_Weddingbellscript_Initialize,
    M09_M09_Weddingbellscript_statics,
    M09_M09_Weddingbellscript_Imports,
    M09_M09_Weddingbellscript_StaticImports,
    M09_M09_Weddingbellscript_UnpackResources,
    M09_M09_Weddingbellscript_UnpackStaticResources,
    M09_M09_Weddingbellscript_properties
};

f32 M09_M09_Weddingbellscript_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Weddingbellscript_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->bellRung = 0;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Weddingbellscript_Imports(ScriptState *pSS) {
    M09_M09_Weddingbellscript_Variables *pScriptVariables = pSS->m_pScriptVariables;

    SF.Input(&pScriptVariables->listeners, sizeof(pScriptVariables->listeners));
}

f32 M09_M09_Weddingbellscript_IdleState_run(ScriptState *pSS) {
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

void M09_M09_Weddingbellscript_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    u32 self;
    M09_M09_Weddingbellscript_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->bellScriptFlags & 1)) {
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionhide, NULL, self);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddingbellscript_WeddingBellActiveState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Weddingbellscript_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddingbellscript_FireworksState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Weddingbellscript_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_activate:
        M09_M09_Weddingbellscript_on_activate(pSS, MSG_activate, pData);
        return;
    case MSG_m09_weddingover:
        M09_M09_Weddingbellscript_on_m09_weddingover(pSS, MSG_m09_weddingover, pData);
        return;
    }
    return;
}

f32 M09_M09_Weddingbellscript_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Weddingbellscript_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Weddingbellscript_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M09_M09_Weddingbellscript_StaticImports(ScriptState *pSS) {
}

void M09_M09_Weddingbellscript_Initialize(void) {
}

void M09_M09_Weddingbellscript_FireworksState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Weddingbellscript_FireworksState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingover:
        M09_M09_Weddingbellscript_FireworksState_on_m09_weddingover(pSS, msg, pData);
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

f32 M09_M09_Weddingbellscript_FireworksState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT event;
    } EventFrame;
    typedef char check_event_frame[(sizeof(void *) != 4 || sizeof(EventFrame) == 0x1C) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Weddingbellscript_Variables *variables = pSS->m_pScriptVariables;
    EventFrame *frame = (EventFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->event.pData = NULL;
        frame->event.zmsg = MSG_m09_fireworksbegin;
        {
            void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
                &ScriptImports.Zlist__Sendeventtolist_with_event;
            (*sendEventToList)(variables->listeners, frame->event);
        }
        pFrame->m_lFunctionIndex = 2;
        return 30.0f;
    case 2:
        frame->event.pData = NULL;
        frame->event.zmsg = MSG_m09_fireworksend;
        {
            void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
                &ScriptImports.Zlist__Sendeventtolist_with_event;
            (*sendEventToList)(variables->listeners, frame->event);
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Weddingbellscript_IdleState;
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

void M09_M09_Weddingbellscript_WeddingBellActiveState_on_deactivate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    u32 self;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    self = pSS->m_rThis;
    SF.SendCommand(self, MSG_actionshow, NULL, self);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddingbellscript_IdleState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Weddingbellscript_WeddingBellActiveState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_deactivate:
        M09_M09_Weddingbellscript_WeddingBellActiveState_on_deactivate(pSS, msg, pData);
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

f32 M09_M09_Weddingbellscript_WeddingBellActiveState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeWidow[SC_MEMBER_OFFSET(M09_M09_Levelcontrol_Variables, weddingTarget)];
        REF widow;
        u8 beforeGroom[SC_MEMBER_OFFSET(M09_M09_Levelcontrol_Variables, firstTarget) - SC_MEMBER_END(M09_M09_Levelcontrol_Variables, weddingTarget)];
        REF groom;
    } LevelControlVariables;
    typedef char check_level_control_variables[(sizeof(void *) != 4 || sizeof(LevelControlVariables) == 0x1C) ? 1 : -1];
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, groomFlags)];
        u8 dead : 1;
    } GroomVariables;
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags)];
        u32 : 2;
        u32 dead : 1;
    } WidowVariables;
    typedef struct {
        LocalVarEntry header;
        u8 groomDead : 1;
        u8 widowDead : 1;
        REF groom;
        REF widow;
        ZSC_EVENT bellEvent;
        REF levelControlScript;
        REF groomScript;
        REF widowScript;
    } BellFrame;
    typedef char check_bell_frame[(sizeof(void *) != 4 || sizeof(BellFrame) == 0x34) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Weddingbellscript_Variables *variables = pSS->m_pScriptVariables;
    volatile BellFrame *frame = (volatile BellFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 10.0f;
    case 2: {
        enum { FirstLookup,
            SecondLookup,
            ThirdLookup,
            LookupSlots };
        ScriptState *lookups[LookupSlots];

        frame->levelControlScript = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m09.m09_levelcontrol");
        lookups[FirstLookup] = SF.GetAlienScriptState(frame->levelControlScript);
        if (lookups[FirstLookup] == NULL) {
            return SC_TERMINATE;
        }
        frame->groom = ((LevelControlVariables *)lookups[FirstLookup]->m_pScriptVariables)->groom;
        frame->widow = ((LevelControlVariables *)lookups[FirstLookup]->m_pScriptVariables)->widow;
        frame->groomScript = SF.FindScriptStateByRef(frame->groom, "m09.m09_crapganggroom");
        frame->widowScript = SF.FindScriptStateByRef(frame->widow, "m09.m09_blackwiddow");
        lookups[SecondLookup] = SF.GetAlienScriptState(frame->groomScript);
        if (lookups[SecondLookup] == NULL) {
            return SC_TERMINATE;
        }
        frame->groomDead = ((GroomVariables *)lookups[SecondLookup]->m_pScriptVariables)->dead;
        lookups[ThirdLookup] = SF.GetAlienScriptState(frame->widowScript);
        if (lookups[ThirdLookup] == NULL) {
            return SC_TERMINATE;
        }
        frame->widowDead = ((WidowVariables *)lookups[ThirdLookup]->m_pScriptVariables)->dead;
        if (frame->groomDead || frame->widowDead) {
            lookups[FirstLookup] = SF.GetAlienScriptState(frame->groomScript);
            if (lookups[FirstLookup] == NULL) {
                return SC_TERMINATE;
            }
            lookups[SecondLookup] = SF.GetAlienScriptState(frame->widowScript);
            if (lookups[SecondLookup] == NULL) {
                return SC_TERMINATE;
            }
        } else {
            void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
                &ScriptImports.Zlist__Sendeventtolist_with_event;
            frame->bellEvent.pData = NULL;
            frame->bellEvent.zmsg = MSG_m09_weddingbell;
            (*sendEventToList)(variables->listeners, frame->bellEvent);
        }
        variables->bellRung = 1;
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Weddingbellscript_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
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

void M09_M09_Weddingbellscript_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Weddingbellscript_UnpackStaticResources(ScriptState *pSS) {
}

f32 M09_M09_Weddingbellscript_EndWeddingState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT event;
    } EventFrame;
    typedef char check_event_frame[(sizeof(void *) != 4 || sizeof(EventFrame) == 0x1C) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Weddingbellscript_Variables *variables = pSS->m_pScriptVariables;
    EventFrame *frame = (EventFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 10.0f;
    case 2:
        frame->event.pData = NULL;
        frame->event.zmsg = MSG_m09_fireworksend;
        {
            void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
                &ScriptImports.Zlist__Sendeventtolist_with_event;
            (*sendEventToList)(variables->listeners, frame->event);
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Weddingbellscript_IdleState;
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
