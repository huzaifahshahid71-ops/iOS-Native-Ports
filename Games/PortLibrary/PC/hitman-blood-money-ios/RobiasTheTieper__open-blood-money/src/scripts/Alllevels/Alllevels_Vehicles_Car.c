#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "payloads.h"
#include "Alllevels/Vehicles_Car.h"


typedef struct {
    LocalVarEntry header;
    u8 initDirPos : 1;
    u8 : 7;
    u8 pad15[3];
    REF path;
    v3 endPoint;
} CarFollowPathFrame;

typedef struct {
    LocalVarEntry header;
    u8 initDirPos : 1;
    u8 : 7;
    u8 pad15[3];
    REF path;
} CarSetPathArgs;

typedef struct {
    LocalVarEntry header;
    v3 destination;
} CarMoveToArgs;

typedef struct {
    REF path;
    f32 speedMultiplier;
    u8 initDirPos;
    REF notifyOnFinish;
} CarFollowPathMessage;

const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_FollowPath_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_FollowPathState_run_fc;
const STATECONTROLLER Alllevels_Vehicles_Car_FollowPathState;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_IdleState_run_fc;
const STATECONTROLLER Alllevels_Vehicles_Car_IdleState;
extern const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_MoveCarToAndWait_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_root_run_fc;
const STATECONTROLLER Alllevels_Vehicles_Car_root;
extern const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_SetCarPath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_SetCarSpeedMultiplier_fc;
f32 Alllevels_Vehicles_Car_root_enter(ScriptState *pSS);
#ifndef ALLLEVELS_CAR_PATH_HELPERS_IN_HUMAN_AND_SUPPORT
f32 Alllevels_Vehicles_Car_FollowPath(ScriptState *pSS);
#endif
f32 Alllevels_Vehicles_Car_FollowPathState_run(ScriptState *pSS);
void Alllevels_Vehicles_Car_Imports(ScriptState *pSS);
void Alllevels_Vehicles_Car_IdleState_on_car_follow_path(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Vehicles_Car_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Vehicles_Car_IdleState_run(ScriptState *pSS);
void Alllevels_Vehicles_Car_on_hitman_slow_box_enter(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Vehicles_Car_on_hitman_slow_box_exit(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Vehicles_Car_on_hitman_stop_box_enter(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Vehicles_Car_on_hitman_stop_box_exit(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Vehicles_Car_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Vehicles_Car_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Vehicles_Car_on_run_over_hitman(ScriptState *pSS, ZMSG msg, void *pData);
#ifndef ALLLEVELS_CAR_PATH_HELPERS_IN_HUMAN_AND_SUPPORT
f32 Alllevels_Vehicles_Car_MoveCarToAndWait(ScriptState *pSS);
#endif
void Alllevels_Vehicles_Car_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Vehicles_Car_root_run(ScriptState *pSS);
void Alllevels_Vehicles_Car_StaticImports(ScriptState *pSS);
void Alllevels_Vehicles_Car_Initialize(void);
#ifndef ALLLEVELS_CAR_PATH_HELPERS_IN_HUMAN_AND_SUPPORT
f32 Alllevels_Vehicles_Car_SetCarPath(ScriptState *pSS);
f32 Alllevels_Vehicles_Car_SetCarSpeedMultiplier(ScriptState *pSS);
#endif
void Alllevels_Vehicles_Car_UnpackResources(ScriptState *pSS);
void Alllevels_Vehicles_Car_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_root_enter_fc = { Alllevels_Vehicles_Car_root_enter, sizeof(Alllevels_Vehicles_Car_root_enter_Frame), SC_LOCALS_SIZE(Alllevels_Vehicles_Car_root_enter_Frame, seatIndex), 0 };
#ifndef ALLLEVELS_CAR_PATH_HELPERS_IN_HUMAN_AND_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_FollowPath_fc = { Alllevels_Vehicles_Car_FollowPath, sizeof(Alllevels_Vehicles_Car_FollowPath_Frame), SC_LOCALS_SIZE(Alllevels_Vehicles_Car_FollowPath_Frame, endPoint), 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_FollowPathState_run_fc = { Alllevels_Vehicles_Car_FollowPathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_IdleState_run_fc = { Alllevels_Vehicles_Car_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
#ifndef ALLLEVELS_CAR_PATH_HELPERS_IN_HUMAN_AND_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_MoveCarToAndWait_fc = { Alllevels_Vehicles_Car_MoveCarToAndWait, sizeof(Alllevels_Vehicles_Car_MoveCarToAndWait_Frame), 0, 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_root_run_fc = { Alllevels_Vehicles_Car_root_run, sizeof(LocalVarEntry), 0, 0 };
#ifndef ALLLEVELS_CAR_PATH_HELPERS_IN_HUMAN_AND_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_SetCarPath_fc = { Alllevels_Vehicles_Car_SetCarPath, sizeof(Alllevels_Vehicles_Car_SetCarPath_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_SetCarSpeedMultiplier_fc = { Alllevels_Vehicles_Car_SetCarSpeedMultiplier, sizeof(Alllevels_Vehicles_Car_SetCarSpeedMultiplier_Frame), 0, 0 };
#endif
const STATECONTROLLER Alllevels_Vehicles_Car_root = { &Alllevels_Vehicles_Car_root_run_fc, &Alllevels_Vehicles_Car_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER Alllevels_Vehicles_Car_FollowPathState = { &Alllevels_Vehicles_Car_FollowPathState_run_fc, 0, 0, 0, 0, 2, 1, &Alllevels_Vehicles_Car_root, 0 };
const STATECONTROLLER Alllevels_Vehicles_Car_IdleState = { &Alllevels_Vehicles_Car_IdleState_run_fc, 0, 0, Alllevels_Vehicles_Car_IdleState_messages, 0, 2, 1, &Alllevels_Vehicles_Car_root, 0 };
static const SCRIPTIMPORT Alllevels_Vehicles_Car_properties[] = { { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Vehicles_Car_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Vehicles_Car = {
    "Alllevels_Vehicles_Car",
    sizeof(Alllevels_Vehicles_Car_Variables),
    0x0,
    &Alllevels_Vehicles_Car_root,
    0,
    0,
    Alllevels_Vehicles_Car_ProcessMessage,
    Alllevels_Vehicles_Car_Initialize,
    Alllevels_Vehicles_Car_statics,
    Alllevels_Vehicles_Car_Imports,
    Alllevels_Vehicles_Car_StaticImports,
    Alllevels_Vehicles_Car_UnpackResources,
    Alllevels_Vehicles_Car_UnpackStaticResources,
    Alllevels_Vehicles_Car_properties
};

f32 Alllevels_Vehicles_Car_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_root_enter_Frame *frame;
    volatile Alllevels_Vehicles_Car_root_enter_Frame *vframe;
    Alllevels_Vehicles_Car_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Vehicles_Car_root_enter_Frame *)pFrame;
    vframe = (volatile Alllevels_Vehicles_Car_root_enter_Frame *)pFrame;
    vars = (Alllevels_Vehicles_Car_Variables *)pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->engineSoundHandle = 0;
        vars->pathFinished = 0;
        vars->animEnded = 1;
        vars->hitmanInSlowBox = 0;
        vars->followingPath = 0;
        vars->poseInFrontLeft = ScriptImports.Zcar__Getposobj(pSS->m_rThis, "Pose_In_Front_Left");
        vars->poseInFrontRight = ScriptImports.Zcar__Getposobj(pSS->m_rThis, "Pose_In_Front_Right");
        vars->poseInBackLeft = ScriptImports.Zcar__Getposobj(pSS->m_rThis, "Pose_In_Back_Left");
        vars->poseInBackRight = ScriptImports.Zcar__Getposobj(pSS->m_rThis, "Pose_In_Back_Right");
        vars->poseOutFrontLeft = ScriptImports.Zcar__Getposobj(pSS->m_rThis, "Pose_Out_Front_Left");
        vars->poseOutFrontRight = ScriptImports.Zcar__Getposobj(pSS->m_rThis, "Pose_Out_Front_Right");
        vars->poseOutBackLeft = ScriptImports.Zcar__Getposobj(pSS->m_rThis, "Pose_Out_Back_Left");
        vars->poseOutBackRight = ScriptImports.Zcar__Getposobj(pSS->m_rThis, "Pose_Out_Back_Right");
        vars->animInFrontLeft = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Limo_In_Left_Front");
        vars->animInFrontRight = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Limo_In_Right_Front");
        vars->animInBackLeft = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Limo_In_Left_Back");
        vars->animInBackRight = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Limo_In_Right_Back");
        vars->animOutFrontLeft = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Limo_Out_Left_Front");
        vars->animOutFrontRight = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Limo_Out_Right_Front");
        vars->animOutBackLeft = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Limo_Out_Left_Back");
        vars->animOutBackRight = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Limo_Out_Right_Back");
        frame->seatIndex = 0;
        for (;;) {
        case 2:
        case 4:
            if (vframe->seatIndex >= 4) {
                return __ob_rt_return(pSS);
            }
            vars->seatOccupied[vframe->seatIndex] = 0;
        case 3:
            frame->seatIndex = vframe->seatIndex + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        break;
    }
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_CAR_PATH_HELPERS_IN_HUMAN_AND_SUPPORT
typedef union {
    Alllevels_Vehicles_Car_MoveCarToAndWait_Frame Alllevels_Vehicles_Car_MoveCarToAndWait;
    Alllevels_Vehicles_Car_SetCarPath_Frame Alllevels_Vehicles_Car_SetCarPath;
} Alllevels_Vehicles_Car_FollowPath_Children;

f32 Alllevels_Vehicles_Car_FollowPath(ScriptState *pSS) {
    volatile CarSetPathArgs *setPathArgs;
    volatile CarMoveToArgs *moveToArgs;
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    CarFollowPathFrame *frame;
    volatile CarFollowPathFrame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (CarFollowPathFrame *)pFrame;
    vframe = (volatile CarFollowPathFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(Alllevels_Vehicles_Car_FollowPath_Children));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Vehicles_Car_FollowPath_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        setPathArgs = (volatile CarSetPathArgs *)pFrame->m_pNextVariables;
        setPathArgs->path = vframe->path;
        setPathArgs->initDirPos = vframe->initDirPos;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Vehicles_Car_SetCarPath_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zcar__Getpathendpoint(&frame->endPoint, pSS->m_rThis);
        moveToArgs = (volatile CarMoveToArgs *)pFrame->m_pNextVariables;
        moveToArgs->destination = vframe->endPoint;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Vehicles_Car_MoveCarToAndWait_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
#endif

typedef union {
    Alllevels_Vehicles_Car_FollowPath_Frame Alllevels_Vehicles_Car_FollowPath;
    Alllevels_Vehicles_Car_SetCarSpeedMultiplier_Frame Alllevels_Vehicles_Car_SetCarSpeedMultiplier;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Vehicles_Car_FollowPathState_run_Children;

f32 Alllevels_Vehicles_Car_FollowPathState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    REF notifyTarget;
    Alllevels_Vehicles_Car_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(Alllevels_Vehicles_Car_FollowPathState_run_Children));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Vehicles_Car_FollowPathState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->followingPath = 0;
        ((volatile Alllevels_Vehicles_Car_SetCarSpeedMultiplier_Frame *)pFrame->m_pNextVariables)->speedMultiplier = vars->speedMultiplier;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Vehicles_Car_SetCarSpeedMultiplier_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Vehicles_Car_FollowPath_Frame *args = (volatile Alllevels_Vehicles_Car_FollowPath_Frame *)pFrame->m_pNextVariables;
        args->path = vars->path;
        args->initDirPos = (vars->carFlags >> 1);
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Vehicles_Car_FollowPath_fc);
        return SC_CONTINUE;
    case 3:
        notifyTarget = vars->notifyOnFinish;
        if (notifyTarget != 0) {
            SF.SendCommand(notifyTarget, MSG_car_path_finished, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Vehicles_Car_IdleState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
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

void Alllevels_Vehicles_Car_Imports(ScriptState *pSS) {
    Alllevels_Vehicles_Car_Variables *vars = pSS->m_pScriptVariables;

    SF.Input(&vars->linkedObject, sizeof(vars->linkedObject));
    SF.Input(&vars->engineSound, sizeof(vars->engineSound));
}

void Alllevels_Vehicles_Car_IdleState_on_car_follow_path(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 flags;
    Alllevels_Vehicles_Car_Variables *vars;
    const CarFollowPathMessage *request;

    vars = pSS->m_pScriptVariables;
    request = (const CarFollowPathMessage *)pData;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    vars->path = request->path;
    vars->speedMultiplier = request->speedMultiplier;
    flags = (vars->carFlags & ~CAR_FLAG_INIT_DIR_POS) | ((request->initDirPos & 1) * CAR_FLAG_INIT_DIR_POS);
    vars->carFlags = flags;
    vars->notifyOnFinish = request->notifyOnFinish;
    if (!(flags & CAR_FLAG_HITMAN_IN_BOX)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Vehicles_Car_FollowPathState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    } else {
        vars->carFlags = flags | CAR_FLAG_FOLLOWING_PATH;
    }
    SF.Free(stateFrame);
}

void Alllevels_Vehicles_Car_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_car_follow_path:
        Alllevels_Vehicles_Car_IdleState_on_car_follow_path(pSS, msg, pData);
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

f32 Alllevels_Vehicles_Car_IdleState_run(ScriptState *pSS) {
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

void Alllevels_Vehicles_Car_on_hitman_slow_box_enter(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 flags;
    Alllevels_Vehicles_Car_Variables *vars;

    vars = pSS->m_pScriptVariables;
    flags = vars->carFlags | CAR_FLAG_HITMAN_IN_BOX;
    vars->carFlags = flags;
    if (!(flags & CAR_FLAG_PATH_FINISHED)) {
        ScriptImports.Zcar__Settargetspeedmultiplier(pSS->m_rThis, 0.2f, 2.0f);
        if (vars->engineSoundHandle == 0) {
            vars->engineSoundHandle = ScriptImports.Audio__Playsound3D(vars->engineSound, pSS->m_rThis);
        }
    }
}

void Alllevels_Vehicles_Car_on_hitman_slow_box_exit(ScriptState *pSS, ZMSG msg, void *pData) {
    REF selfRef;
    s32 flags;
    Alllevels_Vehicles_Car_Variables *vars;

    vars = pSS->m_pScriptVariables;
    flags = vars->carFlags;
    vars->engineSoundHandle = 0;
    vars->carFlags = flags & ~CAR_FLAG_HITMAN_IN_BOX;
    if (!(flags & CAR_FLAG_PATH_FINISHED)) {
        selfRef = pSS->m_rThis;
        ScriptImports.Zcar__Settargetspeedmultiplier(selfRef, 1.0f, 1.0f);
    }
}

void Alllevels_Vehicles_Car_on_hitman_stop_box_enter(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 flags;
    Alllevels_Vehicles_Car_Variables *vars;

    vars = pSS->m_pScriptVariables;
    flags = vars->carFlags | CAR_FLAG_HITMAN_IN_BOX;
    vars->carFlags = flags;
    if (!(flags & CAR_FLAG_PATH_FINISHED)) {
        ScriptImports.Zcar__Tempstop(pSS->m_rThis, 0.0f);
        if (vars->engineSoundHandle == 0) {
            vars->engineSoundHandle = ScriptImports.Audio__Playsound3D(vars->engineSound, pSS->m_rThis);
        }
    }
}

void Alllevels_Vehicles_Car_on_hitman_stop_box_exit(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 flags;
    Alllevels_Vehicles_Car_Variables *vars;

    vars = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    flags = vars->carFlags;
    vars->engineSoundHandle = 0;
    vars->carFlags = flags & ~CAR_FLAG_HITMAN_IN_BOX;
    if (!(flags & CAR_FLAG_PATH_FINISHED)) {
        ScriptImports.Zcar__Continue_(pSS->m_rThis);
    } else if (flags & CAR_FLAG_FOLLOWING_PATH) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Vehicles_Car_FollowPathState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void Alllevels_Vehicles_Car_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_lnkanimend_Payload *payload = pData;
    Alllevels_Vehicles_Car_Variables *vars = pSS->m_pScriptVariables;

    if (vars->activeAnimId == payload->animId) {
        vars->animEnded = 1;
    }
}

void Alllevels_Vehicles_Car_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Vehicles_Car_Variables *vars = pSS->m_pScriptVariables;

    vars->pathFinished = 1;
}

void Alllevels_Vehicles_Car_on_run_over_hitman(ScriptState *pSS, ZMSG msg, void *pData) {
    const Alllevels_Vehicles_Car_Variables *vars = pSS->m_pScriptVariables;

    if (!(vars->carFlags & CAR_FLAG_PATH_FINISHED)) {
        ScriptImports.Zcar__Hithitman(pSS->m_rThis);
    }
}

#ifndef ALLLEVELS_CAR_PATH_HELPERS_IN_HUMAN_AND_SUPPORT
f32 Alllevels_Vehicles_Car_MoveCarToAndWait(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_MoveCarToAndWait_Frame *frame;
    Alllevels_Vehicles_Car_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Vehicles_Car_MoveCarToAndWait_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->pathFinished = 0;
        ScriptImports.Zcar__Moveto(pSS->m_rThis, &frame->destination, 1);
    case 2:
        if (!(vars->carFlags & CAR_FLAG_PATH_FINISHED) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
    }
    return __ob_rt_return(pSS);
}
#endif

void Alllevels_Vehicles_Car_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Vehicles_Car_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_run_over_hitman:
        Alllevels_Vehicles_Car_on_run_over_hitman(pSS, msg, pData);
        return;
    case MSG_pathfinished:
        Alllevels_Vehicles_Car_on_pathfinished(pSS, msg, pData);
        return;
    case MSG_hitman_slow_box_exit:
        Alllevels_Vehicles_Car_on_hitman_slow_box_exit(pSS, msg, pData);
        return;
    case MSG_hitman_stop_box_exit:
        Alllevels_Vehicles_Car_on_hitman_stop_box_exit(pSS, msg, pData);
        return;
    case MSG_hitman_slow_box_enter:
        Alllevels_Vehicles_Car_on_hitman_slow_box_enter(pSS, msg, pData);
        return;
    case MSG_hitman_stop_box_enter:
        Alllevels_Vehicles_Car_on_hitman_stop_box_enter(pSS, msg, pData);
        return;
    }
    return;
}

f32 Alllevels_Vehicles_Car_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(Alllevels_Vehicles_Car_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Vehicles_Car_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Vehicles_Car_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Vehicles_Car_StaticImports(ScriptState *pSS) {
}

void Alllevels_Vehicles_Car_Initialize(void) {
}

#ifndef ALLLEVELS_CAR_PATH_HELPERS_IN_HUMAN_AND_SUPPORT
f32 Alllevels_Vehicles_Car_SetCarPath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile CarSetPathArgs *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile CarSetPathArgs *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zcar__Setpath(pSS->m_rThis, frame->path, frame->initDirPos);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Vehicles_Car_SetCarSpeedMultiplier(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Vehicles_Car_SetCarSpeedMultiplier_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile Alllevels_Vehicles_Car_SetCarSpeedMultiplier_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zcar__Setspeedmultiplier(pSS->m_rThis, frame->speedMultiplier);
    }
    return __ob_rt_return(pSS);
}
#endif

void Alllevels_Vehicles_Car_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Vehicles_Car_UnpackStaticResources(ScriptState *pSS) {
}
