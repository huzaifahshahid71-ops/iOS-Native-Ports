#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Sitdownground.h"
#include "Alllevels/Human.h"

extern anim Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_Ambient;
extern anim Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_GetUp;
extern anim Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_SitDown;
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDownWithAnimations_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_state1_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Sitdownground_state1;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Sitdownground_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_UseObject_fc;
f32 Alllevels_Useable_Useable_Sitdownground_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Sitdownground_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdownground_state1_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdownground_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Sitdownground_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Sitdownground_Initialize(void);
void Alllevels_Useable_Useable_Sitdownground_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Sitdownground_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Sitdownground_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Sitdownground_functions[] = {
    &Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Sitdownground_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_root_enter_fc = { Alllevels_Useable_Useable_Sitdownground_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_state1_run_fc = { Alllevels_Useable_Useable_Sitdownground_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_root_run_fc = { Alllevels_Useable_Useable_Sitdownground_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Sitdownground_UseObject_fc = { Alllevels_Useable_Useable_Sitdownground_UseObject, sizeof(Alllevels_Useable_Useable_Sitdownground_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Sitdownground_UseObject_Frame, lockedUsePoint), 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Sitdownground_root = { &Alllevels_Useable_Useable_Sitdownground_root_run_fc, &Alllevels_Useable_Useable_Sitdownground_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Sitdownground_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Sitdownground_state1 = { &Alllevels_Useable_Useable_Sitdownground_state1_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Sitdownground_functions, 2, 2, &Alllevels_Useable_Useable_Sitdownground_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Sitdownground_properties[] = { { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Sitdownground_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_SitDown), &Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_SitDown }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_Ambient), &Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_Ambient }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_GetUp), &Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_GetUp }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Sitdownground = {
    "Alllevels_Useable_Useable_Sitdownground",
    sizeof(Alllevels_Useable_Useable_Sitdownground_Variables),
    0x0,
    &Alllevels_Useable_Useable_Sitdownground_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Sitdownground_Initialize,
    Alllevels_Useable_Useable_Sitdownground_statics,
    Alllevels_Useable_Useable_Sitdownground_Imports,
    Alllevels_Useable_Useable_Sitdownground_StaticImports,
    Alllevels_Useable_Useable_Sitdownground_UnpackResources,
    Alllevels_Useable_Useable_Sitdownground_UnpackStaticResources,
    Alllevels_Useable_Useable_Sitdownground_properties
};

f32 Alllevels_Useable_Useable_Sitdownground_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Sitdownground_Variables *pScriptVariables;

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

void Alllevels_Useable_Useable_Sitdownground_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Sitdownground_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->sitDuration, sizeof(pScriptVariables->sitDuration));
}

f32 Alllevels_Useable_Useable_Sitdownground_state1_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_Frame *frame;
    const volatile Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_Frame *vframe;
    s32 sitdownGroundFlags2;
    Alllevels_Useable_Useable_Sitdownground_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile Alllevels_Useable_Useable_Sitdownground_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        sitdownGroundFlags2 = pScriptVariables->sitdownGroundFlags;
        if (sitdownGroundFlags2 & 1) {
            frame->result = 0;
            break;
        }
        pScriptVariables->sitdownGroundFlags = sitdownGroundFlags2 | 1;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Sitdownground_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Sitdownground_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Sitdownground_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Sitdownground_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Sitdownground_Initialize(void) {
    Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_SitDown = 0;
    Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_Ambient = 0;
    Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_GetUp = 0;
}

void Alllevels_Useable_Useable_Sitdownground_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Sitdownground_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
    Alllevels_Perceptionconverter_SetMinInterestLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} Alllevels_Useable_Useable_Sitdownground_UseObject_Children;

f32 Alllevels_Useable_Useable_Sitdownground_UseObject(ScriptState *pSS) {
    typedef union {
        anim clip;
        u8 raw[2];
    } CachedAnimSlot;
    typedef enum {
        SleepAnimNone = 0,
        SleepAnimMax = 0xFFFF
    } __attribute__((packed)) SleepAnimId;
    typedef struct {
        union {
            u32 word;
            struct {
                u8 : 1;
                u8 visionSuppressed : 1;
            } bits;
        } flags;
        u8 beforeGetUpClip[SC_MEMBER_OFFSET(Alllevels_Human_Variables, getUpAnim) - SC_MEMBER_OFFSET(Alllevels_Human_Variables, lastVisualFlags)];
        volatile anim getUpClip;
        u8 beforeSitDownClip[SC_MEMBER_OFFSET(Alllevels_Human_Variables, sitDownAnim) - SC_MEMBER_END(Alllevels_Human_Variables, getUpAnim)];
        volatile anim sitDownClip;
        volatile anim ambientClip;
    } SleepingActorVariables;
    typedef struct {
        LocalVarEntry header;
        volatile REF actor;
        volatile REF lockedUsePoint;
    } SitDownGroundFrame;
    typedef struct {
        LocalVarEntry header;
        s32 postureMode;
    } PostureModeArguments;
    typedef struct {
        LocalVarEntry header;
        u8 options;
        u8 pad15[3];
        s32 reserved;
        s32 duration;
        REF usePoint;
        u8 tail[8];
    } SitDownArguments;
    enum {
        CallFrameSize = sizeof(Alllevels_Useable_Useable_Sitdownground_UseObject_Children),
        ExitCleanupCase = 4,
        PostureStanding = 0,
        PostureSleeping = 2
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Useable_Useable_Sitdownground_Variables *vars = pSS->m_pScriptVariables;
    SitDownGroundFrame *frame = (SitDownGroundFrame *)pFrame;
    ScriptState *alien;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = ExitCleanupCase;
    case 1:
        if ((s16)((const CachedAnimSlot *)&Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_SitDown)->clip == 0) {
            alien = SF.GetAlienScriptState(frame->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ((CachedAnimSlot *)&Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_SitDown)->clip = ScriptImports.Zlink__Getanim(alien->m_rThis, "/_Special/Sleep_SitDown");
            ((CachedAnimSlot *)&Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_Ambient)->clip = ScriptImports.Zlink__Getanim(alien->m_rThis, "/_Special/Sleep_Ambient");
            ((CachedAnimSlot *)&Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_GetUp)->clip = ScriptImports.Zlink__Getanim(alien->m_rThis, "/_Special/Sleep_GetUp");
        }
        ((PostureModeArguments *)pFrame->m_pNextVariables)->postureMode = PostureSleeping;
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
    case 2: {
        SitDownArguments *sitArgs;
        SleepingActorVariables *actorVars;
        REF actorRef;
        alien = SF.GetAlienScriptState(frame->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        actorRef = alien->m_rThis;
        ScriptImports.Zhm3Actor__Disablevision(actorRef, actorRef);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ((SleepingActorVariables *)alien->m_pScriptVariables)->flags.bits.visionSuppressed = 1;
        actorVars = (SleepingActorVariables *)alien->m_pScriptVariables;
        sitArgs = (SitDownArguments *)pFrame->m_pNextVariables;
        sitArgs->duration = vars->sitDuration;
        actorVars->getUpClip = ((const CachedAnimSlot *)&Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_GetUp)->clip;
        sitArgs->usePoint = pSS->m_rThis;
        sitArgs->reserved = 0;
        actorVars->sitDownClip = (anim)(*(const SleepAnimId *)&Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_SitDown);
        actorVars->ambientClip = (anim)(*(const SleepAnimId *)&Alllevels_Useable_Useable_Sitdownground_savedAnim_Special_Sleep_Ambient);
        sitArgs->options &= (u8)~1;
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 3, &Alllevels_Human_SitDownWithAnimations_fc);
    }
    case 3:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((PostureModeArguments *)pFrame->m_pNextVariables)->postureMode = PostureStanding;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 5, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
    case 5: {
        SleepingActorVariables *actorVars;
        REF actorRef;
        alien = SF.GetAlienScriptState(frame->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        actorRef = alien->m_rThis;
        ScriptImports.Zhm3Actor__Enablevision(actorRef, actorRef);
        actorVars = (SleepingActorVariables *)alien->m_pScriptVariables;
        actorVars->flags.bits.visionSuppressed = 0;
        vars->inUse = 0;
        frame->lockedUsePoint = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->lockedUsePoint);
        break;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
