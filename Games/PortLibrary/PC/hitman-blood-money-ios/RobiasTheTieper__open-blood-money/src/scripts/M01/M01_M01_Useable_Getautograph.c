#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Human.h"

#define M01_M01_USEABLE_GETAUTOGRAPH_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 flag0_0 : 1; \
            u8 flag0_1 : 1; \
            u8 flag0_2 : 1; \
            u8 flag0_3 : 1; \
            u8 flag0_4 : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 touristWaitTimeout; \
    REF movieStarActor; \
    REF paperProp; \
    REF touristActor; \
    REF touristSpot;

typedef struct {
    M01_M01_USEABLE_GETAUTOGRAPH_VARIABLES
} M01_M01_Useable_Getautograph_Variables;
typedef char check_m01_m01_useable_getautograph_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Getautograph_Variables) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    REF usePoint;
} M01_M01_Useable_Getautograph_TryReserveUsePoint_Frame;
typedef char check_m01_m01_useable_getautograph_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Getautograph_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 flag18_1 : 1;
            u8 flag18_2 : 1;
            u8 flag18_3 : 1;
            u8 flag18_4 : 1;
            u8 flag18_5 : 1;
            u8 flag18_6 : 1;
            u8 flag18_7 : 1;
            u8 flag18_8 : 1;
            u8 flag18_9 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 touristPutDownFrame;
    s32 touristPickupFrame;
    s32 starLeftHandFrame;
    s32 starEndFrame;
    f32 starWaitUntil;
    f32 touristWaitUntil;
    REF paperOwnerScript;
    REF lockedUserScript;
    REF touristScript;
    REF movieStarScript;
    REF selfUsepoint;
} M01_M01_Useable_Getautograph_UseObject_Frame;
typedef char check_m01_m01_useable_getautograph_useobject_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Getautograph_UseObject_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_GETUSEABLEOBJECT_ARGUMENTS
} M01_M01_Useable_Getautograph_GetUseableObject_Frame;
typedef char check_m01_m01_useable_getautograph_getuseableobject_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Getautograph_GetUseableObject_Frame) == 0x1c) ? 1 : -1];

extern anim M01_M01_Useable_Getautograph_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph;
extern anim M01_M01_Useable_Getautograph_savedAnim_Special_Pull_Paper;
extern anim M01_M01_Useable_Getautograph_savedAnim_Special_Put_Paper;
extern anim M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationRange_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
extern const STATECONTROLLER TerminateState;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_GetUseableObject_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_state1_run_fc;
const STATECONTROLLER M01_M01_Useable_Getautograph_state1;
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_root_run_fc;
const STATECONTROLLER M01_M01_Useable_Getautograph_root;
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_UseObject_fc;
f32 M01_M01_Useable_Getautograph_root_enter(ScriptState *pSS);
f32 M01_M01_Useable_Getautograph_GetUseableObject(ScriptState *pSS);
void M01_M01_Useable_Getautograph_Imports(ScriptState *pSS);
f32 M01_M01_Useable_Getautograph_state1_run(ScriptState *pSS);
f32 M01_M01_Useable_Getautograph_TryReserveUsePoint(ScriptState *pSS);
f32 M01_M01_Useable_Getautograph_root_run(ScriptState *pSS);
void M01_M01_Useable_Getautograph_StaticImports(ScriptState *pSS);
void M01_M01_Useable_Getautograph_Initialize(void);
void M01_M01_Useable_Getautograph_UnpackResources(ScriptState *pSS);
void M01_M01_Useable_Getautograph_UnpackStaticResources(ScriptState *pSS);
f32 M01_M01_Useable_Getautograph_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Useable_Getautograph_functions[] = {
    &M01_M01_Useable_Getautograph_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &M01_M01_Useable_Getautograph_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M01_M01_Useable_Getautograph_UseObject_fc,
};
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_root_enter_fc = { M01_M01_Useable_Getautograph_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_GetUseableObject_fc = { M01_M01_Useable_Getautograph_GetUseableObject, sizeof(M01_M01_Useable_Getautograph_GetUseableObject_Frame), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_state1_run_fc = { M01_M01_Useable_Getautograph_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_TryReserveUsePoint_fc = { M01_M01_Useable_Getautograph_TryReserveUsePoint, sizeof(M01_M01_Useable_Getautograph_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Getautograph_TryReserveUsePoint_Frame, usePoint), 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_root_run_fc = { M01_M01_Useable_Getautograph_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Getautograph_UseObject_fc = { M01_M01_Useable_Getautograph_UseObject, sizeof(M01_M01_Useable_Getautograph_UseObject_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Getautograph_UseObject_Frame, callFlags), 0 };
const STATECONTROLLER M01_M01_Useable_Getautograph_root = { &M01_M01_Useable_Getautograph_root_run_fc, &M01_M01_Useable_Getautograph_root_enter_fc, 0, 0, M01_M01_Useable_Getautograph_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER M01_M01_Useable_Getautograph_state1 = { &M01_M01_Useable_Getautograph_state1_run_fc, 0, 0, 0, M01_M01_Useable_Getautograph_functions, 2, 2, &M01_M01_Useable_Getautograph_root, 0 };
static const SCRIPTIMPORT M01_M01_Useable_Getautograph_properties[] = { { SIT_REF, 1 }, { SIT_FLOAT, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Useable_Getautograph_statics[] = { { SGST_RAW, sizeof(M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph), &M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph }, { SGST_RAW, sizeof(M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph), &M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph }, { SGST_RAW, sizeof(M01_M01_Useable_Getautograph_savedAnim_Special_Pull_Paper), &M01_M01_Useable_Getautograph_savedAnim_Special_Pull_Paper }, { SGST_RAW, sizeof(M01_M01_Useable_Getautograph_savedAnim_Special_Put_Paper), &M01_M01_Useable_Getautograph_savedAnim_Special_Put_Paper }, { SGST_RAW, sizeof(M01_M01_Useable_Getautograph_savedAnim_Movement_Ambient_Stand_Relaxed), &M01_M01_Useable_Getautograph_savedAnim_Movement_Ambient_Stand_Relaxed }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Useable_Getautograph = {
    "M01_M01_Useable_Getautograph",
    sizeof(M01_M01_Useable_Getautograph_Variables),
    0x0,
    &M01_M01_Useable_Getautograph_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M01_M01_Useable_Getautograph_Initialize,
    M01_M01_Useable_Getautograph_statics,
    M01_M01_Useable_Getautograph_Imports,
    M01_M01_Useable_Getautograph_StaticImports,
    M01_M01_Useable_Getautograph_UnpackResources,
    M01_M01_Useable_Getautograph_UnpackStaticResources,
    M01_M01_Useable_Getautograph_properties
};

f32 M01_M01_Useable_Getautograph_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Useable_Getautograph_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag0_1 = 1;
        pScriptVariables->flag0_2 = 0;
        pScriptVariables->flag0_3 = 0;
        pScriptVariables->flag0_4 = 0;
        pScriptVariables->flag0_0 = 0;
        ScriptImports.Item__Setforceunpickablebyhm(pScriptVariables->paperProp, 1);
        ScriptImports.Scene__Makeinactive(pScriptVariables->paperProp);
        if (pScriptVariables->touristSpot == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Useable_Getautograph_GetUseableObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF target;
        volatile REF user;
    } TargetQueryFrame;
    typedef char check_target_query_frame[(sizeof(void *) != 4 || sizeof(TargetQueryFrame) == 0x1C) ? 1 : -1];
    LocalVarEntry *pFrame;
    TargetQueryFrame *frame;
    const M01_M01_Useable_Getautograph_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (TargetQueryFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->user == variables->movieStarActor) {
            frame->target = pSS->m_rThis;
        } else if (frame->user != 0) {
            frame->target = variables->touristSpot;
        } else {
            pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        }
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Useable_Getautograph_Imports(ScriptState *pSS) {
    M01_M01_Useable_Getautograph_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->movieStarActor, sizeof(pScriptVariables->movieStarActor));
    SF.Input(&pScriptVariables->touristWaitTimeout, sizeof(pScriptVariables->touristWaitTimeout));
    SF.Input(&pScriptVariables->touristSpot, sizeof(pScriptVariables->touristSpot));
    SF.Input(&pScriptVariables->paperProp, sizeof(pScriptVariables->paperProp));
}

f32 M01_M01_Useable_Getautograph_state1_run(ScriptState *pSS) {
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

f32 M01_M01_Useable_Getautograph_TryReserveUsePoint(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s8 accepted;
        volatile REF user;
        volatile REF usePoint;
    } ClaimAutographFrame;
    typedef char check_claim_autograph_frame[(sizeof(void *) != 4 || sizeof(ClaimAutographFrame) == 0x20) ? 1 : -1];
    enum { AutographInUse = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ClaimAutographFrame *frame = (ClaimAutographFrame *)pFrame;
    M01_M01_Useable_Getautograph_Variables *variables = pSS->m_pScriptVariables;
    ScriptState *user;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        if (variables->movieStarActor == user->m_rThis) {
            frame->accepted = 1;
            break;
        }
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        if (user->m_rThis == 0 || (variables->flags & AutographInUse)) {
            goto unavailable;
        }
        variables->flags |= AutographInUse;
        frame->usePoint = pSS->m_rThis;
        frame->accepted = 1;
        break;
unavailable:
        frame->accepted = 0;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Useable_Getautograph_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Useable_Getautograph_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Useable_Getautograph_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M01_M01_Useable_Getautograph_StaticImports(ScriptState *pSS) {
}

void M01_M01_Useable_Getautograph_Initialize(void) {
    M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph = 0;
    M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph = 0;
    M01_M01_Useable_Getautograph_savedAnim_Special_Pull_Paper = 0;
    M01_M01_Useable_Getautograph_savedAnim_Special_Put_Paper = 0;
    M01_M01_Useable_Getautograph_savedAnim_Movement_Ambient_Stand_Relaxed = 0;
}

void M01_M01_Useable_Getautograph_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Useable_Getautograph_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayIdleAnimationRange_Frame Alllevels_Basefunc_PlayIdleAnimationRange;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Perceptionconverter_SetMinInterestLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M01_M01_Useable_Getautograph_UseObject_Children;

f32 M01_M01_Useable_Getautograph_UseObject(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord autographFlags;
        f32 touristWaitTimeout;
        REF movieStarActor;
        REF paperProp;
        REF touristActor;
        REF touristSpot;
    } GetAutographVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile REF userScript;
        FlagBits8 handFlags;
        FlagBits8 turnFlags;
        u8 pad1A[2];
        s32 touristPutDownFrame;
        s32 touristPickupFrame;
        s32 starLeftHandFrame;
        s32 starEndFrame;
        f32 starWaitUntil;
        f32 touristWaitUntil;
        REF paperOwnerScript;
        REF lockedUserScript;
        REF touristScript;
        REF movieStarScript;
        REF selfUsepoint;
    } GetAutographFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } ModeArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 quickTurn;
        u8 pad16[2];
        f32 tolerance;
        REF target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        union {
            FlagBits8 bits;
            u8 raw;
        } result;
        u8 pad15[3];
        REF actor;
        REF item;
    } HandPropArguments;
    typedef char check_uga_f6_layout[(sizeof(void *) != 4 || (sizeof(GetAutographVariables) == 0x18 && sizeof(GetAutographFrame) == 0x48 && sizeof(TurnArguments) == 0x20 && sizeof(PlayAnimArguments) == 0x1C && sizeof(HandPropArguments) == 0x20)) ? 1 : -1];
    enum {
        BaseCallFrameSize = sizeof(M01_M01_Useable_Getautograph_UseObject_Children),
        SlotTurnToObject = 0xC8,
        ExitIndex = 41,
        PlayOnce = 1,
        LoopAnimation = 5,
        InAlienFlag = 0x400,
        DefaultHandFrame = 0x50,
        DefaultStarEndFrame = 0x143,
        DefaultTouristPickupFrame = 0x13E
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    GetAutographVariables *vars = (GetAutographVariables *)pSS->m_pScriptVariables;
    GetAutographFrame *frame = (GetAutographFrame *)pFrame;
    volatile GetAutographFrame *vframe = frame;
    struct {
        ScriptState *primary;
        ScriptState *secondary;
    } scripts;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->userScript != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        if (frame->userScript != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = ExitIndex;
    case 1: {
        scripts.primary = SF.GetAlienScriptState(frame->userScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Item__Getrhanditem(scripts.primary->m_rThis) != 0 ||
            ScriptImports.Item__Getlhanditem(scripts.primary->m_rThis) != 0) {
            break;
        }
        if (ScriptImports.Item__Getowner(vars->paperProp) != 0) {
            ScriptImports.Item__Setowner(0, vars->paperProp);
            ScriptImports.Scene__Makeinactive(vars->paperProp);
        }
        scripts.primary = SF.GetAlienScriptState(frame->userScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        if (scripts.primary->m_rThis == vars->movieStarActor) {
            if ((s16)M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph == 0) {
                scripts.primary = SF.GetAlienScriptState(frame->userScript);
                if (scripts.primary == NULL) {
                    return SC_TERMINATE;
                }
                M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph = ScriptImports.Zlink__Getanim(scripts.primary->m_rThis, "/_Special/WriteAutograph");
            }
            vframe->selfUsepoint = pSS->m_rThis;
            ScriptImports.Zusepoint__Changeprobability(vframe->selfUsepoint, 3.0f);
        } else if ((s16)M01_M01_Useable_Getautograph_savedAnim_Special_Pull_Paper == 0 || (s16)M01_M01_Useable_Getautograph_savedAnim_Special_Put_Paper == 0) {
            scripts.primary = SF.GetAlienScriptState(frame->userScript);
            if (scripts.primary == NULL) {
                return SC_TERMINATE;
            }
            M01_M01_Useable_Getautograph_savedAnim_Special_Pull_Paper = ScriptImports.Zlink__Getanim(scripts.primary->m_rThis, "/_Special/Pull_Paper");
            M01_M01_Useable_Getautograph_savedAnim_Special_Put_Paper = ScriptImports.Zlink__Getanim(scripts.primary->m_rThis, "/_Special/Put_Paper");
            M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph = ScriptImports.Zlink__Getanim(scripts.primary->m_rThis, "/_Special/Ask_Autograph");
        }
        if ((s16)M01_M01_Useable_Getautograph_savedAnim_Movement_Ambient_Stand_Relaxed == 0) {
            scripts.primary = SF.GetAlienScriptState(frame->userScript);
            if (scripts.primary == NULL) {
                return SC_TERMINATE;
            }
            M01_M01_Useable_Getautograph_savedAnim_Movement_Ambient_Stand_Relaxed = ScriptImports.Zlink__Getanim(scripts.primary->m_rThis, "/Movement/Ambient/Stand_Relaxed");
        }
        ((volatile ModeArguments *)pFrame->m_pNextVariables)->mode = 2;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
    }
    case 2: {
        vframe->lockedUserScript = frame->userScript;
        pSS->m_Flags &= (u16)~SC_DEFER_ASYNC_CALLS;
        scripts.primary = SF.GetAlienScriptState(vframe->lockedUserScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zactor__Lockmovement(scripts.primary->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(scripts.primary->m_rThis, 2.0f);
        scripts.secondary = SF.GetAlienScriptState(frame->userScript);
        if (scripts.secondary == NULL) {
            return SC_TERMINATE;
        }
        if (scripts.secondary->m_rThis == vars->movieStarActor) {
            const FUNCTIONCONTROLLER *turnFn;
            volatile TurnArguments *turn;
            vars->autographFlags.bits.b3 = 1;
            turnFn = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject);
            if (frame->userScript != 0) {
                u16 need = turnFn->m_lInputSize;
                if (pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
            turn->target = pSS->m_rThis;
            turn->quickTurn.b0 = 0;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 3, turnFn);
        }
        scripts.primary = SF.GetAlienScriptState(frame->userScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        if (scripts.primary->m_rThis != 0) {
            const FUNCTIONCONTROLLER *turnFn = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject);
            volatile TurnArguments *turn;
            if (frame->userScript != 0) {
                u16 need = turnFn->m_lInputSize;
                if (pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
            turn->target = vars->touristSpot;
            turn->quickTurn.b0 = 0;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 28, turnFn);
        }
    case 40:
exit_cleanup:
        if (__ob_rt_check_timeout(pSS, ExitIndex)) {
            return 0.0f;
        }
    case ExitIndex: {
        vframe->lockedUserScript = frame->userScript;
        pSS->m_Flags |= (u16)(SC_DEFER_ASYNC_CALLS | InAlienFlag);
        scripts.primary = SF.GetAlienScriptState(vframe->lockedUserScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zactor__Unlockmovement(scripts.primary->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(scripts.primary->m_rThis, 1.0f);
        vframe->paperOwnerScript = SF.FindScriptStateByRef(ScriptImports.Item__Getowner(vars->paperProp), "alllevels.human");
        if (vframe->paperOwnerScript != 0) {
            scripts.primary = SF.GetAlienScriptState(vframe->paperOwnerScript);
            if (scripts.primary == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Removeitemfrominventory(scripts.primary->m_rThis, vars->paperProp);
            ScriptImports.Scene__Makeinactive(vars->paperProp);
        }
        scripts.primary = SF.GetAlienScriptState(frame->userScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        if (scripts.primary->m_rThis == vars->movieStarActor) {
            vars->autographFlags.bits.b3 = 0;
            ScriptImports.Zusepoint__Changeprobability(vframe->selfUsepoint, 0.1f);
        } else {
            scripts.primary = SF.GetAlienScriptState(frame->userScript);
            if (scripts.primary == NULL) {
                return SC_TERMINATE;
            }
            if (scripts.primary->m_rThis != 0) {
                vars->autographFlags.bits.b4 = 0;
                vars->autographFlags.bits.b2 = 0;
            }
        }
        ((volatile ModeArguments *)pFrame->m_pNextVariables)->mode = 0;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 42, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
    }
    }
    case 3: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        vframe->turnFlags.b1 = ((const TurnArguments *)animArgs)->result.b0;
        animArgs->clip = M01_M01_Useable_Getautograph_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = LoopAnimation;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
    }
    case 4:
        vframe->starWaitUntil = ScriptImports.Engine__Gettime() + 40.0f;
    case 5:
    case 6:
    case 8:
        if (!vars->autographFlags.bits.b4 && !(vframe->starWaitUntil <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            pFrame->m_lFunctionIndex = 8;
            return 0.4f;
        }
    case 9:
        if (ScriptImports.Engine__Gettime() < vframe->starWaitUntil) {
            const char *humanClass = "alllevels.human";
            const FUNCTIONCONTROLLER *turnFn;
            volatile TurnArguments *turn;
            vars->autographFlags.bits.b0 = 1;
            vframe->touristScript = SF.FindScriptStateByRef(vars->touristActor, humanClass);
            vframe->movieStarScript = SF.FindScriptStateByRef(vars->movieStarActor, humanClass);
            turnFn = SF.GetAlienVirtualTableEntry(vframe->movieStarScript, SlotTurnToObject);
            if (vframe->movieStarScript != 0) {
                u16 need = turnFn->m_lInputSize;
                if (pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
            turn->target = pSS->m_rThis;
            turn->quickTurn.b0 = 0;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            return __ob_rt_alien_call(pSS, vframe->movieStarScript, pFrame, 10, turnFn);
        }
        goto exit_cleanup;
    case 10: {
        const FUNCTIONCONTROLLER *turnFn;
        volatile TurnArguments *turn;
        vframe->handFlags.b0 = ((const TurnArguments *)pFrame->m_pNextVariables)->result.b0;
        turnFn = SF.GetAlienVirtualTableEntry(vframe->touristScript, SlotTurnToObject);
        if (vframe->touristScript != 0) {
            u16 need = turnFn->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < need) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
            }
        }
        turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = vars->touristSpot;
        turn->quickTurn.b0 = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 11, turnFn);
    }
    case 11: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        vframe->handFlags.b1 = ((const TurnArguments *)animArgs)->result.b0;
        animArgs->clip = M01_M01_Useable_Getautograph_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = LoopAnimation;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 12, &Alllevels_Basefunc_StartAnimationSegment_fc);
    }
    case 12: {
        volatile HandPropArguments *hand;
        ScriptImports.Scene__Makeactive(vars->paperProp);
        scripts.primary = SF.GetAlienScriptState(vframe->movieStarScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        vframe->starLeftHandFrame = ScriptImports.Zlink__Getmetakeyframenr(scripts.primary->m_rThis, M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph, eMeta_LEFT_HAND);
        vframe->starEndFrame = ScriptImports.Zlink__Getmetakeyframenr(scripts.primary->m_rThis, M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph, eMeta_END);
        if (vframe->starLeftHandFrame == -1) {
            vframe->starLeftHandFrame = DefaultHandFrame;
        }
        if (vframe->starEndFrame == -1) {
            vframe->starLeftHandFrame = DefaultStarEndFrame;
        }
        scripts.primary = SF.GetAlienScriptState(vframe->touristScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        vframe->touristPutDownFrame = ScriptImports.Zlink__Getmetakeyframenr(scripts.primary->m_rThis, M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph, eMeta_PUT_DOWN);
        vframe->touristPickupFrame = ScriptImports.Zlink__Getmetakeyframenr(scripts.primary->m_rThis, M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph, eMeta_PICKUP);
        if (vframe->touristPutDownFrame == -1) {
            vframe->touristPutDownFrame = DefaultHandFrame;
        }
        if (vframe->touristPickupFrame == -1) {
            vframe->touristPickupFrame = DefaultTouristPickupFrame;
        }
        scripts.primary = SF.GetAlienScriptState(vframe->touristScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        hand = (volatile HandPropArguments *)pFrame->m_pNextVariables;
        hand->actor = scripts.primary->m_rThis;
        hand->item = vars->paperProp;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 13, &Alllevels_Human_AttachItemToLeftHand_fc);
    }
    case 13: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        vframe->handFlags.b2 = ((const HandPropArguments *)animArgs)->result.bits.b0;
        animArgs->clip = M01_M01_Useable_Getautograph_savedAnim_Special_Pull_Paper;
        animArgs->mode = PlayOnce;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 14, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
    }
    case 14: {
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph;
        seg->mode = PlayOnce;
        seg->from = 0.0f;
        seg->to = (f32)vframe->touristPutDownFrame;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 15, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
    }
    case 15: {
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph;
        seg->mode = PlayOnce;
        seg->from = 0.0f;
        seg->to = (f32)vframe->starLeftHandFrame;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, vframe->movieStarScript, pFrame, 16, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
    }
    case 16: {
        volatile HandPropArguments *hand;
        scripts.primary = SF.GetAlienScriptState(vframe->touristScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        hand = (volatile HandPropArguments *)pFrame->m_pNextVariables;
        hand->actor = scripts.primary->m_rThis;
        hand->item = vars->paperProp;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 17, &Alllevels_Human_DetachItemFromLeftHand_fc);
    }
    case 17: {
        volatile HandPropArguments *hand;
        vframe->handFlags.b3 = ((const HandPropArguments *)pFrame->m_pNextVariables)->result.bits.b0;
        scripts.primary = SF.GetAlienScriptState(vframe->movieStarScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        hand = (volatile HandPropArguments *)pFrame->m_pNextVariables;
        hand->actor = scripts.primary->m_rThis;
        hand->item = vars->paperProp;
        return __ob_rt_alien_call(pSS, vframe->movieStarScript, pFrame, 18, &Alllevels_Human_AttachItemToLeftHand_fc);
    }
    case 18: {
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        vframe->handFlags.b4 = ((const HandPropArguments *)seg)->result.bits.b0;
        seg->clip = M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->touristPutDownFrame;
        seg->to = (f32)vframe->touristPickupFrame;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 19, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
    }
    case 19: {
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->starLeftHandFrame;
        seg->to = (f32)vframe->starEndFrame;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, vframe->movieStarScript, pFrame, 20, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
    }
    case 20: {
        volatile HandPropArguments *hand;
        scripts.primary = SF.GetAlienScriptState(vframe->movieStarScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        hand = (volatile HandPropArguments *)pFrame->m_pNextVariables;
        hand->actor = scripts.primary->m_rThis;
        hand->item = vars->paperProp;
        return __ob_rt_alien_call(pSS, vframe->movieStarScript, pFrame, 21, &Alllevels_Human_DetachItemFromLeftHand_fc);
    }
    case 21: {
        volatile HandPropArguments *hand;
        vframe->handFlags.b5 = ((const HandPropArguments *)pFrame->m_pNextVariables)->result.bits.b0;
        scripts.primary = SF.GetAlienScriptState(vframe->touristScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        hand = (volatile HandPropArguments *)pFrame->m_pNextVariables;
        hand->actor = scripts.primary->m_rThis;
        hand->item = vars->paperProp;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 22, &Alllevels_Human_AttachItemToLeftHand_fc);
    }
    case 22: {
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        vframe->handFlags.b6 = ((const HandPropArguments *)seg)->result.bits.b0;
        seg->clip = M01_M01_Useable_Getautograph_savedAnim_Special_Ask_Autograph;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->starEndFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 23, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
    }
    case 23: {
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = M01_M01_Useable_Getautograph_savedAnim_Special_WriteAutograph;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->starEndFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, vframe->movieStarScript, pFrame, 24, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
    }
    case 24: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = M01_M01_Useable_Getautograph_savedAnim_Special_Put_Paper;
        animArgs->mode = PlayOnce;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 25, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    }
    case 25: {
        volatile HandPropArguments *hand;
        scripts.primary = SF.GetAlienScriptState(vframe->touristScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        hand = (volatile HandPropArguments *)pFrame->m_pNextVariables;
        hand->actor = scripts.primary->m_rThis;
        hand->item = vars->paperProp;
        return __ob_rt_alien_call(pSS, vframe->touristScript, pFrame, 26, &Alllevels_Human_DetachItemFromLeftHand_fc);
    }
    case 26:
        vframe->handFlags.b7 = ((const HandPropArguments *)pFrame->m_pNextVariables)->result.raw;
        ScriptImports.Scene__Makeinactive(vars->paperProp);
        pFrame->m_lFunctionIndex = 27;
        return 1.0f;
    case 27:
        vars->autographFlags.bits.b0 = 0;
        goto exit_cleanup;
    case 28: {
        volatile PlayAnimArguments *animArgs;
        vframe->turnFlags.b0 = ((const TurnArguments *)pFrame->m_pNextVariables)->result.b0;
        vars->autographFlags.bits.b4 = 1;
        scripts.primary = SF.GetAlienScriptState(frame->userScript);
        if (scripts.primary == NULL) {
            return SC_TERMINATE;
        }
        vars->touristActor = scripts.primary->m_rThis;
        animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = M01_M01_Useable_Getautograph_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = LoopAnimation;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 29, &Alllevels_Basefunc_StartAnimationSegment_fc);
    }
    case 29:
        vframe->touristWaitUntil = ScriptImports.Engine__Gettime() + vars->touristWaitTimeout;
    case 30:
    case 31:
    case 33:
        if (!vars->autographFlags.bits.b3 && !(vframe->touristWaitUntil <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 32)) {
                return 0.0f;
            }
        case 32:
            pFrame->m_lFunctionIndex = 33;
            return 0.4f;
        }
    case 34:
        if (ScriptImports.Engine__Gettime() < vframe->touristWaitUntil) {
            pFrame->m_lFunctionIndex = 35;
            return 2.0f;
        }
    case 35:
    case 36:
    case 37:
    case 39:
        if (vars->autographFlags.bits.b0) {
            if (__ob_rt_check_timeout(pSS, 38)) {
                return 0.0f;
            }
        case 38:
            pFrame->m_lFunctionIndex = 39;
            return 0.4f;
        }
        goto exit_cleanup;
    case 42:
        pSS->m_Flags &= (u16)~InAlienFlag;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
