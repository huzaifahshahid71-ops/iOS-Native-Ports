#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Radiocontroller.h"

const FUNCTIONCONTROLLER Alllevels_Radiocontroller_RadioDestroyedState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_RadioDestroyedState_run_fc;
const STATECONTROLLER Alllevels_Radiocontroller_RadioDestroyedState;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_ChooseRandomAvailableTrack_fc;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_HitmanArrivingState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_HitmanArrivingState_run_fc;
const STATECONTROLLER Alllevels_Radiocontroller_HitmanArrivingState;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_RadioOffState_run_fc;
const STATECONTROLLER Alllevels_Radiocontroller_RadioOffState;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_IsTrackAvailable_fc;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_ChooseNextTrackState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_ChooseNextTrackState_run_fc;
const STATECONTROLLER Alllevels_Radiocontroller_ChooseNextTrackState;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_root_run_fc;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_StopCurrentSound_fc;
const STATECONTROLLER Alllevels_Radiocontroller_root;
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_PlayTrackState_run_fc;
const STATECONTROLLER Alllevels_Radiocontroller_PlayTrackState;
f32 Alllevels_Radiocontroller_RadioDestroyedState_enter(ScriptState *pSS);
void Alllevels_Radiocontroller_RadioDestroyedState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_RadioDestroyedState_on_radiocontroller_hmarriving(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_RadioDestroyedState_on_radiocontroller_switchchannel(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_RadioDestroyedState_on_radiodestroyed(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_RadioDestroyedState_on_radiooff(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_RadioDestroyedState_on_radioon(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_RadioDestroyedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Radiocontroller_RadioDestroyedState_run(ScriptState *pSS);
f32 Alllevels_Radiocontroller_root_enter(ScriptState *pSS);
f32 Alllevels_Radiocontroller_ChooseRandomAvailableTrack(ScriptState *pSS);
f32 Alllevels_Radiocontroller_HitmanArrivingState_enter(ScriptState *pSS);
f32 Alllevels_Radiocontroller_HitmanArrivingState_run(ScriptState *pSS);
void Alllevels_Radiocontroller_Imports(ScriptState *pSS);
f32 Alllevels_Radiocontroller_RadioOffState_run(ScriptState *pSS);
f32 Alllevels_Radiocontroller_IsTrackAvailable(ScriptState *pSS);
void Alllevels_Radiocontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_on_radiocontroller_hmarriving(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_on_radiocontroller_switchchannel(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_on_radiodestroyed(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_on_radiooff(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_on_radioon(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Radiocontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Radiocontroller_ChooseNextTrackState_destroy(ScriptState *pSS);
f32 Alllevels_Radiocontroller_ChooseNextTrackState_run(ScriptState *pSS);
f32 Alllevels_Radiocontroller_root_run(ScriptState *pSS);
f32 Alllevels_Radiocontroller_StopCurrentSound(ScriptState *pSS);
void Alllevels_Radiocontroller_StaticImports(ScriptState *pSS);
void Alllevels_Radiocontroller_Initialize(void);
f32 Alllevels_Radiocontroller_PlayTrackState_run(ScriptState *pSS);
void Alllevels_Radiocontroller_UnpackResources(ScriptState *pSS);
void Alllevels_Radiocontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Radiocontroller_RadioDestroyedState_enter_fc = { Alllevels_Radiocontroller_RadioDestroyedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_RadioDestroyedState_run_fc = { Alllevels_Radiocontroller_RadioDestroyedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_root_enter_fc = { Alllevels_Radiocontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_ChooseRandomAvailableTrack_fc = { Alllevels_Radiocontroller_ChooseRandomAvailableTrack, sizeof(Alllevels_Radiocontroller_ChooseRandomAvailableTrack_Frame), SC_LOCALS_SIZE(Alllevels_Radiocontroller_ChooseRandomAvailableTrack_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_HitmanArrivingState_enter_fc = { Alllevels_Radiocontroller_HitmanArrivingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_HitmanArrivingState_run_fc = { Alllevels_Radiocontroller_HitmanArrivingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_RadioOffState_run_fc = { Alllevels_Radiocontroller_RadioOffState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_IsTrackAvailable_fc = { Alllevels_Radiocontroller_IsTrackAvailable, sizeof(Alllevels_Radiocontroller_IsTrackAvailable_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_ChooseNextTrackState_destroy_fc = { Alllevels_Radiocontroller_ChooseNextTrackState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_ChooseNextTrackState_run_fc = { Alllevels_Radiocontroller_ChooseNextTrackState_run, sizeof(Alllevels_Radiocontroller_ChooseNextTrackState_run_Frame), SC_LOCALS_SIZE(Alllevels_Radiocontroller_ChooseNextTrackState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_root_run_fc = { Alllevels_Radiocontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_StopCurrentSound_fc = { Alllevels_Radiocontroller_StopCurrentSound, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Radiocontroller_PlayTrackState_run_fc = { Alllevels_Radiocontroller_PlayTrackState_run, sizeof(Alllevels_Radiocontroller_PlayTrackState_run_Frame), SC_LOCALS_SIZE(Alllevels_Radiocontroller_PlayTrackState_run_Frame, sourceRef), 0 };
const STATECONTROLLER Alllevels_Radiocontroller_root = { &Alllevels_Radiocontroller_root_run_fc, &Alllevels_Radiocontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER Alllevels_Radiocontroller_RadioDestroyedState = { &Alllevels_Radiocontroller_RadioDestroyedState_run_fc, &Alllevels_Radiocontroller_RadioDestroyedState_enter_fc, 0, Alllevels_Radiocontroller_RadioDestroyedState_messages, 0, 2, 1, &Alllevels_Radiocontroller_root, 0 };
const STATECONTROLLER Alllevels_Radiocontroller_HitmanArrivingState = { &Alllevels_Radiocontroller_HitmanArrivingState_run_fc, &Alllevels_Radiocontroller_HitmanArrivingState_enter_fc, 0, 0, 0, 2, 1, &Alllevels_Radiocontroller_root, 0 };
const STATECONTROLLER Alllevels_Radiocontroller_RadioOffState = { &Alllevels_Radiocontroller_RadioOffState_run_fc, 0, 0, 0, 0, 2, 1, &Alllevels_Radiocontroller_root, 0 };
const STATECONTROLLER Alllevels_Radiocontroller_ChooseNextTrackState = { &Alllevels_Radiocontroller_ChooseNextTrackState_run_fc, 0, &Alllevels_Radiocontroller_ChooseNextTrackState_destroy_fc, 0, 0, 2, 1, &Alllevels_Radiocontroller_root, 0 };
const STATECONTROLLER Alllevels_Radiocontroller_PlayTrackState = { &Alllevels_Radiocontroller_PlayTrackState_run_fc, 0, 0, 0, 0, 2, 1, &Alllevels_Radiocontroller_root, 0 };
static const SCRIPTIMPORT Alllevels_Radiocontroller_properties[] = { { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Radiocontroller_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 track;
} Alllevels_Radiocontroller_ChooseNextTrackState_Variables;
typedef char check_alllevels_radiocontroller_choosenexttrackstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Radiocontroller_ChooseNextTrackState_Variables) == 0x4) ? 1 : -1];

const SCRIPTCREATOR __ob_script_Alllevels_Radiocontroller = {
    "Alllevels_Radiocontroller",
    sizeof(Alllevels_Radiocontroller_Variables),
    sizeof(Alllevels_Radiocontroller_ChooseNextTrackState_Variables),
    &Alllevels_Radiocontroller_root,
    0,
    0,
    Alllevels_Radiocontroller_ProcessMessage,
    Alllevels_Radiocontroller_Initialize,
    Alllevels_Radiocontroller_statics,
    Alllevels_Radiocontroller_Imports,
    Alllevels_Radiocontroller_StaticImports,
    Alllevels_Radiocontroller_UnpackResources,
    Alllevels_Radiocontroller_UnpackStaticResources,
    Alllevels_Radiocontroller_properties
};


f32 Alllevels_Radiocontroller_RadioDestroyedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Radiocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isDestroyed = 1;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Radiocontroller_RadioDestroyedState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Radiocontroller_RadioDestroyedState_on_radiocontroller_hmarriving(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Radiocontroller_RadioDestroyedState_on_radiocontroller_switchchannel(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Radiocontroller_RadioDestroyedState_on_radiodestroyed(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Radiocontroller_RadioDestroyedState_on_radiooff(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Radiocontroller_RadioDestroyedState_on_radioon(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Radiocontroller_RadioDestroyedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_radiocontroller_switchchannel:
        Alllevels_Radiocontroller_RadioDestroyedState_on_radiocontroller_switchchannel(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        Alllevels_Radiocontroller_RadioDestroyedState_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_radioon:
        Alllevels_Radiocontroller_RadioDestroyedState_on_radioon(pSS, msg, pData);
        return;
    case MSG_radiodestroyed:
        Alllevels_Radiocontroller_RadioDestroyedState_on_radiodestroyed(pSS, msg, pData);
        return;
    case MSG_radiooff:
        Alllevels_Radiocontroller_RadioDestroyedState_on_radiooff(pSS, msg, pData);
        return;
    case MSG_radiocontroller_hmarriving:
        Alllevels_Radiocontroller_RadioDestroyedState_on_radiocontroller_hmarriving(pSS, msg, pData);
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

f32 Alllevels_Radiocontroller_RadioDestroyedState_run(ScriptState *pSS) {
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

f32 Alllevels_Radiocontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Radiocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->trackIndex = -1;
        pScriptVariables->sound = 0;
        pScriptVariables->selectedTrack = 0;
        pScriptVariables->currentTrackIndex = 0;
        pScriptVariables->isDestroyed = 0;
        pScriptVariables->startTime = ScriptImports.Engine__Gettime();
        {
            typedef struct { s32 tracks[4]; } RadioPlaylist;
            typedef struct {
                u32 : 2;
                u32 playAlternateTracks : 1;
                u32 : 29;
                u8 unknown[0x1C];
                RadioPlaylist primary, alternate, importedAlternate, importedPrimary;
            } RadioVariables;
            RadioVariables *radio = (RadioVariables *)pScriptVariables;
            radio->primary = radio->importedPrimary;
            radio->alternate = radio->importedAlternate;
            radio->playAlternateTracks = 0;
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Radiocontroller_ChooseRandomAvailableTrack(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 selectedTrack;
        volatile u8 trackAvailable : 1;
        volatile u8 foundTrack : 1;
        u8 : 6;
        volatile u16 attempts;
        volatile s32 candidate;
        volatile s32 trackCount;
    } RandomTrackFrame;
    typedef struct {
        LocalVarEntry header;
        u8 available : 1;
        u8 : 7;
        s32 track;
    } TrackCheckFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Radiocontroller_Variables *variables = pSS->m_pScriptVariables;
    RandomTrackFrame *frame = (RandomTrackFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(TrackCheckFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(TrackCheckFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->foundTrack = 0;
        frame->attempts = 0;
        frame->trackCount = 4;
        for (;;) {
        case 2:
        case 3:
retry:
            if (!frame->foundTrack && (s16)frame->attempts < 10) {
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            case 4:
                frame->attempts++;
                frame->candidate = ScriptImports.Engine__Randomrange(0, frame->trackCount - 1);
                if (frame->candidate == variables->trackIndex) {
                    continue;
                }
                ((volatile TrackCheckFrame *)pFrame->m_pNextVariables)->track = frame->candidate;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Radiocontroller_IsTrackAvailable_fc);
                return SC_CONTINUE;
            } else {
            case 6:
                if (!frame->foundTrack) {
                    frame->selectedTrack = -1;
                } else {
                    frame->selectedTrack = frame->candidate;
                }
                goto finish;
            }
        }
    case 5: {
        const TrackCheckFrame *checkedTrack = (const TrackCheckFrame *)pFrame->m_pNextVariables;
        frame->trackAvailable = checkedTrack->available;
        frame->foundTrack = frame->trackAvailable;
        goto retry;
    }
    }
finish:
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Radiocontroller_HitmanArrivingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Radiocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->selectedTrack = 0;
        pScriptVariables->currentTrackIndex = pScriptVariables->trackIndex;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Radiocontroller_HitmanArrivingState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Radiocontroller_PlayTrackState;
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

void Alllevels_Radiocontroller_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Radiocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->importedTracks[0], sizeof(pScriptVariables->importedTracks[0]));
    SF.Input(&pScriptVariables->importedTracks[1], sizeof(pScriptVariables->importedTracks[1]));
    SF.Input(&pScriptVariables->importedTracks[2], sizeof(pScriptVariables->importedTracks[2]));
    SF.Input(&pScriptVariables->importedTracks[3], sizeof(pScriptVariables->importedTracks[3]));
    SF.Input(&pScriptVariables->arrivalResponse, sizeof(pScriptVariables->arrivalResponse));
    SF.Input(&pScriptVariables->importedAlternateTracks[1], sizeof(pScriptVariables->importedAlternateTracks[1]));
    SF.Input(&pScriptVariables->importedAlternateTracks[2], sizeof(pScriptVariables->importedAlternateTracks[2]));
    SF.Input(&pScriptVariables->importedAlternateTracks[3], sizeof(pScriptVariables->importedAlternateTracks[3]));
    SF.Input(&pScriptVariables->resourceId, sizeof(pScriptVariables->resourceId));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->timed = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->announce = importedValue;
    SF.Input(&pScriptVariables->delay, sizeof(pScriptVariables->delay));
    SF.Input(&pScriptVariables->alternateDelay, sizeof(pScriptVariables->alternateDelay));
}

f32 Alllevels_Radiocontroller_RadioOffState_run(ScriptState *pSS) {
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

f32 Alllevels_Radiocontroller_IsTrackAvailable(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Radiocontroller_IsTrackAvailable_Frame *frame;
    volatile Alllevels_Radiocontroller_IsTrackAvailable_Frame *vframe;
    Alllevels_Radiocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Radiocontroller_IsTrackAvailable_Frame *)pFrame;
    vframe = (volatile Alllevels_Radiocontroller_IsTrackAvailable_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->tracks[vframe->track] != 0) {
            *(s8 *)&frame->frameFlags = 1;
            break;
        }
        *(s8 *)&frame->frameFlags = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Radiocontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Radiocontroller_PlayTrackState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Radiocontroller_on_radiocontroller_hmarriving(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 : 2;
        u8 arrivalBroadcast : 1;
        u8 : 5;
        u8 beforeArrivalResponse[0x3F];
        u32 arrivalResponse;
    } RadioVariables;
    RadioVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (variables->arrivalResponse != 0 && !variables->arrivalBroadcast) {
        variables->arrivalBroadcast = 1;
        ((ScriptStateChangeArguments *)frame)->target = &Alllevels_Radiocontroller_HitmanArrivingState;
        __ob_rt_call_state(pSS, frame, 5, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void Alllevels_Radiocontroller_on_radiocontroller_switchchannel(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_radiocontroller_switchchannel_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    Alllevels_Radiocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->selectedTrack = payload->selectedTrack;
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Radiocontroller_PlayTrackState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Radiocontroller_on_radiodestroyed_Children;

void Alllevels_Radiocontroller_on_radiodestroyed(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(Alllevels_Radiocontroller_on_radiodestroyed_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, stateFrame, 9, &Alllevels_Radiocontroller_StopCurrentSound_fc);
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Radiocontroller_RadioDestroyedState;
    __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Radiocontroller_on_radiooff_Children;

void Alllevels_Radiocontroller_on_radiooff(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(Alllevels_Radiocontroller_on_radiooff_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, stateFrame, 7, &Alllevels_Radiocontroller_StopCurrentSound_fc);
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Radiocontroller_RadioOffState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Radiocontroller_on_radioon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Radiocontroller_PlayTrackState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Radiocontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_radiocontroller_switchchannel:
        Alllevels_Radiocontroller_on_radiocontroller_switchchannel(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        Alllevels_Radiocontroller_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_radioon:
        Alllevels_Radiocontroller_on_radioon(pSS, msg, pData);
        return;
    case MSG_radiodestroyed:
        Alllevels_Radiocontroller_on_radiodestroyed(pSS, msg, pData);
        return;
    case MSG_radiooff:
        Alllevels_Radiocontroller_on_radiooff(pSS, msg, pData);
        return;
    case MSG_radiocontroller_hmarriving:
        Alllevels_Radiocontroller_on_radiocontroller_hmarriving(pSS, msg, pData);
        return;
    }
    return;
}

f32 Alllevels_Radiocontroller_ChooseNextTrackState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 sound;
    Alllevels_Radiocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        sound = pScriptVariables->sound;
        if (sound != 0) {
            ScriptImports.Audio__Stopsound(sound);
            pScriptVariables->sound = 0;
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Radiocontroller_ChooseNextTrackState_run(ScriptState *pSS) {
    enum {
        FlagAlternateList = 1 << 2,
        FlagTimed = 1 << 3,
        FlagLoopMask = 0xC,
        FlagLoopOnce = 8,
        FlagAnnounce = 1 << 1,
    };
    typedef struct {
        union {
            s32 word;
            struct {
                u32 : 1;
                u32 announce : 1;
                u32 alternateList : 1;
                u32 timed : 1;
            } bits;
        } flags;
        REF sound;
        s32 trackIndex;
        s32 selectedTrack;
        u8 beforeDelays[4];
        f32 delay;
        f32 alternateDelay;
        f32 startTime;
        s32 tracks[4];
        s32 alternateTracks[4];
    } RadioPlayVariables;
    typedef struct {
        volatile u8 flag : 1;
    } RadioPlayFlagBits;
    typedef struct {
        LocalVarEntry header;
        RadioPlayFlagBits bits;
        u8 pad[3];
        volatile s32 candidate;
        volatile s32 nextIndex;
        volatile f32 endTime;
        f32 startTime;
    } RadioPlayFrame;
    typedef struct {
        LocalVarEntry header;
        u8 result : 1;
        u8 pad[3];
        s32 index;
        s32 value;
    } RadioCallFrame;
    typedef struct {
        LocalVarEntry header;
        s32 track;
    } RadioQueryResult;
    typedef char check_radio_play_vars[(sizeof(void *) != 4 ||
                                           SC_MEMBER_OFFSET(RadioPlayVariables, alternateTracks) == 0x30)
            ? 1
            : -1];
    enum {
        ChildSize = sizeof(ScriptStateTransitionFrame),
        ClipSeconds = 30,
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    RadioPlayVariables *variables = pSS->m_pScriptVariables;
    Alllevels_Radiocontroller_ChooseNextTrackState_Variables *state = pSS->m_pStateVariables;
    RadioPlayFrame *frame = (RadioPlayFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags.word & FlagAlternateList) {
            state->track = variables->alternateTracks[variables->trackIndex];
        } else {
            state->track = variables->tracks[variables->trackIndex];
        }
        if (state->track != 0) {
            f32 clip = ClipSeconds;
            variables->startTime = ScriptImports.Engine__Gettime();
            frame->endTime = ScriptImports.Engine__Gettime() + clip;
            variables->sound = ScriptImports.Audio__Playsound3D(state->track, pSS->m_rThis);
            if (variables->flags.word & FlagTimed) {
                frame->startTime = ScriptImports.Engine__Gettime() - clip;
            case 2:
            case 3:
wait_timed:
                if (!(ScriptImports.Audio__Gettimeleft(variables->sound) <= 0.0f) &&
                    !(frame->endTime <= ScriptImports.Engine__Gettime())) {
                    if (__ob_rt_check_timeout(pSS, 4)) {
                        return 0.0f;
                    }
                case 4:
                    pFrame->m_lFunctionIndex = 5;
                    return 0.5f;
                }
            case 6:
            case 11:
stop_sound:
                ScriptImports.Audio__Stopsound(variables->sound);
                variables->sound = 0;
next_delay:
                if (variables->flags.word & FlagAlternateList) {
                    f32 delay = variables->alternateDelay;
                    pFrame->m_lFunctionIndex = 12;
                    return delay;
                }
                {
                    f32 delay = variables->delay;
                    pFrame->m_lFunctionIndex = 13;
                    return delay;
                }
            } else {
            case 7:
            case 8:
            case 10:
                if (!(ScriptImports.Audio__Gettimeleft(variables->sound) <= 0.0f)) {
                    if (__ob_rt_check_timeout(pSS, 9)) {
                        return 0.0f;
                    }
                case 9:
                    pFrame->m_lFunctionIndex = 10;
                    return 0.5f;
                } else {
                    goto stop_sound;
                }
            }
            return 0.0f;
        }
        goto next_delay;
    case 5:
        goto wait_timed;
    case 12:
        goto advance12;
    case 13:
        goto advance13;
advance12:
advance13:
        frame->nextIndex = variables->trackIndex + 1;
        if (variables->flags.word & FlagAlternateList) {
            if (variables->alternateTracks[frame->nextIndex] == 0) {
                goto playlist_end;
            }
            variables->trackIndex = frame->nextIndex;
        }
    case 14: {
        s32 flags = variables->flags.word;
        if ((flags & FlagLoopMask) == FlagLoopOnce) {
            if (flags & FlagAnnounce) {
                ((RadioCallFrame *)pFrame->m_pNextVariables)->index = frame->nextIndex;
                __ob_rt_call(pSS, pFrame, 15, &Alllevels_Radiocontroller_IsTrackAvailable_fc);
                return SC_CONTINUE;
            }
            __ob_rt_call(pSS, pFrame, 17, &Alllevels_Radiocontroller_ChooseRandomAvailableTrack_fc);
            return SC_CONTINUE;
        }
    }
    case 16:
    case 18:
    default:
again:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 15: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        frame->bits.flag = ((RadioCallFrame *)next)->result;
        if (frame->bits.flag) {
            variables->selectedTrack = frame->nextIndex;
        } else {
            variables->selectedTrack = 0;
        }
        ((ScriptStateChangeArguments *)next)->target = &Alllevels_Radiocontroller_PlayTrackState;
        __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 17: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        s32 result;
        frame->candidate = ((RadioQueryResult *)next)->track;
        result = frame->candidate;
        variables->selectedTrack = result;
        if (result != -1) {
            ((ScriptStateChangeArguments *)next)->target = &Alllevels_Radiocontroller_PlayTrackState;
            __ob_rt_call_state(pSS, pFrame, 18, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto again;
    }
playlist_end:
        variables->trackIndex = 0;
        variables->flags.bits.alternateList = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Radiocontroller_PlayTrackState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Radiocontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Radiocontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Radiocontroller_PlayTrackState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 Alllevels_Radiocontroller_StopCurrentSound(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 sound;
    Alllevels_Radiocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        sound = pScriptVariables->sound;
        if (sound != 0) {
            ScriptImports.Audio__Stopsound(sound);
        }
        pScriptVariables->trackIndex = -1;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Radiocontroller_StaticImports(ScriptState *pSS) {
}

void Alllevels_Radiocontroller_Initialize(void) {
}

f32 Alllevels_Radiocontroller_PlayTrackState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Radiocontroller_PlayTrackState_run_Frame *frame;
    const volatile Alllevels_Radiocontroller_PlayTrackState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 radioFlags2;
    Alllevels_Radiocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Radiocontroller_PlayTrackState_run_Frame *)pFrame;
    vframe = (const volatile Alllevels_Radiocontroller_PlayTrackState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        radioFlags2 = pScriptVariables->radioFlags;
        if (radioFlags2 & 2) {
            if (radioFlags2 & 4) {
                if (pScriptVariables->trackIndex != 0) {
                } else {
play_sound:
                    frame->sourceRef = 0;
                    frame->sourceRef = ScriptImports.Audio__Playsound3D(pScriptVariables->resourceId, pSS->m_rThis);
                case 2:
                case 3:
                case 5:
                    if (!(ScriptImports.Audio__Gettimeleft(vframe->sourceRef) <= 0.0f)) {
                        if (__ob_rt_check_timeout(pSS, 4)) {
                            return 0.0f;
                        }
                    case 4:
                        pFrame->m_lFunctionIndex = 5;
                        return 0.1f;
                    } else {
                    case 6:
check_track_change:
                        if (pScriptVariables->selectedTrack != pScriptVariables->trackIndex) {
                            pScriptVariables->trackIndex = pScriptVariables->selectedTrack;
                        }
                        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Radiocontroller_ChooseNextTrackState;
                        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
                        return SC_CONTINUE;
                    }
                }
            }
            goto check_track_change;
        }
        goto play_sound;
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

void Alllevels_Radiocontroller_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Radiocontroller_UnpackStaticResources(ScriptState *pSS) {
}
