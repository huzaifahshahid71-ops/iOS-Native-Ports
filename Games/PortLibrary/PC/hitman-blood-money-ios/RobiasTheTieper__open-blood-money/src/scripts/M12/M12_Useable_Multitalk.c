#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Human.h"

enum {
    AlienCopyActorToReferenceOffset = 0xC8
};

#define M12_USEABLE_MULTITALK_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 stateFlags; \
        struct { \
            u8 active : 1; \
            u8 firstParticipantReady : 1; \
            u8 secondParticipantReady : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s8 unknown4; \
    s8 unknown5; \
    s8 unknown6; \
    s8 unknown7; \
    s8 unknown8; \
    u8 unknown9[3]; \
    f32 waitTimeout; \
    REF actorA; \
    REF actorB; \
    char *actor1Roles[4]; \
    char *actor2Roles[4]; \
    char *dialogPaths[17]; \
    s32 speakerMode; \
    s32 groupIndex; \
    REF secondUsePoint;

typedef struct {
    M12_USEABLE_MULTITALK_VARIABLES
} M12_Useable_Multitalk_Variables;
typedef char check_m12_useable_multitalk_variables[(sizeof(void *) != 4 || sizeof(M12_Useable_Multitalk_Variables) == 0x88) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 selfRef;
} M12_Useable_Multitalk_TryReserveUsePoint_Frame;
typedef char check_m12_useable_multitalk_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Multitalk_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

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
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 groupIdx;
    u8 unknown1D[3];
    f32 waitDeadline;
    REF speaker1;
    REF speaker1Point;
    REF speaker2;
    REF speaker2Point;
    const char *unknown34;
    const char *unknown38;
    const char *unknown3C;
    REF speaker1HumanSS;
    REF guardASS;
    REF guardBSS;
    REF turn1SS;
    REF turn2SS;
    u8 unknown54[4];
    REF selfRef;
} M12_Useable_Multitalk_UseObject_Frame;
typedef char check_m12_useable_multitalk_useobject_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Multitalk_UseObject_Frame) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[24];
    v3 primaryPosition;
    v3 secondaryPosition;
} M12_Useable_Multitalk_F4_Frame;
typedef char check_m12_useable_multitalk_f4_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Multitalk_F4_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_GETUSEABLEOBJECT_ARGUMENTS
} M12_Useable_Multitalk_GetUseableObject_Frame;
typedef char check_m12_useable_multitalk_getuseableobject_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Multitalk_GetUseableObject_Frame) == 0x1c) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Human_StartDialogue_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M12_Useable_Multitalk_root_enter_fc;
const FUNCTIONCONTROLLER M12_Useable_Multitalk_GetUseableObject_fc;
const FUNCTIONCONTROLLER M12_Useable_Multitalk_IdleState_run_fc;
const STATECONTROLLER M12_Useable_Multitalk_IdleState;
const FUNCTIONCONTROLLER M12_Useable_Multitalk_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M12_Useable_Multitalk_root_run_fc;
const FUNCTIONCONTROLLER M12_Useable_Multitalk_F4_fc;
const STATECONTROLLER M12_Useable_Multitalk_root;
const FUNCTIONCONTROLLER M12_Useable_Multitalk_UseObject_fc;
f32 M12_Useable_Multitalk_root_enter(ScriptState *pSS);
f32 M12_Useable_Multitalk_GetUseableObject(ScriptState *pSS);
void M12_Useable_Multitalk_Imports(ScriptState *pSS);
f32 M12_Useable_Multitalk_IdleState_run(ScriptState *pSS);
f32 M12_Useable_Multitalk_TryReserveUsePoint(ScriptState *pSS);
f32 M12_Useable_Multitalk_root_run(ScriptState *pSS);
f32 M12_Useable_Multitalk_F4(ScriptState *pSS);
void M12_Useable_Multitalk_StaticImports(ScriptState *pSS);
void M12_Useable_Multitalk_Initialize(void);
void M12_Useable_Multitalk_UnpackResources(ScriptState *pSS);
void M12_Useable_Multitalk_UnpackStaticResources(ScriptState *pSS);
f32 M12_Useable_Multitalk_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_Useable_Multitalk_functions[] = {
    &M12_Useable_Multitalk_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &M12_Useable_Multitalk_GetUseableObject_fc,
    &M12_Useable_Multitalk_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M12_Useable_Multitalk_UseObject_fc,
};
const FUNCTIONCONTROLLER M12_Useable_Multitalk_root_enter_fc = { M12_Useable_Multitalk_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Multitalk_GetUseableObject_fc = { M12_Useable_Multitalk_GetUseableObject, sizeof(M12_Useable_Multitalk_GetUseableObject_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Multitalk_IdleState_run_fc = { M12_Useable_Multitalk_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Multitalk_TryReserveUsePoint_fc = { M12_Useable_Multitalk_TryReserveUsePoint, sizeof(M12_Useable_Multitalk_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M12_Useable_Multitalk_TryReserveUsePoint_Frame, selfRef), 0 };
const FUNCTIONCONTROLLER M12_Useable_Multitalk_root_run_fc = { M12_Useable_Multitalk_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Multitalk_F4_fc = { M12_Useable_Multitalk_F4, sizeof(M12_Useable_Multitalk_F4_Frame), SC_LOCALS_SIZE(M12_Useable_Multitalk_F4_Frame, unknown14), 0 };
static unsigned short M12_Useable_Multitalk_UseObject_fc_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M12_Useable_Multitalk_UseObject_Frame, unknown34), SC_MEMBER_END(M12_Useable_Multitalk_UseObject_Frame, unknown3C), FIXUP_END };
const FUNCTIONCONTROLLER M12_Useable_Multitalk_UseObject_fc = { M12_Useable_Multitalk_UseObject, sizeof(M12_Useable_Multitalk_UseObject_Frame), SC_LOCALS_SIZE(M12_Useable_Multitalk_UseObject_Frame, callFlags), M12_Useable_Multitalk_UseObject_fc_strings };
static unsigned short M12_Useable_Multitalk_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M12_Useable_Multitalk_Variables, actor1Roles), SC_MEMBER_END(M12_Useable_Multitalk_Variables, dialogPaths[16]), FIXUP_END };
const STATECONTROLLER M12_Useable_Multitalk_root = { &M12_Useable_Multitalk_root_run_fc, &M12_Useable_Multitalk_root_enter_fc, 0, 0, M12_Useable_Multitalk_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, M12_Useable_Multitalk_root_strings };
const STATECONTROLLER M12_Useable_Multitalk_IdleState = { &M12_Useable_Multitalk_IdleState_run_fc, 0, 0, 0, M12_Useable_Multitalk_functions, 2, 2, &M12_Useable_Multitalk_root, 0 };
static const SCRIPTIMPORT M12_Useable_Multitalk_properties[] = { { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_FLOAT, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_Useable_Multitalk_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_Useable_Multitalk = {
    "M12_Useable_Multitalk",
    sizeof(M12_Useable_Multitalk_Variables),
    0x0,
    &M12_Useable_Multitalk_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M12_Useable_Multitalk_Initialize,
    M12_Useable_Multitalk_statics,
    M12_Useable_Multitalk_Imports,
    M12_Useable_Multitalk_StaticImports,
    M12_Useable_Multitalk_UnpackResources,
    M12_Useable_Multitalk_UnpackStaticResources,
    M12_Useable_Multitalk_properties
};

f32 M12_Useable_Multitalk_root_enter(ScriptState *pSS) {
    typedef struct {
        u8 active : 1;
        u8 firstParticipantReady : 1;
        u8 secondParticipantReady : 1;
        u8 : 5;
        s8 firstDialogueIndex[4];
        s8 dialogueCount[4];
        f32 joinTimeout;
        REF firstParticipant;
        REF secondParticipant;
        const char *firstSpeaker[4];
        const char *secondSpeaker[4];
        const char *dialogue[17];
    } TalkVariables;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TalkVariables *talk = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        talk->active = 1;
        talk->firstParticipantReady = 0;
        talk->secondParticipantReady = 0;
        talk->firstDialogueIndex[0] = 0;
        talk->dialogueCount[0] = 3;
        talk->firstSpeaker[0] = "CarpenterA";
        talk->secondSpeaker[0] = "CarpenterB";
        talk->dialogue[0] = "/M12/Dialogue/CarpenterChat1/M12_CC1_";
        talk->dialogue[1] = "/M12/Dialogue/CarpenterChat2/M12_CC2_";
        talk->dialogue[2] = "/M12/Dialogue/CarpenterChat3/M12_CC3_";

        talk->firstDialogueIndex[1] = 3;
        talk->dialogueCount[1] = 3;
        talk->firstSpeaker[1] = "Clerk";
        talk->secondSpeaker[1] = "Janitor";
        talk->dialogue[3] = "/M12/Dialogue/ClerkJanitorTiff1/M12_CJT1_";
        talk->dialogue[4] = "/M12/Dialogue/ClerkJanitorTiff2/M12_CJT2_";
        talk->dialogue[5] = "/M12/Dialogue/ClerkJanitorTiff3/M12_CJT3_";

        talk->firstDialogueIndex[2] = 6;
        talk->dialogueCount[2] = 4;
        talk->firstSpeaker[2] = "GuardA";
        talk->secondSpeaker[2] = "GuardB";
        talk->dialogue[6] = "/M12/Dialogue/ComputerGuardChat1/M12_CGC1_";
        talk->dialogue[7] = "/M12/Dialogue/ComputerGuardChat2/M12_CGC2_";
        talk->dialogue[8] = "/M12/Dialogue/ComputerGuardChat3/M12_CGC3_";
        talk->dialogue[9] = "/M12/Dialogue/ComputerGuardChat4/M12_CGC4_";

        talk->firstDialogueIndex[3] = 10;
        talk->dialogueCount[3] = 7;
        talk->firstSpeaker[3] = "GuardA";
        talk->secondSpeaker[3] = "GuardB";
        talk->dialogue[10] = "/M12/Dialogue/GuardChat1/M12_GC1_";
        talk->dialogue[11] = "/M12/Dialogue/GuardChat2/M12_GC2_";
        talk->dialogue[12] = "/M12/Dialogue/GuardChat3/M12_GC3_";
        talk->dialogue[13] = "/M12/Dialogue/GuardChat4/M12_GC4_";
        talk->dialogue[14] = "/M12/Dialogue/GuardChat5/M12_GC5_";
        talk->dialogue[15] = "/M12/Dialogue/GuardChat6/M12_GC6_";
        talk->dialogue[16] = "/M12/Dialogue/GuardChat7/M12_GC7_";
    }

    return __ob_rt_return(pSS);
}

f32 M12_Useable_Multitalk_GetUseableObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF usePoint;
        REF requester;
    } LookupFrame;

    LookupFrame *frame = (LookupFrame *)__ob_rt_frame(pSS);
    const M12_Useable_Multitalk_Variables *talk = pSS->m_pScriptVariables;
    const volatile LookupFrame *frameReads = frame;
    REF secondUsePoint;

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frameReads->requester == talk->actorA || (secondUsePoint = talk->secondUsePoint) == 0) {
            frame->usePoint = pSS->m_rThis;
        } else if (frameReads->requester == talk->actorB) {
            frame->usePoint = secondUsePoint;
        } else {
            pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        }
    }

    return __ob_rt_return(pSS);
}

void M12_Useable_Multitalk_Imports(ScriptState *pSS) {
    M12_Useable_Multitalk_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->groupIndex, sizeof(pScriptVariables->groupIndex));
    SF.Input(&pScriptVariables->actorA, sizeof(pScriptVariables->actorA));
    SF.Input(&pScriptVariables->actorB, sizeof(pScriptVariables->actorB));
    SF.Input(&pScriptVariables->waitTimeout, sizeof(pScriptVariables->waitTimeout));
    SF.Input(&pScriptVariables->secondUsePoint, sizeof(pScriptVariables->secondUsePoint));
    SF.Input(&pScriptVariables->speakerMode, sizeof(pScriptVariables->speakerMode));
}

f32 M12_Useable_Multitalk_IdleState_run(ScriptState *pSS) {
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

f32 M12_Useable_Multitalk_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    ScriptState *alien;
    M12_Useable_Multitalk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    volatile M12_Useable_Multitalk_TryReserveUsePoint_Frame *vframe = (volatile M12_Useable_Multitalk_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(M12_Useable_Multitalk_F4_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_Useable_Multitalk_F4_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M12_Useable_Multitalk_TryReserveUsePoint_Frame *)pFrame)->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Relocate(vframe->selfRef);
        __ob_rt_call(pSS, pFrame, 2, &M12_Useable_Multitalk_F4_fc);
        return SC_CONTINUE;
    case 2:
        alien = SF.GetAlienScriptState(vframe->speaker);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        {
            const M12_Useable_Multitalk_Variables *talk = pScriptVariables;
            M12_Useable_Multitalk_TryReserveUsePoint_Frame *frame = (M12_Useable_Multitalk_TryReserveUsePoint_Frame *)pFrame;
            REF actor = alien->m_rThis;
            if (talk->actorA == actor || talk->actorB == actor) {
                frame->result = 1;
            } else {
                frame->result = 0;
            }
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_Useable_Multitalk_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_Useable_Multitalk_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_Useable_Multitalk_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 M12_Useable_Multitalk_F4(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        v3 direction;
        v3 displacement;
        v3 primaryPosition;
        v3 secondaryPosition;
    } PoseFrame;

    PoseFrame *frame = (PoseFrame *)__ob_rt_frame(pSS);
    const M12_Useable_Multitalk_Variables *talk = pSS->m_pScriptVariables;

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (talk->secondUsePoint != 0) {
            ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->primaryPosition, &frame->direction);
            ScriptImports.Zgeom__Setposition(talk->secondUsePoint, 0.0f, 0.0f, 0.0f);
            ((volatile PoseFrame *)frame)->secondaryPosition =
                ((const volatile PoseFrame *)frame)->primaryPosition;
            ScriptImports.Math__Vcpy(&frame->displacement, &frame->direction);
            ScriptImports.Math__Vscalar(&frame->displacement, &frame->displacement, -120.0f);
            ScriptImports.Math__Vadd(&frame->secondaryPosition, &frame->secondaryPosition, &frame->displacement);
            ScriptImports.Math__Vneg(&frame->direction);
            ScriptImports.Zgeom__Setposdir(talk->secondUsePoint, &frame->secondaryPosition, &frame->direction);
        }
    }

    return __ob_rt_return(pSS);
}

void M12_Useable_Multitalk_StaticImports(ScriptState *pSS) {
}

void M12_Useable_Multitalk_Initialize(void) {
}

void M12_Useable_Multitalk_UnpackResources(ScriptState *pSS) {
}

void M12_Useable_Multitalk_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_Useable_Multitalk_UseObject(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct MultiTalkVars {
        union {
            ScriptFlagWord bits;
            struct {
                u8 flagsByte;
                u8 baseIndex[4];
                s8 countTable[4];
            } tables;
        } head;
        f32 waitTimeout;
        REF actorA;
        REF actorB;
        const char *actor1Roles[4];
        const char *actor2Roles[4];
        const char *dialogPaths[17];
        s32 speakerMode;
        s32 groupIndex;
        REF pointB;
    };
    struct MultiTalkFrame {
        LocalVarEntry header;
        REF callerSS;
        u8 flags;
        u8 baseIdx;
        u8 chosenIdx;
        u8 randOffset;
        u8 groupIdx;
        u8 pad_1D[3];
        f32 waitDeadline;
        REF speaker1;
        REF speaker1Point;
        REF speaker2;
        REF speaker2Point;
        const char *line1;
        const char *line2;
        const char *line3;
        REF speaker1HumanSS;
        REF guardASS;
        REF guardBSS;
        REF turn1SS;
        REF turn2SS;
        u8 pad_54[4];
        REF selfRef;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        REF target;
    };
    struct TwoActorDialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *path;
        const char *actor1Name;
        const char *actor2Name;
        REF partnerSS;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct MultiTalkVars) == 0x88 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct MultiTalkFrame) == 0x5C ? 1 : -1];

    u16 frameSize = sizeof(Alllevels_Human_StartDialogue_Frame);
    ScriptState *alien;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct MultiTalkVars *vars = (struct MultiTalkVars *)pSS->m_pScriptVariables;
    struct MultiTalkFrame *frame = (struct MultiTalkFrame *)pFrame;
    volatile struct MultiTalkFrame *vframe = (volatile struct MultiTalkFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (vframe->callerSS != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(vframe->callerSS, AlienCopyActorToReferenceOffset)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = 26;
    }
    case 1:
        vars->head.bits.bits.b0 = 1;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        alien = SF.GetAlienScriptState(vframe->callerSS);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (alien->m_rThis == vars->actorA) {
            vars->head.bits.bits.b1 = 1;
        }
        alien = SF.GetAlienScriptState(vframe->callerSS);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (alien->m_rThis == vars->actorB) {
            vars->head.bits.bits.b2 = 1;
        }
        vframe->waitDeadline = ScriptImports.Engine__Gettime() + vars->waitTimeout;
    case 2:
    case 3:
    case 5:
        if ((vframe->waitDeadline <= ScriptImports.Engine__Gettime()) | ((vars->head.bits.word & 6) == 6)) {
            goto after_wait;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.2f;
after_wait:
    case 6:
        if ((vars->head.bits.word & 6) == 6 && vars->groupIndex != 2) {
            const FUNCTIONCONTROLLER *fc;
            volatile struct TurnArgs *turn;
            s32 mode = vars->speakerMode;
            vframe->speaker1 = vars->actorA;
            vframe->speaker1Point = pSS->m_rThis;
            vframe->speaker2 = vars->actorB;
            vframe->speaker2Point = vars->pointB;
            if (mode == 1) {
                vframe->speaker1 = vars->actorB;
                vframe->speaker1Point = vars->pointB;
                vframe->speaker2 = vars->actorA;
                vframe->speaker2Point = pSS->m_rThis;
            } else if (mode == 2) {
                if (ScriptImports.Engine__Random() < 0.5f) {
                    vframe->speaker1 = vars->actorA;
                    vframe->speaker2 = vars->actorB;
                } else {
                    vframe->speaker1 = vars->actorB;
                    vframe->speaker2 = vars->actorA;
                }
            }
            vframe->groupIdx = (u8)vars->groupIndex;
            vframe->baseIdx = vars->head.tables.baseIndex[(s8)vframe->groupIdx];
            vframe->randOffset = (u8)ScriptImports.Engine__Randomrange(0, vars->head.tables.countTable[(s8)vframe->groupIdx] - 1);
            vframe->chosenIdx = vframe->baseIdx + vframe->randOffset;
            vframe->turn1SS = SF.FindScriptStateByRef(vframe->speaker1, "alllevels.human");
            vframe->turn2SS = SF.FindScriptStateByRef(vframe->speaker2, "alllevels.human");
            fc = SF.GetAlienVirtualTableEntry(vframe->turn1SS, AlienCopyActorToReferenceOffset);
            if (vframe->turn1SS != 0) {
                u16 need = fc->m_lInputSize;
                if ((u16)pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = vframe->speaker1Point;
            ((volatile FlagBits8 *)&turn->options)->b0 = 0;
            ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            return __ob_rt_alien_call(pSS, vframe->turn1SS, pFrame, 7, fc);
        case 7: {
            const FUNCTIONCONTROLLER *fc;
            volatile struct TurnArgs *turn;
            ((volatile FlagBits8 *)&frame->flags)->b1 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
            fc = SF.GetAlienVirtualTableEntry(vframe->turn2SS, AlienCopyActorToReferenceOffset);
            if (vframe->turn2SS != 0) {
                u16 need = fc->m_lInputSize;
                if ((u16)pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = vframe->speaker2Point;
            ((volatile FlagBits8 *)&turn->options)->b0 = 0;
            ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            return __ob_rt_alien_call(pSS, vframe->turn2SS, pFrame, 8, fc);
        }
        case 8: {
            struct TwoActorDialogArgs *dlg;
            struct TwoActorDialogArgs *dlg2;
            const char *role2;
            ((volatile FlagBits8 *)&frame->flags)->b2 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
            vframe->speaker1HumanSS = SF.FindScriptStateByRef(vframe->speaker1, "alllevels.human");
            dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg->path = vars->dialogPaths[(s8)vframe->chosenIdx];
            dlg->partnerSS = SF.FindScriptStateByRef(vframe->speaker2, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            ((volatile struct TwoActorDialogArgs *)dlg2)->actor1Name = vars->actor1Roles[(s8)vframe->groupIdx];
            role2 = vars->actor2Roles[(s8)vframe->groupIdx];
            ((volatile FlagBits8 *)&dlg2->options)->b0 = 0;
            dlg2->actor2Name = role2;
            return __ob_rt_alien_call(pSS, vframe->speaker1HumanSS, pFrame, 9, &Alllevels_Human_StartDialogue_fc);
        }
        case 9:
            ((volatile FlagBits8 *)&frame->flags)->b3 = ((FlagBits8 *)&((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        }
        if ((vars->head.bits.word & 2) && vars->groupIndex == 2 &&
            ScriptImports.Scene__Getdistancebetweenobjects(vars->actorA, vars->actorB) < 300.0f) {
            const FUNCTIONCONTROLLER *fc;
            volatile struct TurnArgs *turn;
            switch (ScriptImports.Engine__Randomrange(0, 2)) {
            case 0:
                frame->line1 = "/M12/Dialogue/ComputerGuardChat1/M12_CGC1_01GuardA";
                frame->line2 = "/M12/Dialogue/ComputerGuardChat1/M12_CGC1_02GuardB";
                frame->line3 = "/M12/Dialogue/ComputerGuardChat1/M12_CGC1_03GuardA";
                break;
            case 1:
                frame->line1 = "/M12/Dialogue/ComputerGuardChat2/M12_CGC2_01GuardA";
                frame->line2 = "/M12/Dialogue/ComputerGuardChat2/M12_CGC2_02GuardB";
                frame->line3 = "/M12/Dialogue/ComputerGuardChat2/M12_CGC2_03GuardA";
                break;
            case 2:
                frame->line1 = "/M12/Dialogue/ComputerGuardChat3/M12_CGC3_01GuardA";
                frame->line2 = "/M12/Dialogue/ComputerGuardChat3/M12_CGC3_02GuardB";
                frame->line3 = "/M12/Dialogue/ComputerGuardChat3/M12_CGC3_03GuardA";
                break;
            }
            fc = SF.GetAlienVirtualTableEntry(vframe->callerSS, AlienCopyActorToReferenceOffset);
            if (vframe->callerSS != 0) {
                u16 need = fc->m_lInputSize;
                if ((u16)pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = pSS->m_rThis;
            ((volatile FlagBits8 *)&turn->options)->b0 = 0;
            ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            return __ob_rt_alien_call(pSS, vframe->callerSS, pFrame, 10, fc);
        case 10:
            ((volatile FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
            vframe->guardASS = SF.FindScriptStateByRef(vars->actorA, "alllevels.guard");
            vframe->guardBSS = SF.FindScriptStateByRef(vars->actorB, "alllevels.guard");
            alien = SF.GetAlienScriptState(vframe->guardBSS);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(alien->m_rThis, frame->line1);
        case 11:
        case 12:
        case 14:
            alien = SF.GetAlienScriptState(vframe->guardBSS);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            if (ScriptImports.Zhm3Actor__Isspeechplaying(alien->m_rThis)) {
                if (__ob_rt_check_timeout(pSS, 13)) {
                    return 0.0f;
                }
            case 13:
                pFrame->m_lFunctionIndex = 14;
                return 0.3f;
            }
        case 15:
            alien = SF.GetAlienScriptState(vframe->guardASS);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(alien->m_rThis, frame->line2);
        case 16:
        case 17:
        case 19:
            alien = SF.GetAlienScriptState(vframe->guardASS);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            if (ScriptImports.Zhm3Actor__Isspeechplaying(alien->m_rThis)) {
                if (__ob_rt_check_timeout(pSS, 18)) {
                    return 0.0f;
                }
            case 18:
                pFrame->m_lFunctionIndex = 19;
                return 0.3f;
            }
        case 20:
            alien = SF.GetAlienScriptState(vframe->guardBSS);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(alien->m_rThis, frame->line3);
        case 21:
        case 22:
        case 24:
            alien = SF.GetAlienScriptState(vframe->guardBSS);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            if (ScriptImports.Zhm3Actor__Isspeechplaying(alien->m_rThis)) {
                if (__ob_rt_check_timeout(pSS, 23)) {
                    return 0.0f;
                }
            case 23:
                pFrame->m_lFunctionIndex = 24;
                return 0.3f;
            }
        }
    case 25:
        if (__ob_rt_check_timeout(pSS, 26)) {
            return 0.0f;
        }
    case 26:
        vframe->selfRef = pSS->m_rThis;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS | SC_KEEP_RUNNING;
        ScriptImports.Zusepoint__Unlock(vframe->selfRef);
        vars->head.bits.bits.b0 = 0;
        vars->head.bits.bits.b2 = 0;
        vars->head.bits.bits.b1 = 0;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
