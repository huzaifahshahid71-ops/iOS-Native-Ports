#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Human.h"
#include "Alllevels/Civilian.h"

enum {
    AlienCopyActorToReferenceOffset = 0xC8
};

#define M08_M08_USEABLE_RANDOMTALK_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 talkFlags; \
        struct { \
            u8 flag0_0 : 1; \
            u8 flag0_1 : 1; \
            u8 flag0_2 : 1; \
            u8 touristConversationStarted : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 duration; \
    REF actor1; \
    REF actor2; \
    const char *unknown10; \
    const char *unknown14; \
    const char *unknown18; \
    REF talkMarker;

typedef struct {
    M08_M08_USEABLE_RANDOMTALK_VARIABLES
} M08_M08_Useable_Randomtalk_Variables;
typedef char check_m08_m08_useable_randomtalk_variables[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Randomtalk_Variables) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    union {
        u32 extraFlags;
        struct {
            u8 flag1C_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF usePoint;
} M08_M08_Useable_Randomtalk_TryReserveUsePoint_Frame;
typedef char check_m08_m08_useable_randomtalk_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Randomtalk_TryReserveUsePoint_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 endTime;
    u8 unknown20[4];
    REF usePoint;
} M08_M08_Useable_Randomtalk_UseObject_Frame;
typedef char check_m08_m08_useable_randomtalk_useobject_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Randomtalk_UseObject_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[48];
} M08_M08_Useable_Randomtalk_F4_Frame;
typedef char check_m08_m08_useable_randomtalk_f4_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Randomtalk_F4_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_GETUSEABLEOBJECT_ARGUMENTS
} M08_M08_Useable_Randomtalk_GetUseableObject_Frame;
typedef char check_m08_m08_useable_randomtalk_getuseableobject_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Randomtalk_GetUseableObject_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        REF callerSS;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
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
            u8 : 1;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 femaleCount;
    f32 roll;
    REF tmpActor;
    REF tmpSS;
    REF actor1SS;
    REF actor2SS;
} M08_M08_Useable_Randomtalk_StartTouristConversation_Frame;
typedef char check_m08_m08_useable_randomtalk_starttouristconversation_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Useable_Randomtalk_StartTouristConversation_Frame) == 0x34) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Human_StartDialogue_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayStandAnimationByTension_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
extern const STATECONTROLLER TerminateState;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_root_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_GetUseableObject_fc;
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_IdleState_run_fc;
const STATECONTROLLER M08_M08_Useable_Randomtalk_IdleState;
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_root_run_fc;
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_F4_fc;
const STATECONTROLLER M08_M08_Useable_Randomtalk_root;
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_StartTouristConversation_fc;
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_UseObject_fc;
f32 M08_M08_Useable_Randomtalk_root_enter(ScriptState *pSS);
f32 M08_M08_Useable_Randomtalk_GetUseableObject(ScriptState *pSS);
void M08_M08_Useable_Randomtalk_Imports(ScriptState *pSS);
f32 M08_M08_Useable_Randomtalk_IdleState_run(ScriptState *pSS);
f32 M08_M08_Useable_Randomtalk_TryReserveUsePoint(ScriptState *pSS);
f32 M08_M08_Useable_Randomtalk_root_run(ScriptState *pSS);
f32 M08_M08_Useable_Randomtalk_F4(ScriptState *pSS);
void M08_M08_Useable_Randomtalk_StaticImports(ScriptState *pSS);
void M08_M08_Useable_Randomtalk_Initialize(void);
f32 M08_M08_Useable_Randomtalk_StartTouristConversation(ScriptState *pSS);
void M08_M08_Useable_Randomtalk_UnpackResources(ScriptState *pSS);
void M08_M08_Useable_Randomtalk_UnpackStaticResources(ScriptState *pSS);
f32 M08_M08_Useable_Randomtalk_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_M08_Useable_Randomtalk_functions[] = {
    &M08_M08_Useable_Randomtalk_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &M08_M08_Useable_Randomtalk_GetUseableObject_fc,
    &M08_M08_Useable_Randomtalk_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M08_M08_Useable_Randomtalk_UseObject_fc,
    &M08_M08_Useable_Randomtalk_StartTouristConversation_fc,
};
enum {
    VSlot_StartTouristConversation = 7
};
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_root_enter_fc = { M08_M08_Useable_Randomtalk_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_GetUseableObject_fc = { M08_M08_Useable_Randomtalk_GetUseableObject, sizeof(M08_M08_Useable_Randomtalk_GetUseableObject_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_IdleState_run_fc = { M08_M08_Useable_Randomtalk_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_TryReserveUsePoint_fc = { M08_M08_Useable_Randomtalk_TryReserveUsePoint, sizeof(M08_M08_Useable_Randomtalk_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M08_M08_Useable_Randomtalk_TryReserveUsePoint_Frame, extraFlags), 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_root_run_fc = { M08_M08_Useable_Randomtalk_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_F4_fc = { M08_M08_Useable_Randomtalk_F4, sizeof(M08_M08_Useable_Randomtalk_F4_Frame), SC_LOCALS_SIZE(M08_M08_Useable_Randomtalk_F4_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_StartTouristConversation_fc = { M08_M08_Useable_Randomtalk_StartTouristConversation, sizeof(M08_M08_Useable_Randomtalk_StartTouristConversation_Frame), SC_LOCALS_SIZE(M08_M08_Useable_Randomtalk_StartTouristConversation_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M08_M08_Useable_Randomtalk_UseObject_fc = { M08_M08_Useable_Randomtalk_UseObject, sizeof(M08_M08_Useable_Randomtalk_UseObject_Frame), SC_LOCALS_SIZE(M08_M08_Useable_Randomtalk_UseObject_Frame, callFlags), 0 };
static unsigned short M08_M08_Useable_Randomtalk_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M08_M08_Useable_Randomtalk_Variables, unknown10), SC_MEMBER_END(M08_M08_Useable_Randomtalk_Variables, unknown18), FIXUP_END };
const STATECONTROLLER M08_M08_Useable_Randomtalk_root = { &M08_M08_Useable_Randomtalk_root_run_fc, &M08_M08_Useable_Randomtalk_root_enter_fc, 0, 0, M08_M08_Useable_Randomtalk_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, M08_M08_Useable_Randomtalk_root_strings };
const STATECONTROLLER M08_M08_Useable_Randomtalk_IdleState = { &M08_M08_Useable_Randomtalk_IdleState_run_fc, 0, 0, 0, M08_M08_Useable_Randomtalk_functions, 2, 2, &M08_M08_Useable_Randomtalk_root, 0 };
static const SCRIPTIMPORT M08_M08_Useable_Randomtalk_properties[] = { { SIT_REF, 1 }, { SIT_FLOAT, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M08_M08_Useable_Randomtalk_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_M08_Useable_Randomtalk = {
    "M08_M08_Useable_Randomtalk",
    sizeof(M08_M08_Useable_Randomtalk_Variables),
    0x0,
    &M08_M08_Useable_Randomtalk_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M08_M08_Useable_Randomtalk_Initialize,
    M08_M08_Useable_Randomtalk_statics,
    M08_M08_Useable_Randomtalk_Imports,
    M08_M08_Useable_Randomtalk_StaticImports,
    M08_M08_Useable_Randomtalk_UnpackResources,
    M08_M08_Useable_Randomtalk_UnpackStaticResources,
    M08_M08_Useable_Randomtalk_properties
};

f32 M08_M08_Useable_Randomtalk_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_M08_Useable_Randomtalk_Variables *pScriptVariables;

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
        pScriptVariables->actor1 = 0;
        pScriptVariables->actor2 = 0;
        pScriptVariables->flag0_0 = 1;
        pScriptVariables->flag0_1 = 0;
        pScriptVariables->flag0_2 = 0;
        pScriptVariables->touristConversationStarted = 0;
        if (pScriptVariables->talkMarker == 0) {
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

f32 M08_M08_Useable_Randomtalk_GetUseableObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF destination;
        volatile REF speaker;
    } TalkTargetFrame;
    enum { NoActor = 0 };
    TalkTargetFrame *pFrame = (TalkTargetFrame *)__ob_rt_frame(pSS);
    M08_M08_Useable_Randomtalk_Variables *talk = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (talk->actor1 == pFrame->speaker) {
            pFrame->destination = pSS->m_rThis;
        } else if (talk->actor2 == pFrame->speaker) {
            pFrame->destination = talk->talkMarker;
        } else if (talk->actor1 == NoActor && talk->actor2 == NoActor) {
            talk->actor1 = pFrame->speaker;
            pFrame->destination = pSS->m_rThis;
        } else {
            pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        }
        break;
    }
    return __ob_rt_return(pSS);
}

void M08_M08_Useable_Randomtalk_Imports(ScriptState *pSS) {
    M08_M08_Useable_Randomtalk_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->talkMarker, sizeof(pScriptVariables->talkMarker));
    SF.Input(&pScriptVariables->duration, sizeof(pScriptVariables->duration));
}

f32 M08_M08_Useable_Randomtalk_IdleState_run(ScriptState *pSS) {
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

f32 M08_M08_Useable_Randomtalk_TryReserveUsePoint(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct RandomTalkVars {
        ScriptFlagWord flags;
        f32 duration;
        REF actor1;
        REF actor2;
    };
    struct RandomTalkF0Frame {
        LocalVarEntry header;
        s8 result;
        u8 pad_15[3];
        REF callerSS;
        u8 reservedFlag;
        u8 pad_1D[3];
        REF usePoint;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RandomTalkVars) == 0x10 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RandomTalkF0Frame) == 0x24 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_M08_Useable_Randomtalk_Variables *vars = pSS->m_pScriptVariables;
    struct RandomTalkF0Frame *frame = (struct RandomTalkF0Frame *)pFrame;
    volatile struct RandomTalkF0Frame *vframe = (volatile struct RandomTalkF0Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_M08_Useable_Randomtalk_F4_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_M08_Useable_Randomtalk_F4_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->usePoint = pSS->m_rThis;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ScriptImports.Zusepoint__Relocate(frame->usePoint);
        __ob_rt_call(pSS, pFrame, 2, &M08_M08_Useable_Randomtalk_F4_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile FlagBits8 *)&frame->reservedFlag)->b0 = 0;
        if (vars->actor1 == 0) {
            ScriptState *caller = SF.GetAlienScriptState(frame->callerSS);
            if (caller == NULL) {
                return SC_TERMINATE;
            }
            vars->actor1 = caller->m_rThis;
            ((volatile FlagBits8 *)&frame->reservedFlag)->b0 = 1;
        } else if (vars->actor2 == 0) {
            ScriptState *caller = SF.GetAlienScriptState(frame->callerSS);
            if (caller == NULL) {
                return SC_TERMINATE;
            }
            vars->actor2 = caller->m_rThis;
            ((volatile FlagBits8 *)&frame->reservedFlag)->b0 = 1;
        }
        if (vars->actor1 != 0 && vars->actor2 != 0) {
            ScriptImports.Zusepoint__Lock(vframe->usePoint);
        }
        if (((volatile FlagBits8 *)&frame->reservedFlag)->b0) {
            frame->result = 1;
            ((volatile FlagBits8 *)&frame->reservedFlag)->b0 = 0;
        } else {
            frame->result = 0;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_M08_Useable_Randomtalk_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_M08_Useable_Randomtalk_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_M08_Useable_Randomtalk_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 M08_M08_Useable_Randomtalk_F4(ScriptState *pSS) {
    typedef s32 CoordinateWord __attribute__((may_alias));
    typedef struct {
        LocalVarEntry header;
        v3 direction, displacement, position, markerPosition;
    } TalkPositionFrame;
    LocalVarEntry *pFrame;
    const M08_M08_Useable_Randomtalk_Variables *talk;

    pFrame = __ob_rt_frame(pSS);
    TalkPositionFrame *frame = (TalkPositionFrame *)pFrame;
    talk = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->position, &frame->direction);
        ScriptImports.Zgeom__Setposition(talk->talkMarker, 0.0f, 0.0f, 0.0f);
        *(volatile CoordinateWord *)&frame->markerPosition.x = *(const volatile CoordinateWord *)&frame->position.x;
        *(volatile CoordinateWord *)&frame->markerPosition.y = *(const volatile CoordinateWord *)&frame->position.y;
        *(volatile CoordinateWord *)&frame->markerPosition.z = *(const volatile CoordinateWord *)&frame->position.z;
        ScriptImports.Math__Vcpy(&frame->displacement, &frame->direction);
        ScriptImports.Math__Vscalar(&frame->displacement, &frame->displacement, -120.0f);
        ScriptImports.Math__Vadd(&frame->markerPosition, &frame->markerPosition, &frame->displacement);
        ScriptImports.Math__Vneg(&frame->direction);
        ScriptImports.Zgeom__Setposdir(talk->talkMarker, &frame->markerPosition, &frame->direction);
    }
    return __ob_rt_return(pSS);
}

void M08_M08_Useable_Randomtalk_StaticImports(ScriptState *pSS) {
}

void M08_M08_Useable_Randomtalk_Initialize(void) {
}

f32 M08_M08_Useable_Randomtalk_StartTouristConversation(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct RandomTalkVars {
        ScriptFlagWord flags;
        f32 duration;
        REF actor1;
        REF actor2;
    };
    struct CivilianGenderVars {
        u8 pad_00[SC_MEMBER_OFFSET(Alllevels_Civilian_Variables, gender)];
        s32 gender;
    };
    struct RandomTalkF7Frame {
        LocalVarEntry header;
        REF callerSS;
        u8 dialogResults;
        u8 pad_19[3];
        s32 femaleCount;
        f32 roll;
        REF tmpActor;
        REF tmpSS;
        REF actor1SS;
        REF actor2SS;
    };
    struct StartDialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *resource;
        const char *speaker1;
        const char *speaker2;
        REF partnerSS;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RandomTalkVars) == 0x10 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RandomTalkF7Frame) == 0x34 ? 1 : -1];
    typedef char CheckArgs[sizeof(void *) != 4 || sizeof(struct StartDialogArgs) == 0x28 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_M08_Useable_Randomtalk_Variables *vars = pSS->m_pScriptVariables;
    struct RandomTalkF7Frame *frame = (struct RandomTalkF7Frame *)pFrame;
    volatile M08_M08_Useable_Randomtalk_StartTouristConversation_Frame *vframe = (volatile M08_M08_Useable_Randomtalk_StartTouristConversation_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Human_StartDialogue_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_StartDialogue_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        ScriptState *state1;
        ScriptState *state2;
        s32 femaleCount;
        vframe->actor1SS = SF.FindScriptStateByRef(vars->actor1, "alllevels.civilian");
        vframe->actor2SS = SF.FindScriptStateByRef(vars->actor2, "alllevels.civilian");
        vframe->femaleCount = 0;
        state1 = SF.GetAlienScriptState(vframe->actor1SS);
        if (state1 == NULL) {
            return SC_TERMINATE;
        }
        if (((const struct CivilianGenderVars *)state1->m_pScriptVariables)->gender == 1) {
            vframe->femaleCount++;
        }
        state2 = SF.GetAlienScriptState(vframe->actor2SS);
        if (state2 == NULL) {
            return SC_TERMINATE;
        }
        if (((const struct CivilianGenderVars *)state2->m_pScriptVariables)->gender == 1) {
            vframe->femaleCount++;
        }
        femaleCount = vframe->femaleCount;
        switch (femaleCount) {
        case 0:
            vframe->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.5f) {
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->resource = "/M08/Dialogue/TouristChatMM1/M08_TCMM1_";
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->partnerSS = SF.FindScriptStateByRef(vars->actor2, "alllevels.human");
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker1 = "CTMA";
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker2 = "CTMB";
                ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->options)->b0 = 1;
                return __ob_rt_alien_call(pSS, vframe->actor1SS, pFrame, 2, &Alllevels_Human_StartDialogue_fc);
            }
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->resource = "/M08/Dialogue/TouristChatMM2/M08_TCMM2_";
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->partnerSS = SF.FindScriptStateByRef(vars->actor2, "alllevels.human");
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker1 = "CTMA";
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker2 = "CTMB";
            ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->options)->b0 = 1;
            return __ob_rt_alien_call(pSS, vframe->actor1SS, pFrame, 3, &Alllevels_Human_StartDialogue_fc);
        case 1: {
            ScriptState *firstState = SF.GetAlienScriptState(vframe->actor1SS);
            if (firstState == NULL) {
                return SC_TERMINATE;
            }
            if (((const struct CivilianGenderVars *)firstState->m_pScriptVariables)->gender == 1) {
                vframe->tmpSS = vframe->actor1SS;
                vframe->actor1SS = vframe->actor2SS;
                vframe->actor2SS = vframe->tmpSS;
                vframe->tmpActor = vars->actor1;
                vars->actor1 = vars->actor2;
                vars->actor2 = vframe->tmpActor;
            }
            vframe->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.66f) {
                if (vframe->roll < 0.5f) {
                    ((struct StartDialogArgs *)pFrame->m_pNextVariables)->resource = "/M08/Dialogue/TouristChatMF1/M08_TCMF1_";
                    ((struct StartDialogArgs *)pFrame->m_pNextVariables)->partnerSS = SF.FindScriptStateByRef(vars->actor2, "alllevels.human");
                    ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker1 = "CTM";
                    ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker2 = "CTF";
                    ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->options)->b0 = 1;
                    return __ob_rt_alien_call(pSS, vframe->actor1SS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
                }
                vars->touristConversationStarted = 1;
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->resource = "/M08/Dialogue/TouristChatMF2/M08_TCMF2_";
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->partnerSS = SF.FindScriptStateByRef(vars->actor1, "alllevels.human");
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker1 = "CTF";
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker2 = "CTM";
                ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->options)->b0 = 1;
                return __ob_rt_alien_call(pSS, vframe->actor2SS, pFrame, 5, &Alllevels_Human_StartDialogue_fc);
            }
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->resource = "/M08/Dialogue/TouristChatMF3/M08_TCMF3_";
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->partnerSS = SF.FindScriptStateByRef(vars->actor2, "alllevels.human");
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker1 = "CTM";
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker2 = "CTF";
            ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->options)->b0 = 1;
            return __ob_rt_alien_call(pSS, vframe->actor1SS, pFrame, 6, &Alllevels_Human_StartDialogue_fc);
        }
        case 2:
            vframe->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.5f) {
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->resource = "/M08/Dialogue/TouristChatFF1/M08_TCFF1_";
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->partnerSS = SF.FindScriptStateByRef(vars->actor2, "alllevels.human");
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker1 = "CTFA";
                ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker2 = "CTFB";
                ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->options)->b0 = 1;
                return __ob_rt_alien_call(pSS, vframe->actor1SS, pFrame, 7, &Alllevels_Human_StartDialogue_fc);
            }
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->resource = "/M08/Dialogue/TouristChatFF2/M08_TCFF2_";
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->partnerSS = SF.FindScriptStateByRef(vars->actor2, "alllevels.human");
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker1 = "CTFB";
            ((struct StartDialogArgs *)pFrame->m_pNextVariables)->speaker2 = "CTFA";
            ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->options)->b0 = 1;
            return __ob_rt_alien_call(pSS, vframe->actor1SS, pFrame, 8, &Alllevels_Human_StartDialogue_fc);
        }
        break;
    }
    case 2:
        ((FlagBits8 *)&frame->dialogResults)->b0 = ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        break;
    case 3:
        ((FlagBits8 *)&frame->dialogResults)->b1 = ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        break;
    case 4:
        ((FlagBits8 *)&frame->dialogResults)->b2 = ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        break;
    case 5:
        ((FlagBits8 *)&frame->dialogResults)->b3 = ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        break;
    case 6:
        ((FlagBits8 *)&frame->dialogResults)->b4 = ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        break;
    case 7:
        ((FlagBits8 *)&frame->dialogResults)->b5 = ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        break;
    case 8:
        ((FlagBits8 *)&frame->dialogResults)->b6 = ((FlagBits8 *)&((struct StartDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_M08_Useable_Randomtalk_UnpackResources(ScriptState *pSS) {
}

void M08_M08_Useable_Randomtalk_UnpackStaticResources(ScriptState *pSS) {
}

f32 M08_M08_Useable_Randomtalk_UseObject(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct RandomTalkVars {
        ScriptFlagWord flags;
        f32 duration;
        REF actor1;
        REF actor2;
    };
    struct RandomTalkF6Frame {
        LocalVarEntry header;
        REF callerSS;
        u8 turnResult;
        u8 pad_19[3];
        f32 endTime;
        u8 pad_20[4];
        REF usePoint;
    };
    struct StartChatArgs {
        LocalVarEntry header;
        REF callerSS;
    };
    struct TurnToPointArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        REF target;
    };
    struct IdleStepArgs {
        LocalVarEntry header;
        uptr mode;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RandomTalkVars) == 0x10 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RandomTalkF6Frame) == 0x28 ? 1 : -1];

    u16 frameSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_M08_Useable_Randomtalk_Variables *vars = pSS->m_pScriptVariables;
    struct RandomTalkF6Frame *frame = (struct RandomTalkF6Frame *)pFrame;
    volatile struct RandomTalkF6Frame *vframe = (volatile struct RandomTalkF6Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 need;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (vframe->callerSS != 0) {
            need = SF.GetAlienVirtualTableEntry(vframe->callerSS, AlienCopyActorToReferenceOffset)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        need = SC_VIRTUAL_FUNCTION(pSS, VSlot_StartTouristConversation)->m_lInputSize;
        if (frameSize < need) {
            frameSize = need;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = 9;
    }
    case 1: {
        ScriptState *caller;
        vars->flag0_0 = 1;
        pSS->m_Flags = (pSS->m_Flags & ~SC_DEFER_ASYNC_CALLS) | SC_KEEP_RUNNING;
        caller = SF.GetAlienScriptState(vframe->callerSS);
        if (caller == NULL) {
            return SC_TERMINATE;
        }
        if (vars->actor1 == caller->m_rThis) {
            vars->flag0_1 = 1;
        }
        caller = SF.GetAlienScriptState(vframe->callerSS);
        if (caller == NULL) {
            return SC_TERMINATE;
        }
        if (vars->actor2 == caller->m_rThis) {
            vars->flag0_2 = 1;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        if ((vars->talkFlags & 6) == 6) {
            ((volatile struct StartChatArgs *)pFrame->m_pNextVariables)->callerSS = vframe->callerSS;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_StartTouristConversation));
            return SC_CONTINUE;
        }
    }
    case 2: {
        const FUNCTIONCONTROLLER *turnFn = SF.GetAlienVirtualTableEntry(vframe->callerSS, AlienCopyActorToReferenceOffset);
        volatile struct TurnToPointArgs *turn;
        if (vframe->callerSS != 0) {
            u16 need = turnFn->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < need) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
            }
        }
        turn = (volatile struct TurnToPointArgs *)pFrame->m_pNextVariables;
        turn->target = pSS->m_rThis;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((volatile struct TurnToPointArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, vframe->callerSS, pFrame, 3, turnFn);
    }
    case 3:
        ((FlagBits8 *)&frame->turnResult)->b0 = ((FlagBits8 *)&((struct TurnToPointArgs *)pFrame->m_pNextVariables)->result)->b0;
        vframe->endTime = ScriptImports.Engine__Gettime() + vars->duration;
    case 4:
    case 5:
    case 7:
        if (!(vframe->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            ((volatile struct IdleStepArgs *)pFrame->m_pNextVariables)->mode = 0;
            return __ob_rt_alien_call(pSS, vframe->callerSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        }
    case 8:
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS | SC_KEEP_RUNNING;
        if ((vars->talkFlags & 6) == 6) {
            vframe->usePoint = pSS->m_rThis;
            ScriptImports.Zusepoint__Unlock(vframe->usePoint);
            vars->actor1 = 0;
            vars->actor2 = 0;
            vars->touristConversationStarted = 0;
            vars->flag0_1 = 0;
            vars->flag0_2 = 0;
        } else if (vframe->callerSS == SF.FindScriptStateByRef(vars->actor1, "alllevels.human")) {
            vars->actor1 = 0;
            vars->flag0_1 = 0;
        } else if (vframe->callerSS == SF.FindScriptStateByRef(vars->actor2, "alllevels.human")) {
            vars->actor2 = 0;
            vars->flag0_2 = 0;
        }
        vars->flag0_0 = 0;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
