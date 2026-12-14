#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Levelcontrol.h"

#define M08_M08_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        s32 objectiveFlags; \
        struct { \
            u8 trigger2Fired : 1; \
            u8 boatGangMemberDead : 1; \
            u8 flag4_2 : 1; \
            u8 flag4_3 : 1; \
            u8 flag4_4 : 1; \
            u8 flag4_5 : 1; \
            u8 flag4_6 : 1; \
            u8 flag4_7 : 1; \
            u8 flag4_8 : 1; \
            u8 picturesPickedUp : 1; \
            u8 flag4_10 : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    u32 deadGangCount; \
    s32 microSoundId; \
    REF importedRef10; \
    REF boatBoss; \
    REF gangMember0; \
    REF gangMember1; \
    REF gangMember2; \
    REF gangMember3; \
    REF gangMember4; \
    REF targetCountControl; \
    REF placedItem; \
    REF importedRef34; \
    REF action; \
    REF importedRef3C; \
    s32 microEmitter; \
    REF toggledObject; \
    REF firstHiddenItem; \
    REF secondHiddenItem; \
    s32 microStopSound; \
    s32 resourceId;

typedef struct {
    M08_M08_LEVELCONTROL_VARIABLES
} M08_M08_Levelcontrol_Variables;
typedef char check_m08_m08_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M08_M08_Levelcontrol_Variables) == 0x58) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M08_M08_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Levelcontrol_IdleState_run_fc;
const STATECONTROLLER M08_M08_Levelcontrol_IdleState;
const FUNCTIONCONTROLLER M08_M08_Levelcontrol_root_run_fc;
const STATECONTROLLER M08_M08_Levelcontrol_root;
const FUNCTIONCONTROLLER M08_M08_Levelcontrol_RegisterBoatGangMemberDead_fc;
const FUNCTIONCONTROLLER M08_M08_Levelcontrol_UpdateActionVisibility_fc;
f32 M08_M08_Levelcontrol_root_enter(ScriptState *pSS);
void M08_M08_Levelcontrol_Imports(ScriptState *pSS);
f32 M08_M08_Levelcontrol_IdleState_run(ScriptState *pSS);
void M08_M08_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_on_m08_droppictures(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_on_m08_exit(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_on_m08_pickuppictures(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_on_m08_startmicro(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_on_m08_stopmicro(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_on_m08_trigger1(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_on_m08_trigger2(ScriptState *pSS, ZMSG msg, void *pData);
void M08_M08_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_M08_Levelcontrol_root_run(ScriptState *pSS);
void M08_M08_Levelcontrol_StaticImports(ScriptState *pSS);
void M08_M08_Levelcontrol_Initialize(void);
void M08_M08_Levelcontrol_UnpackResources(ScriptState *pSS);
void M08_M08_Levelcontrol_UnpackStaticResources(ScriptState *pSS);
f32 M08_M08_Levelcontrol_RegisterBoatGangMemberDead(ScriptState *pSS);
f32 M08_M08_Levelcontrol_UpdateActionVisibility(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_M08_Levelcontrol_functions[] = { &M08_M08_Levelcontrol_RegisterBoatGangMemberDead_fc };
const FUNCTIONCONTROLLER M08_M08_Levelcontrol_root_enter_fc = { M08_M08_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Levelcontrol_IdleState_run_fc = { M08_M08_Levelcontrol_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Levelcontrol_root_run_fc = { M08_M08_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Levelcontrol_RegisterBoatGangMemberDead_fc = { M08_M08_Levelcontrol_RegisterBoatGangMemberDead, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Levelcontrol_UpdateActionVisibility_fc = { M08_M08_Levelcontrol_UpdateActionVisibility, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M08_M08_Levelcontrol_root = { &M08_M08_Levelcontrol_root_run_fc, &M08_M08_Levelcontrol_root_enter_fc, 0, 0, M08_M08_Levelcontrol_functions, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M08_M08_Levelcontrol_IdleState = { &M08_M08_Levelcontrol_IdleState_run_fc, 0, 0, 0, M08_M08_Levelcontrol_functions, 2, 2, &M08_M08_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M08_M08_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M08_M08_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_M08_Levelcontrol = {
    "M08_M08_Levelcontrol",
    sizeof(M08_M08_Levelcontrol_Variables),
    0x0,
    &M08_M08_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    0,
    M08_M08_Levelcontrol_ProcessMessage,
    M08_M08_Levelcontrol_Initialize,
    M08_M08_Levelcontrol_statics,
    M08_M08_Levelcontrol_Imports,
    M08_M08_Levelcontrol_StaticImports,
    M08_M08_Levelcontrol_UnpackResources,
    M08_M08_Levelcontrol_UnpackStaticResources,
    M08_M08_Levelcontrol_properties
};

f32 M08_M08_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_M08_Levelcontrol_Variables *pScriptVariables;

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
        pScriptVariables->deadGangCount = 0;
        pScriptVariables->microSoundId = 0;
        pScriptVariables->flag4_10 = 1;
        pScriptVariables->boatGangMemberDead = 0;
        pScriptVariables->flag4_2 = 0;
        pScriptVariables->flag4_3 = 0;
        pScriptVariables->flag4_4 = 0;
        pScriptVariables->flag4_5 = 0;
        pScriptVariables->flag4_6 = 0;
        pScriptVariables->flag4_7 = 0;
        pScriptVariables->flag4_8 = 0;
        pScriptVariables->picturesPickedUp = 0;
        pScriptVariables->trigger2Fired = 0;
        SF.SendCommand(pScriptVariables->action, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->boatBoss, 1);
            ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->targetCountControl, 2);
            ScriptImports.Item__Setvisibletonpcs(pScriptVariables->firstHiddenItem, 0);
            ScriptImports.Item__Setvisibletonpcs(pScriptVariables->secondHiddenItem, 0);
            SF.SendCommand(pScriptVariables->toggledObject, MSG_actionhide, NULL, pSS->m_rThis);
            if (!__ob_rt_check_timeout(pSS, 4)) {
                break;
            }
        }
        return 0.0f;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_M08_Levelcontrol_Imports(ScriptState *pSS) {
    M08_M08_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->boatBoss, sizeof(pScriptVariables->boatBoss));
    SF.Input(&pScriptVariables->gangMember0, sizeof(pScriptVariables->gangMember0));
    SF.Input(&pScriptVariables->gangMember1, sizeof(pScriptVariables->gangMember1));
    SF.Input(&pScriptVariables->gangMember2, sizeof(pScriptVariables->gangMember2));
    SF.Input(&pScriptVariables->gangMember3, sizeof(pScriptVariables->gangMember3));
    SF.Input(&pScriptVariables->gangMember4, sizeof(pScriptVariables->gangMember4));
    SF.Input(&pScriptVariables->targetCountControl, sizeof(pScriptVariables->targetCountControl));
    SF.Input(&pScriptVariables->action, sizeof(pScriptVariables->action));
    SF.Input(&pScriptVariables->importedRef3C, sizeof(pScriptVariables->importedRef3C));
    SF.Input(&pScriptVariables->importedRef10, sizeof(pScriptVariables->importedRef10));
    SF.Input(&pScriptVariables->placedItem, sizeof(pScriptVariables->placedItem));
    SF.Input(&pScriptVariables->importedRef34, sizeof(pScriptVariables->importedRef34));
    SF.Input(&pScriptVariables->toggledObject, sizeof(pScriptVariables->toggledObject));
    SF.Input(&pScriptVariables->firstHiddenItem, sizeof(pScriptVariables->firstHiddenItem));
    SF.Input(&pScriptVariables->secondHiddenItem, sizeof(pScriptVariables->secondHiddenItem));
    SF.Input(&pScriptVariables->microEmitter, sizeof(pScriptVariables->microEmitter));
    SF.Input(&pScriptVariables->resourceId, sizeof(pScriptVariables->resourceId));
    SF.Input(&pScriptVariables->microStopSound, sizeof(pScriptVariables->microStopSound));
}

f32 M08_M08_Levelcontrol_IdleState_run(ScriptState *pSS) {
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

void M08_M08_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    struct LevelControlVars {
        u8 pad_00[4];
        ScriptFlagWord flags;
        u32 deadGangCount;
        u8 pad_0C[8];
        REF boatBoss;
        REF gangMember[6];
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct LevelControlVars) == 0x30 ? 1 : -1];

    struct LevelControlVars *vars = (struct LevelControlVars *)pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(LocalVarEntry));
    REF deadActor;

    if (frame == NULL) {
        ZDebugBreak();
    }
    deadActor = *(const REF *)pData;
    if (deadActor == vars->gangMember[0] && !vars->flags.bits.b3) {
        vars->flags.bits.b3 = 1;
        __ob_rt_call(pSS, frame, 5, &M08_M08_Levelcontrol_RegisterBoatGangMemberDead_fc);
    } else if (deadActor == vars->gangMember[1] && !vars->flags.bits.b4) {
        vars->flags.bits.b4 = 1;
        __ob_rt_call(pSS, frame, 6, &M08_M08_Levelcontrol_RegisterBoatGangMemberDead_fc);
    } else if (deadActor == vars->gangMember[2] && !vars->flags.bits.b5) {
        vars->flags.bits.b5 = 1;
        __ob_rt_call(pSS, frame, 7, &M08_M08_Levelcontrol_RegisterBoatGangMemberDead_fc);
    } else if (deadActor == vars->gangMember[3] && !vars->flags.bits.b6) {
        vars->flags.bits.b6 = 1;
        __ob_rt_call(pSS, frame, 8, &M08_M08_Levelcontrol_RegisterBoatGangMemberDead_fc);
    } else if (deadActor == vars->gangMember[4] && !vars->flags.bits.b7) {
        vars->flags.bits.b7 = 1;
        __ob_rt_call(pSS, frame, 9, &M08_M08_Levelcontrol_RegisterBoatGangMemberDead_fc);
    } else if (deadActor == vars->gangMember[5] && !vars->flags.bits.b8) {
        vars->flags.bits.b8 = 1;
        __ob_rt_call(pSS, frame, 10, &M08_M08_Levelcontrol_RegisterBoatGangMemberDead_fc);
    } else if (deadActor == vars->boatBoss) {
        ScriptImports.Silevelcontrol__Completeobjective(1);
        vars->flags.bits.b2 = 1;
    }
    __ob_rt_call(pSS, frame, 11, &M08_M08_Levelcontrol_UpdateActionVisibility_fc);
    SF.Free(frame);
}

void M08_M08_Levelcontrol_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_itemplaced_Payload *payload = pData;
    M08_M08_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->item == pScriptVariables->placedItem) {
        SF.SendCommand(pScriptVariables->toggledObject, MSG_actionhide, NULL, pSS->m_rThis);
        ScriptImports.Item__Enablepickup(pScriptVariables->placedItem, 0);
        ScriptImports.Item__Setforceunpickablebyhm(pScriptVariables->placedItem, 1);
        SF.SendScriptCommand(pScriptVariables->boatBoss, MSG_itemplaced, NULL, pSS->m_rThis);
    }
}

void M08_M08_Levelcontrol_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_itemwatch_Payload *payload = pData;
    s32 watchedItem;
    M08_M08_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->actor == pScriptVariables->placedItem) {
        watchedItem = payload->item;
        if (watchedItem == 0) {
            SF.SendCommand(pScriptVariables->toggledObject, MSG_actionshow, NULL, pSS->m_rThis);
            return;
        }
        if (watchedItem == 1) {
            SF.SendCommand(pScriptVariables->toggledObject, MSG_actionhide, NULL, pSS->m_rThis);
        }
    }
}

void M08_M08_Levelcontrol_on_m08_droppictures(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    M08_M08_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Silevelcontrol__Uncompleteobjective(3);
    pScriptVariables->picturesPickedUp = 0;
    __ob_rt_call(pSS, callFrame, 4, &M08_M08_Levelcontrol_UpdateActionVisibility_fc);
    SF.Free(callFrame);
}

void M08_M08_Levelcontrol_on_m08_exit(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Silevelcontrol__Missioncompleted();
}

void M08_M08_Levelcontrol_on_m08_pickuppictures(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    M08_M08_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Silevelcontrol__Completeobjective(3);
    pScriptVariables->picturesPickedUp = 1;
    __ob_rt_call(pSS, callFrame, 3, &M08_M08_Levelcontrol_UpdateActionVisibility_fc);
    SF.Free(callFrame);
}

void M08_M08_Levelcontrol_on_m08_startmicro(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_M08_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->microSoundId = ScriptImports.Audio__Playsound3D(pScriptVariables->resourceId, pScriptVariables->microEmitter);
}

void M08_M08_Levelcontrol_on_m08_stopmicro(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_M08_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Audio__Stopsound(pScriptVariables->microSoundId);
    pScriptVariables->microSoundId = ScriptImports.Audio__Playsound3D(pScriptVariables->microStopSound, pScriptVariables->microEmitter);
}

void M08_M08_Levelcontrol_on_m08_trigger1(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 self;

    if (((M08_M08_Levelcontrol_Variables *)pSS->m_pScriptVariables)->objectiveFlags & 1) {
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_cheatzombie, NULL, self);
    }
}

void M08_M08_Levelcontrol_on_m08_trigger2(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_M08_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->trigger2Fired = 1;
}

void M08_M08_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_itemwatch:
        M08_M08_Levelcontrol_on_itemwatch(pSS, msg, pData);
        return;
    case MSG_m08_pickuppictures:
        M08_M08_Levelcontrol_on_m08_pickuppictures(pSS, msg, pData);
        return;
    case MSG_itemplaced:
        M08_M08_Levelcontrol_on_itemplaced(pSS, msg, pData);
        return;
    case MSG_characterkilled:
        M08_M08_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_m08_stopmicro:
        M08_M08_Levelcontrol_on_m08_stopmicro(pSS, msg, pData);
        return;
    case MSG_m08_startmicro:
        M08_M08_Levelcontrol_on_m08_startmicro(pSS, msg, pData);
        return;
    case MSG_m08_trigger2:
        M08_M08_Levelcontrol_on_m08_trigger2(pSS, msg, pData);
        return;
    case MSG_m08_trigger1:
        M08_M08_Levelcontrol_on_m08_trigger1(pSS, msg, pData);
        return;
    case MSG_m08_exit:
        M08_M08_Levelcontrol_on_m08_exit(pSS, msg, pData);
        return;
    case MSG_m08_droppictures:
        M08_M08_Levelcontrol_on_m08_droppictures(pSS, msg, pData);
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

f32 M08_M08_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_M08_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_M08_Levelcontrol_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M08_M08_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M08_M08_Levelcontrol_Initialize(void) {
}

void M08_M08_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M08_M08_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}

f32 M08_M08_Levelcontrol_RegisterBoatGangMemberDead(ScriptState *pSS) {
    struct LevelControlVars {
        u8 pad_00[4];
        ScriptFlagWord flags;
        u32 deadGangCount;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct LevelControlVars) == 0xC ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_M08_Levelcontrol_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        u32 count;
        ScriptImports.Osd__Addtickoffmark();
        count = vars->deadGangCount;
        vars->deadGangCount = count + 1;
        switch (count) {
        case 0:
            ScriptImports.Silevelcontrol__Changeobjectivetext(2, "/M08/MissionObjectives/2/Objective1of6");
            break;
        case 1:
            ScriptImports.Silevelcontrol__Changeobjectivetext(2, "/M08/MissionObjectives/2/Objective2of6");
            break;
        case 2:
            ScriptImports.Silevelcontrol__Changeobjectivetext(2, "/M08/MissionObjectives/2/Objective3of6");
            break;
        case 3:
            ScriptImports.Silevelcontrol__Changeobjectivetext(2, "/M08/MissionObjectives/2/Objective4of6");
            break;
        case 4:
            ScriptImports.Silevelcontrol__Changeobjectivetext(2, "/M08/MissionObjectives/2/Objective5of6");
            break;
        case 5:
            ScriptImports.Silevelcontrol__Changeobjectivetext(2, "/M08/MissionObjectives/2/Objective6of6");
            ScriptImports.Silevelcontrol__Completeobjective(2);
            vars->boatGangMemberDead = 1;
            break;
        default:
            ScriptImports.Silevelcontrol__Changeobjectivetext(2, "Error: More than six boatgang members registered dead");
            break;
        }
        break;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Levelcontrol_UpdateActionVisibility(ScriptState *pSS) {
    enum { ActionRequirements = 0x206 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M08_M08_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((variables->objectiveFlags & ActionRequirements) == ActionRequirements) {
            SF.SendCommand(variables->action, MSG_actionshow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        } else {
            SF.SendCommand(variables->action, MSG_actionhide, NULL, pSS->m_rThis);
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
