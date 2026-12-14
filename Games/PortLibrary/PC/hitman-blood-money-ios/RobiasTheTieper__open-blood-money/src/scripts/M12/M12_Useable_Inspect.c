#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "module-support.h"
#include "Alllevels/Basefunc.h"

#define M12_USEABLE_INSPECT_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 stateFlags; \
        struct { \
            u8 inUse : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 inspectDuration; \
    REF lookAtTarget;

typedef struct {
    M12_USEABLE_INSPECT_VARIABLES
} M12_Useable_Inspect_Variables;
typedef char check_m12_useable_inspect_variables[(sizeof(void *) != 4 || sizeof(M12_Useable_Inspect_Variables) == 0xc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} M12_Useable_Inspect_TryReserveUsePoint_Frame;
typedef char check_m12_useable_inspect_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Inspect_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF usePoint;
} M12_Useable_Inspect_UseObject_Frame;
typedef char check_m12_useable_inspect_useobject_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Inspect_UseObject_Frame) == 0x20) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M12_Useable_Inspect_root_enter_fc;
const FUNCTIONCONTROLLER M12_Useable_Inspect_IdleState_run_fc;
const STATECONTROLLER M12_Useable_Inspect_IdleState;
const FUNCTIONCONTROLLER M12_Useable_Inspect_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M12_Useable_Inspect_root_run_fc;
const STATECONTROLLER M12_Useable_Inspect_root;
const FUNCTIONCONTROLLER M12_Useable_Inspect_UseObject_fc;
f32 M12_Useable_Inspect_root_enter(ScriptState *pSS);
void M12_Useable_Inspect_Imports(ScriptState *pSS);
f32 M12_Useable_Inspect_IdleState_run(ScriptState *pSS);
f32 M12_Useable_Inspect_TryReserveUsePoint(ScriptState *pSS);
f32 M12_Useable_Inspect_root_run(ScriptState *pSS);
void M12_Useable_Inspect_StaticImports(ScriptState *pSS);
void M12_Useable_Inspect_Initialize(void);
void M12_Useable_Inspect_UnpackResources(ScriptState *pSS);
void M12_Useable_Inspect_UnpackStaticResources(ScriptState *pSS);
f32 M12_Useable_Inspect_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_Useable_Inspect_functions[] = {
    &M12_Useable_Inspect_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M12_Useable_Inspect_UseObject_fc,
};
const FUNCTIONCONTROLLER M12_Useable_Inspect_root_enter_fc = { M12_Useable_Inspect_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Inspect_IdleState_run_fc = { M12_Useable_Inspect_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Inspect_TryReserveUsePoint_fc = { M12_Useable_Inspect_TryReserveUsePoint, sizeof(M12_Useable_Inspect_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M12_Useable_Inspect_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M12_Useable_Inspect_root_run_fc = { M12_Useable_Inspect_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Inspect_UseObject_fc = { M12_Useable_Inspect_UseObject, sizeof(M12_Useable_Inspect_UseObject_Frame), SC_LOCALS_SIZE(M12_Useable_Inspect_UseObject_Frame, callFlags), 0 };
const STATECONTROLLER M12_Useable_Inspect_root = { &M12_Useable_Inspect_root_run_fc, &M12_Useable_Inspect_root_enter_fc, 0, 0, M12_Useable_Inspect_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER M12_Useable_Inspect_IdleState = { &M12_Useable_Inspect_IdleState_run_fc, 0, 0, 0, M12_Useable_Inspect_functions, 2, 2, &M12_Useable_Inspect_root, 0 };
static const SCRIPTIMPORT M12_Useable_Inspect_properties[] = { { SIT_FLOAT, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_Useable_Inspect_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_Useable_Inspect = {
    "M12_Useable_Inspect",
    sizeof(M12_Useable_Inspect_Variables),
    0x0,
    &M12_Useable_Inspect_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M12_Useable_Inspect_Initialize,
    M12_Useable_Inspect_statics,
    M12_Useable_Inspect_Imports,
    M12_Useable_Inspect_StaticImports,
    M12_Useable_Inspect_UnpackResources,
    M12_Useable_Inspect_UnpackStaticResources,
    M12_Useable_Inspect_properties
};

f32 M12_Useable_Inspect_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_Useable_Inspect_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->inUse = 0;
    }
    return __ob_rt_return(pSS);
}

void M12_Useable_Inspect_Imports(ScriptState *pSS) {
    M12_Useable_Inspect_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->inspectDuration, sizeof(pScriptVariables->inspectDuration));
    SF.Input(&pScriptVariables->lookAtTarget, sizeof(pScriptVariables->lookAtTarget));
}

f32 M12_Useable_Inspect_IdleState_run(ScriptState *pSS) {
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

f32 M12_Useable_Inspect_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_Useable_Inspect_TryReserveUsePoint_Frame *frame;
    const volatile M12_Useable_Inspect_TryReserveUsePoint_Frame *vframe;
    s32 flags;
    M12_Useable_Inspect_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_Useable_Inspect_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile M12_Useable_Inspect_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flags = pScriptVariables->stateFlags;
        if (flags & 1) {
            frame->result = 0;
            break;
        }
        pScriptVariables->stateFlags = flags | 1;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M12_Useable_Inspect_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_Useable_Inspect_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_Useable_Inspect_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_Useable_Inspect_StaticImports(ScriptState *pSS) {
}

void M12_Useable_Inspect_Initialize(void) {
}

void M12_Useable_Inspect_UnpackResources(ScriptState *pSS) {
}

void M12_Useable_Inspect_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M12_Useable_Inspect_UseObject_Children;

f32 M12_Useable_Inspect_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF user;
        u8 turned : 1;
        u8 : 7;
        u8 pad19;
        volatile anim standClip;
        volatile REF usePoint;
    } InspectFrame;
    typedef char check_inspect_frame[(sizeof(void *) != 4 || sizeof(InspectFrame) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF target;
    } TurnArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef char check_look_at_arguments[(sizeof(void *) != 4 || sizeof(LookAtArguments) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    typedef char check_ambient_arguments[(sizeof(void *) != 4 || sizeof(AmbientArguments) == 0x1C) ? 1 : -1];
    enum { FaceTargetOffset = 200,
        BaseFrameSize = sizeof(M12_Useable_Inspect_UseObject_Children),
        Finish = 6 };
    enum { PlayIdle = 5 };
    u16 frameSize = BaseFrameSize;
    LocalVarEntry *pFrame;
    InspectFrame *frame;
    volatile InspectFrame *vframe;
    M12_Useable_Inspect_Variables *variables;
    const FUNCTIONCONTROLLER *turnToTarget;
    volatile TurnArguments *turn;
    LookAtArguments *lookAt;
    volatile AmbientArguments *idle;

    pFrame = __ob_rt_frame(pSS);
    frame = (InspectFrame *)pFrame;
    vframe = (volatile InspectFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        if (frame->user != 0) {
            u16 turnSize = SF.GetAlienVirtualTableEntry(frame->user, FaceTargetOffset)->m_lInputSize;
            if (frameSize < turnSize) {
                frameSize = turnSize;
            }
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = Finish;
    }
    case 1:
        turnToTarget = SF.GetAlienVirtualTableEntry(frame->user, FaceTargetOffset);
        if (frame->user != 0) {
            u16 turnSize = turnToTarget->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < turnSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, turnSize);
            }
        }
        turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = pSS->m_rThis;
        turn->quickTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 2, turnToTarget);
    case 2:
        lookAt = (LookAtArguments *)pFrame->m_pNextVariables;
        vframe->turned = ((const TurnArguments *)lookAt)->turned;
        if (variables->lookAtTarget != 0) {
            lookAt->target = variables->lookAtTarget;
            return __ob_rt_alien_call(pSS, frame->user, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        }
    case 3:
        idle = (volatile AmbientArguments *)pFrame->m_pNextVariables;
        frame->standClip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        idle->clip = frame->standClip;
        idle->mode = PlayIdle;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return variables->inspectDuration;
    case 5:
        if (__ob_rt_check_timeout(pSS, Finish)) {
            return 0.0f;
        }
    case Finish:
        ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
    case 7:
        variables->inUse = 0;
        frame->usePoint = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->usePoint);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
