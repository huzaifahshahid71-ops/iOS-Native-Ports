#include "openblood/decompiled.h"
#include "Alllevels/Vehicles_Car.h"
#include "module-support.h"

#define M11_M11_LIMO_VARIABLES \
    ALLLEVELS_VEHICLES_CAR_VARIABLES \
    s32 arrivalCarPath; \
    s32 departureCarPath; \
    REF listedObjects; \
    REF importedRef60;

typedef struct {
    M11_M11_LIMO_VARIABLES
} M11_M11_Limo_Variables;
typedef char check_m11_m11_limo_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Limo_Variables) == 0x64) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 count;
    u8 unknown16[2];
    u32 ref;
} M11_M11_Limo_HideSelfAndListedObjects_Frame;
typedef char check_m11_m11_limo_hideselfandlistedobjects_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Limo_HideSelfAndListedObjects_Frame) == 0x1c) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_FollowPath_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Vehicles_Car;
extern const STATECONTROLLER Alllevels_Vehicles_Car_root;
extern const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_SetCarSpeedMultiplier_fc;
extern const STATECONTROLLER TerminateState;
void Alllevels_Vehicles_Car_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M11_M11_Limo_HideAndSetupLimoState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Limo_HideSelfAndListedObjects_fc;
const FUNCTIONCONTROLLER M11_M11_Limo_HideAndSetupLimoState_run_fc;
const STATECONTROLLER M11_M11_Limo_HideAndSetupLimoState;
const FUNCTIONCONTROLLER M11_M11_Limo_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Limo_root_run_fc;
const STATECONTROLLER M11_M11_Limo_root;
f32 M11_M11_Limo_HideAndSetupLimoState_destroy(ScriptState *pSS);
f32 M11_M11_Limo_HideSelfAndListedObjects(ScriptState *pSS);
f32 M11_M11_Limo_HideAndSetupLimoState_run(ScriptState *pSS);
f32 M11_M11_Limo_root_enter(ScriptState *pSS);
void M11_M11_Limo_Imports(ScriptState *pSS);
f32 M11_M11_Limo_root_run(ScriptState *pSS);
void M11_M11_Limo_StaticImports(ScriptState *pSS);
void M11_M11_Limo_Initialize(void);
void M11_M11_Limo_UnpackResources(ScriptState *pSS);
void M11_M11_Limo_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M11_M11_Limo_HideAndSetupLimoState_destroy_fc = { M11_M11_Limo_HideAndSetupLimoState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Limo_HideSelfAndListedObjects_fc = { M11_M11_Limo_HideSelfAndListedObjects, sizeof(M11_M11_Limo_HideSelfAndListedObjects_Frame), SC_LOCALS_SIZE(M11_M11_Limo_HideSelfAndListedObjects_Frame, nr), 0 };
const FUNCTIONCONTROLLER M11_M11_Limo_HideAndSetupLimoState_run_fc = { M11_M11_Limo_HideAndSetupLimoState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Limo_root_enter_fc = { M11_M11_Limo_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Limo_root_run_fc = { M11_M11_Limo_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Limo_root = { &M11_M11_Limo_root_run_fc, &M11_M11_Limo_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Vehicles_Car_root, 0 };
const STATECONTROLLER M11_M11_Limo_HideAndSetupLimoState = { &M11_M11_Limo_HideAndSetupLimoState_run_fc, 0, &M11_M11_Limo_HideAndSetupLimoState_destroy_fc, 0, 0, 2, 2, &M11_M11_Limo_root, 0 };
static const SCRIPTIMPORT M11_M11_Limo_properties[] = { { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Limo_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Limo = {
    "M11_M11_Limo",
    sizeof(M11_M11_Limo_Variables),
    0x0,
    &M11_M11_Limo_root,
    &__ob_script_Alllevels_Vehicles_Car,
    0,
    0,
    M11_M11_Limo_Initialize,
    M11_M11_Limo_statics,
    M11_M11_Limo_Imports,
    M11_M11_Limo_StaticImports,
    M11_M11_Limo_UnpackResources,
    M11_M11_Limo_UnpackStaticResources,
    M11_M11_Limo_properties
};

f32 M11_M11_Limo_HideAndSetupLimoState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Limo_HideSelfAndListedObjects(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Limo_HideSelfAndListedObjects_Frame *frame;
    const volatile M11_M11_Limo_HideSelfAndListedObjects_Frame *vframe;
    M11_M11_Limo_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Limo_HideSelfAndListedObjects_Frame *)pFrame;
    vframe = (const volatile M11_M11_Limo_HideSelfAndListedObjects_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Hide(pSS->m_rThis, 1);
        frame->count = ScriptImports.Zlist__Getcount(pScriptVariables->listedObjects);
        frame->nr = 0;
        for (;;) {
        case 2:
        case 4:
            if ((s8)vframe->nr >= (s8)vframe->count) {
                return __ob_rt_return(pSS);
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->listedObjects, (s32)(s8)vframe->nr);
            ScriptImports.Zgeom__Hide(vframe->ref, 1);
        case 3:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Limo_HideSelfAndListedObjects_Frame M11_M11_Limo_HideSelfAndListedObjects;
    M11_SetCarPathAndDriveToPathEnd_Frame Alllevels_Vehicles_Car_FollowPath;
    M11_SetCarSpeedMultiplier_Frame Alllevels_Vehicles_Car_SetCarSpeedMultiplier;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Limo_HideAndSetupLimoState_run_Children;

f32 M11_M11_Limo_HideAndSetupLimoState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 carPath;
    M11_M11_Limo_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Limo_HideAndSetupLimoState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Limo_HideAndSetupLimoState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M11_SetCarSpeedMultiplier_Frame *)pFrame->m_pNextVariables)->multiplier = 0.65f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Vehicles_Car_SetCarSpeedMultiplier_fc);
        return SC_CONTINUE;
    case 2:
        carPath = pScriptVariables->arrivalCarPath;
        *(volatile s32 *)&((M11_SetCarPathAndDriveToPathEnd_Frame *)pFrame->m_pNextVariables)->path = carPath;
        *(volatile u8 *)&((M11_SetCarPathAndDriveToPathEnd_Frame *)pFrame->m_pNextVariables)->initDirPos = *(volatile u8 *)&((M11_SetCarSpeedMultiplier_Frame *)pFrame->m_pNextVariables)->multiplier & 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Vehicles_Car_FollowPath_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Limo_HideSelfAndListedObjects_fc);
        return SC_CONTINUE;
    case 4:
        carPath = pScriptVariables->departureCarPath;
        *(volatile s32 *)&((M11_SetCarPathAndDriveToPathEnd_Frame *)pFrame->m_pNextVariables)->path = carPath;
        *(volatile u8 *)&((M11_SetCarPathAndDriveToPathEnd_Frame *)pFrame->m_pNextVariables)->initDirPos = ((volatile M11_M11_Limo_HideSelfAndListedObjects_Frame *)pFrame->m_pNextVariables)->nr & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Vehicles_Car_FollowPath_fc);
        return SC_CONTINUE;
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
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

f32 M11_M11_Limo_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Vehicles_Car_root_enter_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Vehicles_Car_root_enter_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Vehicles_Car_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Limo_Imports(ScriptState *pSS) {
    M11_M11_Limo_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Vehicles_Car_Imports(pSS);
    SF.Input(&pScriptVariables->arrivalCarPath, sizeof(pScriptVariables->arrivalCarPath));
    SF.Input(&pScriptVariables->departureCarPath, sizeof(pScriptVariables->departureCarPath));
    SF.Input(&pScriptVariables->importedRef60, sizeof(pScriptVariables->importedRef60));
    SF.Input(&pScriptVariables->listedObjects, sizeof(pScriptVariables->listedObjects));
}

f32 M11_M11_Limo_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Limo_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Limo_HideAndSetupLimoState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M11_M11_Limo_StaticImports(ScriptState *pSS) {
}

void M11_M11_Limo_Initialize(void) {
}

void M11_M11_Limo_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Limo_UnpackStaticResources(ScriptState *pSS) {
}
