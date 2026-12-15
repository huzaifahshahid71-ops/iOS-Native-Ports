#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Riflestandguard.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayStandAnimationByTension_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_IdleState;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Riflestandguard_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_UseObject_fc;
f32 Alllevels_Useable_Useable_Riflestandguard_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Riflestandguard_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Riflestandguard_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Riflestandguard_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Riflestandguard_Initialize(void);
void Alllevels_Useable_Useable_Riflestandguard_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Riflestandguard_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Riflestandguard_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Riflestandguard_functions[] = {
    &Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Riflestandguard_UseObject_fc,
    &Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_root_enter_fc = { Alllevels_Useable_Useable_Riflestandguard_root_enter, sizeof(Alllevels_Useable_Useable_Riflestandguard_root_enter_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Riflestandguard_root_enter_Frame, initState), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_fc = { Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible, sizeof(Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_fc = { Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation, sizeof(Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_Frame, hitmanNearAndVisible), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_root_run_fc = { Alllevels_Useable_Useable_Riflestandguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Riflestandguard_UseObject_fc = { Alllevels_Useable_Useable_Riflestandguard_UseObject, sizeof(Alllevels_Useable_Useable_Riflestandguard_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Riflestandguard_UseObject_Frame, callFlags), 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Riflestandguard_root = { &Alllevels_Useable_Useable_Riflestandguard_root_run_fc, &Alllevels_Useable_Useable_Riflestandguard_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Riflestandguard_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Riflestandguard_properties[] = { { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_FLOAT, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Riflestandguard_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Riflestandguard = {
    "Alllevels_Useable_Useable_Riflestandguard",
    sizeof(Alllevels_Useable_Useable_Riflestandguard_Variables),
    0x0,
    &Alllevels_Useable_Useable_Riflestandguard_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Riflestandguard_Initialize,
    Alllevels_Useable_Useable_Riflestandguard_statics,
    Alllevels_Useable_Useable_Riflestandguard_Imports,
    Alllevels_Useable_Useable_Riflestandguard_StaticImports,
    Alllevels_Useable_Useable_Riflestandguard_UnpackResources,
    Alllevels_Useable_Useable_Riflestandguard_UnpackStaticResources,
    Alllevels_Useable_Useable_Riflestandguard_properties
};

f32 Alllevels_Useable_Useable_Riflestandguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Useable_Useable_Riflestandguard_root_enter_Frame *vframe;
    Alllevels_Useable_Useable_Riflestandguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile Alllevels_Useable_Useable_Riflestandguard_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->standClip = 0;
        pScriptVariables->inUse = 0;
        vframe->initState = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Riflestandguard_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Riflestandguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->idleRounds, sizeof(pScriptVariables->idleRounds));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->firstStandVariant = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->checkHitmanNear = importedValue;
    SF.Input(&pScriptVariables->triggerDistance, sizeof(pScriptVariables->triggerDistance));
}

f32 Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame *frame;
    ScriptState *alien;
    Alllevels_Useable_Useable_Riflestandguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->mask & 4)) {
            goto result_false;
        }
        alien = SF.GetAlienScriptState(*(volatile u32 *)&frame->user);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (!(ScriptImports.Scene__Getdistancebetweenobjects(alien->m_rThis, ScriptImports.Silevelcontrol__Gethitman()) < pScriptVariables->triggerDistance)) {
            goto result_false;
        }
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(alien->m_rThis)) {
            *(s8 *)&frame->frameFlags = 1;
            break;
        }
result_false:
        *(s8 *)&frame->frameFlags = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_Frame *frame;
    const volatile Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_Frame *vframe;
    Alllevels_Useable_Useable_Riflestandguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile Alllevels_Useable_Useable_Riflestandguard_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->mask & 2) {
            frame->result = 0;
            break;
        }
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        ScriptImports.Zusepoint__Relocate(vframe->m_rThis);
        pScriptVariables->inUse = 1;
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation(ScriptState *pSS) {
    v3 *direction;
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_Frame *frame;
    volatile Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    ScriptState *alien2;
    v3 *position;
    Alllevels_Basefunc_Variables *alienVariables;
    Alllevels_Basefunc_Variables *alienVariables2;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Riflestandguard_PlayInterpolatedAnimation_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = &frame->direction;
        position = &frame->position;
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, position, direction);
        ScriptImports.Math__Vneg(direction);
        alien = SF.GetAlienScriptState(vframe->user);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        alienVariables2 = alien->m_pScriptVariables;
        alienVariables2->animationFinished = 0;
        alienVariables = alien->m_pScriptVariables;
        alienVariables->playback = 0;
        alienVariables->playback = ScriptImports.Zlink__Playaniminterpolated(alien->m_rThis, vframe->clip, position, direction, 10.0f, 0.0f, -1.0f, 1.0f, ANIMCON_StopMatching);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        vframe->iteration = 0;
    case 2:
    case 3:
    case 6:
        alien2 = SF.GetAlienScriptState(vframe->user);
        if (alien2 == NULL) {
            return SC_TERMINATE;
        }
        if (((Alllevels_Basefunc_Variables *)alien2->m_pScriptVariables)->status & BASEFUNC_STATUS_ANIMATION_FINISHED) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        vframe->iteration++;
        if (vframe->iteration == 6) {
            vframe->iteration = 0;
            *(volatile u32 *)&((Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame *)pFrame->m_pNextVariables)->user = vframe->user;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_fc);
            return SC_CONTINUE;
        case 5:
            vframe->hitmanNearAndVisible = (frame->hitmanNearAndVisible & 0xFE) | (*(volatile u8 *)&((Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
            if (vframe->hitmanNearAndVisible & 1) {
                break;
            }
        }
        pFrame->m_lFunctionIndex = 6;
        return 0.0f;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Riflestandguard_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(Alllevels_Useable_Useable_Riflestandguard_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Riflestandguard_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Object_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Riflestandguard_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Riflestandguard_Initialize(void) {
}

void Alllevels_Useable_Useable_Riflestandguard_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Riflestandguard_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_Frame Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible;
} Alllevels_Useable_Useable_Riflestandguard_UseObject_Children;

f32 Alllevels_Useable_Useable_Riflestandguard_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF user;
        u8 turned : 1;
        u8 hitmanNoticed : 1;
        u8 stoodGuard : 1;
        u8 : 5;
        u8 pad19[3];
        volatile s32 round;
        volatile REF useable;
        volatile anim yawnClip;
        u8 pad26[2];
    } RifleStandGuardFrame;
    typedef char check_rifle_stand_guard_frame[(sizeof(void *) != 4 || sizeof(RifleStandGuardFrame) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        u8 pad16[2];
        f32 tolerance;
        REF target;
    } TurnArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 noticed : 1;
        u8 : 7;
        u8 pad15[3];
        REF user;
    } NoticeHitmanArguments;
    typedef char check_notice_hitman_arguments[(sizeof(void *) != 4 || sizeof(NoticeHitmanArguments) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        sptr delaySeconds;
    } ReactArguments;
    typedef char check_react_arguments[(sizeof(void *) != 4 || sizeof(ReactArguments) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 pad15;
        anim clip;
    } UpperBodyAnimationArguments;
    typedef char check_upper_body_animation_arguments[(sizeof(void *) != 4 || sizeof(UpperBodyAnimationArguments) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 finished : 1;
        u8 : 7;
        u8 pad15[3];
        REF user;
        anim clip;
        u8 pad1E[2];
    } StandGuardArguments;
    typedef char check_stand_guard_arguments[(sizeof(void *) != 4 || sizeof(StandGuardArguments) == 0x20) ? 1 : -1];
    enum { FirstStandVariant = 1 << 0 };
    enum { FaceTargetOffset = 200,
        StandGuardSlot = 7,
        BaseFrameSize = sizeof(Alllevels_Useable_Useable_Riflestandguard_UseObject_Children),
        Finish = 11 };
    u16 frameSize = BaseFrameSize;
    LocalVarEntry *pFrame;
    RifleStandGuardFrame *frame;
    volatile RifleStandGuardFrame *vframe;
    Alllevels_Useable_Useable_Riflestandguard_Variables *variables;
    const FUNCTIONCONTROLLER *turnToTarget;
    ScriptState *user;
    LocalVarEntry *child;
    volatile TurnArguments *turn;
    volatile UpperBodyAnimationArguments *yawn;
    volatile StandGuardArguments *standGuard;

    pFrame = __ob_rt_frame(pSS);
    frame = (RifleStandGuardFrame *)pFrame;
    vframe = (volatile RifleStandGuardFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        u16 standGuardSize;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->user != 0) {
            u16 turnSize = SF.GetAlienVirtualTableEntry(frame->user, FaceTargetOffset)->m_lInputSize;
            if (frameSize < turnSize) {
                frameSize = turnSize;
            }
        }
        standGuardSize = SC_VIRTUAL_FUNCTION(pSS, StandGuardSlot)->m_lInputSize;
        if (frameSize < standGuardSize) {
            frameSize = standGuardSize;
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
        if (variables->mask & FirstStandVariant) {
            user = SF.GetAlienScriptState(frame->user);
            if (user == NULL) {
                return SC_TERMINATE;
            }
            variables->standClip = ScriptImports.Zlink__Getanim(user->m_rThis, "/Patrol/Stand_Guard");
        } else {
            user = SF.GetAlienScriptState(frame->user);
            if (user == NULL) {
                return SC_TERMINATE;
            }
            variables->standClip = ScriptImports.Zlink__Getanim(user->m_rThis, "/Patrol/Stand_Guard_02");
        }
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zhm3Actor__Lockubanim(user->m_rThis, 0);
        ScriptImports.Zhm3Actor__Stopscriptubanimplay(user->m_rThis);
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
        frame->round = 0;
    case 3:
    case 9:
nextRound:
        if (frame->round < variables->idleRounds) {
            ((volatile NoticeHitmanArguments *)pFrame->m_pNextVariables)->user = frame->user;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Useable_Useable_Riflestandguard_IsHitmanNearAndVisible_fc);
            return SC_CONTINUE;
        }
    case 10:
        if (__ob_rt_check_timeout(pSS, Finish)) {
            return 0.0f;
        }
    case Finish:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zhm3Actor__Lockubanim(user->m_rThis, 1);
        variables->inUse = 0;
        frame->useable = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->useable);
        break;
    case 4:
        child = pFrame->m_pNextVariables;
        vframe->hitmanNoticed = ((const NoticeHitmanArguments *)child)->noticed;
        if (vframe->hitmanNoticed) {
            ((volatile ReactArguments *)child)->delaySeconds = 0;
            return __ob_rt_alien_call(pSS, frame->user, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        }
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        frame->yawnClip = ScriptImports.Zlink__Getanim(user->m_rThis, "/UpperBody/Yawn");
        yawn = (volatile UpperBodyAnimationArguments *)pFrame->m_pNextVariables;
        yawn->clip = frame->yawnClip;
        yawn->mirror = 0;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
    case 5:
    case 8:
roundDone:
        frame->round++;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto nextRound;
    case 6:
        standGuard = (volatile StandGuardArguments *)pFrame->m_pNextVariables;
        standGuard->user = frame->user;
        standGuard->clip = variables->standClip;
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, StandGuardSlot));
        return SC_CONTINUE;
    case 7:
        vframe->stoodGuard = ((const StandGuardArguments *)pFrame->m_pNextVariables)->finished;
        goto roundDone;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
