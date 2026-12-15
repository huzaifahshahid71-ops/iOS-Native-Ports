#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Human.h"

#define M01_M01_USEABLE_MOVIESTAR_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        u32 movieStarFlags; \
        struct { \
            u8 flag0_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 speakChancePercent; \
    s32 durationSeconds; \
    f32 endTime; \
    f32 halfTime; \
    REF crowdSpot; \
    REF movieStarActor; \
    REF starSpot; \
    char *lines[6];

typedef struct {
    M01_M01_USEABLE_MOVIESTAR_VARIABLES
} M01_M01_Useable_Moviestar_Variables;
typedef char check_m01_m01_useable_moviestar_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Moviestar_Variables) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
} M01_M01_Useable_Moviestar_TryReserveUsePoint_Frame;
typedef char check_m01_m01_useable_moviestar_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Moviestar_TryReserveUsePoint_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 flag18_1 : 1;
            u8 flag18_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 chosenLine;
    s32 lineCount;
    f32 extraWait;
    REF userScriptCopy;
    u8 unknown2C[8];
    anim idleClip;
    u8 unknown36[2];
    REF selfUsepoint;
} M01_M01_Useable_Moviestar_UseObject_Frame;
typedef char check_m01_m01_useable_moviestar_useobject_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Moviestar_UseObject_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        s32 lineIndex;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 flag14_8 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    union {
        REF speakerScript;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF target;
    const FUNCTIONCONTROLLER *callback;
} M01_M01_Useable_Moviestar_PlayOneLiner_Frame;
typedef char check_m01_m01_useable_moviestar_playoneliner_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Moviestar_PlayOneLiner_Frame) == 0x24) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnToFaceObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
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

const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_PlayOneLiner_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_root_run_fc;
const STATECONTROLLER M01_M01_Useable_Moviestar_root;
const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_UseObject_fc;
f32 M01_M01_Useable_Moviestar_root_enter(ScriptState *pSS);
void M01_M01_Useable_Moviestar_Imports(ScriptState *pSS);
f32 M01_M01_Useable_Moviestar_TryReserveUsePoint(ScriptState *pSS);
f32 M01_M01_Useable_Moviestar_PlayOneLiner(ScriptState *pSS);
f32 M01_M01_Useable_Moviestar_root_run(ScriptState *pSS);
void M01_M01_Useable_Moviestar_StaticImports(ScriptState *pSS);
void M01_M01_Useable_Moviestar_Initialize(void);
void M01_M01_Useable_Moviestar_UnpackResources(ScriptState *pSS);
void M01_M01_Useable_Moviestar_UnpackStaticResources(ScriptState *pSS);
f32 M01_M01_Useable_Moviestar_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Useable_Moviestar_functions[] = {
    &M01_M01_Useable_Moviestar_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M01_M01_Useable_Moviestar_UseObject_fc,
    &M01_M01_Useable_Moviestar_PlayOneLiner_fc,
};
enum {
    VSlot_PlayOneLiner = 7
};
const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_root_enter_fc = { M01_M01_Useable_Moviestar_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_TryReserveUsePoint_fc = { M01_M01_Useable_Moviestar_TryReserveUsePoint, sizeof(M01_M01_Useable_Moviestar_TryReserveUsePoint_Frame), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_PlayOneLiner_fc = { M01_M01_Useable_Moviestar_PlayOneLiner, sizeof(M01_M01_Useable_Moviestar_PlayOneLiner_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Moviestar_PlayOneLiner_Frame, target), 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_root_run_fc = { M01_M01_Useable_Moviestar_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Moviestar_UseObject_fc = { M01_M01_Useable_Moviestar_UseObject, sizeof(M01_M01_Useable_Moviestar_UseObject_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Moviestar_UseObject_Frame, callFlags), 0 };
static unsigned short M01_M01_Useable_Moviestar_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M01_M01_Useable_Moviestar_Variables, lines), SC_MEMBER_END(M01_M01_Useable_Moviestar_Variables, lines[5]), FIXUP_END };
const STATECONTROLLER M01_M01_Useable_Moviestar_root = { &M01_M01_Useable_Moviestar_root_run_fc, &M01_M01_Useable_Moviestar_root_enter_fc, 0, 0, M01_M01_Useable_Moviestar_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, M01_M01_Useable_Moviestar_root_strings };
static const SCRIPTIMPORT M01_M01_Useable_Moviestar_properties[] = { { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Useable_Moviestar_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Useable_Moviestar = {
    "M01_M01_Useable_Moviestar",
    sizeof(M01_M01_Useable_Moviestar_Variables),
    0x0,
    &M01_M01_Useable_Moviestar_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M01_M01_Useable_Moviestar_Initialize,
    M01_M01_Useable_Moviestar_statics,
    M01_M01_Useable_Moviestar_Imports,
    M01_M01_Useable_Moviestar_StaticImports,
    M01_M01_Useable_Moviestar_UnpackResources,
    M01_M01_Useable_Moviestar_UnpackStaticResources,
    M01_M01_Useable_Moviestar_properties
};

f32 M01_M01_Useable_Moviestar_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Useable_Moviestar_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag0_0 = 0;
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Useable_Moviestar_Imports(ScriptState *pSS) {
    M01_M01_Useable_Moviestar_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->durationSeconds, sizeof(pScriptVariables->durationSeconds));
    SF.Input(&pScriptVariables->speakChancePercent, sizeof(pScriptVariables->speakChancePercent));
    SF.Input(&pScriptVariables->movieStarActor, sizeof(pScriptVariables->movieStarActor));
    SF.Input(&pScriptVariables->crowdSpot, sizeof(pScriptVariables->crowdSpot));
    SF.Input(&pScriptVariables->starSpot, sizeof(pScriptVariables->starSpot));
}

f32 M01_M01_Useable_Moviestar_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Useable_Moviestar_TryReserveUsePoint_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Useable_Moviestar_TryReserveUsePoint_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Useable_Moviestar_PlayOneLiner(ScriptState *pSS) {
    typedef struct {
        u8 beforeChance[4];
        s32 speakChancePercent;
        u8 beforeLines[0x20 - 8];
        const char *lines[6];
    } OnelinerVariables;
    typedef struct {
        LocalVarEntry header;
        volatile s32 lineIndex;
        volatile REF speakerScript;
        s32 speechResult;
        sptr returnCode;
    } PlayOnelinerFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    } SpeakArguments;
    typedef char check_f7_layout[(sizeof(void *) != 4 || (sizeof(OnelinerVariables) == (0x20 + 24) && sizeof(PlayOnelinerFrame) == 0x24 && sizeof(SpeakArguments) == 0x1C)) ? 1 : -1];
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

f32 M01_M01_Useable_Moviestar_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Useable_Moviestar_root_enter_fc);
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

void M01_M01_Useable_Moviestar_StaticImports(ScriptState *pSS) {
}

void M01_M01_Useable_Moviestar_Initialize(void) {
}

void M01_M01_Useable_Moviestar_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Useable_Moviestar_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M01_M01_Useable_Moviestar_UseObject_Children;

f32 M01_M01_Useable_Moviestar_UseObject(ScriptState *pSS) {
    typedef struct {
        u8 beforeDuration[8];
        s32 durationSeconds;
        f32 endTime;
        f32 halfTime;
        REF crowdSpot;
        REF movieStarActor;
        REF starSpot;
        const char *lines[5];
    } MovieStarUseableVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum { UseableMoveNone } UseableMoveResult;
    typedef struct {
        LocalVarEntry header;
        volatile REF userScript;
        FlagBits8 turnFlags;
        u8 pad19[3];
        s32 chosenLine;
        s32 lineCount;
        f32 extraWait;
        volatile REF userScriptCopy;
        UseableMoveResult crowdMoveResult;
        UseableMoveResult starMoveResult;
        anim idleClip;
        u8 pad36[2];
        REF selfUsepoint;
    } MovieStarUseableFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 quickTurn;
        u8 pad16[2];
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        UseableMoveResult moveResult;
        FlagBits8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 lineIndex;
        REF speakerScript;
    } SpeakOnelinerArguments;
    typedef char check_ums_f6_layout[(sizeof(void *) != 4 || (sizeof(MovieStarUseableVariables) == 0x34 && sizeof(MovieStarUseableFrame) == 0x3C && sizeof(TurnArguments) == 0x20 && sizeof(MoveArguments) == 0x24 && sizeof(PlayAnimArguments) == 0x1C && sizeof(SpeakOnelinerArguments) == 0x1C)) ? 1 : -1];
    enum { BaseCallFrameSize = sizeof(M01_M01_Useable_Moviestar_UseObject_Children),
        SlotTurnToObject = 0xC8,
        ExitIndex = 24,
        LoopAnimation = 5 };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    MovieStarUseableVariables *vars = (MovieStarUseableVariables *)pSS->m_pScriptVariables;
    MovieStarUseableFrame *frame = (MovieStarUseableFrame *)pFrame;
    volatile MovieStarUseableFrame *vframe = frame;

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
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)turn)->target = pSS->m_rThis;
        turn->quickTurn.b0 = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 2, turnFn);
    }
    case 2:
        vframe->turnFlags.b1 = ((const TurnArguments *)pFrame->m_pNextVariables)->result.b0;
        vframe->lineCount = 0;
        vframe->idleClip = 0;
        frame->userScriptCopy = frame->userScript;
        if (frame->userScript == SF.FindScriptStateByRef(vars->movieStarActor, "alllevels.human")) {
            ScriptState *alien;
            volatile MoveArguments *move;
            frame->selfUsepoint = pSS->m_rThis;
            ScriptImports.Zusepoint__Changeprobability(vframe->selfUsepoint, 1.0f);
            alien = SF.GetAlienScriptState(frame->userScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zactor__Setmovepoolweight(alien->m_rThis, 2.0f);
            move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->starSpot;
            move->callback = NULL;
            move->flags.b0 = 0;
            return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        } else {
            volatile MoveArguments *move;
            vframe->idleClip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->crowdSpot;
            move->callback = NULL;
            move->flags.b0 = 0;
            return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
        }
    case 3: {
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        vframe->starMoveResult = ((const MoveArguments *)turn)->moveResult;
        turn->target = vars->crowdSpot;
        turn->quickTurn.b0 = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
    }
    case 4: {
        ScriptState *alien;
        volatile PlayAnimArguments *animArgs;
        vframe->turnFlags.b2 = ((const TurnArguments *)pFrame->m_pNextVariables)->result.b0;
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        vframe->idleClip = ScriptImports.Zlink__Getanim(alien->m_rThis, "/_Special/Stand_Wave");
        vars->lines[0] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_01MovStar";
        vars->lines[1] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_02MovStar";
        vars->lines[2] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_03MovStar";
        vars->lines[3] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_04MovStar";
        vars->lines[4] = "/M01/Oneliners/MovieStarMinglesWithPublic/M01_MSMWP_05MovStar";
        vframe->lineCount = 5;
        animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vframe->idleClip;
        animArgs->mode = LoopAnimation;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
    }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1.0f;
    case 6: {
        SpeakOnelinerArguments *args;
        frame->chosenLine = ScriptImports.Engine__Randomrange(0, frame->lineCount - 1);
        args = (SpeakOnelinerArguments *)pFrame->m_pNextVariables;
        args->speakerScript = frame->userScript;
        args->lineIndex = frame->chosenLine;
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayOneLiner));
        return SC_CONTINUE;
    }
    case 7: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vframe->idleClip;
        animArgs->mode = LoopAnimation;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
    }
    case 8:
    case 9:
    case 10:
    case 12:
        if (!(vars->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
        case 11:
            pFrame->m_lFunctionIndex = 12;
            return 1.0f;
        }
    case 13:
        ScriptImports.Zusepoint__Changeprobability(frame->selfUsepoint, 0.1f);
    case 23:
        pSS->m_Flags &= (u16)~SC_DEFER_ASYNC_CALLS;
        if (__ob_rt_check_timeout(pSS, ExitIndex)) {
            return 0.0f;
        }
    case ExitIndex: {
        ScriptState *alien;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zactor__Setmovepoolweight(alien->m_rThis, 1.0f);
        break;
    }
    case 14: {
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        vframe->crowdMoveResult = ((const MoveArguments *)turn)->moveResult;
        turn->target = vars->movieStarActor;
        turn->quickTurn.b0 = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 15, &Alllevels_Human_TurnToFaceObject_fc);
    }
    case 15: {
        LookAtArguments *look = (LookAtArguments *)pFrame->m_pNextVariables;
        vframe->turnFlags.b0 = ((const TurnArguments *)look)->result.b0;
        look->target = vars->movieStarActor;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 16, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
    }
    case 16: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vframe->idleClip;
        animArgs->mode = LoopAnimation;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 17, &Alllevels_Basefunc_StartAnimationSegment_fc);
    }
    case 17:
        frame->extraWait = ScriptImports.Engine__Random() * 6.0f;
    case 18:
    case 19:
    case 21: {
        f32 now = ScriptImports.Engine__Gettime();
        if (!(vars->endTime + frame->extraWait <= now)) {
            if (__ob_rt_check_timeout(pSS, 20)) {
                return 0.0f;
            }
        case 20:
            pFrame->m_lFunctionIndex = 21;
            return 1.0f;
        }
    }
    case 22:
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 23, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
