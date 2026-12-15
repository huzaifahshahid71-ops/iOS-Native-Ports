/* PC script changes 2 and 3, M02 (You Better Watch Out...), as the Steam PC release's
   M02.dll has them. Included by scriptlibrarysdl.c; every level compiles it, and the
   records apply in M02 only (SCRIPT_LEVEL_SYMBOL, scriptpatchsdl.h). */

#include "Alllevels/Basefunc.h"
#include "M02/M02_M02_Grothobunny_Variables.h"

extern const SCRIPTCREATOR SCRIPT_LEVEL_SYMBOL(M02, __ob_script_M02_M02_Grothobunny);
extern const STATECONTROLLER SCRIPT_LEVEL_SYMBOL(M02, M02_M02_Grothobunny_SitDownState);
extern const SCRIPTCREATOR SCRIPT_LEVEL_SYMBOL(M02, __ob_script_M02_M02_Targetbunny);
void SCRIPT_LEVEL_SYMBOL(M02, M02_M02_Grothobunny_ProcessMessage)(ScriptState *pSS, ZMSG msg, void *pData);
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;

/* Change 2. M02_M02_Grothobunny_on_evm02_trygovson (PC 0x4761d, inlined into the
   script's ProcessMessage on the PS2): when the request reaches the bunny while she
   is busy, the PC asks her again 20 s later through a PC-only function (PC 0x47235,
   controller 0x64df4). It is the script's SendDelayedMessageToSelf with 20 s for its
   40 s, which her root state's enter sends the first request with: the message goes
   to her through Alllevels_Basefunc_SendDelayedMessageInFork, and its handle to
   delayedMessageThread, the forked thread, which WalkToTargetState's enter kills. On the PS2 a request
   that finds her busy is lost. */

enum {
    /* actorFlags 0x100000, which the PS2 handler tests too. */
    GROTHOBUNNY_BUSY = 0x100000
};

/* The frame of PC 0x47235 (0x20 bytes on the EE), the same as
   M02_M02_Grothobunny_SendDelayedMessageToSelf's. */
typedef struct {
    LocalVarEntry header;
    ScriptState *delayedMessageThread;
    s16 messageId;
    u8 unknown1A[2];
    s32 messageData;
} PcGrothobunny_RetryGovsonRequest_Frame;

static f32 PcGrothobunny_RetryGovsonRequest(ScriptState *pSS);

static unsigned short PcGrothobunny_RetryGovsonRequest_fc_strings[] = { FIXUP_SCRIPTSTATES,
    SC_MEMBER_OFFSET(PcGrothobunny_RetryGovsonRequest_Frame, delayedMessageThread),
    SC_MEMBER_END(PcGrothobunny_RetryGovsonRequest_Frame, delayedMessageThread), FIXUP_EVENTREFS,
    SC_MEMBER_OFFSET(PcGrothobunny_RetryGovsonRequest_Frame, messageId),
    SC_MEMBER_END(PcGrothobunny_RetryGovsonRequest_Frame, messageData), FIXUP_END };

static const FUNCTIONCONTROLLER PcGrothobunny_RetryGovsonRequest_fc = {
    PcGrothobunny_RetryGovsonRequest,
    sizeof(PcGrothobunny_RetryGovsonRequest_Frame),
    SC_LOCALS_SIZE(PcGrothobunny_RetryGovsonRequest_Frame, delayedMessageThread),
    PcGrothobunny_RetryGovsonRequest_fc_strings
};

static f32 PcGrothobunny_RetryGovsonRequest(ScriptState *pSS)
{
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PcGrothobunny_RetryGovsonRequest_Frame *frame = (PcGrothobunny_RetryGovsonRequest_Frame *)pFrame;
    M02_M02_Grothobunny_Variables *vars = pSS->m_pScriptVariables;
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame *next;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Basefunc_SendDelayedMessageInFork_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_SendDelayedMessageInFork_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->messageData = 0;
        frame->messageId = MSG_evm02_trygovson;
        next = (Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables;
        next->target = pSS->m_rThis;
        next->event.zmsg = frame->messageId;
        next->event.pData = (void *)(sptr)frame->messageData;
        next->delay = 20.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables;
        frame->delayedMessageThread = next->result;
        vars->delayedMessageThread = frame->delayedMessageThread;
        ScriptPatchNote(pSS, "evm02_trygovson again in 20 s");
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    ScriptStateTransitionFrame stateChange;
    PcGrothobunny_RetryGovsonRequest_Frame retry;
} PcGrothobunny_on_evm02_trygovson_Children;

static void PcGrothobunny_on_evm02_trygovson(ScriptState *pSS, ZMSG msg, void *pData)
{
    const M02_M02_Grothobunny_Variables *vars = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(PcGrothobunny_on_evm02_trygovson_Children));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!(vars->actorFlags & GROTHOBUNNY_BUSY) && vars->perception.level == eInterestlevel_Neutral) {
        ScriptPatchNote(pSS, "evm02_trygovson while free: sits down");
        ((ScriptStateTransitionFrame *)frame)->target = &SCRIPT_LEVEL_SYMBOL(M02, M02_M02_Grothobunny_SitDownState);
        __ob_rt_call_state(pSS, frame, 2, &__ob_rt_change_state);
    } else {
        ScriptPatchNote(pSS, "evm02_trygovson while busy (actor flags %x, perception level %d)", vars->actorFlags,
            vars->perception.level);
        __ob_rt_call_any(pSS, frame, 3, &PcGrothobunny_RetryGovsonRequest_fc);
    }
    SF.Free(frame);
}

static void (*s_pGrothobunnyMessages)(ScriptState *pSS, ZMSG msg, void *pData);

static void PcGrothobunny_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData)
{
    if (msg == MSG_evm02_trygovson) {
        PcGrothobunny_on_evm02_trygovson(pSS, msg, pData);
        return;
    }
    s_pGrothobunnyMessages(pSS, msg, pData);
}

/* Change 3. M02_M02_Targetbunny's functions table, slot 65 (OnKnockedUnconscious,
   which Alllevels_Basefunc_UnconsciousState_run calls): the PC overrides the empty
   Alllevels_Basefunc_OnKnockedUnconscious with PC 0x58920, which forbids dragging her
   unconscious body. */

static f32 PcTargetbunny_OnKnockedUnconscious(ScriptState *pSS)
{
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Disabledrag(pSS->m_rThis, pSS->m_rThis);
        ScriptPatchNote(pSS, "knocked unconscious: her body cannot be dragged");
    }
    return __ob_rt_return(pSS);
}

static const FUNCTIONCONTROLLER PcTargetbunny_OnKnockedUnconscious_fc = {
    PcTargetbunny_OnKnockedUnconscious, sizeof(LocalVarEntry), 0, 0
};

enum {
    TARGETBUNNY_ON_KNOCKED_UNCONSCIOUS_SLOT = 65
};

#define PC_M02_PATCHES \
    { SCRIPT_PATCH_SET_PC, "M02", "M02_M02_Grothobunny_on_evm02_trygovson", SCRIPT_PATCH_MESSAGES, \
        &SCRIPT_LEVEL_SYMBOL(M02, __ob_script_M02_M02_Grothobunny), 0, \
        (const void *)SCRIPT_LEVEL_SYMBOL(M02, M02_M02_Grothobunny_ProcessMessage), \
        (const void *)PcGrothobunny_ProcessMessage, (const void **)&s_pGrothobunnyMessages }, \
        { SCRIPT_PATCH_SET_PC, "M02", "M02_M02_Targetbunny OnKnockedUnconscious", SCRIPT_PATCH_FUNCTION_SLOT, \
            &SCRIPT_LEVEL_SYMBOL(M02, __ob_script_M02_M02_Targetbunny), TARGETBUNNY_ON_KNOCKED_UNCONSCIOUS_SLOT, \
            &Alllevels_Basefunc_OnKnockedUnconscious_fc, &PcTargetbunny_OnKnockedUnconscious_fc, 0 },
