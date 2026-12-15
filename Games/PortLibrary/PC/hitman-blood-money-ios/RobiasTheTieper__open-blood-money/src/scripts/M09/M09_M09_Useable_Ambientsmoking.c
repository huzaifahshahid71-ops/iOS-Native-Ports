#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Basefunc.h"

#define M09_M09_USEABLE_AMBIENTSMOKING_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    s32 repeatCount; \
    anim cough; \
    anim lookLeftRight; \
    anim smoking; \
    anim yawn;

typedef struct {
    M09_M09_USEABLE_AMBIENTSMOKING_VARIABLES
} M09_M09_Useable_Ambientsmoking_Variables;
typedef char check_m09_m09_useable_ambientsmoking_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Useable_Ambientsmoking_Variables) == 0xc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 turnResults;
    u8 unknown19[3];
    s32 repeats;
    f32 roll;
    s32 useResult;
} M09_M09_Useable_Ambientsmoking_UseObject_Frame;
typedef char check_m09_m09_useable_ambientsmoking_useobject_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Useable_Ambientsmoking_UseObject_Frame) == 0x28) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M09_M09_Useable_Ambientsmoking_state1_run_fc;
const STATECONTROLLER M09_M09_Useable_Ambientsmoking_state1;
const FUNCTIONCONTROLLER M09_M09_Useable_Ambientsmoking_root_run_fc;
const STATECONTROLLER M09_M09_Useable_Ambientsmoking_root;
const FUNCTIONCONTROLLER M09_M09_Useable_Ambientsmoking_UseObject_fc;
void M09_M09_Useable_Ambientsmoking_Imports(ScriptState *pSS);
f32 M09_M09_Useable_Ambientsmoking_state1_run(ScriptState *pSS);
f32 M09_M09_Useable_Ambientsmoking_root_run(ScriptState *pSS);
void M09_M09_Useable_Ambientsmoking_StaticImports(ScriptState *pSS);
void M09_M09_Useable_Ambientsmoking_Initialize(void);
void M09_M09_Useable_Ambientsmoking_UnpackResources(ScriptState *pSS);
void M09_M09_Useable_Ambientsmoking_UnpackStaticResources(ScriptState *pSS);
f32 M09_M09_Useable_Ambientsmoking_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Useable_Ambientsmoking_functions[] = {
    &Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M09_M09_Useable_Ambientsmoking_UseObject_fc,
};
const FUNCTIONCONTROLLER M09_M09_Useable_Ambientsmoking_state1_run_fc = { M09_M09_Useable_Ambientsmoking_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Useable_Ambientsmoking_root_run_fc = { M09_M09_Useable_Ambientsmoking_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Useable_Ambientsmoking_UseObject_fc = { M09_M09_Useable_Ambientsmoking_UseObject, sizeof(M09_M09_Useable_Ambientsmoking_UseObject_Frame), SC_LOCALS_SIZE(M09_M09_Useable_Ambientsmoking_UseObject_Frame, turnResults), 0 };
const STATECONTROLLER M09_M09_Useable_Ambientsmoking_root = { &M09_M09_Useable_Ambientsmoking_root_run_fc, 0, 0, 0, M09_M09_Useable_Ambientsmoking_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER M09_M09_Useable_Ambientsmoking_state1 = { &M09_M09_Useable_Ambientsmoking_state1_run_fc, 0, 0, 0, M09_M09_Useable_Ambientsmoking_functions, 2, 2, &M09_M09_Useable_Ambientsmoking_root, 0 };
static const SCRIPTIMPORT M09_M09_Useable_Ambientsmoking_properties[] = { { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Useable_Ambientsmoking_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Useable_Ambientsmoking = {
    "M09_M09_Useable_Ambientsmoking",
    sizeof(M09_M09_Useable_Ambientsmoking_Variables),
    0x0,
    &M09_M09_Useable_Ambientsmoking_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M09_M09_Useable_Ambientsmoking_Initialize,
    M09_M09_Useable_Ambientsmoking_statics,
    M09_M09_Useable_Ambientsmoking_Imports,
    M09_M09_Useable_Ambientsmoking_StaticImports,
    M09_M09_Useable_Ambientsmoking_UnpackResources,
    M09_M09_Useable_Ambientsmoking_UnpackStaticResources,
    M09_M09_Useable_Ambientsmoking_properties
};

void M09_M09_Useable_Ambientsmoking_Imports(ScriptState *pSS) {
    M09_M09_Useable_Ambientsmoking_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->repeatCount, sizeof(pScriptVariables->repeatCount));
}

f32 M09_M09_Useable_Ambientsmoking_state1_run(ScriptState *pSS) {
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

f32 M09_M09_Useable_Ambientsmoking_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Useable_Ambientsmoking_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M09_M09_Useable_Ambientsmoking_StaticImports(ScriptState *pSS) {
}

void M09_M09_Useable_Ambientsmoking_Initialize(void) {
}

void M09_M09_Useable_Ambientsmoking_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Useable_Ambientsmoking_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} M09_M09_Useable_Ambientsmoking_UseObject_Children;

f32 M09_M09_Useable_Ambientsmoking_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF user;
        u8 turnResults;
        volatile s32 repeats;
        volatile f32 roll;
        volatile s32 useResult;
    } SmokingFrame;
    typedef char check_smoking_frame[(sizeof(void *) != 4 || sizeof(SmokingFrame) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
    } UseResult;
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
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef char check_animation_arguments[(sizeof(void *) != 4 || sizeof(AnimationArguments) == 0x1c) ? 1 : -1];
    enum { FaceTargetOffset = 200,
        BaseUseFrameSize = sizeof(M09_M09_Useable_Ambientsmoking_UseObject_Children),
        Turned = 1,
        PlayOnce = 1 };
    u16 frameSize = BaseUseFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SmokingFrame *frame = (SmokingFrame *)pFrame;
    volatile SmokingFrame *vframe = (volatile SmokingFrame *)pFrame;
    M09_M09_Useable_Ambientsmoking_Variables *variables = pSS->m_pScriptVariables;
    ScriptState *userState;
    volatile UseArguments *use;
    const FUNCTIONCONTROLLER *startUse;
    const FUNCTIONCONTROLLER *turnToTarget;
    volatile TurnArguments *turn;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->user != 0) {
            u16 turnSize = SF.GetAlienVirtualTableEntry(frame->user, FaceTargetOffset)->m_lInputSize;
            if (frameSize < turnSize) {
                frameSize = turnSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        userState = SF.GetAlienScriptState(frame->user);
        if (userState == NULL) {
            return SC_TERMINATE;
        }
        variables->smoking = ScriptImports.Zlink__Getanim(userState->m_rThis, "/Ambient_02/Smoking");
        variables->cough = ScriptImports.Zlink__Getanim(userState->m_rThis, "/UpperBody/Cough");
        variables->yawn = ScriptImports.Zlink__Getanim(userState->m_rThis, "/UpperBody/Yawn");
        variables->lookLeftRight = ScriptImports.Zlink__Getanim(userState->m_rThis, "/UpperBody/LookLeftRight");
        use = (UseArguments *)pFrame->m_pNextVariables;
        use->target = pSS->m_rThis;
        startUse = &Alllevels_Basefunc_WalkToWaypoint_fc;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        use->followUp = NULL;
        use->turnToTarget = 0;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 2, startUse);
    case 2:
        frame->useResult = ((const volatile UseResult *)pFrame->m_pNextVariables)->result;
        turnToTarget = SF.GetAlienVirtualTableEntry(frame->user, FaceTargetOffset);
        if (frame->user != 0) {
            u16 turnSize = turnToTarget->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < turnSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, turnSize);
                turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
                turn->target = pSS->m_rThis;
                turn->quickTurn = 0;
                ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
                return __ob_rt_alien_call(pSS, frame->user, pFrame, 3, turnToTarget);
            }
        }
        turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = pSS->m_rThis;
        turn->quickTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 3, turnToTarget);
    case 3:
        vframe->turnResults =
            (frame->turnResults & ~Turned) |
            ((const volatile TurnArguments *)pFrame->m_pNextVariables)->turned;
        frame->repeats = 0;
    case 4:
    case 10:
nextAnimation:
        if (frame->repeats >= variables->repeatCount) {
            break;
        }
        frame->roll = ScriptImports.Engine__Random();
        if (frame->roll < 0.4f) {
            if (frame->roll < 0.3f) {
                {
                    volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
                    args->clip = variables->lookLeftRight;
                    args->mode = PlayOnce;
                }
                return __ob_rt_alien_call(pSS, frame->user, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            } else {
                {
                    volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
                    args->clip = variables->yawn;
                    args->mode = PlayOnce;
                }
                return __ob_rt_alien_call(pSS, frame->user, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            }
        } else {
            if (frame->roll < 0.6f) {
                {
                    volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
                    args->clip = variables->cough;
                    args->mode = PlayOnce;
                }
                return __ob_rt_alien_call(pSS, frame->user, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            } else {
                {
                    volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
                    args->clip = variables->smoking;
                    args->mode = PlayOnce;
                }
                return __ob_rt_alien_call(pSS, frame->user, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            }
        }
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        ++frame->repeats;
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
        goto nextAnimation;
    case 11:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
