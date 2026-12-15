#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Smoking.h"
#include "Alllevels/Basefunc.h"

#define M09_M09_USEABLE_SMOKING_LEAN_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_SMOKING_VARIABLES

typedef struct {
    M09_M09_USEABLE_SMOKING_LEAN_VARIABLES
} M09_M09_Useable_Smoking_Lean_Variables;
typedef char check_m09_m09_useable_smoking_lean_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Useable_Smoking_Lean_Variables) == 0x10) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_SMOKING_BEGINSMOKING_ARGUMENTS
} M09_M09_Useable_Smoking_Lean_BeginSmoking_Frame;
typedef char check_m09_m09_useable_smoking_lean_beginsmoking_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Useable_Smoking_Lean_BeginSmoking_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_SMOKING_ENDSMOKING_ARGUMENTS
} M09_M09_Useable_Smoking_Lean_EndSmoking_Frame;
typedef char check_m09_m09_useable_smoking_lean_endsmoking_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Useable_Smoking_Lean_EndSmoking_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF smoker;
    anim leanForward;
    anim smoking;
    anim leanBackward;
    u8 unknown1E[2];
} M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations_Frame;
typedef char check_m09_m09_useable_smoking_lean_lookupsmokinganimations_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_SMOKING_TAKEPUFF_ARGUMENTS
} M09_M09_Useable_Smoking_Lean_TakePuff_Frame;
typedef char check_m09_m09_useable_smoking_lean_takepuff_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Useable_Smoking_Lean_TakePuff_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResolveAnimationId_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_RemoveCigarette_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_root_enter_fc;
extern const STATECONTROLLER Alllevels_Useable_Useable_Smoking_IdleState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Smoking;
extern const STATECONTROLLER Alllevels_Useable_Useable_Smoking_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_UseObject_fc;
void Alllevels_Useable_Useable_Smoking_Imports(ScriptState *pSS);
extern anim M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking;
extern anim M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanForward;
extern anim M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanBackward;
extern u8 M09_M09_Useable_Smoking_Lean_savedAnimationsLookedUp;

const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations_fc;
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_TakePuff_fc;
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_BeginSmoking_fc;
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_EndSmoking_fc;
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_root_run_fc;
const STATECONTROLLER M09_M09_Useable_Smoking_Lean_root;
f32 M09_M09_Useable_Smoking_Lean_root_enter(ScriptState *pSS);
void M09_M09_Useable_Smoking_Lean_Imports(ScriptState *pSS);
f32 M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations(ScriptState *pSS);
f32 M09_M09_Useable_Smoking_Lean_TakePuff(ScriptState *pSS);
f32 M09_M09_Useable_Smoking_Lean_BeginSmoking(ScriptState *pSS);
f32 M09_M09_Useable_Smoking_Lean_EndSmoking(ScriptState *pSS);
f32 M09_M09_Useable_Smoking_Lean_root_run(ScriptState *pSS);
void M09_M09_Useable_Smoking_Lean_StaticImports(ScriptState *pSS);
void M09_M09_Useable_Smoking_Lean_Initialize(void);
void M09_M09_Useable_Smoking_Lean_UnpackResources(ScriptState *pSS);
void M09_M09_Useable_Smoking_Lean_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Useable_Smoking_Lean_functions[] = {
    &Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Smoking_UseObject_fc,
    &M09_M09_Useable_Smoking_Lean_BeginSmoking_fc,
    &M09_M09_Useable_Smoking_Lean_TakePuff_fc,
    &M09_M09_Useable_Smoking_Lean_EndSmoking_fc,
    &Alllevels_Useable_Useable_Smoking_RemoveCigarette_fc,
};
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_root_enter_fc = { M09_M09_Useable_Smoking_Lean_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations_fc = { M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations, sizeof(M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations_Frame), SC_LOCALS_SIZE(M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations_Frame, smoking), 0 };
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_TakePuff_fc = { M09_M09_Useable_Smoking_Lean_TakePuff, sizeof(M09_M09_Useable_Smoking_Lean_TakePuff_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_BeginSmoking_fc = { M09_M09_Useable_Smoking_Lean_BeginSmoking, sizeof(M09_M09_Useable_Smoking_Lean_BeginSmoking_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_EndSmoking_fc = { M09_M09_Useable_Smoking_Lean_EndSmoking, sizeof(M09_M09_Useable_Smoking_Lean_EndSmoking_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Useable_Smoking_Lean_root_run_fc = { M09_M09_Useable_Smoking_Lean_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Useable_Smoking_Lean_root = { &M09_M09_Useable_Smoking_Lean_root_run_fc, &M09_M09_Useable_Smoking_Lean_root_enter_fc, 0, 0, M09_M09_Useable_Smoking_Lean_functions, 1, 3, &Alllevels_Useable_Useable_Smoking_root, 0 };
static const SCRIPTIMPORT M09_M09_Useable_Smoking_Lean_properties[] = { { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
extern anim M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanForward;
extern anim M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking;
extern anim M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanBackward;
extern u8 M09_M09_Useable_Smoking_Lean_savedAnimationsLookedUp;
static const SAVEGAMESTATICS M09_M09_Useable_Smoking_Lean_statics[] = { { SGST_RAW, sizeof(M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanForward), &M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanForward }, { SGST_RAW, sizeof(M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking), &M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking }, { SGST_RAW, sizeof(M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanBackward), &M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanBackward }, { SGST_RAW, sizeof(M09_M09_Useable_Smoking_Lean_savedAnimationsLookedUp), &M09_M09_Useable_Smoking_Lean_savedAnimationsLookedUp }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Useable_Smoking_Lean = {
    "M09_M09_Useable_Smoking_Lean",
    sizeof(M09_M09_Useable_Smoking_Lean_Variables),
    0x0,
    &M09_M09_Useable_Smoking_Lean_root,
    &__ob_script_Alllevels_Useable_Useable_Smoking,
    0,
    0,
    M09_M09_Useable_Smoking_Lean_Initialize,
    M09_M09_Useable_Smoking_Lean_statics,
    M09_M09_Useable_Smoking_Lean_Imports,
    M09_M09_Useable_Smoking_Lean_StaticImports,
    M09_M09_Useable_Smoking_Lean_UnpackResources,
    M09_M09_Useable_Smoking_Lean_UnpackStaticResources,
    M09_M09_Useable_Smoking_Lean_properties
};

f32 M09_M09_Useable_Smoking_Lean_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 flags;
    M09_M09_Useable_Smoking_Lean_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Useable_Useable_Smoking_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        flags = pScriptVariables->flags;
        pScriptVariables->flags = (flags & ~4) | ((((flags >> 1) ^ 1) & 1) * 4);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Useable_Smoking_Lean_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Smoking_Imports(pSS);
}

f32 M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF smoker;
        volatile anim leanForward;
        volatile anim smoking;
        volatile anim leanBackward;
    } LookupFrame;
    typedef char check_lookup_frame[(sizeof(void *) != 4 || sizeof(LookupFrame) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        anim clip;
        const char *path;
        anim cached;
    } AnimationLookup;
    typedef char check_animation_lookup[(sizeof(void *) != 4 || sizeof(AnimationLookup) == 0x20) ? 1 : -1];
    anim *leanForwardClip = &M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanForward;
    anim *smokingClip = &M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking;
    anim *leanBackwardClip = &M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanBackward;
    LocalVarEntry *pFrame;
    LookupFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (LookupFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(AnimationLookup));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AnimationLookup);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile AnimationLookup *args = (volatile AnimationLookup *)pFrame->m_pNextVariables;
        args->path = "/_Special/Smoking_LeanForward";
        args->cached = *leanForwardClip;
    }
        return __ob_rt_alien_call(pSS, frame->smoker, pFrame, 2, &Alllevels_Basefunc_ResolveAnimationId_fc);
    case 2: {
        AnimationLookup *lookup = (AnimationLookup *)pFrame->m_pNextVariables;
        lookup->path = "/_Special/Smoking";
        frame->leanForward = lookup->clip;
        *leanForwardClip = frame->leanForward;
    }
        ((volatile AnimationLookup *)pFrame->m_pNextVariables)->cached = *smokingClip;
        return __ob_rt_alien_call(pSS, frame->smoker, pFrame, 3, &Alllevels_Basefunc_ResolveAnimationId_fc);
    case 3: {
        AnimationLookup *lookup = (AnimationLookup *)pFrame->m_pNextVariables;
        lookup->path = "/_Special/Smoking_LeanBackward";
        frame->smoking = lookup->clip;
        *smokingClip = frame->smoking;
    }
        ((volatile AnimationLookup *)pFrame->m_pNextVariables)->cached = *leanBackwardClip;
        return __ob_rt_alien_call(pSS, frame->smoker, pFrame, 4, &Alllevels_Basefunc_ResolveAnimationId_fc);
    case 4: {
        const AnimationLookup *lookup = (AnimationLookup *)pFrame->m_pNextVariables;
        M09_M09_Useable_Smoking_Lean_savedAnimationsLookedUp = 1;
        frame->leanBackward = lookup->clip;
        *leanBackwardClip = frame->leanBackward;
        break;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Useable_Smoking_Lean_TakePuff(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef char check_animation_arguments[(sizeof(void *) != 4 || sizeof(AnimationArguments) == 0x1c) ? 1 : -1];
    enum { PlayOnce = 1 };
    const anim *puffClip = &M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking;
    LocalVarEntry *pFrame;
    M09_M09_Useable_Smoking_Lean_TakePuff_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Useable_Smoking_Lean_TakePuff_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(AnimationArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AnimationArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
        args->clip = *puffClip;
        args->mode = PlayOnce;
    }
        return __ob_rt_alien_call(pSS, frame->smoker, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations_Frame M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations;
} M09_M09_Useable_Smoking_Lean_BeginSmoking_Children;

f32 M09_M09_Useable_Smoking_Lean_BeginSmoking(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M09_M09_Useable_Smoking_Lean_BeginSmoking_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M09_M09_Useable_Smoking_Lean_BeginSmoking_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Useable_Smoking_Lean_BeginSmoking_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Useable_Smoking_Lean_BeginSmoking_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(M09_M09_Useable_Smoking_Lean_savedAnimationsLookedUp & 0xFF)) {
            ((M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations_Frame *)pFrame->m_pNextVariables)->smoker = vframe->smoker;
            __ob_rt_call(pSS, pFrame, 2, &M09_M09_Useable_Smoking_Lean_LookUpSmokingAnimations_fc);
            return SC_CONTINUE;
        }
play_smoking_animation:
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *args = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables;
            args->clip = M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanForward;
            args->spot = pSS->m_rThis;
            args->landing = 10.0f;
            args->playbackMode = ANIMCON_StopMatching;
        }
        return __ob_rt_alien_call(pSS, vframe->smoker, pFrame, 3U, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
    case 2:
        goto play_smoking_animation;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Useable_Smoking_Lean_EndSmoking(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef char check_animation_arguments[(sizeof(void *) != 4 || sizeof(AnimationArguments) == 0x1c) ? 1 : -1];
    enum { PlayOnce = 1 };
    const anim *endClip = &M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanBackward;
    LocalVarEntry *pFrame;
    M09_M09_Useable_Smoking_Lean_EndSmoking_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Useable_Smoking_Lean_EndSmoking_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(AnimationArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AnimationArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
        args->clip = *endClip;
        args->mode = PlayOnce;
    }
        return __ob_rt_alien_call(pSS, frame->smoker, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Useable_Smoking_Lean_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Useable_Smoking_Lean_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Smoking_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M09_M09_Useable_Smoking_Lean_StaticImports(ScriptState *pSS) {
}

void M09_M09_Useable_Smoking_Lean_Initialize(void) {
    M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanForward = 0;
    M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking = 0;
    M09_M09_Useable_Smoking_Lean_savedAnim__Special_Smoking_LeanBackward = 0;
    M09_M09_Useable_Smoking_Lean_savedAnimationsLookedUp = 0;
}

void M09_M09_Useable_Smoking_Lean_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Useable_Smoking_Lean_UnpackStaticResources(ScriptState *pSS) {
}
