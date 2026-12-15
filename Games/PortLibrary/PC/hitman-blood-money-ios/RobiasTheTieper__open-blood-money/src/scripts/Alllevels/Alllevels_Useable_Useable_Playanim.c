#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Playanim.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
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

extern anim Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PullGun_Left;

extern anim Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PutGun_Left;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Playanim_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_UseObject_fc;
f32 Alllevels_Useable_Useable_Playanim_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Playanim_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playanim_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playanim_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Playanim_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Playanim_Initialize(void);
void Alllevels_Useable_Useable_Playanim_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Playanim_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playanim_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Playanim_functions[] = {
    &Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Playanim_UseObject_fc,
    &Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_root_enter_fc = { Alllevels_Useable_Useable_Playanim_root_enter, sizeof(Alllevels_Useable_Useable_Playanim_root_enter_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playanim_root_enter_Frame, loopState), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_fc = { Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible, sizeof(Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Playanim_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_Frame, selfRef), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_fc = { Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation, sizeof(Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame, hitmanVisibleFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_root_run_fc = { Alllevels_Useable_Useable_Playanim_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_UseObject_fc = { Alllevels_Useable_Useable_Playanim_UseObject, sizeof(Alllevels_Useable_Useable_Playanim_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playanim_UseObject_Frame, outcomes), 0 };
static unsigned short Alllevels_Useable_Useable_Playanim_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Playanim_Variables, firstPath), SC_MEMBER_END(Alllevels_Useable_Useable_Playanim_Variables, thirdPath), FIXUP_END };
const STATECONTROLLER Alllevels_Useable_Useable_Playanim_root = { &Alllevels_Useable_Useable_Playanim_root_run_fc, &Alllevels_Useable_Useable_Playanim_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Playanim_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, Alllevels_Useable_Useable_Playanim_root_strings };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Playanim_properties[] = { { SIT_STRING, 1 }, { SIT_LONG, 1 }, { SIT_STRING, 1 }, { SIT_LONG, 1 }, { SIT_STRING, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_FLOAT, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Playanim_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PullGun_Left), &Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PullGun_Left }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PutGun_Left), &Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PutGun_Left }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playanim = {
    "Alllevels_Useable_Useable_Playanim",
    sizeof(Alllevels_Useable_Useable_Playanim_Variables),
    0x0,
    &Alllevels_Useable_Useable_Playanim_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Playanim_Initialize,
    Alllevels_Useable_Useable_Playanim_statics,
    Alllevels_Useable_Useable_Playanim_Imports,
    Alllevels_Useable_Useable_Playanim_StaticImports,
    Alllevels_Useable_Useable_Playanim_UnpackResources,
    Alllevels_Useable_Useable_Playanim_UnpackStaticResources,
    Alllevels_Useable_Useable_Playanim_properties
};

f32 Alllevels_Useable_Useable_Playanim_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Useable_Useable_Playanim_root_enter_Frame *vframe;
    Alllevels_Useable_Useable_Playanim_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile Alllevels_Useable_Useable_Playanim_root_enter_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->firstClip = 0;
        vars->secondClip = 0;
        vars->thirdClip = 0;
        vars->inUse = 0;
        vframe->loopState = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Playanim_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Playanim_Variables *vars;

    vars = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&vars->firstPath, sizeof(vars->firstPath));
    SF.Input(&vars->firstRepeats, sizeof(vars->firstRepeats));
    SF.Input(&vars->secondPath, sizeof(vars->secondPath));
    SF.Input(&vars->secondRepeats, sizeof(vars->secondRepeats));
    SF.Input(&vars->thirdPath, sizeof(vars->thirdPath));
    SF.Input(&vars->thirdRepeats, sizeof(vars->thirdRepeats));
    SF.Input(&vars->item, sizeof(vars->item));
    SF.Input(&importedValue, sizeof(importedValue));
    vars->skipItemTransitionAnim = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    vars->checkHitmanNear = importedValue;
    SF.Input(&vars->hitmanVisibleRange, sizeof(vars->hitmanVisibleRange));
    SF.Input(&importedValue, sizeof(importedValue));
    vars->disableHoldAnims = importedValue;
}

f32 Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *frame;
    volatile Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *vframe;
    ScriptState *actorState;
    const Alllevels_Useable_Useable_Playanim_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(vars->flags & PLAYANIM_FLAG_CHECK_HITMAN_NEAR)) {
            goto result_false;
        }
        actorState = SF.GetAlienScriptState(vframe->actorScript);
        if (actorState == NULL) {
            return SC_TERMINATE;
        }
        if (!(ScriptImports.Scene__Getdistancebetweenobjects(actorState->m_rThis, ScriptImports.Silevelcontrol__Gethitman()) < vars->hitmanVisibleRange)) {
            goto result_false;
        }
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(actorState->m_rThis)) {
            frame->visible = 1;
            break;
        }
result_false:
        frame->visible = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Playanim_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_Frame *frame;
    volatile Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_Frame *vframe;
    Alllevels_Useable_Useable_Playanim_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Playanim_TryReserveUsePoint_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->flags & PLAYANIM_FLAG_IN_USE) {
            frame->result = 0;
            break;
        }
        frame->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->selfRef);
        ScriptImports.Zusepoint__Relocate(vframe->selfRef);
        vars->inUse = 1;
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation(ScriptState *pSS) {
    v3 *direction;
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *frame;
    volatile Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *vframe;
    LocalVarEntry *childFrame;
    ScriptState *actorState;
    ScriptState *pollState;
    v3 *position;
    Alllevels_Human_Variables *actorVars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        childFrame = SF.Alloc(sizeof(Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = &frame->direction;
        position = &frame->position;
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, position, direction);
        ScriptImports.Math__Vneg(direction);
        actorState = SF.GetAlienScriptState(vframe->actorScriptRef);
        if (actorState == NULL) {
            return SC_TERMINATE;
        }
        ((Alllevels_Human_Variables *)actorState->m_pScriptVariables)->animationFinished = 0;
        actorVars = (Alllevels_Human_Variables *)actorState->m_pScriptVariables;
        actorVars->playback = 0;
        actorVars->playback = ScriptImports.Zlink__Playaniminterpolated(actorState->m_rThis, (s16)vframe->clip, position, direction, 10.0f, 0.0f, -1.0f, 1.0f, ANIMCON_StopMatching);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        vframe->checkCounter = 0;
    case 2:
    case 3:
    case 6:
        pollState = SF.GetAlienScriptState(vframe->actorScriptRef);
        if (pollState == NULL) {
            return SC_TERMINATE;
        }
        if (((const Alllevels_Human_Variables *)pollState->m_pScriptVariables)->status & BASEFUNC_STATUS_ANIMATION_FINISHED) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        vframe->checkCounter++;
        if (vframe->checkCounter == 6) {
            vframe->checkCounter = 0;
            ((volatile Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)pFrame->m_pNextVariables)->actorScript = vframe->actorScriptRef;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_fc);
            return SC_CONTINUE;
        case 5:
            vframe->hitmanVisibleFlags = (frame->hitmanVisibleFlags & 0xFE) | (((volatile Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)pFrame->m_pNextVariables)->visible & 1);
            if (vframe->hitmanVisibleFlags & 1) {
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

f32 Alllevels_Useable_Useable_Playanim_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(Alllevels_Useable_Useable_Playanim_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Playanim_root_enter_fc);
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

void Alllevels_Useable_Useable_Playanim_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Playanim_Initialize(void) {
    Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PullGun_Left = 0;
    Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PutGun_Left = 0;
}

void Alllevels_Useable_Useable_Playanim_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Playanim_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible;
} Alllevels_Useable_Useable_Playanim_UseObject_Children;

f32 Alllevels_Useable_Useable_Playanim_UseObject(ScriptState *pSS) {
    enum {
        SecondDistraction = 1,
        SecondPlayback = 2,
        ThirdDistraction = 4,
        ThirdPlayback = 8,
        ItemRestored = 16,
        ItemAttached = 32,
        ApproachSuccessful = 64,
        FirstDistraction = 128
    };
    enum { MinimumFrameSize = sizeof(Alllevels_Useable_Useable_Playanim_UseObject_Children) };
    enum { PlayInterpolated = 7 };
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playanim_Variables *variables;
    volatile Alllevels_Useable_Useable_Playanim_UseObject_Frame *play;
    const FUNCTIONCONTROLLER *approach;
    ScriptState *actor;
    u16 frameSize = MinimumFrameSize;
    u16 size;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    play = (volatile Alllevels_Useable_Useable_Playanim_UseObject_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (play->actor != 0) {
            size = SF.GetAlienVirtualTableEntry(play->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET)->m_lInputSize;
            if (frameSize < size) {
                frameSize = size;
            }
        }
        size = SC_VIRTUAL_FUNCTION(pSS, PlayInterpolated)->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = 28;
    case 1:
        if (variables->firstRepeats != 0 && variables->firstPath != "" && variables->firstClip == 0) {
            actor = SF.GetAlienScriptState(play->actor);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            variables->firstClip = ScriptImports.Zlink__Getanim(actor->m_rThis, variables->firstPath);
        }
        if (variables->secondRepeats != 0 && variables->secondPath != "" && variables->secondClip == 0) {
            actor = SF.GetAlienScriptState(play->actor);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            variables->secondClip = ScriptImports.Zlink__Getanim(actor->m_rThis, variables->secondPath);
        }
        if (variables->thirdRepeats != 0 && variables->thirdPath != "" && variables->thirdClip == 0) {
            actor = SF.GetAlienScriptState(play->actor);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            variables->thirdClip = ScriptImports.Zlink__Getanim(actor->m_rThis, variables->thirdPath);
        }
        if (Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PullGun_Left == 0) {
            actor = SF.GetAlienScriptState(play->actor);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PullGun_Left = ScriptImports.Zlink__Getanim(actor->m_rThis, "/Weapon/PullGun_Left");
        }
        if (Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PutGun_Left == 0) {
            actor = SF.GetAlienScriptState(play->actor);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PutGun_Left = ScriptImports.Zlink__Getanim(actor->m_rThis, "/Weapon/PutGun_Left");
        }
        if (variables->flags & PLAYANIM_FLAG_DISABLE_HOLD_ANIMS) {
            actor = SF.GetAlienScriptState(play->actor);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Disableubholdanims(actor->m_rThis);
        }
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (variables->item != 0) {
            if (!(variables->flags & PLAYANIM_FLAG_SKIP_ITEM_TRANSITION_ANIM)) {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PullGun_Left;
                    args->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
                }
                return __ob_rt_alien_call(pSS, play->actor, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            }
        case 2:
            actor = SF.GetAlienScriptState(play->actor);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            ((volatile Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables)->actor = actor->m_rThis;
            ((volatile Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables)->item = variables->item;
            return __ob_rt_alien_call(pSS, play->actor, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        }
approachUsePoint:
        approach = SF.GetAlienVirtualTableEntry(play->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET);
        if (play->actor != 0) {
            u16 required = approach->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < required) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, required);
            }
        }
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->target = pSS->m_rThis;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->quickTurnByte &= ~1;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        return __ob_rt_alien_call(pSS, play->actor, pFrame, 4, approach);
    case 3:
        play->outcomes = (play->outcomes & ~ItemAttached) |
            ((((const Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables)->result & 1) << 5);
        goto approachUsePoint;
    case 4:
        play->outcomes = (play->outcomes & ~ApproachSuccessful) |
            ((((const Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->resultByte & 1) << 6);
        actor = SF.GetAlienScriptState(play->actor);
        if (actor == NULL) {
            return SC_TERMINATE;
        }
        if (((const Alllevels_Human_Variables *)actor->m_pScriptVariables)->invalidAnimId < variables->firstClip) {
            play->repeatIndex = 0;
        case 5:
        case 10:
playFirst:
            if (play->repeatIndex < variables->firstRepeats) {
                ((volatile Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)pFrame->m_pNextVariables)->actorScript = play->actor;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_fc);
                return SC_CONTINUE;
            }
        }
    case 11:
        actor = SF.GetAlienScriptState(play->actor);
        if (actor == NULL) {
            return SC_TERMINATE;
        }
        if (((const Alllevels_Human_Variables *)actor->m_pScriptVariables)->invalidAnimId < variables->secondClip) {
            play->repeatIndex = 0;
        case 12:
        case 17:
playSecond:
            if (play->repeatIndex < variables->secondRepeats) {
                ((volatile Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)pFrame->m_pNextVariables)->actorScript = play->actor;
                __ob_rt_call(pSS, pFrame, 13, &Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_fc);
                return SC_CONTINUE;
            }
        }
    case 18:
        actor = SF.GetAlienScriptState(play->actor);
        if (actor == NULL) {
            return SC_TERMINATE;
        }
        if (((const Alllevels_Human_Variables *)actor->m_pScriptVariables)->invalidAnimId < variables->thirdClip) {
            play->repeatIndex = 0;
        case 19:
        case 24:
playThird:
            if (play->repeatIndex < variables->thirdRepeats) {
                ((volatile Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)pFrame->m_pNextVariables)->actorScript = play->actor;
                __ob_rt_call(pSS, pFrame, 20, &Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_fc);
                return SC_CONTINUE;
            }
        }
    case 25:
        if (variables->item != 0) {
            if (!(variables->flags & PLAYANIM_FLAG_SKIP_ITEM_TRANSITION_ANIM)) {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PutGun_Left;
                    args->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
                }
                return __ob_rt_alien_call(pSS, play->actor, pFrame, 26, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            }
        case 26:
            actor = SF.GetAlienScriptState(play->actor);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            {
                volatile Alllevels_Human_AttachItemToRightHand_Frame *args = (volatile Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
                args->actor = actor->m_rThis;
                args->item = variables->item;
            }
            return __ob_rt_alien_call(pSS, play->actor, pFrame, 27, &Alllevels_Human_AttachItemToRightHand_fc);
        } else {
finishPlayback:
            if (__ob_rt_check_timeout(pSS, 28)) {
                return 0.0f;
            }
        case 28:
            pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
            variables->inUse = 0;
            play->usePoint = pSS->m_rThis;
            ScriptImports.Zusepoint__Unlock(play->usePoint);
            if (!(variables->flags & PLAYANIM_FLAG_DISABLE_HOLD_ANIMS)) {
                break;
            }
            actor = SF.GetAlienScriptState(play->actor);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Enableubholdanims(actor->m_rThis);
            break;
        }
    case 6: {
        Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *actorArgs = (Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables;
        play->outcomes = (play->outcomes & ~FirstDistraction) |
            (((Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)actorArgs)->visible << 7);
        if (play->outcomes & FirstDistraction) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)actorArgs)->duration = 0;
            return __ob_rt_alien_call(pSS, play->actor, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        }
        REF actorScript = play->actor;
        u16 animation = variables->firstClip;
        ((volatile Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)actorArgs)->actorScriptRef = actorScript;
        actorArgs->clip = animation;
        const FUNCTIONCONTROLLER *const *controllers = ((const volatile ScriptState *)pSS)->m_pFunctionsVirtualTable;
        __ob_rt_call(pSS, pFrame, 8, controllers[PlayInterpolated]);
        return SC_CONTINUE;
    }
    case 7:
    case 9:
advanceFirst:
        play->repeatIndex++;
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
        goto playFirst;
    case 8:
        play->firstPlaybackResult = (play->firstPlaybackResult & ~1) |
            (((const Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->result & 1);
        goto advanceFirst;
    case 13: {
        Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *actorArgs = (Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables;
        play->outcomes = (play->outcomes & ~SecondDistraction) |
            (((Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)actorArgs)->visible & 1);
        if (play->outcomes & SecondDistraction) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)actorArgs)->duration = 0;
            return __ob_rt_alien_call(pSS, play->actor, pFrame, 14, &Alllevels_Human_PlayStandAnimationByTension_fc);
        }
        REF actorScript = play->actor;
        u16 animation = variables->secondClip;
        ((volatile Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)actorArgs)->actorScriptRef = actorScript;
        actorArgs->clip = animation;
        const FUNCTIONCONTROLLER *const *controllers = ((const volatile ScriptState *)pSS)->m_pFunctionsVirtualTable;
        __ob_rt_call(pSS, pFrame, 15, controllers[PlayInterpolated]);
        return SC_CONTINUE;
    }
    case 14:
    case 16:
advanceSecond:
        play->repeatIndex++;
        if (__ob_rt_check_timeout(pSS, 17)) {
            return 0.0f;
        }
        goto playSecond;
    case 15:
        play->outcomes = (play->outcomes & ~SecondPlayback) |
            ((((const Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->result & 1) << 1);
        goto advanceSecond;
    case 20: {
        Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *actorArgs = (Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables;
        play->outcomes = (play->outcomes & ~ThirdDistraction) |
            ((((Alllevels_Useable_Useable_Playanim_IsHitmanNearAndVisible_Frame *)actorArgs)->visible & 1) << 2);
        if (play->outcomes & ThirdDistraction) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)actorArgs)->duration = 0;
            return __ob_rt_alien_call(pSS, play->actor, pFrame, 21, &Alllevels_Human_PlayStandAnimationByTension_fc);
        }
        REF actorScript = play->actor;
        u16 animation = variables->thirdClip;
        ((volatile Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)actorArgs)->actorScriptRef = actorScript;
        actorArgs->clip = animation;
        const FUNCTIONCONTROLLER *const *controllers = ((const volatile ScriptState *)pSS)->m_pFunctionsVirtualTable;
        __ob_rt_call(pSS, pFrame, 22, controllers[PlayInterpolated]);
        return SC_CONTINUE;
    }
    case 21:
    case 23:
advanceThird:
        play->repeatIndex++;
        if (__ob_rt_check_timeout(pSS, 24)) {
            return 0.0f;
        }
        goto playThird;
    case 22:
        play->outcomes = (play->outcomes & ~ThirdPlayback) |
            ((((const Alllevels_Useable_Useable_Playanim_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->result & 1) << 3);
        goto advanceThird;
    case 27:
        play->outcomes = (play->outcomes & ~ItemRestored) |
            ((((const Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables)->result & 1) << 4);
        goto finishPlayback;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
