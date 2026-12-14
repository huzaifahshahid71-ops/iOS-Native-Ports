#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Useable_Useable_Consumeobject.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ConsumeItem_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject100Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject120Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject75Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayStandAnimationByTension_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnToFaceObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_state1_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Consumeobject_state1;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Consumeobject_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_UseObject_fc;
#ifdef ALLLEVELS_PLACE_LEFT_HAND_ITEM_IN_CONSUMEOBJECT
f32 Alllevels_Human_PlaceLeftHandItemAtObject(ScriptState *pSS);
#endif
f32 Alllevels_Useable_Useable_Consumeobject_root_enter(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject(ScriptState *pSS);
void Alllevels_Useable_Useable_Consumeobject_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Consumeobject_state1_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Consumeobject_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Consumeobject_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Consumeobject_Initialize(void);
void Alllevels_Useable_Useable_Consumeobject_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Consumeobject_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Consumeobject_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Consumeobject_functions[] = {
    &Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Consumeobject_UseObject_fc,
};
#ifdef ALLLEVELS_PLACE_LEFT_HAND_ITEM_IN_CONSUMEOBJECT
const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject_fc = { Alllevels_Human_PlaceLeftHandItemAtObject, sizeof(Alllevels_Useable_Useable_Consumeobject_PlayConsumeAnimationByHeight_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Consumeobject_PlayConsumeAnimationByHeight_Frame, verticalOffset), 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_root_enter_fc = { Alllevels_Useable_Useable_Consumeobject_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_fc = { Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject, sizeof(Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_Frame, unknown18), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_state1_run_fc = { Alllevels_Useable_Useable_Consumeobject_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_root_run_fc = { Alllevels_Useable_Useable_Consumeobject_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Consumeobject_UseObject_fc = { Alllevels_Useable_Useable_Consumeobject_UseObject, sizeof(Alllevels_Useable_Useable_Consumeobject_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Consumeobject_UseObject_Frame, flags), 0 };
static unsigned short Alllevels_Useable_Useable_Consumeobject_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Consumeobject_Variables, consumeAnimName), SC_MEMBER_END(Alllevels_Useable_Useable_Consumeobject_Variables, consumeAnimName), FIXUP_END };
const STATECONTROLLER Alllevels_Useable_Useable_Consumeobject_root = { &Alllevels_Useable_Useable_Consumeobject_root_run_fc, &Alllevels_Useable_Useable_Consumeobject_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Consumeobject_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, Alllevels_Useable_Useable_Consumeobject_root_strings };
const STATECONTROLLER Alllevels_Useable_Useable_Consumeobject_state1 = { &Alllevels_Useable_Useable_Consumeobject_state1_run_fc, 0, 0, 0, Alllevels_Useable_Useable_Consumeobject_functions, 2, 2, &Alllevels_Useable_Useable_Consumeobject_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Consumeobject_properties[] = { { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_STRING, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Consumeobject_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Consumeobject = {
    "Alllevels_Useable_Useable_Consumeobject",
    sizeof(Alllevels_Useable_Useable_Consumeobject_Variables),
    0x0,
    &Alllevels_Useable_Useable_Consumeobject_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Consumeobject_Initialize,
    Alllevels_Useable_Useable_Consumeobject_statics,
    Alllevels_Useable_Useable_Consumeobject_Imports,
    Alllevels_Useable_Useable_Consumeobject_StaticImports,
    Alllevels_Useable_Useable_Consumeobject_UnpackResources,
    Alllevels_Useable_Useable_Consumeobject_UnpackStaticResources,
    Alllevels_Useable_Useable_Consumeobject_properties
};

#ifdef ALLLEVELS_PLACE_LEFT_HAND_ITEM_IN_CONSUMEOBJECT
typedef union {
    Alllevels_Human_PlaceLeftHandItemAtObject100Animation_Frame Alllevels_Human_PlaceLeftHandItemAtObject100Animation;
    Alllevels_Human_PlaceLeftHandItemAtObject120Animation_Frame Alllevels_Human_PlaceLeftHandItemAtObject120Animation;
    Alllevels_Human_PlaceLeftHandItemAtObject75Animation_Frame Alllevels_Human_PlaceLeftHandItemAtObject75Animation;
    Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_Frame Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation;
} Alllevels_Human_PlaceLeftHandItemAtObject_Children;

f32 Alllevels_Human_PlaceLeftHandItemAtObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        volatile REF item;
        volatile REF target;
        f32 verticalOffset;
        f32 animationHeight;
        v3 actorPosition;
        v3 usepointPosition;
    } HeightDispatchFrame;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        REF item;
        REF target;
    } ConsumeArguments;
    enum { ConsumeFrameSize = sizeof(Alllevels_Human_PlaceLeftHandItemAtObject_Children),
        ConsumeAnimation = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    HeightDispatchFrame *frame = (HeightDispatchFrame *)pFrame;
    const volatile HeightDispatchFrame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ConsumeFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ConsumeFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(&frame->actorPosition, pSS->m_rThis);
        ScriptImports.Scene__Getobjectposition(&frame->usepointPosition, saved->target);
        frame->verticalOffset = saved->usepointPosition.y - saved->actorPosition.y;
        if (150.0f < saved->verticalOffset) {
            frame->verticalOffset = 150.0f;
        }
        frame->animationHeight = saved->verticalOffset;
        if (saved->animationHeight < 88.0f) {
            if (saved->animationHeight < 40.0f) {
                {
                    ConsumeArguments *args = (ConsumeArguments *)pFrame->m_pNextVariables;
                    args->item = saved->item;
                    args->target = saved->target;
                    u8 mode = saved->flags & ConsumeAnimation;
                    args->flags = (*(const volatile u8 *)&((Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_Frame *)args)->frameFlags & ~ConsumeAnimation) | mode;
                    __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_fc);
                }
                return SC_CONTINUE;
            }
            {
                ConsumeArguments *args = (ConsumeArguments *)pFrame->m_pNextVariables;
                args->item = saved->item;
                args->target = saved->target;
                u8 mode = saved->flags & ConsumeAnimation;
                args->flags = (*(const volatile u8 *)&((Alllevels_Human_PlaceLeftHandItemAtObject75Animation_Frame *)args)->frameFlags & ~ConsumeAnimation) | mode;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceLeftHandItemAtObject75Animation_fc);
            }
            return SC_CONTINUE;
        } else {
            if (saved->animationHeight < 110.0f) {
                {
                    ConsumeArguments *args = (ConsumeArguments *)pFrame->m_pNextVariables;
                    args->item = saved->item;
                    args->target = saved->target;
                    u8 mode = saved->flags & ConsumeAnimation;
                    args->flags = (*(const volatile u8 *)&((Alllevels_Human_PlaceLeftHandItemAtObject100Animation_Frame *)args)->frameFlags & ~ConsumeAnimation) | mode;
                    __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaceLeftHandItemAtObject100Animation_fc);
                }
                return SC_CONTINUE;
            }
            {
                ConsumeArguments *args = (ConsumeArguments *)pFrame->m_pNextVariables;
                args->item = saved->item;
                args->target = saved->target;
                u8 mode = saved->flags & ConsumeAnimation;
                args->flags = (*(const volatile u8 *)&((Alllevels_Human_PlaceLeftHandItemAtObject120Animation_Frame *)args)->frameFlags & ~ConsumeAnimation) | mode;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceLeftHandItemAtObject120Animation_fc);
            }
            return SC_CONTINUE;
        }
    case 2:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    case 3:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    case 4:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    case 5:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Useable_Useable_Consumeobject_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Consumeobject_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->usepointLocked = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF user;
        volatile REF releasedObject;
        volatile REF usepoint;
    } ReleaseFrame;
    typedef struct {
        u32 : 12;
        u32 trackLookTarget : 1;
    } UserPerceptionVariables;
    typedef struct {
        LocalVarEntry header;
        s32 perceptionMode;
    } PerceptionModeArguments;
    const FUNCTIONCONTROLLER *restorePerception;
    ScriptState *user;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ReleaseFrame *frame = (ReleaseFrame *)pFrame;
    Alllevels_Useable_Useable_Consumeobject_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(PerceptionModeArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(PerceptionModeArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Item__Getowner(variables->itemRef) == user->m_rThis) {
            if (variables->leaveObjectInPlace) {
                user = SF.GetAlienScriptState(frame->user);
                if (user == NULL) {
                    return SC_TERMINATE;
                }
                ScriptImports.Item__Detachlhand(user->m_rThis, variables->itemRef);
                ScriptImports.Item__Setowner(0, variables->itemRef);
                frame->releasedObject = variables->itemRef;
                ScriptImports.Zgeom__Copyobjectposdir(frame->releasedObject, variables->returnPosRef);
            } else {
                user = SF.GetAlienScriptState(frame->user);
                if (user == NULL) {
                    return SC_TERMINATE;
                }
                ScriptImports.Item__Sliplefthanditem(user->m_rThis);
            }
        }
        user = SF.GetAlienScriptState(frame->user);
        if (user == NULL) {
            return SC_TERMINATE;
        }
        UserPerceptionVariables *perception = user->m_pScriptVariables;
        perception->trackLookTarget = 1;
        restorePerception = &Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
        ((volatile PerceptionModeArguments *)pFrame->m_pNextVariables)->perceptionMode = 0;
        return __ob_rt_alien_call(pSS, frame->user, pFrame, 2, restorePerception);
    case 2:
        variables->usepointLocked = 0;
        frame->usepoint = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->usepoint);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Consumeobject_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Useable_Useable_Consumeobject_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->itemRef, sizeof(pScriptVariables->itemRef));
    SF.Input(&pScriptVariables->biteCount, sizeof(pScriptVariables->biteCount));
    SF.Input(&pScriptVariables->biteDelay, sizeof(pScriptVariables->biteDelay));
    SF.Input(&pScriptVariables->consumeAnimName, sizeof(pScriptVariables->consumeAnimName));
    SF.Input(&pScriptVariables->returnPosRef, sizeof(pScriptVariables->returnPosRef));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->leaveObjectInPlace = importedValue;
}

f32 Alllevels_Useable_Useable_Consumeobject_state1_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_Frame *frame;
    const volatile Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_Frame *vframe;
    Alllevels_Useable_Useable_Consumeobject_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile Alllevels_Useable_Useable_Consumeobject_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->consumeFlags & 2) {
            frame->result = 0;
            break;
        }
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        ScriptImports.Zusepoint__Relocate(vframe->m_rThis);
        pScriptVariables->usepointLocked = 1;
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Consumeobject_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Consumeobject_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Consumeobject_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Useable_Useable_Consumeobject_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Consumeobject_Initialize(void) {
}

void Alllevels_Useable_Useable_Consumeobject_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Consumeobject_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Useable_Useable_Consumeobject_UseObject(ScriptState *pSS) {
    enum {
        BaseNextVariablesSize = sizeof(Alllevels_Human_PickUpItemWithLeftHand_Frame),
    };
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        s32 result;
        volatile u8 flags;
        u8 pad19[3];
        volatile REF target;
        volatile sptr mode;
    } ApproachArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 status;
    } ResultByteArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        volatile u8 flags;
        u8 pad15[3];
        s32 biteCount;
        s32 biteDelay;
        REF item;
    } ConsumeItemArgs;

    u16 nextSize = BaseNextVariablesSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile Alllevels_Useable_Useable_Consumeobject_UseObject_Frame *frame = (volatile Alllevels_Useable_Useable_Consumeobject_UseObject_Frame *)pFrame;
    Alllevels_Useable_Useable_Consumeobject_Variables *vars = pSS->m_pScriptVariables;
    ScriptState *alien;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (frame->actor != 0) {
            const FUNCTIONCONTROLLER *fc = SF.GetAlienVirtualTableEntry(frame->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET);
            if (nextSize < fc->m_lInputSize) {
                nextSize = fc->m_lInputSize;
            }
        }
        if (frame->actor != 0) {
            const FUNCTIONCONTROLLER *fc = SF.GetAlienVirtualTableEntry(frame->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET);
            if (nextSize < fc->m_lInputSize) {
                nextSize = fc->m_lInputSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(nextSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = nextSize;
        pFrame->m_lExitFunctionIndex = 15;
    case 1:
        ((volatile Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_Frame *)pFrame->m_pNextVariables)->user = 2;
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
    case 2: {
        ApproachArgs *args = (ApproachArgs *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args)->target = pSS->m_rThis;
        args->mode = 0;
        args->flags &= 0xFE;
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
    }
    case 3: {
        frame->approachResult = ((volatile Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_Frame *)pFrame->m_pNextVariables)->user;
        frame->savedActorRef = frame->actor;
        alien = SF.GetAlienScriptState(frame->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (170.0f < ScriptImports.Scene__Getdistancebetweenobjects(alien->m_rThis, vars->itemRef)) {
            ((volatile Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_Frame *)pFrame->m_pNextVariables)->user = frame->actor;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_fc);
            return SC_CONTINUE;
        }
        if (ScriptImports.Item__Getowner(vars->itemRef) == 0) {
            volatile Alllevels_Human_TurnToFaceObject_Frame *args = (volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
            args->target = vars->itemRef;
            args->quickTurnByte &= 0xFE;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        }
        alien = SF.GetAlienScriptState(frame->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Item__Getowner(vars->itemRef) == alien->m_rThis) {
            const FUNCTIONCONTROLLER *fc = SF.GetAlienVirtualTableEntry(frame->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET);
            if (frame->actor != 0) {
                u16 reqSize = fc->m_lInputSize;
                if ((u16)pFrame->m_lNextVariablesSize < reqSize) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, reqSize);
                }
            }
            {
                volatile Alllevels_Basefunc_CopyActorToReference_Frame *args = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
                args->target = pSS->m_rThis;
                args->quickTurnByte &= 0xFE;
                ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
            }
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 7, fc);
        } else {
            ((volatile Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_Frame *)pFrame->m_pNextVariables)->user = frame->actor;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Useable_Useable_Consumeobject_ReleaseConsumedObject_fc);
            return SC_CONTINUE;
        }
    }
    case 5:
        frame->flags = (frame->flags & 0xFD) | ((((ResultByteArgs *)pFrame->m_pNextVariables)->status & 1) * 2);
        ScriptImports.Zgeom__Copyobjectposdir(vars->returnPosRef, vars->itemRef);
        ((volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = vars->itemRef;
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 6, &Alllevels_Human_PickUpItemWithLeftHand_fc);
    case 6:
        frame->flags = (frame->flags & 0xFB) | ((((ResultByteArgs *)pFrame->m_pNextVariables)->status & 1) * 4);
        goto prepare_consume;
    case 7:
        frame->flags = (frame->flags & 0xF7) | ((((ResultByteArgs *)pFrame->m_pNextVariables)->status & 1) * 8);
prepare_consume:
        {
            alien = SF.GetAlienScriptState(frame->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ((Alllevels_Human_Variables *)alien->m_pScriptVariables)->lookAtEnabled = 0;
            ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        }
    case 9:
        if (!ScriptImports.Istring__Isempty(vars->consumeAnimName)) {
            Alllevels_Human_Variables *alienVars;
            alien = SF.GetAlienScriptState(frame->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            alienVars = alien->m_pScriptVariables;
            frame->savedAnim = alienVars->eatDrinkAnim;
            alienVars->eatDrinkAnim = ScriptImports.Zlink__Getanim(alien->m_rThis, vars->consumeAnimName);
            {
                volatile ConsumeItemArgs *args = (volatile ConsumeItemArgs *)pFrame->m_pNextVariables;
                args->item = vars->itemRef;
                args->biteCount = vars->biteCount;
                args->biteDelay = vars->biteDelay;
                args->flags |= 1;
            }
            ((ConsumeItemArgs *)pFrame->m_pNextVariables)->flags &= 0xFD;
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 10, &Alllevels_Human_ConsumeItem_fc);
        } else {
            {
                volatile ConsumeItemArgs *args = (volatile ConsumeItemArgs *)pFrame->m_pNextVariables;
                args->item = vars->itemRef;
                args->biteCount = vars->biteCount;
                args->biteDelay = vars->biteDelay;
                args->flags |= 1;
            }
            ((ConsumeItemArgs *)pFrame->m_pNextVariables)->flags &= 0xFD;
            return __ob_rt_alien_call(pSS, frame->actor, pFrame, 11, &Alllevels_Human_ConsumeItem_fc);
        }
    case 10: {
        alien = SF.GetAlienScriptState(frame->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((Alllevels_Human_Variables *)alien->m_pScriptVariables)->eatDrinkAnim = frame->savedAnim;
    }
    case 11: {
        const FUNCTIONCONTROLLER *fc;
        alien = SF.GetAlienScriptState(frame->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zhm3Actor__Restoreitembites(alien->m_rThis, vars->itemRef, 0);
        fc = SF.GetAlienVirtualTableEntry(frame->actor, ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET);
        if (frame->actor != 0) {
            u16 reqSize = fc->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < reqSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, reqSize);
            }
        }
        {
            volatile Alllevels_Basefunc_CopyActorToReference_Frame *args = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
            args->target = pSS->m_rThis;
            args->quickTurnByte &= 0xFE;
            ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        }
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 12, fc);
    }
    case 12: {
        volatile Alllevels_Useable_Useable_Consumeobject_PlayConsumeAnimationByHeight_Frame *args = (volatile Alllevels_Useable_Useable_Consumeobject_PlayConsumeAnimationByHeight_Frame *)pFrame->m_pNextVariables;
        frame->flags = (frame->flags & 0xFE) | (((ResultByteArgs *)args)->status & 1);
        args->item = vars->itemRef;
        args->target = vars->returnPosRef;
        args->flags |= 1;
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 13, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
    }
    case 13: {
        alien = SF.GetAlienScriptState(frame->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((Alllevels_Human_Variables *)alien->m_pScriptVariables)->flags |= PERCEPTION_FLAG_LOOK_AT_ENABLED;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 14, &Alllevels_Human_PlayStandAnimationByTension_fc);
    }
    case 14:
        if (__ob_rt_check_timeout(pSS, 15)) {
            return 0.0f;
        }
    case 15: {
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        alien = SF.GetAlienScriptState(frame->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Item__Getowner(vars->itemRef) == alien->m_rThis) {
            if (vars->leaveObjectInPlace) {
                alien = SF.GetAlienScriptState(frame->actor);
                if (alien == NULL) {
                    return SC_TERMINATE;
                }
                ScriptImports.Item__Detachlhand(alien->m_rThis, vars->itemRef);
                ScriptImports.Item__Setowner(0, vars->itemRef);
                frame->detachItemRef = vars->itemRef;
                ScriptImports.Zgeom__Copyobjectposdir(frame->detachItemRef, vars->returnPosRef);
            } else {
                alien = SF.GetAlienScriptState(frame->actor);
                if (alien == NULL) {
                    return SC_TERMINATE;
                }
                ScriptImports.Item__Sliplefthanditem(alien->m_rThis);
            }
        }
        alien = SF.GetAlienScriptState(frame->actor);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((Alllevels_Human_Variables *)alien->m_pScriptVariables)->flags |= PERCEPTION_FLAG_LOOK_AT_ENABLED;
        ((volatile Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 0;
        return __ob_rt_alien_call(pSS, frame->actor, pFrame, 16, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
    }
    case 16:
        vars->usepointLocked = 0;
        frame->unlockSelfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(frame->unlockSelfRef);
        break;
    case 4:
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
