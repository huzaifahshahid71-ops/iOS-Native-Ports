#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Useable_Useable_Talk.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Human_StartDialogue_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
extern const STATECONTROLLER TerminateState;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_GetUseableObject_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_state1_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Talk_state1;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_root_run_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_F4_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Talk_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_UseObject_fc;
f32 Alllevels_Useable_Useable_Talk_root_enter(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Talk_GetUseableObject(ScriptState *pSS);
void Alllevels_Useable_Useable_Talk_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Talk_state1_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Talk_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Talk_root_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Talk_F4(ScriptState *pSS);
void Alllevels_Useable_Useable_Talk_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Talk_Initialize(void);
void Alllevels_Useable_Useable_Talk_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Talk_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Talk_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Talk_functions[] = {
    &Alllevels_Useable_Useable_Talk_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Talk_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Talk_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Talk_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_root_enter_fc = { Alllevels_Useable_Useable_Talk_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_GetUseableObject_fc = { Alllevels_Useable_Useable_Talk_GetUseableObject, sizeof(Alllevels_Useable_Useable_Talk_GetUseableObject_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_state1_run_fc = { Alllevels_Useable_Useable_Talk_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Talk_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Talk_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Talk_TryReserveUsePoint_Frame, usePoint), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_root_run_fc = { Alllevels_Useable_Useable_Talk_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_F4_fc = { Alllevels_Useable_Useable_Talk_F4, sizeof(Alllevels_Useable_Useable_Talk_F4_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Talk_F4_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Talk_UseObject_fc = { Alllevels_Useable_Useable_Talk_UseObject, sizeof(Alllevels_Useable_Useable_Talk_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Talk_UseObject_Frame, results), 0 };
static unsigned short Alllevels_Useable_Useable_Talk_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Talk_Variables, prefix), SC_MEMBER_END(Alllevels_Useable_Useable_Talk_Variables, partnerPostfix), FIXUP_END };
const STATECONTROLLER Alllevels_Useable_Useable_Talk_root = { &Alllevels_Useable_Useable_Talk_root_run_fc, &Alllevels_Useable_Useable_Talk_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Talk_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, Alllevels_Useable_Useable_Talk_root_strings };
const STATECONTROLLER Alllevels_Useable_Useable_Talk_state1 = { &Alllevels_Useable_Useable_Talk_state1_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Talk_functions, 2, 2, &Alllevels_Useable_Useable_Talk_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Talk_properties[] = { { SIT_STRING, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_STRING, 1 }, { SIT_STRING, 1 }, { SIT_FLOAT, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Talk_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Talk = {
    "Alllevels_Useable_Useable_Talk",
    sizeof(Alllevels_Useable_Useable_Talk_Variables),
    0x0,
    &Alllevels_Useable_Useable_Talk_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Talk_Initialize,
    Alllevels_Useable_Useable_Talk_statics,
    Alllevels_Useable_Useable_Talk_Imports,
    Alllevels_Useable_Useable_Talk_StaticImports,
    Alllevels_Useable_Useable_Talk_UnpackResources,
    Alllevels_Useable_Useable_Talk_UnpackStaticResources,
    Alllevels_Useable_Useable_Talk_properties
};

f32 Alllevels_Useable_Useable_Talk_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Useable_Useable_Talk_Variables *pScriptVariables;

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
        pScriptVariables->inUse = 1;
        pScriptVariables->primaryReady = 0;
        pScriptVariables->secondaryReady = 0;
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

f32 Alllevels_Useable_Useable_Talk_GetUseableObject(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Talk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        typedef struct {
            LocalVarEntry header;
            REF destination;
            volatile REF speaker;
        } TalkTargetFrame;
        const Alllevels_Useable_Useable_Talk_Variables *talk = pScriptVariables;
        TalkTargetFrame *target = (TalkTargetFrame *)pFrame;
        if (target->speaker == talk->primaryActor) {
            target->destination = pSS->m_rThis;
        } else if (target->speaker == talk->secondaryActor) {
            target->destination = talk->talkMarker;
        } else {
            pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        }
        break;
    }
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Talk_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Talk_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->prefix, sizeof(pScriptVariables->prefix));
    SF.Input(&pScriptVariables->primaryActor, sizeof(pScriptVariables->primaryActor));
    SF.Input(&pScriptVariables->secondaryActor, sizeof(pScriptVariables->secondaryActor));
    SF.Input(&pScriptVariables->speakerPostfix, sizeof(pScriptVariables->speakerPostfix));
    SF.Input(&pScriptVariables->partnerPostfix, sizeof(pScriptVariables->partnerPostfix));
    SF.Input(&pScriptVariables->pauseDuration, sizeof(pScriptVariables->pauseDuration));
    SF.Input(&pScriptVariables->talkMarker, sizeof(pScriptVariables->talkMarker));
}

f32 Alllevels_Useable_Useable_Talk_state1_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Talk_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Useable_Useable_Talk_TryReserveUsePoint_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Useable_Useable_Talk_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile Alllevels_Useable_Useable_Talk_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Useable_Useable_Talk_F4_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Useable_Useable_Talk_F4_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->usePoint = pSS->m_rThis;
        ScriptImports.Zusepoint__Relocate(vframe->usePoint);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Useable_Useable_Talk_F4_fc);
        return SC_CONTINUE;
    case 2: {
        const Alllevels_Useable_Useable_Talk_Variables *talk = pScriptVariables;
        Alllevels_Useable_Useable_Talk_TryReserveUsePoint_Frame *check = (Alllevels_Useable_Useable_Talk_TryReserveUsePoint_Frame *)pFrame;
        ScriptState *speaker = SF.GetAlienScriptState(check->speaker);
        if (speaker == NULL) {
            return SC_TERMINATE;
        }
        if (talk->primaryActor == speaker->m_rThis) {
            check->result = 1;
            break;
        }
        speaker = SF.GetAlienScriptState(check->speaker);
        if (speaker == NULL) {
            return SC_TERMINATE;
        }
        if (talk->secondaryActor == speaker->m_rThis) {
            check->result = 1;
            break;
        }
        check->result = 0;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Talk_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Talk_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Talk_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 Alllevels_Useable_Useable_Talk_F4(ScriptState *pSS) {
    typedef s32 CoordinateWord __attribute__((may_alias));
    typedef struct {
        LocalVarEntry header;
        v3 direction, displacement, position, markerPosition;
    } TalkPositionFrame;
    LocalVarEntry *pFrame;
    const Alllevels_Useable_Useable_Talk_Variables *talk;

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

void Alllevels_Useable_Useable_Talk_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Talk_Initialize(void) {
}

void Alllevels_Useable_Useable_Talk_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Talk_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Talk_UseObject(ScriptState *pSS) {
    enum {
        InUse = 1,
        PrimaryReady = 2,
        SecondaryReady = 4,
        ParticipantsReady = PrimaryReady | SecondaryReady,
        DialogueStarted = 1,
        ApproachSucceeded = 2,
        ChildSucceeded = 1,
        ExitTalk = 9
    };
    u16 frameSize = sizeof(Alllevels_Human_StartDialogue_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Useable_Useable_Talk_Variables *talk = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Talk_UseObject_Frame *frame = (Alllevels_Useable_Useable_Talk_UseObject_Frame *)pFrame;
    const volatile Alllevels_Useable_Useable_Talk_UseObject_Frame *liveFrame = (const volatile Alllevels_Useable_Useable_Talk_UseObject_Frame *)pFrame;
    LocalVarEntry *allocated;
    ScriptState *speaker;
    Alllevels_Human_StartDialogue_Frame *dialogue;
    volatile Alllevels_Human_StartDialogue_Frame *nextDialogue;
    volatile Alllevels_Basefunc_CopyActorToReference_Frame *approach;
    const FUNCTIONCONTROLLER *approachController;
    u16 requiredSize;
    const char *humanScript;
    REF secondaryActor;
    const char *partnerPostfix;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (liveFrame->actor != 0) {
            u16 inputSize = SF.GetAlienVirtualTableEntry(liveFrame->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET)->m_lInputSize;
            if (frameSize < inputSize) {
                frameSize = inputSize;
            }
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = ExitTalk;
    case 1:
        talk->inUse = 1;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        speaker = SF.GetAlienScriptState(liveFrame->actor);
        if (speaker == NULL) {
            return SC_TERMINATE;
        }
        if (speaker->m_rThis == talk->primaryActor) {
            talk->primaryReady = 1;
        }
        speaker = SF.GetAlienScriptState(liveFrame->actor);
        if (speaker == NULL) {
            return SC_TERMINATE;
        }
        if (speaker->m_rThis == talk->secondaryActor) {
            talk->secondaryReady = 1;
        }
        if ((talk->flags & ParticipantsReady) == ParticipantsReady) {
            humanScript = "alllevels.human";
            frame->primaryScript = SF.FindScriptStateByRef(talk->primaryActor, humanScript);
            dialogue = (Alllevels_Human_StartDialogue_Frame *)pFrame->m_pNextVariables;
            dialogue->prefix = talk->prefix;
            secondaryActor = talk->secondaryActor;
            dialogue->partner = SF.FindScriptStateByRef(secondaryActor, humanScript);
            nextDialogue = (volatile Alllevels_Human_StartDialogue_Frame *)pFrame->m_pNextVariables;
            nextDialogue->speakerPostfix = talk->speakerPostfix;
            partnerPostfix = talk->partnerPostfix;
            nextDialogue->dialogueOption = 1;
            nextDialogue->partnerPostfix = partnerPostfix;
            return __ob_rt_alien_call(pSS, liveFrame->primaryScript, pFrame, 2, &Alllevels_Human_StartDialogue_fc);
        }
approach_participant:
        approachController = SF.GetAlienVirtualTableEntry(liveFrame->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET);
        if (liveFrame->actor != 0) {
            requiredSize = approachController->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < requiredSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, requiredSize);
            }
        }
        approach = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
        approach->target = pSS->m_rThis;
        approach->quickTurnByte &= ~1;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        return __ob_rt_alien_call(pSS, liveFrame->actor, pFrame, 3, approachController);
    case 2:
        frame->results = (frame->results & ~DialogueStarted) |
            (((const volatile Alllevels_Human_StartDialogue_Frame *)pFrame->m_pNextVariables)->spoken & ChildSucceeded);
        goto approach_participant;
    case 3:
        frame->results = (frame->results & ~ApproachSucceeded) |
            ((((const volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->resultByte & ChildSucceeded) * ApproachSucceeded);
        frame->pauseUntil = ScriptImports.Engine__Gettime() + talk->pauseDuration;
    case 4:
    case 5:
    case 7:
        if (!(liveFrame->pauseUntil <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.2f;
        } else {
        case 8:
            if (__ob_rt_check_timeout(pSS, ExitTalk)) {
                return 0.0f;
            }
        case ExitTalk:
            frame->usePoint = pSS->m_rThis;
            pSS->m_Flags |= SC_KEEP_RUNNING | SC_DEFER_ASYNC_CALLS;
            ScriptImports.Zusepoint__Unlock(liveFrame->usePoint);
            talk->inUse = 0;
            talk->secondaryReady = 0;
            talk->primaryReady = 0;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            break;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
