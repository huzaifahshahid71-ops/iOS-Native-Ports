#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Levelcontrol.h"

#define M00_M00_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        s32 levelFlags; \
        struct { \
            u8 flag4_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF gateGuard; \
    REF rigidBody; \
    s32 watchedCharacter; \
    REF swingKing; \
    REF utilityBoxListeners; \
    REF hideOnExplosionList; \
    REF showOnExplosionObject; \
    REF explosionHideTarget;

typedef struct {
    M00_M00_LEVELCONTROL_VARIABLES
} M00_M00_Levelcontrol_Variables;
typedef char check_m00_m00_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Levelcontrol_Variables) == 0x28) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M00_M00_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_IdleState_run_fc;
const STATECONTROLLER M00_M00_Levelcontrol_IdleState;
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_MissionBriefingState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_MissionBriefingState_destroy_fc;
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_MissionBriefingState_run_fc;
const STATECONTROLLER M00_M00_Levelcontrol_MissionBriefingState;
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_root_run_fc;
const STATECONTROLLER M00_M00_Levelcontrol_root;
f32 M00_M00_Levelcontrol_root_enter(ScriptState *pSS);
void M00_M00_Levelcontrol_Imports(ScriptState *pSS);
void M00_M00_Levelcontrol_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Levelcontrol_on_hm3explodebomb(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Levelcontrol_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Levelcontrol_on_m00_exit(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Levelcontrol_on_m00_hmincontrolroom(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Levelcontrol_on_m00_physicstweak(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Levelcontrol_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Levelcontrol_IdleState_run(ScriptState *pSS);
f32 M00_M00_Levelcontrol_MissionBriefingState_enter(ScriptState *pSS);
f32 M00_M00_Levelcontrol_MissionBriefingState_destroy(ScriptState *pSS);
void M00_M00_Levelcontrol_MissionBriefingState_on_msg_soundnotifystopped(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Levelcontrol_MissionBriefingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Levelcontrol_MissionBriefingState_run(ScriptState *pSS);
void M00_M00_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Levelcontrol_root_run(ScriptState *pSS);
void M00_M00_Levelcontrol_StaticImports(ScriptState *pSS);
void M00_M00_Levelcontrol_Initialize(void);
void M00_M00_Levelcontrol_UnpackResources(ScriptState *pSS);
void M00_M00_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

static const STATECONTROLLER *const M00_M00_Levelcontrol_virtual_states[] = { &M00_M00_Levelcontrol_MissionBriefingState };
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_root_enter_fc = { M00_M00_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_IdleState_run_fc = { M00_M00_Levelcontrol_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_MissionBriefingState_enter_fc = { M00_M00_Levelcontrol_MissionBriefingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_MissionBriefingState_destroy_fc = { M00_M00_Levelcontrol_MissionBriefingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_MissionBriefingState_run_fc = { M00_M00_Levelcontrol_MissionBriefingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Levelcontrol_root_run_fc = { M00_M00_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M00_M00_Levelcontrol_root = { &M00_M00_Levelcontrol_root_run_fc, &M00_M00_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M00_M00_Levelcontrol_IdleState = { &M00_M00_Levelcontrol_IdleState_run_fc, 0, 0, 0, 0, 2, 2, &M00_M00_Levelcontrol_root, 0 };
const STATECONTROLLER M00_M00_Levelcontrol_MissionBriefingState = { &M00_M00_Levelcontrol_MissionBriefingState_run_fc, &M00_M00_Levelcontrol_MissionBriefingState_enter_fc, &M00_M00_Levelcontrol_MissionBriefingState_destroy_fc, M00_M00_Levelcontrol_MissionBriefingState_messages, 0, 2, 2, &M00_M00_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M00_M00_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_M00_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 waitingForClip : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 nextClip;
    s32 soundSource;
} M00_M00_Levelcontrol_MissionBriefingState_Variables;
typedef char check_m00_m00_levelcontrol_missionbriefingstate_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Levelcontrol_MissionBriefingState_Variables) == 0xc) ? 1 : -1];

const SCRIPTCREATOR __ob_script_M00_M00_Levelcontrol = {
    "M00_M00_Levelcontrol",
    sizeof(M00_M00_Levelcontrol_Variables),
    sizeof(M00_M00_Levelcontrol_MissionBriefingState_Variables),
    &M00_M00_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    M00_M00_Levelcontrol_virtual_states,
    M00_M00_Levelcontrol_ProcessMessage,
    M00_M00_Levelcontrol_Initialize,
    M00_M00_Levelcontrol_statics,
    M00_M00_Levelcontrol_Imports,
    M00_M00_Levelcontrol_StaticImports,
    M00_M00_Levelcontrol_UnpackResources,
    M00_M00_Levelcontrol_UnpackStaticResources,
    M00_M00_Levelcontrol_properties
};


f32 M00_M00_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Levelcontrol_Variables *pScriptVariables;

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
        pScriptVariables->flag4_0 = 0;
        ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->swingKing, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_M00_Levelcontrol_Imports(ScriptState *pSS) {
    M00_M00_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->swingKing, sizeof(pScriptVariables->swingKing));
    SF.Input(&pScriptVariables->watchedCharacter, sizeof(pScriptVariables->watchedCharacter));
    SF.Input(&pScriptVariables->gateGuard, sizeof(pScriptVariables->gateGuard));
    SF.Input(&pScriptVariables->rigidBody, sizeof(pScriptVariables->rigidBody));
    SF.Input(&pScriptVariables->hideOnExplosionList, sizeof(pScriptVariables->hideOnExplosionList));
    SF.Input(&pScriptVariables->explosionHideTarget, sizeof(pScriptVariables->explosionHideTarget));
    SF.Input(&pScriptVariables->showOnExplosionObject, sizeof(pScriptVariables->showOnExplosionObject));
    SF.Input(&pScriptVariables->utilityBoxListeners, sizeof(pScriptVariables->utilityBoxListeners));
}

void M00_M00_Levelcontrol_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData) {
    const M00_M00_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    ZSC_EVENT event;
    REF utilityBox = 0;
    event.pData = &utilityBox;
    event.zmsg = MSG_breakutilbox;
    ScriptImports.Zlist__Sendeventtolist_with_event(variables->utilityBoxListeners, event);
}

void M00_M00_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_characterkilled_Payload *payload = pData;
    s32 killedCharacter;
    M00_M00_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    killedCharacter = payload->character;
    if (killedCharacter == pScriptVariables->swingKing) {
        ScriptImports.Silevelcontrol__Completeobjective(1);
        return;
    }
    if (killedCharacter == pScriptVariables->watchedCharacter) {
        ScriptImports.Silevelcontrol__Completeobjective(2);
    }
}

void M00_M00_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 levelFlags2;
    M00_M00_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    levelFlags2 = pScriptVariables->levelFlags;
    if (!(levelFlags2 & 1)) {
        pScriptVariables->levelFlags = levelFlags2 | 1;
        SF.SendCommand(pScriptVariables->gateGuard, MSG_m00_triggergateguardbackup, NULL, pSS->m_rThis);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M00_M00_Levelcontrol_MissionBriefingState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M00_M00_Levelcontrol_on_hm3explodebomb(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 listIndex;
    s32 count;
    M00_M00_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Zgeom__Makeactive(pScriptVariables->showOnExplosionObject);
    ScriptImports.Zgeom__Makeinactive(pScriptVariables->explosionHideTarget);
    count = ScriptImports.Zlist__Getcount(pScriptVariables->hideOnExplosionList);
loop_1:
    listIndex = count;
    if (count >= 0) {
        count -= 1;
        ScriptImports.Zgeom__Makeinactive(ScriptImports.Zlist__Getref(pScriptVariables->hideOnExplosionList, listIndex));
        goto loop_1;
    }
}

void M00_M00_Levelcontrol_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef enum { ItemWatchPickup,
        ItemWatchPutDown } ItemWatchType;
    typedef struct {
        REF item;
        ItemWatchType type;
    } ItemWatchNotice;
    typedef char check_item_watch_notice[(sizeof(void *) != 4 || sizeof(ItemWatchNotice) == 8) ? 1 : -1];
    const ItemWatchNotice *notice = pData;
    ItemWatchNotice forwarded;
    forwarded.item = notice->item;
    forwarded.type = notice->type;
    SF.SendCommand(pSS->m_rThis, MSG_m00_itemwatch, &forwarded, pSS->m_rThis);
}

void M00_M00_Levelcontrol_on_m00_exit(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Silevelcontrol__Missioncompleted();
}

void M00_M00_Levelcontrol_on_m00_hmincontrolroom(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m00_showdropcratetip, NULL, pSS->m_rThis);
}

void M00_M00_Levelcontrol_on_m00_physicstweak(ScriptState *pSS, ZMSG msg, void *pData) {
    const M00_M00_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    v3 velocity;
    f32 rotationZ;

    ScriptImports.Math__Vreset(&velocity);
    rotationZ = (f32)ScriptImports.Engine__Randomrange(5, 15);
    if (rotationZ < 10.0f) {
        rotationZ = -rotationZ;
    }
    SF.SendCommand(variables->rigidBody, MSG_activate, NULL, pSS->m_rThis);
    ScriptImports.Physics__Setvelocity((s32)variables->rigidBody, 0.0f, 0.0f, rotationZ, &velocity);
}

void M00_M00_Levelcontrol_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    const M00_M00_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    ZSC_EVENT event;
    REF utilityBox = 0;
    event.pData = &utilityBox;
    event.zmsg = MSG_utilboxrepaired;
    ScriptImports.Zlist__Sendeventtolist_with_event(variables->utilityBoxListeners, event);
}

f32 M00_M00_Levelcontrol_IdleState_run(ScriptState *pSS) {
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

f32 M00_M00_Levelcontrol_MissionBriefingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Levelcontrol_MissionBriefingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->nextClip = 1;
        pStateVariables->waitingForClip = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M00_M00_Levelcontrol_MissionBriefingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->gateGuard, MSG_m00_missionbriefingdone, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M00_M00_Levelcontrol_MissionBriefingState_on_msg_soundnotifystopped(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_msg_soundnotifystopped_Payload *payload = pData;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);
    M00_M00_Levelcontrol_MissionBriefingState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    if (payload->sound == pStateVariables->soundSource) {
        pStateVariables->waitingForClip = 0;
    } else if (pSS->m_pMessageHandler != NULL) {
loop_5:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process == NULL) {
            if (parent == NULL) {

            } else {
                goto loop_5;
            }
        } else {
            process(pSS, msg, pData);
        }
    }
}

void M00_M00_Levelcontrol_MissionBriefingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_msg_soundnotifystopped:
        M00_M00_Levelcontrol_MissionBriefingState_on_msg_soundnotifystopped(pSS, msg, pData);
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

f32 M00_M00_Levelcontrol_MissionBriefingState_run(ScriptState *pSS) {
    enum { LastClip = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_M00_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    M00_M00_Levelcontrol_MissionBriefingState_Variables *briefing = pSS->m_pStateVariables;
    LocalVarEntry *child;

resume:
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
    case 2:
    case 3:
    case 6:
        for (;;) {
            if (briefing->nextClip > LastClip) {
                break;
            }
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            if (!briefing->waitingForClip) {
                switch (briefing->nextClip) {
                case 1:
                    briefing->soundSource = ScriptImports.Audio__Playlocaleresource2D("/M00/MissionBriefing/M00_MB_01D");
                    break;
                case 2:
                    briefing->soundSource = ScriptImports.Audio__Playlocaleresource2D("/M00/MissionBriefing/M00_MB_02D");
                    SF.SendScriptCommand(variables->swingKing, MSG_m00_swingkingpip, NULL, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 5)) {
                        return 0.0f;
                    }
                    break;
                case 3:
                    briefing->soundSource = ScriptImports.Audio__Playlocaleresource2D("/M00/MissionBriefing/M00_MB_03D");
                    break;
                case 4:
                    briefing->soundSource = ScriptImports.Audio__Playlocaleresource2D("/M00/MissionBriefing/M00_MB_04D");
                    break;
                }
            } else {
                pFrame->m_lFunctionIndex = 6;
                return 1.0f;
            }
        case 5:
            pSS->m_Flags |= SC_KEEP_RUNNING;
            ++briefing->nextClip;
            briefing->waitingForClip = 1;
            ScriptImports.Audio__Setnotifytarget(pSS->m_rThis, briefing->soundSource);
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
    case 7:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_M00_Levelcontrol_IdleState;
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

void M00_M00_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hm3explodebomb:
        M00_M00_Levelcontrol_on_hm3explodebomb(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M00_M00_Levelcontrol_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_characterkilled:
        M00_M00_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_itemwatch:
        M00_M00_Levelcontrol_on_itemwatch(pSS, msg, pData);
        return;
    case MSG_utilboxrepaired:
        M00_M00_Levelcontrol_on_utilboxrepaired(pSS, msg, pData);
        return;
    case MSG_m00_exit:
        M00_M00_Levelcontrol_on_m00_exit(pSS, msg, pData);
        return;
    case MSG_m00_physicstweak:
        M00_M00_Levelcontrol_on_m00_physicstweak(pSS, msg, pData);
        return;
    case MSG_m00_hmincontrolroom:
        M00_M00_Levelcontrol_on_m00_hmincontrolroom(pSS, msg, pData);
        return;
    case MSG_breakutilbox:
        M00_M00_Levelcontrol_on_breakutilbox(pSS, msg, pData);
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

f32 M00_M00_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_M00_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_M00_Levelcontrol_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M00_M00_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M00_M00_Levelcontrol_Initialize(void) {
}

void M00_M00_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M00_M00_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
