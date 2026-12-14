#include "openblood/decompiled.h"
#include "M09_M09_Levelcontrol.h"
#include "payloads.h"
#include "module-support.h"


typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M09_M09_Levelcontrol_EndWedding_Frame;
typedef char check_m09_m09_levelcontrol_endwedding_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Levelcontrol_EndWedding_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 suit;
} M09_M09_Levelcontrol_IsSuitInSuitList_Frame;
typedef char check_m09_m09_levelcontrol_issuitinsuitlist_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Levelcontrol_IsSuitInSuitList_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    s32 suit;
} M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame;
typedef char check_m09_m09_levelcontrol_issuitthewatchedsuit_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF targetActor;
    ZMSG message;
    u8 unknown1A[2];
    void *messageData;
    s32 stepPayload;
} M09_M09_Levelcontrol_WeddingCeremonyState_run_Frame;
typedef char check_m09_m09_levelcontrol_weddingceremonystate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Levelcontrol_WeddingCeremonyState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    s32 suit;
} M09_M09_Levelcontrol_IsSuitMatching_Frame;
typedef char check_m09_m09_levelcontrol_issuitmatching_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Levelcontrol_IsSuitMatching_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 suit;
} M09_M09_Levelcontrol_IsSuitInSecondList_Frame;
typedef char check_m09_m09_levelcontrol_issuitinsecondlist_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Levelcontrol_IsSuitInSecondList_Frame) == 0x1c) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
extern const FUNCTIONCONTROLLER M09_AbortWeddingCeremony_fc;
extern const STATECONTROLLER M09_M09_Weddingbellscript_EndWeddingState;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M09_M09_Levelcontrol_ShowCeremonyActionWhenReady_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_StartCeremonyWhenReady_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_ShowBothActionsWhenReady_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_WaitForWeddingTimeoutState_run_fc;
const STATECONTROLLER M09_M09_Levelcontrol_WaitForWeddingTimeoutState;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_IsSuitInSuitList_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_IsSuitMatching_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_IsSuitTheWatchedSuit_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_IsSuitInSecondList_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_BlackWidowKilledState_run_fc;
const STATECONTROLLER M09_M09_Levelcontrol_BlackWidowKilledState;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_AbortWeddingViaBell_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_root_run_fc;
const STATECONTROLLER M09_M09_Levelcontrol_root;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_WeddingCeremonyState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_WeddingCeremonyState_run_fc;
const STATECONTROLLER M09_M09_Levelcontrol_WeddingCeremonyState;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_WeddingByHitmanState_run_fc;
const STATECONTROLLER M09_M09_Levelcontrol_WeddingByHitmanState;
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_EndWedding_fc;
f32 M09_M09_Levelcontrol_ShowCeremonyActionWhenReady(ScriptState *pSS);
f32 M09_M09_Levelcontrol_StartCeremonyWhenReady(ScriptState *pSS);
f32 M09_M09_Levelcontrol_ShowBothActionsWhenReady(ScriptState *pSS);
f32 M09_M09_Levelcontrol_root_enter(ScriptState *pSS);
void M09_M09_Levelcontrol_Imports(ScriptState *pSS);
f32 M09_M09_Levelcontrol_WaitForWeddingTimeoutState_run(ScriptState *pSS);
f32 M09_M09_Levelcontrol_IsSuitInSuitList(ScriptState *pSS);
f32 M09_M09_Levelcontrol_IsSuitMatching(ScriptState *pSS);
f32 M09_M09_Levelcontrol_IsSuitTheWatchedSuit(ScriptState *pSS);
f32 M09_M09_Levelcontrol_IsSuitInSecondList(ScriptState *pSS);
void M09_M09_Levelcontrol_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_cutend(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_m09_blackwiddowarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_m09_crapganggroomarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_m09_exithmboat(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_m09_exitpriestboat(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_on_m09_priestarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_BlackWidowKilledState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_BlackWidowKilledState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Levelcontrol_BlackWidowKilledState_run(ScriptState *pSS);
f32 M09_M09_Levelcontrol_AbortWeddingViaBell(ScriptState *pSS);
void M09_M09_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Levelcontrol_root_run(ScriptState *pSS);
void M09_M09_Levelcontrol_StaticImports(ScriptState *pSS);
void M09_M09_Levelcontrol_Initialize(void);
void M09_M09_Levelcontrol_UnpackResources(ScriptState *pSS);
void M09_M09_Levelcontrol_UnpackStaticResources(ScriptState *pSS);
f32 M09_M09_Levelcontrol_WeddingCeremonyState_enter(ScriptState *pSS);
void M09_M09_Levelcontrol_WeddingCeremonyState_on_m09_speechdone(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Levelcontrol_WeddingCeremonyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Levelcontrol_WeddingCeremonyState_run(ScriptState *pSS);
f32 M09_M09_Levelcontrol_WeddingByHitmanState_run(ScriptState *pSS);
f32 M09_M09_Levelcontrol_EndWedding(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Levelcontrol_functions[] = {
    &M09_M09_Levelcontrol_IsSuitMatching_fc,
    &M09_M09_Levelcontrol_IsSuitInSecondList_fc,
    &M09_M09_Levelcontrol_StartCeremonyWhenReady_fc,
    &M09_M09_Levelcontrol_ShowBothActionsWhenReady_fc,
};
static const STATECONTROLLER *const M09_M09_Levelcontrol_virtual_states[] = { &M09_M09_Levelcontrol_WeddingCeremonyState, &M09_M09_Levelcontrol_BlackWidowKilledState };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_ShowCeremonyActionWhenReady_fc = { M09_M09_Levelcontrol_ShowCeremonyActionWhenReady, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_StartCeremonyWhenReady_fc = { M09_M09_Levelcontrol_StartCeremonyWhenReady, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_ShowBothActionsWhenReady_fc = { M09_M09_Levelcontrol_ShowBothActionsWhenReady, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_root_enter_fc = { M09_M09_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_WaitForWeddingTimeoutState_run_fc = { M09_M09_Levelcontrol_WaitForWeddingTimeoutState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_IsSuitInSuitList_fc = { M09_M09_Levelcontrol_IsSuitInSuitList, sizeof(M09_M09_Levelcontrol_IsSuitInSuitList_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_IsSuitMatching_fc = { M09_M09_Levelcontrol_IsSuitMatching, sizeof(M09_M09_Levelcontrol_IsSuitMatching_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_IsSuitTheWatchedSuit_fc = { M09_M09_Levelcontrol_IsSuitTheWatchedSuit, sizeof(M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_IsSuitInSecondList_fc = { M09_M09_Levelcontrol_IsSuitInSecondList, sizeof(M09_M09_Levelcontrol_IsSuitInSecondList_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_BlackWidowKilledState_run_fc = { M09_M09_Levelcontrol_BlackWidowKilledState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_AbortWeddingViaBell_fc = { M09_M09_Levelcontrol_AbortWeddingViaBell, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_root_run_fc = { M09_M09_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_WeddingCeremonyState_enter_fc = { M09_M09_Levelcontrol_WeddingCeremonyState_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Levelcontrol_WeddingCeremonyState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Levelcontrol_WeddingCeremonyState_run_Frame, message), SC_MEMBER_END(M09_M09_Levelcontrol_WeddingCeremonyState_run_Frame, messageData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_WeddingCeremonyState_run_fc = { M09_M09_Levelcontrol_WeddingCeremonyState_run, sizeof(M09_M09_Levelcontrol_WeddingCeremonyState_run_Frame), SC_LOCALS_SIZE(M09_M09_Levelcontrol_WeddingCeremonyState_run_Frame, targetActor), M09_M09_Levelcontrol_WeddingCeremonyState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_WeddingByHitmanState_run_fc = { M09_M09_Levelcontrol_WeddingByHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Levelcontrol_EndWedding_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Levelcontrol_EndWedding_Frame, event), SC_MEMBER_END(M09_M09_Levelcontrol_EndWedding_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Levelcontrol_EndWedding_fc = { M09_M09_Levelcontrol_EndWedding, sizeof(M09_M09_Levelcontrol_EndWedding_Frame), SC_LOCALS_SIZE(M09_M09_Levelcontrol_EndWedding_Frame, event), M09_M09_Levelcontrol_EndWedding_fc_strings };
const STATECONTROLLER M09_M09_Levelcontrol_root = { &M09_M09_Levelcontrol_root_run_fc, &M09_M09_Levelcontrol_root_enter_fc, 0, 0, M09_M09_Levelcontrol_functions, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M09_M09_Levelcontrol_WaitForWeddingTimeoutState = { &M09_M09_Levelcontrol_WaitForWeddingTimeoutState_run_fc, 0, 0, 0, M09_M09_Levelcontrol_functions, 2, 2, &M09_M09_Levelcontrol_root, 0 };
const STATECONTROLLER M09_M09_Levelcontrol_BlackWidowKilledState = { &M09_M09_Levelcontrol_BlackWidowKilledState_run_fc, 0, 0, M09_M09_Levelcontrol_BlackWidowKilledState_messages, M09_M09_Levelcontrol_functions, 2, 2, &M09_M09_Levelcontrol_root, 0 };
const STATECONTROLLER M09_M09_Levelcontrol_WeddingCeremonyState = { &M09_M09_Levelcontrol_WeddingCeremonyState_run_fc, &M09_M09_Levelcontrol_WeddingCeremonyState_enter_fc, 0, M09_M09_Levelcontrol_WeddingCeremonyState_messages, M09_M09_Levelcontrol_functions, 2, 2, &M09_M09_Levelcontrol_root, 0 };
const STATECONTROLLER M09_M09_Levelcontrol_WeddingByHitmanState = { &M09_M09_Levelcontrol_WeddingByHitmanState_run_fc, 0, 0, 0, M09_M09_Levelcontrol_functions, 2, 2, &M09_M09_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M09_M09_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Levelcontrol = {
    "M09_M09_Levelcontrol",
    sizeof(M09_M09_Levelcontrol_Variables),
    0x0,
    &M09_M09_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    M09_M09_Levelcontrol_virtual_states,
    M09_M09_Levelcontrol_ProcessMessage,
    M09_M09_Levelcontrol_Initialize,
    M09_M09_Levelcontrol_statics,
    M09_M09_Levelcontrol_Imports,
    M09_M09_Levelcontrol_StaticImports,
    M09_M09_Levelcontrol_UnpackResources,
    M09_M09_Levelcontrol_UnpackStaticResources,
    M09_M09_Levelcontrol_properties
};

f32 M09_M09_Levelcontrol_ShowCeremonyActionWhenReady(ScriptState *pSS) {
    struct LevelControlVars {
        u8 pad_00[4];
        ScriptFlagWord flags;
        u8 pad_08[0x24];
        REF ceremonyAction;
    };
    typedef char check_lc_d9c0_layout[(sizeof(void *) != 4 ||
                                          sizeof(struct LevelControlVars) == 0x30)
            ? 1
            : -1];
    enum { CeremonyReadyMask = 0x4453,
        CeremonyReadyValue = 0x453 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Levelcontrol_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((vars->listeners & CeremonyReadyMask) == CeremonyReadyValue) {
            SF.SendCommand(vars->ceremonyAction, MSG_actionshow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            break;
        } else {
            SF.SendCommand(vars->ceremonyAction, MSG_actionhide, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
            break;
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Levelcontrol_StartCeremonyWhenReady(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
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
        if ((pScriptVariables->listeners & 0x5003) == 0x1003) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Levelcontrol_WeddingCeremonyState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Levelcontrol_ShowBothActionsWhenReady(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((pScriptVariables->listeners & 0x8004) == 0x8004) {
            SF.SendCommand(pScriptVariables->firstActionTarget, MSG_actionshow, NULL, pSS->m_rThis);
            if (!__ob_rt_check_timeout(pSS, 2)) {
            case 2:
                SF.SendCommand(pScriptVariables->secondActionTarget, MSG_actionshow, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
                return __ob_rt_return(pSS);
            }
            return 0.0f;
        }
        return __ob_rt_return(pSS);
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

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
        pScriptVariables->weddingBellScript = 0;
        pScriptVariables->hitman = 0;
        pScriptVariables->unknown54 = 0;
        pScriptVariables->weddingStarted = 0;
        pScriptVariables->flag4_5 = 0;
        pScriptVariables->flag4_4 = 0;
        pScriptVariables->weddingTimeoutElapsed = 0;
        pScriptVariables->cutSceneEnded = 0;
        pScriptVariables->insideOtherArea = 0;
        pScriptVariables->wearingMatchingSuit = 1;
        pScriptVariables->wearingWatchedSuit = 0;
        pScriptVariables->wearingSuitInSecondList = 0;
        pScriptVariables->wearingSuitInList = 0;
        pScriptVariables->firstTargetKilled = 0;
        pScriptVariables->secondTargetKilled = 0;
        pScriptVariables->insideActionArea = 0;
        pScriptVariables->crapgangGroomArrived = 0;
        pScriptVariables->blackWidowArrived = 0;
        pScriptVariables->priestArrived = 0;
        pScriptVariables->ceremonyStep = 0;
        SF.SendCommand(pScriptVariables->firstActionTarget, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
            SF.SendCommand(pScriptVariables->secondActionTarget, MSG_actionhide, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->firstTarget, 1);
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->secondTarget, 2);
            pScriptVariables->weddingBellScript = SF.FindScriptStateByRef(pScriptVariables->weddingBellScriptRef, "m09.m09_weddingbellscript");
            pScriptVariables->hitman = ScriptImports.Silevelcontrol__Gethitman();
            pScriptVariables->time = (s32)ScriptImports.Engine__Gettime();
            ScriptImports.Silevelcontrol__Completeobjectivenotickoffmark(3);
            break;
        }
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Levelcontrol_Imports(ScriptState *pSS) {
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->firstActionTarget, sizeof(pScriptVariables->firstActionTarget));
    SF.Input(&pScriptVariables->secondActionTarget, sizeof(pScriptVariables->secondActionTarget));
    SF.Input(&pScriptVariables->importedRef5C, sizeof(pScriptVariables->importedRef5C));
    SF.Input(&pScriptVariables->firstTarget, sizeof(pScriptVariables->firstTarget));
    SF.Input(&pScriptVariables->secondTarget, sizeof(pScriptVariables->secondTarget));
    SF.Input(&pScriptVariables->weddingTarget, sizeof(pScriptVariables->weddingTarget));
    SF.Input(&pScriptVariables->secondWeddingTarget, sizeof(pScriptVariables->secondWeddingTarget));
    SF.Input(&pScriptVariables->actionArea, sizeof(pScriptVariables->actionArea));
    SF.Input(&pScriptVariables->ceremonyAction, sizeof(pScriptVariables->ceremonyAction));
    SF.Input(&pScriptVariables->weddingBellScriptRef, sizeof(pScriptVariables->weddingBellScriptRef));
    SF.Input(&pScriptVariables->watchedSuit, sizeof(pScriptVariables->watchedSuit));
    SF.Input(&pScriptVariables->importedRef34, sizeof(pScriptVariables->importedRef34));
    SF.Input(&pScriptVariables->importedRef48, sizeof(pScriptVariables->importedRef48));
    SF.Input(&pScriptVariables->importedRef10, sizeof(pScriptVariables->importedRef10));
    SF.Input(&pScriptVariables->suitToMatch, sizeof(pScriptVariables->suitToMatch));
    SF.Input(&pScriptVariables->cutSequence, sizeof(pScriptVariables->cutSequence));
    SF.Input(&pScriptVariables->secondSuitList, sizeof(pScriptVariables->secondSuitList));
    SF.Input(&pScriptVariables->suitList, sizeof(pScriptVariables->suitList));
    SF.Input(&pScriptVariables->importedRef4C, sizeof(pScriptVariables->importedRef4C));
}

f32 M09_M09_Levelcontrol_WaitForWeddingTimeoutState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 10.0f;
    case 2:
        if (360.0f < (ScriptImports.Engine__Gettime() - (f32)pScriptVariables->time)) {
            pScriptVariables->weddingTimeoutElapsed = 1;
            pFrame->m_lFunctionIndex = 3;
            return SC_SUSPEND;
        }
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

f32 M09_M09_Levelcontrol_IsSuitInSuitList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Levelcontrol_IsSuitInSuitList_Frame *frame;
    const volatile M09_M09_Levelcontrol_IsSuitInSuitList_Frame *vframe;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Levelcontrol_IsSuitInSuitList_Frame *)pFrame;
    vframe = (const volatile M09_M09_Levelcontrol_IsSuitInSuitList_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ScriptImports.Zlist__Contains(pScriptVariables->suitList, vframe->suit);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Levelcontrol_IsSuitMatching(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Levelcontrol_IsSuitMatching_Frame *frame;
    const volatile M09_M09_Levelcontrol_IsSuitMatching_Frame *vframe;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Levelcontrol_IsSuitMatching_Frame *)pFrame;
    vframe = (const volatile M09_M09_Levelcontrol_IsSuitMatching_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = vframe->suit == pScriptVariables->suitToMatch;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Levelcontrol_IsSuitTheWatchedSuit(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame *frame;
    const volatile M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame *vframe;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame *)pFrame;
    vframe = (const volatile M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = vframe->suit == pScriptVariables->watchedSuit;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Levelcontrol_IsSuitInSecondList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Levelcontrol_IsSuitInSecondList_Frame *frame;
    const volatile M09_M09_Levelcontrol_IsSuitInSecondList_Frame *vframe;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Levelcontrol_IsSuitInSecondList_Frame *)pFrame;
    vframe = (const volatile M09_M09_Levelcontrol_IsSuitInSecondList_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ScriptImports.Zlist__Contains(pScriptVariables->secondSuitList, vframe->suit);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Levelcontrol_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Levelcontrol_WeddingByHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Levelcontrol_on_characterkilled_Children;

void M09_M09_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_characterkilled_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 killedCharacter;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(M09_M09_Levelcontrol_on_characterkilled_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    killedCharacter = payload->character;
    if (killedCharacter == pScriptVariables->firstTarget) {
        pScriptVariables->firstTargetKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(1);
        __ob_rt_call(pSS, stateFrame, 0xB, &M09_M09_Levelcontrol_ShowBothActionsWhenReady_fc);
free_state_frame:
        SF.Free(stateFrame);
        return;
    }
    if (killedCharacter == pScriptVariables->secondTarget) {
        pScriptVariables->secondTargetKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(2);
        __ob_rt_call(pSS, stateFrame, 0xC, &M09_M09_Levelcontrol_ShowBothActionsWhenReady_fc);
        goto free_state_frame;
    }
    if (killedCharacter == pScriptVariables->weddingTarget) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Levelcontrol_BlackWidowKilledState;
        __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    }
    goto free_state_frame;
}

void M09_M09_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    const REF *area = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(LocalVarEntry));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (*area == variables->actionArea) {
        variables->insideActionArea = 1;
        __ob_rt_call(pSS, frame, 10, &M09_M09_Levelcontrol_ShowCeremonyActionWhenReady_fc);
    } else {
        variables->insideOtherArea = 1;
    }
    SF.Free(frame);
}

void M09_M09_Levelcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->actionArea) {
        pScriptVariables->insideActionArea = 0;
        SF.SendCommand(pScriptVariables->ceremonyAction, MSG_actionhide, NULL, pSS->m_rThis);
    } else {
        pScriptVariables->insideOtherArea = 0;
    }
}

void M09_M09_Levelcontrol_on_cutend(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->cutSceneEnded = 1;
}

typedef union {
    M09_M09_Levelcontrol_IsSuitInSecondList_Frame M09_M09_Levelcontrol_IsSuitInSecondList;
    M09_M09_Levelcontrol_IsSuitInSuitList_Frame M09_M09_Levelcontrol_IsSuitInSuitList;
    M09_M09_Levelcontrol_IsSuitMatching_Frame M09_M09_Levelcontrol_IsSuitMatching;
    M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame M09_M09_Levelcontrol_IsSuitTheWatchedSuit;
} M09_M09_Levelcontrol_on_hitmanchangeclothes_Children;

void M09_M09_Levelcontrol_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData) {
    volatile u8 callbackResult1;
    volatile u8 callbackResult2;
    volatile u8 callbackResult3;
    volatile u8 callbackResult4;
    LocalVarEntry *callFrame;
    u32 currenthitmansuit;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M09_M09_Levelcontrol_on_hitmanchangeclothes_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    currenthitmansuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
    ((M09_M09_Levelcontrol_IsSuitMatching_Frame *)callFrame)->suit = currenthitmansuit;
    __ob_rt_call(pSS, callFrame, 0x10, &M09_M09_Levelcontrol_IsSuitMatching_fc);
    callbackResult1 = ((u8)((M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame *)callFrame)->result);
    if (callbackResult1) {
        pScriptVariables->wearingMatchingSuit = 1;
    } else {
        pScriptVariables->wearingMatchingSuit = 0;
    }
    ((M09_M09_Levelcontrol_IsSuitTheWatchedSuit_Frame *)callFrame)->suit = currenthitmansuit;
    __ob_rt_call(pSS, callFrame, 0x11, &M09_M09_Levelcontrol_IsSuitTheWatchedSuit_fc);
    callbackResult2 = ((u8)((M09_M09_Levelcontrol_IsSuitInSecondList_Frame *)callFrame)->result);
    if (callbackResult2) {
        pScriptVariables->wearingWatchedSuit = 1;
    } else {
        pScriptVariables->wearingWatchedSuit = 0;
    }
    ((M09_M09_Levelcontrol_IsSuitInSecondList_Frame *)callFrame)->suit = currenthitmansuit;
    __ob_rt_call(pSS, callFrame, 0x12, &M09_M09_Levelcontrol_IsSuitInSecondList_fc);
    callbackResult3 = ((M09_M09_Levelcontrol_IsSuitInSuitList_Frame *)callFrame)->result;
    if (callbackResult3) {
        pScriptVariables->wearingSuitInSecondList = 1;
    } else {
        pScriptVariables->wearingSuitInSecondList = 0;
    }
    ((M09_M09_Levelcontrol_IsSuitInSuitList_Frame *)callFrame)->suit = currenthitmansuit;
    __ob_rt_call(pSS, callFrame, 0x13, &M09_M09_Levelcontrol_IsSuitInSuitList_fc);
    callbackResult4 = ((M09_M09_Levelcontrol_IsSuitInSuitList_Frame *)callFrame)->result;
    if (callbackResult4) {
        pScriptVariables->wearingSuitInList = 1;
    } else {
        pScriptVariables->wearingSuitInList = 0;
    }
    SF.Free(callFrame);
}

void M09_M09_Levelcontrol_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    struct LevelControlVars {
        u8 pad_00[4];
        ScriptFlagWord flags;
        u8 pad_08[8];
        REF groomActor;
        u8 pad_14[0x20];
        REF priestActor;
    };
    struct ActorAlertData {
        REF actor;
        s32 alertState;
    };
    typedef char check_lc_0ab18c_layout[(sizeof(void *) != 4 || (sizeof(struct LevelControlVars) == 0x38 && sizeof(struct ActorAlertData) == 0x8)) ? 1 : -1];

    struct LevelControlVars *vars = (struct LevelControlVars *)pSS->m_pScriptVariables;
    const struct ActorAlertData *alert = (const struct ActorAlertData *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(LocalVarEntry));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (alert->actor == vars->groomActor) {
        if (alert->alertState == 0) {
            vars->flags.bits.b5 = 1;
        } else {
            vars->flags.bits.b5 = 0;
        }
        __ob_rt_call(pSS, frame, 14, &M09_M09_Levelcontrol_ShowBothActionsWhenReady_fc);
    } else if (alert->actor == vars->priestActor) {
        if (alert->alertState == 0) {
            vars->flags.bits.b4 = 1;
        } else {
            vars->flags.bits.b4 = 0;
        }
        __ob_rt_call(pSS, frame, 15, &M09_M09_Levelcontrol_ShowCeremonyActionWhenReady_fc);
    }
    SF.Free(frame);
}

void M09_M09_Levelcontrol_on_m09_blackwiddowarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    s32 listeners2;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    listeners2 = pScriptVariables->listeners;
    if (!(listeners2 & 1)) {
        pScriptVariables->listeners = listeners2 | 1;
        __ob_rt_call(pSS, callFrame, 6, &M09_M09_Levelcontrol_StartCeremonyWhenReady_fc);
        __ob_rt_call(pSS, callFrame, 7, &M09_M09_Levelcontrol_ShowCeremonyActionWhenReady_fc);
    }
    SF.Free(callFrame);
}

void M09_M09_Levelcontrol_on_m09_crapganggroomarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    s32 listeners2;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    listeners2 = pScriptVariables->listeners;
    if (!(listeners2 & 2)) {
        pScriptVariables->listeners = listeners2 | 2;
        __ob_rt_call(pSS, callFrame, 4, &M09_M09_Levelcontrol_StartCeremonyWhenReady_fc);
        __ob_rt_call(pSS, callFrame, 5, &M09_M09_Levelcontrol_ShowCeremonyActionWhenReady_fc);
    }
    SF.Free(callFrame);
}

void M09_M09_Levelcontrol_on_m09_exithmboat(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Silevelcontrol__Completeobjective(4);
    ScriptImports.Silevelcontrol__Missioncompleted();
}

void M09_M09_Levelcontrol_on_m09_exitpriestboat(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 self;

    if (((M09_M09_Levelcontrol_Variables *)pSS->m_pScriptVariables)->listeners & 0x20) {
        ScriptImports.Silevelcontrol__Completeobjective(4);
        ScriptImports.Silevelcontrol__Missioncompleted();
    } else {
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_m09_displayboatkeyhint, NULL, self);
    }
}

void M09_M09_Levelcontrol_on_m09_priestarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    s32 listeners2;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    listeners2 = pScriptVariables->listeners;
    if (!(listeners2 & 0x1000)) {
        pScriptVariables->listeners = listeners2 | 0x1000;
        __ob_rt_call(pSS, callFrame, 8, &M09_M09_Levelcontrol_StartCeremonyWhenReady_fc);
        __ob_rt_call(pSS, callFrame, 9, &M09_M09_Levelcontrol_ShowCeremonyActionWhenReady_fc);
    }
    SF.Free(callFrame);
}

void M09_M09_Levelcontrol_BlackWidowKilledState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Levelcontrol_BlackWidowKilledState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    M09_M09_Levelcontrol_BlackWidowKilledState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M09_M09_Levelcontrol_BlackWidowKilledState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Uncompleteobjective(3);
        pFrame->m_lFunctionIndex = 2;
        return 2.0f;
    case 2:
        ScriptImports.Silevelcontrol__Missionfailed("M09/MissionFailed/BlackWiddowDied");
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

f32 M09_M09_Levelcontrol_AbortWeddingViaBell(ScriptState *pSS) {
    struct LevelControlVars {
        u8 pad_00[0x50];
        REF weddingBell;
    };
    typedef char check_lc_daa0_layout[(sizeof(void *) != 4 ||
                                          sizeof(struct LevelControlVars) == 0x54)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct LevelControlVars *vars = (const struct LevelControlVars *)pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_AbortWeddingCeremony_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_AbortWeddingCeremony_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        return __ob_rt_alien_call(pSS, vars->weddingBell, pFrame, 2U, &M09_AbortWeddingCeremony_fc);
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_cutend:
        M09_M09_Levelcontrol_on_cutend(pSS, msg, pData);
        return;
    case MSG_hitmanchangeclothes:
        M09_M09_Levelcontrol_on_hitmanchangeclothes(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M09_M09_Levelcontrol_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_characterkilled:
        M09_M09_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_itemwatch:
        M09_M09_Levelcontrol_on_itemwatch(pSS, msg, pData);
        return;
    case MSG_m09_exithmboat:
        M09_M09_Levelcontrol_on_m09_exithmboat(pSS, msg, pData);
        return;
    case MSG_activate:
        M09_M09_Levelcontrol_on_activate(pSS, msg, pData);
        return;
    case MSG_m09_crapganggroomarrived:
        M09_M09_Levelcontrol_on_m09_crapganggroomarrived(pSS, msg, pData);
        return;
    case MSG_m09_priestarrived:
        M09_M09_Levelcontrol_on_m09_priestarrived(pSS, msg, pData);
        return;
    case MSG_m09_blackwiddowarrived:
        M09_M09_Levelcontrol_on_m09_blackwiddowarrived(pSS, msg, pData);
        return;
    case MSG_m09_exitpriestboat:
        M09_M09_Levelcontrol_on_m09_exitpriestboat(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M09_M09_Levelcontrol_on_checkinsideleave(pSS, msg, pData);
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

f32 M09_M09_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Levelcontrol_WaitForWeddingTimeoutState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M09_M09_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M09_M09_Levelcontrol_Initialize(void) {
}

void M09_M09_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}

f32 M09_M09_Levelcontrol_WeddingCeremonyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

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
        pScriptVariables->weddingStarted = 1;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Levelcontrol_ShowCeremonyActionWhenReady_fc);
        return SC_CONTINUE;
    case 2:
        if (pScriptVariables->ceremonyStep != 0) {
            break;
        }
        SF.SendCommand(pScriptVariables->secondWeddingTarget, MSG_m09_weddingbegin, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(pScriptVariables->firstTarget, MSG_m09_weddingbegin, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        SF.SendCommand(pScriptVariables->weddingTarget, MSG_m09_weddingbegin, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 5)) {
            break;
        }
        return 0.0f;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Levelcontrol_WeddingCeremonyState_on_m09_speechdone(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->ceremonyStep = (u8)pScriptVariables->ceremonyStep + 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Levelcontrol_WeddingCeremonyState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Levelcontrol_WeddingCeremonyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_speechdone:
        M09_M09_Levelcontrol_WeddingCeremonyState_on_m09_speechdone(pSS, msg, pData);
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

typedef union {
    M09_M09_Levelcontrol_EndWedding_Frame M09_M09_Levelcontrol_EndWedding;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Levelcontrol_WeddingCeremonyState_run_Children;

f32 M09_M09_Levelcontrol_WeddingCeremonyState_run(ScriptState *pSS) {
    struct LevelControlVars {
        u8 pad_00[6];
        s8 ceremonyStep;
        u8 pad_07;
        u8 pad_08[4];
        REF brideOrGroom;
        u8 pad_10[8];
        REF guestActor;
        u8 pad_1C[0x14];
        REF priestActor;
        u8 pad_34[0x14];
        REF kissTrigger;
        u8 pad_4C[4];
        REF weddingBell;
    };
    struct CeremonyStepFrame {
        LocalVarEntry header;
        volatile REF targetActor;
        volatile ZMSG message;
        u16 pad_1A;
        void *volatile messageData;
        volatile s32 stepPayload;
    };
    typedef char check_lc_s3_layout[(sizeof(void *) != 4 || (sizeof(struct LevelControlVars) == 0x54 && sizeof(struct CeremonyStepFrame) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct LevelControlVars *vars = (struct LevelControlVars *)pSS->m_pScriptVariables;
    struct CeremonyStepFrame *frame = (struct CeremonyStepFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Levelcontrol_WeddingCeremonyState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Levelcontrol_WeddingCeremonyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->ceremonyStep == 0) {
            vars->ceremonyStep++;
            pFrame->m_lFunctionIndex = 2;
            return 1.0f;
        }
    case 2:
        if (vars->ceremonyStep == 8) {
            SF.SendCommand(vars->kissTrigger, MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
            ScriptImports.Hm3Gui__Displaypipinfo("/M09/Info/KissingCouple");
            return __ob_rt_alien_call(pSS, vars->weddingBell, pFrame, 4U, &M09_M09_Levelcontrol_EndWedding_fc);
        case 4:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M09_M09_Levelcontrol_WaitForWeddingTimeoutState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 5:
            goto wait_after_kiss;
        } else {
            frame->targetActor = 0;
            switch (vars->ceremonyStep) {
            case 2:
            case 4:
                frame->targetActor = vars->brideOrGroom;
                break;
            case 6:
                frame->targetActor = vars->guestActor;
                break;
            case 1:
            case 3:
            case 5:
            case 7:
                frame->targetActor = vars->priestActor;
                break;
            }
            frame->stepPayload = vars->ceremonyStep;
            frame->messageData = (void *)&frame->stepPayload;
            SF.SendCommand(frame->targetActor, (frame->message = MSG_m09_ceremonyspeech, frame->message), frame->messageData, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            goto wait_after_step;
        }
wait_after_kiss:
wait_after_step:
        pFrame->m_lFunctionIndex = 7;
        return 10000.0f;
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

typedef union {
    M09_M09_Levelcontrol_EndWedding_Frame M09_M09_Levelcontrol_EndWedding;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Levelcontrol_WeddingByHitmanState_run_Children;

f32 M09_M09_Levelcontrol_WeddingByHitmanState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 callResult;
    s32 resume2;
    s32 listeners2;
    u32 self;
    M09_M09_Levelcontrol_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Levelcontrol_WeddingByHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Levelcontrol_WeddingByHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->weddingStarted = 1;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Levelcontrol_ShowCeremonyActionWhenReady_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendCommand(pScriptVariables->firstTarget, MSG_m09_weddingbeginbyhm, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(pScriptVariables->weddingTarget, MSG_m09_weddingbeginbyhm, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        self = pSS->m_rThis;
        messageData = self;
        SF.SendCommand(pScriptVariables->cutSequence, MSG_cutsequence_startscene, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
    case 6:
        listeners2 = pScriptVariables->listeners;
        if (!(listeners2 & 8) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 6;
            return SC_YIELD;
        }
        pScriptVariables->listeners = listeners2 & ~8;
        callResult = __ob_rt_alien_call(pSS, pScriptVariables->weddingBellScript, pFrame, 7U, &M09_M09_Levelcontrol_EndWedding_fc);
        return callResult;
        return 0.0f;
    case 7:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Levelcontrol_WaitForWeddingTimeoutState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M09_M09_Levelcontrol_EndWedding(ScriptState *pSS) {
    typedef struct {
        u32 bellRung : 1;
        REF listeners;
    } WeddingBellVariables;
    typedef char check_wedding_bell_variables[(sizeof(void *) != 4 || sizeof(WeddingBellVariables) == 0x8) ? 1 : -1];
    void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
        &ScriptImports.Zlist__Sendeventtolist_with_event;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const WeddingBellVariables *variables = pSS->m_pScriptVariables;
    M09_M09_Levelcontrol_EndWedding_Frame *frame = (M09_M09_Levelcontrol_EndWedding_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->event.pData = NULL;
        frame->event.zmsg = MSG_m09_weddingover;
        (*sendEventToList)(variables->listeners, frame->event);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Weddingbellscript_EndWeddingState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
