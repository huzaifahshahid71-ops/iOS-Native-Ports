#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Human.h"
#include "Alllevels_Basefunc.h"

#define M08_M08_USEABLE_DRUNKATDOOR_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    REF door; \
    REF doorTarget;

typedef struct {
    M08_M08_USEABLE_DRUNKATDOOR_VARIABLES
} M08_M08_Useable_Drunkatdoor_Variables;
typedef char check_m08_m08_useable_drunkatdoor_variables[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Drunkatdoor_Variables) == 0x8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 speed;
    u16 animation;
    u8 unknown1E[2];
    u32 positionSource;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_Frame;
typedef char check_m08_m08_useable_drunkatdoor_playinterpolatedanimationatdoor_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_Frame;
typedef char check_m08_m08_useable_drunkatdoor_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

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
    s32 useResult;
    u8 unknown20[4];
} M08_M08_Useable_Drunkatdoor_UseObject_Frame;
typedef char check_m08_m08_useable_drunkatdoor_useobject_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Drunkatdoor_UseObject_Frame) == 0x24) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_BeginInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayStandAnimationByTension_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
extern const STATECONTROLLER TerminateState;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

extern anim M08_M08_Useable_Drunkatdoor_savedAnim_Special_TryDoor;

const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_fc;
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_root_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_IdleState_run_fc;
const STATECONTROLLER M08_M08_Useable_Drunkatdoor_IdleState;
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_root_run_fc;
const STATECONTROLLER M08_M08_Useable_Drunkatdoor_root;
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_UseObject_fc;
f32 M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor(ScriptState *pSS);
f32 M08_M08_Useable_Drunkatdoor_root_enter(ScriptState *pSS);
void M08_M08_Useable_Drunkatdoor_Imports(ScriptState *pSS);
f32 M08_M08_Useable_Drunkatdoor_IdleState_run(ScriptState *pSS);
f32 M08_M08_Useable_Drunkatdoor_TryReserveUsePoint(ScriptState *pSS);
f32 M08_M08_Useable_Drunkatdoor_root_run(ScriptState *pSS);
void M08_M08_Useable_Drunkatdoor_StaticImports(ScriptState *pSS);
void M08_M08_Useable_Drunkatdoor_Initialize(void);
void M08_M08_Useable_Drunkatdoor_UnpackResources(ScriptState *pSS);
void M08_M08_Useable_Drunkatdoor_UnpackStaticResources(ScriptState *pSS);
f32 M08_M08_Useable_Drunkatdoor_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_M08_Useable_Drunkatdoor_functions[] = {
    &M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M08_M08_Useable_Drunkatdoor_UseObject_fc,
};
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_fc = { M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor, sizeof(M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_Frame), SC_LOCALS_SIZE(M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_Frame, directionX), 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_root_enter_fc = { M08_M08_Useable_Drunkatdoor_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_IdleState_run_fc = { M08_M08_Useable_Drunkatdoor_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_fc = { M08_M08_Useable_Drunkatdoor_TryReserveUsePoint, sizeof(M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_root_run_fc = { M08_M08_Useable_Drunkatdoor_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Drunkatdoor_UseObject_fc = { M08_M08_Useable_Drunkatdoor_UseObject, sizeof(M08_M08_Useable_Drunkatdoor_UseObject_Frame), SC_LOCALS_SIZE(M08_M08_Useable_Drunkatdoor_UseObject_Frame, callFlags), 0 };
const STATECONTROLLER M08_M08_Useable_Drunkatdoor_root = { &M08_M08_Useable_Drunkatdoor_root_run_fc, &M08_M08_Useable_Drunkatdoor_root_enter_fc, 0, 0, M08_M08_Useable_Drunkatdoor_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER M08_M08_Useable_Drunkatdoor_IdleState = { &M08_M08_Useable_Drunkatdoor_IdleState_run_fc, 0, 0, 0, M08_M08_Useable_Drunkatdoor_functions, 2, 2, &M08_M08_Useable_Drunkatdoor_root, 0 };
static const SCRIPTIMPORT M08_M08_Useable_Drunkatdoor_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M08_M08_Useable_Drunkatdoor_statics[] = { { SGST_RAW, sizeof(M08_M08_Useable_Drunkatdoor_savedAnim_Special_TryDoor), &M08_M08_Useable_Drunkatdoor_savedAnim_Special_TryDoor }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_M08_Useable_Drunkatdoor = {
    "M08_M08_Useable_Drunkatdoor",
    sizeof(M08_M08_Useable_Drunkatdoor_Variables),
    0x0,
    &M08_M08_Useable_Drunkatdoor_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M08_M08_Useable_Drunkatdoor_Initialize,
    M08_M08_Useable_Drunkatdoor_statics,
    M08_M08_Useable_Drunkatdoor_Imports,
    M08_M08_Useable_Drunkatdoor_StaticImports,
    M08_M08_Useable_Drunkatdoor_UnpackResources,
    M08_M08_Useable_Drunkatdoor_UnpackStaticResources,
    M08_M08_Useable_Drunkatdoor_properties
};

f32 M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor(ScriptState *pSS) {
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *pFrame;
    M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_Frame *frame;
    const volatile M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_Frame *vframe;
    LocalVarEntry *child;
    v3 *direction;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_Frame *)pFrame;
    vframe = (const volatile M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_Frame *)pFrame;
    direction = (v3 *)&frame->directionX;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposdir(vframe->positionSource, (v3 *)&frame->positionX, direction);
        ScriptImports.Math__Vneg(direction);
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = vframe->animation;
        *(volatile s32 *)&next->pos.x = vframe->positionX;
        *(volatile s32 *)&next->pos.y = vframe->positionY;
        *(volatile s32 *)&next->pos.z = vframe->positionZ;
        *(volatile s32 *)&next->dir.x = vframe->directionX;
        *(volatile s32 *)&next->dir.y = vframe->directionY;
        *(volatile s32 *)&next->dir.z = vframe->directionZ;
        *(volatile f32 *)&next->blendOut = vframe->speed;
        *(volatile s32 *)&next->start = 0;
        *(volatile f32 *)&next->blendIn = -1.0f;
        *(volatile f32 *)&next->blendInFrames = 1.0f;
        *(volatile s32 *)&next->flags = vframe->playbackMode;
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_M08_Useable_Drunkatdoor_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_M08_Useable_Drunkatdoor_Variables *pScriptVariables;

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
        if (pScriptVariables->door == 0 || pScriptVariables->doorTarget == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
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

void M08_M08_Useable_Drunkatdoor_Imports(ScriptState *pSS) {
    M08_M08_Useable_Drunkatdoor_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->door, sizeof(pScriptVariables->door));
    SF.Input(&pScriptVariables->doorTarget, sizeof(pScriptVariables->doorTarget));
}

f32 M08_M08_Useable_Drunkatdoor_IdleState_run(ScriptState *pSS) {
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

f32 M08_M08_Useable_Drunkatdoor_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_Frame *frame;
    const volatile M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile M08_M08_Useable_Drunkatdoor_TryReserveUsePoint_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        inputSize = SC_VIRTUAL_FUNCTION(pSS, 4)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->m_rThis = pSS->m_rThis;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ScriptImports.Zusepoint__Relocate(vframe->m_rThis);
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, 4));
        return SC_CONTINUE;
    case 2:
        frame->result = 1;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M08_M08_Useable_Drunkatdoor_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_M08_Useable_Drunkatdoor_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_M08_Useable_Drunkatdoor_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M08_M08_Useable_Drunkatdoor_StaticImports(ScriptState *pSS) {
}

void M08_M08_Useable_Drunkatdoor_Initialize(void) {
    M08_M08_Useable_Drunkatdoor_savedAnim_Special_TryDoor = 0;
}

void M08_M08_Useable_Drunkatdoor_UnpackResources(ScriptState *pSS) {
}

void M08_M08_Useable_Drunkatdoor_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_Frame M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor;
    Alllevels_Basefunc_BeginInfectionCountdown_Frame Alllevels_Basefunc_BeginInfectionCountdown;
} M08_M08_Useable_Drunkatdoor_UseObject_Children;

f32 M08_M08_Useable_Drunkatdoor_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF user;
        u8 turned : 1;
        u8 : 7;
        u8 pad19[3];
        volatile s32 useResult;
    } DrunkAtDoorFrame;
    typedef char check_drunk_at_door_frame[(sizeof(void *) != 4 || sizeof(DrunkAtDoorFrame) == 0x20) ? 1 : -1];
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
        s32 result;
        u8 turnToTarget : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } UseArguments;
    typedef char check_use_arguments[(sizeof(void *) != 4 || sizeof(UseArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 landing;
        anim clip;
        REF target;
    } TryDoorArguments;
    typedef char check_try_door_arguments[(sizeof(void *) != 4 || sizeof(TryDoorArguments) == 0x24) ? 1 : -1];
    typedef struct {
        u8 beforeInfectionType[SC_MEMBER_OFFSET(Alllevels_Human_Variables, status) + 0x3];
        s8 infectionType;
    } UserVariables;
    typedef struct {
        LocalVarEntry header;
        s32 secondsUntilDizzy;
    } InfectionArguments;
    typedef struct {
        LocalVarEntry header;
        sptr seconds;
    } WaitArguments;
    enum { FaceTargetOffset = 200,
        BaseFrameSize = sizeof(M08_M08_Useable_Drunkatdoor_UseObject_Children),
        Finish = 7 };
    enum { PlayOnce = 1 };
    enum { InfectionSedative = 14 };
    u16 frameSize = BaseFrameSize;
    LocalVarEntry *pFrame;
    DrunkAtDoorFrame *frame;
    volatile DrunkAtDoorFrame *vframe;
    const M08_M08_Useable_Drunkatdoor_Variables *variables;
    anim *tryDoorClip = (anim *)&M08_M08_Useable_Drunkatdoor_savedAnim_Special_TryDoor;
    const FUNCTIONCONTROLLER *turnToTarget;
    ScriptState *user;
    volatile TurnArguments *turn;
    volatile UseArguments *use;
    volatile TryDoorArguments *tryDoor;

    pFrame = __ob_rt_frame(pSS);
    frame = (DrunkAtDoorFrame *)pFrame;
    vframe = (volatile DrunkAtDoorFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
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
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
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
        vframe->turned = ((const TurnArguments *)pFrame->m_pNextVariables)->turned;
        if (ScriptImports.Silevelcontrol__Isdooropen(variables->door)) {
            use = (volatile UseArguments *)pFrame->m_pNextVariables;
            use->target = variables->doorTarget;
            use->followUp = NULL;
            use->turnToTarget = 0;
            return __ob_rt_alien_call(pSS, frame->user, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        }
        if (*tryDoorClip == 0) {
            user = SF.GetAlienScriptState(frame->user);
            if (user == NULL) {
                return SC_TERMINATE;
            }
            *tryDoorClip = ScriptImports.Zlink__Getanim(user->m_rThis, "/_Special/TryDoor");
        }
        tryDoor = (volatile TryDoorArguments *)pFrame->m_pNextVariables;
        tryDoor->clip = *tryDoorClip;
        tryDoor->target = pSS->m_rThis;
        tryDoor->landing = 8.0f;
        tryDoor->mode = PlayOnce;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 6, &M08_M08_Useable_Drunkatdoor_PlayInterpolatedAnimationAtDoor_fc);
    case 3:
        frame->useResult = ((const UseArguments *)pFrame->m_pNextVariables)->result;
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        ((UserVariables *)user->m_pScriptVariables)->infectionType = InfectionSedative;
        ((volatile InfectionArguments *)pFrame->m_pNextVariables)->secondsUntilDizzy = 5;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 4, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
    case 4:
        ((volatile WaitArguments *)pFrame->m_pNextVariables)->seconds = 20;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
    case 5:
    case 6:
        if (__ob_rt_check_timeout(pSS, Finish)) {
            return 0.0f;
        }
    case Finish:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
