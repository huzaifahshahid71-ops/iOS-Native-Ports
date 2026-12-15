#include "openblood/decompiled.h"
#include "Alllevels/Levelcontrol.h"

#define M02_M02_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        s32 levelFlags; \
        struct { \
            u8 alarmActive : 1; \
            u8 flag4_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 alarmSoundHandle; \
    REF bunnyTarget; \
    REF importedRef10; \
    REF importedRef14; \
    REF importedRef18; \
    REF importedRef1C; \
    REF laser; \
    REF importedRef24; \
    REF firstAlarmDevice; \
    REF secondAlarmDevice; \
    REF thirdAlarmDevice; \
    REF turnAlarmOffAction; \
    REF turnAlarmOnAction; \
    REF alarmSwitch; \
    REF alarmListener; \
    REF fourthAlarmDevice; \
    s32 geomRef; \
    REF utilityBoxScript; \
    REF importedRef50; \
    s32 resourceId; \
    REF laserBeams;

typedef struct {
    M02_M02_LEVELCONTROL_VARIABLES
} M02_M02_Levelcontrol_Variables;
typedef char check_m02_m02_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Levelcontrol_Variables) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 enable;
    u8 unknown15[3];
    u32 box;
    union {
        struct {
            s16 messageId;
            u8 unknown1E[2];
            void *messageData;
        };
        ZSC_EVENT event;
    };
} M02_M02_Levelcontrol_SendEventToActorsInBox_Frame;
typedef char check_m02_m02_levelcontrol_sendeventtoactorsinbox_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Levelcontrol_SendEventToActorsInBox_Frame) == 0x24) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M02_M02_Levelcontrol_LaserAlarmSoundState_run_fc;
const STATECONTROLLER M02_M02_Levelcontrol_LaserAlarmSoundState;
const FUNCTIONCONTROLLER M02_M02_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Levelcontrol_SendEventToActorsInBox_fc;
const FUNCTIONCONTROLLER M02_M02_Levelcontrol_DeactivateLaserState_run_fc;
const STATECONTROLLER M02_M02_Levelcontrol_DeactivateLaserState;
const FUNCTIONCONTROLLER M02_M02_Levelcontrol_root_run_fc;
const STATECONTROLLER M02_M02_Levelcontrol_root;
f32 M02_M02_Levelcontrol_LaserAlarmSoundState_run(ScriptState *pSS);
f32 M02_M02_Levelcontrol_root_enter(ScriptState *pSS);
f32 M02_M02_Levelcontrol_SendEventToActorsInBox(ScriptState *pSS);
void M02_M02_Levelcontrol_Imports(ScriptState *pSS);
void M02_M02_Levelcontrol_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Levelcontrol_on_m02_bunnytarget(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Levelcontrol_on_m02_guardturnlaseron(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Levelcontrol_on_m02_laserbeamalarm(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Levelcontrol_on_m02_laserbeamalarmoff(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Levelcontrol_on_m02_laserbeamalarmon(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Levelcontrol_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Levelcontrol_DeactivateLaserState_run(ScriptState *pSS);
void M02_M02_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Levelcontrol_root_run(ScriptState *pSS);
void M02_M02_Levelcontrol_StaticImports(ScriptState *pSS);
void M02_M02_Levelcontrol_Initialize(void);
void M02_M02_Levelcontrol_UnpackResources(ScriptState *pSS);
void M02_M02_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

static const STATECONTROLLER *const M02_M02_Levelcontrol_virtual_states[] = { &M02_M02_Levelcontrol_LaserAlarmSoundState };
const FUNCTIONCONTROLLER M02_M02_Levelcontrol_LaserAlarmSoundState_run_fc = { M02_M02_Levelcontrol_LaserAlarmSoundState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Levelcontrol_root_enter_fc = { M02_M02_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M02_M02_Levelcontrol_SendEventToActorsInBox_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M02_M02_Levelcontrol_SendEventToActorsInBox_Frame, messageId), SC_MEMBER_END(M02_M02_Levelcontrol_SendEventToActorsInBox_Frame, messageData), FIXUP_END };
const FUNCTIONCONTROLLER M02_M02_Levelcontrol_SendEventToActorsInBox_fc = { M02_M02_Levelcontrol_SendEventToActorsInBox, sizeof(M02_M02_Levelcontrol_SendEventToActorsInBox_Frame), SC_LOCALS_SIZE(M02_M02_Levelcontrol_SendEventToActorsInBox_Frame, messageId), M02_M02_Levelcontrol_SendEventToActorsInBox_fc_strings };
const FUNCTIONCONTROLLER M02_M02_Levelcontrol_DeactivateLaserState_run_fc = { M02_M02_Levelcontrol_DeactivateLaserState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Levelcontrol_root_run_fc = { M02_M02_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M02_M02_Levelcontrol_root = { &M02_M02_Levelcontrol_root_run_fc, &M02_M02_Levelcontrol_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Levelcontrol_root, 0 };
const STATECONTROLLER M02_M02_Levelcontrol_LaserAlarmSoundState = { &M02_M02_Levelcontrol_LaserAlarmSoundState_run_fc, 0, 0, 0, 0, 2, 2, &M02_M02_Levelcontrol_root, 0 };
const STATECONTROLLER M02_M02_Levelcontrol_DeactivateLaserState = { &M02_M02_Levelcontrol_DeactivateLaserState_run_fc, 0, 0, 0, 0, 2, 2, &M02_M02_Levelcontrol_root, 0 };
static const SCRIPTIMPORT M02_M02_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M02_M02_Levelcontrol = {
    "M02_M02_Levelcontrol",
    sizeof(M02_M02_Levelcontrol_Variables),
    0x0,
    &M02_M02_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    M02_M02_Levelcontrol_virtual_states,
    M02_M02_Levelcontrol_ProcessMessage,
    M02_M02_Levelcontrol_Initialize,
    M02_M02_Levelcontrol_statics,
    M02_M02_Levelcontrol_Imports,
    M02_M02_Levelcontrol_StaticImports,
    M02_M02_Levelcontrol_UnpackResources,
    M02_M02_Levelcontrol_UnpackStaticResources,
    M02_M02_Levelcontrol_properties
};

f32 M02_M02_Levelcontrol_LaserAlarmSoundState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if (pScriptVariables->alarmSoundHandle == 0 && (pScriptVariables->levelFlags & 1)) {
            pScriptVariables->alarmSoundHandle = ScriptImports.Audio__Playsound3D(pScriptVariables->resourceId, pScriptVariables->geomRef);
        }
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
        ScriptImports.Audio__Stopsound(pScriptVariables->alarmSoundHandle);
        pScriptVariables->alarmSoundHandle = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Levelcontrol_DeactivateLaserState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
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

f32 M02_M02_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Levelcontrol_Variables *pScriptVariables;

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
        pScriptVariables->alarmSoundHandle = 0;
        pScriptVariables->flag4_1 = 0;
        pScriptVariables->alarmActive = 1;
        SF.SendCommand(pScriptVariables->turnAlarmOnAction, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(pScriptVariables->turnAlarmOffAction, MSG_actionshow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        SF.SendCommand(pScriptVariables->firstAlarmDevice, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        SF.SendCommand(pScriptVariables->thirdAlarmDevice, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        SF.SendCommand(pScriptVariables->secondAlarmDevice, MSG_activate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 7)) {
            break;
        }
        return 0.0f;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Levelcontrol_SendEventToActorsInBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Levelcontrol_SendEventToActorsInBox_Frame *frame;
    volatile M02_M02_Levelcontrol_SendEventToActorsInBox_Frame *vframe;
    s16 messageId;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Levelcontrol_SendEventToActorsInBox_Frame *)pFrame;
    vframe = (volatile M02_M02_Levelcontrol_SendEventToActorsInBox_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->enable & 1) {
            vframe->messageData = 0;
            messageId = MSG_unpausescript;
send_box_event:
            vframe->messageId = messageId;
            ScriptImports.Actorcommunication__Sendeventtoactorsinbox2_with_event(vframe->box, vframe->event);
            break;
        }
        vframe->messageData = 0;
        messageId = MSG_pausescript;
        goto send_box_event;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Levelcontrol_Imports(ScriptState *pSS) {
    M02_M02_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->alarmListener, sizeof(pScriptVariables->alarmListener));
    SF.Input(&pScriptVariables->laserBeams, sizeof(pScriptVariables->laserBeams));
    SF.Input(&pScriptVariables->thirdAlarmDevice, sizeof(pScriptVariables->thirdAlarmDevice));
    SF.Input(&pScriptVariables->secondAlarmDevice, sizeof(pScriptVariables->secondAlarmDevice));
    SF.Input(&pScriptVariables->turnAlarmOnAction, sizeof(pScriptVariables->turnAlarmOnAction));
    SF.Input(&pScriptVariables->turnAlarmOffAction, sizeof(pScriptVariables->turnAlarmOffAction));
    SF.Input(&pScriptVariables->laser, sizeof(pScriptVariables->laser));
    SF.Input(&pScriptVariables->firstAlarmDevice, sizeof(pScriptVariables->firstAlarmDevice));
    SF.Input(&pScriptVariables->resourceId, sizeof(pScriptVariables->resourceId));
    SF.Input(&pScriptVariables->geomRef, sizeof(pScriptVariables->geomRef));
    SF.Input(&pScriptVariables->bunnyTarget, sizeof(pScriptVariables->bunnyTarget));
    SF.Input(&pScriptVariables->alarmSwitch, sizeof(pScriptVariables->alarmSwitch));
    SF.Input(&pScriptVariables->importedRef24, sizeof(pScriptVariables->importedRef24));
    SF.Input(&pScriptVariables->importedRef1C, sizeof(pScriptVariables->importedRef1C));
    SF.Input(&pScriptVariables->utilityBoxScript, sizeof(pScriptVariables->utilityBoxScript));
    SF.Input(&pScriptVariables->importedRef14, sizeof(pScriptVariables->importedRef14));
    SF.Input(&pScriptVariables->importedRef10, sizeof(pScriptVariables->importedRef10));
    SF.Input(&pScriptVariables->importedRef18, sizeof(pScriptVariables->importedRef18));
    SF.Input(&pScriptVariables->importedRef50, sizeof(pScriptVariables->importedRef50));
    SF.Input(&pScriptVariables->fourthAlarmDevice, sizeof(pScriptVariables->fourthAlarmDevice));
}

void M02_M02_Levelcontrol_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendScriptCommand(((M02_M02_Levelcontrol_Variables *)pSS->m_pScriptVariables)->utilityBoxScript, MSG_tvoff, NULL, pSS->m_rThis);
}

void M02_M02_Levelcontrol_on_m02_bunnytarget(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Zhm3Actor__Changemapiconandcharactertype(((M02_M02_Levelcontrol_Variables *)pSS->m_pScriptVariables)->bunnyTarget, eCharacterType_Target, 0);
}

void M02_M02_Levelcontrol_on_m02_guardturnlaseron(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 self;

    self = pSS->m_rThis;
    SF.SendCommand(self, MSG_m02_laserbeamalarmon, NULL, self);
}

void M02_M02_Levelcontrol_on_m02_laserbeamalarm(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    ScriptStateTransitionFrame *change = SF.Alloc(sizeof(*change));
    s32 beam;

    if (change == NULL) {
        ZDebugBreak();
    }
    SF.SendCommand(variables->alarmListener, MSG_m02_laserbeamalarmon, NULL, pSS->m_rThis);
    beam = 0;
    for (;;) {
        REF laserBeam;
        if (beam >= ScriptImports.Zlist__Getcount(variables->laserBeams)) {
            break;
        }
        laserBeam = ScriptImports.Zlist__Getref(variables->laserBeams, beam);
        SF.SendCommand(laserBeam, MSG_m02_laserbeamalarmon, NULL, pSS->m_rThis);
        beam++;
    }
    change->target = &M02_M02_Levelcontrol_LaserAlarmSoundState;
    __ob_rt_call_state(pSS, &change->header, 4, &__ob_rt_change_state);
    SF.Free(change);
}

void M02_M02_Levelcontrol_on_m02_laserbeamalarmoff(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Levelcontrol_Variables *variables = pSS->m_pScriptVariables;
    s32 beam;

    SF.SendCommand(variables->alarmSwitch, MSG_activate, NULL, pSS->m_rThis);
    variables->alarmActive = 0;
    beam = 0;
    for (;;) {
        REF laserBeam;
        if (beam >= ScriptImports.Zlist__Getcount(variables->laserBeams)) {
            break;
        }
        laserBeam = ScriptImports.Zlist__Getref(variables->laserBeams, beam);
        SF.SendCommand(laserBeam, MSG_m02_laserbeamalarmoff, NULL, pSS->m_rThis);
        beam++;
    }
    SF.SendCommand(variables->thirdAlarmDevice, MSG_deactivate, NULL, pSS->m_rThis);
    SF.SendCommand(variables->secondAlarmDevice, MSG_deactivate, NULL, pSS->m_rThis);
    SF.SendCommand(variables->turnAlarmOffAction, MSG_actionhide, NULL, pSS->m_rThis);
    SF.SendCommand(variables->turnAlarmOnAction, MSG_actionshow, NULL, pSS->m_rThis);
    SF.SendCommand(variables->firstAlarmDevice, MSG_deactivate, NULL, pSS->m_rThis);
    SF.SendCommand(variables->fourthAlarmDevice, MSG_deactivate, NULL, pSS->m_rThis);
    SF.SendCommand(variables->alarmListener, MSG_hm_turnedalarmoff, NULL, pSS->m_rThis);
}

void M02_M02_Levelcontrol_on_m02_laserbeamalarmon(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.SendCommand(pScriptVariables->alarmSwitch, MSG_activate, NULL, pSS->m_rThis);
    pScriptVariables->alarmActive = 1;
    SF.SendCommand(pScriptVariables->thirdAlarmDevice, MSG_activate, NULL, pSS->m_rThis);
    SF.SendCommand(pScriptVariables->secondAlarmDevice, MSG_activate, NULL, pSS->m_rThis);
    SF.SendCommand(pScriptVariables->turnAlarmOnAction, MSG_actionhide, NULL, pSS->m_rThis);
    SF.SendCommand(pScriptVariables->turnAlarmOffAction, MSG_actionshow, NULL, pSS->m_rThis);
    SF.SendCommand(pScriptVariables->firstAlarmDevice, MSG_activate, NULL, pSS->m_rThis);
    SF.SendCommand(pScriptVariables->fourthAlarmDevice, MSG_activate, NULL, pSS->m_rThis);
    SF.SendCommand(pScriptVariables->alarmListener, MSG_hm_turnedalarmon, NULL, pSS->m_rThis);
}

void M02_M02_Levelcontrol_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendScriptCommand(((M02_M02_Levelcontrol_Variables *)pSS->m_pScriptVariables)->utilityBoxScript, MSG_tvon, NULL, pSS->m_rThis);
}

f32 M02_M02_Levelcontrol_DeactivateLaserState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 30.0f;
    case 2:
        SF.SendCommand(pScriptVariables->laser, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
        break;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 3:
        break;
    }
    pFrame->m_lFunctionIndex = 1;
    if (SF.CheckTimeout()) {
        return 0.0f;
    } else {
        goto resume;
    }
}

void M02_M02_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_breakutilbox:
        M02_M02_Levelcontrol_on_breakutilbox(pSS, msg, pData);
        return;
    case MSG_m02_laserbeamalarm:
        M02_M02_Levelcontrol_on_m02_laserbeamalarm(pSS, msg, pData);
        return;
    case MSG_utilboxrepaired:
        M02_M02_Levelcontrol_on_utilboxrepaired(pSS, msg, pData);
        return;
    case MSG_m02_guardturnlaseron:
        M02_M02_Levelcontrol_on_m02_guardturnlaseron(pSS, msg, pData);
        return;
    case MSG_m02_laserbeamalarmoff:
        M02_M02_Levelcontrol_on_m02_laserbeamalarmoff(pSS, msg, pData);
        return;
    case MSG_m02_laserbeamalarmon:
        M02_M02_Levelcontrol_on_m02_laserbeamalarmon(pSS, msg, pData);
        return;
    case MSG_m02_bunnytarget:
        M02_M02_Levelcontrol_on_m02_bunnytarget(pSS, msg, pData);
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

f32 M02_M02_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Levelcontrol_DeactivateLaserState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M02_M02_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M02_M02_Levelcontrol_Initialize(void) {
}

void M02_M02_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
