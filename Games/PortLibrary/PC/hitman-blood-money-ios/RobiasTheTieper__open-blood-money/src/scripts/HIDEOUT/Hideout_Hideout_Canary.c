#include "openblood/decompiled.h"
#include "Alllevels/Bird.h"
#include "module-support.h"

#define HIDEOUT_HIDEOUT_CANARY_VARIABLES \
    ALLLEVELS_BIRD_VARIABLES \
    REF perch; \
    anim eatingClip; \
    anim standRelaxClip; \
    anim whistleLongClip; \
    anim whistleShortClip;

typedef struct {
    HIDEOUT_HIDEOUT_CANARY_VARIABLES
} Hideout_Hideout_Canary_Variables;
typedef char check_hideout_hideout_canary_variables[(sizeof(void *) != 4 || sizeof(Hideout_Hideout_Canary_Variables) == 0x84) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 idleChoice;
    REF perch;
    f32 x;
    f32 y;
    f32 z;
} Hideout_Hideout_Canary_IdleOnPerchState_run_Frame;
typedef char check_hideout_hideout_canary_idleonperchstate_run_frame[(sizeof(void *) != 4 || sizeof(Hideout_Hideout_Canary_IdleOnPerchState_run_Frame) == 0x28) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_WaitThenChooseNextBehavior_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_root_enter_fc;
extern const STATECONTROLLER Alllevels_Bird_LandedState;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PlayProximitySound_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Bird;
extern const STATECONTROLLER Alllevels_Bird_root;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PlayRandomStandingAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_FallWhenShotDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_Land_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_DieAndLand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_FlyToNewPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_ConfigureBoidFlocking_fc;
void Alllevels_Bird_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Hideout_Hideout_Canary_IdleOnPerchState_enter_fc;
const FUNCTIONCONTROLLER Hideout_Hideout_Canary_IdleOnPerchState_run_fc;
const STATECONTROLLER Hideout_Hideout_Canary_IdleOnPerchState;
const FUNCTIONCONTROLLER Hideout_Hideout_Canary_root_enter_fc;
const FUNCTIONCONTROLLER Hideout_Hideout_Canary_root_run_fc;
const STATECONTROLLER Hideout_Hideout_Canary_root;
f32 Hideout_Hideout_Canary_IdleOnPerchState_enter(ScriptState *pSS);
f32 Hideout_Hideout_Canary_IdleOnPerchState_run(ScriptState *pSS);
f32 Hideout_Hideout_Canary_root_enter(ScriptState *pSS);
void Hideout_Hideout_Canary_Imports(ScriptState *pSS);
void Hideout_Hideout_Canary_on_hm3explodebomb(ScriptState *pSS, ZMSG msg, void *pData);
void Hideout_Hideout_Canary_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Hideout_Hideout_Canary_root_run(ScriptState *pSS);
void Hideout_Hideout_Canary_StaticImports(ScriptState *pSS);
void Hideout_Hideout_Canary_Initialize(void);
void Hideout_Hideout_Canary_UnpackResources(ScriptState *pSS);
void Hideout_Hideout_Canary_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Hideout_Hideout_Canary_functions[] = {
    &Alllevels_Bird_PlayProximitySound_fc,
    &Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc,
    &Alllevels_Bird_WaitThenChooseNextBehavior_fc,
    &Alllevels_Bird_DieAndLand_fc,
    &Alllevels_Bird_FallWhenShotDown_fc,
    &Alllevels_Bird_FlyToNewPosition_fc,
    &Alllevels_Bird_PlayRandomStandingAnimation_fc,
    &Alllevels_Bird_ConfigureBoidFlocking_fc,
    &Alllevels_Bird_Land_fc,
};
static const STATECONTROLLER *const Hideout_Hideout_Canary_virtual_states[] = { &Alllevels_Bird_LandedState };
const FUNCTIONCONTROLLER Hideout_Hideout_Canary_IdleOnPerchState_enter_fc = { Hideout_Hideout_Canary_IdleOnPerchState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Hideout_Hideout_Canary_IdleOnPerchState_run_fc = { Hideout_Hideout_Canary_IdleOnPerchState_run, sizeof(Hideout_Hideout_Canary_IdleOnPerchState_run_Frame), SC_LOCALS_SIZE(Hideout_Hideout_Canary_IdleOnPerchState_run_Frame, idleChoice), 0 };
const FUNCTIONCONTROLLER Hideout_Hideout_Canary_root_enter_fc = { Hideout_Hideout_Canary_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Hideout_Hideout_Canary_root_run_fc = { Hideout_Hideout_Canary_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER Hideout_Hideout_Canary_root = { &Hideout_Hideout_Canary_root_run_fc, &Hideout_Hideout_Canary_root_enter_fc, 0, 0, Hideout_Hideout_Canary_functions, 1, 3, &Alllevels_Bird_root, 0 };
const STATECONTROLLER Hideout_Hideout_Canary_IdleOnPerchState = { &Hideout_Hideout_Canary_IdleOnPerchState_run_fc, &Hideout_Hideout_Canary_IdleOnPerchState_enter_fc, 0, 0, Hideout_Hideout_Canary_functions, 2, 3, &Hideout_Hideout_Canary_root, 0 };
static const SCRIPTIMPORT Hideout_Hideout_Canary_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Hideout_Hideout_Canary_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Hideout_Hideout_Canary = {
    "Hideout_Hideout_Canary",
    sizeof(Hideout_Hideout_Canary_Variables),
    sizeof(Alllevels_Bird_StateVariables),
    &Hideout_Hideout_Canary_root,
    &__ob_script_Alllevels_Bird,
    Hideout_Hideout_Canary_virtual_states,
    Hideout_Hideout_Canary_ProcessMessage,
    Hideout_Hideout_Canary_Initialize,
    Hideout_Hideout_Canary_statics,
    Hideout_Hideout_Canary_Imports,
    Hideout_Hideout_Canary_StaticImports,
    Hideout_Hideout_Canary_UnpackResources,
    Hideout_Hideout_Canary_UnpackStaticResources,
    Hideout_Hideout_Canary_properties
};

f32 Hideout_Hideout_Canary_IdleOnPerchState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Hideout_Hideout_Canary_IdleOnPerchState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        anim clip;
    } AnimationArguments;
    typedef char check_animation_arguments[(sizeof(void *) != 4 || sizeof(AnimationArguments) == 0x18) ? 1 : -1];
    enum { ChildFrameSize = sizeof(HIDEOUT_PlayAnimationSegmentAndWait_Frame) };
    LocalVarEntry *pFrame;
    volatile Hideout_Hideout_Canary_IdleOnPerchState_run_Frame *idle;
    const Hideout_Hideout_Canary_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    idle = (volatile Hideout_Hideout_Canary_IdleOnPerchState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        idle->perch = variables->perch;
        ScriptImports.Zgeom__Getposition((v3 *)&idle->x, idle->perch);
        ScriptImports.Zgeom__Setposition(pSS->m_rThis, idle->x, idle->y, idle->z);
        idle->idleChoice = ScriptImports.Engine__Random() * 4.0f;
        if (idle->idleChoice < 2.0f) {
            if (idle->idleChoice < 1.0f) {
                ((AnimationArguments *)pFrame->m_pNextVariables)->clip = variables->eatingClip;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
                return SC_CONTINUE;
            case 2:;
            } else {
                ((AnimationArguments *)pFrame->m_pNextVariables)->clip = variables->standRelaxClip;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
                return SC_CONTINUE;
            case 3:;
            }
        } else {
            if (idle->idleChoice < 3.0f) {
                ((AnimationArguments *)pFrame->m_pNextVariables)->clip = variables->whistleLongClip;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
                return SC_CONTINUE;
            case 4:;
            } else {
                ((AnimationArguments *)pFrame->m_pNextVariables)->clip = variables->whistleShortClip;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
                return SC_CONTINUE;
            case 5:;
            }
        }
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

f32 Hideout_Hideout_Canary_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    Hideout_Hideout_Canary_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        vars->eatingClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Eating");
        vars->standRelaxClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Stand_Relax");
        vars->whistleLongClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Whistle_Long");
        vars->whistleShortClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Whistle_Short");
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Hideout_Hideout_Canary_Imports(ScriptState *pSS) {
    Hideout_Hideout_Canary_Variables *vars = pSS->m_pScriptVariables;

    Alllevels_Bird_Imports(pSS);
    SF.Input(&vars->perch, sizeof(vars->perch));
}

void Hideout_Hideout_Canary_on_hm3explodebomb(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Hideout_Hideout_Canary_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hm3explodebomb:
        Hideout_Hideout_Canary_on_hm3explodebomb(pSS, msg, pData);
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

f32 Hideout_Hideout_Canary_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Hideout_Hideout_Canary_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Hideout_Hideout_Canary_IdleOnPerchState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Hideout_Hideout_Canary_StaticImports(ScriptState *pSS) {
}

void Hideout_Hideout_Canary_Initialize(void) {
}

void Hideout_Hideout_Canary_UnpackResources(ScriptState *pSS) {
}

void Hideout_Hideout_Canary_UnpackStaticResources(ScriptState *pSS) {
}
