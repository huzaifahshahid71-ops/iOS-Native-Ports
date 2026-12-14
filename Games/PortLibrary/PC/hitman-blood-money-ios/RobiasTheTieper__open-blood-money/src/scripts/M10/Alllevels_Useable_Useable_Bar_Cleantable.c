#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Bar_Cleantable.h"
#include "Alllevels/Basefunc.h"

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

extern anim Alllevels_Useable_Useable_Bar_Cleantable_savedAnim_Special_Clean_Table;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_state1_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_state1;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_UseObject_fc;
void Alllevels_Useable_Useable_Bar_Cleantable_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Bar_Cleantable_state1_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Bar_Cleantable_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Bar_Cleantable_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Bar_Cleantable_Initialize(void);
void Alllevels_Useable_Useable_Bar_Cleantable_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Bar_Cleantable_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Bar_Cleantable_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Bar_Cleantable_functions[] = {
    &Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Bar_Cleantable_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_state1_run_fc = { Alllevels_Useable_Useable_Bar_Cleantable_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_root_run_fc = { Alllevels_Useable_Useable_Bar_Cleantable_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_UseObject_fc = { Alllevels_Useable_Useable_Bar_Cleantable_UseObject, sizeof(Alllevels_Useable_Useable_Bar_Cleantable_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Bar_Cleantable_UseObject_Frame, useResult), 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_root = { &Alllevels_Useable_Useable_Bar_Cleantable_root_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Bar_Cleantable_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Bar_Cleantable_state1 = { &Alllevels_Useable_Useable_Bar_Cleantable_state1_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Bar_Cleantable_functions, 2, 2, &Alllevels_Useable_Useable_Bar_Cleantable_root, 0 };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Bar_Cleantable_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Bar_Cleantable_savedAnim_Special_Clean_Table), &Alllevels_Useable_Useable_Bar_Cleantable_savedAnim_Special_Clean_Table }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Bar_Cleantable = {
    "Alllevels_Useable_Useable_Bar_Cleantable",
    0x0,
    0x0,
    &Alllevels_Useable_Useable_Bar_Cleantable_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Bar_Cleantable_Initialize,
    Alllevels_Useable_Useable_Bar_Cleantable_statics,
    Alllevels_Useable_Useable_Bar_Cleantable_Imports,
    Alllevels_Useable_Useable_Bar_Cleantable_StaticImports,
    Alllevels_Useable_Useable_Bar_Cleantable_UnpackResources,
    Alllevels_Useable_Useable_Bar_Cleantable_UnpackStaticResources,
    0
};

void Alllevels_Useable_Useable_Bar_Cleantable_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Object_Imports(pSS);
}

f32 Alllevels_Useable_Useable_Bar_Cleantable_state1_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Bar_Cleantable_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Bar_Cleantable_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Bar_Cleantable_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Bar_Cleantable_Initialize(void) {
    Alllevels_Useable_Useable_Bar_Cleantable_savedAnim_Special_Clean_Table = 0;
}

void Alllevels_Useable_Useable_Bar_Cleantable_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Bar_Cleantable_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} Alllevels_Useable_Useable_Bar_Cleantable_UseObject_Children;

f32 Alllevels_Useable_Useable_Bar_Cleantable_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF user;
        volatile s32 useResult;
    } CleantableFrame;
    typedef char check_cleantable_frame[(sizeof(void *) != 4 || sizeof(CleantableFrame) == 0x1C) ? 1 : -1];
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
        anim clip;
    } AnimationArguments;
    typedef char check_animation_arguments[(sizeof(void *) != 4 || sizeof(AnimationArguments) == 0x1C) ? 1 : -1];
    enum { PlayOnce = 1 };
    enum { UseFrameSize = sizeof(Alllevels_Useable_Useable_Bar_Cleantable_UseObject_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    CleantableFrame *frame = (CleantableFrame *)pFrame;
    anim *cleanTableClip = (anim *)&Alllevels_Useable_Useable_Bar_Cleantable_savedAnim_Special_Clean_Table;
    ScriptState *user;
    volatile UseArguments *use;
    volatile AnimationArguments *animation;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_pNextVariables = SF.Alloc(UseFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = UseFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (*cleanTableClip == 0) {
            user = SF.GetAlienScriptState(frame->user);
            if (user == NULL) {
                return SC_TERMINATE;
            }
            *cleanTableClip = ScriptImports.Zlink__Getanim(user->m_rThis, "/_Special/Clean_Table");
        }
        use = (volatile UseArguments *)pFrame->m_pNextVariables;
        use->target = pSS->m_rThis;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        use->followUp = NULL;
        use->turnToTarget = 1;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
    case 2:
        animation = (volatile AnimationArguments *)pFrame->m_pNextVariables;
        frame->useResult = ((const volatile UseArguments *)animation)->result;
        animation->clip = *cleanTableClip;
        animation->mode = PlayOnce;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
