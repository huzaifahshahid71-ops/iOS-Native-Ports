#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Useable_Useable_Sitdown.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Human_FindSitDownPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_MirrorSitAnimationsForBodyPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDownWithAnimations_fc;
extern const STATECONTROLLER Alllevels_Human_SittingIdleState;
extern const FUNCTIONCONTROLLER Alllevels_Human_MoveToSitPositionAndSit_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Sit_GetUpFront;
extern anim Alllevels_Human_savedAnim_Sit_GetUpFrontFast;
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Lean;
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Start;
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Stop;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_IdleState_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Sitdown_IdleState;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_IsReserved_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Sitdown_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_UseObject_fc;
#ifdef ALLLEVELS_SIT_DOWN_OUTSIDE_HUMAN
f32 Alllevels_Human_SitDownWithAnimations(ScriptState *pSS);
#endif
f32 Alllevels_Useable_Useable_Sitdown_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Sitdown_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdown_IdleState_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdown_IsReserved(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdown_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Sitdown_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Sitdown_Initialize(void);
void Alllevels_Useable_Useable_Sitdown_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Sitdown_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdown_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Sitdown_functions[] = {
    &Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Sitdown_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Sitdown_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_root_enter_fc = { Alllevels_Useable_Useable_Sitdown_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_IdleState_run_fc = { Alllevels_Useable_Useable_Sitdown_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_IsReserved_fc = { Alllevels_Useable_Useable_Sitdown_IsReserved, sizeof(Alllevels_Useable_Useable_Sitdown_IsReserved_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_root_run_fc = { Alllevels_Useable_Useable_Sitdown_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint_fc = { Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint, sizeof(Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdown_UseObject_fc = { Alllevels_Useable_Useable_Sitdown_UseObject, sizeof(Alllevels_Useable_Useable_Sitdown_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Sitdown_UseObject_Frame, sitResult), 0 };
static unsigned short Alllevels_Useable_Useable_Sitdown_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Sitdown_Variables, animName), SC_MEMBER_END(Alllevels_Useable_Useable_Sitdown_Variables, animName), FIXUP_END };
const STATECONTROLLER Alllevels_Useable_Useable_Sitdown_root = { &Alllevels_Useable_Useable_Sitdown_root_run_fc, &Alllevels_Useable_Useable_Sitdown_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Sitdown_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, Alllevels_Useable_Useable_Sitdown_root_strings };
const STATECONTROLLER Alllevels_Useable_Useable_Sitdown_IdleState = { &Alllevels_Useable_Useable_Sitdown_IdleState_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Sitdown_functions, 2, 2, &Alllevels_Useable_Useable_Sitdown_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Sitdown_properties[] = { { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_STRING, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Sitdown_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Sitdown = {
    "Alllevels_Useable_Useable_Sitdown",
    sizeof(Alllevels_Useable_Useable_Sitdown_Variables),
    0x0,
    &Alllevels_Useable_Useable_Sitdown_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Sitdown_Initialize,
    Alllevels_Useable_Useable_Sitdown_statics,
    Alllevels_Useable_Useable_Sitdown_Imports,
    Alllevels_Useable_Useable_Sitdown_StaticImports,
    Alllevels_Useable_Useable_Sitdown_UnpackResources,
    Alllevels_Useable_Useable_Sitdown_UnpackStaticResources,
    Alllevels_Useable_Useable_Sitdown_properties
};

#ifdef ALLLEVELS_SIT_DOWN_OUTSIDE_HUMAN
typedef union {
    Alllevels_Human_FindSitDownPosition_Frame Alllevels_Human_FindSitDownPosition;
    LocalVarEntry header;
    Alllevels_Human_MoveToSitPositionAndSit_Frame Alllevels_Human_MoveToSitPositionAndSit;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Human_SitDownWithAnimations_Children;

f32 Alllevels_Human_SitDownWithAnimations(ScriptState *pSS) {
    enum {
        SitDownChildFrameSize = sizeof(Alllevels_Human_SitDownWithAnimations_Children),
        SitDownExitCheck = 6,
        SitIndefinitely = -1,
        IsSeated = 1 << 19,
        AlternateSitHandler = 1 << 17,
        NeedsSitTransition = 1 << 21,
        PendingActivity = 1 << 5,
        MaySit = 1,
        PreservePose = 1 << 1
    };
    Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *frame = (Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *)__ob_rt_frame(pSS);
    Alllevels_Human_Variables *actor = pSS->m_pScriptVariables;
    volatile Alllevels_Human_FindSitDownPosition_Frame *check;
    LocalVarEntry *child;
    u32 activityFlags;
    REF self;

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(SitDownChildFrameSize);
        frame->header.m_pNextVariables = child;
        if (child == NULL) {
            frame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        frame->header.m_lNextVariablesSize = SitDownChildFrameSize;
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        actor->requestedBodyPosition = (s8)((volatile Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *)frame)->bodyPosition;
        __ob_rt_call(pSS, &frame->header, 2, &Alllevels_Human_MirrorSitAnimationsForBodyPosition_fc);
        return SC_CONTINUE;
    case 2:
        if (actor->getUpAnim != Alllevels_Human_savedAnim_Sit_GetUpFront &&
            actor->getUpFastAnim == Alllevels_Human_savedAnim_Sit_GetUpFrontFast) {
            actor->getUpFastAnim = actor->getUpAnim;
        }
        frame->resultFlags = ((volatile Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *)frame)->resultFlags & ~PreservePose;
        frame->previousBodyPosition = ScriptImports.Zhm3Actor__Getbodyposition(pSS->m_rThis);
        ((Alllevels_Human_FindSitDownPosition_Frame *)frame->header.m_pNextVariables)->posture = actor->requestedBodyPosition;
        ((Alllevels_Human_FindSitDownPosition_Frame *)frame->header.m_pNextVariables)->checkMode = ((volatile Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *)frame)->usePoint;
        __ob_rt_call(pSS, &frame->header, 3, &Alllevels_Human_FindSitDownPosition_fc);
        return SC_CONTINUE;
    case 3:
        check = (volatile Alllevels_Human_FindSitDownPosition_Frame *)frame->header.m_pNextVariables;
        frame->resultFlags = (frame->resultFlags & ~MaySit) | check->found;
        if (!((volatile Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *)frame)->maySit) {
            break;
        }
        actor->previousBodyPosition = ScriptImports.Zhm3Actor__Getbodyposition(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Setbodypositionunknown(pSS->m_rThis);
        if (((volatile Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *)frame)->duration == 0) {
            actor->wakeTime = SitIndefinitely;
        } else {
            actor->wakeTime = (s16)(ScriptImports.Engine__Gettime() + (f32)((volatile Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *)frame)->duration);
        }
        activityFlags = (actor->actorFlags & ~IsSeated) |
            ((u32)((volatile Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *)frame)->staySeated << 19);
        actor->actorFlags = activityFlags;
        if ((activityFlags & (IsSeated | AlternateSitHandler)) == IsSeated) {
            actor->pendingState = 0;
            actor->actorFlags = (activityFlags & ~PendingActivity) | NeedsSitTransition;
            __ob_rt_call(pSS, &frame->header, 4, &Alllevels_Human_MoveToSitPositionAndSit_fc);
            return SC_CONTINUE;
        }
    case 5:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_sitdown, NULL, self);
        if (!__ob_rt_check_timeout(pSS, SitDownExitCheck)) {
            break;
        }
        return 0.0f;
    case 4:
        ((ScriptStateChangeArguments *)frame->header.m_pNextVariables)->target = &Alllevels_Human_SittingIdleState;
        __ob_rt_call_state(pSS, &frame->header, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SitDownExitCheck:
        break;
    }
    SF.Free(frame->header.m_pNextVariables);
    frame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Useable_Useable_Sitdown_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Sitdown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->anim = 0;
        pScriptVariables->isSitting = 0;
        pScriptVariables->isAvailable = 1;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Sitdown_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Sitdown_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->sitDuration, sizeof(pScriptVariables->sitDuration));
    SF.Input(&pScriptVariables->bodyPosition, sizeof(pScriptVariables->bodyPosition));
    SF.Input(&pScriptVariables->animName, sizeof(pScriptVariables->animName));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->useHumanSitDown = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->pullChair = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->staySeated = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->leanRelaxed = importedValue;
}

f32 Alllevels_Useable_Useable_Sitdown_IdleState_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Sitdown_IsReserved(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Sitdown_IsReserved_Frame *frame;
    Alllevels_Useable_Useable_Sitdown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Sitdown_IsReserved_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ((u32)pScriptVariables->sitdownFlags >> 5) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_Frame *frame;
    const volatile Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_Frame *vframe;
    s32 sitdownFlags;
    Alllevels_Useable_Useable_Sitdown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile Alllevels_Useable_Useable_Sitdown_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        sitdownFlags = pScriptVariables->sitdownFlags;
        if (sitdownFlags & SITDOWN_FLAG_IS_SITTING) {
            frame->result = 0;
            break;
        }
        pScriptVariables->sitdownFlags = sitdownFlags | SITDOWN_FLAG_IS_SITTING;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Sitdown_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Sitdown_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Sitdown_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Sitdown_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Sitdown_Initialize(void) {
}

void Alllevels_Useable_Useable_Sitdown_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Sitdown_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint_Frame *frame;
    s32 sitdownFlags;
    Alllevels_Useable_Useable_Sitdown_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Sitdown_ReleaseUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        sitdownFlags = pScriptVariables->sitdownFlags;
        if (sitdownFlags & SITDOWN_FLAG_IS_SITTING) {
            pScriptVariables->sitdownFlags = sitdownFlags & ~SITDOWN_FLAG_IS_SITTING;
            {
                typedef void (*ObjectMethod)(REF);
                const volatile REF *self = &pSS->m_rThis;
                const volatile ObjectMethod *slot = &ScriptImports.Zusepoint__Unlock;
                volatile REF *argument = &frame->m_rThis;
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

typedef union {
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
    Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame Alllevels_Human_SitDownWithAnimations;
} Alllevels_Useable_Useable_Sitdown_UseObject_Children;

f32 Alllevels_Useable_Useable_Sitdown_UseObject(ScriptState *pSS) {
    s32 firstArgument;
    s32 secondArgument;
    ScriptState *alien;
    Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *next;
    Alllevels_Human_SitDown_Frame *next2;
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Sitdown_UseObject_Frame *frame;
    volatile Alllevels_Useable_Useable_Sitdown_UseObject_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    Alllevels_Useable_Useable_Sitdown_Variables *pScriptVariables;
    Alllevels_Human_Variables *alienVariables;
    Alllevels_Human_Variables *alienVariables2;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Sitdown_UseObject_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Sitdown_UseObject_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Useable_Useable_Sitdown_UseObject_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Useable_Useable_Sitdown_UseObject_Children);
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        if (pScriptVariables->anim == 0 && ScriptImports.Istring__Isempty(pScriptVariables->animName) == 0) {
            alien = SF.GetAlienScriptState((vframe->actor));
            result = SC_TERMINATE;
            if (alien == NULL) {
                return result;
            }
            pScriptVariables->anim = ScriptImports.Zlink__Getanim(alien->m_rThis, pScriptVariables->animName);
        }
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (!ScriptImports.Istring__Isempty(pScriptVariables->animName)) {
            alien = SF.GetAlienScriptState((vframe->actor));
            result = SC_TERMINATE;
            if (alien == NULL) {
                return result;
            }
            (*(u16 *)&((Alllevels_Human_Variables *)alien->m_pScriptVariables)->savedClip) = pScriptVariables->anim;
        }
        if (pScriptVariables->sitdownFlags & SITDOWN_FLAG_LEAN_RELAXED) {
            alien = SF.GetAlienScriptState((vframe->actor));
            result = SC_TERMINATE;
            if (alien == NULL) {
                return result;
            }
            alienVariables2 = alien->m_pScriptVariables;
            (*(u16 *)&alienVariables2->sitIdleAnim) = Alllevels_Human_savedAnim_Sit_SitRelaxed_Start;
            (*(u16 *)&alienVariables2->getUpIdleAnim) = Alllevels_Human_savedAnim_Sit_SitRelaxed_Stop;
            (*(u16 *)&alienVariables2->seatedClip) = Alllevels_Human_savedAnim_Sit_SitRelaxed_Lean;
        }
        if (pScriptVariables->sitdownFlags & SITDOWN_FLAG_USE_HUMAN_SIT_DOWN) {
            alien = SF.GetAlienScriptState((vframe->actor));
            result = SC_TERMINATE;
            if (alien == NULL) {
                return result;
            }
            alienVariables = alien->m_pScriptVariables;
            (*(ScriptFlagWord *)&alienVariables->actorFlags).word = ((*(ScriptFlagWord *)&alienVariables->actorFlags).word & ~(HUMAN_FLAG_PULL_CHAIR)) | (((pScriptVariables->sitdownFlags >> 3) & 1U) << 17);
            firstArgument = pScriptVariables->sitDuration;
            secondArgument = pScriptVariables->bodyPosition;
            next2 = (Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
            *(volatile ScriptArgumentWord *)&next2->duration = *(const ScriptArgumentWord *)&firstArgument;
            *(volatile s32 *)&next2->postureArg = secondArgument;
            ((volatile Alllevels_Human_SitDown_Frame *)next2)->staySeatedByte = (((volatile Alllevels_Human_SitDown_Frame *)next2)->staySeatedByte & 0xFE) | ((pScriptVariables->sitdownFlags & (SITDOWN_FLAG_STAY_SEATED | SITDOWN_FLAG_IS_AVAILABLE)) == (SITDOWN_FLAG_STAY_SEATED | SITDOWN_FLAG_IS_AVAILABLE));
            return __ob_rt_alien_call(pSS, (vframe->actor), pFrame, 2, &Alllevels_Human_SitDown_fc);
        }
        firstArgument = pScriptVariables->sitDuration;
        secondArgument = pScriptVariables->bodyPosition;
        next = (Alllevels_Useable_Useable_Sitdown_StartSittingDown_Frame *)pFrame->m_pNextVariables;
        *(volatile ScriptArgumentWord *)&next->duration = *(const ScriptArgumentWord *)&firstArgument;
        *(volatile u32 *)&next->usePoint = pSS->m_rThis;
        *(volatile s32 *)&next->bodyPosition = secondArgument;
        *(volatile u8 *)&next->frameFlags = (*(volatile u8 *)&next->frameFlags & 0xFE) | ((pScriptVariables->sitdownFlags & (SITDOWN_FLAG_STAY_SEATED | SITDOWN_FLAG_IS_AVAILABLE)) == (SITDOWN_FLAG_STAY_SEATED | SITDOWN_FLAG_IS_AVAILABLE));
        return __ob_rt_alien_call(pSS, (vframe->actor), pFrame, 3, &Alllevels_Human_SitDownWithAnimations_fc);
    case 2:
        vframe->sitResult = (frame->sitResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    case 3:
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return result;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pScriptVariables->isAvailable = 0;
        pScriptVariables->isSitting = 0;
        vframe->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
