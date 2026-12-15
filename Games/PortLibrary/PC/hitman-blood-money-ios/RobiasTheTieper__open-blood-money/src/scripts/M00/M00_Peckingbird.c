#include "openblood/decompiled.h"
#include "M00_M00_Basebird.h"

#define M00_PECKINGBIRD_VARIABLES \
    M00_M00_BASEBIRD_VARIABLES \
    REF importedRef80; \
    anim flyTakeOffAnim2; \
    u8 unknown86[2];

typedef struct {
    M00_PECKINGBIRD_VARIABLES
} M00_Peckingbird_Variables;
typedef char check_m00_peckingbird_variables[(sizeof(void *) != 4 || sizeof(M00_Peckingbird_Variables) == 0x88) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_WaitThenChooseNextBehavior_fc;
extern const STATECONTROLLER Alllevels_Bird_LandedState;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PlayProximitySound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PlayRandomStandingAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PeckAtGroundRandomly_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_FallWhenShotDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_Land_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_ConfigureBoidFlocking_fc;
extern const FUNCTIONCONTROLLER M00_M00_Basebird_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M00_M00_Basebird;
extern const STATECONTROLLER M00_M00_Basebird_root;
extern const FUNCTIONCONTROLLER M00_M00_Basebird_DieAndLand_fc;
extern const FUNCTIONCONTROLLER M00_M00_Basebird_FlyToNewPosition_fc;
extern const STATECONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState;
void M00_M00_Basebird_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M00_Peckingbird_root_enter_fc;
const FUNCTIONCONTROLLER M00_Peckingbird_PeckAtGroundState_run_fc;
const STATECONTROLLER M00_Peckingbird_PeckAtGroundState;
const FUNCTIONCONTROLLER M00_Peckingbird_state2_run_fc;
const STATECONTROLLER M00_Peckingbird_state2;
const FUNCTIONCONTROLLER M00_Peckingbird_root_run_fc;
const STATECONTROLLER M00_Peckingbird_root;
f32 M00_Peckingbird_root_enter(ScriptState *pSS);
void M00_Peckingbird_Imports(ScriptState *pSS);
void M00_Peckingbird_PeckAtGroundState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Peckingbird_PeckAtGroundState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Peckingbird_PeckAtGroundState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Peckingbird_PeckAtGroundState_run(ScriptState *pSS);
f32 M00_Peckingbird_state2_run(ScriptState *pSS);
f32 M00_Peckingbird_root_run(ScriptState *pSS);
void M00_Peckingbird_StaticImports(ScriptState *pSS);
void M00_Peckingbird_Initialize(void);
void M00_Peckingbird_UnpackResources(ScriptState *pSS);
void M00_Peckingbird_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_Peckingbird_functions[] = {
    &Alllevels_Bird_PlayProximitySound_fc,
    &Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc,
    &Alllevels_Bird_WaitThenChooseNextBehavior_fc,
    &M00_M00_Basebird_DieAndLand_fc,
    &Alllevels_Bird_FallWhenShotDown_fc,
    &M00_M00_Basebird_FlyToNewPosition_fc,
    &Alllevels_Bird_PlayRandomStandingAnimation_fc,
    &Alllevels_Bird_ConfigureBoidFlocking_fc,
    &Alllevels_Bird_Land_fc,
};
enum {
    VSlot_DieAndLand = 3,
    VSlot_FlyToNewPosition = 5
};
static const STATECONTROLLER *const M00_Peckingbird_virtual_states[] = { &Alllevels_Bird_LandedState, &M00_M00_Basebird_FlyAwayFromHitmanState };
const FUNCTIONCONTROLLER M00_Peckingbird_root_enter_fc = { M00_Peckingbird_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Peckingbird_PeckAtGroundState_run_fc = { M00_Peckingbird_PeckAtGroundState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Peckingbird_state2_run_fc = { M00_Peckingbird_state2_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Peckingbird_root_run_fc = { M00_Peckingbird_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M00_Peckingbird_root = { &M00_Peckingbird_root_run_fc, &M00_Peckingbird_root_enter_fc, 0, 0, M00_Peckingbird_functions, 1, 4, &M00_M00_Basebird_root, 0 };
const STATECONTROLLER M00_Peckingbird_PeckAtGroundState = { &M00_Peckingbird_PeckAtGroundState_run_fc, 0, 0, M00_Peckingbird_PeckAtGroundState_messages, M00_Peckingbird_functions, 2, 4, &M00_Peckingbird_root, 0 };
const STATECONTROLLER M00_Peckingbird_state2 = { &M00_Peckingbird_state2_run_fc, 0, 0, M00_Peckingbird_PeckAtGroundState_messages, M00_Peckingbird_functions, 3, 4, &M00_Peckingbird_PeckAtGroundState, 0 };
static const SCRIPTIMPORT M00_Peckingbird_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_Peckingbird_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_Peckingbird = {
    "M00_Peckingbird",
    sizeof(M00_Peckingbird_Variables),
    sizeof(M00_M00_Basebird_StateVariables),
    &M00_Peckingbird_root,
    &__ob_script_M00_M00_Basebird,
    M00_Peckingbird_virtual_states,
    0,
    M00_Peckingbird_Initialize,
    M00_Peckingbird_statics,
    M00_Peckingbird_Imports,
    M00_Peckingbird_StaticImports,
    M00_Peckingbird_UnpackResources,
    M00_Peckingbird_UnpackStaticResources,
    M00_Peckingbird_properties
};

f32 M00_Peckingbird_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Peckingbird_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M00_M00_Basebird_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flyTakeOffAnim2 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Fly_TakeOff");
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_Peckingbird_Imports(ScriptState *pSS) {
    M00_Peckingbird_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M00_M00_Basebird_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef80, sizeof(pScriptVariables->importedRef80));
}

void M00_Peckingbird_PeckAtGroundState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_DieAndLand)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_DieAndLand));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M00_Peckingbird_PeckAtGroundState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Peckingbird_state2;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M00_Peckingbird_PeckAtGroundState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M00_Peckingbird_PeckAtGroundState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_actordamage:
        M00_Peckingbird_PeckAtGroundState_on_actordamage(pSS, MSG_actordamage, pData);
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

f32 M00_Peckingbird_PeckAtGroundState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_PeckAtGroundRandomly_fc);
        return SC_CONTINUE;
    case 2:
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

f32 M00_Peckingbird_state2_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 roll;
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        roll = ScriptImports.Engine__Random();
        return roll;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition));
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        roll = 0.0f;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M00_Peckingbird_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_Peckingbird_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Peckingbird_PeckAtGroundState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M00_Peckingbird_StaticImports(ScriptState *pSS) {
}

void M00_Peckingbird_Initialize(void) {
}

void M00_Peckingbird_UnpackResources(ScriptState *pSS) {
}

void M00_Peckingbird_UnpackStaticResources(ScriptState *pSS) {
}
