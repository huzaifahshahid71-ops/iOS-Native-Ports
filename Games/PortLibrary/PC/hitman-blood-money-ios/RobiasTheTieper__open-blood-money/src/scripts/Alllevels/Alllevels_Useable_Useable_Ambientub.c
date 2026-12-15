#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Useable_Useable_Ambientub.h"
#include "Alllevels/Basefunc.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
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

extern anim Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Cough;

extern anim Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Grumble;

extern anim Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ScratchHead;

extern anim Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Yawn;

extern anim Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ShrugShoulder;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Ambientub_state1_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Ambientub_state1;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Ambientub_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Ambientub_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Ambientub_UseObject_fc;
void Alllevels_Useable_Useable_Ambientub_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Ambientub_state1_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Ambientub_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Ambientub_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Ambientub_Initialize(void);
void Alllevels_Useable_Useable_Ambientub_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Ambientub_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Ambientub_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Ambientub_functions[] = {
    &Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Ambientub_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Ambientub_state1_run_fc = { Alllevels_Useable_Useable_Ambientub_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Ambientub_root_run_fc = { Alllevels_Useable_Useable_Ambientub_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Ambientub_UseObject_fc = { Alllevels_Useable_Useable_Ambientub_UseObject, sizeof(Alllevels_Useable_Useable_Ambientub_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Ambientub_UseObject_Frame, callFlags), 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Ambientub_root = { &Alllevels_Useable_Useable_Ambientub_root_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Ambientub_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Ambientub_state1 = { &Alllevels_Useable_Useable_Ambientub_state1_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Ambientub_functions, 2, 2, &Alllevels_Useable_Useable_Ambientub_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Ambientub_properties[] = { { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Ambientub_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Cough), &Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Cough }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Grumble), &Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Grumble }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ScratchHead), &Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ScratchHead }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Yawn), &Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Yawn }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ShrugShoulder), &Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ShrugShoulder }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Ambientub = {
    "Alllevels_Useable_Useable_Ambientub",
    sizeof(Alllevels_Useable_Useable_Ambientub_Variables),
    0x0,
    &Alllevels_Useable_Useable_Ambientub_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Ambientub_Initialize,
    Alllevels_Useable_Useable_Ambientub_statics,
    Alllevels_Useable_Useable_Ambientub_Imports,
    Alllevels_Useable_Useable_Ambientub_StaticImports,
    Alllevels_Useable_Useable_Ambientub_UnpackResources,
    Alllevels_Useable_Useable_Ambientub_UnpackStaticResources,
    Alllevels_Useable_Useable_Ambientub_properties
};

void Alllevels_Useable_Useable_Ambientub_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Ambientub_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->faceUsepoint = importedValue;
}

f32 Alllevels_Useable_Useable_Ambientub_state1_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Ambientub_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Ambientub_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Ambientub_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Ambientub_Initialize(void) {
    Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Cough = 0;
    Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Grumble = 0;
    Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ScratchHead = 0;
    Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Yawn = 0;
    Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ShrugShoulder = 0;
}

void Alllevels_Useable_Useable_Ambientub_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Ambientub_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} Alllevels_Useable_Useable_Ambientub_UseObject_Children;

f32 Alllevels_Useable_Useable_Ambientub_UseObject(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 4];
        u8 turnRes : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        u16 flags;
    } AmbientUbVars;
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 4];
        u8 run : 1;
        u8 : 7;
    } ApproachFlagView;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        volatile u8 flags;
        u8 pad16[2];
        f32 tolerance;
        volatile REF target;
    } TurnArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 mirror : 1;
            u8 : 7;
        } flags;
        u8 pad15;
        anim clip;
    } PlayUbArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Useable_Useable_Ambientub_UseObject_Children),
        SlotTurn = 50 };

    u16 frameSize = BaseFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile AmbientUbVars *variables = (volatile AmbientUbVars *)pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Ambientub_UseObject_Frame *frame = (Alllevels_Useable_Useable_Ambientub_UseObject_Frame *)pFrame;
    volatile Alllevels_Useable_Useable_Ambientub_UseObject_Frame *vframe = (volatile Alllevels_Useable_Useable_Ambientub_UseObject_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (vframe->actor != 0) {
            u16 requiredSize = SF.GetAlienVirtualTableEntry(vframe->actor, SlotTurn * 4)->m_lInputSize;
            if (frameSize < requiredSize) {
                frameSize = requiredSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Cough == 0) {
            ScriptState *alien = SF.GetAlienScriptState(vframe->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Cough = ScriptImports.Zlink__Getanim(alien->m_rThis, "/UpperBody/Cough");
            Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Grumble = ScriptImports.Zlink__Getanim(alien->m_rThis, "/UpperBody/Grumble");
            Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ScratchHead = ScriptImports.Zlink__Getanim(alien->m_rThis, "/UpperBody/ScratchHead");
            Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Yawn = ScriptImports.Zlink__Getanim(alien->m_rThis, "/UpperBody/Yawn");
            Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ShrugShoulder = ScriptImports.Zlink__Getanim(alien->m_rThis, "/UpperBody/ShrugShoulder");
        }
        {
            ApproachArgs *args = (ApproachArgs *)pFrame->m_pNextVariables;
            ((volatile ApproachArgs *)args)->target = pSS->m_rThis;
            pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
            ((volatile ApproachArgs *)args)->followUp = NULL;
            ((volatile ApproachFlagView *)args)->run = 0;
            return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        }
    case 2:
        vframe->moveRes = ((const volatile ApproachArgs *)pFrame->m_pNextVariables)->result;
        if (variables->flags & 1) {
            const FUNCTIONCONTROLLER *turn = SF.GetAlienVirtualTableEntry(vframe->actor, SlotTurn * 4);
            if (vframe->actor != 0 && turn->m_lInputSize > pFrame->m_lNextVariablesSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, turn->m_lInputSize);
            }
            {
                TurnArgs *args = (TurnArgs *)pFrame->m_pNextVariables;
                args->target = pSS->m_rThis;
                args->flags &= 0xFE;
                ((volatile TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
                return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 3, turn);
            }
        }
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.6f) {
            if (vframe->roll < 0.4f) {
                if (vframe->roll < 0.2f) {
                    {
                        volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                        args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Cough;
                        args->flags.mirror = 0;
                    }
                    return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 9, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                } else {
                    {
                        volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                        args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Grumble;
                        args->flags.mirror = 0;
                    }
                    return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 10, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                }
            } else {
                {
                    volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ScratchHead;
                    args->flags.mirror = 0;
                }
                return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 11, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            }
        } else if (vframe->roll < 0.8f) {
            {
                volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Yawn;
                args->flags.mirror = 0;
            }
            return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 12, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        } else {
            {
                volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ShrugShoulder;
                args->flags.mirror = 0;
            }
            return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 13, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        }
    case 3:
        ((FrameBitFlags *)pFrame)->turnRes = ((const volatile TurnArgs *)pFrame->m_pNextVariables)->status.result;
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.6f) {
            if (vframe->roll < 0.4f) {
                if (vframe->roll < 0.2f) {
                    {
                        volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                        args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Cough;
                        args->flags.mirror = 0;
                    }
                    return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                } else {
                    {
                        volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                        args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Grumble;
                        args->flags.mirror = 0;
                    }
                    return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                }
            } else {
                {
                    volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ScratchHead;
                    args->flags.mirror = 0;
                }
                return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            }
        } else if (vframe->roll < 0.8f) {
            {
                volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_Yawn;
                args->flags.mirror = 0;
            }
            return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        } else {
            {
                volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Useable_Useable_Ambientub_savedAnim_UpperBody_ShrugShoulder;
                args->flags.mirror = 0;
            }
            return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 8, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        }
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
