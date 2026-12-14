#include "openblood/decompiled.h"
#include "Alllevels/Human.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Basefunc.h"

enum {
    AlienCopyActorToReferenceOffset = 0xC8
};

#define M12_USEABLE_TOURISTWATCHART_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 stateFlags; \
        struct { \
            u8 flag0_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 importedFloat4;

typedef struct {
    M12_USEABLE_TOURISTWATCHART_VARIABLES
} M12_Useable_Touristwatchart_Variables;
typedef char check_m12_useable_touristwatchart_variables[(sizeof(void *) != 4 || sizeof(M12_Useable_Touristwatchart_Variables) == 0x8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} M12_Useable_Touristwatchart_TryReserveUsePoint_Frame;
typedef char check_m12_useable_touristwatchart_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Touristwatchart_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 turnResult;
    u8 unknown19[3];
    u32 m_rThis;
} M12_Useable_Touristwatchart_UseObject_Frame;
typedef char check_m12_useable_touristwatchart_useobject_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Touristwatchart_UseObject_Frame) == 0x20) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_root_enter_fc;
const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_IdleState_run_fc;
const STATECONTROLLER M12_Useable_Touristwatchart_IdleState;
const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_root_run_fc;
const STATECONTROLLER M12_Useable_Touristwatchart_root;
const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_UseObject_fc;
f32 M12_Useable_Touristwatchart_root_enter(ScriptState *pSS);
void M12_Useable_Touristwatchart_Imports(ScriptState *pSS);
f32 M12_Useable_Touristwatchart_IdleState_run(ScriptState *pSS);
f32 M12_Useable_Touristwatchart_TryReserveUsePoint(ScriptState *pSS);
f32 M12_Useable_Touristwatchart_root_run(ScriptState *pSS);
void M12_Useable_Touristwatchart_StaticImports(ScriptState *pSS);
void M12_Useable_Touristwatchart_Initialize(void);
void M12_Useable_Touristwatchart_UnpackResources(ScriptState *pSS);
void M12_Useable_Touristwatchart_UnpackStaticResources(ScriptState *pSS);
f32 M12_Useable_Touristwatchart_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_Useable_Touristwatchart_functions[] = {
    &M12_Useable_Touristwatchart_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M12_Useable_Touristwatchart_UseObject_fc,
};
const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_root_enter_fc = { M12_Useable_Touristwatchart_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_IdleState_run_fc = { M12_Useable_Touristwatchart_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_TryReserveUsePoint_fc = { M12_Useable_Touristwatchart_TryReserveUsePoint, sizeof(M12_Useable_Touristwatchart_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M12_Useable_Touristwatchart_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_root_run_fc = { M12_Useable_Touristwatchart_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Touristwatchart_UseObject_fc = { M12_Useable_Touristwatchart_UseObject, sizeof(M12_Useable_Touristwatchart_UseObject_Frame), SC_LOCALS_SIZE(M12_Useable_Touristwatchart_UseObject_Frame, turnResult), 0 };
const STATECONTROLLER M12_Useable_Touristwatchart_root = { &M12_Useable_Touristwatchart_root_run_fc, &M12_Useable_Touristwatchart_root_enter_fc, 0, 0, M12_Useable_Touristwatchart_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER M12_Useable_Touristwatchart_IdleState = { &M12_Useable_Touristwatchart_IdleState_run_fc, 0, 0, 0, M12_Useable_Touristwatchart_functions, 2, 2, &M12_Useable_Touristwatchart_root, 0 };
static const SCRIPTIMPORT M12_Useable_Touristwatchart_properties[] = { { SIT_FLOAT, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_Useable_Touristwatchart_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_Useable_Touristwatchart = {
    "M12_Useable_Touristwatchart",
    sizeof(M12_Useable_Touristwatchart_Variables),
    0x0,
    &M12_Useable_Touristwatchart_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M12_Useable_Touristwatchart_Initialize,
    M12_Useable_Touristwatchart_statics,
    M12_Useable_Touristwatchart_Imports,
    M12_Useable_Touristwatchart_StaticImports,
    M12_Useable_Touristwatchart_UnpackResources,
    M12_Useable_Touristwatchart_UnpackStaticResources,
    M12_Useable_Touristwatchart_properties
};

f32 M12_Useable_Touristwatchart_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_Useable_Touristwatchart_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag0_0 = 0;
    }
    return __ob_rt_return(pSS);
}

void M12_Useable_Touristwatchart_Imports(ScriptState *pSS) {
    M12_Useable_Touristwatchart_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->importedFloat4, sizeof(pScriptVariables->importedFloat4));
}

f32 M12_Useable_Touristwatchart_IdleState_run(ScriptState *pSS) {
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

f32 M12_Useable_Touristwatchart_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_Useable_Touristwatchart_TryReserveUsePoint_Frame *frame;
    const volatile M12_Useable_Touristwatchart_TryReserveUsePoint_Frame *vframe;
    s32 flags;
    M12_Useable_Touristwatchart_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_Useable_Touristwatchart_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile M12_Useable_Touristwatchart_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flags = pScriptVariables->stateFlags;
        if (flags & 1) {
            frame->result = 0;
            break;
        }
        pScriptVariables->stateFlags = flags | 1;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M12_Useable_Touristwatchart_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_Useable_Touristwatchart_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_Useable_Touristwatchart_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_Useable_Touristwatchart_StaticImports(ScriptState *pSS) {
}

void M12_Useable_Touristwatchart_Initialize(void) {
}

void M12_Useable_Touristwatchart_UnpackResources(ScriptState *pSS) {
}

void M12_Useable_Touristwatchart_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_Useable_Touristwatchart_UseObject(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *alienFunction;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    Alllevels_Human_CopyActorToReference_Frame *next2;
    LocalVarEntry *pFrame;
    M12_Useable_Touristwatchart_UseObject_Frame *frame;
    volatile M12_Useable_Touristwatchart_UseObject_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    f32 result;
    u16 inputSize;
    u16 alienInputSize;
    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
    M12_Useable_Touristwatchart_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_Useable_Touristwatchart_UseObject_Frame *)pFrame;
    vframe = (volatile M12_Useable_Touristwatchart_UseObject_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (vframe->actor != 0) {
            alienInputSize = SF.GetAlienVirtualTableEntry(vframe->actor, AlienCopyActorToReferenceOffset)->m_lInputSize;
            if (frameSize < alienInputSize) {
                frameSize = alienInputSize;
            }
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        alienFunction = SF.GetAlienVirtualTableEntry(vframe->actor, AlienCopyActorToReferenceOffset);
        if (vframe->actor != 0) {
            inputSize = alienFunction->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
                next2 = (Alllevels_Human_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
                ((volatile Alllevels_Human_CopyActorToReference_Frame *)next2)->target = pSS->m_rThis;
                ((volatile Alllevels_Human_CopyActorToReference_Frame *)next2)->quickTurnByte = ((volatile Alllevels_Human_CopyActorToReference_Frame *)next2)->quickTurnByte & 0xFE;
                ((volatile Alllevels_Human_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
                return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 2, alienFunction);
            }
        }
        next2 = (Alllevels_Human_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Human_CopyActorToReference_Frame *)next2)->target = pSS->m_rThis;
        ((volatile Alllevels_Human_CopyActorToReference_Frame *)next2)->quickTurnByte = ((volatile Alllevels_Human_CopyActorToReference_Frame *)next2)->quickTurnByte & 0xFE;
        ((volatile Alllevels_Human_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 2, alienFunction);
    case 2:
        vframe->turnResult = (frame->turnResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        alien = SF.GetAlienScriptState(vframe->actor);
        result = SC_TERMINATE;
        if (alien == NULL) {
            return result;
        }
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile s16 *)&next->clip = ScriptImports.Zlink__Getanim(alien->m_rThis, "/_Special/Examine_Close");
        *(volatile s32 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    case 3:
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return result;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pScriptVariables->flag0_0 = 0;
        vframe->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
