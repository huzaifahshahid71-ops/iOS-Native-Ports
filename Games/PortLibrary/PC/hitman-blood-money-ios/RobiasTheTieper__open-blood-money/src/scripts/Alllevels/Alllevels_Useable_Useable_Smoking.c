#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Useable_Useable_Smoking.h"
#include "Alllevels/Basefunc.h"
#include "Alllevels/Civilian.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForIdleAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

extern anim Alllevels_Useable_Useable_Smoking_savedAnim_Ambient_02_Smoking;

extern anim Alllevels_Useable_Useable_Smoking_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_RemoveCigarette_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_IdleState_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Smoking_IdleState;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_TakePuff_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_BeginSmoking_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_EndSmoking_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Smoking_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_UseObject_fc;
f32 Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Smoking_RemoveCigarette(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Smoking_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Smoking_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Smoking_IdleState_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Smoking_TakePuff(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Smoking_BeginSmoking(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Smoking_EndSmoking(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Smoking_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Smoking_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Smoking_Initialize(void);
void Alllevels_Useable_Useable_Smoking_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Smoking_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Smoking_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Smoking_functions[] = {
    &Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Smoking_UseObject_fc,
    &Alllevels_Useable_Useable_Smoking_BeginSmoking_fc,
    &Alllevels_Useable_Useable_Smoking_TakePuff_fc,
    &Alllevels_Useable_Useable_Smoking_EndSmoking_fc,
    &Alllevels_Useable_Useable_Smoking_RemoveCigarette_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand_fc = { Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand, sizeof(Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand_Frame, unknown23), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_RemoveCigarette_fc = { Alllevels_Useable_Useable_Smoking_RemoveCigarette, sizeof(Alllevels_Useable_Useable_Smoking_RemoveCigarette_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Smoking_RemoveCigarette_Frame, actorScript), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_root_enter_fc = { Alllevels_Useable_Useable_Smoking_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_IdleState_run_fc = { Alllevels_Useable_Useable_Smoking_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_TakePuff_fc = { Alllevels_Useable_Useable_Smoking_TakePuff, sizeof(Alllevels_Useable_Useable_Smoking_TakePuff_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Smoking_TakePuff_Frame, pauseSeconds), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_BeginSmoking_fc = { Alllevels_Useable_Useable_Smoking_BeginSmoking, sizeof(Alllevels_Useable_Useable_Smoking_BeginSmoking_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_EndSmoking_fc = { Alllevels_Useable_Useable_Smoking_EndSmoking, sizeof(Alllevels_Useable_Useable_Smoking_EndSmoking_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_root_run_fc = { Alllevels_Useable_Useable_Smoking_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Smoking_UseObject_fc = { Alllevels_Useable_Useable_Smoking_UseObject, sizeof(Alllevels_Useable_Useable_Smoking_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Smoking_UseObject_Frame, results), 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Smoking_root = { &Alllevels_Useable_Useable_Smoking_root_run_fc, &Alllevels_Useable_Useable_Smoking_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Smoking_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Smoking_IdleState = { &Alllevels_Useable_Useable_Smoking_IdleState_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Smoking_functions, 2, 2, &Alllevels_Useable_Useable_Smoking_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Smoking_properties[] = { { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Smoking_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Smoking_savedAnim_Ambient_02_Smoking), &Alllevels_Useable_Useable_Smoking_savedAnim_Ambient_02_Smoking }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Smoking_savedAnim_Movement_Ambient_Stand_Relaxed), &Alllevels_Useable_Useable_Smoking_savedAnim_Movement_Ambient_Stand_Relaxed }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Smoking = {
    "Alllevels_Useable_Useable_Smoking",
    sizeof(Alllevels_Useable_Useable_Smoking_Variables),
    0x0,
    &Alllevels_Useable_Useable_Smoking_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Smoking_Initialize,
    Alllevels_Useable_Useable_Smoking_statics,
    Alllevels_Useable_Useable_Smoking_Imports,
    Alllevels_Useable_Useable_Smoking_StaticImports,
    Alllevels_Useable_Useable_Smoking_UnpackResources,
    Alllevels_Useable_Useable_Smoking_UnpackStaticResources,
    Alllevels_Useable_Useable_Smoking_properties
};

f32 Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile REF actor;
        volatile REF item;
        volatile u8 flags;
    } AttachFrame;
    typedef char check_attach_frame[(sizeof(void *) != 4 || sizeof(AttachFrame) == 0x24) ? 1 : -1];
    enum { ITEM_ATTACHED = 1 };
    enum { UseRightHand = 4 };
    LocalVarEntry *pFrame;
    AttachFrame *arguments;
    const Alllevels_Useable_Useable_Smoking_Variables *variables;
    u8 attached;

    pFrame = __ob_rt_frame(pSS);
    arguments = (AttachFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        arguments->flags &= ~ITEM_ATTACHED;
        if (ScriptImports.Item__Getowner(arguments->item) == 0 ||
            ScriptImports.Item__Getowner(arguments->item) == arguments->actor) {
            if (ScriptImports.Item__Getowner(arguments->item) == 0) {
                attached = ScriptImports.Item__Setowner(arguments->actor, arguments->item);
                arguments->flags = (arguments->flags & ~ITEM_ATTACHED) | (attached & ITEM_ATTACHED);
                if (!(arguments->flags & ITEM_ATTACHED)) {
                    arguments->result = arguments->flags & ITEM_ATTACHED;
                    break;
                }
            }
            if (variables->flags & UseRightHand) {
                attached = ScriptImports.Item__Attachrhand(arguments->actor, arguments->item);
                arguments->flags = (arguments->flags & ~ITEM_ATTACHED) | (attached & ITEM_ATTACHED);
            } else {
                attached = ScriptImports.Item__Attachlhand(arguments->actor, arguments->item);
                arguments->flags = (arguments->flags & ~ITEM_ATTACHED) | (attached & ITEM_ATTACHED);
            }
        } else {
            arguments->flags &= ~ITEM_ATTACHED;
        }
        arguments->result = arguments->flags & ITEM_ATTACHED;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Smoking_RemoveCigarette(ScriptState *pSS) {
    enum { UseRightHand = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Useable_Useable_Smoking_Variables *variables = pSS->m_pScriptVariables;
    volatile Alllevels_Useable_Useable_Smoking_RemoveCigarette_Frame *cleanup = (volatile Alllevels_Useable_Useable_Smoking_RemoveCigarette_Frame *)pFrame;
    ScriptState *actor;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (cleanup->cigarette != 0) {
            if (variables->flags & UseRightHand) {
                ScriptImports.Item__Detachrhand(cleanup->smoker, cleanup->cigarette);
            } else {
                ScriptImports.Item__Detachlhand(cleanup->smoker, cleanup->cigarette);
            }
            ScriptImports.Item__Setownerparent(0, cleanup->returnParent, cleanup->cigarette);
            ScriptImports.Item__Hideitem(cleanup->cigarette);
            ScriptImports.Cigs__Freecig(cleanup->cigarettePool, cleanup->cigarette);
        }
        cleanup->actorScript = SF.FindScriptStateByRef(cleanup->smoker, "alllevels.basefunc");
        if (cleanup->mouthEmitter != 0) {
            cleanup->emitterToHide = cleanup->mouthEmitter;
            ScriptImports.Zgeom__Hide(cleanup->emitterToHide, 1);
            actor = SF.GetAlienScriptState(cleanup->actorScript);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Removemouthemitter(actor->m_rThis, cleanup->mouthEmitter);
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Smoking_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 flags;
    Alllevels_Useable_Useable_Smoking_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flags = vars->flags & ~4;
        vars->flags = (flags & ~4) | ((flags * 2) & 4);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Smoking_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Smoking_Variables *vars;

    vars = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&vars->puffCount, sizeof(vars->puffCount));
    SF.Input(&vars->cigarettePool, sizeof(vars->cigarettePool));
    SF.Input(&vars->maxPauseSeconds, sizeof(vars->maxPauseSeconds));
    SF.Input(&importedValue, sizeof(importedValue));
    vars->defaultUseRightHand = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    vars->disableHoldAnims = importedValue;
}

f32 Alllevels_Useable_Useable_Smoking_IdleState_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Smoking_TakePuff(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF smoker;
        volatile s32 pauseSeconds;
    } PuffFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef struct {
        LocalVarEntry header;
        const FUNCTIONCONTROLLER *whileRunning;
    } AnimationWaitArguments;
    enum { UseRightHand = 4 };
    enum { PlayOnce = 1,
        PlayIdle = 5,
        MirrorClip = 0x8000 };
    const anim *smokingClip = (const anim *)&Alllevels_Useable_Useable_Smoking_savedAnim_Ambient_02_Smoking;
    const anim *idleClip = (const anim *)&Alllevels_Useable_Useable_Smoking_savedAnim_Movement_Ambient_Stand_Relaxed;
    LocalVarEntry *pFrame;
    PuffFrame *frame;
    const Alllevels_Useable_Useable_Smoking_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (PuffFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(AnimationArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AnimationArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags & UseRightHand) {
            {
                volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
                args->clip = *smokingClip;
                args->mode = PlayOnce | MirrorClip;
            }
            return __ob_rt_alien_call(pSS, frame->smoker, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        }
        {
            volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
            args->clip = *smokingClip;
            args->mode = PlayOnce;
        }
        return __ob_rt_alien_call(pSS, frame->smoker, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    case 2:
    case 3:
        if (variables->maxPauseSeconds > 0) {
            frame->pauseSeconds = ScriptImports.Engine__Random() * (f32)variables->maxPauseSeconds + 2.0f;
            {
                volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
                args->clip = *idleClip;
                args->mode = PlayIdle;
            }
            return __ob_rt_alien_call(pSS, frame->smoker, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        }
        break;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return frame->pauseSeconds;
    case 5:
        ((volatile AnimationWaitArguments *)pFrame->m_pNextVariables)->whileRunning = NULL;
        return __ob_rt_alien_call(pSS, frame->smoker, pFrame, 6, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Smoking_BeginSmoking(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Smoking_EndSmoking(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Smoking_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Smoking_root_enter_fc);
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

void Alllevels_Useable_Useable_Smoking_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Smoking_Initialize(void) {
    Alllevels_Useable_Useable_Smoking_savedAnim_Ambient_02_Smoking = 0;
    Alllevels_Useable_Useable_Smoking_savedAnim_Movement_Ambient_Stand_Relaxed = 0;
}

void Alllevels_Useable_Useable_Smoking_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Smoking_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand_Frame Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand;
    Alllevels_Useable_Useable_Smoking_RemoveCigarette_Frame Alllevels_Useable_Useable_Smoking_RemoveCigarette;
} Alllevels_Useable_Useable_Smoking_UseObject_Children;

f32 Alllevels_Useable_Useable_Smoking_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF user;
        u8 results;
        volatile s32 puffs;
        volatile s32 idleRepeats;
        volatile REF cigarette;
        volatile REF heldItem;
        volatile REF cigaretteParent;
        volatile REF smoke;
        volatile REF actor;
        volatile REF civilianScript;
        volatile s32 useResult;
        volatile REF cigarettePool;
        volatile REF smokeToShow;
    } SmokingFrame;
    typedef char check_smoking_frame[(sizeof(void *) != 4 || sizeof(SmokingFrame) == 0x48) ? 1 : -1];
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
        sptr perceptionMode;
    } PerceptionModeArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        REF actor;
        REF item;
    } AttachArguments;
    typedef struct {
        LocalVarEntry header;
        REF smoker;
    } SmokerArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef struct {
        LocalVarEntry header;
        REF cigarette;
        REF returnParent;
        REF smoke;
        REF smoker;
        REF cigarettePool;
    } CleanupArguments;
    typedef struct {
        u32 : 12;
        u32 trackLookTarget : 1;
    } UserPerceptionVariables;
    typedef struct {
        u8 beforePockets[SC_MEMBER_OFFSET(Alllevels_Civilian_Variables, leftPocketItem)];
        REF leftPocketItem;
        REF rightPocketItem;
    } CivilianPocketVariables;
    enum { DisableHoldAnims = 1,
        UseRightHand = 4 };
    enum { Turned = 1,
        CigaretteAttached = 2 };
    enum { FaceTargetOffset = 200,
        BaseFrameSize = sizeof(Alllevels_Useable_Useable_Smoking_UseObject_Children) };
    enum { BeginSmoking = 7,
        Puff = 8,
        EndSmoking = 9 };
    enum { PlayOnce = 1 };
    enum { CleanUp = 19 };
    u16 frameSize = BaseFrameSize;
    u16 inputSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SmokingFrame *frame = (SmokingFrame *)pFrame;
    volatile SmokingFrame *vframe = (volatile SmokingFrame *)pFrame;
    const Alllevels_Useable_Useable_Smoking_Variables *variables = pSS->m_pScriptVariables;
    anim *smokingClip = (anim *)&Alllevels_Useable_Useable_Smoking_savedAnim_Ambient_02_Smoking;
    anim *idleClip = (anim *)&Alllevels_Useable_Useable_Smoking_savedAnim_Movement_Ambient_Stand_Relaxed;
    struct {
        ScriptState *user;
        ScriptState *civilian;
    } scripts;
    const FUNCTIONCONTROLLER *turnToTarget;
    volatile UseArguments *use;
    volatile TurnArguments *turn;
    volatile AttachArguments *attach;
    volatile AnimationArguments *animation;
    volatile CleanupArguments *cleanup;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->user != 0) {
            inputSize = SF.GetAlienVirtualTableEntry(frame->user, FaceTargetOffset)->m_lInputSize;
            if (frameSize < inputSize) {
                frameSize = inputSize;
            }
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, BeginSmoking)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, EndSmoking)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, Puff)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = CleanUp;
    case 1:
        frame->cigarette = 0;
        frame->smoke = 0;
        scripts.user = SF.GetAlienScriptState(frame->user);
        if (scripts.user == NULL) {
            return SC_TERMINATE;
        }
        frame->actor = scripts.user->m_rThis;
        if (*smokingClip == 0) {
            scripts.user = SF.GetAlienScriptState(frame->user);
            if (scripts.user == NULL) {
                return SC_TERMINATE;
            }
            *smokingClip = ScriptImports.Zlink__Getanim(scripts.user->m_rThis, "/Ambient_02/Smoking");
        }
        if (*idleClip == 0) {
            scripts.user = SF.GetAlienScriptState(frame->user);
            if (scripts.user == NULL) {
                return SC_TERMINATE;
            }
            *idleClip = ScriptImports.Zlink__Getanim(scripts.user->m_rThis, "/Movement/Ambient/Stand_Relaxed");
        }
        if (variables->flags & DisableHoldAnims) {
            scripts.user = SF.GetAlienScriptState(frame->user);
            if (scripts.user == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Disableubholdanims(scripts.user->m_rThis);
        }
        use = (volatile UseArguments *)pFrame->m_pNextVariables;
        use->target = pSS->m_rThis;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        use->followUp = NULL;
        use->turnToTarget = 0;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
    case 2:
        frame->useResult = ((const volatile UseResult *)pFrame->m_pNextVariables)->result;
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
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 3, turnToTarget);
    case 3:
        vframe->results = (frame->results & ~Turned) |
            ((const volatile TurnArguments *)pFrame->m_pNextVariables)->turned;
        frame->civilianScript = SF.FindScriptStateByRef(frame->actor, "alllevels.civilian");
        if (variables->flags & UseRightHand) {
            scripts.user = SF.GetAlienScriptState(frame->user);
            if (scripts.user == NULL) {
                return SC_TERMINATE;
            }
            frame->heldItem = ScriptImports.Item__Getrhanditem(scripts.user->m_rThis);
        } else {
            scripts.user = SF.GetAlienScriptState(frame->user);
            if (scripts.user == NULL) {
                return SC_TERMINATE;
            }
            frame->heldItem = ScriptImports.Item__Getlhanditem(scripts.user->m_rThis);
        }
        if (frame->heldItem != 0 && ScriptImports.Item__Isitemlarge(frame->heldItem) == 0) {
            if (variables->flags & UseRightHand) {
                scripts.user = SF.GetAlienScriptState(frame->user);
                if (scripts.user == NULL) {
                    return SC_TERMINATE;
                }
                ScriptImports.Zhm3Actor__Putiteminrightpocket(scripts.user->m_rThis, frame->heldItem);
                scripts.civilian = SF.GetAlienScriptState(frame->civilianScript);
                if (scripts.civilian == NULL) {
                    return SC_TERMINATE;
                }
                ((CivilianPocketVariables *)scripts.civilian->m_pScriptVariables)->rightPocketItem = frame->heldItem;
            } else {
                scripts.user = SF.GetAlienScriptState(frame->user);
                if (scripts.user == NULL) {
                    return SC_TERMINATE;
                }
                ScriptImports.Zhm3Actor__Putiteminleftpocket(scripts.user->m_rThis, frame->heldItem);
                scripts.civilian = SF.GetAlienScriptState(frame->civilianScript);
                if (scripts.civilian == NULL) {
                    return SC_TERMINATE;
                }
                ((CivilianPocketVariables *)scripts.civilian->m_pScriptVariables)->leftPocketItem = frame->heldItem;
            }
        }
        scripts.user = SF.GetAlienScriptState(frame->user);
        if (scripts.user == NULL) {
            return SC_TERMINATE;
        }
        ((UserPerceptionVariables *)scripts.user->m_pScriptVariables)->trackLookTarget = 0;
        ((volatile PerceptionModeArguments *)pFrame->m_pNextVariables)->perceptionMode = 0;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
    case 4:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (variables->cigarettePool != 0) {
            frame->cigarettePool = variables->cigarettePool;
            frame->cigarette = ScriptImports.Cigs__Getcig(frame->cigarettePool, (REF *)&frame->smoke);
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        if (frame->cigarette != 0) {
            frame->cigaretteParent = 0;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            frame->cigaretteParent = ScriptImports.Item__Getparent(frame->cigarette);
            attach = (volatile AttachArguments *)pFrame->m_pNextVariables;
            attach->actor = frame->actor;
            attach->item = frame->cigarette;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Useable_Useable_Smoking_AttachCigaretteToHand_fc);
            return SC_CONTINUE;
        }
        frame->idleRepeats = 0;
    case 14:
    case 17:
idleLoop:
        if (frame->idleRepeats < variables->puffCount) {
            animation = (volatile AnimationArguments *)pFrame->m_pNextVariables;
            animation->clip = *idleClip;
            animation->mode = PlayOnce;
            return __ob_rt_alien_call(pSS, frame->user, pFrame, 15, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        }
    case 13:
    case 18:
        if (frame->heldItem != 0 && ScriptImports.Item__Isitemlarge(frame->heldItem) == 0) {
            if (variables->flags & UseRightHand) {
                scripts.user = SF.GetAlienScriptState(frame->user);
                if (scripts.user == NULL) {
                    return SC_TERMINATE;
                }
                ScriptImports.Zhm3Actor__Pullitemfromrightpocket(scripts.user->m_rThis, frame->heldItem);
                scripts.civilian = SF.GetAlienScriptState(frame->civilianScript);
                if (scripts.civilian == NULL) {
                    return SC_TERMINATE;
                }
                ((CivilianPocketVariables *)scripts.civilian->m_pScriptVariables)->rightPocketItem = 0;
            } else {
                scripts.user = SF.GetAlienScriptState(frame->user);
                if (scripts.user == NULL) {
                    return SC_TERMINATE;
                }
                ScriptImports.Zhm3Actor__Pullitemfromleftpocket(scripts.user->m_rThis, frame->heldItem);
                scripts.civilian = SF.GetAlienScriptState(frame->civilianScript);
                if (scripts.civilian == NULL) {
                    return SC_TERMINATE;
                }
                ((CivilianPocketVariables *)scripts.civilian->m_pScriptVariables)->leftPocketItem = 0;
            }
        }
        if (__ob_rt_check_timeout(pSS, CleanUp)) {
            return 0.0f;
        }
    case CleanUp:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        scripts.user = SF.GetAlienScriptState(frame->user);
        if (scripts.user == NULL) {
            return SC_TERMINATE;
        }
        ((UserPerceptionVariables *)scripts.user->m_pScriptVariables)->trackLookTarget = 1;
        scripts.user = SF.GetAlienScriptState(frame->user);
        if (scripts.user == NULL) {
            return SC_TERMINATE;
        }
        cleanup = (volatile CleanupArguments *)pFrame->m_pNextVariables;
        cleanup->smoker = scripts.user->m_rThis;
        cleanup->cigarette = frame->cigarette;
        cleanup->smoke = frame->smoke;
        cleanup->returnParent = frame->cigaretteParent;
        cleanup->cigarettePool = frame->cigarettePool;
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Useable_Useable_Smoking_RemoveCigarette_fc);
        return SC_CONTINUE;
    case 5:
        vframe->results = (frame->results & ~CigaretteAttached) |
            ((((const volatile AttachArguments *)pFrame->m_pNextVariables)->result & 1) << 1);
        ScriptImports.Item__Showitem(frame->cigarette);
        if (frame->smoke != 0) {
            scripts.user = SF.GetAlienScriptState(frame->user);
            if (scripts.user == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Addmouthemitter(scripts.user->m_rThis, frame->smoke);
        }
        ((volatile SmokerArguments *)pFrame->m_pNextVariables)->smoker = frame->user;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, BeginSmoking));
        return SC_CONTINUE;
    case 6:
        frame->puffs = 0;
    case 7:
    case 11:
puffLoop:
        if (frame->puffs < variables->puffCount) {
            if (frame->smoke != 0) {
                frame->smokeToShow = frame->smoke;
                ScriptImports.Zgeom__Hide(frame->smokeToShow, 0);
                SF.SendCommand(frame->smoke, MSG_activate, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 8)) {
                    return 0.0f;
                }
            } else {
                scripts.user = SF.GetAlienScriptState(frame->user);
                if (scripts.user == NULL) {
                    return SC_TERMINATE;
                }
            }
        case 8:
            ((volatile SmokerArguments *)pFrame->m_pNextVariables)->smoker = frame->user;
            __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, Puff));
            return SC_CONTINUE;
        }
    case 12:
        ((volatile SmokerArguments *)pFrame->m_pNextVariables)->smoker = frame->user;
        __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, EndSmoking));
        return SC_CONTINUE;
    case 9:
    case 10:
        ++frame->puffs;
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
        goto puffLoop;
    case 15:
    case 16:
        ++frame->idleRepeats;
        if (__ob_rt_check_timeout(pSS, 17)) {
            return 0.0f;
        }
        goto idleLoop;
    case 20:
        if (!(variables->flags & DisableHoldAnims)) {
            break;
        }
        scripts.user = SF.GetAlienScriptState(frame->user);
        if (scripts.user == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zhm3Actor__Enableubholdanims(scripts.user->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
