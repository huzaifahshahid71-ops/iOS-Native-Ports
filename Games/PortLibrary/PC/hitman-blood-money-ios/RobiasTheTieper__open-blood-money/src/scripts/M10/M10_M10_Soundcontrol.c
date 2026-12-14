#include "openblood/decompiled.h"

#define M10_M10_SOUNDCONTROL_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 elevatorA : 1; \
            u8 elevatorB : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 zone1State; \
    s32 zone2State; \
    REF boxA; \
    REF boxB; \
    REF boxC; \
    REF listener; \
    u32 levelControlScript; \
    REF objA; \
    u8 unknown24[12]; \
    REF objC; \
    REF objZone1; \
    REF objZone2;

typedef struct {
    M10_M10_SOUNDCONTROL_VARIABLES
} M10_M10_Soundcontrol_Variables;
typedef char check_m10_m10_soundcontrol_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Soundcontrol_Variables) == 0x3c) ? 1 : -1];

const FUNCTIONCONTROLLER M10_M10_Soundcontrol_ReportAfrikaanerInRoom_fc;
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_IdleState_run_fc;
const STATECONTROLLER M10_M10_Soundcontrol_IdleState;
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_root_run_fc;
const STATECONTROLLER M10_M10_Soundcontrol_root;
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_ReportScientistInRoom_fc;
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_ReportSuitcaseDiamonds_fc;
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_ReportSuitcaseDna_fc;
f32 M10_M10_Soundcontrol_ReportAfrikaanerInRoom(ScriptState *pSS);
f32 M10_M10_Soundcontrol_root_enter(ScriptState *pSS);
void M10_M10_Soundcontrol_Imports(ScriptState *pSS);
f32 M10_M10_Soundcontrol_IdleState_run(ScriptState *pSS);
void M10_M10_Soundcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Soundcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Soundcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Soundcontrol_root_run(ScriptState *pSS);
void M10_M10_Soundcontrol_StaticImports(ScriptState *pSS);
void M10_M10_Soundcontrol_Initialize(void);
f32 M10_M10_Soundcontrol_ReportScientistInRoom(ScriptState *pSS);
f32 M10_M10_Soundcontrol_ReportSuitcaseDiamonds(ScriptState *pSS);
f32 M10_M10_Soundcontrol_ReportSuitcaseDna(ScriptState *pSS);
void M10_M10_Soundcontrol_UnpackResources(ScriptState *pSS);
void M10_M10_Soundcontrol_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Soundcontrol_ReportAfrikaanerInRoom_fc = { M10_M10_Soundcontrol_ReportAfrikaanerInRoom, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_root_enter_fc = { M10_M10_Soundcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_IdleState_run_fc = { M10_M10_Soundcontrol_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_root_run_fc = { M10_M10_Soundcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_ReportScientistInRoom_fc = { M10_M10_Soundcontrol_ReportScientistInRoom, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_ReportSuitcaseDiamonds_fc = { M10_M10_Soundcontrol_ReportSuitcaseDiamonds, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Soundcontrol_ReportSuitcaseDna_fc = { M10_M10_Soundcontrol_ReportSuitcaseDna, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M10_M10_Soundcontrol_root = { &M10_M10_Soundcontrol_root_run_fc, &M10_M10_Soundcontrol_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M10_M10_Soundcontrol_IdleState = { &M10_M10_Soundcontrol_IdleState_run_fc, 0, 0, 0, 0, 2, 1, &M10_M10_Soundcontrol_root, 0 };
static const SCRIPTIMPORT M10_M10_Soundcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Soundcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Soundcontrol = {
    "M10_M10_Soundcontrol",
    sizeof(M10_M10_Soundcontrol_Variables),
    0x0,
    &M10_M10_Soundcontrol_root,
    0,
    0,
    M10_M10_Soundcontrol_ProcessMessage,
    M10_M10_Soundcontrol_Initialize,
    M10_M10_Soundcontrol_statics,
    M10_M10_Soundcontrol_Imports,
    M10_M10_Soundcontrol_StaticImports,
    M10_M10_Soundcontrol_UnpackResources,
    M10_M10_Soundcontrol_UnpackStaticResources,
    M10_M10_Soundcontrol_properties
};

f32 M10_M10_Soundcontrol_ReportAfrikaanerInRoom(ScriptState *pSS) {
    enum { AfrikaanerInRoom = 1,
        ScientistInRoom = 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Soundcontrol_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags & AfrikaanerInRoom) {
            s8 inRoom = 1;
            SF.SendCommand(variables->listener, MSG_m10_afrikaanerinroom, &inRoom, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        } else {
            s8 inRoom = 0;
            SF.SendCommand(variables->listener, MSG_m10_afrikaanerinroom, &inRoom, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 2:
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Soundcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 levelcontrol;
    M10_M10_Soundcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->zone2State = 1;
        pScriptVariables->listener = 0;
        pScriptVariables->levelControlScript = 0;
        pScriptVariables->zone1State = 0;
        pScriptVariables->elevatorA = 0;
        pScriptVariables->elevatorB = 0;
        levelcontrol = ScriptImports.Silevelcontrol__Getlevelcontrol();
        pScriptVariables->listener = levelcontrol;
        pScriptVariables->levelControlScript = SF.FindScriptStateByRef(levelcontrol, "m10.m10_levelcontrol");
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Soundcontrol_Imports(ScriptState *pSS) {
    M10_M10_Soundcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->boxA, sizeof(pScriptVariables->boxA));
    SF.Input(&pScriptVariables->boxC, sizeof(pScriptVariables->boxC));
    SF.Input(&pScriptVariables->boxB, sizeof(pScriptVariables->boxB));
    SF.Input(&pScriptVariables->objC, sizeof(pScriptVariables->objC));
    SF.Input(&pScriptVariables->objA, sizeof(pScriptVariables->objA));
    SF.Input(&pScriptVariables->objZone2, sizeof(pScriptVariables->objZone2));
    SF.Input(&pScriptVariables->objZone1, sizeof(pScriptVariables->objZone1));
}

f32 M10_M10_Soundcontrol_IdleState_run(ScriptState *pSS) {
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

void M10_M10_Soundcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        union {
            u32 word;
            struct {
                u32 elevatorA : 1;
                u32 elevatorB : 1;
                u32 rest : 30;
            } bits;
        } flags;
        s32 zone1State;
        s32 zone2State;
        REF boxA;
        REF boxB;
        REF boxC;
        u8 pad18[8];
        REF objA;
        v3 tempPos;
        REF objC;
        REF objZone1;
        REF objZone2;
    } SoundControlVars;
    typedef char check_sc_vars[(sizeof(void *) != 4 ||
                                   (SC_MEMBER_OFFSET(SoundControlVars, boxA) == 0xC &&
                                       SC_MEMBER_OFFSET(SoundControlVars, boxC) == 0x14 &&
                                       SC_MEMBER_OFFSET(SoundControlVars, objA) == 0x20 &&
                                       SC_MEMBER_OFFSET(SoundControlVars, tempPos) == 0x24 &&
                                       SC_MEMBER_OFFSET(SoundControlVars, objC) == 0x30 &&
                                       SC_MEMBER_OFFSET(SoundControlVars, objZone1) == 0x34 &&
                                       SC_MEMBER_OFFSET(SoundControlVars, objZone2) == 0x38))
            ? 1
            : -1];
    typedef struct {
        REF trigger;
    } TriggerMessage;

    SoundControlVars *variables = (SoundControlVars *)pSS->m_pScriptVariables;
    LocalVarEntry *callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    {
        REF trigger = ((const TriggerMessage *)pData)->trigger;
        if (trigger == variables->boxA || trigger == variables->boxB) {
            ScriptImports.Scene__Getobjectposition(&variables->tempPos, variables->objA);
            if (ScriptImports.Scene__Isposinsidebox(variables->boxA, &variables->tempPos)) {
                variables->flags.bits.elevatorA = 1;
            } else {
                variables->flags.bits.elevatorA = 0;
            }
            ScriptImports.Scene__Getobjectposition(&variables->tempPos, variables->objZone2);
            if (ScriptImports.Scene__Isposinsidebox(variables->boxA, &variables->tempPos)) {
                variables->zone2State = 1;
            } else {
                variables->zone2State = 0;
            }
            ScriptImports.Scene__Getobjectposition(&variables->tempPos, variables->objZone1);
            if (ScriptImports.Scene__Isposinsidebox(variables->boxA, &variables->tempPos)) {
                variables->zone1State = 2;
            } else {
                variables->zone1State = 0;
            }
        } else if (trigger == variables->boxC) {
            ScriptImports.Scene__Getobjectposition(&variables->tempPos, variables->objC);
            if (ScriptImports.Scene__Isposinsidebox(variables->boxC, &variables->tempPos)) {
                variables->flags.bits.elevatorB = 1;
            } else {
                variables->flags.bits.elevatorB = 0;
            }
            ScriptImports.Scene__Getobjectposition(&variables->tempPos, variables->objZone2);
            if (ScriptImports.Scene__Isposinsidebox(variables->boxC, &variables->tempPos)) {
                variables->zone2State = 2;
            } else {
                variables->zone2State = 0;
            }
            ScriptImports.Scene__Getobjectposition(&variables->tempPos, variables->objZone1);
            if (ScriptImports.Scene__Isposinsidebox(variables->boxC, &variables->tempPos)) {
                variables->zone1State = 1;
            } else {
                variables->zone1State = 0;
            }
        }
    }
    __ob_rt_call(pSS, callFrame, 3, &M10_M10_Soundcontrol_ReportAfrikaanerInRoom_fc);
    __ob_rt_call(pSS, callFrame, 4, &M10_M10_Soundcontrol_ReportScientistInRoom_fc);
    __ob_rt_call(pSS, callFrame, 5, &M10_M10_Soundcontrol_ReportSuitcaseDna_fc);
    __ob_rt_call(pSS, callFrame, 6, &M10_M10_Soundcontrol_ReportSuitcaseDiamonds_fc);
    SF.Free(callFrame);
}

void M10_M10_Soundcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Soundcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_checkinsideenter:
        M10_M10_Soundcontrol_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M10_M10_Soundcontrol_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
        return;
    }
    return;
}

f32 M10_M10_Soundcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Soundcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Soundcontrol_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M10_M10_Soundcontrol_StaticImports(ScriptState *pSS) {
}

void M10_M10_Soundcontrol_Initialize(void) {
}

f32 M10_M10_Soundcontrol_ReportScientistInRoom(ScriptState *pSS) {
    enum { AfrikaanerInRoom = 1,
        ScientistInRoom = 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Soundcontrol_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags & ScientistInRoom) {
            s8 inRoom = 1;
            SF.SendCommand(variables->listener, MSG_m10_scientistinroom, &inRoom, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        } else {
            s8 inRoom = 0;
            SF.SendCommand(variables->listener, MSG_m10_scientistinroom, &inRoom, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 2:
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Soundcontrol_ReportSuitcaseDiamonds(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    M10_M10_Soundcontrol_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        messageData = *(s32 *)&pScriptVariables->zone1State;
        SF.SendCommand(*(u32 *)&pScriptVariables->listener, MSG_m10_suitcasediamonds, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

f32 M10_M10_Soundcontrol_ReportSuitcaseDna(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    M10_M10_Soundcontrol_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        messageData = *(s32 *)&pScriptVariables->zone2State;
        SF.SendCommand(*(u32 *)&pScriptVariables->listener, MSG_m10_suitcasedna, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

void M10_M10_Soundcontrol_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Soundcontrol_UnpackStaticResources(ScriptState *pSS) {
}
