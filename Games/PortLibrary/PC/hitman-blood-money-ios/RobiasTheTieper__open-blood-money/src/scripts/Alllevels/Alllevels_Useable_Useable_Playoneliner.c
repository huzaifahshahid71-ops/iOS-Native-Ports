#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Playoneliner.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_IdleState;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_PlayOneLiner_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Playoneliner_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_UseObject_fc;
f32 Alllevels_Useable_Useable_Playoneliner_root_enter(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange(ScriptState *pSS);
void Alllevels_Useable_Useable_Playoneliner_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playoneliner_PlayOneLiner(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playoneliner_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Playoneliner_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Playoneliner_Initialize(void);
void Alllevels_Useable_Useable_Playoneliner_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Playoneliner_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playoneliner_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Playoneliner_functions[] = {
    &Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Playoneliner_UseObject_fc,
    &Alllevels_Useable_Useable_Playoneliner_PlayOneLiner_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_root_enter_fc = { Alllevels_Useable_Useable_Playoneliner_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange_fc = { Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange, sizeof(Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_PlayOneLiner_fc = { Alllevels_Useable_Useable_Playoneliner_PlayOneLiner, sizeof(Alllevels_Useable_Useable_Playoneliner_PlayOneLiner_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playoneliner_PlayOneLiner_Frame, target), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_root_run_fc = { Alllevels_Useable_Useable_Playoneliner_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playoneliner_UseObject_fc = { Alllevels_Useable_Useable_Playoneliner_UseObject, sizeof(Alllevels_Useable_Useable_Playoneliner_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playoneliner_UseObject_Frame, callFlags), 0 };
static unsigned short Alllevels_Useable_Useable_Playoneliner_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Playoneliner_Variables, onelinerName0), SC_MEMBER_END(Alllevels_Useable_Useable_Playoneliner_Variables, activeLines[3]), FIXUP_END };
const STATECONTROLLER Alllevels_Useable_Useable_Playoneliner_root = { &Alllevels_Useable_Useable_Playoneliner_root_run_fc, &Alllevels_Useable_Useable_Playoneliner_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Playoneliner_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, Alllevels_Useable_Useable_Playoneliner_root_strings };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Playoneliner_properties[] = { { SIT_STRING, 1 }, { SIT_STRING, 1 }, { SIT_STRING, 1 }, { SIT_STRING, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Playoneliner_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playoneliner = {
    "Alllevels_Useable_Useable_Playoneliner",
    sizeof(Alllevels_Useable_Useable_Playoneliner_Variables),
    0x0,
    &Alllevels_Useable_Useable_Playoneliner_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Playoneliner_Initialize,
    Alllevels_Useable_Useable_Playoneliner_statics,
    Alllevels_Useable_Useable_Playoneliner_Imports,
    Alllevels_Useable_Useable_Playoneliner_StaticImports,
    Alllevels_Useable_Useable_Playoneliner_UnpackResources,
    Alllevels_Useable_Useable_Playoneliner_UnpackStaticResources,
    Alllevels_Useable_Useable_Playoneliner_properties
};

f32 Alllevels_Useable_Useable_Playoneliner_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playoneliner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->onelinerPlayed = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange_Frame *frame;
    Alllevels_Useable_Useable_Playoneliner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->playingSource = (u32)pScriptVariables->volume < 0x65U;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Playoneliner_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Playoneliner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->onelinerName0, sizeof(pScriptVariables->onelinerName0));
    SF.Input(&pScriptVariables->onelinerName1, sizeof(pScriptVariables->onelinerName1));
    SF.Input(&pScriptVariables->onelinerName2, sizeof(pScriptVariables->onelinerName2));
    SF.Input(&pScriptVariables->onelinerName3, sizeof(pScriptVariables->onelinerName3));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->randomLine = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->allowOverlap = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->faceUsepoint = importedValue;
    SF.Input(&pScriptVariables->volume, sizeof(pScriptVariables->volume));
    SF.Input(&pScriptVariables->chance, sizeof(pScriptVariables->chance));
}

f32 Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_Frame *frame;
    const volatile Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_Frame *vframe;
    Alllevels_Useable_Useable_Playoneliner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile Alllevels_Useable_Useable_Playoneliner_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->flags & 2) {
            frame->result = 0;
            break;
        }
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        ScriptImports.Zusepoint__Relocate(vframe->m_rThis);
        pScriptVariables->onelinerPlayed = 1;
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Playoneliner_PlayOneLiner(ScriptState *pSS) {
    typedef struct {
        u32 flags;
        s32 volume;
        s32 chance;
        const char *configuredLines[4];
        const char *availableLines[4];
    } OneLinerVariables;
    typedef struct {
        LocalVarEntry header;
        s32 lineIndex;
        REF speaker;
        union {
            u8 volumeFlags;
            struct {
                u8 localVolumeChecked : 1;
                u8 : 7;
            };
        };
        s32 alienSource;
        s32 playingSource;
    } OneLinerPlayback;
    typedef struct {
        LocalVarEntry header;
        s32 playingSource;
        const char *line;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        u8 changeVolume : 1;
        u8 : 7;
    } VolumeCheck;
    enum { AllowOverlap = 1,
        UseAlienPlayback = 8,
        AlienVolumeChecked = 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const OneLinerVariables *variables = pSS->m_pScriptVariables;
    OneLinerPlayback *playback = (OneLinerPlayback *)pFrame;
    const volatile OneLinerPlayback *saved = playback;
    ScriptState *speaker;
    f32 roll;
    s32 changeVolume;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(SpeechArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SpeechArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        roll = ScriptImports.Engine__Random();
        if ((f32)variables->chance < roll * 100.0f) {
            break;
        }
        playback->playingSource = 0;
        if (variables->flags & UseAlienPlayback) {
            if (!(variables->flags & AllowOverlap)) {
            case 2:
            case 3:
            case 5:
                speaker = SF.GetAlienScriptState(saved->speaker);
                if (speaker == NULL) {
                    return SC_TERMINATE;
                }
                if (ScriptImports.Zhm3Actor__Isspeechplaying(speaker->m_rThis)) {
                    if (__ob_rt_check_timeout(pSS, 4)) {
                        return 0.0f;
                    }
                case 4:
                    pFrame->m_lFunctionIndex = 5;
                    return 0.2f;
                }
            }
        case 6:
            pSS->m_Flags |= SC_KEEP_RUNNING;
            ((SpeechArguments *)pFrame->m_pNextVariables)->line = variables->availableLines[saved->lineIndex];
            return __ob_rt_alien_call(pSS, playback->speaker, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
        } else {
            if (!(variables->flags & AllowOverlap)) {
            case 9:
            case 10:
            case 12:
                speaker = SF.GetAlienScriptState(saved->speaker);
                if (speaker == NULL) {
                    return SC_TERMINATE;
                }
                if (ScriptImports.Zhm3Actor__Isspeechplaying(speaker->m_rThis)) {
                    if (__ob_rt_check_timeout(pSS, 11)) {
                        return 0.0f;
                    }
                case 11:
                    pFrame->m_lFunctionIndex = 12;
                    return 0.2f;
                }
            }
        case 13:
            pSS->m_Flags |= SC_KEEP_RUNNING;
            speaker = SF.GetAlienScriptState(playback->speaker);
            if (speaker == NULL) {
                return SC_TERMINATE;
            }
            playback->playingSource = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                speaker->m_rThis, variables->availableLines[playback->lineIndex]);
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange_fc);
            return SC_CONTINUE;
        }
    case 7:
        playback->alienSource = ((const SpeechArguments *)pFrame->m_pNextVariables)->playingSource;
        playback->playingSource = saved->alienSource;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Useable_Useable_Playoneliner_IsVolumeInRange_fc);
        return SC_CONTINUE;
    case 8:
        ((volatile OneLinerPlayback *)playback)->volumeFlags = (playback->volumeFlags & ~AlienVolumeChecked) |
            (((const VolumeCheck *)pFrame->m_pNextVariables)->changeVolume * AlienVolumeChecked);
        changeVolume = playback->volumeFlags & AlienVolumeChecked;
        goto apply_volume;
    case 14:
        ((volatile OneLinerPlayback *)playback)->localVolumeChecked =
            ((const VolumeCheck *)pFrame->m_pNextVariables)->changeVolume;
        changeVolume = saved->localVolumeChecked;
        goto apply_volume;
apply_volume:
        if (changeVolume && playback->playingSource != 0) {
            ScriptImports.Audio__Setvolume(saved->playingSource, variables->volume);
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        goto cleanup;
    }
cleanup:
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Playoneliner_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Playoneliner_root_enter_fc);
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

void Alllevels_Useable_Useable_Playoneliner_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Playoneliner_Initialize(void) {
}

void Alllevels_Useable_Useable_Playoneliner_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Playoneliner_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Playoneliner_UseObject(ScriptState *pSS) {
    enum {
        BaseNextVariablesSize = sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame),
        SlotPlayLine = 7,
        FlagRandomLine = 4,
        FlagFaceUsepoint = 8,
    };
    typedef struct {
        union {
            u32 word;
            struct {
                u32 bit0 : 1;
                u32 locked : 1;
                u32 randomLine : 1;
                u32 faceUsepoint : 1;
                u32 rest : 28;
            } bits;
        } flags;
        u8 pad04[8];
        const char *lines[4];
        const char *activeLines[4];
    } PlayOnelinerVars;
    typedef struct {
        LocalVarEntry header;
        REF actor;
        struct {
            u8 turned : 1;
            u8 rest : 7;
        } turnFlags;
        u8 pad19[3];
        s32 lineIndex;
        s32 nextIndex;
        s32 chosenIndex;
        s32 lineCount;
        REF selfRef;
        anim idleAnim;
        u8 pad32[2];
    } PlayOnelinerFrame;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        s32 mode;
        anim clip;
    } StandAnimArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        s32 lineIndex;
        REF actor;
    } PlayLineArgs;
    typedef char check_vars[(sizeof(void *) != 4 ||
                                SC_MEMBER_OFFSET(PlayOnelinerVars, activeLines[0]) == 0x1C)
            ? 1
            : -1];
    typedef char check_frame[(sizeof(void *) != 4 ||
                                 SC_MEMBER_OFFSET(PlayOnelinerFrame, idleAnim) == 0x30)
            ? 1
            : -1];

    u16 maxSize = BaseNextVariablesSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PlayOnelinerVars *variables = (PlayOnelinerVars *)pSS->m_pScriptVariables;
    volatile PlayOnelinerFrame *vframe = (volatile PlayOnelinerFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 need;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (vframe->actor != 0) {
            need = SF.GetAlienVirtualTableEntry(vframe->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET)->m_lInputSize;
            if (maxSize < need) {
                maxSize = need;
            }
        }
        need = SC_VIRTUAL_FUNCTION(pSS, SlotPlayLine)->m_lInputSize;
        if (maxSize < need) {
            maxSize = need;
        }
        pFrame->m_pNextVariables = SF.Alloc(maxSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = maxSize;
        pFrame->m_lExitFunctionIndex = 15;
    }
    case 1:
        if (variables->flags.word & FlagFaceUsepoint) {
            const FUNCTIONCONTROLLER *fc = SF.GetAlienVirtualTableEntry(vframe->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET);
            if (vframe->actor != 0) {
                u16 need = fc->m_lInputSize;
                if (pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            {
                volatile Alllevels_Basefunc_CopyActorToReference_Frame *args = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
                args->target = pSS->m_rThis;
                args->quickTurn = 0;
                ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
                return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 2, fc);
            }
        }
build_lines:
        vframe->lineCount = 0;
        if (!ScriptImports.Istring__Isempty(variables->lines[0])) {
            variables->activeLines[vframe->lineCount] = variables->lines[0];
            vframe->lineCount++;
        }
        if (!ScriptImports.Istring__Isempty(variables->lines[1])) {
            variables->activeLines[vframe->lineCount] = variables->lines[1];
            vframe->lineCount++;
        }
        if (!ScriptImports.Istring__Isempty(variables->lines[2])) {
            variables->activeLines[vframe->lineCount] = variables->lines[2];
            vframe->lineCount++;
        }
        if (!ScriptImports.Istring__Isempty(variables->lines[3])) {
            variables->activeLines[vframe->lineCount] = variables->lines[3];
            vframe->lineCount++;
        }
        if ((variables->flags.word & FlagFaceUsepoint) || vframe->lineCount >= 2) {
            volatile StandAnimArgs *args = (volatile StandAnimArgs *)pFrame->m_pNextVariables;
            vframe->idleAnim = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->clip = vframe->idleAnim;
            args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        }
    case 3:
        if (variables->flags.word & FlagRandomLine) {
            vframe->chosenIndex = ScriptImports.Engine__Randomrange(0, vframe->lineCount - 1);
            {
                volatile PlayLineArgs *args = (volatile PlayLineArgs *)pFrame->m_pNextVariables;
                args->actor = vframe->actor;
                args->lineIndex = vframe->chosenIndex;
                __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, SlotPlayLine));
                return SC_CONTINUE;
            }
        }
        vframe->lineIndex = 0;
    case 5:
    case 13:
next_line:
        if (vframe->lineIndex < vframe->lineCount) {
            volatile PlayLineArgs *args = (volatile PlayLineArgs *)pFrame->m_pNextVariables;
            args->actor = vframe->actor;
            args->lineIndex = vframe->lineIndex;
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, SlotPlayLine));
            return SC_CONTINUE;
        }
    case 4:
    case 14:
done_lines:
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (__ob_rt_check_timeout(pSS, 15)) {
            return 0.0f;
        }
    case 15:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        variables->flags.bits.locked = 0;
        vframe->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->selfRef);
        break;
    case 2:
        vframe->turnFlags.turned = ((const Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->result;
        goto build_lines;
    case 6:
        vframe->nextIndex = vframe->lineIndex + 1;
        if (vframe->nextIndex < vframe->lineCount &&
            ScriptImports.Istring__Isempty(variables->activeLines[vframe->nextIndex]) == 0) {
            if (variables->flags.word & FlagFaceUsepoint) {
            case 7:
            case 8:
            case 10: {
                ScriptState *actorState = SF.GetAlienScriptState(vframe->actor);
                if (actorState == NULL) {
                    return SC_TERMINATE;
                }
                if (ScriptImports.Zhm3Actor__Isspeechplaying(actorState->m_rThis)) {
                    if (__ob_rt_check_timeout(pSS, 9)) {
                        return 0.0f;
                    }
                case 9:
                    pFrame->m_lFunctionIndex = 10;
                    return 0.2f;
                }
            }
            }
        case 11:
        case 12:
            vframe->lineIndex++;
            if (__ob_rt_check_timeout(pSS, 13)) {
                return 0.0f;
            }
            goto next_line;
        }
        goto done_lines;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
