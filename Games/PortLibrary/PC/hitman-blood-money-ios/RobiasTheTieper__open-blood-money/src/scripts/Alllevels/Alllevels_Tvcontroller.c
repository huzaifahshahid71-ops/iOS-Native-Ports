#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Tvcontroller.h"

const FUNCTIONCONTROLLER Alllevels_Tvcontroller_TvDestroyedState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_TvDestroyedState_run_fc;
const STATECONTROLLER Alllevels_Tvcontroller_TvDestroyedState;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ChooseRandomAvailableChannel_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_HitmanArrivingState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_HitmanArrivingState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_HitmanArrivingState_run_fc;
const STATECONTROLLER Alllevels_Tvcontroller_HitmanArrivingState;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_TvOffState_run_fc;
const STATECONTROLLER Alllevels_Tvcontroller_TvOffState;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_IsChannelAvailable_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_root_run_fc;
const STATECONTROLLER Alllevels_Tvcontroller_root;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ChooseNextChannelState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ChooseNextChannelState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ChooseNextChannelState_run_fc;
const STATECONTROLLER Alllevels_Tvcontroller_ChooseNextChannelState;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ShowChannelState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ShowChannelState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ShowChannelState_run_fc;
const STATECONTROLLER Alllevels_Tvcontroller_ShowChannelState;
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_DeactivateCurrentChannel_fc;
f32 Alllevels_Tvcontroller_TvDestroyedState_enter(ScriptState *pSS);
void Alllevels_Tvcontroller_TvDestroyedState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_TvDestroyedState_on_tvcontroller_hmarriving(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_TvDestroyedState_on_tvcontroller_switchchannel(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_TvDestroyedState_on_tvdestroyed(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_TvDestroyedState_on_tvoff(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_TvDestroyedState_on_tvon(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_TvDestroyedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Tvcontroller_TvDestroyedState_run(ScriptState *pSS);
f32 Alllevels_Tvcontroller_root_enter(ScriptState *pSS);
f32 Alllevels_Tvcontroller_ChooseRandomAvailableChannel(ScriptState *pSS);
f32 Alllevels_Tvcontroller_HitmanArrivingState_enter(ScriptState *pSS);
f32 Alllevels_Tvcontroller_HitmanArrivingState_destroy(ScriptState *pSS);
f32 Alllevels_Tvcontroller_HitmanArrivingState_run(ScriptState *pSS);
void Alllevels_Tvcontroller_Imports(ScriptState *pSS);
f32 Alllevels_Tvcontroller_TvOffState_run(ScriptState *pSS);
f32 Alllevels_Tvcontroller_IsChannelAvailable(ScriptState *pSS);
void Alllevels_Tvcontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_on_tvcontroller_hmarriving(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_on_tvcontroller_switchchannel(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_on_tvdestroyed(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_on_tvoff(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_on_tvon(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Tvcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Tvcontroller_root_run(ScriptState *pSS);
void Alllevels_Tvcontroller_StaticImports(ScriptState *pSS);
void Alllevels_Tvcontroller_Initialize(void);
f32 Alllevels_Tvcontroller_ChooseNextChannelState_enter(ScriptState *pSS);
f32 Alllevels_Tvcontroller_ChooseNextChannelState_destroy(ScriptState *pSS);
f32 Alllevels_Tvcontroller_ChooseNextChannelState_run(ScriptState *pSS);
f32 Alllevels_Tvcontroller_ShowChannelState_enter(ScriptState *pSS);
f32 Alllevels_Tvcontroller_ShowChannelState_destroy(ScriptState *pSS);
f32 Alllevels_Tvcontroller_ShowChannelState_run(ScriptState *pSS);
f32 Alllevels_Tvcontroller_DeactivateCurrentChannel(ScriptState *pSS);
void Alllevels_Tvcontroller_UnpackResources(ScriptState *pSS);
void Alllevels_Tvcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Tvcontroller_TvDestroyedState_enter_fc = { Alllevels_Tvcontroller_TvDestroyedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_TvDestroyedState_run_fc = { Alllevels_Tvcontroller_TvDestroyedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_root_enter_fc = { Alllevels_Tvcontroller_root_enter, sizeof(Alllevels_Tvcontroller_root_enter_Frame), SC_LOCALS_SIZE(Alllevels_Tvcontroller_root_enter_Frame, channelIndex), 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ChooseRandomAvailableChannel_fc = { Alllevels_Tvcontroller_ChooseRandomAvailableChannel, sizeof(Alllevels_Tvcontroller_ChooseRandomAvailableChannel_Frame), SC_LOCALS_SIZE(Alllevels_Tvcontroller_ChooseRandomAvailableChannel_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_HitmanArrivingState_enter_fc = { Alllevels_Tvcontroller_HitmanArrivingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_HitmanArrivingState_destroy_fc = { Alllevels_Tvcontroller_HitmanArrivingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_HitmanArrivingState_run_fc = { Alllevels_Tvcontroller_HitmanArrivingState_run, sizeof(Alllevels_Tvcontroller_HitmanArrivingState_run_Frame), SC_LOCALS_SIZE(Alllevels_Tvcontroller_HitmanArrivingState_run_Frame, channelIndex), 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_TvOffState_run_fc = { Alllevels_Tvcontroller_TvOffState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_IsChannelAvailable_fc = { Alllevels_Tvcontroller_IsChannelAvailable, sizeof(Alllevels_Tvcontroller_IsChannelAvailable_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_root_run_fc = { Alllevels_Tvcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ChooseNextChannelState_enter_fc = { Alllevels_Tvcontroller_ChooseNextChannelState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ChooseNextChannelState_destroy_fc = { Alllevels_Tvcontroller_ChooseNextChannelState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ChooseNextChannelState_run_fc = { Alllevels_Tvcontroller_ChooseNextChannelState_run, sizeof(Alllevels_Tvcontroller_ChooseNextChannelState_run_Frame), SC_LOCALS_SIZE(Alllevels_Tvcontroller_ChooseNextChannelState_run_Frame, nextChannel), 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ShowChannelState_enter_fc = { Alllevels_Tvcontroller_ShowChannelState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ShowChannelState_destroy_fc = { Alllevels_Tvcontroller_ShowChannelState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_ShowChannelState_run_fc = { Alllevels_Tvcontroller_ShowChannelState_run, sizeof(Alllevels_Tvcontroller_ShowChannelState_run_Frame), SC_LOCALS_SIZE(Alllevels_Tvcontroller_ShowChannelState_run_Frame, channelIndex), 0 };
const FUNCTIONCONTROLLER Alllevels_Tvcontroller_DeactivateCurrentChannel_fc = { Alllevels_Tvcontroller_DeactivateCurrentChannel, sizeof(Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame), SC_LOCALS_SIZE(Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame, channelObject), 0 };
const STATECONTROLLER Alllevels_Tvcontroller_root = { &Alllevels_Tvcontroller_root_run_fc, &Alllevels_Tvcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER Alllevels_Tvcontroller_TvDestroyedState = { &Alllevels_Tvcontroller_TvDestroyedState_run_fc, &Alllevels_Tvcontroller_TvDestroyedState_enter_fc, 0, Alllevels_Tvcontroller_TvDestroyedState_messages, 0, 2, 1, &Alllevels_Tvcontroller_root, 0 };
const STATECONTROLLER Alllevels_Tvcontroller_HitmanArrivingState = { &Alllevels_Tvcontroller_HitmanArrivingState_run_fc, &Alllevels_Tvcontroller_HitmanArrivingState_enter_fc, &Alllevels_Tvcontroller_HitmanArrivingState_destroy_fc, 0, 0, 2, 1, &Alllevels_Tvcontroller_root, 0 };
const STATECONTROLLER Alllevels_Tvcontroller_TvOffState = { &Alllevels_Tvcontroller_TvOffState_run_fc, 0, 0, 0, 0, 2, 1, &Alllevels_Tvcontroller_root, 0 };
const STATECONTROLLER Alllevels_Tvcontroller_ChooseNextChannelState = { &Alllevels_Tvcontroller_ChooseNextChannelState_run_fc, &Alllevels_Tvcontroller_ChooseNextChannelState_enter_fc, &Alllevels_Tvcontroller_ChooseNextChannelState_destroy_fc, 0, 0, 2, 1, &Alllevels_Tvcontroller_root, 0 };
const STATECONTROLLER Alllevels_Tvcontroller_ShowChannelState = { &Alllevels_Tvcontroller_ShowChannelState_run_fc, &Alllevels_Tvcontroller_ShowChannelState_enter_fc, &Alllevels_Tvcontroller_ShowChannelState_destroy_fc, 0, 0, 2, 1, &Alllevels_Tvcontroller_root, 0 };
static const SCRIPTIMPORT Alllevels_Tvcontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Tvcontroller_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    REF activeSoundObj;
    s32 activeAudioRef;
} Alllevels_Tvcontroller_ChooseNextChannelState_Variables;
typedef char check_alllevels_tvcontroller_choosenextchannelstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Tvcontroller_ChooseNextChannelState_Variables) == 0x8) ? 1 : -1];

const SCRIPTCREATOR __ob_script_Alllevels_Tvcontroller = {
    "Alllevels_Tvcontroller",
    sizeof(Alllevels_Tvcontroller_Variables),
    sizeof(Alllevels_Tvcontroller_ChooseNextChannelState_Variables),
    &Alllevels_Tvcontroller_root,
    0,
    0,
    Alllevels_Tvcontroller_ProcessMessage,
    Alllevels_Tvcontroller_Initialize,
    Alllevels_Tvcontroller_statics,
    Alllevels_Tvcontroller_Imports,
    Alllevels_Tvcontroller_StaticImports,
    Alllevels_Tvcontroller_UnpackResources,
    Alllevels_Tvcontroller_UnpackStaticResources,
    Alllevels_Tvcontroller_properties
};


f32 Alllevels_Tvcontroller_TvDestroyedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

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

void Alllevels_Tvcontroller_TvDestroyedState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Tvcontroller_TvDestroyedState_on_tvcontroller_hmarriving(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Tvcontroller_TvDestroyedState_on_tvcontroller_switchchannel(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Tvcontroller_TvDestroyedState_on_tvdestroyed(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Tvcontroller_TvDestroyedState_on_tvoff(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Tvcontroller_TvDestroyedState_on_tvon(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Tvcontroller_TvDestroyedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_tvcontroller_switchchannel:
        Alllevels_Tvcontroller_TvDestroyedState_on_tvcontroller_switchchannel(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        Alllevels_Tvcontroller_TvDestroyedState_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_tvon:
        Alllevels_Tvcontroller_TvDestroyedState_on_tvon(pSS, msg, pData);
        return;
    case MSG_tvdestroyed:
        Alllevels_Tvcontroller_TvDestroyedState_on_tvdestroyed(pSS, msg, pData);
        return;
    case MSG_tvoff:
        Alllevels_Tvcontroller_TvDestroyedState_on_tvoff(pSS, msg, pData);
        return;
    case MSG_tvcontroller_hmarriving:
        Alllevels_Tvcontroller_TvDestroyedState_on_tvcontroller_hmarriving(pSS, msg, pData);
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

f32 Alllevels_Tvcontroller_TvDestroyedState_run(ScriptState *pSS) {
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

f32 Alllevels_Tvcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Tvcontroller_root_enter_Frame *frame;
    volatile Alllevels_Tvcontroller_root_enter_Frame *vframe;
    f32 now;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Tvcontroller_root_enter_Frame *)pFrame;
    vframe = (volatile Alllevels_Tvcontroller_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->queuedChannel = 0;
        pScriptVariables->specialChannel = 0;
        pScriptVariables->isDestroyed = 0;
        pScriptVariables->currentChannel = -1;
        now = ScriptImports.Engine__Gettime();
        pScriptVariables->channel4 = pScriptVariables->channels[4];
        pScriptVariables->channel5 = pScriptVariables->channels[5];
        pScriptVariables->channel6 = pScriptVariables->channels[6];
        pScriptVariables->channel7 = pScriptVariables->channels[7];
        pScriptVariables->channels[0] = pScriptVariables->channels[9];
        pScriptVariables->channels[1] = pScriptVariables->channels[10];
        pScriptVariables->channels[2] = pScriptVariables->channels[11];
        pScriptVariables->channels[3] = pScriptVariables->channels[12];
        pScriptVariables->hitmanArrived = 0;
        pScriptVariables->lastSwitchTime = now;
        frame->channelIndex = 0;
        for (;;) {
        case 2:
        case 5:
            if (vframe->channelIndex >= 4) {
                return __ob_rt_return(pSS);
            }
            frame->channelObject = pScriptVariables->channels[vframe->channelIndex];
            if (vframe->channelObject != 0) {
                SF.SendCommand(vframe->channelObject, MSG_deactivate, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
            case 3:
                frame->sndobjsoundobjectref = ScriptImports.Audio__Getsndobjsoundobjectref(pScriptVariables->channels[vframe->channelIndex]);
                ScriptImports.Audio__Setsoundobjectautodelete(vframe->sndobjsoundobjectref, 0);
            }
        case 4:
            frame->channelIndex = vframe->channelIndex + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Tvcontroller_ChooseRandomAvailableChannel(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 selectedChannel;
        volatile u8 channelAvailable : 1;
        volatile u8 foundChannel : 1;
        u8 : 6;
        volatile u16 attempts;
        volatile s32 candidate;
        volatile s32 channelCount;
    } RandomChannelFrame;
    typedef struct {
        LocalVarEntry header;
        u8 available : 1;
        u8 : 7;
        s32 channel;
    } ChannelCheckFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Tvcontroller_Variables *variables = pSS->m_pScriptVariables;
    RandomChannelFrame *frame = (RandomChannelFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ChannelCheckFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ChannelCheckFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->foundChannel = 0;
        frame->attempts = 0;
        frame->channelCount = 4;
        for (;;) {
        case 2:
        case 3:
retry:
            if (!frame->foundChannel && (s16)frame->attempts < 10) {
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            case 4:
                frame->attempts++;
                frame->candidate = ScriptImports.Engine__Randomrange(0, frame->channelCount - 1);
                if (frame->candidate == variables->currentChannel) {
                    continue;
                }
                ((volatile ChannelCheckFrame *)pFrame->m_pNextVariables)->channel = frame->candidate;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Tvcontroller_IsChannelAvailable_fc);
                return SC_CONTINUE;
            } else {
            case 6:
                if (!frame->foundChannel) {
                    frame->selectedChannel = -1;
                } else {
                    frame->selectedChannel = frame->candidate;
                }
                goto finish;
            }
        }
    case 5: {
        const ChannelCheckFrame *checkedChannel = (const ChannelCheckFrame *)pFrame->m_pNextVariables;
        frame->channelAvailable = checkedChannel->available;
        frame->foundChannel = frame->channelAvailable;
        goto retry;
    }
    }
finish:
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Tvcontroller_HitmanArrivingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 currentChannel2;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        currentChannel2 = pScriptVariables->currentChannel;
        pScriptVariables->specialChannel = currentChannel2;
        pScriptVariables->currentChannel = 0x63;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Tvcontroller_HitmanArrivingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Tvcontroller_HitmanArrivingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Tvcontroller_HitmanArrivingState_run_Frame *frame;
    volatile Alllevels_Tvcontroller_HitmanArrivingState_run_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Tvcontroller_HitmanArrivingState_run_Frame *)pFrame;
    vframe = (volatile Alllevels_Tvcontroller_HitmanArrivingState_run_Frame *)pFrame;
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
        frame->channelIndex = 0;
        for (;;) {
        case 2:
        case 4:
            if (vframe->channelIndex >= 4) {
                break;
            }
            frame->channelObject = ((u32 *)&pScriptVariables->channel4)[vframe->channelIndex];
            if (vframe->channelObject != 0) {
                ScriptImports.Zgeom__Hide(vframe->channelObject, 1);
            }
        case 3:
            frame->channelIndex = vframe->channelIndex + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->specialObject = pScriptVariables->channels[8];
        if (vframe->specialObject != 0) {
            ScriptImports.Zgeom__Hide(vframe->specialObject, 0);
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Tvcontroller_ChooseNextChannelState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Tvcontroller_ChooseNextChannelState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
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

void Alllevels_Tvcontroller_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->channels[4], sizeof(pScriptVariables->channels[4]));
    SF.Input(&pScriptVariables->channels[9], sizeof(pScriptVariables->channels[9]));
    SF.Input(&pScriptVariables->channels[5], sizeof(pScriptVariables->channels[5]));
    SF.Input(&pScriptVariables->channels[10], sizeof(pScriptVariables->channels[10]));
    SF.Input(&pScriptVariables->channels[6], sizeof(pScriptVariables->channels[6]));
    SF.Input(&pScriptVariables->channels[11], sizeof(pScriptVariables->channels[11]));
    SF.Input(&pScriptVariables->channels[7], sizeof(pScriptVariables->channels[7]));
    SF.Input(&pScriptVariables->channels[12], sizeof(pScriptVariables->channels[12]));
    SF.Input(&pScriptVariables->channels[8], sizeof(pScriptVariables->channels[8]));
    SF.Input(&pScriptVariables->specialSound, sizeof(pScriptVariables->specialSound));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->autoSwitch = importedValue;
}

f32 Alllevels_Tvcontroller_TvOffState_run(ScriptState *pSS) {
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

f32 Alllevels_Tvcontroller_IsChannelAvailable(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Tvcontroller_IsChannelAvailable_Frame *frame;
    volatile Alllevels_Tvcontroller_IsChannelAvailable_Frame *vframe;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Tvcontroller_IsChannelAvailable_Frame *)pFrame;
    vframe = (volatile Alllevels_Tvcontroller_IsChannelAvailable_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (((s32 *)&pScriptVariables->channel4)[vframe->channel] != 0) {
            *(s8 *)&frame->frameFlags = 1;
            break;
        }
        *(s8 *)&frame->frameFlags = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Tvcontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->needsAudioUpdate = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Tvcontroller_ShowChannelState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Tvcontroller_on_tvcontroller_hmarriving(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->channels[8]) != 0) {
        pScriptVariables->hitmanArrived = 1;
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Tvcontroller_HitmanArrivingState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void Alllevels_Tvcontroller_on_tvcontroller_switchchannel(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_tvcontroller_switchchannel_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->queuedChannel = payload->queuedChannel;
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Tvcontroller_ShowChannelState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame Alllevels_Tvcontroller_DeactivateCurrentChannel;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Tvcontroller_on_tvdestroyed_Children;

void Alllevels_Tvcontroller_on_tvdestroyed(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(Alllevels_Tvcontroller_on_tvdestroyed_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, stateFrame, 9, &Alllevels_Tvcontroller_DeactivateCurrentChannel_fc);
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Tvcontroller_TvDestroyedState;
    __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame Alllevels_Tvcontroller_DeactivateCurrentChannel;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Tvcontroller_on_tvoff_Children;

void Alllevels_Tvcontroller_on_tvoff(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(Alllevels_Tvcontroller_on_tvoff_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, stateFrame, 7, &Alllevels_Tvcontroller_DeactivateCurrentChannel_fc);
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Tvcontroller_TvOffState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Tvcontroller_on_tvon(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Tvcontroller_ShowChannelState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Tvcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_tvcontroller_switchchannel:
        Alllevels_Tvcontroller_on_tvcontroller_switchchannel(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        Alllevels_Tvcontroller_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_tvon:
        Alllevels_Tvcontroller_on_tvon(pSS, msg, pData);
        return;
    case MSG_tvdestroyed:
        Alllevels_Tvcontroller_on_tvdestroyed(pSS, msg, pData);
        return;
    case MSG_tvoff:
        Alllevels_Tvcontroller_on_tvoff(pSS, msg, pData);
        return;
    case MSG_tvcontroller_hmarriving:
        Alllevels_Tvcontroller_on_tvcontroller_hmarriving(pSS, msg, pData);
        return;
    }
    return;
}

f32 Alllevels_Tvcontroller_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(Alllevels_Tvcontroller_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Tvcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Tvcontroller_ShowChannelState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Tvcontroller_StaticImports(ScriptState *pSS) {
}

void Alllevels_Tvcontroller_Initialize(void) {
}

f32 Alllevels_Tvcontroller_ChooseNextChannelState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lastSwitchTime = ScriptImports.Engine__Gettime();
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Tvcontroller_ChooseNextChannelState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 activeSoundObject;
    Alllevels_Tvcontroller_ChooseNextChannelState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        activeSoundObject = pStateVariables->activeSoundObj;
        if (activeSoundObject == 0) {
            return __ob_rt_return(pSS);
        }
        SF.SendCommand(activeSoundObject, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pStateVariables->activeSoundObj = 0;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Tvcontroller_ChooseRandomAvailableChannel_Frame Alllevels_Tvcontroller_ChooseRandomAvailableChannel;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Tvcontroller_ChooseNextChannelState_run_Children;

f32 Alllevels_Tvcontroller_ChooseNextChannelState_run(ScriptState *pSS) {
    typedef struct {
        u32 flags;
        s32 currentChannel;
        s32 queuedChannel;
        s32 specialChannel;
        f32 lastSwitchTime;
        u8 pad14[0x10];
        REF channels[13];
        REF specialSound;
    } TvVars;
    typedef char check_tv_vars[(sizeof(void *) != 4 ||
                                   (SC_MEMBER_OFFSET(TvVars, channels[0]) == 0x24 &&
                                       SC_MEMBER_OFFSET(TvVars, specialSound) == 0x58))
            ? 1
            : -1];
    enum { FlagSpecial = 2,
        FlagAutoSwitch = 4,
        FlagForce = 8,
        ChildFrameSize = sizeof(Alllevels_Tvcontroller_ChooseNextChannelState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile LocalVarEntry *vpFrame = pFrame;
    TvVars *variables = (TvVars *)pSS->m_pScriptVariables;
    Alllevels_Tvcontroller_ChooseNextChannelState_Variables *state = pSS->m_pStateVariables;
    Alllevels_Tvcontroller_ChooseNextChannelState_run_Frame *frame = (Alllevels_Tvcontroller_ChooseNextChannelState_run_Frame *)pFrame;
    volatile Alllevels_Tvcontroller_ChooseNextChannelState_run_Frame *vframe = (volatile Alllevels_Tvcontroller_ChooseNextChannelState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            vpFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!((ScriptImports.Engine__Gettime() - 5.0f) < variables->lastSwitchTime) && !(variables->flags & FlagForce)) {
            break;
        }
        if (variables->flags & FlagSpecial) {
            state->activeSoundObj = variables->specialSound;
            state->activeAudioRef = ScriptImports.Audio__Getsndobjsoundobjectref(variables->specialSound);
            variables->queuedChannel = variables->specialChannel;
        } else {
            if (variables->channels[variables->currentChannel] != 0) {
                state->activeSoundObj = variables->channels[variables->currentChannel];
                state->activeAudioRef = ScriptImports.Audio__Getsndobjsoundobjectref(variables->channels[variables->currentChannel]);
            }
        }
        if (state->activeSoundObj != 0) {
            SF.SendCommand(state->activeSoundObj, MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            if (state->activeAudioRef != 0) {
            case 3:
            case 4:
            case 6:
                if (ScriptImports.Audio__Gettimeleft(state->activeAudioRef) <= 0.0f) {
                    if (!(variables->flags & FlagAutoSwitch) ||
                        (ScriptImports.Engine__Gettime() - 30.0f) <= variables->lastSwitchTime) {
                        goto deactivate_tv;
                    }
                }
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                pFrame->m_lFunctionIndex = 6;
                return 0.5f;
            }
        case 7:
deactivate_tv:
            SF.SendCommand(state->activeSoundObj, MSG_deactivate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        }
    case 8:
        if (variables->flags & FlagSpecial) {
            ((volatile TvVars *)variables)->flags = variables->flags & ~FlagSpecial;
            ((volatile ScriptStateChangeArguments *)vpFrame->m_pNextVariables)->target = &Alllevels_Tvcontroller_ShowChannelState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 9:
        if (variables->flags & FlagAutoSwitch) {
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Tvcontroller_ChooseRandomAvailableChannel_fc);
            return SC_CONTINUE;
        }
    case 11:
finish_cycle:
        if (variables->flags & FlagForce) {
            variables->flags &= ~FlagForce;
        }
        variables->lastSwitchTime = ScriptImports.Engine__Gettime();
        state->activeSoundObj = 0;
        break;
    case 10: {
        s32 nextChan;
        frame->nextChannel = ((volatile Alllevels_Tvcontroller_ChooseRandomAvailableChannel_Frame *)pFrame->m_pNextVariables)->selectedChannel;
        nextChan = vframe->nextChannel;
        variables->queuedChannel = nextChan;
        if (nextChan != -1) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Tvcontroller_ShowChannelState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto finish_cycle;
    }
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
    pFrame->m_lFunctionIndex = 1;
    if (SF.CheckTimeout()) {
        return 0.0f;
    }
    goto resume;
}

f32 Alllevels_Tvcontroller_ShowChannelState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Tvcontroller_ShowChannelState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Tvcontroller_ShowChannelState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Tvcontroller_ShowChannelState_run_Frame *frame;
    volatile Alllevels_Tvcontroller_ShowChannelState_run_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Tvcontroller_ShowChannelState_run_Frame *)pFrame;
    vframe = (volatile Alllevels_Tvcontroller_ShowChannelState_run_Frame *)pFrame;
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
        if (pScriptVariables->queuedChannel != pScriptVariables->currentChannel) {
            frame->channelGeom = 0;
            frame->channelIndex = 0;
            for (;;) {
            case 2:
            case 4:
                if (vframe->channelIndex >= 4) {
                    break;
                }
                frame->channelGeom = ((u32 *)&pScriptVariables->channel4)[vframe->channelIndex];
                if (vframe->channelGeom != 0) {
                    ScriptImports.Zgeom__Hide(vframe->channelGeom, 1);
                }
            case 3:
                frame->channelIndex = vframe->channelIndex + 1;
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            }
        case 5:
            frame->channelGeom = ((u32 *)&pScriptVariables->channel4)[pScriptVariables->queuedChannel];
            ScriptImports.Zgeom__Hide(vframe->channelGeom, 0);
            {
                typedef struct {
                    u32 : 3;
                    u32 needsAudioUpdate : 1;
                    u32 : 28;
                    s32 currentChannel, requestedChannel;
                } TelevisionVariables;
                TelevisionVariables *television = (TelevisionVariables *)pScriptVariables;
                television->currentChannel = television->requestedChannel;
                television->needsAudioUpdate = 1;
            }
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Tvcontroller_ChooseNextChannelState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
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

f32 Alllevels_Tvcontroller_DeactivateCurrentChannel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame *frame;
    const volatile Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame *vframe;
    u32 currentChannel;
    Alllevels_Tvcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame *)pFrame;
    vframe = (const volatile Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        currentChannel = pScriptVariables->channels[pScriptVariables->currentChannel];
        if (currentChannel != 0) {
            SF.SendCommand(currentChannel, MSG_deactivate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        frame->channelObject = ((u32 *)&pScriptVariables->channel4)[pScriptVariables->currentChannel];
        ScriptImports.Zgeom__Hide(vframe->channelObject, 1);
        pScriptVariables->currentChannel = -1;
        pScriptVariables->needsAudioUpdate = 1;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Tvcontroller_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Tvcontroller_UnpackStaticResources(ScriptState *pSS) {
}
