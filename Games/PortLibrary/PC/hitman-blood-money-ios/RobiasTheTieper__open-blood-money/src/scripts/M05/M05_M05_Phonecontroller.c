#include "openblood/decompiled.h"
#include "payloads.h"

#define M05_M05_PHONECONTROLLER_VARIABLES \
    union { \
        s32 actionFlags; \
        struct { \
            u8 isRinging : 1; \
            u8 flag0_1 : 1; \
            u8 : 6; \
            s8 maxRings; \
            u8 ringCount; \
            u8 : 8; \
        }; \
    }; \
    s32 ringSound; \
    s32 secondRingSound; \
    REF importedRefC; \
    s32 phoneArea; \
    REF witness; \
    s32 importedInt18; \
    s32 ringSoundResource; \
    REF phoneAction; \
    s32 secondSoundObject;

typedef struct {
    M05_M05_PHONECONTROLLER_VARIABLES
} M05_M05_Phonecontroller_Variables;
typedef char check_m05_m05_phonecontroller_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Phonecontroller_Variables) == 0x28) ? 1 : -1];

const FUNCTIONCONTROLLER M05_M05_Phonecontroller_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_state1_run_fc;
const STATECONTROLLER M05_M05_Phonecontroller_state1;
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_root_run_fc;
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_PhoneRingingState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_PhoneRingingState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_PhoneRingingState_run_fc;
const STATECONTROLLER M05_M05_Phonecontroller_PhoneRingingState;
const STATECONTROLLER M05_M05_Phonecontroller_root;
f32 M05_M05_Phonecontroller_root_enter(ScriptState *pSS);
void M05_M05_Phonecontroller_Imports(ScriptState *pSS);
f32 M05_M05_Phonecontroller_state1_run(ScriptState *pSS);
void M05_M05_Phonecontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Phonecontroller_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Phonecontroller_on_m05_hidephoneaction(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Phonecontroller_on_m05_phonecanringagain(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Phonecontroller_on_m05_phonestartringing(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Phonecontroller_on_m05_phonestopringing(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Phonecontroller_on_m05_showphoneaction(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Phonecontroller_on_msg_soundnotifystopped(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Phonecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Phonecontroller_root_run(ScriptState *pSS);
f32 M05_M05_Phonecontroller_PhoneRingingState_enter(ScriptState *pSS);
f32 M05_M05_Phonecontroller_PhoneRingingState_destroy(ScriptState *pSS);
f32 M05_M05_Phonecontroller_PhoneRingingState_run(ScriptState *pSS);
void M05_M05_Phonecontroller_StaticImports(ScriptState *pSS);
void M05_M05_Phonecontroller_Initialize(void);
void M05_M05_Phonecontroller_UnpackResources(ScriptState *pSS);
void M05_M05_Phonecontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M05_M05_Phonecontroller_root_enter_fc = { M05_M05_Phonecontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_state1_run_fc = { M05_M05_Phonecontroller_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_root_run_fc = { M05_M05_Phonecontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_PhoneRingingState_enter_fc = { M05_M05_Phonecontroller_PhoneRingingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_PhoneRingingState_destroy_fc = { M05_M05_Phonecontroller_PhoneRingingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Phonecontroller_PhoneRingingState_run_fc = { M05_M05_Phonecontroller_PhoneRingingState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Phonecontroller_root = { &M05_M05_Phonecontroller_root_run_fc, &M05_M05_Phonecontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M05_M05_Phonecontroller_state1 = { &M05_M05_Phonecontroller_state1_run_fc, 0, 0, 0, 0, 2, 1, &M05_M05_Phonecontroller_root, 0 };
const STATECONTROLLER M05_M05_Phonecontroller_PhoneRingingState = { &M05_M05_Phonecontroller_PhoneRingingState_run_fc, &M05_M05_Phonecontroller_PhoneRingingState_enter_fc, &M05_M05_Phonecontroller_PhoneRingingState_destroy_fc, 0, 0, 2, 1, &M05_M05_Phonecontroller_root, 0 };
static const SCRIPTIMPORT M05_M05_Phonecontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Phonecontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Phonecontroller = {
    "M05_M05_Phonecontroller",
    sizeof(M05_M05_Phonecontroller_Variables),
    0x0,
    &M05_M05_Phonecontroller_root,
    0,
    0,
    M05_M05_Phonecontroller_ProcessMessage,
    M05_M05_Phonecontroller_Initialize,
    M05_M05_Phonecontroller_statics,
    M05_M05_Phonecontroller_Imports,
    M05_M05_Phonecontroller_StaticImports,
    M05_M05_Phonecontroller_UnpackResources,
    M05_M05_Phonecontroller_UnpackStaticResources,
    M05_M05_Phonecontroller_properties
};

f32 M05_M05_Phonecontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Phonecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondRingSound = 0;
        pScriptVariables->ringSound = 0;
        pScriptVariables->flag0_1 = 1;
        pScriptVariables->isRinging = 0;
        pScriptVariables->maxRings = 0xC;
        pScriptVariables->ringCount = 0;
        SF.SendCommand(pScriptVariables->phoneAction, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Phonecontroller_Imports(ScriptState *pSS) {
    M05_M05_Phonecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->phoneArea, sizeof(pScriptVariables->phoneArea));
    SF.Input(&pScriptVariables->witness, sizeof(pScriptVariables->witness));
    SF.Input(&pScriptVariables->importedRefC, sizeof(pScriptVariables->importedRefC));
    SF.Input(&pScriptVariables->phoneAction, sizeof(pScriptVariables->phoneAction));
    SF.Input(&pScriptVariables->secondSoundObject, sizeof(pScriptVariables->secondSoundObject));
    SF.Input(&pScriptVariables->ringSoundResource, sizeof(pScriptVariables->ringSoundResource));
    SF.Input(&pScriptVariables->importedInt18, sizeof(pScriptVariables->importedInt18));
}

f32 M05_M05_Phonecontroller_state1_run(ScriptState *pSS) {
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

void M05_M05_Phonecontroller_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    u32 self;
    M05_M05_Phonecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if ((payload->area == pScriptVariables->phoneArea) && (pScriptVariables->actionFlags & 2)) {
        self = pSS->m_rThis;
        SF.SendScriptCommand(self, MSG_m05_showphoneaction, NULL, self);
    }
}

void M05_M05_Phonecontroller_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    u32 self;

    if (payload->area == ((M05_M05_Phonecontroller_Variables *)pSS->m_pScriptVariables)->phoneArea) {
        self = pSS->m_rThis;
        SF.SendScriptCommand(self, MSG_m05_hidephoneaction, NULL, self);
    }
}

void M05_M05_Phonecontroller_on_m05_hidephoneaction(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendCommand(((u32)((M05_M05_Phonecontroller_Variables *)pSS->m_pScriptVariables)->phoneAction), MSG_actionhide, NULL, pSS->m_rThis);
}

void M05_M05_Phonecontroller_on_m05_phonecanringagain(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Phonecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->flag0_1 = 1;
}

void M05_M05_Phonecontroller_on_m05_phonestartringing(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 actionFlags2;
    M05_M05_Phonecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    actionFlags2 = pScriptVariables->actionFlags;
    pScriptVariables->actionFlags = actionFlags2 & ~2;
    if (!(actionFlags2 & 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Phonecontroller_PhoneRingingState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M05_M05_Phonecontroller_on_m05_phonestopringing(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 ringSound2;
    s32 secondRingSound2;
    M05_M05_Phonecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ringSound2 = pScriptVariables->ringSound;
    if (ringSound2 != 0) {
        ScriptImports.Audio__Stopsound(ringSound2);
    }
    secondRingSound2 = pScriptVariables->secondRingSound;
    if (secondRingSound2 != 0) {
        ScriptImports.Audio__Stopsound(secondRingSound2);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Phonecontroller_state1;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M05_M05_Phonecontroller_on_m05_showphoneaction(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { PhoneRinging = 1,
        PhoneCanRing = 2 };
    M05_M05_Phonecontroller_Variables *phone = pSS->m_pScriptVariables;
    const u32 flags = phone->actionFlags;
    phone->actionFlags = flags & ~PhoneRinging;
    if (flags & PhoneCanRing) {
        const REF action = phone->phoneAction;
        const REF sender = pSS->m_rThis;
        SF.SendCommand(action, MSG_actionshow, NULL, sender);
    }
}

void M05_M05_Phonecontroller_on_msg_soundnotifystopped(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_msg_soundnotifystopped_Payload *payload = pData;
    s32 sound2;
    M05_M05_Phonecontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    sound2 = payload->sound;
    if (sound2 == pScriptVariables->ringSound) {
        pScriptVariables->ringSound = 0;
        return;
    }
    if (sound2 == pScriptVariables->secondRingSound) {
        pScriptVariables->secondRingSound = 0;
    }
}

void M05_M05_Phonecontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_checkinsideenter:
        M05_M05_Phonecontroller_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_msg_soundnotifystopped:
        M05_M05_Phonecontroller_on_msg_soundnotifystopped(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M05_M05_Phonecontroller_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_m05_phonecanringagain:
        M05_M05_Phonecontroller_on_m05_phonecanringagain(pSS, msg, pData);
        return;
    case MSG_m05_hidephoneaction:
        M05_M05_Phonecontroller_on_m05_hidephoneaction(pSS, msg, pData);
        return;
    case MSG_m05_phonestopringing:
        M05_M05_Phonecontroller_on_m05_phonestopringing(pSS, msg, pData);
        return;
    case MSG_m05_showphoneaction:
        M05_M05_Phonecontroller_on_m05_showphoneaction(pSS, msg, pData);
        return;
    case MSG_m05_phonestartringing:
        M05_M05_Phonecontroller_on_m05_phonestartringing(pSS, msg, pData);
        return;
    }
    return;
}

f32 M05_M05_Phonecontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Phonecontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Phonecontroller_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 M05_M05_Phonecontroller_PhoneRingingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;
    M05_M05_Phonecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isRinging = 1;
        self = pSS->m_rThis;
        SF.SendScriptCommand(self, MSG_m05_hidephoneaction, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
        case 2:
            SF.SendScriptCommand(pScriptVariables->witness, MSG_m05_hmcallswitness, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
            return __ob_rt_return(pSS);
        }
        return 0.0f;
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Phonecontroller_PhoneRingingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Phonecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->ringCount = 0;
        ScriptImports.Audio__Stopsound(pScriptVariables->ringSound);
        ScriptImports.Audio__Stopsound(pScriptVariables->secondRingSound);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Phonecontroller_PhoneRingingState_run(ScriptState *pSS) {
    typedef struct {
        u8 actionFlags;
        s8 maxRings;
        u8 ringCount;
        u8 unknown3;
        s32 ringSound;
        s32 secondRingSound;
        REF unknownC;
        REF callArea;
        REF witness;
        s32 unknown18;
        s32 ringSoundResource;
        s32 phoneObject;
        s32 secondSoundObject;
    } PhoneVariables;
    typedef char check_phone_variables[(sizeof(void *) != 4 || sizeof(PhoneVariables) == 0x28) ? 1 : -1];
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame;
    PhoneVariables *phone;

    pFrame = __ob_rt_frame(pSS);
    phone = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (phone->ringSound == 0) {
            const s32 sound = ScriptImports.Audio__Playsound3D(phone->ringSoundResource, phone->phoneObject);
            phone->ringSound = sound;
            ScriptImports.Audio__Setnotifytarget(pSS->m_rThis, sound);
            phone->ringCount++;
        }
        if (phone->secondRingSound == 0) {
            const s32 sound = ScriptImports.Audio__Playsound3D(phone->ringSoundResource, phone->secondSoundObject);
            phone->secondRingSound = sound;
            ScriptImports.Audio__Setnotifytarget(pSS->m_rThis, sound);
        }
        if ((s8)phone->ringCount > phone->maxRings) {
            SF.SendScriptCommand(phone->witness, MSG_m05_hmcallstimeout, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            SF.SendScriptCommand(pSS->m_rThis, MSG_m05_phonecanringagain, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Phonecontroller_state1;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 3.0f;
    case 5:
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

void M05_M05_Phonecontroller_StaticImports(ScriptState *pSS) {
}

void M05_M05_Phonecontroller_Initialize(void) {
}

void M05_M05_Phonecontroller_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Phonecontroller_UnpackStaticResources(ScriptState *pSS) {
}
