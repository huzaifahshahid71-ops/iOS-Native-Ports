#include "openblood/decompiled.h"

#define M12_M12_WWBOMBCONTROLLER_VARIABLES \
    u32 bombList; \
    REF bomb; \
    REF deactivatedObject; \
    REF secondDeactivatedObject; \
    u32 activatedObject; \
    REF deactivateTarget; \
    s32 resourceId; \
    REF soundObjectList;

typedef struct {
    M12_M12_WWBOMBCONTROLLER_VARIABLES
} M12_M12_Wwbombcontroller_Variables;
typedef char check_m12_m12_wwbombcontroller_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Wwbombcontroller_Variables) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[3];
    u32 ref;
    u32 bombList;
} M12_M12_Wwbombcontroller_ActivateBombs_Frame;
typedef char check_m12_m12_wwbombcontroller_activatebombs_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Wwbombcontroller_ActivateBombs_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[3];
    u32 ref;
} M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_Frame;
typedef char check_m12_m12_wwbombcontroller_playsoundateachlistedobject_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_Frame) == 0x1c) ? 1 : -1];

const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_IdleState_run_fc;
const STATECONTROLLER M12_M12_Wwbombcontroller_IdleState;
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_root_run_fc;
const STATECONTROLLER M12_M12_Wwbombcontroller_root;
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_DetonateBombState_run_fc;
const STATECONTROLLER M12_M12_Wwbombcontroller_DetonateBombState;
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_ActivateBombs_fc;
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_DeactivateBomb_fc;
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_fc;
f32 M12_M12_Wwbombcontroller_root_enter(ScriptState *pSS);
f32 M12_M12_Wwbombcontroller_IdleState_run(ScriptState *pSS);
void M12_M12_Wwbombcontroller_Imports(ScriptState *pSS);
void M12_M12_Wwbombcontroller_on_message_868(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Wwbombcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Wwbombcontroller_root_run(ScriptState *pSS);
void M12_M12_Wwbombcontroller_StaticImports(ScriptState *pSS);
void M12_M12_Wwbombcontroller_Initialize(void);
f32 M12_M12_Wwbombcontroller_DetonateBombState_run(ScriptState *pSS);
f32 M12_M12_Wwbombcontroller_ActivateBombs(ScriptState *pSS);
f32 M12_M12_Wwbombcontroller_DeactivateBomb(ScriptState *pSS);
f32 M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject(ScriptState *pSS);
void M12_M12_Wwbombcontroller_UnpackResources(ScriptState *pSS);
void M12_M12_Wwbombcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_root_enter_fc = { M12_M12_Wwbombcontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_IdleState_run_fc = { M12_M12_Wwbombcontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_root_run_fc = { M12_M12_Wwbombcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_DetonateBombState_run_fc = { M12_M12_Wwbombcontroller_DetonateBombState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_ActivateBombs_fc = { M12_M12_Wwbombcontroller_ActivateBombs, sizeof(M12_M12_Wwbombcontroller_ActivateBombs_Frame), SC_LOCALS_SIZE(M12_M12_Wwbombcontroller_ActivateBombs_Frame, nr), 0 };
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_DeactivateBomb_fc = { M12_M12_Wwbombcontroller_DeactivateBomb, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_fc = { M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject, sizeof(M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_Frame), SC_LOCALS_SIZE(M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_Frame, nr), 0 };
const STATECONTROLLER M12_M12_Wwbombcontroller_root = { &M12_M12_Wwbombcontroller_root_run_fc, &M12_M12_Wwbombcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Wwbombcontroller_IdleState = { &M12_M12_Wwbombcontroller_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Wwbombcontroller_root, 0 };
const STATECONTROLLER M12_M12_Wwbombcontroller_DetonateBombState = { &M12_M12_Wwbombcontroller_DetonateBombState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Wwbombcontroller_root, 0 };
static const SCRIPTIMPORT M12_M12_Wwbombcontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Wwbombcontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Wwbombcontroller = {
    "M12_M12_Wwbombcontroller",
    sizeof(M12_M12_Wwbombcontroller_Variables),
    0x0,
    &M12_M12_Wwbombcontroller_root,
    0,
    0,
    M12_M12_Wwbombcontroller_ProcessMessage,
    M12_M12_Wwbombcontroller_Initialize,
    M12_M12_Wwbombcontroller_statics,
    M12_M12_Wwbombcontroller_Imports,
    M12_M12_Wwbombcontroller_StaticImports,
    M12_M12_Wwbombcontroller_UnpackResources,
    M12_M12_Wwbombcontroller_UnpackStaticResources,
    M12_M12_Wwbombcontroller_properties
};

f32 M12_M12_Wwbombcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Wwbombcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Item__Setvisibletonpcs(pScriptVariables->bomb, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Wwbombcontroller_IdleState_run(ScriptState *pSS) {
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

void M12_M12_Wwbombcontroller_Imports(ScriptState *pSS) {
    M12_M12_Wwbombcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->bomb, sizeof(pScriptVariables->bomb));
    SF.Input(&pScriptVariables->bombList, sizeof(pScriptVariables->bombList));
    SF.Input(&pScriptVariables->deactivateTarget, sizeof(pScriptVariables->deactivateTarget));
    SF.Input(&pScriptVariables->soundObjectList, sizeof(pScriptVariables->soundObjectList));
    SF.Input(&pScriptVariables->resourceId, sizeof(pScriptVariables->resourceId));
    SF.Input(&pScriptVariables->activatedObject, sizeof(pScriptVariables->activatedObject));
    SF.Input(&pScriptVariables->deactivatedObject, sizeof(pScriptVariables->deactivatedObject));
    SF.Input(&pScriptVariables->secondDeactivatedObject, sizeof(pScriptVariables->secondDeactivatedObject));
}

void M12_M12_Wwbombcontroller_on_message_868(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Wwbombcontroller_DetonateBombState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Wwbombcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_activate:
        M12_M12_Wwbombcontroller_on_message_868(pSS, msg, pData);
        return;
    }
}

f32 M12_M12_Wwbombcontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Wwbombcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Wwbombcontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Wwbombcontroller_StaticImports(ScriptState *pSS) {
}

void M12_M12_Wwbombcontroller_Initialize(void) {
}

typedef union {
    M12_M12_Wwbombcontroller_ActivateBombs_Frame M12_M12_Wwbombcontroller_ActivateBombs;
    LocalVarEntry header;
    M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_Frame M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Wwbombcontroller_DetonateBombState_run_Children;

f32 M12_M12_Wwbombcontroller_DetonateBombState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 activatedObject;
    u32 deactivatedObject;
    u32 secondDeactivatedObject;
    M12_M12_Wwbombcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Wwbombcontroller_DetonateBombState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Wwbombcontroller_DetonateBombState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        SF.SendCommand(pScriptVariables->bomb, MSG_hm3explodebombnodelay, NULL, pSS->m_rThis);
        activatedObject = pScriptVariables->activatedObject;
        if (activatedObject != 0) {
            ScriptImports.Scene__Makeactive(activatedObject);
        }
        deactivatedObject = pScriptVariables->deactivatedObject;
        if (deactivatedObject != 0) {
            ScriptImports.Scene__Makeinactive(deactivatedObject);
        }
        secondDeactivatedObject = pScriptVariables->secondDeactivatedObject;
        if (secondDeactivatedObject != 0) {
            ScriptImports.Scene__Makeinactive(secondDeactivatedObject);
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        ScriptImports.M12Levelcontrol__Hitmanfallforward();
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 0.5f;
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M12_M12_Wwbombcontroller_DeactivateBomb_fc);
        return SC_CONTINUE;
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M12_M12_Wwbombcontroller_ActivateBombs_fc);
        return SC_CONTINUE;
    case 6:
        ScriptImports.M12Levelcontrol__Sionhighnoon();
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Wwbombcontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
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

f32 M12_M12_Wwbombcontroller_ActivateBombs(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M12_M12_Wwbombcontroller_ActivateBombs_Frame *vframe;
    s8 nr2;
    M12_M12_Wwbombcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Wwbombcontroller_ActivateBombs_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->bombList = pScriptVariables->bombList;
        vframe->nr = 0;
        for (;;) {
        case 2:
        case 5:
            nr2 = (s8)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(vframe->bombList)) {
                return __ob_rt_return(pSS);
            }
            vframe->ref = ScriptImports.Zlist__Getref(vframe->bombList, (s32)(s8)vframe->nr);
            SF.SendCommand(vframe->ref, MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            vframe->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Wwbombcontroller_DeactivateBomb(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 deactivateTarget;
    M12_M12_Wwbombcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        deactivateTarget = pScriptVariables->deactivateTarget;
        if (deactivateTarget == 0) {
            break;
        }
        SF.SendCommand(deactivateTarget, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_Frame *frame;
    const volatile M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_Frame *vframe;
    s8 nr2;
    M12_M12_Wwbombcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_Frame *)pFrame;
    vframe = (const volatile M12_M12_Wwbombcontroller_PlaySoundAtEachListedObject_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->nr = 0;
        for (;;) {
        case 2:
        case 4:
            nr2 = (s8)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(pScriptVariables->soundObjectList)) {
                break;
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->soundObjectList, (s32)(s8)vframe->nr);
            ScriptImports.Audio__Playsound3D(pScriptVariables->resourceId, (s32)vframe->ref);
        case 3:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
        break;
    case 5:
        break;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Wwbombcontroller_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Wwbombcontroller_UnpackStaticResources(ScriptState *pSS) {
}
