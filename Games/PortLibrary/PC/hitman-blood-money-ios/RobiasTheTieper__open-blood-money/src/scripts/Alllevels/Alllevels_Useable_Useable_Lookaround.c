#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Useable_Useable_Lookaround.h"
#include "Alllevels/Basefunc.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc;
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
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern anim Alllevels_Useable_Useable_Lookaround_savedAnim_UpperBody_HeadLook;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lookaround_state1_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Lookaround_state1;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lookaround_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Lookaround_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lookaround_UseObject_fc;
void Alllevels_Useable_Useable_Lookaround_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Lookaround_state1_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Lookaround_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Lookaround_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Lookaround_Initialize(void);
void Alllevels_Useable_Useable_Lookaround_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Lookaround_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Lookaround_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Lookaround_functions[] = {
    &Alllevels_Useable_Useable_Object_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Lookaround_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lookaround_state1_run_fc = { Alllevels_Useable_Useable_Lookaround_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lookaround_root_run_fc = { Alllevels_Useable_Useable_Lookaround_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Lookaround_UseObject_fc = { Alllevels_Useable_Useable_Lookaround_UseObject, sizeof(Alllevels_Useable_Useable_Lookaround_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Lookaround_UseObject_Frame, turnResults), 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Lookaround_root = { &Alllevels_Useable_Useable_Lookaround_root_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Lookaround_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Lookaround_state1 = { &Alllevels_Useable_Useable_Lookaround_state1_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Lookaround_functions, 2, 2, &Alllevels_Useable_Useable_Lookaround_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Lookaround_properties[] = { { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
extern anim Alllevels_Useable_Useable_Lookaround_savedAnim_UpperBody_HeadLook;
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Lookaround_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Lookaround_savedAnim_UpperBody_HeadLook), &Alllevels_Useable_Useable_Lookaround_savedAnim_UpperBody_HeadLook }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Lookaround = {
    "Alllevels_Useable_Useable_Lookaround",
    sizeof(Alllevels_Useable_Useable_Lookaround_Variables),
    0x0,
    &Alllevels_Useable_Useable_Lookaround_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Lookaround_Initialize,
    Alllevels_Useable_Useable_Lookaround_statics,
    Alllevels_Useable_Useable_Lookaround_Imports,
    Alllevels_Useable_Useable_Lookaround_StaticImports,
    Alllevels_Useable_Useable_Lookaround_UnpackResources,
    Alllevels_Useable_Useable_Lookaround_UnpackStaticResources,
    Alllevels_Useable_Useable_Lookaround_properties
};

void Alllevels_Useable_Useable_Lookaround_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Lookaround_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->repeatCount, sizeof(pScriptVariables->repeatCount));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->turnToUseable = importedValue;
}

f32 Alllevels_Useable_Useable_Lookaround_state1_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Lookaround_root_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Lookaround_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Lookaround_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Lookaround_Initialize(void) {
    Alllevels_Useable_Useable_Lookaround_savedAnim_UpperBody_HeadLook = 0;
}

void Alllevels_Useable_Useable_Lookaround_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Lookaround_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame Alllevels_Basefunc_PlayScriptUbAnimation;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} Alllevels_Useable_Useable_Lookaround_UseObject_Children;

f32 Alllevels_Useable_Useable_Lookaround_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF user;
        u8 turnResults;
        volatile s32 repeats;
        volatile s32 useResult;
    } LookaroundFrame;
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
        u8 mirror : 1;
        u8 : 7;
        anim clip;
    } HeadLookArguments;
    enum { FaceTargetOffset = 200,
        BaseUseFrameSize = sizeof(Alllevels_Useable_Useable_Lookaround_UseObject_Children),
        Turned = 1 };
    u16 frameSize = BaseUseFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    LookaroundFrame *frame = (LookaroundFrame *)pFrame;
    volatile LookaroundFrame *vframe = (volatile LookaroundFrame *)pFrame;
    const Alllevels_Useable_Useable_Lookaround_Variables *variables = pSS->m_pScriptVariables;
    anim *headLookClip = &Alllevels_Useable_Useable_Lookaround_savedAnim_UpperBody_HeadLook;
    volatile UseArguments *use;
    const FUNCTIONCONTROLLER *startUse;
    const FUNCTIONCONTROLLER *turnToTarget;
    volatile TurnArguments *turn;
    volatile HeadLookArguments *headLook;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->user != 0) {
            u16 turnSize = SF.GetAlienVirtualTableEntry(frame->user, FaceTargetOffset)->m_lInputSize;
            if (frameSize < turnSize) {
                frameSize = turnSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (*headLookClip == 0) {
            *headLookClip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        }
        use = (UseArguments *)pFrame->m_pNextVariables;
        use->target = pSS->m_rThis;
        startUse = &Alllevels_Basefunc_WalkToWaypoint_fc;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        use->followUp = NULL;
        use->turnToTarget = 0;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 2, startUse);
    case 2:
        frame->useResult = ((const volatile UseResult *)pFrame->m_pNextVariables)->result;
        if (variables->turnToUseable) {
            turnToTarget = SF.GetAlienVirtualTableEntry(frame->user, FaceTargetOffset);
            if (frame->user != 0) {
                u16 turnSize = turnToTarget->m_lInputSize;
                if (pFrame->m_lNextVariablesSize < turnSize) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, turnSize);
                    turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
                    turn->target = pSS->m_rThis;
                    turn->quickTurn = 0;
                    ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
                    return __ob_rt_alien_call(pSS, frame->user, pFrame, 3, turnToTarget);
                }
            }
            turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
            turn->target = pSS->m_rThis;
            turn->quickTurn = 0;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            return __ob_rt_alien_call(pSS, frame->user, pFrame, 3, turnToTarget);
        } else {
            frame->repeats = 0;
        case 9:
        case 12:
repeatWithoutTurning:
            if (frame->repeats < variables->repeatCount) {
                headLook = (volatile HeadLookArguments *)pFrame->m_pNextVariables;
                headLook->clip = *headLookClip;
                headLook->mirror = 0;
                return __ob_rt_alien_call(pSS, frame->user, pFrame, 10, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
            }
            break;
        }
    case 3:
        vframe->turnResults =
            (frame->turnResults & ~Turned) |
            ((const volatile TurnArguments *)pFrame->m_pNextVariables)->turned;
        frame->repeats = 0;
    case 4:
    case 7:
repeatAfterTurning:
        if (frame->repeats < variables->repeatCount) {
            headLook = (volatile HeadLookArguments *)pFrame->m_pNextVariables;
            headLook->clip = *headLookClip;
            headLook->mirror = 0;
            return __ob_rt_alien_call(pSS, frame->user, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        }
        break;
    case 5:
    case 6:
        ++frame->repeats;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto repeatAfterTurning;
    case 10:
    case 11:
        ++frame->repeats;
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
        goto repeatWithoutTurning;
    case 8:
    case 13:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
