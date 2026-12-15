#include "openblood/decompiled.h"
#include "Alllevels/Levelcontrol.h"

#define HIDEOUT_HIDEOUT_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    REF secondaryWeaponList; \
    REF primaryWeaponList;

typedef struct {
    HIDEOUT_HIDEOUT_LEVELCONTROL_VARIABLES
} Hideout_Hideout_Levelcontrol_Variables;
typedef char check_hideout_hideout_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(Hideout_Hideout_Levelcontrol_Variables) == 0xc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF weaponList;
    s32 index;
    REF item;
} Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame;
typedef char check_hideout_hideout_levelcontrol_checkcustomweaponstates_frame[(sizeof(void *) != 4 || sizeof(Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame) == 0x20) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_fc;
const FUNCTIONCONTROLLER Hideout_Hideout_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER Hideout_Hideout_Levelcontrol_IdleState_run_fc;
const STATECONTROLLER Hideout_Hideout_Levelcontrol_IdleState;
const FUNCTIONCONTROLLER Hideout_Hideout_Levelcontrol_root_run_fc;
const STATECONTROLLER Hideout_Hideout_Levelcontrol_root;
f32 Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates(ScriptState *pSS);
f32 Hideout_Hideout_Levelcontrol_root_enter(ScriptState *pSS);
void Hideout_Hideout_Levelcontrol_Imports(ScriptState *pSS);
f32 Hideout_Hideout_Levelcontrol_IdleState_run(ScriptState *pSS);
void Hideout_Hideout_Levelcontrol_on_ho_leavehideout(ScriptState *pSS, ZMSG msg, void *pData);
void Hideout_Hideout_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Hideout_Hideout_Levelcontrol_root_run(ScriptState *pSS);
void Hideout_Hideout_Levelcontrol_StaticImports(ScriptState *pSS);
void Hideout_Hideout_Levelcontrol_Initialize(void);
void Hideout_Hideout_Levelcontrol_UnpackResources(ScriptState *pSS);
void Hideout_Hideout_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_fc = { Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates, sizeof(Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame), SC_LOCALS_SIZE(Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame, index), 0 };
const FUNCTIONCONTROLLER Hideout_Hideout_Levelcontrol_root_enter_fc = { Hideout_Hideout_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Hideout_Hideout_Levelcontrol_IdleState_run_fc = { Hideout_Hideout_Levelcontrol_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Hideout_Hideout_Levelcontrol_root_run_fc = { Hideout_Hideout_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER Hideout_Hideout_Levelcontrol_root = { &Hideout_Hideout_Levelcontrol_root_run_fc, &Hideout_Hideout_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER Hideout_Hideout_Levelcontrol_IdleState = { &Hideout_Hideout_Levelcontrol_IdleState_run_fc, 0, 0, 0, 0, 2, 2, &Hideout_Hideout_Levelcontrol_root, 0 };
static const SCRIPTIMPORT Hideout_Hideout_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Hideout_Hideout_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Hideout_Hideout_Levelcontrol = {
    "Hideout_Hideout_Levelcontrol",
    sizeof(Hideout_Hideout_Levelcontrol_Variables),
    0x0,
    &Hideout_Hideout_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    0,
    Hideout_Hideout_Levelcontrol_ProcessMessage,
    Hideout_Hideout_Levelcontrol_Initialize,
    Hideout_Hideout_Levelcontrol_statics,
    Hideout_Hideout_Levelcontrol_Imports,
    Hideout_Hideout_Levelcontrol_StaticImports,
    Hideout_Hideout_Levelcontrol_UnpackResources,
    Hideout_Hideout_Levelcontrol_UnpackStaticResources,
    Hideout_Hideout_Levelcontrol_properties
};

f32 Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame *frame;
    volatile Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame *)pFrame;
    vframe = (volatile Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->index = 0;
        for (;;) {
        case 2:
        case 4:
            if (vframe->index >= ScriptImports.Zlist__Getcount(vframe->weaponList)) {
                return __ob_rt_return(pSS);
            }
            frame->item = ScriptImports.Zlist__Getref(vframe->weaponList, vframe->index);
            if (ScriptImports.Holevelcontrol__Hideoutcheckitem(vframe->item) != 0) {
                ScriptImports.Holevelcontrol__Checkcustomweaponstate(vframe->item);
            }
        case 3:
            frame->index = vframe->index + 1;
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
    LocalVarEntry header;
    Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates;
} Hideout_Hideout_Levelcontrol_root_enter_Children;

f32 Hideout_Hideout_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    REF weaponList;
    const Hideout_Hideout_Levelcontrol_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(Hideout_Hideout_Levelcontrol_root_enter_Children));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Hideout_Hideout_Levelcontrol_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Levelcontrol_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        weaponList = vars->primaryWeaponList;
        ((Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame *)pFrame->m_pNextVariables)->weaponList = weaponList;
        __ob_rt_call(pSS, pFrame, 3, &Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_fc);
        return SC_CONTINUE;
    case 3:
        weaponList = vars->secondaryWeaponList;
        ((Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_Frame *)pFrame->m_pNextVariables)->weaponList = weaponList;
        __ob_rt_call(pSS, pFrame, 4, &Hideout_Hideout_Levelcontrol_CheckCustomWeaponStates_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Hideout_Hideout_Levelcontrol_Imports(ScriptState *pSS) {
    Hideout_Hideout_Levelcontrol_Variables *vars = pSS->m_pScriptVariables;

    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&vars->primaryWeaponList, sizeof(vars->primaryWeaponList));
    SF.Input(&vars->secondaryWeaponList, sizeof(vars->secondaryWeaponList));
}

f32 Hideout_Hideout_Levelcontrol_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1000.0f;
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

void Hideout_Hideout_Levelcontrol_on_ho_leavehideout(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Silevelcontrol__Missioncompleted();
}

void Hideout_Hideout_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_ho_leavehideout:
        Hideout_Hideout_Levelcontrol_on_ho_leavehideout(pSS, msg, pData);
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

f32 Hideout_Hideout_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Hideout_Hideout_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Hideout_Hideout_Levelcontrol_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Hideout_Hideout_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void Hideout_Hideout_Levelcontrol_Initialize(void) {
}

void Hideout_Hideout_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void Hideout_Hideout_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
