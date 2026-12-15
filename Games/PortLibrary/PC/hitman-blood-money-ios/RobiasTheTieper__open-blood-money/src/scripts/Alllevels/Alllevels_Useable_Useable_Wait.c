#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Wait.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayStandAnimationByTension_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_IdleState_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Wait_IdleState;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_IsReserved_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Wait_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_ReleaseUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_UseObject_fc;
f32 Alllevels_Useable_Useable_Wait_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Wait_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Wait_IdleState_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Wait_IsReserved(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Wait_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Wait_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Wait_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Wait_Initialize(void);
void Alllevels_Useable_Useable_Wait_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Wait_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Wait_ReleaseUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Wait_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Wait_functions[] = {
    &Alllevels_Useable_Useable_Wait_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Wait_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Wait_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Wait_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_root_enter_fc = { Alllevels_Useable_Useable_Wait_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_IdleState_run_fc = { Alllevels_Useable_Useable_Wait_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_IsReserved_fc = { Alllevels_Useable_Useable_Wait_IsReserved, sizeof(Alllevels_Useable_Useable_Wait_IsReserved_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Wait_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Wait_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Wait_TryReserveUsePoint_Frame, selfRef), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_root_run_fc = { Alllevels_Useable_Useable_Wait_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_ReleaseUsePoint_fc = { Alllevels_Useable_Useable_Wait_ReleaseUsePoint, sizeof(Alllevels_Useable_Useable_Wait_ReleaseUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Wait_ReleaseUsePoint_Frame, selfRef), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Wait_UseObject_fc = { Alllevels_Useable_Useable_Wait_UseObject, sizeof(Alllevels_Useable_Useable_Wait_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Wait_UseObject_Frame, flags), 0 };
static unsigned short Alllevels_Useable_Useable_Wait_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Wait_Variables, animName0), SC_MEMBER_END(Alllevels_Useable_Useable_Wait_Variables, animName2), FIXUP_END };
const STATECONTROLLER Alllevels_Useable_Useable_Wait_root = { &Alllevels_Useable_Useable_Wait_root_run_fc, &Alllevels_Useable_Useable_Wait_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Wait_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, Alllevels_Useable_Useable_Wait_root_strings };
const STATECONTROLLER Alllevels_Useable_Useable_Wait_IdleState = { &Alllevels_Useable_Useable_Wait_IdleState_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Wait_functions, 2, 2, &Alllevels_Useable_Useable_Wait_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Wait_properties[] = { { SIT_FLOAT, 1 }, { SIT_STRING, 1 }, { SIT_FLOAT, 1 }, { SIT_STRING, 1 }, { SIT_FLOAT, 1 }, { SIT_STRING, 1 }, { SIT_FLOAT, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Wait_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Wait = {
    "Alllevels_Useable_Useable_Wait",
    sizeof(Alllevels_Useable_Useable_Wait_Variables),
    0x0,
    &Alllevels_Useable_Useable_Wait_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Wait_Initialize,
    Alllevels_Useable_Useable_Wait_statics,
    Alllevels_Useable_Useable_Wait_Imports,
    Alllevels_Useable_Useable_Wait_StaticImports,
    Alllevels_Useable_Useable_Wait_UnpackResources,
    Alllevels_Useable_Useable_Wait_UnpackStaticResources,
    Alllevels_Useable_Useable_Wait_properties
};

f32 Alllevels_Useable_Useable_Wait_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Wait_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->anim0 = 0;
        vars->anim1 = 0;
        vars->anim2 = 0;
        vars->inUse = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Wait_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Wait_Variables *vars = pSS->m_pScriptVariables;

    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&vars->waitDuration, sizeof(vars->waitDuration));
    SF.Input(&vars->animName0, sizeof(vars->animName0));
    SF.Input(&vars->animChance0, sizeof(vars->animChance0));
    SF.Input(&vars->animName1, sizeof(vars->animName1));
    SF.Input(&vars->animChance1, sizeof(vars->animChance1));
    SF.Input(&vars->animName2, sizeof(vars->animName2));
    SF.Input(&vars->animChance2, sizeof(vars->animChance2));
}

f32 Alllevels_Useable_Useable_Wait_IdleState_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Wait_IsReserved(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Wait_IsReserved_Frame *frame;
    const Alllevels_Useable_Useable_Wait_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Wait_IsReserved_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = vars->inUse;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Wait_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Wait_TryReserveUsePoint_Frame *frame;
    volatile Alllevels_Useable_Useable_Wait_TryReserveUsePoint_Frame *vframe;
    s32 flags;
    Alllevels_Useable_Useable_Wait_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Wait_TryReserveUsePoint_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Wait_TryReserveUsePoint_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flags = vars->waitFlags;
        if (flags & 1) {
            frame->result = 0;
            break;
        }
        vars->waitFlags = flags | 1;
        frame->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->selfRef);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Wait_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Wait_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Wait_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Wait_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Wait_Initialize(void) {
}

void Alllevels_Useable_Useable_Wait_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Wait_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Wait_ReleaseUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Wait_ReleaseUsePoint_Frame *frame;
    volatile Alllevels_Useable_Useable_Wait_ReleaseUsePoint_Frame *vframe;
    s32 flags;
    Alllevels_Useable_Useable_Wait_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Wait_ReleaseUsePoint_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Wait_ReleaseUsePoint_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flags = vars->waitFlags;
        if (flags & 1) {
            vars->waitFlags = flags & ~1;
            {
                typedef void (*ObjectMethod)(REF);
                const volatile REF *self = &pSS->m_rThis;
                const volatile ObjectMethod *slot = &ScriptImports.Zusepoint__Unlock;
                volatile REF *argument = &vframe->selfRef;
                REF receiver = *self;
                ObjectMethod method = *slot;
                *argument = receiver;
                method(*argument);
            }
            frame->result = 1;
            break;
        }
        frame->result = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Wait_UseObject(ScriptState *pSS) {
    enum {
        BaseNextVariablesSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame),
    };
    u16 frameSize = BaseNextVariablesSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile Alllevels_Useable_Useable_Wait_UseObject_Frame *frame = (volatile Alllevels_Useable_Useable_Wait_UseObject_Frame *)pFrame;
    Alllevels_Useable_Useable_Wait_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->actor != 0) {
            u16 reqSize = SF.GetAlienVirtualTableEntry(frame->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET)->m_lInputSize;
            if (frameSize < reqSize) {
                frameSize = reqSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = 11;
    case 1:
        if (vars->animChance0 != 0.0f && vars->animName0 != "") {
            if ((s16)vars->anim0 == 0) {
                ScriptState *alien = SF.GetAlienScriptState(frame->actor);
                if (alien == NULL) {
                    return SC_TERMINATE;
                }
                vars->anim0 = ScriptImports.Zlink__Getanim(alien->m_rThis, vars->animName0);
            }
        }
        if (vars->animChance1 != 0.0f && vars->animName1 != "") {
            if ((s16)vars->anim1 == 0) {
                ScriptState *alien = SF.GetAlienScriptState(frame->actor);
                if (alien == NULL) {
                    return SC_TERMINATE;
                }
                vars->anim1 = ScriptImports.Zlink__Getanim(alien->m_rThis, vars->animName1);
            }
        }
        if (vars->animChance2 != 0.0f && vars->animName2 != "") {
            if ((s16)vars->anim2 == 0) {
                ScriptState *alien = SF.GetAlienScriptState(frame->actor);
                if (alien == NULL) {
                    return SC_TERMINATE;
                }
                vars->anim2 = ScriptImports.Zlink__Getanim(alien->m_rThis, vars->animName2);
            }
        }
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            const FUNCTIONCONTROLLER *fc = SF.GetAlienVirtualTableEntry(frame->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET);
            if (frame->actor != 0) {
                u16 reqSize = fc->m_lInputSize;
                if ((u16)pFrame->m_lNextVariablesSize < reqSize) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, reqSize);
                }
            }
            {
                volatile Alllevels_Basefunc_CopyActorToReference_Frame *args = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
                args->target = pSS->m_rThis;
                args->quickTurnByte &= 0xFE;
                ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
            }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 2, fc);
        }
    case 2:
        frame->flags = (((Alllevels_Useable_Useable_Wait_UseObject_Frame *)pFrame)->flags & 0xFE) | (((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->resultByte & 1);
        frame->endTime = ScriptImports.Engine__Gettime() + vars->waitDuration;
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
wait_loop:
        if (!(frame->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        }
    case 10:
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        vars->inUse = 0;
        frame->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->selfRef);
        break;
    case 6:
        frame->roll = ScriptImports.Engine__Random();
        if (vars->animChance0 != 0.0f && frame->roll < vars->animChance0) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = vars->anim0;
                args->playbackMode = ANIMCON_StopMatching;
            }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        }
        if (vars->animChance1 != 0.0f && frame->roll < vars->animChance1) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = vars->anim1;
                args->playbackMode = ANIMCON_StopMatching;
            }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        }
        if (vars->animChance2 != 0.0f && frame->roll < vars->animChance2) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = vars->anim2;
                args->playbackMode = ANIMCON_StopMatching;
            }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        }
        goto wait_loop;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
