#include "openblood/decompiled.h"

#define M05_M05_BACKUPCONTROLLER_VARIABLES \
    u32 firstCar; \
    REF secondCar; \
    s32 firstCarPath; \
    s32 secondCarPath; \
    REF firstGate; \
    REF secondGate; \
    REF pos; \
    REF target;

typedef struct {
    M05_M05_BACKUPCONTROLLER_VARIABLES
} M05_M05_Backupcontroller_Variables;
typedef char check_m05_m05_backupcontroller_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Backupcontroller_Variables) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 stopDist;
} M05_M05_Backupcontroller_StopCar_Frame;
typedef char check_m05_m05_backupcontroller_stopcar_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Backupcontroller_StopCar_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF car;
    REF carScript;
} M05_M05_Backupcontroller_StopCarOfVehicle_Frame;
typedef char check_m05_m05_backupcontroller_stopcarofvehicle_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Backupcontroller_StopCarOfVehicle_Frame) == 0x1c) ? 1 : -1];

const FUNCTIONCONTROLLER M05_M05_Backupcontroller_StopCar_fc;
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_state1_run_fc;
const STATECONTROLLER M05_M05_Backupcontroller_state1;
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_root_run_fc;
const STATECONTROLLER M05_M05_Backupcontroller_root;
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_BackupArrivesState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_BackupArrivesState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_BackupArrivesState_run_fc;
const STATECONTROLLER M05_M05_Backupcontroller_BackupArrivesState;
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_StopCarOfVehicle_fc;
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_StopBothCars_fc;
f32 M05_M05_Backupcontroller_StopCar(ScriptState *pSS);
f32 M05_M05_Backupcontroller_root_enter(ScriptState *pSS);
void M05_M05_Backupcontroller_Imports(ScriptState *pSS);
f32 M05_M05_Backupcontroller_state1_run(ScriptState *pSS);
void M05_M05_Backupcontroller_on_m05_callforsupport(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Backupcontroller_on_m05_stopcars(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Backupcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Backupcontroller_root_run(ScriptState *pSS);
void M05_M05_Backupcontroller_StaticImports(ScriptState *pSS);
void M05_M05_Backupcontroller_Initialize(void);
f32 M05_M05_Backupcontroller_BackupArrivesState_enter(ScriptState *pSS);
f32 M05_M05_Backupcontroller_BackupArrivesState_destroy(ScriptState *pSS);
f32 M05_M05_Backupcontroller_BackupArrivesState_run(ScriptState *pSS);
f32 M05_M05_Backupcontroller_StopCarOfVehicle(ScriptState *pSS);
f32 M05_M05_Backupcontroller_StopBothCars(ScriptState *pSS);
void M05_M05_Backupcontroller_UnpackResources(ScriptState *pSS);
void M05_M05_Backupcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M05_M05_Backupcontroller_StopCar_fc = { M05_M05_Backupcontroller_StopCar, sizeof(M05_M05_Backupcontroller_StopCar_Frame), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_root_enter_fc = { M05_M05_Backupcontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_state1_run_fc = { M05_M05_Backupcontroller_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_root_run_fc = { M05_M05_Backupcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_BackupArrivesState_enter_fc = { M05_M05_Backupcontroller_BackupArrivesState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_BackupArrivesState_destroy_fc = { M05_M05_Backupcontroller_BackupArrivesState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_BackupArrivesState_run_fc = { M05_M05_Backupcontroller_BackupArrivesState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_StopCarOfVehicle_fc = { M05_M05_Backupcontroller_StopCarOfVehicle, sizeof(M05_M05_Backupcontroller_StopCarOfVehicle_Frame), SC_LOCALS_SIZE(M05_M05_Backupcontroller_StopCarOfVehicle_Frame, carScript), 0 };
const FUNCTIONCONTROLLER M05_M05_Backupcontroller_StopBothCars_fc = { M05_M05_Backupcontroller_StopBothCars, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Backupcontroller_root = { &M05_M05_Backupcontroller_root_run_fc, &M05_M05_Backupcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M05_M05_Backupcontroller_state1 = { &M05_M05_Backupcontroller_state1_run_fc, 0, 0, 0, 0, 2, 1, &M05_M05_Backupcontroller_root, 0 };
const STATECONTROLLER M05_M05_Backupcontroller_BackupArrivesState = { &M05_M05_Backupcontroller_BackupArrivesState_run_fc, &M05_M05_Backupcontroller_BackupArrivesState_enter_fc, &M05_M05_Backupcontroller_BackupArrivesState_destroy_fc, 0, 0, 2, 1, &M05_M05_Backupcontroller_root, 0 };
static const SCRIPTIMPORT M05_M05_Backupcontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Backupcontroller_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 id;
} M05_M05_Backupcontroller_BackupArrivesState_Variables;
typedef char check_m05_m05_backupcontroller_backuparrivesstate_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Backupcontroller_BackupArrivesState_Variables) == 0x4) ? 1 : -1];

const SCRIPTCREATOR __ob_script_M05_M05_Backupcontroller = {
    "M05_M05_Backupcontroller",
    sizeof(M05_M05_Backupcontroller_Variables),
    sizeof(M05_M05_Backupcontroller_BackupArrivesState_Variables),
    &M05_M05_Backupcontroller_root,
    0,
    0,
    M05_M05_Backupcontroller_ProcessMessage,
    M05_M05_Backupcontroller_Initialize,
    M05_M05_Backupcontroller_statics,
    M05_M05_Backupcontroller_Imports,
    M05_M05_Backupcontroller_StaticImports,
    M05_M05_Backupcontroller_UnpackResources,
    M05_M05_Backupcontroller_UnpackStaticResources,
    M05_M05_Backupcontroller_properties
};


f32 M05_M05_Backupcontroller_StopCar(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M05_M05_Backupcontroller_StopCar_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M05_M05_Backupcontroller_StopCar_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zcar__Stop(pSS->m_rThis, vframe->stopDist);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Backupcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Backupcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Showonmap(pScriptVariables->firstCar, 0);
        ScriptImports.Silevelcontrol__Showonmap(pScriptVariables->secondCar, 0);
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Backupcontroller_Imports(ScriptState *pSS) {
    M05_M05_Backupcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->pos, sizeof(pScriptVariables->pos));
    SF.Input(&pScriptVariables->target, sizeof(pScriptVariables->target));
    SF.Input(&pScriptVariables->firstCar, sizeof(pScriptVariables->firstCar));
    SF.Input(&pScriptVariables->firstCarPath, sizeof(pScriptVariables->firstCarPath));
    SF.Input(&pScriptVariables->secondCar, sizeof(pScriptVariables->secondCar));
    SF.Input(&pScriptVariables->secondCarPath, sizeof(pScriptVariables->secondCarPath));
    SF.Input(&pScriptVariables->firstGate, sizeof(pScriptVariables->firstGate));
    SF.Input(&pScriptVariables->secondGate, sizeof(pScriptVariables->secondGate));
}

f32 M05_M05_Backupcontroller_state1_run(ScriptState *pSS) {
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

void M05_M05_Backupcontroller_on_m05_callforsupport(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Backupcontroller_BackupArrivesState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M05_M05_Backupcontroller_on_m05_stopcars(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call_any(pSS, callFrame, 4, &M05_M05_Backupcontroller_StopBothCars_fc);
    SF.Free(callFrame);
}

void M05_M05_Backupcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_m05_callforsupport:
        M05_M05_Backupcontroller_on_m05_callforsupport(pSS, MSG_m05_callforsupport, pData);
        return;
    case MSG_m05_stopcars:
        M05_M05_Backupcontroller_on_m05_stopcars(pSS, MSG_m05_stopcars, pData);
        return;
    }
    return;
}

f32 M05_M05_Backupcontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Backupcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Backupcontroller_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M05_M05_Backupcontroller_StaticImports(ScriptState *pSS) {
}

void M05_M05_Backupcontroller_Initialize(void) {
}

f32 M05_M05_Backupcontroller_BackupArrivesState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Backupcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Showonmap(pScriptVariables->firstCar, 1);
        ScriptImports.Silevelcontrol__Showonmap(pScriptVariables->secondCar, 1);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Backupcontroller_BackupArrivesState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Backupcontroller_BackupArrivesState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Endeventcamera(pStateVariables->id);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Backupcontroller_BackupArrivesState_run(ScriptState *pSS) {
    ScriptCarFollowPath followPath;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    M05_M05_Backupcontroller_Variables *pScriptVariables;
    M05_M05_Backupcontroller_BackupArrivesState_Variables *pStateVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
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
        pFrame->m_lFunctionIndex = 2;
        return 10.0f;
    case 2:
        SF.SendCommand(pScriptVariables->firstGate, MSG_dooropen, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(pScriptVariables->secondGate, MSG_dooropen, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        followPath.path = pScriptVariables->firstCarPath;
        followPath.notifyOnFinish = 0;
        followPath.speedMultiplier = 2.0f;
        followPath.initDirPos = 0;
        SF.SendCommand(pScriptVariables->firstCar, MSG_car_follow_path, &followPath, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ScriptImports.Hm3Gui__Displaypipinfo("/M05/Info/BackupArrives");
        pStateVariables->id = ScriptImports.Silevelcontrol__Starteventcameralookatgeom(pScriptVariables->target, pScriptVariables->pos, eEventCameraPosition_DefaultPosition);
        pFrame->m_lFunctionIndex = 6;
        return 3.0f;
        return 0.0f;
    case 6:
        followPath.path = pScriptVariables->secondCarPath;
        followPath.notifyOnFinish = 0;
        followPath.speedMultiplier = 2.0f;
        followPath.initDirPos = 0;
        SF.SendCommand(pScriptVariables->secondCar, MSG_car_follow_path, &followPath, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 10.0f;
    case 8:
        SF.SendCommand(pScriptVariables->firstGate, MSG_doorforceclose, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        SF.SendCommand(pScriptVariables->secondGate, MSG_doorforceclose, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Backupcontroller_state1;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
        return 0.0f;
    case 11:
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

f32 M05_M05_Backupcontroller_StopCarOfVehicle(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF car;
        volatile REF carScript;
    } StopCarFrame;
    typedef char check_stop_car_frame[(sizeof(void *) != 4 || sizeof(StopCarFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        f32 stopDistance;
    } CarStopArguments;
    typedef char check_car_stop_arguments[(sizeof(void *) != 4 || sizeof(CarStopArguments) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    StopCarFrame *frame = (StopCarFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(CarStopArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(CarStopArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->carScript = SF.FindScriptStateByRef(frame->car, "alllevels.vehicles.car");
        ((volatile CarStopArguments *)pFrame->m_pNextVariables)->stopDistance = 0.0f;
        return __ob_rt_alien_call(pSS, frame->carScript, pFrame, 2, &M05_M05_Backupcontroller_StopCar_fc);
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Backupcontroller_StopBothCars(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Backupcontroller_StopCarOfVehicle_Frame *next;
    s32 clip;
    M05_M05_Backupcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Backupcontroller_StopCarOfVehicle_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Backupcontroller_StopCarOfVehicle_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        clip = pScriptVariables->firstCar;
        next = (M05_M05_Backupcontroller_StopCarOfVehicle_Frame *)pFrame->m_pNextVariables;
        next->car = clip;
        __ob_rt_call(pSS, pFrame, 2, &M05_M05_Backupcontroller_StopCarOfVehicle_fc);
        return SC_CONTINUE;
    case 2:
        clip = pScriptVariables->secondCar;
        next = (M05_M05_Backupcontroller_StopCarOfVehicle_Frame *)pFrame->m_pNextVariables;
        next->car = clip;
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Backupcontroller_StopCarOfVehicle_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Backupcontroller_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Backupcontroller_UnpackStaticResources(ScriptState *pSS) {
}
