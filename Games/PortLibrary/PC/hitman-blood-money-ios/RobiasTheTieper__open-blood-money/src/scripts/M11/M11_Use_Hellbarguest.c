#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Barguest.h"
#include "Alllevels/Human.h"
#include "M11_M11_Baseguest.h"
#include "Alllevels/Civilian.h"

#define M11_USE_HELLBARGUEST_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_VARIABLES \
    REF activationTarget;

typedef struct {
    M11_USE_HELLBARGUEST_VARIABLES
} M11_Use_Hellbarguest_Variables;
typedef char check_m11_use_hellbarguest_variables[(sizeof(void *) != 4 || sizeof(M11_Use_Hellbarguest_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_CHOOSEGLASSOPTION_ARGUMENTS
    s32 dialogue1Result;
    s32 dialogue3Result;
    s32 dialogue2Result;
    s32 dialogue4Result;
    f32 dialogueRoll;
    REF speaker;
    anim idleClip;
    u8 unknown36[2];
} M11_Use_Hellbarguest_ChooseGlassOption_Frame;
typedef char check_m11_use_hellbarguest_chooseglassoption_frame[(sizeof(void *) != 4 || sizeof(M11_Use_Hellbarguest_ChooseGlassOption_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_GUESTLEAVING_ARGUMENTS
    u32 guestRef;
} M11_Use_Hellbarguest_GuestLeaving_Frame;
typedef char check_m11_use_hellbarguest_guestleaving_frame[(sizeof(void *) != 4 || sizeof(M11_Use_Hellbarguest_GuestLeaving_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    REF arrivingGuest;
    REF usePoint;
} M11_Use_Hellbarguest_UseObject_Frame;
typedef char check_m11_use_hellbarguest_useobject_frame[(sizeof(void *) != 4 || sizeof(M11_Use_Hellbarguest_UseObject_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_PLAYDRINKANIMATION_ARGUMENTS
    s16 spitKeyframe;
    u8 unknown1A[2];
    REF spitter;
    anim complainClip;
    u8 unknown22[2];
} M11_Use_Hellbarguest_PlayDrinkAnimation_Frame;
typedef char check_m11_use_hellbarguest_playdrinkanimation_frame[(sizeof(void *) != 4 || sizeof(M11_Use_Hellbarguest_PlayDrinkAnimation_Frame) == 0x24) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_root_enter_fc;
extern const STATECONTROLLER Alllevels_Useable_Useable_Barguest_WaitForDrinkState;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_fc;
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

const FUNCTIONCONTROLLER M11_Use_Hellbarguest_root_enter_fc;
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_PlayDrinkAnimation_fc;
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_GuestLeaving_fc;
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_ChooseGlassOption_fc;
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_root_run_fc;
const STATECONTROLLER M11_Use_Hellbarguest_root;
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_UseObject_fc;
f32 M11_Use_Hellbarguest_root_enter(ScriptState *pSS);
void M11_Use_Hellbarguest_Imports(ScriptState *pSS);
f32 M11_Use_Hellbarguest_PlayDrinkAnimation(ScriptState *pSS);
f32 M11_Use_Hellbarguest_GuestLeaving(ScriptState *pSS);
f32 M11_Use_Hellbarguest_ChooseGlassOption(ScriptState *pSS);
f32 M11_Use_Hellbarguest_root_run(ScriptState *pSS);
void M11_Use_Hellbarguest_StaticImports(ScriptState *pSS);
void M11_Use_Hellbarguest_Initialize(void);
void M11_Use_Hellbarguest_UnpackResources(ScriptState *pSS);
void M11_Use_Hellbarguest_UnpackStaticResources(ScriptState *pSS);
f32 M11_Use_Hellbarguest_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_Use_Hellbarguest_functions[] = {
    &Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M11_Use_Hellbarguest_UseObject_fc,
    &Alllevels_Useable_Useable_Barguest_GuestArrived_fc,
    &M11_Use_Hellbarguest_GuestLeaving_fc,
    &M11_Use_Hellbarguest_PlayDrinkAnimation_fc,
    &M11_Use_Hellbarguest_ChooseGlassOption_fc,
};
static const STATECONTROLLER *const M11_Use_Hellbarguest_virtual_states[] = { &Alllevels_Useable_Useable_Barguest_WaitForDrinkState };
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_root_enter_fc = { M11_Use_Hellbarguest_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_PlayDrinkAnimation_fc = { M11_Use_Hellbarguest_PlayDrinkAnimation, sizeof(M11_Use_Hellbarguest_PlayDrinkAnimation_Frame), SC_LOCALS_SIZE(M11_Use_Hellbarguest_PlayDrinkAnimation_Frame, spitKeyframe), 0 };
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_GuestLeaving_fc = { M11_Use_Hellbarguest_GuestLeaving, sizeof(M11_Use_Hellbarguest_GuestLeaving_Frame), SC_LOCALS_SIZE(M11_Use_Hellbarguest_GuestLeaving_Frame, guestRef), 0 };
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_ChooseGlassOption_fc = { M11_Use_Hellbarguest_ChooseGlassOption, sizeof(M11_Use_Hellbarguest_ChooseGlassOption_Frame), SC_LOCALS_SIZE(M11_Use_Hellbarguest_ChooseGlassOption_Frame, dialogue1Result), 0 };
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_root_run_fc = { M11_Use_Hellbarguest_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_Use_Hellbarguest_UseObject_fc = { M11_Use_Hellbarguest_UseObject, sizeof(M11_Use_Hellbarguest_UseObject_Frame), SC_LOCALS_SIZE(M11_Use_Hellbarguest_UseObject_Frame, arrivingGuest), 0 };
const STATECONTROLLER M11_Use_Hellbarguest_root = { &M11_Use_Hellbarguest_root_run_fc, &M11_Use_Hellbarguest_root_enter_fc, 0, 0, M11_Use_Hellbarguest_functions, 1, 3, &Alllevels_Useable_Useable_Barguest_root, 0 };
static const SCRIPTIMPORT M11_Use_Hellbarguest_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_Use_Hellbarguest_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_Use_Hellbarguest = {
    "M11_Use_Hellbarguest",
    sizeof(M11_Use_Hellbarguest_Variables),
    0x0,
    &M11_Use_Hellbarguest_root,
    &__ob_script_Alllevels_Useable_Useable_Barguest,
    M11_Use_Hellbarguest_virtual_states,
    0,
    M11_Use_Hellbarguest_Initialize,
    M11_Use_Hellbarguest_statics,
    M11_Use_Hellbarguest_Imports,
    M11_Use_Hellbarguest_StaticImports,
    M11_Use_Hellbarguest_UnpackResources,
    M11_Use_Hellbarguest_UnpackStaticResources,
    M11_Use_Hellbarguest_properties
};

f32 M11_Use_Hellbarguest_root_enter(ScriptState *pSS) {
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

void M11_Use_Hellbarguest_Imports(ScriptState *pSS) {
    M11_Use_Hellbarguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Barguest_Imports(pSS);
    SF.Input(&pScriptVariables->activationTarget, sizeof(pScriptVariables->activationTarget));
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
} M11_Use_Hellbarguest_PlayDrinkAnimation_Children;

f32 M11_Use_Hellbarguest_PlayDrinkAnimation(ScriptState *pSS) {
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
        volatile s16 spitKeyframe;
        volatile REF spitter;
        volatile anim complainClip;
    } SpitFrame;
    typedef char check_spit_frame[(sizeof(void *) != 4 || sizeof(SpitFrame) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    enum { ComplainSegmentMode = 0x8001,
        ComplainPlaybackMode = 1,
        LeaveIndex = 7 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SpitFrame *frame = (SpitFrame *)pFrame;
    M11_Use_Hellbarguest_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    struct {
        ScriptState *actor;
        ScriptState *spitter;
    } lookup;
    volatile ScriptAnimationSegmentFrame *segment;
    volatile AnimationArguments *complain;
    REF spitter;
    REF activationTarget;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_Use_Hellbarguest_PlayDrinkAnimation_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_Use_Hellbarguest_PlayDrinkAnimation_Children);
        pFrame->m_lExitFunctionIndex = LeaveIndex;
    case 1:
        if (variables->guestScript == 0) {
            break;
        }
        lookup.actor = SF.GetAlienScriptState(frame->guest);
        if (lookup.actor == NULL) {
            return SC_TERMINATE;
        }
        frame->complainClip = ScriptImports.Zlink__Getanim(lookup.actor->m_rThis, "/_Special/Complain");
        frame->spitter = frame->guest;
        lookup.spitter = SF.GetAlienScriptState(frame->spitter);
        if (lookup.spitter == NULL) {
            return SC_TERMINATE;
        }
        if (((const BarGuestActorVariables *)lookup.spitter->m_pScriptVariables)->female == 0) {
            lookup.actor = SF.GetAlienScriptState(variables->guestScript);
            if (lookup.actor == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Lockubanim(lookup.actor->m_rThis, 0);
            lookup.spitter = SF.GetAlienScriptState(frame->guest);
            if (lookup.spitter == NULL) {
                return SC_TERMINATE;
            }
            spitter = lookup.spitter->m_rThis;
            SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m11_spittingperson, &spitter, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            lookup.actor = SF.GetAlienScriptState(frame->guest);
            if (lookup.actor == NULL) {
                return SC_TERMINATE;
            }
            frame->spitKeyframe = ScriptImports.Zlink__Getmetakeyframenr(lookup.actor->m_rThis, frame->complainClip, eMeta_START);
            segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = frame->complainClip;
            segment->mode = ComplainSegmentMode;
            segment->from = 0.0f;
            segment->to = frame->spitKeyframe;
            segment->speed = 1.0f;
            return __ob_rt_alien_call(pSS, frame->guest, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        }
        complain = (volatile AnimationArguments *)pFrame->m_pNextVariables;
        complain->clip = frame->complainClip;
        complain->mode = ComplainPlaybackMode;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    case 3:
        activationTarget = variables->activationTarget;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m11_sendacticaterecursive, &activationTarget, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = frame->complainClip;
        segment->mode = ComplainSegmentMode;
        segment->from = frame->spitKeyframe;
        segment->to = -1.0f;
        segment->speed = 1.0f;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
    case 5:
    case 6:
        if (__ob_rt_check_timeout(pSS, LeaveIndex)) {
            return 0.0f;
        }
    case LeaveIndex:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (variables->guestScript != 0) {
            lookup.actor = SF.GetAlienScriptState(variables->guestScript);
            if (lookup.actor == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zhm3Actor__Lockubanim(lookup.actor->m_rThis, 1);
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_Use_Hellbarguest_GuestLeaving(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_Use_Hellbarguest_GuestLeaving_Frame *frame;
    const volatile M11_Use_Hellbarguest_GuestLeaving_Frame *vframe;
    ScriptState *alien;
    M11_M11_Baseguest_Variables *alienVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_Use_Hellbarguest_GuestLeaving_Frame *)pFrame;
    vframe = (const volatile M11_Use_Hellbarguest_GuestLeaving_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->guestRef = vframe->guest;
        if (vframe->guestRef == 0) {
            break;
        }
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
} M11_Use_Hellbarguest_ChooseGlassOption_Children;

f32 M11_Use_Hellbarguest_ChooseGlassOption(ScriptState *pSS) {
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
        Dialogue4 = 4 };
    typedef struct {
        LocalVarEntry header;
        s8 option;
        REF guest;
        s32 dialogue1Result;
        s32 dialogue3Result;
        s32 dialogue2Result;
        s32 dialogue4Result;
        f32 dialogueRoll;
        REF speaker;
        anim idleClip;
    } GlassChoiceFrame;
    typedef char check_glass_choice_frame[(sizeof(void *) != 4 || sizeof(GlassChoiceFrame) == 0x38) ? 1 : -1];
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
    volatile M11_Use_Hellbarguest_ChooseGlassOption_Frame *liveFrame = (volatile M11_Use_Hellbarguest_ChooseGlassOption_Frame *)pFrame;
    LocalVarEntry *allocated;
    ScriptState *guest;
    volatile AmbientArguments *idle;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_Use_Hellbarguest_ChooseGlassOption_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_Use_Hellbarguest_ChooseGlassOption_Children);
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
            if (frame->dialogueRoll < 0.5f) {
                ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                    "/M11/Dialogue/GuestsWithHellBartenderAssassin1/M11_GWHBA1_01GMC";
                return __ob_rt_alien_call(pSS, frame->speaker, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            }
            ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                "/M11/Dialogue/GuestsWithHellBartenderAssassin3/M11_GWHBA3_01GMC";
            return __ob_rt_alien_call(pSS, frame->speaker, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        } else {
            liveFrame->dialogueRoll = ScriptImports.Engine__Random();
            if (frame->dialogueRoll < 0.5f) {
                ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                    "/M11/Dialogue/GuestsWithHellBartenderAssassin2/M11_GWHBA2_01GF";
                return __ob_rt_alien_call(pSS, frame->speaker, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            }
            ((DialogueArguments *)pFrame->m_pNextVariables)->line =
                "/M11/Dialogue/GuestsWithHellBartenderAssassin4/M11_GWHBA4_01GF";
            return __ob_rt_alien_call(pSS, frame->speaker, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
        }
    case 3:
        liveFrame->dialogue1Result = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue1;
        break;
    case 4:
        liveFrame->dialogue3Result = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue3;
        break;
    case 5:
        liveFrame->dialogue2Result = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue2;
        break;
    case 6:
        liveFrame->dialogue4Result = ((DialogueArguments *)pFrame->m_pNextVariables)->result;
        frame->option = Dialogue4;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_Use_Hellbarguest_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_Use_Hellbarguest_root_enter_fc);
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

void M11_Use_Hellbarguest_StaticImports(ScriptState *pSS) {
}

void M11_Use_Hellbarguest_Initialize(void) {
}

void M11_Use_Hellbarguest_UnpackResources(ScriptState *pSS) {
}

void M11_Use_Hellbarguest_UnpackStaticResources(ScriptState *pSS) {
}

f32 M11_Use_Hellbarguest_UseObject(ScriptState *pSS) {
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
    M11_Use_Hellbarguest_Variables *variables = pSS->m_pScriptVariables;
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
        if (frame->arrivingGuest == 0) {
            break;
        }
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
