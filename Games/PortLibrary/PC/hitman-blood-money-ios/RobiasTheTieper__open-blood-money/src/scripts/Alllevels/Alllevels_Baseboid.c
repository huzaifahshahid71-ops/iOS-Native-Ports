#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "payloads.h"
#include "Alllevels/Baseboid.h"

extern REF Alllevels_Baseboid_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Baseboid_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc;
const FUNCTIONCONTROLLER Alllevels_Baseboid_root_run_fc;
const STATECONTROLLER Alllevels_Baseboid_root;
f32 Alllevels_Baseboid_root_enter(ScriptState *pSS);
void Alllevels_Baseboid_Imports(ScriptState *pSS);
void Alllevels_Baseboid_on_message_803(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Baseboid_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
#ifdef ALLLEVELS_BASEBOID_ANIM_HELPERS_IN_BASEBOID
f32 Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone(ScriptState *pSS);
f32 Alllevels_Baseboid_PlayPrimaryAnimationSegment(ScriptState *pSS);
f32 Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone(ScriptState *pSS);
f32 Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone(ScriptState *pSS);
#endif
f32 Alllevels_Baseboid_root_run(ScriptState *pSS);
void Alllevels_Baseboid_StaticImports(ScriptState *pSS);
void Alllevels_Baseboid_Initialize(void);
void Alllevels_Baseboid_UnpackResources(ScriptState *pSS);
void Alllevels_Baseboid_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Baseboid_root_enter_fc = { Alllevels_Baseboid_root_enter, sizeof(LocalVarEntry), 0, 0 };
#ifdef ALLLEVELS_BASEBOID_ANIM_HELPERS_IN_BASEBOID
const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_fc = { Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone, sizeof(Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc = { Alllevels_Baseboid_PlayPrimaryAnimationSegment, sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_fc = { Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone, sizeof(Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc = { Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone, sizeof(Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame), 0, 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Baseboid_root_run_fc = { Alllevels_Baseboid_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER Alllevels_Baseboid_root = { &Alllevels_Baseboid_root_run_fc, &Alllevels_Baseboid_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
extern REF Alllevels_Baseboid_savedHitman;
static const SAVEGAMESTATICS Alllevels_Baseboid_statics[] = { { SGST_RAW, sizeof(Alllevels_Baseboid_savedHitman), &Alllevels_Baseboid_savedHitman }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Baseboid = {
    "Alllevels_Baseboid",
    sizeof(Alllevels_Baseboid_Variables),
    0x0,
    &Alllevels_Baseboid_root,
    0,
    0,
    Alllevels_Baseboid_ProcessMessage,
    Alllevels_Baseboid_Initialize,
    Alllevels_Baseboid_statics,
    Alllevels_Baseboid_Imports,
    Alllevels_Baseboid_StaticImports,
    Alllevels_Baseboid_UnpackResources,
    Alllevels_Baseboid_UnpackStaticResources,
    0
};

f32 Alllevels_Baseboid_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Baseboid_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->secondaryAnimPlaying = 1;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Baseboid_Imports(ScriptState *pSS) {
}

void Alllevels_Baseboid_on_message_803(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_lnkanimend_Payload *payload = pData;
    s32 endedAnimId;
    Alllevels_Baseboid_Variables *vars;

    vars = pSS->m_pScriptVariables;
    endedAnimId = payload->animId;
    if (vars->primaryAnimId == endedAnimId) {
        vars->primaryAnimPlaying = 1;
        return;
    }
    if (vars->secondaryAnimId == endedAnimId) {
        vars->secondaryAnimPlaying = 1;
    }
}

void Alllevels_Baseboid_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Baseboid_on_message_803(pSS, msg, pData);
        return;
    }
}

#ifdef ALLLEVELS_BASEBOID_ANIM_HELPERS_IN_BASEBOID
f32 Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *frame;
    const volatile Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *vframe;
    s32 playbackId;
    Alllevels_Baseboid_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *)pFrame;
    vframe = (const volatile Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondaryAnimId = 0;
        pScriptVariables->secondaryAnimPlaying = 0;
        playbackId = ScriptImports.Zlink__Playaniminterpolated(pSS->m_rThis, vframe->clip, &frame->position, &frame->direction, vframe->landingTime, vframe->start, vframe->end, vframe->speed, vframe->playbackMode);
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

f32 Alllevels_Baseboid_PlayPrimaryAnimationSegment(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *playback;
    Alllevels_Baseboid_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)pFrame;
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

f32 Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame *playback;
    s32 playbackId;
    Alllevels_Baseboid_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame *)pFrame;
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

f32 Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame *vframe;
    s32 playbackId;
    Alllevels_Baseboid_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame;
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
#endif

f32 Alllevels_Baseboid_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Baseboid_root_enter_fc);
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
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Baseboid_StaticImports(ScriptState *pSS) {
}

void Alllevels_Baseboid_Initialize(void) {
    Alllevels_Baseboid_savedHitman = ScriptImports.Silevelcontrol__Gethitman();
}

void Alllevels_Baseboid_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Baseboid_UnpackStaticResources(ScriptState *pSS) {
}
