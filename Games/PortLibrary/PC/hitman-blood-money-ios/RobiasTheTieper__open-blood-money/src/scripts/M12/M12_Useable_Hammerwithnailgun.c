#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Basefunc.h"

#define M12_USEABLE_HAMMERWITHNAILGUN_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u8 hammerFlags; \
        struct { \
            u8 inUse : 1; \
            u8 : 7; \
        }; \
    };

typedef struct {
    M12_USEABLE_HAMMERWITHNAILGUN_VARIABLES
} M12_Useable_Hammerwithnailgun_Variables;
typedef char check_m12_useable_hammerwithnailgun_variables[(sizeof(void *) != 4 || sizeof(M12_Useable_Hammerwithnailgun_Variables) == 0x1) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    REF usePoint;
} M12_Useable_Hammerwithnailgun_TryReserveUsePoint_Frame;
typedef char check_m12_useable_hammerwithnailgun_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Hammerwithnailgun_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    s8 step;
    s8 steps;
    anim getDownClip;
    anim getUpClip;
    anim loopClip;
    anim takeStepClip;
    u8 unknown22[2];
    REF unlockedPoint;
    REF usePoint;
    v3 direction;
    v3 position;
} M12_Useable_Hammerwithnailgun_UseObject_Frame;
typedef char check_m12_useable_hammerwithnailgun_useobject_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Hammerwithnailgun_UseObject_Frame) == 0x44) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_root_enter_fc;
const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_IdleState_run_fc;
const STATECONTROLLER M12_Useable_Hammerwithnailgun_IdleState;
const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_root_run_fc;
const STATECONTROLLER M12_Useable_Hammerwithnailgun_root;
const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_UseObject_fc;
f32 M12_Useable_Hammerwithnailgun_root_enter(ScriptState *pSS);
void M12_Useable_Hammerwithnailgun_Imports(ScriptState *pSS);
f32 M12_Useable_Hammerwithnailgun_IdleState_run(ScriptState *pSS);
f32 M12_Useable_Hammerwithnailgun_TryReserveUsePoint(ScriptState *pSS);
f32 M12_Useable_Hammerwithnailgun_root_run(ScriptState *pSS);
void M12_Useable_Hammerwithnailgun_StaticImports(ScriptState *pSS);
void M12_Useable_Hammerwithnailgun_Initialize(void);
void M12_Useable_Hammerwithnailgun_UnpackResources(ScriptState *pSS);
void M12_Useable_Hammerwithnailgun_UnpackStaticResources(ScriptState *pSS);
f32 M12_Useable_Hammerwithnailgun_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_Useable_Hammerwithnailgun_functions[] = {
    &M12_Useable_Hammerwithnailgun_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M12_Useable_Hammerwithnailgun_UseObject_fc,
};
const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_root_enter_fc = { M12_Useable_Hammerwithnailgun_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_IdleState_run_fc = { M12_Useable_Hammerwithnailgun_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_TryReserveUsePoint_fc = { M12_Useable_Hammerwithnailgun_TryReserveUsePoint, sizeof(M12_Useable_Hammerwithnailgun_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M12_Useable_Hammerwithnailgun_TryReserveUsePoint_Frame, usePoint), 0 };
const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_root_run_fc = { M12_Useable_Hammerwithnailgun_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Hammerwithnailgun_UseObject_fc = { M12_Useable_Hammerwithnailgun_UseObject, sizeof(M12_Useable_Hammerwithnailgun_UseObject_Frame), SC_LOCALS_SIZE(M12_Useable_Hammerwithnailgun_UseObject_Frame, step), 0 };
const STATECONTROLLER M12_Useable_Hammerwithnailgun_root = { &M12_Useable_Hammerwithnailgun_root_run_fc, &M12_Useable_Hammerwithnailgun_root_enter_fc, 0, 0, M12_Useable_Hammerwithnailgun_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER M12_Useable_Hammerwithnailgun_IdleState = { &M12_Useable_Hammerwithnailgun_IdleState_run_fc, 0, 0, 0, M12_Useable_Hammerwithnailgun_functions, 2, 2, &M12_Useable_Hammerwithnailgun_root, 0 };
static const SAVEGAMESTATICS M12_Useable_Hammerwithnailgun_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_Useable_Hammerwithnailgun = {
    "M12_Useable_Hammerwithnailgun",
    sizeof(M12_Useable_Hammerwithnailgun_Variables),
    0x0,
    &M12_Useable_Hammerwithnailgun_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M12_Useable_Hammerwithnailgun_Initialize,
    M12_Useable_Hammerwithnailgun_statics,
    M12_Useable_Hammerwithnailgun_Imports,
    M12_Useable_Hammerwithnailgun_StaticImports,
    M12_Useable_Hammerwithnailgun_UnpackResources,
    M12_Useable_Hammerwithnailgun_UnpackStaticResources,
    0
};

f32 M12_Useable_Hammerwithnailgun_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_Useable_Hammerwithnailgun_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->hammerFlags &= 0xFE;
    }
    return __ob_rt_return(pSS);
}

void M12_Useable_Hammerwithnailgun_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Object_Imports(pSS);
}

f32 M12_Useable_Hammerwithnailgun_IdleState_run(ScriptState *pSS) {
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

f32 M12_Useable_Hammerwithnailgun_TryReserveUsePoint(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reserved;
        REF user;
        volatile REF usePoint;
    } ReserveFrame;
    typedef char check_reserve_frame[(sizeof(void *) != 4 || sizeof(ReserveFrame) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame;
    ReserveFrame *frame;
    M12_Useable_Hammerwithnailgun_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (ReserveFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->inUse) {
            frame->reserved = 0;
        } else {
            variables->inUse = 1;
            frame->usePoint = pSS->m_rThis;
            ScriptImports.Zusepoint__Lock(frame->usePoint);
            frame->reserved = 1;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M12_Useable_Hammerwithnailgun_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_Useable_Hammerwithnailgun_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_Useable_Hammerwithnailgun_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_Useable_Hammerwithnailgun_StaticImports(ScriptState *pSS) {
}

void M12_Useable_Hammerwithnailgun_Initialize(void) {
}

void M12_Useable_Hammerwithnailgun_UnpackResources(ScriptState *pSS) {
}

void M12_Useable_Hammerwithnailgun_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
} M12_Useable_Hammerwithnailgun_UseObject_Children;

f32 M12_Useable_Hammerwithnailgun_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF user;
        volatile s8 step;
        volatile s8 steps;
        volatile anim getDownClip;
        volatile anim getUpClip;
        volatile anim loopClip;
        volatile anim takeStepClip;
        volatile REF unlockedPoint;
        volatile REF usePoint;
        v3 direction;
        v3 position;
    } NailGunFrame;
    typedef char check_nail_gun_frame[(sizeof(void *) != 4 || sizeof(NailGunFrame) == 0x44) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end, landing, speed, start;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        v3 direction, position;
    } InterpolatedAnimationArguments;
    typedef char check_interpolated_layout[(sizeof(void *) != 4 || sizeof(InterpolatedAnimationArguments) == 0x48) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    enum { ChildFrameSize = sizeof(M12_Useable_Hammerwithnailgun_UseObject_Children),
        Finish = 10 };
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame;
    NailGunFrame *frame;
    volatile NailGunFrame *vframe;
    M12_Useable_Hammerwithnailgun_Variables *variables;
    ScriptState *user;
    volatile InterpolatedAnimationArguments *getDown;
    volatile AnimationArguments *animation;

    pFrame = __ob_rt_frame(pSS);
    frame = (NailGunFrame *)pFrame;
    vframe = (volatile NailGunFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = Finish;
    }
    case 1:
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        frame->getDownClip = ScriptImports.Zlink__Getanim(user->m_rThis, "/_Special/NailGun_Getdown");
        frame->getUpClip = ScriptImports.Zlink__Getanim(user->m_rThis, "/_Special/NailGun_Getup");
        frame->loopClip = ScriptImports.Zlink__Getanim(user->m_rThis, "/_Special/NailGun_loop");
        frame->takeStepClip = ScriptImports.Zlink__Getanim(user->m_rThis, "/_Special/NailGun_TakeStep");
        frame->usePoint = pSS->m_rThis;
        ScriptImports.Zgeom__Getposdir(frame->usePoint, &frame->position, &frame->direction);
        ScriptImports.Math__Vneg(&frame->direction);
        vframe->direction.y = 0.0f;
        getDown = (volatile InterpolatedAnimationArguments *)pFrame->m_pNextVariables;
        getDown->clip = frame->getDownClip;
        getDown->position = vframe->position;
        getDown->direction = vframe->direction;
        getDown->landing = -1.0f;
        getDown->start = 0.0f;
        getDown->end = -1.0f;
        getDown->speed = 1.0f;
        getDown->mode = PlayOnce;
        getDown->followUp = NULL;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
    case 2:
        frame->steps = ScriptImports.Engine__Randomrange(1, 4);
        frame->step = 0;
    case 3:
    case 7:
next_step:
        if (frame->step < frame->steps) {
            if (frame->step != 0) {
                animation = (volatile AnimationArguments *)pFrame->m_pNextVariables;
                animation->clip = frame->takeStepClip;
                animation->mode = PlayOnce;
                return __ob_rt_alien_call(pSS, frame->user, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            }
        case 4:
            animation = (volatile AnimationArguments *)pFrame->m_pNextVariables;
            animation->clip = frame->loopClip;
            animation->mode = PlayOnce;
            return __ob_rt_alien_call(pSS, frame->user, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        }
    case 8:
        animation = (volatile AnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = frame->getUpClip;
        animation->mode = PlayOnce;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    case 5:
    case 6:
        frame->step++;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto next_step;
    case 9:
        if (__ob_rt_check_timeout(pSS, Finish)) {
            return 0.0f;
        }
    case Finish:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        variables->inUse = 0;
        frame->unlockedPoint = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->unlockedPoint);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
