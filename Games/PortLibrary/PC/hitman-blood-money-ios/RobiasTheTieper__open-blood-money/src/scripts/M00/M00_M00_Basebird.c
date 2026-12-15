#include "openblood/decompiled.h"
#include "M00_M00_Basebird.h"

extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_AddDestinationToList_fc;
extern const STATECONTROLLER Alllevels_Bird_FlockingFlightState;
extern const STATECONTROLLER Alllevels_Bird_StartFlyingState;
extern const FUNCTIONCONTROLLER Alllevels_Bird_WaitThenChooseNextBehavior_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_root_enter_fc;
extern const STATECONTROLLER Alllevels_Bird_LandedState;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PlayProximitySound_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Bird;
extern const STATECONTROLLER Alllevels_Bird_root;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PlayRandomStandingAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_StopSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_FallWhenShotDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_Land_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_ConfigureBoidFlocking_fc;
extern const STATECONTROLLER TerminateState;
void Alllevels_Bird_Imports(ScriptState *pSS);
extern REF Alllevels_Baseboid_savedHitman;

const FUNCTIONCONTROLLER M00_M00_Basebird_DieAndFallState_run_fc;
const STATECONTROLLER M00_M00_Basebird_DieAndFallState;
const FUNCTIONCONTROLLER M00_M00_Basebird_root_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Basebird_root_run_fc;
const STATECONTROLLER M00_M00_Basebird_root;
const FUNCTIONCONTROLLER M00_M00_Basebird_DieAndLand_fc;
const FUNCTIONCONTROLLER M00_M00_Basebird_FlyToNewPosition_fc;
const FUNCTIONCONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState_run_fc;
const STATECONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState;
void M00_M00_Basebird_DieAndFallState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Basebird_DieAndFallState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Basebird_DieAndFallState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Basebird_DieAndFallState_run(ScriptState *pSS);
f32 M00_M00_Basebird_root_enter(ScriptState *pSS);
void M00_M00_Basebird_Imports(ScriptState *pSS);
f32 M00_M00_Basebird_root_run(ScriptState *pSS);
void M00_M00_Basebird_StaticImports(ScriptState *pSS);
void M00_M00_Basebird_Initialize(void);
f32 M00_M00_Basebird_DieAndLand(ScriptState *pSS);
f32 M00_M00_Basebird_FlyToNewPosition(ScriptState *pSS);
f32 M00_M00_Basebird_FlyAwayFromHitmanState_enter(ScriptState *pSS);
f32 M00_M00_Basebird_FlyAwayFromHitmanState_destroy(ScriptState *pSS);
void M00_M00_Basebird_FlyAwayFromHitmanState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Basebird_FlyAwayFromHitmanState_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Basebird_FlyAwayFromHitmanState_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Basebird_FlyAwayFromHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Basebird_FlyAwayFromHitmanState_run(ScriptState *pSS);
void M00_M00_Basebird_UnpackResources(ScriptState *pSS);
void M00_M00_Basebird_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_M00_Basebird_functions[] = {
    &Alllevels_Bird_PlayProximitySound_fc,
    &Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc,
    &Alllevels_Bird_WaitThenChooseNextBehavior_fc,
    &M00_M00_Basebird_DieAndLand_fc,
    &Alllevels_Bird_FallWhenShotDown_fc,
    &M00_M00_Basebird_FlyToNewPosition_fc,
    &Alllevels_Bird_PlayRandomStandingAnimation_fc,
    &Alllevels_Bird_ConfigureBoidFlocking_fc,
    &Alllevels_Bird_Land_fc,
};
enum {
    VSlot_FallWhenShotDown = 4
};
static const STATECONTROLLER *const M00_M00_Basebird_virtual_states[] = { &Alllevels_Bird_LandedState, &M00_M00_Basebird_FlyAwayFromHitmanState };
const FUNCTIONCONTROLLER M00_M00_Basebird_DieAndFallState_run_fc = { M00_M00_Basebird_DieAndFallState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Basebird_root_enter_fc = { M00_M00_Basebird_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Basebird_root_run_fc = { M00_M00_Basebird_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Basebird_DieAndLand_fc = { M00_M00_Basebird_DieAndLand, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Basebird_FlyToNewPosition_fc = { M00_M00_Basebird_FlyToNewPosition, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState_enter_fc = { M00_M00_Basebird_FlyAwayFromHitmanState_enter, sizeof(M00_M00_Basebird_FlyAwayFromHitmanState_enter_Frame), SC_LOCALS_SIZE(M00_M00_Basebird_FlyAwayFromHitmanState_enter_Frame, hitmanRef), 0 };
const FUNCTIONCONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState_destroy_fc = { M00_M00_Basebird_FlyAwayFromHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState_run_fc = { M00_M00_Basebird_FlyAwayFromHitmanState_run, sizeof(M00_M00_Basebird_FlyAwayFromHitmanState_run_Frame), SC_LOCALS_SIZE(M00_M00_Basebird_FlyAwayFromHitmanState_run_Frame, distbetweenobjectandpos), 0 };
const STATECONTROLLER M00_M00_Basebird_root = { &M00_M00_Basebird_root_run_fc, &M00_M00_Basebird_root_enter_fc, 0, 0, M00_M00_Basebird_functions, 1, 3, &Alllevels_Bird_root, 0 };
const STATECONTROLLER M00_M00_Basebird_DieAndFallState = { &M00_M00_Basebird_DieAndFallState_run_fc, 0, 0, M00_M00_Basebird_DieAndFallState_messages, M00_M00_Basebird_functions, 2, 3, &M00_M00_Basebird_root, 0 };
const STATECONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState = { &M00_M00_Basebird_FlyAwayFromHitmanState_run_fc, &M00_M00_Basebird_FlyAwayFromHitmanState_enter_fc, &M00_M00_Basebird_FlyAwayFromHitmanState_destroy_fc, M00_M00_Basebird_FlyAwayFromHitmanState_messages, M00_M00_Basebird_functions, 2, 3, &M00_M00_Basebird_root, 0 };
static const SCRIPTIMPORT M00_M00_Basebird_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_M00_Basebird_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_M00_Basebird = {
    "M00_M00_Basebird",
    sizeof(M00_M00_Basebird_Variables),
    sizeof(M00_M00_Basebird_StateVariables),
    &M00_M00_Basebird_root,
    &__ob_script_Alllevels_Bird,
    M00_M00_Basebird_virtual_states,
    0,
    M00_M00_Basebird_Initialize,
    M00_M00_Basebird_statics,
    M00_M00_Basebird_Imports,
    M00_M00_Basebird_StaticImports,
    M00_M00_Basebird_UnpackResources,
    M00_M00_Basebird_UnpackStaticResources,
    M00_M00_Basebird_properties
};


void M00_M00_Basebird_DieAndFallState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M00_M00_Basebird_DieAndFallState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            return;
        }
    }
}

void M00_M00_Basebird_DieAndFallState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        M00_M00_Basebird_DieAndFallState_on_lnkanimend(pSS, msg, pData);
        return;
    }
    M00_M00_Basebird_DieAndFallState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone;
    Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone;
    Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame Alllevels_Bird_ActivateListedObjectsAtOwnPosition;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Basebird_DieAndFallState_run_Children;

f32 M00_M00_Basebird_DieAndFallState_run(ScriptState *pSS) {
    struct BirdVars {
        u8 pad_000[0x24];
        REF boxRef;
        u8 pad_028[0x28];
        anim deathAnim;
        u8 pad_052[0x6];
        anim specialAnim;
        u8 pad_05A[0x1E];
        s32 deathMode;
    };
    struct SimpleAnimArgs {
        LocalVarEntry header;
        anim clip;
    };
    struct PlaySegmentArgs {
        LocalVarEntry header;
        s32 mode;
        f32 start;
        f32 speed;
        f32 end;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckBirdVars[sizeof(void *) != 4 || sizeof(struct BirdVars) == 0x7C ? 1 : -1];
    typedef char CheckPlaySegmentArgs[sizeof(void *) != 4 || sizeof(struct PlaySegmentArgs) == 0x28 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_M00_Basebird_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_M00_Basebird_DieAndFallState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Basebird_DieAndFallState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_StopSound_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Die(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enablefallbehavior(pSS->m_rThis, 0.0f, -982.0f, 0.0f, 1);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 0.0f);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 0.0f, 0.0f);
        if (ScriptImports.Scene__Isbox(vars->destination)) {
            if (vars->deathMode == 1) {
                ((struct SimpleAnimArgs *)pFrame->m_pNextVariables)->clip = vars->landingClip;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
                return SC_CONTINUE;
            case 4:
                goto disable_boid;
            }
            if (0.5f < ScriptImports.Engine__Random()) {
                volatile struct PlaySegmentArgs *seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
                seg->clip = vars->fallClip;
                seg->mode = ANIMCON_StopMatching;
                seg->start = 0.0f;
                seg->end = -1.0f;
                seg->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_fc);
                return SC_CONTINUE;
            case 5:
                goto disable_boid5;
            } else {
                volatile struct PlaySegmentArgs *seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
                seg->clip = vars->fallClip;
                seg->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                seg->start = 0.0f;
                seg->end = -1.0f;
                seg->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_fc);
                return SC_CONTINUE;
            case 6:
                goto disable_boid6;
            }
        } else {
            ScriptImports.Zgeom__Hide(pSS->m_rThis, 1);
        }
disable_boid:
disable_boid5:
disable_boid6:
        ScriptImports.Zhm3Boid__Disableboid(pSS->m_rThis);
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &TerminateState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M00_M00_Basebird_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Basebird_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flyTakeOffAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Fly_TakeOff");
        pScriptVariables->playerAlarmDistance = (f32)((ScriptImports.Engine__Random() * 800.0f) + 500.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_M00_Basebird_Imports(ScriptState *pSS) {
    Alllevels_Bird_Imports(pSS);
}

f32 M00_M00_Basebird_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_M00_Basebird_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_StartFlyingState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M00_M00_Basebird_StaticImports(ScriptState *pSS) {
}

void M00_M00_Basebird_Initialize(void) {
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Basebird_DieAndLand_Children;

f32 M00_M00_Basebird_DieAndLand(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_M00_Basebird_DieAndLand_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Basebird_DieAndLand_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_AddDestinationToList_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_M00_Basebird_DieAndFallState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Basebird_FlyToNewPosition_Children;

f32 M00_M00_Basebird_FlyToNewPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_M00_Basebird_FlyToNewPosition_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Basebird_FlyToNewPosition_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_AddDestinationToList_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_M00_Basebird_FlyAwayFromHitmanState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Basebird_FlyAwayFromHitmanState_enter(ScriptState *pSS) {
    struct BirdStateVars {
        v3 flightDir;
        v3 startPos;
        v3 targetPos;
        v3 hitmanPos;
        v3 birdPos;
    };
    struct BirdEnterFrame {
        LocalVarEntry header;
        REF hitmanRef;
        v3 tempVec;
    };
    typedef char CheckBirdStateVars[sizeof(void *) != 4 || sizeof(struct BirdStateVars) == 0x3C ? 1 : -1];
    typedef char CheckBirdEnterFrame[sizeof(void *) != 4 || sizeof(struct BirdEnterFrame) == 0x24 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BirdStateVars *state = (struct BirdStateVars *)pSS->m_pStateVariables;
    struct BirdEnterFrame *frame = (struct BirdEnterFrame *)pFrame;
    volatile struct BirdEnterFrame *vframe = (volatile struct BirdEnterFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(Alllevels_Bird_PlayProximitySound_Frame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Bird_PlayProximitySound_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vframe->hitmanRef = Alllevels_Baseboid_savedHitman;
        ScriptImports.Zgeom__Getposition(&state->hitmanPos, vframe->hitmanRef);
        ScriptImports.Zgeom__Getposition(&state->birdPos, pSS->m_rThis);
        ScriptImports.Math__Vsub(&frame->tempVec, &state->birdPos, &state->hitmanPos);
        ScriptImports.Math__Vnorm(&frame->tempVec);
        vframe->tempVec.y = 0.0f;
        state->flightDir = *(const volatile v3 *)&frame->tempVec;
        ScriptImports.Math__Vaddscalar(&state->birdPos, &state->birdPos, &state->flightDir, 50.0f);
        ScriptImports.Math__Vaddscalar(&frame->tempVec, &state->birdPos, &state->flightDir, 1500.0f);
        vframe->tempVec.y = vframe->tempVec.y + (ScriptImports.Engine__Random() * 600.0f + 2400.0f);
        state->targetPos = *(const volatile v3 *)&frame->tempVec;
        state->startPos = state->birdPos;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_PlayProximitySound_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Basebird_FlyAwayFromHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_StopSound_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_M00_Basebird_FlyAwayFromHitmanState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_FallWhenShotDown)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 0x10, SC_VIRTUAL_FUNCTION(pSS, VSlot_FallWhenShotDown));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M00_M00_Basebird_FlyAwayFromHitmanState_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SetPriority(pSS, 2);
}

void M00_M00_Basebird_FlyAwayFromHitmanState_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SetPriority(pSS, 0xA);
}

void M00_M00_Basebird_FlyAwayFromHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_cam_leavecamera:
        M00_M00_Basebird_FlyAwayFromHitmanState_on_cam_leavecamera(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M00_M00_Basebird_FlyAwayFromHitmanState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_cam_entercamera:
        M00_M00_Basebird_FlyAwayFromHitmanState_on_cam_entercamera(pSS, msg, pData);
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

f32 M00_M00_Basebird_FlyAwayFromHitmanState_run(ScriptState *pSS) {
    struct BirdVars {
        u8 pad_000[SC_MEMBER_OFFSET(M00_M00_Basebird_Variables, maximumForce)];
        f32 maxForce;
        f32 maxSpeed;
        u8 pad_020[SC_MEMBER_OFFSET(M00_M00_Basebird_Variables, positionObject) - SC_MEMBER_OFFSET(M00_M00_Basebird_Variables, minimumSpeed)];
        REF flyTarget;
        u8 pad_02C[SC_MEMBER_OFFSET(M00_M00_Basebird_Variables, cruiseClip) - SC_MEMBER_OFFSET(M00_M00_Basebird_Variables, importedRef2C)];
        anim glideAnim;
        u8 pad_056[SC_MEMBER_OFFSET(M00_M00_Basebird_Variables, clip) - SC_MEMBER_OFFSET(M00_M00_Basebird_Variables, approachClip)];
        anim takeoffAnim;
        u8 pad_05E[SC_MEMBER_OFFSET(M00_M00_Basebird_Variables, flyTakeOffAnim) - SC_MEMBER_OFFSET(M00_M00_Basebird_Variables, standPeckingAnim)];
        anim flapAnim;
    };
    struct BirdStateVars {
        v3 flightDir;
        v3 startPos;
        v3 targetPos;
        v3 hitmanPos;
        v3 birdPos;
    };
    struct FlyFrame {
        LocalVarEntry header;
        f32 distance;
    };
    struct InterpAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 start;
        f32 end;
        f32 speed;
        f32 blend;
        anim clip;
        u8 pad_2A[2];
        v3 dir;
        v3 pos;
    };
    struct PlaySegmentArgs {
        LocalVarEntry header;
        s32 mode;
        f32 start;
        f32 speed;
        f32 end;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckBirdVars[sizeof(void *) != 4 || sizeof(struct BirdVars) == 0x80 ? 1 : -1];
    typedef char CheckInterpAnimArgs[sizeof(void *) != 4 || sizeof(struct InterpAnimArgs) == 0x44 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BirdVars *vars = (const struct BirdVars *)pSS->m_pScriptVariables;
    struct BirdStateVars *state = (struct BirdStateVars *)pSS->m_pStateVariables;
    M00_M00_Basebird_FlyAwayFromHitmanState_run_Frame *frame = (M00_M00_Basebird_FlyAwayFromHitmanState_run_Frame *)pFrame;
    volatile M00_M00_Basebird_FlyAwayFromHitmanState_run_Frame *vframe = (volatile M00_M00_Basebird_FlyAwayFromHitmanState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(struct InterpAnimArgs));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct InterpAnimArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct InterpAnimArgs *args = (volatile struct InterpAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->takeoffAnim;
        args->pos = state->birdPos;
        args->dir = state->flightDir;
        args->end = 5.0f;
        args->blend = 0.0f;
        args->start = 5.0f;
        args->speed = 1.0f;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlaySegmentArgs *seg;
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enablebanking(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 250.0f, vars->maxSpeed);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, vars->maxForce);
        ScriptImports.Zhm3Boid__Applyconstantforce(pSS->m_rThis, 0.0f, 50.0f, 0.0f, 1);
        ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, &state->targetPos, 1);
        vframe->distbetweenobjectandpos = ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &state->startPos);
        seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->flapAnim;
        seg->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        seg->start = 0.0f;
        seg->end = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 4:
    case 5:
ascend_loop:
        if (!(600.0f <= vframe->distbetweenobjectandpos)) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.5f;
        }
    case 8: {
        volatile struct PlaySegmentArgs *seg;
        ScriptImports.Scene__Getobjectposition(&state->targetPos, vars->flyTarget);
        ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, &state->targetPos, 1);
        vframe->distbetweenobjectandpos = ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &state->targetPos);
        seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->glideAnim;
        seg->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        seg->start = 0.0f;
        seg->end = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 7:
        vframe->distbetweenobjectandpos = ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &state->startPos);
        goto ascend_loop;
    case 9:
    case 10:
    case 11:
    case 13:
        if (!(vframe->distbetweenobjectandpos <= 200.0f)) {
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        case 12:
            frame->distbetweenobjectandpos = ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &state->targetPos);
            pFrame->m_lFunctionIndex = 13;
            return 0.5f;
        }
    case 14:
        ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, &state->targetPos, 0);
        ScriptImports.Zhm3Boid__Applyconstantforce(pSS->m_rThis, 0.0f, 0.0f, 0.0f, 0);
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Bird_FlockingFlightState;
        __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 15:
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

void M00_M00_Basebird_UnpackResources(ScriptState *pSS) {
}

void M00_M00_Basebird_UnpackStaticResources(ScriptState *pSS) {
}
