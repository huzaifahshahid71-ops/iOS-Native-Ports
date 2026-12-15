#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"

#define M04_USE_WAITFORFORMATION_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u8 waitFlags; \
        struct { \
            u8 reserved : 1; \
            u8 : 7; \
        }; \
    };

typedef struct {
    M04_USE_WAITFORFORMATION_VARIABLES
} M04_Use_Waitforformation_Variables;
typedef char check_m04_use_waitforformation_variables[(sizeof(void *) != 4 || sizeof(M04_Use_Waitforformation_Variables) == 0x1) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    REF usePoint;
} M04_Use_Waitforformation_TryReserveUsePoint_Frame;
typedef char check_m04_use_waitforformation_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M04_Use_Waitforformation_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u32 m_rThis;
} M04_Use_Waitforformation_UseObject_Frame;
typedef char check_m04_use_waitforformation_useobject_frame[(sizeof(void *) != 4 || sizeof(M04_Use_Waitforformation_UseObject_Frame) == 0x1c) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_IdleState;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M04_Use_Waitforformation_root_enter_fc;
const FUNCTIONCONTROLLER M04_Use_Waitforformation_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M04_Use_Waitforformation_root_run_fc;
const STATECONTROLLER M04_Use_Waitforformation_root;
const FUNCTIONCONTROLLER M04_Use_Waitforformation_UseObject_fc;
f32 M04_Use_Waitforformation_root_enter(ScriptState *pSS);
void M04_Use_Waitforformation_Imports(ScriptState *pSS);
f32 M04_Use_Waitforformation_TryReserveUsePoint(ScriptState *pSS);
f32 M04_Use_Waitforformation_root_run(ScriptState *pSS);
void M04_Use_Waitforformation_StaticImports(ScriptState *pSS);
void M04_Use_Waitforformation_Initialize(void);
void M04_Use_Waitforformation_UnpackResources(ScriptState *pSS);
void M04_Use_Waitforformation_UnpackStaticResources(ScriptState *pSS);
f32 M04_Use_Waitforformation_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_Use_Waitforformation_functions[] = {
    &M04_Use_Waitforformation_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M04_Use_Waitforformation_UseObject_fc,
};
const FUNCTIONCONTROLLER M04_Use_Waitforformation_root_enter_fc = { M04_Use_Waitforformation_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_Use_Waitforformation_TryReserveUsePoint_fc = { M04_Use_Waitforformation_TryReserveUsePoint, sizeof(M04_Use_Waitforformation_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M04_Use_Waitforformation_TryReserveUsePoint_Frame, usePoint), 0 };
const FUNCTIONCONTROLLER M04_Use_Waitforformation_root_run_fc = { M04_Use_Waitforformation_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_Use_Waitforformation_UseObject_fc = { M04_Use_Waitforformation_UseObject, sizeof(M04_Use_Waitforformation_UseObject_Frame), SC_LOCALS_SIZE(M04_Use_Waitforformation_UseObject_Frame, m_rThis), 0 };
const STATECONTROLLER M04_Use_Waitforformation_root = { &M04_Use_Waitforformation_root_run_fc, &M04_Use_Waitforformation_root_enter_fc, 0, 0, M04_Use_Waitforformation_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
static const SAVEGAMESTATICS M04_Use_Waitforformation_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_Use_Waitforformation = {
    "M04_Use_Waitforformation",
    sizeof(M04_Use_Waitforformation_Variables),
    0x0,
    &M04_Use_Waitforformation_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M04_Use_Waitforformation_Initialize,
    M04_Use_Waitforformation_statics,
    M04_Use_Waitforformation_Imports,
    M04_Use_Waitforformation_StaticImports,
    M04_Use_Waitforformation_UnpackResources,
    M04_Use_Waitforformation_UnpackStaticResources,
    0
};

f32 M04_Use_Waitforformation_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_Use_Waitforformation_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->waitFlags &= 0xFE;
    }
    return __ob_rt_return(pSS);
}

void M04_Use_Waitforformation_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Object_Imports(pSS);
}

f32 M04_Use_Waitforformation_TryReserveUsePoint(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reserved;
        REF user;
        volatile REF usePoint;
    } ReserveFrame;
    typedef char check_reserve_frame[(sizeof(void *) != 4 || sizeof(ReserveFrame) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame;
    ReserveFrame *frame;
    M04_Use_Waitforformation_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (ReserveFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->reserved) {
            frame->reserved = 0;
        } else {
            variables->reserved = 1;
            frame->usePoint = pSS->m_rThis;
            ScriptImports.Zusepoint__Lock(frame->usePoint);
            frame->reserved = 1;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M04_Use_Waitforformation_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_Use_Waitforformation_root_enter_fc);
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

void M04_Use_Waitforformation_StaticImports(ScriptState *pSS) {
}

void M04_Use_Waitforformation_Initialize(void) {
}

void M04_Use_Waitforformation_UnpackResources(ScriptState *pSS) {
}

void M04_Use_Waitforformation_UnpackStaticResources(ScriptState *pSS) {
}

f32 M04_Use_Waitforformation_UseObject(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_Use_Waitforformation_UseObject_Frame *frame;
    const volatile M04_Use_Waitforformation_UseObject_Frame *vframe;
    M04_Use_Waitforformation_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_Use_Waitforformation_UseObject_Frame *)pFrame;
    vframe = (const volatile M04_Use_Waitforformation_UseObject_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = 2;
    case 1:
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pScriptVariables->waitFlags &= 0xFE;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->m_rThis);
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}
