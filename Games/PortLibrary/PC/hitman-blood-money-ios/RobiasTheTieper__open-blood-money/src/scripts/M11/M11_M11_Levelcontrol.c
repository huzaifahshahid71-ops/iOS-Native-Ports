#include "openblood/decompiled.h"
#include "payloads.h"
#include "M11_M11_Levelcontrol.h"


typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 on : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF target;
    union {
        struct {
            s16 message;
            u8 unknown1E[2];
            void *messageData;
        };
        ZSC_EVENT event;
    };
} M11_M11_Levelcontrol_SendEventToActorsInBox_Frame;
typedef char check_m11_m11_levelcontrol_sendeventtoactorsinbox_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Levelcontrol_SendEventToActorsInBox_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 activate : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF confetti;
    s16 listIndex;
    u8 unknown1E[2];
    REF effect;
    REF currentList;
} M11_M11_Levelcontrol_SetConfettiActive_Frame;
typedef char check_m11_m11_levelcontrol_setconfettiactive_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Levelcontrol_SetConfettiActive_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 on : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s16 listIndex;
    u8 unknown1A[2];
    REF effect;
} M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_Frame;
typedef char check_m11_m11_levelcontrol_setheavenandhelleffectsactive_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
} M11_M11_Levelcontrol_LevelActiveState_enter_Frame;
typedef char check_m11_m11_levelcontrol_levelactivestate_enter_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Levelcontrol_LevelActiveState_enter_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M11_M11_Levelcontrol_SetConfettiActive_fc;
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_SendEventToActorsInBox_fc;
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_LevelActiveState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_LevelActiveState_run_fc;
const STATECONTROLLER M11_M11_Levelcontrol_LevelActiveState;
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_root_run_fc;
const STATECONTROLLER M11_M11_Levelcontrol_root;
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_fc;
f32 M11_M11_Levelcontrol_SetConfettiActive(ScriptState *pSS);
f32 M11_M11_Levelcontrol_root_enter(ScriptState *pSS);
f32 M11_M11_Levelcontrol_SendEventToActorsInBox(ScriptState *pSS);
void M11_M11_Levelcontrol_Imports(ScriptState *pSS);
f32 M11_M11_Levelcontrol_LevelActiveState_enter(ScriptState *pSS);
f32 M11_M11_Levelcontrol_LevelActiveState_run(ScriptState *pSS);
void M11_M11_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_confettiatriumenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_confettiatriumexit(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_confettipanoramaenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_confettipanoramaexit(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_enterheaven(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_enterhell(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_exitboxenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_karaokeonnow(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_leaveheaven(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_leavehell(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_evm11_pyroshowonnow(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_on_m11_checklaptop(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Levelcontrol_root_run(ScriptState *pSS);
void M11_M11_Levelcontrol_StaticImports(ScriptState *pSS);
void M11_M11_Levelcontrol_Initialize(void);
f32 M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive(ScriptState *pSS);
void M11_M11_Levelcontrol_UnpackResources(ScriptState *pSS);
void M11_M11_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Levelcontrol_functions[] = { &M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_fc };
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_SetConfettiActive_fc = { M11_M11_Levelcontrol_SetConfettiActive, sizeof(M11_M11_Levelcontrol_SetConfettiActive_Frame), SC_LOCALS_SIZE(M11_M11_Levelcontrol_SetConfettiActive_Frame, listIndex), 0 };
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_root_enter_fc = { M11_M11_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M11_M11_Levelcontrol_SendEventToActorsInBox_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M11_M11_Levelcontrol_SendEventToActorsInBox_Frame, message), SC_MEMBER_END(M11_M11_Levelcontrol_SendEventToActorsInBox_Frame, messageData), FIXUP_END };
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_SendEventToActorsInBox_fc = { M11_M11_Levelcontrol_SendEventToActorsInBox, sizeof(M11_M11_Levelcontrol_SendEventToActorsInBox_Frame), SC_LOCALS_SIZE(M11_M11_Levelcontrol_SendEventToActorsInBox_Frame, message), M11_M11_Levelcontrol_SendEventToActorsInBox_fc_strings };
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_LevelActiveState_enter_fc = { M11_M11_Levelcontrol_LevelActiveState_enter, sizeof(M11_M11_Levelcontrol_LevelActiveState_enter_Frame), SC_LOCALS_SIZE(M11_M11_Levelcontrol_LevelActiveState_enter_Frame, target), 0 };
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_LevelActiveState_run_fc = { M11_M11_Levelcontrol_LevelActiveState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_root_run_fc = { M11_M11_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_fc = { M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive, sizeof(M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_Frame), SC_LOCALS_SIZE(M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_Frame, listIndex), 0 };
const STATECONTROLLER M11_M11_Levelcontrol_root = { &M11_M11_Levelcontrol_root_run_fc, &M11_M11_Levelcontrol_root_enter_fc, 0, 0, M11_M11_Levelcontrol_functions, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M11_M11_Levelcontrol_LevelActiveState = { &M11_M11_Levelcontrol_LevelActiveState_run_fc, &M11_M11_Levelcontrol_LevelActiveState_enter_fc, 0, 0, M11_M11_Levelcontrol_functions, 2, 2, &M11_M11_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M11_M11_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Levelcontrol = {
    "M11_M11_Levelcontrol",
    sizeof(M11_M11_Levelcontrol_Variables),
    0x0,
    &M11_M11_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    0,
    M11_M11_Levelcontrol_ProcessMessage,
    M11_M11_Levelcontrol_Initialize,
    M11_M11_Levelcontrol_statics,
    M11_M11_Levelcontrol_Imports,
    M11_M11_Levelcontrol_StaticImports,
    M11_M11_Levelcontrol_UnpackResources,
    M11_M11_Levelcontrol_UnpackStaticResources,
    M11_M11_Levelcontrol_properties
};

f32 M11_M11_Levelcontrol_SetConfettiActive(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 on : 1;
        u8 : 7;
        u8 beforeConfetti[3];
        REF confetti;
        s16 listIndex;
        u8 beforeEffect[2];
        REF effect;
        REF currentList;
    } ConfettiFrame;
    typedef char check_confetti_frame[(sizeof(void *) != 4 || sizeof(ConfettiFrame) == 0x28) ? 1 : -1];
    volatile ConfettiFrame *pFrame = (volatile ConfettiFrame *)__ob_rt_frame(pSS);

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->currentList = pFrame->confetti;
        pFrame->listIndex = 0;
        for (;;) {
        case 2:
        case 6:
            if (pFrame->listIndex >= ScriptImports.Zlist__Getcount(pFrame->currentList)) {
                return __ob_rt_return(pSS);
            }
            pFrame->effect = ScriptImports.Zlist__Getref(pFrame->currentList, pFrame->listIndex);
            if (pFrame->on) {
                SF.SendCommand(pFrame->effect, MSG_activate, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
            } else {
                SF.SendCommand(pFrame->effect, MSG_deactivate, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            }
        case 3:
        case 4:
        case 5:
            pFrame->listIndex++;
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        }
    case 7:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Levelcontrol_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Levelcontrol_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->objective1TargetKilled = 0;
        pScriptVariables->objective4TargetKilled = 0;
        pScriptVariables->objective5TargetKilled = 0;
        pScriptVariables->objective2TargetKilled = 0;
        pScriptVariables->pauseHeavenOnStart = 1;
        pScriptVariables->karaokeOn = 0;
        pScriptVariables->pyroShowOn = 0;
        pScriptVariables->flag4_5 = 0;
        SF.SendCommand(pScriptVariables->exitAction, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
            ScriptImports.Silevelcontrol__Hideobjective(4);
            ScriptImports.Silevelcontrol__Hideobjective(5);
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->objective1Target, 1);
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->objective2Target, 2);
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->objective4Target, 4);
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->objective5Target, 5);
            break;
        }
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Levelcontrol_SendEventToActorsInBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *frame;
    volatile M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *vframe;
    s16 messageId;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *)pFrame;
    vframe = (volatile M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (*(u8 *)&frame->frameFlags & 1) {
            vframe->messageData = 0;
            messageId = MSG_unpausescript;
send_box_event:
            vframe->message = messageId;
            ScriptImports.Actorcommunication__Sendeventtoactorsinbox2_with_event(vframe->target, vframe->event);
            break;
        }
        vframe->messageData = 0;
        messageId = MSG_pausescript;
        goto send_box_event;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Levelcontrol_Imports(ScriptState *pSS) {
    M11_M11_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->objective4Target, sizeof(pScriptVariables->objective4Target));
    SF.Input(&pScriptVariables->objective2Target, sizeof(pScriptVariables->objective2Target));
    SF.Input(&pScriptVariables->objective5Target, sizeof(pScriptVariables->objective5Target));
    SF.Input(&pScriptVariables->objective1Target, sizeof(pScriptVariables->objective1Target));
    SF.Input(&pScriptVariables->exitAction, sizeof(pScriptVariables->exitAction));
    SF.Input(&pScriptVariables->computerAction, sizeof(pScriptVariables->computerAction));
    SF.Input(&pScriptVariables->computer, sizeof(pScriptVariables->computer));
    SF.Input(&pScriptVariables->heavenBox, sizeof(pScriptVariables->heavenBox));
    SF.Input(&pScriptVariables->hellBox, sizeof(pScriptVariables->hellBox));
    SF.Input(&pScriptVariables->pyroController, sizeof(pScriptVariables->pyroController));
    SF.Input(&pScriptVariables->areaDoor, sizeof(pScriptVariables->areaDoor));
    SF.Input(&pScriptVariables->importedRef30, sizeof(pScriptVariables->importedRef30));
    SF.Input(&pScriptVariables->cutSceneTarget, sizeof(pScriptVariables->cutSceneTarget));
    SF.Input(&pScriptVariables->heavenEffects, sizeof(pScriptVariables->heavenEffects));
    SF.Input(&pScriptVariables->hellEffects, sizeof(pScriptVariables->hellEffects));
    SF.Input(&pScriptVariables->panoramaConfetti, sizeof(pScriptVariables->panoramaConfetti));
    SF.Input(&pScriptVariables->atriumConfetti, sizeof(pScriptVariables->atriumConfetti));
}

f32 M11_M11_Levelcontrol_LevelActiveState_enter(ScriptState *pSS) {
    typedef union {
        u32 mask;
        struct {
            u32 objective1TargetKilled : 1;
            u32 objective4TargetKilled : 1;
            u32 objective2TargetKilled : 1;
            u32 objective5TargetKilled : 1;
            u32 pauseHeavenOnStart : 1;
            u32 : 1;
            u32 karaokeOn : 1;
            u32 pyroShowOn : 1;
            u32 : 24;
        } bits;
    } LevelFlags;
    typedef struct {
        s32 debugLine;
        LevelFlags flags;
        REF objective4Target;
        REF objective5Target;
        REF objective1Target;
        REF heavenBox;
        REF hellBox;
        REF exitCutSequence;
        REF laptop;
        REF laptopAction;
        REF exitAction;
        REF door;
        u8 beforeObjective2Target[0x34 - 0x30];
        REF objective2Target;
        REF pyroController;
        REF atriumConfetti;
        REF panoramaConfetti;
        REF heavenEffects;
        REF hellEffects;
    } LevelVariables;
    typedef char check_level_variables[(sizeof(void *) != 4 || sizeof(LevelVariables) == 0x4C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 on : 1;
        u8 : 7;
        u8 beforeTarget[3];
        REF target;
        u8 calleeLocals[0x28 - 0x1C];
    } SwitchArguments;
    typedef char check_switch_arguments[(sizeof(void *) != 4 || sizeof(SwitchArguments) == 0x28) ? 1 : -1];
    typedef struct { s8 active; } PyroEffectsMessage;
    typedef struct {
        LocalVarEntry header;
        REF target;
    } StartFrame;
    typedef char check_start_frame[(sizeof(void *) != 4 || sizeof(StartFrame) == 0x18) ? 1 : -1];
    enum { PAUSE_HEAVEN_ON_START = 1 << 4 };
    StartFrame *pFrame = (StartFrame *)__ob_rt_frame(pSS);
    LevelVariables *variables = pSS->m_pScriptVariables;
    PyroEffectsMessage toPyroController;
    PyroEffectsMessage toObjective2Target;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(SwitchArguments));
        pFrame->header.m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(SwitchArguments);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (variables->flags.mask & PAUSE_HEAVEN_ON_START) {
            variables->flags.bits.pauseHeavenOnStart = 0;
            ((volatile SwitchArguments *)pFrame->header.m_pNextVariables)->target = variables->heavenBox;
            ((volatile SwitchArguments *)pFrame->header.m_pNextVariables)->on = 0;
            __ob_rt_call(pSS, &pFrame->header, 2, &M11_M11_Levelcontrol_SendEventToActorsInBox_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        pFrame->target = variables->objective4Target;
        ScriptImports.Zhm3Actor__Changemapiconandcharactertype(((volatile StartFrame *)pFrame)->target, eCharacterType_Civilian, 0);
        ScriptImports.Zhm3Actor__Setcharactertype(((volatile StartFrame *)pFrame)->target, eCharacterType_Target);
        pFrame->target = variables->objective5Target;
        ScriptImports.Zhm3Actor__Changemapiconandcharactertype(((volatile StartFrame *)pFrame)->target, eCharacterType_Civilian, 0);
        ScriptImports.Zhm3Actor__Setcharactertype(((volatile StartFrame *)pFrame)->target, eCharacterType_Target);
        ((volatile SwitchArguments *)pFrame->header.m_pNextVariables)->on = 0;
        __ob_rt_call(pSS, &pFrame->header, 3, &M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile SwitchArguments *)pFrame->header.m_pNextVariables)->target = variables->panoramaConfetti;
        ((volatile SwitchArguments *)pFrame->header.m_pNextVariables)->on = 0;
        __ob_rt_call(pSS, &pFrame->header, 4, &M11_M11_Levelcontrol_SetConfettiActive_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile SwitchArguments *)pFrame->header.m_pNextVariables)->target = variables->atriumConfetti;
        ((volatile SwitchArguments *)pFrame->header.m_pNextVariables)->on = 0;
        __ob_rt_call(pSS, &pFrame->header, 5, &M11_M11_Levelcontrol_SetConfettiActive_fc);
        return SC_CONTINUE;
    case 5:
        toPyroController.active = 1;
        SF.SendScriptCommand(variables->pyroController, MSG_ev_m11pyroeffectsactive, &toPyroController, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        toObjective2Target.active = 1;
        SF.SendScriptCommand(variables->objective2Target, MSG_ev_m11pyroeffectsactive, &toObjective2Target, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Levelcontrol_LevelActiveState_run(ScriptState *pSS) {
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

void M11_M11_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef union {
        u32 mask;
        struct {
            u32 objective1TargetKilled : 1;
            u32 objective4TargetKilled : 1;
            u32 objective2TargetKilled : 1;
            u32 objective5TargetKilled : 1;
            u32 pauseHeavenOnStart : 1;
            u32 : 1;
            u32 karaokeOn : 1;
            u32 pyroShowOn : 1;
            u32 : 24;
        } bits;
    } LevelFlags;
    typedef struct {
        s32 debugLine;
        LevelFlags flags;
        REF objective4Target;
        REF objective5Target;
        REF objective1Target;
        REF heavenBox;
        REF hellBox;
        REF exitCutSequence;
        REF laptop;
        REF laptopAction;
        REF exitAction;
        REF door;
        u8 beforeObjective2Target[0x34 - 0x30];
        REF objective2Target;
        REF pyroController;
        REF atriumConfetti;
        REF panoramaConfetti;
        REF heavenEffects;
        REF hellEffects;
    } LevelVariables;
    typedef char check_level_variables[(sizeof(void *) != 4 || sizeof(LevelVariables) == 0x4C) ? 1 : -1];
    enum { ALL_TARGETS_KILLED = 0xF };
    LevelVariables *variables = pSS->m_pScriptVariables;
    const REF *killed = pData;

    if (*killed == variables->objective4Target) {
        variables->flags.bits.objective4TargetKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(4);
    } else if (*killed == variables->objective2Target) {
        variables->flags.bits.objective2TargetKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(2);
    } else if (*killed == variables->objective1Target) {
        variables->flags.bits.objective1TargetKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(1);
    } else if (*killed == variables->objective5Target) {
        variables->flags.bits.objective5TargetKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(5);
    }
    if ((variables->flags.mask & ALL_TARGETS_KILLED) == ALL_TARGETS_KILLED) {
        SF.SendCommand(variables->exitAction, MSG_actionshow, NULL, pSS->m_rThis);
    }
}

void M11_M11_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendCommand(((M11_M11_Levelcontrol_Variables *)pSS->m_pScriptVariables)->areaDoor, MSG_dooropen, NULL, pSS->m_rThis);
}

void M11_M11_Levelcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendCommand(((M11_M11_Levelcontrol_Variables *)pSS->m_pScriptVariables)->areaDoor, MSG_doorclose, NULL, pSS->m_rThis);
}

void M11_M11_Levelcontrol_on_evm11_confettiatriumenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 activate : 1;
        u8 : 7;
        u8 beforeList[3];
        REF confetti;
        s16 listIndex;
        u8 beforeEffect[2];
        REF effect;
        REF currentList;
    } ConfettiArguments;
    typedef char check_confetti_frame_size[(sizeof(void *) != 4 || sizeof(ConfettiArguments) == 0x28) ? 1 : -1];

    const M11_M11_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    volatile M11_M11_Levelcontrol_SetConfettiActive_Frame *arguments = SF.Alloc(sizeof(ConfettiArguments));
    if (arguments == NULL) {
        ZDebugBreak();
    }
    arguments->confetti = variables->atriumConfetti;
    arguments->activate = 1;
    __ob_rt_call(pSS, (LocalVarEntry *)arguments, 16, &M11_M11_Levelcontrol_SetConfettiActive_fc);
    SF.Free((void *)arguments);
}
void M11_M11_Levelcontrol_on_evm11_confettiatriumexit(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Levelcontrol_SetConfettiActive_Frame *callFrame;
    M11_M11_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Levelcontrol_SetConfettiActive_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M11_M11_Levelcontrol_SetConfettiActive_Frame *)callFrame)->confetti = pScriptVariables->atriumConfetti;
    *(volatile u8 *)&callFrame->frameFlags = *(volatile u8 *)&callFrame->frameFlags & 0xFE;
    __ob_rt_call(pSS, &callFrame->header, 0x11, &M11_M11_Levelcontrol_SetConfettiActive_fc);
    SF.Free(callFrame);
}

void M11_M11_Levelcontrol_on_evm11_confettipanoramaenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 activate : 1;
        u8 : 7;
        u8 beforeList[3];
        REF confetti;
        s16 listIndex;
        u8 beforeEffect[2];
        REF effect;
        REF currentList;
    } ConfettiArguments;
    typedef char check_confetti_frame_size[(sizeof(void *) != 4 || sizeof(ConfettiArguments) == 0x28) ? 1 : -1];

    const M11_M11_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    volatile M11_M11_Levelcontrol_SetConfettiActive_Frame *arguments = SF.Alloc(sizeof(ConfettiArguments));
    if (arguments == NULL) {
        ZDebugBreak();
    }
    arguments->confetti = variables->panoramaConfetti;
    arguments->activate = 1;
    __ob_rt_call(pSS, (LocalVarEntry *)arguments, 14, &M11_M11_Levelcontrol_SetConfettiActive_fc);
    SF.Free((void *)arguments);
}
void M11_M11_Levelcontrol_on_evm11_confettipanoramaexit(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Levelcontrol_SetConfettiActive_Frame *callFrame;
    M11_M11_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Levelcontrol_SetConfettiActive_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M11_M11_Levelcontrol_SetConfettiActive_Frame *)callFrame)->confetti = pScriptVariables->panoramaConfetti;
    *(volatile u8 *)&callFrame->frameFlags = *(volatile u8 *)&callFrame->frameFlags & 0xFE;
    __ob_rt_call(pSS, &callFrame->header, 0xF, &M11_M11_Levelcontrol_SetConfettiActive_fc);
    SF.Free(callFrame);
}

typedef union {
    M11_M11_Levelcontrol_SendEventToActorsInBox_Frame M11_M11_Levelcontrol_SendEventToActorsInBox;
    M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_Frame M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive;
} M11_M11_Levelcontrol_on_evm11_enterheaven_Children;

void M11_M11_Levelcontrol_on_evm11_enterheaven(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 on : 1;
        u8 : 7;
        u8 beforeTarget[3];
        REF target;
        u8 calleeLocals[0x24 - 0x1C];
    } SwitchArguments;
    typedef char check_switch_arguments[(sizeof(void *) != 4 || sizeof(SwitchArguments) == 0x24) ? 1 : -1];
    typedef struct { s8 active; } PyroEffectsMessage;
    const M11_M11_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    volatile SwitchArguments *arguments = SF.Alloc(sizeof(M11_M11_Levelcontrol_on_evm11_enterheaven_Children));
    PyroEffectsMessage toPyroController;
    PyroEffectsMessage toObjective2Target;

    if (arguments == NULL) {
        ZDebugBreak();
    }
    {
        volatile M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *vargs = (volatile M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *)arguments;
        vargs->target = variables->heavenBox;
        vargs->on = 1;
    }
    __ob_rt_call(pSS, (LocalVarEntry *)arguments, 8, &M11_M11_Levelcontrol_SendEventToActorsInBox_fc);
    ((volatile M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_Frame *)arguments)->on = 1;
    __ob_rt_call(pSS, (LocalVarEntry *)arguments, 9, &M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_fc);
    toPyroController.active = 0;
    SF.SendScriptCommand(variables->pyroController, MSG_ev_m11pyroeffectsactive, &toPyroController, pSS->m_rThis);
    toObjective2Target.active = 0;
    SF.SendScriptCommand(variables->objective2Target, MSG_ev_m11pyroeffectsactive, &toObjective2Target, pSS->m_rThis);
    ScriptImports.M11Levelcontrol__Disablecrowdframeupdate(1);
    SF.Free((void *)arguments);
}

typedef union {
    M11_M11_Levelcontrol_SendEventToActorsInBox_Frame M11_M11_Levelcontrol_SendEventToActorsInBox;
    M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_Frame M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive;
} M11_M11_Levelcontrol_on_evm11_enterhell_Children;

void M11_M11_Levelcontrol_on_evm11_enterhell(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 on : 1;
        u8 : 7;
        u8 beforeTarget[3];
        REF target;
        u8 calleeLocals[0x24 - 0x1C];
    } SwitchArguments;
    typedef char check_switch_arguments[(sizeof(void *) != 4 || sizeof(SwitchArguments) == 0x24) ? 1 : -1];
    typedef struct { s8 active; } PyroEffectsMessage;
    const M11_M11_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    volatile SwitchArguments *arguments = SF.Alloc(sizeof(M11_M11_Levelcontrol_on_evm11_enterhell_Children));
    PyroEffectsMessage toPyroController;
    PyroEffectsMessage toObjective2Target;

    if (arguments == NULL) {
        ZDebugBreak();
    }
    {
        volatile M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *vargs = (volatile M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *)arguments;
        vargs->target = variables->hellBox;
        vargs->on = 1;
    }
    __ob_rt_call(pSS, (LocalVarEntry *)arguments, 11, &M11_M11_Levelcontrol_SendEventToActorsInBox_fc);
    ((volatile M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_Frame *)arguments)->on = 0;
    __ob_rt_call(pSS, (LocalVarEntry *)arguments, 12, &M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive_fc);
    toPyroController.active = 1;
    SF.SendScriptCommand(variables->pyroController, MSG_ev_m11pyroeffectsactive, &toPyroController, pSS->m_rThis);
    toObjective2Target.active = 1;
    SF.SendScriptCommand(variables->objective2Target, MSG_ev_m11pyroeffectsactive, &toObjective2Target, pSS->m_rThis);
    ScriptImports.M11Levelcontrol__Disablecrowdframeupdate(0);
    SF.Free((void *)arguments);
}

void M11_M11_Levelcontrol_on_evm11_exitboxenter(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 messageData;
    M11_M11_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Silevelcontrol__Remove_Existing_Eventcam();
    messageData = 0;
    SF.SendCommand(pScriptVariables->cutSceneTarget, MSG_cutsequence_startscene2, &messageData, pSS->m_rThis);
}

void M11_M11_Levelcontrol_on_evm11_karaokeonnow(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm11_karaokeonnow_Payload *payload = pData;
    M11_M11_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->karaokeOn = payload->karaokeOn;
}

void M11_M11_Levelcontrol_on_evm11_leaveheaven(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *callFrame;
    M11_M11_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Levelcontrol_SendEventToActorsInBox_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *)callFrame)->target = pScriptVariables->heavenBox;
    *(volatile u8 *)&callFrame->frameFlags = *(volatile u8 *)&callFrame->frameFlags & 0xFE;
    __ob_rt_call(pSS, &callFrame->header, 0xA, &M11_M11_Levelcontrol_SendEventToActorsInBox_fc);
    SF.Free(callFrame);
}

void M11_M11_Levelcontrol_on_evm11_leavehell(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *callFrame;
    M11_M11_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Levelcontrol_SendEventToActorsInBox_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M11_M11_Levelcontrol_SendEventToActorsInBox_Frame *)callFrame)->target = pScriptVariables->hellBox;
    *(volatile u8 *)&callFrame->frameFlags = *(volatile u8 *)&callFrame->frameFlags & 0xFE;
    __ob_rt_call(pSS, &callFrame->header, 0xD, &M11_M11_Levelcontrol_SendEventToActorsInBox_fc);
    SF.Free(callFrame);
}

void M11_M11_Levelcontrol_on_evm11_pyroshowonnow(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm11_pyroshowonnow_Payload *payload = pData;
    M11_M11_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pyroShowOn = payload->pyroShowOn;
}

void M11_M11_Levelcontrol_on_m11_checklaptop(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Silevelcontrol__Unhideobjective(4);
    ScriptImports.Silevelcontrol__Unhideobjective(5);
    ScriptImports.Zhm3Actor__Changemapiconandcharactertype(pScriptVariables->objective4Target, eCharacterType_Target, 0);
    ScriptImports.Zhm3Actor__Changemapiconandcharactertype(pScriptVariables->objective5Target, eCharacterType_Target, 0);
    ScriptImports.Silevelcontrol__Completeobjective(3);
    SF.SendCommand(pScriptVariables->computerAction, MSG_actionhide, NULL, pSS->m_rThis);
    ScriptImports.M11Levelcontrol__Usecomputer(pScriptVariables->computer, 1);
}

void M11_M11_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_characterkilled:
        M11_M11_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M11_M11_Levelcontrol_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M11_M11_Levelcontrol_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_evm11_enterheaven:
        M11_M11_Levelcontrol_on_evm11_enterheaven(pSS, msg, pData);
        return;
    case MSG_evm11_enterhell:
        M11_M11_Levelcontrol_on_evm11_enterhell(pSS, msg, pData);
        return;
    case MSG_evm11_leaveheaven:
        M11_M11_Levelcontrol_on_evm11_leaveheaven(pSS, msg, pData);
        return;
    case MSG_m11_checklaptop:
        M11_M11_Levelcontrol_on_m11_checklaptop(pSS, msg, pData);
        return;
    case MSG_evm11_exitboxenter:
        M11_M11_Levelcontrol_on_evm11_exitboxenter(pSS, msg, pData);
        return;
    case MSG_evm11_confettipanoramaexit:
        M11_M11_Levelcontrol_on_evm11_confettipanoramaexit(pSS, msg, pData);
        return;
    case MSG_evm11_confettipanoramaenter:
        M11_M11_Levelcontrol_on_evm11_confettipanoramaenter(pSS, msg, pData);
        return;
    case MSG_evm11_confettiatriumexit:
        M11_M11_Levelcontrol_on_evm11_confettiatriumexit(pSS, msg, pData);
        return;
    case MSG_evm11_karaokeonnow:
        M11_M11_Levelcontrol_on_evm11_karaokeonnow(pSS, msg, pData);
        return;
    case MSG_evm11_pyroshowonnow:
        M11_M11_Levelcontrol_on_evm11_pyroshowonnow(pSS, msg, pData);
        return;
    case MSG_evm11_confettiatriumenter:
        M11_M11_Levelcontrol_on_evm11_confettiatriumenter(pSS, msg, pData);
        return;
    case MSG_evm11_leavehell:
        M11_M11_Levelcontrol_on_evm11_leavehell(pSS, msg, pData);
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

f32 M11_M11_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Levelcontrol_LevelActiveState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M11_M11_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M11_M11_Levelcontrol_Initialize(void) {
}

f32 M11_M11_Levelcontrol_SetHeavenAndHellEffectsActive(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 on : 1;
        u8 : 7;
        u8 beforeIndex[3];
        s16 listIndex;
        u8 beforeEffect[2];
        REF effect;
    } EffectListFrame;
    typedef char check_effect_list_frame[(sizeof(void *) != 4 || sizeof(EffectListFrame) == 0x20) ? 1 : -1];
    volatile EffectListFrame *pFrame = (volatile EffectListFrame *)__ob_rt_frame(pSS);
    const M11_M11_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->listIndex = 0;
        for (;;) {
        case 2:
        case 6:
            if (pFrame->listIndex >= ScriptImports.Zlist__Getcount(variables->heavenEffects)) {
                break;
            }
            pFrame->effect = ScriptImports.Zlist__Getref(variables->heavenEffects, pFrame->listIndex);
            if (pFrame->on) {
                SF.SendCommand(pFrame->effect, MSG_activate, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
            } else {
                SF.SendCommand(pFrame->effect, MSG_deactivate, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            }
        case 3:
        case 4:
        case 5:
            pFrame->listIndex++;
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        }
    case 7:
        pFrame->listIndex = 0;
        for (;;) {
        case 8:
        case 12:
            if (pFrame->listIndex >= ScriptImports.Zlist__Getcount(variables->hellEffects)) {
                return __ob_rt_return(pSS);
            }
            pFrame->effect = ScriptImports.Zlist__Getref(variables->hellEffects, pFrame->listIndex);
            if (pFrame->on) {
                SF.SendCommand(pFrame->effect, MSG_deactivate, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 9)) {
                    return 0.0f;
                }
            } else {
                SF.SendCommand(pFrame->effect, MSG_activate, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 10)) {
                    return 0.0f;
                }
            }
        case 9:
        case 10:
        case 11:
            pFrame->listIndex++;
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        }
    case 13:
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
