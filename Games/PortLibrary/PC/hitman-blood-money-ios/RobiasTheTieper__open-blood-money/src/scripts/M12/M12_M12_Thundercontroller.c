#include "openblood/decompiled.h"

#define M12_M12_THUNDERCONTROLLER_VARIABLES \
    u8 lightningIndex; \
    s8 thunderLevel; \
    u8 unknown2[2]; \
    s32 thunderSound1; \
    s32 thunderSound2; \
    s32 thunderSound3; \
    s32 thunderSound4; \
    s32 thunderSound5; \
    s32 thunderSound6; \
    s32 thunderSound7; \
    s32 thunderSound8; \
    REF lightningList;

typedef struct {
    M12_M12_THUNDERCONTROLLER_VARIABLES
} M12_M12_Thundercontroller_Variables;
typedef char check_m12_m12_thundercontroller_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Thundercontroller_Variables) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF lightning;
    union {
        u32 callFlags;
        struct {
            u8 hitmanOutside : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 roll;
    s32 sound;
    REF flash;
} M12_M12_Thundercontroller_PlayThunderStrike_Frame;
typedef char check_m12_m12_thundercontroller_playthunderstrike_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Thundercontroller_PlayThunderStrike_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[3];
    u32 ref;
} M12_M12_Thundercontroller_root_enter_Frame;
typedef char check_m12_m12_thundercontroller_root_enter_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Thundercontroller_root_enter_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[2];
    u8 unknown17;
} M12_M12_Thundercontroller_StrikeLightningState_run_Frame;
typedef char check_m12_m12_thundercontroller_strikelightningstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Thundercontroller_StrikeLightningState_run_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER M12_M12_Thundercontroller_StrikeLightningState_run_fc;
const STATECONTROLLER M12_M12_Thundercontroller_StrikeLightningState;
const FUNCTIONCONTROLLER M12_M12_Thundercontroller_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Thundercontroller_IdleState_run_fc;
const STATECONTROLLER M12_M12_Thundercontroller_IdleState;
const FUNCTIONCONTROLLER M12_M12_Thundercontroller_root_run_fc;
const STATECONTROLLER M12_M12_Thundercontroller_root;
const FUNCTIONCONTROLLER M12_M12_Thundercontroller_PlayThunderStrike_fc;
f32 M12_M12_Thundercontroller_StrikeLightningState_run(ScriptState *pSS);
f32 M12_M12_Thundercontroller_root_enter(ScriptState *pSS);
f32 M12_M12_Thundercontroller_IdleState_run(ScriptState *pSS);
void M12_M12_Thundercontroller_Imports(ScriptState *pSS);
void M12_M12_Thundercontroller_on_message_868(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Thundercontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Thundercontroller_root_run(ScriptState *pSS);
void M12_M12_Thundercontroller_StaticImports(ScriptState *pSS);
void M12_M12_Thundercontroller_Initialize(void);
f32 M12_M12_Thundercontroller_PlayThunderStrike(ScriptState *pSS);
void M12_M12_Thundercontroller_UnpackResources(ScriptState *pSS);
void M12_M12_Thundercontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_M12_Thundercontroller_StrikeLightningState_run_fc = { M12_M12_Thundercontroller_StrikeLightningState_run, sizeof(M12_M12_Thundercontroller_StrikeLightningState_run_Frame), SC_LOCALS_SIZE(M12_M12_Thundercontroller_StrikeLightningState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Thundercontroller_root_enter_fc = { M12_M12_Thundercontroller_root_enter, sizeof(M12_M12_Thundercontroller_root_enter_Frame), SC_LOCALS_SIZE(M12_M12_Thundercontroller_root_enter_Frame, nr), 0 };
const FUNCTIONCONTROLLER M12_M12_Thundercontroller_IdleState_run_fc = { M12_M12_Thundercontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Thundercontroller_root_run_fc = { M12_M12_Thundercontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Thundercontroller_PlayThunderStrike_fc = { M12_M12_Thundercontroller_PlayThunderStrike, sizeof(M12_M12_Thundercontroller_PlayThunderStrike_Frame), SC_LOCALS_SIZE(M12_M12_Thundercontroller_PlayThunderStrike_Frame, callFlags), 0 };
const STATECONTROLLER M12_M12_Thundercontroller_root = { &M12_M12_Thundercontroller_root_run_fc, &M12_M12_Thundercontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M12_M12_Thundercontroller_StrikeLightningState = { &M12_M12_Thundercontroller_StrikeLightningState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Thundercontroller_root, 0 };
const STATECONTROLLER M12_M12_Thundercontroller_IdleState = { &M12_M12_Thundercontroller_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M12_M12_Thundercontroller_root, 0 };
static const SCRIPTIMPORT M12_M12_Thundercontroller_properties[] = { { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Thundercontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Thundercontroller = {
    "M12_M12_Thundercontroller",
    sizeof(M12_M12_Thundercontroller_Variables),
    0x0,
    &M12_M12_Thundercontroller_root,
    0,
    0,
    M12_M12_Thundercontroller_ProcessMessage,
    M12_M12_Thundercontroller_Initialize,
    M12_M12_Thundercontroller_statics,
    M12_M12_Thundercontroller_Imports,
    M12_M12_Thundercontroller_StaticImports,
    M12_M12_Thundercontroller_UnpackResources,
    M12_M12_Thundercontroller_UnpackStaticResources,
    M12_M12_Thundercontroller_properties
};

f32 M12_M12_Thundercontroller_StrikeLightningState_run(ScriptState *pSS) {
    M12_M12_Thundercontroller_PlayThunderStrike_Frame *next;
    LocalVarEntry *pFrame;
    M12_M12_Thundercontroller_StrikeLightningState_run_Frame *frame;
    const volatile M12_M12_Thundercontroller_StrikeLightningState_run_Frame *vframe;
    LocalVarEntry *child;
    f32 timeoutSeconds;
    s8 nr2;
    M12_M12_Thundercontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Thundercontroller_StrikeLightningState_run_Frame *)pFrame;
    vframe = (const volatile M12_M12_Thundercontroller_StrikeLightningState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Thundercontroller_PlayThunderStrike_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Thundercontroller_PlayThunderStrike_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->nr = 0;
    case 2:
    case 6:
check_next_lightning_object:
        nr2 = (s8)vframe->nr;
        if (nr2 < ScriptImports.Zlist__Getcount(pScriptVariables->lightningList)) {
            if (ScriptImports.Engine__Random() < ((f32)pScriptVariables->thunderLevel * 0.1f)) {
                next = (M12_M12_Thundercontroller_PlayThunderStrike_Frame *)pFrame->m_pNextVariables;
                next->lightning = ScriptImports.Zlist__Getref(pScriptVariables->lightningList, (s32)(s8)vframe->nr);
                __ob_rt_call(pSS, pFrame, 3, &M12_M12_Thundercontroller_PlayThunderStrike_fc);
                return SC_CONTINUE;
            }
wait_for_next_strike:
            pFrame->m_lFunctionIndex = 4;
            timeoutSeconds = 2.0f * (ScriptImports.Engine__Random() + (1.0f / (f32)pScriptVariables->thunderLevel));
            return timeoutSeconds;
        } else {
        case 7:
        default:
            pFrame->m_lFunctionIndex = 1;
            timeoutSeconds = 0.0f;
            if (!SF.CheckTimeout()) {
                goto resume;
            }
            return 0.0f;
        }
    case 3:
        pScriptVariables->lightningIndex = vframe->nr;
        goto wait_for_next_strike;
    case 4:
    case 5:
        frame->nr = vframe->nr + 1;
        timeoutSeconds = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 6)) {
            goto check_next_lightning_object;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M12_M12_Thundercontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Thundercontroller_root_enter_Frame *frame;
    const volatile M12_M12_Thundercontroller_root_enter_Frame *vframe;
    LocalVarEntry *child;
    s8 nr2;
    M12_M12_Thundercontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Thundercontroller_root_enter_Frame *)pFrame;
    vframe = (const volatile M12_M12_Thundercontroller_root_enter_Frame *)pFrame;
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
        pScriptVariables->thunderLevel = 0;
        pScriptVariables->lightningIndex = -1;
        frame->nr = 0;
        for (;;) {
        case 2:
        case 4:
            nr2 = vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(pScriptVariables->lightningList)) {
                break;
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->lightningList, (s32)(s8)vframe->nr);
            ScriptImports.Zgeom__Hide(vframe->ref, 1);
        case 3:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Thundercontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Thundercontroller_IdleState_run(ScriptState *pSS) {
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

void M12_M12_Thundercontroller_Imports(ScriptState *pSS) {
    M12_M12_Thundercontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->thunderSound1, sizeof(pScriptVariables->thunderSound1));
    SF.Input(&pScriptVariables->thunderSound2, sizeof(pScriptVariables->thunderSound2));
    SF.Input(&pScriptVariables->thunderSound3, sizeof(pScriptVariables->thunderSound3));
    SF.Input(&pScriptVariables->thunderSound4, sizeof(pScriptVariables->thunderSound4));
    SF.Input(&pScriptVariables->thunderSound5, sizeof(pScriptVariables->thunderSound5));
    SF.Input(&pScriptVariables->thunderSound6, sizeof(pScriptVariables->thunderSound6));
    SF.Input(&pScriptVariables->thunderSound7, sizeof(pScriptVariables->thunderSound7));
    SF.Input(&pScriptVariables->thunderSound8, sizeof(pScriptVariables->thunderSound8));
    SF.Input(&pScriptVariables->lightningList, sizeof(pScriptVariables->lightningList));
}

void M12_M12_Thundercontroller_on_message_868(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Thundercontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->thunderLevel++;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Thundercontroller_StrikeLightningState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Thundercontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_activate:
        M12_M12_Thundercontroller_on_message_868(pSS, msg, pData);
        return;
    }
}

f32 M12_M12_Thundercontroller_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M12_M12_Thundercontroller_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Thundercontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Thundercontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Thundercontroller_StaticImports(ScriptState *pSS) {
}

void M12_M12_Thundercontroller_Initialize(void) {
}

f32 M12_M12_Thundercontroller_PlayThunderStrike(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF lightning;
        u8 hitmanOutside : 1;
        u8 : 7;
        f32 roll;
        s32 sound;
        REF flash;
    } ThunderStrikeFrame;
    typedef char check_thunder_frame[(sizeof(void *) != 4 || sizeof(ThunderStrikeFrame) == 0x28) ? 1 : -1];
    const f32 flashDuration = 0.1f;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M12_M12_Thundercontroller_Variables *variables = pSS->m_pScriptVariables;
    volatile ThunderStrikeFrame *strike = (volatile ThunderStrikeFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        strike->flash = strike->lightning;
        if (strike->flash == 0) {
            break;
        }
        strike->hitmanOutside = ScriptImports.Silevelcontrol__Ishitmaninoutsidelocation();
        strike->sound = 0;
        if (strike->hitmanOutside) {
            strike->roll = ScriptImports.Engine__Random();
            if (strike->roll < 0.5f) {
                if (strike->roll < 0.25f) {
                    strike->sound = variables->thunderSound1;
                } else {
                    strike->sound = variables->thunderSound2;
                }
            } else {
                if (strike->roll < 0.75f) {
                    strike->sound = variables->thunderSound3;
                } else {
                    strike->sound = variables->thunderSound4;
                }
            }
            ScriptImports.Audio__Playsound3D(strike->sound, strike->lightning);
        } else {
            strike->roll = ScriptImports.Engine__Random();
            if (strike->roll < 0.5f) {
                if (strike->roll < 0.25f) {
                    strike->sound = variables->thunderSound5;
                } else {
                    strike->sound = variables->thunderSound6;
                }
            } else {
                if (strike->roll < 0.75f) {
                    strike->sound = variables->thunderSound7;
                } else {
                    strike->sound = variables->thunderSound8;
                }
            }
            ScriptImports.Audio__Playsound2D(strike->sound);
        }
        ScriptImports.Zgeom__Hide(strike->flash, 0);
        pFrame->m_lFunctionIndex = 2;
        return flashDuration;
    case 2:
        ScriptImports.Zgeom__Hide(strike->flash, 1);
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Thundercontroller_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Thundercontroller_UnpackStaticResources(ScriptState *pSS) {
}
