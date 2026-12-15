#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Barguest.h"
#include "Alllevels/Human.h"
#include "M11_M11_Baseguest.h"
#include "Alllevels/Civilian.h"

#define M11_USE_HEAVENBARGUEST_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_VARIABLES

typedef struct {
    M11_USE_HEAVENBARGUEST_VARIABLES
} M11_Use_Heavenbarguest_Variables;
typedef char check_m11_use_heavenbarguest_variables[(sizeof(void *) != 4 || sizeof(M11_Use_Heavenbarguest_Variables) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_CHOOSEGLASSOPTION_ARGUMENTS
    s32 result;
    s32 result2;
    s32 result3;
    s32 result4;
    s32 result5;
    s32 result6;
    f32 dialogueRoll;
    REF speaker;
    anim idleClip;
    u8 unknown3E[2];
} M11_Use_Heavenbarguest_ChooseGlassOption_Frame;
typedef char check_m11_use_heavenbarguest_chooseglassoption_frame[(sizeof(void *) != 4 || sizeof(M11_Use_Heavenbarguest_ChooseGlassOption_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_GUESTLEAVING_ARGUMENTS
    u32 guestRef;
} M11_Use_Heavenbarguest_GuestLeaving_Frame;
typedef char check_m11_use_heavenbarguest_guestleaving_frame[(sizeof(void *) != 4 || sizeof(M11_Use_Heavenbarguest_GuestLeaving_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    REF arrivingGuest;
    REF usePoint;
} M11_Use_Heavenbarguest_UseObject_Frame;
typedef char check_m11_use_heavenbarguest_useobject_frame[(sizeof(void *) != 4 || sizeof(M11_Use_Heavenbarguest_UseObject_Frame) == 0x20) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_root_enter_fc;
extern const STATECONTROLLER Alllevels_Useable_Useable_Barguest_WaitForDrinkState;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_GuestArrived_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Barguest;
extern const STATECONTROLLER Alllevels_Useable_Useable_Barguest_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_UseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Barguest_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_root_enter_fc;
const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_GuestLeaving_fc;
const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_ChooseGlassOption_fc;
const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_root_run_fc;
const STATECONTROLLER M11_Use_Heavenbarguest_root;
const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_UseObject_fc;
f32 M11_Use_Heavenbarguest_root_enter(ScriptState *pSS);
void M11_Use_Heavenbarguest_Imports(ScriptState *pSS);
f32 M11_Use_Heavenbarguest_GuestLeaving(ScriptState *pSS);
f32 M11_Use_Heavenbarguest_ChooseGlassOption(ScriptState *pSS);
f32 M11_Use_Heavenbarguest_root_run(ScriptState *pSS);
void M11_Use_Heavenbarguest_StaticImports(ScriptState *pSS);
void M11_Use_Heavenbarguest_Initialize(void);
void M11_Use_Heavenbarguest_UnpackResources(ScriptState *pSS);
void M11_Use_Heavenbarguest_UnpackStaticResources(ScriptState *pSS);
f32 M11_Use_Heavenbarguest_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_Use_Heavenbarguest_functions[] = {
    &Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M11_Use_Heavenbarguest_UseObject_fc,
    &Alllevels_Useable_Useable_Barguest_GuestArrived_fc,
    &M11_Use_Heavenbarguest_GuestLeaving_fc,
    &Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_fc,
    &M11_Use_Heavenbarguest_ChooseGlassOption_fc,
};
static const STATECONTROLLER *const M11_Use_Heavenbarguest_virtual_states[] = { &Alllevels_Useable_Useable_Barguest_WaitForDrinkState };
const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_root_enter_fc = { M11_Use_Heavenbarguest_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_GuestLeaving_fc = { M11_Use_Heavenbarguest_GuestLeaving, sizeof(M11_Use_Heavenbarguest_GuestLeaving_Frame), SC_LOCALS_SIZE(M11_Use_Heavenbarguest_GuestLeaving_Frame, guestRef), 0 };
const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_ChooseGlassOption_fc = { M11_Use_Heavenbarguest_ChooseGlassOption, sizeof(M11_Use_Heavenbarguest_ChooseGlassOption_Frame), SC_LOCALS_SIZE(M11_Use_Heavenbarguest_ChooseGlassOption_Frame, result), 0 };
const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_root_run_fc = { M11_Use_Heavenbarguest_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_Use_Heavenbarguest_UseObject_fc = { M11_Use_Heavenbarguest_UseObject, sizeof(M11_Use_Heavenbarguest_UseObject_Frame), SC_LOCALS_SIZE(M11_Use_Heavenbarguest_UseObject_Frame, arrivingGuest), 0 };
const STATECONTROLLER M11_Use_Heavenbarguest_root = { &M11_Use_Heavenbarguest_root_run_fc, &M11_Use_Heavenbarguest_root_enter_fc, 0, 0, M11_Use_Heavenbarguest_functions, 1, 3, &Alllevels_Useable_Useable_Barguest_root, 0 };
static const SCRIPTIMPORT M11_Use_Heavenbarguest_properties[] = { { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_Use_Heavenbarguest_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_Use_Heavenbarguest = {
    "M11_Use_Heavenbarguest",
    sizeof(M11_Use_Heavenbarguest_Variables),
    0x0,
    &M11_Use_Heavenbarguest_root,
    &__ob_script_Alllevels_Useable_Useable_Barguest,
    M11_Use_Heavenbarguest_virtual_states,
    0,
    M11_Use_Heavenbarguest_Initialize,
    M11_Use_Heavenbarguest_statics,
    M11_Use_Heavenbarguest_Imports,
    M11_Use_Heavenbarguest_StaticImports,
    M11_Use_Heavenbarguest_UnpackResources,
    M11_Use_Heavenbarguest_UnpackStaticResources,
    M11_Use_Heavenbarguest_properties
};

f32 M11_Use_Heavenbarguest_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Useable_Useable_Barguest_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_Use_Heavenbarguest_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Barguest_Imports(pSS);
}

f32 M11_Use_Heavenbarguest_GuestLeaving(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_Use_Heavenbarguest_GuestLeaving_Frame *frame;
    const volatile M11_Use_Heavenbarguest_GuestLeaving_Frame *vframe;
    ScriptState *alien;
    M11_M11_Baseguest_Variables *alienVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_Use_Heavenbarguest_GuestLeaving_Frame *)pFrame;
    vframe = (const volatile M11_Use_Heavenbarguest_GuestLeaving_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->guestRef = vframe->guest;
        alien = SF.GetAlienScriptState(vframe->guestRef);
        if (alien != NULL) {
            alienVariables = alien->m_pScriptVariables;
            alienVariables->flag290_1 = 0;
            break;
        }
        return SC_TERMINATE;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
} M11_Use_Heavenbarguest_ChooseGlassOption_Children;

f32 M11_Use_Heavenbarguest_ChooseGlassOption(ScriptState *pSS) {
    typedef union {
        u32 flags;
        struct {
            u32 : 1;
            u32 atBar : 1;
        } bits;
    } GuestBarFlags;
    enum { GuestAtBar = 2 };
    typedef struct {
        u8 beforeFemale[SC_MEMBER_OFFSET(Alllevels_Civilian_Variables, gender)];
        s32 female;
        GuestBarFlags barFlags;
    } BarGuestActorVariables;
    typedef char check_guest_actor_layout[(sizeof(void *) != 4 || sizeof(BarGuestActorVariables) == 0x294) ? 1 : -1];
    enum { Dialogue1 = 1,
        Dialogue2 = 2,
        Dialogue3 = 3,
        Dialogue4 = 4,
        Dialogue5 = 5,
        Dialogue6 = 6 };
    typedef struct {
        LocalVarEntry header;
        s8 option;
        REF guest;
        s32 dialogueResults[6];
        f32 dialogueRoll;
        REF speaker;
        anim idleClip;
    } GlassChoiceFrame;
    typedef char check_glass_choice_frame[(sizeof(void *) != 4 || sizeof(GlassChoiceFrame) == 0x40) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } DialogueArguments;
    typedef char check_dialogue_arguments[(sizeof(void *) != 4 || sizeof(DialogueArguments) == 0x1c) ? 1 : -1];
    enum { PlayIdle = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    GlassChoiceFrame *frame = (GlassChoiceFrame *)pFrame;
    volatile M11_Use_Heavenbarguest_ChooseGlassOption_Frame *liveFrame = (volatile M11_Use_Heavenbarguest_ChooseGlassOption_Frame *)pFrame;
    LocalVarEntry *allocated;
    ScriptState *guest;
    volatile AmbientArguments *idle;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_Use_Heavenbarguest_ChooseGlassOption_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_Use_Heavenbarguest_ChooseGlassOption_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        idle = (volatile AmbientArguments *)pFrame->m_pNextVariables;
        liveFrame->idleClip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        idle->clip = frame->idleClip;
        idle->mode = PlayIdle;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
    case 2:
        liveFrame->speaker = frame->guest;
        guest = SF.GetAlienScriptState(frame->speaker);
        if (guest == NULL) {
            return SC_TERMINATE;
        }
        if (((const BarGuestActorVariables *)guest->m_pScriptVariables)->female == 0) {
            liveFrame->dialogueRoll = ScriptImports.Engine__Random();
            if (liveFrame->dialogueRoll < 0.66f) {
                if (liveFrame->dialogueRoll < 0.33f) {
                    ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                        "/M11/Dialogue/HeavenBartenderWithGuests1/M11_HBWG1_01GM";
                    return __ob_rt_alien_call(pSS, frame->guest, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
                } else {
                    ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                        "/M11/Dialogue/HeavenBartenderWithGuests2/M11_HBWG2_01GM";
                    return __ob_rt_alien_call(pSS, frame->guest, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
                }
            } else {
                ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                    "/M11/Dialogue/HeavenBartenderWithGuests3/M11_HBWG3_01GM";
                return __ob_rt_alien_call(pSS, frame->guest, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            }
        } else {
            liveFrame->dialogueRoll = ScriptImports.Engine__Random();
            if (liveFrame->dialogueRoll < 0.66f) {
                if (liveFrame->dialogueRoll < 0.33f) {
                    ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                        "/M11/Dialogue/HeavenBartenderWithGuests4/M11_HBWG4_01GF";
                    return __ob_rt_alien_call(pSS, frame->guest, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
                } else {
                    ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                        "/M11/Dialogue/HeavenBartenderWithGuests5/M11_HBWG5_01GF";
                    return __ob_rt_alien_call(pSS, frame->guest, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
                }
            } else {
                ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                    "/M11/Dialogue/HeavenBartenderWithGuests6/M11_HBWG6_01GF";
                return __ob_rt_alien_call(pSS, frame->guest, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
            }
        }
    case 3:
        liveFrame->result = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue1;
        break;
    case 4:
        liveFrame->result2 = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue2;
        break;
    case 5:
        liveFrame->result3 = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue3;
        break;
    case 6:
        liveFrame->result4 = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue4;
        break;
    case 7:
        liveFrame->result5 = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue5;
        break;
    case 8:
        liveFrame->result6 = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue6;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_Use_Heavenbarguest_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_Use_Heavenbarguest_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Barguest_WaitForDrinkState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M11_Use_Heavenbarguest_StaticImports(ScriptState *pSS) {
}

void M11_Use_Heavenbarguest_Initialize(void) {
}

void M11_Use_Heavenbarguest_UnpackResources(ScriptState *pSS) {
}

void M11_Use_Heavenbarguest_UnpackStaticResources(ScriptState *pSS) {
}

f32 M11_Use_Heavenbarguest_UseObject(ScriptState *pSS) {
    typedef union {
        u32 flags;
        struct {
            u32 : 1;
            u32 atBar : 1;
        } bits;
    } GuestBarFlags;
    enum { GuestAtBar = 2 };
    typedef struct {
        u8 beforeFemale[SC_MEMBER_OFFSET(Alllevels_Civilian_Variables, gender)];
        s32 female;
        GuestBarFlags barFlags;
    } BarGuestActorVariables;
    typedef char check_guest_actor_layout[(sizeof(void *) != 4 || sizeof(BarGuestActorVariables) == 0x294) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile REF guest;
        volatile REF arrivingGuest;
        volatile REF usePoint;
    } UseFrame;
    typedef char check_use_frame[(sizeof(void *) != 4 || sizeof(UseFrame) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF guest;
    } GuestArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    UseFrame *frame = (UseFrame *)pFrame;
    M11_Use_Heavenbarguest_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    ScriptState *guest;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(Alllevels_Useable_Useable_Barguest_UseObject_Frame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Useable_Useable_Barguest_UseObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->arrivingGuest = frame->guest;
        guest = SF.GetAlienScriptState(frame->arrivingGuest);
        if (guest == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Dialog__Isplaying() == 0 &&
            !(((const BarGuestActorVariables *)guest->m_pScriptVariables)->barFlags.flags & GuestAtBar)) {
            guest = SF.GetAlienScriptState(frame->arrivingGuest);
            if (guest == NULL) {
                return SC_TERMINATE;
            }
            ((BarGuestActorVariables *)guest->m_pScriptVariables)->barFlags.bits.atBar = 1;
            ((volatile GuestArguments *)pFrame->m_pNextVariables)->guest = frame->guest;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Useable_Useable_Barguest_UseObject_fc);
            return SC_CONTINUE;
        }
        pSS->m_Flags |= SC_KEEP_RUNNING;
        variables->drinkServed = 0;
        variables->inUse = 0;
        frame->usePoint = pSS->m_rThis;
        variables->guestScript = 0;
        ScriptImports.Zusepoint__Unlock(frame->usePoint);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
