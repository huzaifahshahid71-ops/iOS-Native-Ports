#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Human.h"
#include "Alllevels/Civilian.h"

#define M01_M01_USEABLE_TOURISTONELINER_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 onelinerFlags; \
        struct { \
            u8 flag0_0 : 1; \
            u8 isReserved : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 speakChancePercent; \
    s32 durationSeconds; \
    f32 endTime; \
    f32 halfTime; \
    char *lines[6];

typedef struct {
    M01_M01_USEABLE_TOURISTONELINER_VARIABLES
} M01_M01_Useable_Touristoneliner_Variables;
typedef char check_m01_m01_useable_touristoneliner_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Touristoneliner_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} M01_M01_Useable_Touristoneliner_TryReserveUsePoint_Frame;
typedef char check_m01_m01_useable_touristoneliner_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Touristoneliner_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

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
    s32 chosenLine;
    s32 lineCount;
    REF userScriptCopy;
    anim idleClip;
    u8 unknown2A[2];
    REF selfUsepoint;
} M01_M01_Useable_Touristoneliner_UseObject_Frame;
typedef char check_m01_m01_useable_touristoneliner_useobject_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Touristoneliner_UseObject_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        s32 lineIndex;
        struct {
            u8 : 8;
            u8 flag14_8 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 unknown18;
    REF speechResult;
    s32 returnCode;
} M01_M01_Useable_Touristoneliner_PlayOneLiner_Frame;
typedef char check_m01_m01_useable_touristoneliner_playoneliner_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Touristoneliner_PlayOneLiner_Frame) == 0x24) ? 1 : -1];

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

const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_PlayOneLiner_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_root_run_fc;
const STATECONTROLLER M01_M01_Useable_Touristoneliner_root;
const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_UseObject_fc;
f32 M01_M01_Useable_Touristoneliner_root_enter(ScriptState *pSS);
void M01_M01_Useable_Touristoneliner_Imports(ScriptState *pSS);
f32 M01_M01_Useable_Touristoneliner_TryReserveUsePoint(ScriptState *pSS);
f32 M01_M01_Useable_Touristoneliner_PlayOneLiner(ScriptState *pSS);
f32 M01_M01_Useable_Touristoneliner_root_run(ScriptState *pSS);
void M01_M01_Useable_Touristoneliner_StaticImports(ScriptState *pSS);
void M01_M01_Useable_Touristoneliner_Initialize(void);
void M01_M01_Useable_Touristoneliner_UnpackResources(ScriptState *pSS);
void M01_M01_Useable_Touristoneliner_UnpackStaticResources(ScriptState *pSS);
f32 M01_M01_Useable_Touristoneliner_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Useable_Touristoneliner_functions[] = {
    &M01_M01_Useable_Touristoneliner_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M01_M01_Useable_Touristoneliner_UseObject_fc,
    &M01_M01_Useable_Touristoneliner_PlayOneLiner_fc,
};
enum {
    VSlot_PlayOneLiner = 7
};
const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_root_enter_fc = { M01_M01_Useable_Touristoneliner_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_TryReserveUsePoint_fc = { M01_M01_Useable_Touristoneliner_TryReserveUsePoint, sizeof(M01_M01_Useable_Touristoneliner_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Touristoneliner_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_PlayOneLiner_fc = { M01_M01_Useable_Touristoneliner_PlayOneLiner, sizeof(M01_M01_Useable_Touristoneliner_PlayOneLiner_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Touristoneliner_PlayOneLiner_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_root_run_fc = { M01_M01_Useable_Touristoneliner_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Touristoneliner_UseObject_fc = { M01_M01_Useable_Touristoneliner_UseObject, sizeof(M01_M01_Useable_Touristoneliner_UseObject_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Touristoneliner_UseObject_Frame, callFlags), 0 };
static unsigned short M01_M01_Useable_Touristoneliner_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M01_M01_Useable_Touristoneliner_Variables, lines), SC_MEMBER_END(M01_M01_Useable_Touristoneliner_Variables, lines[5]), FIXUP_END };
const STATECONTROLLER M01_M01_Useable_Touristoneliner_root = { &M01_M01_Useable_Touristoneliner_root_run_fc, &M01_M01_Useable_Touristoneliner_root_enter_fc, 0, 0, M01_M01_Useable_Touristoneliner_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, M01_M01_Useable_Touristoneliner_root_strings };
static const SCRIPTIMPORT M01_M01_Useable_Touristoneliner_properties[] = { { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Useable_Touristoneliner_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Useable_Touristoneliner = {
    "M01_M01_Useable_Touristoneliner",
    sizeof(M01_M01_Useable_Touristoneliner_Variables),
    0x0,
    &M01_M01_Useable_Touristoneliner_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M01_M01_Useable_Touristoneliner_Initialize,
    M01_M01_Useable_Touristoneliner_statics,
    M01_M01_Useable_Touristoneliner_Imports,
    M01_M01_Useable_Touristoneliner_StaticImports,
    M01_M01_Useable_Touristoneliner_UnpackResources,
    M01_M01_Useable_Touristoneliner_UnpackStaticResources,
    M01_M01_Useable_Touristoneliner_properties
};

f32 M01_M01_Useable_Touristoneliner_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Useable_Touristoneliner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isReserved = 0;
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Useable_Touristoneliner_Imports(ScriptState *pSS) {
    u8 importedValue;
    M01_M01_Useable_Touristoneliner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->durationSeconds, sizeof(pScriptVariables->durationSeconds));
    SF.Input(&pScriptVariables->speakChancePercent, sizeof(pScriptVariables->speakChancePercent));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag0_0 = importedValue;
}

f32 M01_M01_Useable_Touristoneliner_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Useable_Touristoneliner_TryReserveUsePoint_Frame *frame;
    const volatile M01_M01_Useable_Touristoneliner_TryReserveUsePoint_Frame *vframe;
    M01_M01_Useable_Touristoneliner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Useable_Touristoneliner_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile M01_M01_Useable_Touristoneliner_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->onelinerFlags & 2) {
            frame->result = 0;
            break;
        }
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        ScriptImports.Zusepoint__Relocate(vframe->m_rThis);
        pScriptVariables->isReserved = 1;
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Useable_Touristoneliner_PlayOneLiner(ScriptState *pSS) {
    typedef struct {
        u8 beforeChance[4];
        s32 speakChancePercent;
        u8 beforeLines[0x14 - 8];
        const char *lines[6];
    } OnelinerVariables;
    typedef struct {
        LocalVarEntry header;
        volatile s32 lineIndex;
        volatile REF speakerScript;
        s32 speechResult;
        s32 returnCode;
    } PlayOnelinerFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    } SpeakArguments;
    typedef char check_f7_layout[(sizeof(void *) != 4 || (sizeof(OnelinerVariables) == (0x14 + 24) && sizeof(PlayOnelinerFrame) == 0x24 && sizeof(SpeakArguments) == 0x1C)) ? 1 : -1];
    enum { InAlienSpeechFlag = 0x400 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const OnelinerVariables *vars = (const OnelinerVariables *)pSS->m_pScriptVariables;
    PlayOnelinerFrame *frame = (PlayOnelinerFrame *)pFrame;
    volatile PlayOnelinerFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(SpeakArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SpeakArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        f32 roll = ScriptImports.Engine__Random() * 100.0f;
        if ((f32)vars->speakChancePercent < roll) {
            break;
        }
        frame->returnCode = 0;
    }
    case 2:
    case 3:
    case 5: {
        ScriptState *alien = SF.GetAlienScriptState(frame->speakerScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Zhm3Actor__Isspeechplaying(alien->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.2f;
        }
    }
    case 6:
        pSS->m_Flags |= InAlienSpeechFlag;
        ((SpeakArguments *)pFrame->m_pNextVariables)->speechPath = vars->lines[frame->lineIndex];
        return __ob_rt_alien_call(pSS, frame->speakerScript, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
    case 7:
        frame->speechResult = ((const SpeakArguments *)pFrame->m_pNextVariables)->result;
        pSS->m_Flags &= (u16)~InAlienSpeechFlag;
        frame->returnCode = vframe->speechResult;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Useable_Touristoneliner_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Useable_Touristoneliner_root_enter_fc);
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

void M01_M01_Useable_Touristoneliner_StaticImports(ScriptState *pSS) {
}

void M01_M01_Useable_Touristoneliner_Initialize(void) {
}

void M01_M01_Useable_Touristoneliner_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Useable_Touristoneliner_UnpackStaticResources(ScriptState *pSS) {
}

f32 M01_M01_Useable_Touristoneliner_UseObject(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord useableFlags;
        u8 pad04[4];
        s32 durationSeconds;
        f32 endTime;
        f32 halfTime;
        const char *lines[6];
    } TouristOnelinerVariables;
    typedef struct {
        u8 beforeGender[SC_MEMBER_OFFSET(Alllevels_Civilian_Variables, gender)];
        s32 isFemale;
    } AlienTouristVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile REF userScript;
        FlagBits8 turnResult;
        u8 pad19[3];
        s32 chosenLine;
        s32 lineCount;
        volatile REF userScriptCopy;
        anim idleClip;
        u8 pad2A[2];
        REF selfUsepoint;
    } TouristOnelinerFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 quickTurn;
        u8 pad16[2];
        f32 tolerance;
        REF target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 lineIndex;
        REF speakerScript;
    } SpeakOnelinerArguments;
    typedef char check_uto_f6_layout[(sizeof(void *) != 4 || (sizeof(TouristOnelinerVariables) == 0x2C && sizeof(AlienTouristVariables) == 0x290 && sizeof(TouristOnelinerFrame) == 0x30 && sizeof(TurnArguments) == 0x20 && sizeof(PlayAnimArguments) == 0x1C && sizeof(SpeakOnelinerArguments) == 0x1C)) ? 1 : -1];
    enum { BaseCallFrameSize = sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame),
        SlotTurnToObject = 0xC8,
        ExitIndex = 16,
        LoopAnimation = 5 };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TouristOnelinerVariables *vars = (TouristOnelinerVariables *)pSS->m_pScriptVariables;
    TouristOnelinerFrame *frame = (TouristOnelinerFrame *)pFrame;
    volatile TouristOnelinerFrame *vframe = frame;
    ScriptState *alien;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 vSize;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->userScript != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        vSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayOneLiner)->m_lInputSize;
        if (frameSize < vSize) {
            frameSize = vSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = ExitIndex;
    }
    case 1: {
        const FUNCTIONCONTROLLER *turnFn;
        volatile TurnArguments *turn;
        vars->halfTime = ScriptImports.Engine__Gettime() + (f32)(vars->durationSeconds / 2);
        vars->endTime = ScriptImports.Engine__Gettime() + (f32)vars->durationSeconds;
        turnFn = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject);
        if (frame->userScript != 0) {
            u16 need = turnFn->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < need) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
            }
        }
        turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = pSS->m_rThis;
        turn->quickTurn.b0 = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 2, turnFn);
    }
    case 2: {
        volatile PlayAnimArguments *animArgs;
        vframe->turnResult.b0 = ((const TurnArguments *)pFrame->m_pNextVariables)->result.b0;
        vframe->lineCount = 0;
        vframe->idleClip = 0;
        frame->userScriptCopy = frame->userScript;
        if (vars->useableFlags.bits.b0) {
            alien = SF.GetAlienScriptState(frame->userScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zactor__Setmovepoolweight(alien->m_rThis, 2.0f);
            frame->idleClip = ScriptImports.Zlink__Getanim(alien->m_rThis, "/_Special/Stand_Wave");
            vars->lines[0] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_01MovStar";
            vars->lines[1] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_02MovStar";
            vars->lines[2] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_03MovStar";
            vars->lines[3] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_04MovStar";
            vars->lines[4] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_05MovStar";
            vframe->lineCount = 5;
        } else {
            alien = SF.GetAlienScriptState(frame->userScriptCopy);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            if (((const AlienTouristVariables *)alien->m_pScriptVariables)->isFemale == 0) {
                vframe->idleClip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
                vars->lines[0] = "/M01/Oneliners/MaleTouristIdles/M01_MTI_01CTM";
                vars->lines[1] = "/M01/Oneliners/MaleTouristIdles/M01_MTI_02CTM";
                vars->lines[2] = "/M01/Oneliners/MaleTouristIdles/M01_MTI_03CTM";
                vars->lines[3] = "/M01/Oneliners/MaleTouristIdles/M01_MTI_04CTM";
                vars->lines[4] = "/M01/Oneliners/MaleTouristIdles/M01_MTI_05CTM";
                vars->lines[5] = "/M01/Oneliners/MaleTouristIdles/M01_MTI_06CTM";
                vframe->lineCount = 6;
            } else {
                vframe->idleClip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
                vars->lines[0] = "/M01/Oneliners/FemaleTouristIdles/M01_FTI_01CTF";
                vars->lines[1] = "/M01/Oneliners/FemaleTouristIdles/M01_FTI_02CTF";
                vars->lines[2] = "/M01/Oneliners/FemaleTouristIdles/M01_FTI_03CTF";
                vars->lines[3] = "/M01/Oneliners/FemaleTouristIdles/M01_FTI_04CTF";
                vars->lines[4] = "/M01/Oneliners/FemaleTouristIdles/M01_FTI_05CTF";
                vframe->lineCount = 5;
            }
        }
        animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vframe->idleClip;
        animArgs->mode = LoopAnimation;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
    }
    case 3:
    case 4:
    case 5:
    case 7:
        if (!(vars->halfTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 1.0f;
        }
    case 8: {
        SpeakOnelinerArguments *args;
        frame->chosenLine = ScriptImports.Engine__Randomrange(0, frame->lineCount - 1);
        args = (SpeakOnelinerArguments *)pFrame->m_pNextVariables;
        args->speakerScript = frame->userScript;
        args->lineIndex = frame->chosenLine;
        __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayOneLiner));
        return SC_CONTINUE;
    }
    case 9: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vframe->idleClip;
        animArgs->mode = LoopAnimation;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
    }
    case 10:
    case 11:
    case 12:
    case 14:
        if (!(vars->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 13)) {
                return 0.0f;
            }
        case 13:
            pFrame->m_lFunctionIndex = 14;
            return 1.0f;
        }
    case 15:
        pSS->m_Flags &= (u16)~SC_DEFER_ASYNC_CALLS;
        if (__ob_rt_check_timeout(pSS, ExitIndex)) {
            return 0.0f;
        }
    case ExitIndex: {
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zactor__Setmovepoolweight(alien->m_rThis, 1.0f);
        vars->useableFlags.bits.b1 = 0;
        frame->selfUsepoint = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->selfUsepoint);
        break;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
