#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Playubanim.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationRange_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_IdleState;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

extern anim Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PullGun_Left;

extern anim Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PutGun_Left;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playubanim_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playubanim_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Playubanim_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playubanim_UseObject_fc;
f32 Alllevels_Useable_Useable_Playubanim_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Playubanim_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playubanim_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Playubanim_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Playubanim_Initialize(void);
void Alllevels_Useable_Useable_Playubanim_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Playubanim_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playubanim_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Playubanim_functions[] = {
    &Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Playubanim_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playubanim_root_enter_fc = { Alllevels_Useable_Useable_Playubanim_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_Frame, selfRef), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playubanim_root_run_fc = { Alllevels_Useable_Useable_Playubanim_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playubanim_UseObject_fc = { Alllevels_Useable_Useable_Playubanim_UseObject, sizeof(Alllevels_Useable_Useable_Playubanim_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playubanim_UseObject_Frame, flags), 0 };
static unsigned short Alllevels_Useable_Useable_Playubanim_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Playubanim_Variables, animName0), SC_MEMBER_END(Alllevels_Useable_Useable_Playubanim_Variables, animName2), FIXUP_END };
const STATECONTROLLER Alllevels_Useable_Useable_Playubanim_root = { &Alllevels_Useable_Useable_Playubanim_root_run_fc, &Alllevels_Useable_Useable_Playubanim_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Playubanim_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, Alllevels_Useable_Useable_Playubanim_root_strings };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Playubanim_properties[] = { { SIT_STRING, 1 }, { SIT_LONG, 1 }, { SIT_STRING, 1 }, { SIT_LONG, 1 }, { SIT_STRING, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Playubanim_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PullGun_Left), &Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PullGun_Left }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PutGun_Left), &Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PutGun_Left }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playubanim = {
    "Alllevels_Useable_Useable_Playubanim",
    sizeof(Alllevels_Useable_Useable_Playubanim_Variables),
    0x0,
    &Alllevels_Useable_Useable_Playubanim_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Playubanim_Initialize,
    Alllevels_Useable_Useable_Playubanim_statics,
    Alllevels_Useable_Useable_Playubanim_Imports,
    Alllevels_Useable_Useable_Playubanim_StaticImports,
    Alllevels_Useable_Useable_Playubanim_UnpackResources,
    Alllevels_Useable_Useable_Playubanim_UnpackStaticResources,
    Alllevels_Useable_Useable_Playubanim_properties
};

f32 Alllevels_Useable_Useable_Playubanim_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playubanim_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->anim0 = 0;
        vars->anim1 = 0;
        vars->anim2 = 0;
        vars->isReserved = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Playubanim_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Playubanim_Variables *vars;

    vars = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&vars->animName0, sizeof(vars->animName0));
    SF.Input(&vars->repeat0, sizeof(vars->repeat0));
    SF.Input(&vars->animName1, sizeof(vars->animName1));
    SF.Input(&vars->repeat1, sizeof(vars->repeat1));
    SF.Input(&vars->animName2, sizeof(vars->animName2));
    SF.Input(&vars->repeat2, sizeof(vars->repeat2));
    SF.Input(&vars->pullGunFlag, sizeof(vars->pullGunFlag));
    SF.Input(&importedValue, sizeof(importedValue));
    vars->fullBody = importedValue;
}

f32 Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_Frame *frame;
    volatile Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_Frame *vframe;
    Alllevels_Useable_Useable_Playubanim_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Playubanim_TryReserveUsePoint_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->playubanimFlags & 2) {
            frame->result = 0;
            break;
        }
        frame->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->selfRef);
        ScriptImports.Zusepoint__Relocate(vframe->selfRef);
        vars->isReserved = 1;
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Playubanim_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Playubanim_root_enter_fc);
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

void Alllevels_Useable_Useable_Playubanim_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Playubanim_Initialize(void) {
    Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PullGun_Left = 0;
    Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PutGun_Left = 0;
}

void Alllevels_Useable_Useable_Playubanim_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Playubanim_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Playubanim_UseObject(ScriptState *pSS) {
    enum {
        BaseNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame),
    };
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 status;
    } ResultByteArgs;

    u16 nextSize = BaseNextVariablesSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile Alllevels_Useable_Useable_Playubanim_UseObject_Frame *frame = (volatile Alllevels_Useable_Useable_Playubanim_UseObject_Frame *)pFrame;
    Alllevels_Useable_Useable_Playubanim_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->actor != 0) {
            const FUNCTIONCONTROLLER *fc = SF.GetAlienVirtualTableEntry(frame->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET);
            if (nextSize < fc->m_lInputSize) {
                nextSize = fc->m_lInputSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(nextSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = nextSize;
        pFrame->m_lExitFunctionIndex = 37;
    case 1:
        if (vars->repeat0 != 0 && vars->animName0 != "") {
            if ((s16)vars->anim0 == 0) {
                ScriptState *alien = SF.GetAlienScriptState(frame->actor);
                if (alien == NULL) {
                    return SC_TERMINATE;
                }
                vars->anim0 = ScriptImports.Zlink__Getanim(alien->m_rThis, vars->animName0);
            }
        }
        if (vars->repeat1 != 0 && vars->animName1 != "") {
            if ((s16)vars->anim1 == 0) {
                ScriptState *alien = SF.GetAlienScriptState(frame->actor);
                if (alien == NULL) {
                    return SC_TERMINATE;
                }
                vars->anim1 = ScriptImports.Zlink__Getanim(alien->m_rThis, vars->animName1);
            }
        }
        if (vars->repeat2 != 0 && vars->animName2 != "") {
            if ((s16)vars->anim2 == 0) {
                ScriptState *alien = SF.GetAlienScriptState(frame->actor);
                if (alien == NULL) {
                    return SC_TERMINATE;
                }
                vars->anim2 = ScriptImports.Zlink__Getanim(alien->m_rThis, vars->animName2);
            }
        }
        if ((s16)Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PullGun_Left == 0) {
            ScriptState *alien = SF.GetAlienScriptState(frame->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PullGun_Left = ScriptImports.Zlink__Getanim(alien->m_rThis, "/Weapon/PullGun_Left");
        }
        if ((s16)Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PutGun_Left == 0) {
            ScriptState *alien = SF.GetAlienScriptState(frame->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PutGun_Left = ScriptImports.Zlink__Getanim(alien->m_rThis, "/Weapon/PutGun_Left");
        }
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (vars->pullGunFlag != 0) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PullGun_Left;
                args->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
            }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        case 2: {
            ScriptState *alien = SF.GetAlienScriptState(frame->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            {
                volatile Alllevels_Human_AttachItemToRightHand_Frame *args = (volatile Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
                args->actor = alien->m_rThis;
                args->item = vars->pullGunFlag;
            }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        }
        case 3:
            frame->flags = (frame->flags & 0xFD) | ((((ResultByteArgs *)pFrame->m_pNextVariables)->status & 1) * 2);
        }
        if (vars->fullBody) {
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
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 4, fc);
        case 4:
            frame->flags = (frame->flags & 0xFB) | ((((ResultByteArgs *)pFrame->m_pNextVariables)->status & 1) * 4);
            if ((s16)vars->anim0 != 0) {
                frame->loopCount = 0;
            case 5:
            case 8:
fb_loop0:
                if (frame->loopCount < vars->repeat0) {
                    {
                        volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
                        args->clip = vars->anim0;
                        args->rightHand = 0;
                    }
                    return __ob_rt_alien_call(pSS, frame->actor, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                }
            }
        case 9:
            if ((s16)vars->anim0 != 0) {
                frame->loopCount = 0;
            case 10:
            case 13:
fb_loop1:
                if (frame->loopCount < vars->repeat1) {
                    {
                        volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
                        args->clip = vars->anim1;
                        args->rightHand = 0;
                    }
                    return __ob_rt_alien_call(pSS, frame->actor, pFrame, 11, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                }
            }
        case 14:
            if ((s16)vars->anim0 != 0) {
                frame->loopCount = 0;
            case 15:
            case 18:
fb_loop2:
                if (frame->loopCount < vars->repeat2) {
                    {
                        volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
                        args->clip = vars->anim2;
                        args->rightHand = 0;
                    }
                    return __ob_rt_alien_call(pSS, frame->actor, pFrame, 16, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                }
            }
        } else {
            if ((s16)vars->anim0 != 0) {
                frame->loopCount = 0;
            case 20:
            case 23:
ub_loop0:
                if (frame->loopCount < vars->repeat0) {
                    {
                        volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)pFrame->m_pNextVariables;
                        args->clip = vars->anim0;
                        args->playbackMode = 9;
                        args->from = 0;
                        args->to = -1.0f;
                        args->speed = 1.0f;
                    }
                    return __ob_rt_alien_call(pSS, frame->actor, pFrame, 21, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
                }
            }
        case 24:
            if ((s16)vars->anim1 != 0) {
                frame->loopCount = 0;
            case 25:
            case 28:
ub_loop1:
                if (frame->loopCount < vars->repeat1) {
                    {
                        volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)pFrame->m_pNextVariables;
                        args->clip = vars->anim1;
                        args->playbackMode = 9;
                        args->from = 0;
                        args->to = -1.0f;
                        args->speed = 1.0f;
                    }
                    return __ob_rt_alien_call(pSS, frame->actor, pFrame, 26, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
                }
            }
        case 29:
            if ((s16)vars->anim2 != 0) {
                frame->loopCount = 0;
            case 30:
            case 33:
ub_loop2:
                if (frame->loopCount < vars->repeat2) {
                    {
                        volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)pFrame->m_pNextVariables;
                        args->clip = vars->anim2;
                        args->playbackMode = 9;
                        args->from = 0;
                        args->to = -1.0f;
                        args->speed = 1.0f;
                    }
                    return __ob_rt_alien_call(pSS, frame->actor, pFrame, 31, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
                }
            }
        }
    case 19:
    case 34:
        if (vars->pullGunFlag != 0) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PutGun_Left;
                args->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
            }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 35, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        case 35: {
            ScriptState *alien = SF.GetAlienScriptState(frame->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            {
                volatile Alllevels_Human_AttachItemToRightHand_Frame *args = (volatile Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
                args->actor = alien->m_rThis;
                args->item = vars->pullGunFlag;
            }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 36, &Alllevels_Human_AttachItemToRightHand_fc);
        }
        case 36:
            frame->flags = (frame->flags & 0xFE) | (((ResultByteArgs *)pFrame->m_pNextVariables)->status & 1);
        }
        if (__ob_rt_check_timeout(pSS, 37)) {
            return 0.0f;
        }
    case 37:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        vars->isReserved = 0;
        frame->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->selfRef);
        break;
    case 6:
    case 7:
        frame->loopCount++;
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
        goto fb_loop0;
    case 11:
    case 12:
        frame->loopCount++;
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
        goto fb_loop1;
    case 16:
    case 17:
        frame->loopCount++;
        if (__ob_rt_check_timeout(pSS, 18)) {
            return 0.0f;
        }
        goto fb_loop2;
    case 21:
    case 22:
        frame->loopCount++;
        if (__ob_rt_check_timeout(pSS, 23)) {
            return 0.0f;
        }
        goto ub_loop0;
    case 26:
    case 27:
        frame->loopCount++;
        if (__ob_rt_check_timeout(pSS, 28)) {
            return 0.0f;
        }
        goto ub_loop1;
    case 31:
    case 32:
        frame->loopCount++;
        if (__ob_rt_check_timeout(pSS, 33)) {
            return 0.0f;
        }
        goto ub_loop2;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
