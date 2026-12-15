#include "openblood/decompiled.h"

#define M12_M12_SWEEPCONTROLLER_VARIABLES \
    REF guardsList; \
    REF waypointsList;

typedef struct {
    M12_M12_SWEEPCONTROLLER_VARIABLES
} M12_M12_Sweepcontroller_Variables;
typedef char check_m12_m12_sweepcontroller_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Sweepcontroller_Variables) == 0x8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 guardIdx;
    u8 unknown15[3];
    f32 pointsPerGuard;
    f32 guardCount;
    f32 waypointCount;
    u16 msgId;
    u8 unknown26[2];
    void *msgPayload;
    REF guardSS;
    REF waypointsList;
    s8 count;
    s8 startIndex;
    u8 unknown36[2];
} M12_M12_Sweepcontroller_AssignSweepState_run_Frame;
typedef char check_m12_m12_sweepcontroller_assignsweepstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Sweepcontroller_AssignSweepState_run_Frame) == 0x38) ? 1 : -1];

extern s8 M12_M12_Sweepcontroller_savedStatic0;

const FUNCTIONCONTROLLER M12_M12_Sweepcontroller_IdleState_run_fc;
const STATECONTROLLER M12_M12_Sweepcontroller_IdleState;
const FUNCTIONCONTROLLER M12_M12_Sweepcontroller_root_run_fc;
const STATECONTROLLER M12_M12_Sweepcontroller_root;
const FUNCTIONCONTROLLER M12_M12_Sweepcontroller_AssignSweepState_run_fc;
const STATECONTROLLER M12_M12_Sweepcontroller_AssignSweepState;
const FUNCTIONCONTROLLER M12_M12_Sweepcontroller_ClaimSweeperState_run_fc;
const STATECONTROLLER M12_M12_Sweepcontroller_ClaimSweeperState;
void M12_M12_Sweepcontroller_Imports(ScriptState *pSS);
f32 M12_M12_Sweepcontroller_IdleState_run(ScriptState *pSS);
void M12_M12_Sweepcontroller_on_message_868(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Sweepcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Sweepcontroller_root_run(ScriptState *pSS);
void M12_M12_Sweepcontroller_StaticImports(ScriptState *pSS);
void M12_M12_Sweepcontroller_Initialize(void);
f32 M12_M12_Sweepcontroller_AssignSweepState_run(ScriptState *pSS);
void M12_M12_Sweepcontroller_UnpackResources(ScriptState *pSS);
void M12_M12_Sweepcontroller_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Sweepcontroller_ClaimSweeperState_run(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Sweepcontroller_IdleState_run_fc = { M12_M12_Sweepcontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Sweepcontroller_root_run_fc = { M12_M12_Sweepcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M12_M12_Sweepcontroller_AssignSweepState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M12_M12_Sweepcontroller_AssignSweepState_run_Frame, msgId), SC_MEMBER_END(M12_M12_Sweepcontroller_AssignSweepState_run_Frame, msgPayload), FIXUP_END };
const FUNCTIONCONTROLLER M12_M12_Sweepcontroller_AssignSweepState_run_fc = { M12_M12_Sweepcontroller_AssignSweepState_run, sizeof(M12_M12_Sweepcontroller_AssignSweepState_run_Frame), SC_LOCALS_SIZE(M12_M12_Sweepcontroller_AssignSweepState_run_Frame, guardIdx), M12_M12_Sweepcontroller_AssignSweepState_run_fc_strings };
const FUNCTIONCONTROLLER M12_M12_Sweepcontroller_ClaimSweeperState_run_fc = { M12_M12_Sweepcontroller_ClaimSweeperState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Sweepcontroller_root = { &M12_M12_Sweepcontroller_root_run_fc, 0, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Sweepcontroller_IdleState = { &M12_M12_Sweepcontroller_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Sweepcontroller_root, 0 };
const STATECONTROLLER M12_M12_Sweepcontroller_AssignSweepState = { &M12_M12_Sweepcontroller_AssignSweepState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Sweepcontroller_root, 0 };
const STATECONTROLLER M12_M12_Sweepcontroller_ClaimSweeperState = { &M12_M12_Sweepcontroller_ClaimSweeperState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Sweepcontroller_root, 0 };
static const SCRIPTIMPORT M12_M12_Sweepcontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Sweepcontroller_statics[] = { { SGST_RAW, sizeof(M12_M12_Sweepcontroller_savedStatic0), &M12_M12_Sweepcontroller_savedStatic0 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Sweepcontroller = {
    "M12_M12_Sweepcontroller",
    sizeof(M12_M12_Sweepcontroller_Variables),
    0x0,
    &M12_M12_Sweepcontroller_root,
    0,
    0,
    M12_M12_Sweepcontroller_ProcessMessage,
    M12_M12_Sweepcontroller_Initialize,
    M12_M12_Sweepcontroller_statics,
    M12_M12_Sweepcontroller_Imports,
    M12_M12_Sweepcontroller_StaticImports,
    M12_M12_Sweepcontroller_UnpackResources,
    M12_M12_Sweepcontroller_UnpackStaticResources,
    M12_M12_Sweepcontroller_properties
};

void M12_M12_Sweepcontroller_Imports(ScriptState *pSS) {
    M12_M12_Sweepcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->guardsList, sizeof(pScriptVariables->guardsList));
    SF.Input(&pScriptVariables->waypointsList, sizeof(pScriptVariables->waypointsList));
}

f32 M12_M12_Sweepcontroller_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 100.0f;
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

void M12_M12_Sweepcontroller_on_message_868(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Sweepcontroller_AssignSweepState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Sweepcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_activate:
        M12_M12_Sweepcontroller_on_message_868(pSS, msg, pData);
        return;
    }
}

f32 M12_M12_Sweepcontroller_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Sweepcontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Sweepcontroller_StaticImports(ScriptState *pSS) {
}

void M12_M12_Sweepcontroller_Initialize(void) {
    M12_M12_Sweepcontroller_savedStatic0 = 0;
}

f32 M12_M12_Sweepcontroller_AssignSweepState_run(ScriptState *pSS) {
    struct SweepVars {
        REF guardsList;
        REF waypointsList;
    };
    struct SweepAssignPayload {
        REF waypointsList;
        s8 count;
        s8 startIndex;
    };
    struct SweepFrame {
        LocalVarEntry header;
        s8 guardIdx;
        u8 pad_15[3];
        f32 pointsPerGuard;
        f32 guardCount;
        f32 waypointCount;
        u16 msgId;
        u8 pad_26[2];
        void *msgPayload;
        REF guardSS;
        struct SweepAssignPayload payload;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct SweepFrame) == 0x38 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Sweepcontroller_Variables *vars = pSS->m_pScriptVariables;
    volatile struct SweepFrame *vframe = (volatile struct SweepFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vframe->guardCount = (f32)ScriptImports.Zlist__Getcount(vars->guardsList);
        vframe->waypointCount = (f32)ScriptImports.Zlist__Getcount(vars->waypointsList);
        if (vframe->guardCount == 0.0f || vframe->waypointCount == 0.0f) {
            ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Sweepcontroller_IdleState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        vframe->pointsPerGuard = vframe->waypointCount / vframe->guardCount;
        vframe->guardIdx = 0;
    case 3:
    case 6:
sweep_loop:
        if (!((f32)vframe->guardIdx >= vframe->guardCount)) {
            ScriptState *guardAlien;
            vframe->payload.waypointsList = vars->waypointsList;
            vframe->payload.count = (s8)(s32)(vframe->pointsPerGuard + 1.0f);
            vframe->payload.startIndex = (s8)(s32)((f32)vframe->guardIdx * vframe->pointsPerGuard);
            vframe->msgPayload = (void *)&vframe->payload;
            vframe->msgId = 0xB2F;
            vframe->guardSS = SF.FindScriptStateByRef(
                ScriptImports.Zlist__Getref(vars->guardsList, vframe->guardIdx),
                "m12.m12_guardbase");
            guardAlien = SF.GetAlienScriptState(vframe->guardSS);
            if (guardAlien == NULL) {
                return SC_TERMINATE;
            }
            SF.SendCommand(guardAlien->m_rThis, vframe->msgId, vframe->msgPayload, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
        case 5:
            vframe->guardIdx++;
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
            goto sweep_loop;
        }
    case 7: {
        struct ChangeStateArgs *cs = (struct ChangeStateArgs *)pFrame->m_pNextVariables;
        *(_Bool *)&M12_M12_Sweepcontroller_savedStatic0 = 0;
        cs->state = &M12_M12_Sweepcontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 8:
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

void M12_M12_Sweepcontroller_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Sweepcontroller_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Sweepcontroller_ClaimSweeperState_run(ScriptState *pSS) {
    typedef enum __attribute__((packed)) { NoSweeper = 0,
        InvalidSweeper = -1 } SweeperId;
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame;
    SweeperId *const sweeper = (SweeperId *)&M12_M12_Sweepcontroller_savedStatic0;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (*sweeper == NoSweeper) {
            *sweeper = (SweeperId)pSS->m_rThis;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Sweepcontroller_AssignSweepState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        pFrame->m_lFunctionIndex = 3;
        return 1.0f;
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
