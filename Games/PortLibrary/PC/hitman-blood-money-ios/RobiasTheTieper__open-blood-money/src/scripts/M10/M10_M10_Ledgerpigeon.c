#include "openblood/decompiled.h"
#include "Alllevels/Bird.h"

#define M10_M10_LEDGERPIGEON_VARIABLES \
    ALLLEVELS_BIRD_VARIABLES

typedef struct {
    M10_M10_LEDGERPIGEON_VARIABLES
} M10_M10_Ledgerpigeon_Variables;
typedef char check_m10_m10_ledgerpigeon_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Ledgerpigeon_Variables) == 0x78) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BIRD_WAITTHENCHOOSENEXTBEHAVIOR_ARGUMENTS
    f32 distancetopos;
    f32 randomValue;
    u32 targetRef;
    u32 rndref;
} M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_Frame;
typedef char check_m10_m10_ledgerpigeon_waitthenchoosenextbehavior_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_Frame) == 0x2c) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc;
extern const STATECONTROLLER Alllevels_Bird_DescendingApproachState;
extern const STATECONTROLLER Alllevels_Bird_FlyToLandingSpotState;
extern const STATECONTROLLER Alllevels_Bird_StartFlyingState;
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
extern REF Alllevels_Baseboid_savedHitman;

const FUNCTIONCONTROLLER M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_fc;
const FUNCTIONCONTROLLER M10_M10_Ledgerpigeon_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Ledgerpigeon_root_run_fc;
const STATECONTROLLER M10_M10_Ledgerpigeon_root;
f32 M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior(ScriptState *pSS);
f32 M10_M10_Ledgerpigeon_root_enter(ScriptState *pSS);
void M10_M10_Ledgerpigeon_Imports(ScriptState *pSS);
f32 M10_M10_Ledgerpigeon_root_run(ScriptState *pSS);
void M10_M10_Ledgerpigeon_StaticImports(ScriptState *pSS);
void M10_M10_Ledgerpigeon_Initialize(void);
void M10_M10_Ledgerpigeon_UnpackResources(ScriptState *pSS);
void M10_M10_Ledgerpigeon_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Ledgerpigeon_functions[] = {
    &Alllevels_Bird_PlayProximitySound_fc,
    &Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc,
    &M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_fc,
    &Alllevels_Bird_DieAndLand_fc,
    &Alllevels_Bird_FallWhenShotDown_fc,
    &Alllevels_Bird_FlyToNewPosition_fc,
    &Alllevels_Bird_PlayRandomStandingAnimation_fc,
    &Alllevels_Bird_ConfigureBoidFlocking_fc,
    &Alllevels_Bird_Land_fc,
};
static const STATECONTROLLER *const M10_M10_Ledgerpigeon_virtual_states[] = { &Alllevels_Bird_LandedState };
const FUNCTIONCONTROLLER M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_fc = { M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior, sizeof(M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_Frame), SC_LOCALS_SIZE(M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_Frame, distancetopos), 0 };
const FUNCTIONCONTROLLER M10_M10_Ledgerpigeon_root_enter_fc = { M10_M10_Ledgerpigeon_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Ledgerpigeon_root_run_fc = { M10_M10_Ledgerpigeon_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M10_M10_Ledgerpigeon_root = { &M10_M10_Ledgerpigeon_root_run_fc, &M10_M10_Ledgerpigeon_root_enter_fc, 0, 0, M10_M10_Ledgerpigeon_functions, 1, 3, &Alllevels_Bird_root, 0 };
static const SCRIPTIMPORT M10_M10_Ledgerpigeon_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Ledgerpigeon_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Ledgerpigeon = {
    "M10_M10_Ledgerpigeon",
    sizeof(M10_M10_Ledgerpigeon_Variables),
    sizeof(Alllevels_Bird_StateVariables),
    &M10_M10_Ledgerpigeon_root,
    &__ob_script_Alllevels_Bird,
    M10_M10_Ledgerpigeon_virtual_states,
    0,
    M10_M10_Ledgerpigeon_Initialize,
    M10_M10_Ledgerpigeon_statics,
    M10_M10_Ledgerpigeon_Imports,
    M10_M10_Ledgerpigeon_StaticImports,
    M10_M10_Ledgerpigeon_UnpackResources,
    M10_M10_Ledgerpigeon_UnpackStaticResources,
    M10_M10_Ledgerpigeon_properties
};

f32 M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior(ScriptState *pSS) {
    v3 position;
    LocalVarEntry *pFrame;
    M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_Frame *frame;
    volatile M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_Frame *vframe;
    LocalVarEntry *child;
    f32 timeoutSeconds;
    M10_M10_Ledgerpigeon_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_Frame *)pFrame;
    vframe = (volatile M10_M10_Ledgerpigeon_WaitThenChooseNextBehavior_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        vframe->rndref = ScriptImports.Zlist__Getrndref(pScriptVariables->destinations);
        {
            typedef void (*VectorMethod)(v3 *, REF);
            REF savedRef = *(const volatile REF *)&Alllevels_Baseboid_savedHitman;
            VectorMethod readVector = *(const volatile VectorMethod *)&ScriptImports.Zgeom__Getposition;
            vframe->targetRef = savedRef;
            readVector(&position, vframe->rndref);
        }
        vframe->distancetopos = ScriptImports.Zgeom__Getdistancetopos(vframe->targetRef, &position);
        if (200.0f < vframe->distancetopos) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_FlyToLandingSpotState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        vframe->randomValue = ScriptImports.Engine__Random();
        if (vframe->randomValue < 0.5f) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_DescendingApproachState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
    case 3:
        pFrame->m_lFunctionIndex = 4;
        timeoutSeconds = (2.0f * ScriptImports.Engine__Random()) + 3.0f;
        return timeoutSeconds;
    case 4:
        *(volatile s32 *)&frame->nextChance = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    timeoutSeconds = __ob_rt_return(pSS);
    return timeoutSeconds;
}

f32 M10_M10_Ledgerpigeon_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Ledgerpigeon_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->playerAlarmDistance = 150.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Ledgerpigeon_Imports(ScriptState *pSS) {
    Alllevels_Bird_Imports(pSS);
}

f32 M10_M10_Ledgerpigeon_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Ledgerpigeon_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_StartFlyingState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M10_M10_Ledgerpigeon_StaticImports(ScriptState *pSS) {
}

void M10_M10_Ledgerpigeon_Initialize(void) {
}

void M10_M10_Ledgerpigeon_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Ledgerpigeon_UnpackStaticResources(ScriptState *pSS) {
}
