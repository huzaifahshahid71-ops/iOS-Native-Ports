#include "openblood/decompiled.h"
#include "Alllevels/Levelcontrol.h"

#define M13_M13_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES

typedef struct {
    M13_M13_LEVELCONTROL_VARIABLES
} M13_M13_Levelcontrol_Variables;
typedef char check_m13_m13_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M13_M13_Levelcontrol_Variables) == 0x4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT announcement;
    REF target;
    REF dress;
    u8 unknown24[12];
} M13_M13_Levelcontrol_AnnounceTargetState_run_Frame;
typedef char check_m13_m13_levelcontrol_announcetargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Levelcontrol_AnnounceTargetState_run_Frame) == 0x30) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M13_M13_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M13_M13_Levelcontrol_AnnounceTargetState_run_fc;
const STATECONTROLLER M13_M13_Levelcontrol_AnnounceTargetState;
const FUNCTIONCONTROLLER M13_M13_Levelcontrol_root_run_fc;
const STATECONTROLLER M13_M13_Levelcontrol_root;
f32 M13_M13_Levelcontrol_root_enter(ScriptState *pSS);
void M13_M13_Levelcontrol_Imports(ScriptState *pSS);
f32 M13_M13_Levelcontrol_AnnounceTargetState_run(ScriptState *pSS);
f32 M13_M13_Levelcontrol_root_run(ScriptState *pSS);
void M13_M13_Levelcontrol_StaticImports(ScriptState *pSS);
void M13_M13_Levelcontrol_Initialize(void);
void M13_M13_Levelcontrol_UnpackResources(ScriptState *pSS);
void M13_M13_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M13_M13_Levelcontrol_root_enter_fc = { M13_M13_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M13_M13_Levelcontrol_AnnounceTargetState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M13_M13_Levelcontrol_AnnounceTargetState_run_Frame, announcement), SC_MEMBER_END(M13_M13_Levelcontrol_AnnounceTargetState_run_Frame, announcement.pData), FIXUP_END };
const FUNCTIONCONTROLLER M13_M13_Levelcontrol_AnnounceTargetState_run_fc = { M13_M13_Levelcontrol_AnnounceTargetState_run, sizeof(M13_M13_Levelcontrol_AnnounceTargetState_run_Frame), SC_LOCALS_SIZE(M13_M13_Levelcontrol_AnnounceTargetState_run_Frame, announcement), M13_M13_Levelcontrol_AnnounceTargetState_run_fc_strings };
const FUNCTIONCONTROLLER M13_M13_Levelcontrol_root_run_fc = { M13_M13_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M13_M13_Levelcontrol_root = { &M13_M13_Levelcontrol_root_run_fc, &M13_M13_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M13_M13_Levelcontrol_AnnounceTargetState = { &M13_M13_Levelcontrol_AnnounceTargetState_run_fc, 0, 0, 0, 0, 2, 2, &M13_M13_Levelcontrol_root, 0 };
static const SAVEGAMESTATICS M13_M13_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M13_M13_Levelcontrol = {
    "M13_M13_Levelcontrol",
    sizeof(M13_M13_Levelcontrol_Variables),
    0x0,
    &M13_M13_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    0,
    0,
    M13_M13_Levelcontrol_Initialize,
    M13_M13_Levelcontrol_statics,
    M13_M13_Levelcontrol_Imports,
    M13_M13_Levelcontrol_StaticImports,
    M13_M13_Levelcontrol_UnpackResources,
    M13_M13_Levelcontrol_UnpackStaticResources,
    0
};

f32 M13_M13_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_M13_Levelcontrol_Imports(ScriptState *pSS) {
    Alllevels_Levelcontrol_Imports(pSS);
}

f32 M13_M13_Levelcontrol_AnnounceTargetState_run(ScriptState *pSS) {
    typedef struct {
        REF target;
        REF dress;
    } SetTargetMessage;
    typedef struct {
        LocalVarEntry header;
        ZSC_EVENT announcement;
        SetTargetMessage target;
    } AnnounceTargetFrame;
    typedef char check_announce_target_layout[(sizeof(void *) != 4 ||
                                                  sizeof(AnnounceTargetFrame) == 0x24)
            ? 1
            : -1];
    const f32 announceInterval = 3.0f;
    const f32 announceRange = 100000.0f;
    LocalVarEntry *pFrame;
    volatile AnnounceTargetFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile AnnounceTargetFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return announceInterval;
    case 2:
        frame->target.target = ScriptImports.Silevelcontrol__Gethitman();
        frame->target.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        frame->announcement.pData = (void *)&frame->target;
        frame->announcement.zmsg = MSG_settarget;
        {
            void (*const *sendRangedMessage)(REF rSender, float range, ScriptEventArgument event) =
                &ScriptImports.Actorcommunication__Sendrangedmessage_with_event;

            (*sendRangedMessage)(pSS->m_rThis, announceRange, frame->announcement);
        }
        pFrame->m_lFunctionIndex = 3;
        return SC_SUSPEND;
    case 3:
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

f32 M13_M13_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M13_M13_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_M13_Levelcontrol_AnnounceTargetState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M13_M13_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M13_M13_Levelcontrol_Initialize(void) {
}

void M13_M13_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M13_M13_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
