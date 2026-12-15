#include "openblood/decompiled.h"
#include "Alllevels/Levelcontrol.h"
#include "payloads.h"

#define M05_M05_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 flag4_0 : 1; \
            u8 flag4_1 : 1; \
            u8 flag4_2 : 1; \
            u8 flag4_3 : 1; \
            u8 pantiesRigged : 1; \
            u8 characterKilled : 1; \
            u8 : 2; \
            s8 levelCounter1; \
            s8 levelCounter2; \
            u8 : 8; \
        }; \
    }; \
    REF emptiedWeapon; \
    REF alarmBox; \
    REF backupController; \
    REF bbqAction; \
    REF dartItem; \
    REF importedRef1C; \
    REF itemPlacedReceiver; \
    REF ignoredItem; \
    REF poisonItem; \
    s32 watchedArea; \
    REF microfilmAction; \
    REF riggingListener2; \
    s32 knockDoorTarget; \
    REF door; \
    REF utilityBoxResponder; \
    REF fluidHolder; \
    REF sedativeItemA; \
    REF sedativeItemB; \
    REF microfilmItem; \
    REF actionTargetB; \
    s32 geomRef; \
    REF firstUtilityBoxScript; \
    REF secondUtilityBoxScript; \
    REF mainTarget; \
    REF riggingListener; \
    s32 resourceId; \
    REF poolDeathListeners;

typedef struct {
    M05_M05_LEVELCONTROL_VARIABLES
} M05_M05_Levelcontrol_Variables;
typedef char check_m05_m05_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Levelcontrol_Variables) == 0x74) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M05_M05_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_run_fc;
const STATECONTROLLER M05_M05_Levelcontrol_NotifyWifeDeadInPoolState;
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_state2_run_fc;
const STATECONTROLLER M05_M05_Levelcontrol_state2;
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_root_run_fc;
const STATECONTROLLER M05_M05_Levelcontrol_root;
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_SendExplosionAlarm_fc;
f32 M05_M05_Levelcontrol_root_enter(ScriptState *pSS);
f32 M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_enter(ScriptState *pSS);
f32 M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_run(ScriptState *pSS);
void M05_M05_Levelcontrol_Imports(ScriptState *pSS);
f32 M05_M05_Levelcontrol_state2_run(ScriptState *pSS);
void M05_M05_Levelcontrol_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_evm05_burnwife(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_m05_bbqrigged(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_m05_callforsupport(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_m05_levelcomplete(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_m05_pantiesrigged(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_m05_playteddysound(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_m05_stopcars(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_m05_wifedeadinpool(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Levelcontrol_root_run(ScriptState *pSS);
void M05_M05_Levelcontrol_StaticImports(ScriptState *pSS);
void M05_M05_Levelcontrol_Initialize(void);
f32 M05_M05_Levelcontrol_SendExplosionAlarm(ScriptState *pSS);
void M05_M05_Levelcontrol_UnpackResources(ScriptState *pSS);
void M05_M05_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

static const STATECONTROLLER *const M05_M05_Levelcontrol_virtual_states[] = { &M05_M05_Levelcontrol_NotifyWifeDeadInPoolState };
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_root_enter_fc = { M05_M05_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_enter_fc = { M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_run_fc = { M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_state2_run_fc = { M05_M05_Levelcontrol_state2_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Levelcontrol_root_run_fc = { M05_M05_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    REF alarmBox;
    ZSC_EVENT alarm;
    ePerceptionType type;
    f32 unknown24;
    v3 pos;
    REF unknown34;
    eInterestlevel level;
    ScriptReference dress;
    f32 time;
    ePerceptionInfo info;
    v3 explosivePosition;
} M05_M05_Levelcontrol_SendExplosionAlarm_Frame;
typedef char check_m05_m05_levelcontrol_sendexplosionalarm_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Levelcontrol_SendExplosionAlarm_Frame) == 0x54) ? 1 : -1];
static unsigned short M05_M05_Levelcontrol_SendExplosionAlarm_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M05_M05_Levelcontrol_SendExplosionAlarm_Frame, alarm), SC_MEMBER_END(M05_M05_Levelcontrol_SendExplosionAlarm_Frame, alarm.pData), FIXUP_END };

const FUNCTIONCONTROLLER M05_M05_Levelcontrol_SendExplosionAlarm_fc = { M05_M05_Levelcontrol_SendExplosionAlarm, sizeof(M05_M05_Levelcontrol_SendExplosionAlarm_Frame), SC_LOCALS_SIZE(M05_M05_Levelcontrol_SendExplosionAlarm_Frame, alarm), M05_M05_Levelcontrol_SendExplosionAlarm_fc_strings };
const STATECONTROLLER M05_M05_Levelcontrol_root = { &M05_M05_Levelcontrol_root_run_fc, &M05_M05_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M05_M05_Levelcontrol_NotifyWifeDeadInPoolState = { &M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_run_fc, &M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_enter_fc, 0, 0, 0, 2, 2, &M05_M05_Levelcontrol_root, 0 };
const STATECONTROLLER M05_M05_Levelcontrol_state2 = { &M05_M05_Levelcontrol_state2_run_fc, 0, 0, 0, 0, 2, 2, &M05_M05_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M05_M05_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s16 listener;
} M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_Variables;
typedef char check_m05_m05_levelcontrol_notifywifedeadinpoolstate_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_Variables) == 0x2) ? 1 : -1];

const SCRIPTCREATOR __ob_script_M05_M05_Levelcontrol = {
    "M05_M05_Levelcontrol",
    sizeof(M05_M05_Levelcontrol_Variables),
    sizeof(M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_Variables),
    &M05_M05_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    M05_M05_Levelcontrol_virtual_states,
    M05_M05_Levelcontrol_ProcessMessage,
    M05_M05_Levelcontrol_Initialize,
    M05_M05_Levelcontrol_statics,
    M05_M05_Levelcontrol_Imports,
    M05_M05_Levelcontrol_StaticImports,
    M05_M05_Levelcontrol_UnpackResources,
    M05_M05_Levelcontrol_UnpackStaticResources,
    M05_M05_Levelcontrol_properties
};



f32 M05_M05_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Levelcontrol_Variables *pScriptVariables;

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
        pScriptVariables->levelCounter1 = 0;
        pScriptVariables->levelCounter2 = 0;
        pScriptVariables->flag4_0 = 0;
        pScriptVariables->characterKilled = 0;
        pScriptVariables->flag4_3 = 0;
        pScriptVariables->pantiesRigged = 0;
        pScriptVariables->flag4_1 = 0;
        pScriptVariables->flag4_2 = 0;
        SF.SendCommand(pScriptVariables->microfilmAction, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(pScriptVariables->bbqAction, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        SF.SendCommand(pScriptVariables->actionTargetB, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ScriptImports.Hm3Weapon__Emptyweapon(pScriptVariables->emptiedWeapon);
        break;
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->listener = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const M05_M05_Levelcontrol_Variables *pScriptVariables;
    M05_M05_Levelcontrol_NotifyWifeDeadInPoolState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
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
        pFrame->m_lFunctionIndex = 2;
        return 20.0f;
    case 2:
    case 3:
    case 4:
    case 7:
        if (pStateVariables->listener < ScriptImports.Zlist__Getcount(pScriptVariables->poolDeathListeners)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            SF.SendCommand(ScriptImports.Zlist__Getref(pScriptVariables->poolDeathListeners, pStateVariables->listener),
                MSG_m05_wifedeadinpool, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            ++pStateVariables->listener;
            pFrame->m_lFunctionIndex = 7;
            return 0.3f;
        }
    case 8:
        pStateVariables->listener = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Levelcontrol_state2;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 9:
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

void M05_M05_Levelcontrol_Imports(ScriptState *pSS) {
    M05_M05_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->mainTarget, sizeof(pScriptVariables->mainTarget));
    SF.Input(&pScriptVariables->riggingListener, sizeof(pScriptVariables->riggingListener));
    SF.Input(&pScriptVariables->microfilmAction, sizeof(pScriptVariables->microfilmAction));
    SF.Input(&pScriptVariables->watchedArea, sizeof(pScriptVariables->watchedArea));
    SF.Input(&pScriptVariables->fluidHolder, sizeof(pScriptVariables->fluidHolder));
    SF.Input(&pScriptVariables->ignoredItem, sizeof(pScriptVariables->ignoredItem));
    SF.Input(&pScriptVariables->dartItem, sizeof(pScriptVariables->dartItem));
    SF.Input(&pScriptVariables->itemPlacedReceiver, sizeof(pScriptVariables->itemPlacedReceiver));
    SF.Input(&pScriptVariables->importedRef1C, sizeof(pScriptVariables->importedRef1C));
    SF.Input(&pScriptVariables->backupController, sizeof(pScriptVariables->backupController));
    SF.Input(&pScriptVariables->utilityBoxResponder, sizeof(pScriptVariables->utilityBoxResponder));
    SF.Input(&pScriptVariables->riggingListener2, sizeof(pScriptVariables->riggingListener2));
    SF.Input(&pScriptVariables->knockDoorTarget, sizeof(pScriptVariables->knockDoorTarget));
    SF.Input(&pScriptVariables->door, sizeof(pScriptVariables->door));
    SF.Input(&pScriptVariables->bbqAction, sizeof(pScriptVariables->bbqAction));
    SF.Input(&pScriptVariables->actionTargetB, sizeof(pScriptVariables->actionTargetB));
    SF.Input(&pScriptVariables->sedativeItemA, sizeof(pScriptVariables->sedativeItemA));
    SF.Input(&pScriptVariables->sedativeItemB, sizeof(pScriptVariables->sedativeItemB));
    SF.Input(&pScriptVariables->poisonItem, sizeof(pScriptVariables->poisonItem));
    SF.Input(&pScriptVariables->emptiedWeapon, sizeof(pScriptVariables->emptiedWeapon));
    SF.Input(&pScriptVariables->microfilmItem, sizeof(pScriptVariables->microfilmItem));
    SF.Input(&pScriptVariables->resourceId, sizeof(pScriptVariables->resourceId));
    SF.Input(&pScriptVariables->geomRef, sizeof(pScriptVariables->geomRef));
    SF.Input(&pScriptVariables->secondUtilityBoxScript, sizeof(pScriptVariables->secondUtilityBoxScript));
    SF.Input(&pScriptVariables->firstUtilityBoxScript, sizeof(pScriptVariables->firstUtilityBoxScript));
    SF.Input(&pScriptVariables->poolDeathListeners, sizeof(pScriptVariables->poolDeathListeners));
    SF.Input(&pScriptVariables->alarmBox, sizeof(pScriptVariables->alarmBox));
}

f32 M05_M05_Levelcontrol_state2_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 0.0f;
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

void M05_M05_Levelcontrol_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.SendScriptCommand(pScriptVariables->mainTarget, MSG_breakutilbox, NULL, pSS->m_rThis);
    SF.SendScriptCommand(pScriptVariables->utilityBoxResponder, MSG_breakutilbox, NULL, pSS->m_rThis);
    SF.SendScriptCommand(pScriptVariables->secondUtilityBoxScript, MSG_tvoff, NULL, pSS->m_rThis);
    SF.SendScriptCommand(pScriptVariables->firstUtilityBoxScript, MSG_tvoff, NULL, pSS->m_rThis);
}

void M05_M05_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_characterkilled_Payload *payload = pData;
    M05_M05_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->character == pScriptVariables->mainTarget) {
        pScriptVariables->characterKilled = 1;
        ScriptImports.Silevelcontrol__Completeobjective(1);
    }
}

void M05_M05_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    M05_M05_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->watchedArea) {
        if ((pScriptVariables->flags & 0x28) == 0x28) {
            SF.SendCommand(pScriptVariables->microfilmAction, MSG_actionshow, NULL, pSS->m_rThis);
        } else {
            SF.SendCommand(pScriptVariables->microfilmAction, MSG_actionhide, NULL, pSS->m_rThis);
        }
    }
}

void M05_M05_Levelcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M05_M05_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->watchedArea) {
        SF.SendCommand(pScriptVariables->microfilmAction, MSG_actionhide, NULL, pSS->m_rThis);
    }
}

typedef union {
    M05_M05_Levelcontrol_SendExplosionAlarm_Frame M05_M05_Levelcontrol_SendExplosionAlarm;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Levelcontrol_on_evm05_burnwife_Children;

void M05_M05_Levelcontrol_on_evm05_burnwife(ScriptState *pSS, ZMSG msg, void *pData) {
    ZSC_EVENT event;
    LocalVarEntry *stateFrame;
    M05_M05_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(M05_M05_Levelcontrol_on_evm05_burnwife_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->flags & 1) {
        event.pData = NULL;
        event.zmsg = MSG_m05_guardee;
        ScriptImports.Zlist__Sendeventtolist_with_event(pScriptVariables->poolDeathListeners, event);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Levelcontrol_NotifyWifeDeadInPoolState;
        __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    } else {
        ((volatile M05_M05_Levelcontrol_SendExplosionAlarm_Frame *)stateFrame)->alarmBox = pScriptVariables->alarmBox;
        __ob_rt_call(pSS, stateFrame, 0xB, &M05_M05_Levelcontrol_SendExplosionAlarm_fc);
    }
    SF.Free(stateFrame);
}

void M05_M05_Levelcontrol_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 messageData;
    M05_M05_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.SendScriptCommand(pScriptVariables->itemPlacedReceiver, MSG_m05_donutsplaced, NULL, pSS->m_rThis);
    if (!ScriptImports.Silevelcontrol__Isdooropen(pScriptVariables->door)) {
        messageData = pScriptVariables->knockDoorTarget;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m05_knockondoor, &messageData, pSS->m_rThis);
    }
}

void M05_M05_Levelcontrol_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforePoisonCount[0x5];
        s8 poisonCount;
        s8 sedativeCount;
    } LevelControlCounters;
    typedef struct {
        REF item;
        s32 action;
    } InventoryEventData;

    enum {
        ItemPickedUp = 0,
        ItemDropped = 1,
        FlagSedativeUsed = 0x2,
        FlagHasMicrofilm = 0x8,
        FlagPoisonUsed = 0x10,
        FlagMicrofilmActionReady = 0x20,
        MicrofilmObjectiveId = 2
    };
    const InventoryEventData *event = pData;
    M05_M05_Levelcontrol_Variables *vars = pSS->m_pScriptVariables;
    LevelControlCounters *counters = pSS->m_pScriptVariables;
    s32 action = event->action;

    if (action == ItemPickedUp) {
        REF item = event->item;
        if (item == vars->sedativeItemA || item == vars->sedativeItemB) {
            counters->sedativeCount++;
            if (!(vars->flags & FlagSedativeUsed)) {
                SF.SendCommand(vars->bbqAction, MSG_actionshow, NULL, pSS->m_rThis);
            }
        } else if (item == vars->poisonItem) {
            counters->poisonCount++;
            if (!(vars->flags & FlagPoisonUsed)) {
                SF.SendCommand(vars->actionTargetB, MSG_actionshow, NULL, pSS->m_rThis);
            }
        } else if (item == vars->microfilmItem) {
            ScriptImports.Silevelcontrol__Completeobjective(MicrofilmObjectiveId);
            if (vars->flags & FlagMicrofilmActionReady) {
                SF.SendCommand(vars->microfilmAction, MSG_actionshow, NULL, pSS->m_rThis);
            }
            vars->flags |= FlagHasMicrofilm;
        } else if (item == vars->ignoredItem) {
        } else if (item == vars->dartItem) {
            SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m05_pickupdarts, NULL, pSS->m_rThis);
        }
    } else if (action == ItemDropped) {
        REF item = event->item;
        if (item == vars->sedativeItemA || item == vars->sedativeItemB) {
            s8 remaining = --counters->sedativeCount;
            if (remaining <= 0) {
                SF.SendCommand(vars->bbqAction, MSG_actionhide, NULL, pSS->m_rThis);
            }
        } else if (item == vars->poisonItem) {
            s8 remaining = --counters->poisonCount;
            if (remaining <= 0) {
                SF.SendCommand(vars->actionTargetB, MSG_actionhide, NULL, pSS->m_rThis);
            }
        } else if (item == vars->microfilmItem) {
            ScriptImports.Silevelcontrol__Uncompleteobjective(MicrofilmObjectiveId);
            SF.SendCommand(vars->microfilmAction, MSG_actionhide, NULL, pSS->m_rThis);
            vars->flags &= ~FlagHasMicrofilm;
        }
    }
}

void M05_M05_Levelcontrol_on_m05_bbqrigged(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { ObjectiveItemHeldMask = 1 << 3 };
    typedef union {
        u32 mask;
        struct {
            u32 bbqLethal : 1;
            u32 bbqRigged : 1;
            u32 : 1;
            u32 objectiveItemHeld : 1;
            u32 : 28;
        } bits;
    } LevelFlags;
    typedef struct {
        u8 beforeFlags[4];
        LevelFlags flags;
        u8 beforeBbqAction[0x14 - 8];
        REF bbqAction;
        u8 beforeFluidHolder[0x44 - 0x18];
        REF fluidHolder;
        REF firstFluidItem;
        REF secondFluidItem;
        u8 beforeRiggingListener[0x68 - 0x50];
        REF riggingListener;
    } BbqLevelVariables;
    typedef char check_bbq_level_variables[(sizeof(void *) != 4 || sizeof(BbqLevelVariables) == 0x6C) ? 1 : -1];
    typedef struct {
        REF item;
        REF action;
    } PourFluidMessage;
    BbqLevelVariables *pScriptVariables = pSS->m_pScriptVariables;

    if (ScriptImports.Item__Getowner(pScriptVariables->firstFluidItem) == pScriptVariables->fluidHolder) {
        PourFluidMessage pour = { pScriptVariables->firstFluidItem, pScriptVariables->bbqAction };
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m05_pourfluid, &pour, pSS->m_rThis);
        if (ScriptImports.Item__Getowner(pScriptVariables->secondFluidItem) == pScriptVariables->fluidHolder && (pScriptVariables->flags.mask & ObjectiveItemHeldMask)) {
            pScriptVariables->flags.bits.bbqLethal = 1;
        }
    } else {
        PourFluidMessage pour = { pScriptVariables->secondFluidItem, pScriptVariables->bbqAction };
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m05_pourfluid, &pour, pSS->m_rThis);
    }
    pScriptVariables->flags.bits.bbqRigged = 1;
    SF.SendCommand(pScriptVariables->bbqAction, MSG_actionhide, NULL, pSS->m_rThis);
    SF.SendScriptCommand(pScriptVariables->riggingListener, MSG_m05_bbqrigged, NULL, pSS->m_rThis);
}

void M05_M05_Levelcontrol_on_m05_callforsupport(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendScriptCommand(((M05_M05_Levelcontrol_Variables *)pSS->m_pScriptVariables)->backupController, MSG_m05_callforsupport, NULL, pSS->m_rThis);
}

void M05_M05_Levelcontrol_on_m05_levelcomplete(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Silevelcontrol__Completeobjective(3);
    ScriptImports.Silevelcontrol__Missioncompleted();
}

void M05_M05_Levelcontrol_on_m05_pantiesrigged(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF item;
        REF action;
    } PourFluidMessage;
    M05_M05_Levelcontrol_Variables *pScriptVariables = pSS->m_pScriptVariables;

    if (ScriptImports.Item__Getowner(pScriptVariables->poisonItem) == pScriptVariables->fluidHolder) {
        PourFluidMessage pour = { pScriptVariables->poisonItem, pScriptVariables->actionTargetB };
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m05_pourfluid, &pour, pSS->m_rThis);
        pScriptVariables->pantiesRigged = 1;
        SF.SendCommand(pScriptVariables->actionTargetB, MSG_actionhide, NULL, pSS->m_rThis);
        SF.SendScriptCommand(pScriptVariables->riggingListener2, MSG_m05_pantiesrigged, NULL, pSS->m_rThis);
    }
}

void M05_M05_Levelcontrol_on_m05_playteddysound(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Audio__Playsound3D(pScriptVariables->resourceId, pScriptVariables->geomRef);
    SF.SendScriptCommand(pScriptVariables->riggingListener2, MSG_m05_playteddysound, NULL, pSS->m_rThis);
}

void M05_M05_Levelcontrol_on_m05_stopcars(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendScriptCommand(((M05_M05_Levelcontrol_Variables *)pSS->m_pScriptVariables)->backupController, MSG_m05_stopcars, NULL, pSS->m_rThis);
}

void M05_M05_Levelcontrol_on_m05_wifedeadinpool(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendScriptCommand(((u32)((M05_M05_Levelcontrol_Variables *)pSS->m_pScriptVariables)->riggingListener), MSG_objectmoveractivate, NULL, pSS->m_rThis);
}

void M05_M05_Levelcontrol_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.SendScriptCommand(pScriptVariables->secondUtilityBoxScript, MSG_tvon, NULL, pSS->m_rThis);
    SF.SendScriptCommand(pScriptVariables->firstUtilityBoxScript, MSG_tvon, NULL, pSS->m_rThis);
}

void M05_M05_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_itemwatch:
        M05_M05_Levelcontrol_on_itemwatch(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M05_M05_Levelcontrol_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_characterkilled:
        M05_M05_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_breakutilbox:
        M05_M05_Levelcontrol_on_breakutilbox(pSS, msg, pData);
        return;
    case MSG_itemplaced:
        M05_M05_Levelcontrol_on_itemplaced(pSS, msg, pData);
        return;
    case MSG_utilboxrepaired:
        M05_M05_Levelcontrol_on_utilboxrepaired(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M05_M05_Levelcontrol_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_m05_callforsupport:
        M05_M05_Levelcontrol_on_m05_callforsupport(pSS, msg, pData);
        return;
    case MSG_m05_levelcomplete:
        M05_M05_Levelcontrol_on_m05_levelcomplete(pSS, msg, pData);
        return;
    case MSG_m05_stopcars:
        M05_M05_Levelcontrol_on_m05_stopcars(pSS, msg, pData);
        return;
    case MSG_m05_pantiesrigged:
        M05_M05_Levelcontrol_on_m05_pantiesrigged(pSS, msg, pData);
        return;
    case MSG_m05_playteddysound:
        M05_M05_Levelcontrol_on_m05_playteddysound(pSS, msg, pData);
        return;
    case MSG_m05_wifedeadinpool:
        M05_M05_Levelcontrol_on_m05_wifedeadinpool(pSS, msg, pData);
        return;
    case MSG_m05_bbqrigged:
        M05_M05_Levelcontrol_on_m05_bbqrigged(pSS, msg, pData);
        return;
    case MSG_evm05_burnwife:
        M05_M05_Levelcontrol_on_evm05_burnwife(pSS, msg, pData);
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

f32 M05_M05_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Levelcontrol_state2;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M05_M05_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M05_M05_Levelcontrol_Initialize(void) {
}

f32 M05_M05_Levelcontrol_SendExplosionAlarm(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF alarmBox;
        ZSC_EVENT alarm;
        ScriptPerception explosion;
        v3 explosivePosition;
    } ExplosionAlarmFrame;
    typedef char check_explosion_alarm_frame[(sizeof(void *) != 4 || sizeof(ExplosionAlarmFrame) == 0x54) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    volatile ExplosionAlarmFrame *frame = (volatile ExplosionAlarmFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        void (*const *sendEventToActorsInBox)(REF rBox, ScriptEventArgument event);

        ScriptImports.Scene__Getobjectposition((v3 *)&frame->explosivePosition, variables->riggingListener);
        sendEventToActorsInBox = &ScriptImports.Actorcommunication__Sendeventtoactorsinbox_with_event;
        frame->explosion.type = ePerceptionType_Sound_Explosion;
        frame->explosion.distance = 0.0f;
        frame->explosion.pos = frame->explosivePosition;
        frame->explosion.source = frame->alarmBox;
        frame->explosion.level = eInterestlevel_Dangerous;
        frame->explosion.dress = 0;
        frame->explosion.time = ScriptImports.Engine__Gettime();
        frame->explosion.info = ePerceptionInfo_NONE;
        frame->alarm.pData = (void *)&frame->explosion;
        frame->alarm.zmsg = MSG_perception;
        (*sendEventToActorsInBox)(variables->alarmBox, frame->alarm);
    }
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
