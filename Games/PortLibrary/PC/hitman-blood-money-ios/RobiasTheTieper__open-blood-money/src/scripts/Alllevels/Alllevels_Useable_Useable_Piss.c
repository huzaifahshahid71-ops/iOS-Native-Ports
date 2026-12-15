#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Piss.h"
#include "Alllevels/Human.h"
#include "Alllevels/Civilian.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayStandAnimationByTension_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

extern anim Alllevels_Useable_Useable_Piss_savedAnim_Piss_Start;

extern anim Alllevels_Useable_Useable_Piss_savedAnim_Piss_Stop;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_IdleState_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Piss_IdleState;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Piss_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_UseObject_fc;
f32 Alllevels_Useable_Useable_Piss_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Piss_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Piss_IdleState_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Piss_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Piss_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Piss_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Piss_Initialize(void);
void Alllevels_Useable_Useable_Piss_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Piss_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Piss_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Piss_functions[] = {
    &Alllevels_Useable_Useable_Piss_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Piss_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_root_enter_fc = { Alllevels_Useable_Useable_Piss_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_IdleState_run_fc = { Alllevels_Useable_Useable_Piss_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Piss_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Piss_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Piss_TryReserveUsePoint_Frame, selfRef), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_root_run_fc = { Alllevels_Useable_Useable_Piss_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Piss_UseObject_fc = { Alllevels_Useable_Useable_Piss_UseObject, sizeof(Alllevels_Useable_Useable_Piss_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Piss_UseObject_Frame, turnFlags), 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Piss_root = { &Alllevels_Useable_Useable_Piss_root_run_fc, &Alllevels_Useable_Useable_Piss_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Piss_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Piss_IdleState = { &Alllevels_Useable_Useable_Piss_IdleState_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Piss_functions, 2, 2, &Alllevels_Useable_Useable_Piss_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Piss_properties[] = { { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Piss_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Piss_savedAnim_Piss_Start), &Alllevels_Useable_Useable_Piss_savedAnim_Piss_Start }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Piss_savedAnim_Piss_Stop), &Alllevels_Useable_Useable_Piss_savedAnim_Piss_Stop }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Piss = {
    "Alllevels_Useable_Useable_Piss",
    sizeof(Alllevels_Useable_Useable_Piss_Variables),
    0x0,
    &Alllevels_Useable_Useable_Piss_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Piss_Initialize,
    Alllevels_Useable_Useable_Piss_statics,
    Alllevels_Useable_Useable_Piss_Imports,
    Alllevels_Useable_Useable_Piss_StaticImports,
    Alllevels_Useable_Useable_Piss_UnpackResources,
    Alllevels_Useable_Useable_Piss_UnpackStaticResources,
    Alllevels_Useable_Useable_Piss_properties
};

f32 Alllevels_Useable_Useable_Piss_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Piss_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->inUse = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Piss_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Piss_Variables *vars = pSS->m_pScriptVariables;

    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&vars->repeatCount, sizeof(vars->repeatCount));
}

f32 Alllevels_Useable_Useable_Piss_IdleState_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Piss_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Piss_TryReserveUsePoint_Frame *frame;
    volatile Alllevels_Useable_Useable_Piss_TryReserveUsePoint_Frame *vframe;
    s32 flags;
    Alllevels_Useable_Useable_Piss_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Piss_TryReserveUsePoint_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Piss_TryReserveUsePoint_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flags = vars->pissFlags;
        if (flags & 1) {
            frame->result = 0;
            break;
        }
        vars->pissFlags = flags | 1;
        frame->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->selfRef);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Piss_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Piss_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Piss_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Piss_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Piss_Initialize(void) {
    Alllevels_Useable_Useable_Piss_savedAnim_Piss_Start = 0;
    Alllevels_Useable_Useable_Piss_savedAnim_Piss_Stop = 0;
}

void Alllevels_Useable_Useable_Piss_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Piss_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Piss_UseObject(ScriptState *pSS) {
    enum {
        BaseNextVariablesSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame),
    };

    u16 nextSize = BaseNextVariablesSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile Alllevels_Useable_Useable_Piss_UseObject_Frame *frame = (volatile Alllevels_Useable_Useable_Piss_UseObject_Frame *)pFrame;
    Alllevels_Useable_Useable_Piss_Variables *vars = pSS->m_pScriptVariables;
    ScriptState *aliens[2];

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
        pFrame->m_lExitFunctionIndex = 23;
    case 1:
        if ((s16)Alllevels_Useable_Useable_Piss_savedAnim_Piss_Start == 0) {
            aliens[0] = SF.GetAlienScriptState(frame->actor);
            if (aliens[0] == NULL) {
                return SC_TERMINATE;
            }
            Alllevels_Useable_Useable_Piss_savedAnim_Piss_Start = ScriptImports.Zlink__Getanim(aliens[0]->m_rThis, "/Piss/Start");
        }
        if ((s16)Alllevels_Useable_Useable_Piss_savedAnim_Piss_Stop == 0) {
            aliens[0] = SF.GetAlienScriptState(frame->actor);
            if (aliens[0] == NULL) {
                return SC_TERMINATE;
            }
            Alllevels_Useable_Useable_Piss_savedAnim_Piss_Stop = ScriptImports.Zlink__Getanim(aliens[0]->m_rThis, "/Piss/Stop");
        }
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        aliens[0] = SF.GetAlienScriptState(frame->actor);
        if (aliens[0] == NULL) {
            return SC_TERMINATE;
        }
        frame->actorGeom = aliens[0]->m_rThis;
        frame->civStateRef = SF.FindScriptStateByRef(frame->actorGeom, "alllevels.civilian");
        frame->leftItem = ScriptImports.Item__Getlhanditem(aliens[0]->m_rThis);
        frame->rightItem = ScriptImports.Item__Getrhanditem(aliens[0]->m_rThis);
        if (frame->leftItem != 0 && ScriptImports.Item__Isitemlarge(frame->leftItem) == 0) {
            aliens[0] = SF.GetAlienScriptState(frame->actor);
            if (aliens[0] == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Putiteminleftpocket(aliens[0]->m_rThis, frame->leftItem);
            aliens[1] = SF.GetAlienScriptState(frame->civStateRef);
            if (aliens[1] == NULL) {
                return SC_TERMINATE;
            }
            ((Alllevels_Civilian_Variables *)aliens[1]->m_pScriptVariables)->leftPocketItem = frame->leftItem;
            pFrame->m_lFunctionIndex = 2;
            return 1.0f;
        }
    case 2:
        if (frame->rightItem != 0 && ScriptImports.Item__Isitemlarge(frame->rightItem) == 0) {
            aliens[0] = SF.GetAlienScriptState(frame->actor);
            if (aliens[0] == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Putiteminrightpocket(aliens[0]->m_rThis, frame->rightItem);
            aliens[1] = SF.GetAlienScriptState(frame->civStateRef);
            if (aliens[1] == NULL) {
                return SC_TERMINATE;
            }
            ((Alllevels_Civilian_Variables *)aliens[1]->m_pScriptVariables)->rightPocketItem = frame->rightItem;
            pFrame->m_lFunctionIndex = 3;
            return 1.0f;
        }
    case 3: {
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
    }
    case 4:
        frame->turnFlags = (frame->turnFlags & 0xFE) | (((Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->resultByte & 1);
        aliens[0] = SF.GetAlienScriptState(frame->civStateRef);
        if (aliens[0] == NULL) {
            return SC_TERMINATE;
        }
        if (((Alllevels_Civilian_Variables *)aliens[0]->m_pScriptVariables)->gender == 0) {
            aliens[0] = SF.GetAlienScriptState(frame->actor);
            if (aliens[0] == NULL) {
                return SC_TERMINATE;
            }
            if (ScriptImports.Zhm3Actor__Ishitmanvisible(aliens[0]->m_rThis)) {
                ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
                return __ob_rt_alien_call(pSS, frame->civStateRef, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
            }
            if (ScriptImports.Zgeom__Getdistancetoobject(aliens[0]->m_rThis, ScriptImports.Silevelcontrol__Gethitman()) < 150.0f &&
                ScriptImports.Zhm3Actor__Objectisinfront(aliens[0]->m_rThis, ScriptImports.Silevelcontrol__Gethitman()) != 0) {
                ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
                return __ob_rt_alien_call(pSS, frame->civStateRef, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
            }
            frame->loopCount = 0;
        case 6:
        case 9:
repeat_loop:
            if (frame->loopCount < vars->repeatCount) {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Useable_Useable_Piss_savedAnim_Piss_Start;
                    args->playbackMode = ANIMCON_StopMatching;
                }
                return __ob_rt_alien_call(pSS, frame->actor, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            }
        case 10: {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Useable_Useable_Piss_savedAnim_Piss_Stop;
            args->playbackMode = ANIMCON_StopMatching;
        }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        } else {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            return __ob_rt_alien_call(pSS, frame->civStateRef, pFrame, 12, &Alllevels_Human_PlayStandAnimationByTension_fc);
        }
    case 7:
    case 8:
        frame->loopCount++;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto repeat_loop;
    case 5:
    case 11:
    case 12:
        if (frame->leftItem != 0 && ScriptImports.Item__Isitemlarge(frame->leftItem) == 0) {
        case 13:
        case 14:
        case 16:
            aliens[0] = SF.GetAlienScriptState(frame->actor);
            if (aliens[0] == NULL) {
                return SC_TERMINATE;
            }
            if (ScriptImports.Zhm3Actor__Pullitemfromleftpocket(aliens[0]->m_rThis, frame->leftItem) == 0) {
                if (__ob_rt_check_timeout(pSS, 15)) {
                    return 0.0f;
                }
            case 15:
                pFrame->m_lFunctionIndex = 16;
                return 0.2f;
            }
        case 17:
            aliens[0] = SF.GetAlienScriptState(frame->civStateRef);
            if (aliens[0] == NULL) {
                return SC_TERMINATE;
            }
            ((Alllevels_Civilian_Variables *)aliens[0]->m_pScriptVariables)->leftPocketItem = 0;
        }
        if (frame->rightItem != 0 && ScriptImports.Item__Isitemlarge(frame->rightItem) == 0) {
        case 18:
        case 19:
        case 21:
            aliens[0] = SF.GetAlienScriptState(frame->actor);
            if (aliens[0] == NULL) {
                return SC_TERMINATE;
            }
            if (ScriptImports.Zhm3Actor__Pullitemfromrightpocket(aliens[0]->m_rThis, frame->rightItem) == 0) {
                if (__ob_rt_check_timeout(pSS, 20)) {
                    return 0.0f;
                }
            case 20:
                pFrame->m_lFunctionIndex = 21;
                return 0.2f;
            }
        case 22:
            aliens[0] = SF.GetAlienScriptState(frame->civStateRef);
            if (aliens[0] == NULL) {
                return SC_TERMINATE;
            }
            ((Alllevels_Civilian_Variables *)aliens[0]->m_pScriptVariables)->rightPocketItem = 0;
        }
        if (__ob_rt_check_timeout(pSS, 23)) {
            return 0.0f;
        }
    case 23:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        vars->inUse = 0;
        frame->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->selfRef);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
