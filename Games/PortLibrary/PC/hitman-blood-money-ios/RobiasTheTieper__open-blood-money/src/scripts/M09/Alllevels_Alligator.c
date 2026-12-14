#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Alligator.h"

extern const FUNCTIONCONTROLLER Alllevels_Baseboid_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Baseboid;
extern const STATECONTROLLER Alllevels_Baseboid_root;
void Alllevels_Baseboid_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Alligator_SwimToDinnerState_run_fc;
const STATECONTROLLER Alllevels_Alligator_SwimToDinnerState;
const FUNCTIONCONTROLLER Alllevels_Alligator_SwimBackToLairState_run_fc;
const STATECONTROLLER Alllevels_Alligator_SwimBackToLairState;
const FUNCTIONCONTROLLER Alllevels_Alligator_DinnerServedState_run_fc;
const STATECONTROLLER Alllevels_Alligator_DinnerServedState;
const FUNCTIONCONTROLLER Alllevels_Alligator_DeathState_run_fc;
const STATECONTROLLER Alllevels_Alligator_DeathState;
const FUNCTIONCONTROLLER Alllevels_Alligator_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Alligator_EatChickenState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Alligator_EatChickenState_run_fc;
const STATECONTROLLER Alllevels_Alligator_EatChickenState;
const FUNCTIONCONTROLLER Alllevels_Alligator_SwimAroundState_run_fc;
const STATECONTROLLER Alllevels_Alligator_SwimAroundState;
const FUNCTIONCONTROLLER Alllevels_Alligator_root_run_fc;
const STATECONTROLLER Alllevels_Alligator_root;
const FUNCTIONCONTROLLER Alllevels_Alligator_PlayPrimaryAnimationSegment_fc;
const FUNCTIONCONTROLLER Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_fc;
const FUNCTIONCONTROLLER Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_fc;
f32 Alllevels_Alligator_SwimToDinnerState_run(ScriptState *pSS);
f32 Alllevels_Alligator_SwimBackToLairState_run(ScriptState *pSS);
void Alllevels_Alligator_SwimToDinnerState_on_dinnerisserved(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Alligator_SwimToDinnerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Alligator_DinnerServedState_run(ScriptState *pSS);
void Alllevels_Alligator_DeathState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Alligator_DeathState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Alligator_DeathState_run(ScriptState *pSS);
f32 Alllevels_Alligator_root_enter(ScriptState *pSS);
f32 Alllevels_Alligator_EatChickenState_enter(ScriptState *pSS);
void Alllevels_Alligator_EatChickenState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Alligator_EatChickenState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Alligator_EatChickenState_run(ScriptState *pSS);
void Alllevels_Alligator_Imports(ScriptState *pSS);
void Alllevels_Alligator_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Alligator_on_dinnerisserved(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Alligator_SwimAroundState_run(ScriptState *pSS);
void Alllevels_Alligator_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Alligator_root_run(ScriptState *pSS);
void Alllevels_Alligator_StaticImports(ScriptState *pSS);
void Alllevels_Alligator_Initialize(void);
void Alllevels_Alligator_UnpackResources(ScriptState *pSS);
void Alllevels_Alligator_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Alligator_PlayPrimaryAnimationSegment(ScriptState *pSS);
f32 Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone(ScriptState *pSS);
f32 Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone(ScriptState *pSS);

static const STATECONTROLLER *const Alllevels_Alligator_virtual_states[] = { &Alllevels_Alligator_DinnerServedState, &Alllevels_Alligator_DeathState };
const FUNCTIONCONTROLLER Alllevels_Alligator_SwimToDinnerState_run_fc = { Alllevels_Alligator_SwimToDinnerState_run, sizeof(Alllevels_Alligator_SwimToDinnerState_run_Frame), SC_LOCALS_SIZE(Alllevels_Alligator_SwimToDinnerState_run_Frame, basefuncScript), 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_SwimBackToLairState_run_fc = { Alllevels_Alligator_SwimBackToLairState_run, sizeof(Alllevels_Alligator_SwimBackToLairState_run_Frame), SC_LOCALS_SIZE(Alllevels_Alligator_SwimBackToLairState_run_Frame, prey), 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_DinnerServedState_run_fc = { Alllevels_Alligator_DinnerServedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_DeathState_run_fc = { Alllevels_Alligator_DeathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_root_enter_fc = { Alllevels_Alligator_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_EatChickenState_enter_fc = { Alllevels_Alligator_EatChickenState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_EatChickenState_run_fc = { Alllevels_Alligator_EatChickenState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_SwimAroundState_run_fc = { Alllevels_Alligator_SwimAroundState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_root_run_fc = { Alllevels_Alligator_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_PlayPrimaryAnimationSegment_fc = { Alllevels_Alligator_PlayPrimaryAnimationSegment, sizeof(Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_fc = { Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone, sizeof(Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_fc = { Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone, sizeof(Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame), 0, 0 };
const STATECONTROLLER Alllevels_Alligator_root = { &Alllevels_Alligator_root_run_fc, &Alllevels_Alligator_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Baseboid_root, 0 };
const STATECONTROLLER Alllevels_Alligator_SwimToDinnerState = { &Alllevels_Alligator_SwimToDinnerState_run_fc, 0, 0, Alllevels_Alligator_SwimToDinnerState_messages, 0, 3, 2, &Alllevels_Alligator_DinnerServedState, 0 };
const STATECONTROLLER Alllevels_Alligator_SwimBackToLairState = { &Alllevels_Alligator_SwimBackToLairState_run_fc, 0, 0, Alllevels_Alligator_SwimToDinnerState_messages, 0, 3, 2, &Alllevels_Alligator_DinnerServedState, 0 };
const STATECONTROLLER Alllevels_Alligator_DinnerServedState = { &Alllevels_Alligator_DinnerServedState_run_fc, 0, 0, Alllevels_Alligator_SwimToDinnerState_messages, 0, 2, 2, &Alllevels_Alligator_root, 0 };
const STATECONTROLLER Alllevels_Alligator_DeathState = { &Alllevels_Alligator_DeathState_run_fc, 0, 0, Alllevels_Alligator_DeathState_messages, 0, 2, 2, &Alllevels_Alligator_root, 0 };
const STATECONTROLLER Alllevels_Alligator_EatChickenState = { &Alllevels_Alligator_EatChickenState_run_fc, &Alllevels_Alligator_EatChickenState_enter_fc, 0, Alllevels_Alligator_EatChickenState_messages, 0, 2, 2, &Alllevels_Alligator_root, 0 };
const STATECONTROLLER Alllevels_Alligator_SwimAroundState = { &Alllevels_Alligator_SwimAroundState_run_fc, 0, 0, 0, 0, 2, 2, &Alllevels_Alligator_root, 0 };
static const SCRIPTIMPORT Alllevels_Alligator_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Alligator_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 waitingForInsideEnter : 1;
            u8 : 7;
        };
    };
} Alllevels_Alligator_EatChickenState_Variables;
typedef char check_alllevels_alligator_eatchickenstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Alligator_EatChickenState_Variables) == 0x1) ? 1 : -1];

const SCRIPTCREATOR __ob_script_Alllevels_Alligator = {
    "Alllevels_Alligator",
    sizeof(Alllevels_Alligator_Variables),
    sizeof(Alllevels_Alligator_EatChickenState_Variables),
    &Alllevels_Alligator_root,
    &__ob_script_Alllevels_Baseboid,
    Alllevels_Alligator_virtual_states,
    Alllevels_Alligator_ProcessMessage,
    Alllevels_Alligator_Initialize,
    Alllevels_Alligator_statics,
    Alllevels_Alligator_Imports,
    Alllevels_Alligator_StaticImports,
    Alllevels_Alligator_UnpackResources,
    Alllevels_Alligator_UnpackStaticResources,
    Alllevels_Alligator_properties
};


typedef union {
    Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame Alllevels_Alligator_PlayPrimaryAnimationSegment;
    Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone;
    Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Alligator_SwimToDinnerState_run_Children;

f32 Alllevels_Alligator_SwimToDinnerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Alligator_SwimToDinnerState_run_Frame *frame;
    volatile Alllevels_Alligator_SwimToDinnerState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *next3;
    LocalVarEntry *child;
    ScriptState *alien;
    f32 maxSpeed;
    f32 result;
    Alllevels_Alligator_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Alligator_SwimToDinnerState_run_Frame *)pFrame;
    vframe = (volatile Alllevels_Alligator_SwimToDinnerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Alligator_SwimToDinnerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Alligator_SwimToDinnerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        maxSpeed = 300.0f;
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enableseekref(pSS->m_rThis, pScriptVariables->prey, 1);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 10.0f, maxSpeed);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, maxSpeed);
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            {
                volatile Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame *vargs = (volatile Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame *)playback;
                vargs->clip = pScriptVariables->swimForward;
                vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
                vargs->from = 0.0f;
                vargs->to = -1.0f;
                vargs->speed = 1.0f;
            }
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Alligator_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 6:
        if (!(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->prey) <= 270.0f)) {
            result = 0.0f;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return result;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.1f;
        } else {
        case 7:
            frame->basefuncScript = SF.FindScriptStateByRef(pScriptVariables->prey, "alllevels.basefunc");
            alien = SF.GetAlienScriptState(vframe->basefuncScript);
            result = SC_TERMINATE;
            if (alien == NULL) {
                return result;
            }
            if (ScriptImports.Zhm3Actor__Activateragdoll(alien->m_rThis) == 0) {
                pScriptVariables->prey = 0;
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Alligator_SwimAroundState;
                __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 8:
            ScriptImports.Zhm3Boid__Enableseekref(pSS->m_rThis, pScriptVariables->prey, 0);
            vframe->dragTarget.x = 0.0f;
            vframe->dragTarget.y = 0.0f;
            vframe->dragTarget.z = -20.0f;
            vframe->prey = pScriptVariables->prey;
            if (!ScriptImports.Zactor__Isdead(vframe->prey)) {
                ScriptImports.Silevelcontrol__Incaccidentkill(pScriptVariables->prey);
                ScriptImports.Zhm3Actor__Die(vframe->prey);
            }
            next2 = pFrame->m_pNextVariables;
            {
                volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
                {
                    volatile Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame *vargs = (volatile Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame *)playback;
                    vargs->clip = (u16)pScriptVariables->attackAnim;
                    vargs->playbackMode = ANIMCON_StopMatching;
                    vargs->from = 0.0f;
                    vargs->to = 11.0f;
                    vargs->speed = 1.0f;
                }
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_fc);
            return SC_CONTINUE;
        }
        return result;
    case 9:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Setdragtarget(pSS->m_rThis, pScriptVariables->prey, 6, &frame->dragTarget);
        next3 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next3;
            {
                volatile Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame *vargs = (volatile Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame *)playback;
                vargs->clip = pScriptVariables->attackAnim;
                vargs->playbackMode = ANIMCON_StopMatching;
                vargs->from = 12.0f;
                vargs->to = 27.0f;
                vargs->speed = 1.0f;
            }
        }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_fc);
        return SC_CONTINUE;
    case 10:
        ((Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->shakeVictimAnim;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_fc);
        return SC_CONTINUE;
    case 11:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Alligator_SwimBackToLairState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 12:
    default:
        pFrame->m_lFunctionIndex = 1;
        result = 0.0f;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return result;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Alligator_SwimBackToLairState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile Alllevels_Alligator_SwimBackToLairState_run_Frame *drag = (volatile Alllevels_Alligator_SwimBackToLairState_run_Frame *)pFrame;
    const Alllevels_Alligator_Variables *variables = pSS->m_pScriptVariables;
    REF removedPrey;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        typedef union {
            ScriptAnimationSegmentFrame view;
            ScriptStateTransitionFrame member0;
        } ScriptAnimationSegmentFrameCover;
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptAnimationSegmentFrameCover));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptAnimationSegmentFrameCover);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame *playback =
            (volatile Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame *)pFrame->m_pNextVariables;
        playback->clip = variables->swimForward;
        playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        playback->from = 0.0f;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Alligator_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enableseekref(pSS->m_rThis, variables->lair, 1);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 10.0f, 200.0f);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 300.0f);
    case 3:
    case 4:
    case 6:
        if (!(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->lair) <= 270.0f)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.1f;
        }
    case 7:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ScriptImports.Zhm3Boid__Releasedragtarget(pSS->m_rThis, 1);
        drag->prey = variables->prey;
        ScriptImports.Zgeom__Hide(drag->prey, 1);
        ScriptImports.Zhm3Actor__Removefrommap(drag->prey);
        ScriptImports.Zhm3Boid__Enableseekref(pSS->m_rThis, variables->lair, 0);
        removedPrey = variables->prey;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_removefromwaterbox, &removedPrey, pSS->m_rThis);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Alligator_SwimAroundState;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void Alllevels_Alligator_SwimToDinnerState_on_dinnerisserved(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Alligator_SwimToDinnerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_dinnerisserved:
        Alllevels_Alligator_SwimToDinnerState_on_dinnerisserved(pSS, msg, pData);
        return;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            bHandled = 0;
            return;
        }
    }
}

f32 Alllevels_Alligator_DinnerServedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Alligator_SwimToDinnerState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void Alllevels_Alligator_DeathState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Alligator_DeathState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    Alllevels_Alligator_DeathState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Alligator_DeathState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Alligator_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ((Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->deathCrampsAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, pScriptVariables->deadAnim, ANIMCON_StopMatching | ANIMCON_Loop, 0.0f, -1.0f, 1.0f);
        pFrame->m_lFunctionIndex = 6;
        return 100000.0f;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Alligator_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Alligator_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->swimForward = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Swim_Forward");
        pScriptVariables->attackAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Attack");
        pScriptVariables->deathCrampsAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Death_Cramps");
        pScriptVariables->deadAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Dead");
        pScriptVariables->eatChicken = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Eat_Chicken");
        pScriptVariables->rollVictimAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Roll_Victim");
        pScriptVariables->shakeVictimAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Shake_Victim");
        pScriptVariables->uBOpenJawAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/UB_Open_Jaw");
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Alligator_EatChickenState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Alligator_EatChickenState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->waitingForInsideEnter = 1;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Alligator_EatChickenState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Alligator_EatChickenState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->stateFlags &= 0xFE;
}

void Alllevels_Alligator_EatChickenState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        Alllevels_Alligator_EatChickenState_on_checkinsideenter(pSS, msg, pData);
        return;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            bHandled = 0;
            return;
        }
    }
}

f32 Alllevels_Alligator_EatChickenState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        anim clip;
    } AlligatorPlayArguments;
    typedef char check_play_arguments[(sizeof(void *) != 4 || sizeof(AlligatorPlayArguments) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Alligator_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Alligator_EatChickenState_Variables *state = pSS->m_pStateVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(AlligatorPlayArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AlligatorPlayArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
    case 2:
    case 3:
    case 5:
        if (state->waitingForInsideEnter) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.1f;
        }
    case 6:
        ((Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame->m_pNextVariables)->clip = variables->eatChicken;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_fc);
        return SC_CONTINUE;
    case 7:
        state->waitingForInsideEnter = 1;
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void Alllevels_Alligator_Imports(ScriptState *pSS) {
    Alllevels_Alligator_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Baseboid_Imports(pSS);
    SF.Input(&pScriptVariables->feedingBox, sizeof(pScriptVariables->feedingBox));
    SF.Input(&pScriptVariables->waypointList, sizeof(pScriptVariables->waypointList));
    SF.Input(&pScriptVariables->lair, sizeof(pScriptVariables->lair));
}

void Alllevels_Alligator_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Alligator_DeathState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Alligator_on_dinnerisserved(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_dinnerisserved_Payload *payload = pData;
    v3 position;
    LocalVarEntry *stateFrame;
    Alllevels_Alligator_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Zgeom__Getposition(&position, payload->prey);
    if ((payload->prey != pScriptVariables->prey) && (ScriptImports.Scene__Isposinsidebox(pScriptVariables->feedingBox, &position) != 0)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Alligator_DinnerServedState;
        pScriptVariables->prey = payload->prey;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 Alllevels_Alligator_SwimAroundState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    u32 feedingBox2;
    u32 waypointList2;
    Alllevels_Alligator_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 10.0f, 100.0f);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 30.0f);
        feedingBox2 = pScriptVariables->feedingBox;
        if (feedingBox2 != 0) {
            ScriptImports.Zhm3Boid__Enablestayinbox(pSS->m_rThis, feedingBox2, 1);
            ScriptImports.Zhm3Boid__Enablewander2D(pSS->m_rThis, 0.1f, 50.0f, 20.0f, 40.0f, 1);
play_swimming_animation:
            next = pFrame->m_pNextVariables;
            {
                volatile Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame *playback = (volatile Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame *)next;
                playback->clip = pScriptVariables->swimForward;
                playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
                playback->from = 0.0f;
                playback->to = -1.0f;
                playback->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Alligator_PlayPrimaryAnimationSegment_fc);
            return SC_CONTINUE;
        }
        waypointList2 = pScriptVariables->waypointList;
        if (waypointList2 != 0) {
            ScriptImports.Zhm3Boid__Enablefollowwaypoints(pSS->m_rThis, waypointList2, 200.0f, 1, 1);
        }
        goto play_swimming_animation;
    case 2:
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 60.0f;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void Alllevels_Alligator_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordamage:
        Alllevels_Alligator_on_actordamage(pSS, msg, pData);
        return;
    case MSG_dinnerisserved:
        Alllevels_Alligator_on_dinnerisserved(pSS, msg, pData);
        return;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            bHandled = 0;
            return;
        }
    }
}

f32 Alllevels_Alligator_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Alligator_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Alligator_SwimAroundState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Alligator_StaticImports(ScriptState *pSS) {
}

void Alllevels_Alligator_Initialize(void) {
}

void Alllevels_Alligator_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Alligator_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Alligator_PlayPrimaryAnimationSegment(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame *playback;
    Alllevels_Alligator_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->primaryAnimId = 0;
        pScriptVariables->primaryAnimPlaying = 0;
        pScriptVariables->primaryAnimId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, playback->clip, playback->playbackMode, playback->from, playback->to, playback->speed);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame *playback;
    s32 playbackId;
    Alllevels_Alligator_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondaryAnimId = 0;
        pScriptVariables->secondaryAnimPlaying = 0;
        playbackId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, playback->clip, playback->playbackMode, playback->from, playback->to, playback->speed);
        pScriptVariables->secondaryAnimId = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->boidFlags & 2) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame *vframe;
    s32 playbackId;
    Alllevels_Alligator_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondaryAnimId = 0;
        pScriptVariables->secondaryAnimPlaying = 0;
        playbackId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, vframe->clip, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
        pScriptVariables->secondaryAnimId = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->boidFlags & 2) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
        }
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}
