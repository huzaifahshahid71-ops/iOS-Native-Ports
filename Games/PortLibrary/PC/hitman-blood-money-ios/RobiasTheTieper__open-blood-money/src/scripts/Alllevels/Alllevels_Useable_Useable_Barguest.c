#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Useable_Useable_Barguest.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpDrinkWithLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PutDownDrinkFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

extern anim Alllevels_Useable_Useable_Barguest_savedAnim_Eat_Drink_UB_Drink_Drink;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_WaitForDrinkState_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Barguest_WaitForDrinkState;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_GuestArrived_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_GuestLeaving_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TakeDrinkState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TakeDrinkState_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Barguest_TakeDrinkState;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_ChooseGlassOption_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Barguest_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_UseObject_fc;
#ifdef ALLLEVELS_PICK_UP_DRINK_OUTSIDE_HUMAN
f32 Alllevels_Human_PickUpDrinkWithLeftHand(ScriptState *pSS);
#endif
f32 Alllevels_Useable_Useable_Barguest_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Barguest_Imports(ScriptState *pSS);
void Alllevels_Useable_Useable_Barguest_WaitForDrinkState_on_ev_bartenderallready(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Useable_Useable_Barguest_WaitForDrinkState_on_ev_takedrink(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Useable_Useable_Barguest_WaitForDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Useable_Useable_Barguest_WaitForDrinkState_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Barguest_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Barguest_GuestArrived(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Barguest_GuestLeaving(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Barguest_TakeDrinkState_enter(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy(ScriptState *pSS);
void Alllevels_Useable_Useable_Barguest_TakeDrinkState_on_message_a41(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Useable_Useable_Barguest_TakeDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Useable_Useable_Barguest_TakeDrinkState_run(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Barguest_ChooseGlassOption(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Barguest_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Barguest_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Barguest_Initialize(void);
void Alllevels_Useable_Useable_Barguest_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Barguest_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Barguest_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Barguest_functions[] = {
    &Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Barguest_UseObject_fc,
    &Alllevels_Useable_Useable_Barguest_GuestArrived_fc,
    &Alllevels_Useable_Useable_Barguest_GuestLeaving_fc,
    &Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_fc,
    &Alllevels_Useable_Useable_Barguest_ChooseGlassOption_fc,
};
static const STATECONTROLLER *const Alllevels_Useable_Useable_Barguest_virtual_states[] = { &Alllevels_Useable_Useable_Barguest_WaitForDrinkState };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_root_enter_fc = { Alllevels_Useable_Useable_Barguest_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_WaitForDrinkState_run_fc = { Alllevels_Useable_Useable_Barguest_WaitForDrinkState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Barguest_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_fc = { Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation, sizeof(Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_Frame, idleClip), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_GuestArrived_fc = { Alllevels_Useable_Useable_Barguest_GuestArrived, sizeof(Alllevels_Useable_Useable_Barguest_GuestArrived_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_GuestLeaving_fc = { Alllevels_Useable_Useable_Barguest_GuestLeaving, sizeof(Alllevels_Useable_Useable_Barguest_GuestLeaving_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TakeDrinkState_enter_fc = { Alllevels_Useable_Useable_Barguest_TakeDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_fc = { Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy, sizeof(Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_Frame, detachedFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_TakeDrinkState_run_fc = { Alllevels_Useable_Useable_Barguest_TakeDrinkState_run, sizeof(Alllevels_Useable_Useable_Barguest_TakeDrinkState_run_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Barguest_TakeDrinkState_run_Frame, resultFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_ChooseGlassOption_fc = { Alllevels_Useable_Useable_Barguest_ChooseGlassOption, sizeof(Alllevels_Useable_Useable_Barguest_ChooseGlassOption_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_root_run_fc = { Alllevels_Useable_Useable_Barguest_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Barguest_UseObject_fc = { Alllevels_Useable_Useable_Barguest_UseObject, sizeof(Alllevels_Useable_Useable_Barguest_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Barguest_UseObject_Frame, results), 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Barguest_root = { &Alllevels_Useable_Useable_Barguest_root_run_fc, &Alllevels_Useable_Useable_Barguest_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Barguest_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Barguest_WaitForDrinkState = { &Alllevels_Useable_Useable_Barguest_WaitForDrinkState_run_fc, 0, 0, Alllevels_Useable_Useable_Barguest_WaitForDrinkState_messages, Alllevels_Useable_Useable_Barguest_functions, 2, 2, &Alllevels_Useable_Useable_Barguest_root, 0 };
const STATECONTROLLER Alllevels_Useable_Useable_Barguest_TakeDrinkState = { &Alllevels_Useable_Useable_Barguest_TakeDrinkState_run_fc, &Alllevels_Useable_Useable_Barguest_TakeDrinkState_enter_fc, &Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_fc, Alllevels_Useable_Useable_Barguest_TakeDrinkState_messages, Alllevels_Useable_Useable_Barguest_functions, 2, 2, &Alllevels_Useable_Useable_Barguest_root, 0 };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Barguest_properties[] = { { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Barguest_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Barguest_savedAnim_Eat_Drink_UB_Drink_Drink), &Alllevels_Useable_Useable_Barguest_savedAnim_Eat_Drink_UB_Drink_Drink }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Barguest = {
    "Alllevels_Useable_Useable_Barguest",
    sizeof(Alllevels_Useable_Useable_Barguest_Variables),
    0x0,
    &Alllevels_Useable_Useable_Barguest_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    Alllevels_Useable_Useable_Barguest_virtual_states,
    0,
    Alllevels_Useable_Useable_Barguest_Initialize,
    Alllevels_Useable_Useable_Barguest_statics,
    Alllevels_Useable_Useable_Barguest_Imports,
    Alllevels_Useable_Useable_Barguest_StaticImports,
    Alllevels_Useable_Useable_Barguest_UnpackResources,
    Alllevels_Useable_Useable_Barguest_UnpackStaticResources,
    Alllevels_Useable_Useable_Barguest_properties
};

#ifdef ALLLEVELS_PICK_UP_DRINK_OUTSIDE_HUMAN
typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} Alllevels_Human_PickUpDrinkWithLeftHand_Children;

f32 Alllevels_Human_PickUpDrinkWithLeftHand(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *next2;
    Alllevels_Human_AttachItemToLeftHand_Frame *next3;
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Barguest_PickUpDrink_Frame *frame;
    volatile Alllevels_Useable_Useable_Barguest_PickUpDrink_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    Alllevels_Human_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Barguest_PickUpDrink_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Barguest_PickUpDrink_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Human_PickUpDrinkWithLeftHand_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PickUpDrinkWithLeftHand_Children);
        pFrame->m_lExitFunctionIndex = 5;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (vframe->isRegularDrink & 1) {
            animationClip = pScriptVariables->pickUpDrink;
        } else {
            animationClip = pScriptVariables->pickUpChampagne;
        }
        vframe->clip = animationClip;
        vframe->pickUpSucceeded = 0;
        if (ScriptImports.Item__Getowner(vframe->item) != 0) {
            goto copy_drink_pickup_result;
        }
        if (ScriptImports.Item__Isitemhidden(vframe->item)) {
            goto copy_drink_pickup_result;
        }
        vframe->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vframe->clip, eMeta_PICKUP);
        if (vframe->metakeyframenr < 0) {
            vframe->metakeyframenr = 0x12;
        }
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = vframe->clip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
copy_drink_pickup_result:
        vframe->pickedUp = ((u32)(*(volatile u8 *)&frame->drinkFlags & 0xFF) >> 1) & 1;
        break;
    case 2:
        next3 = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next3->actor = pSS->m_rThis;
        next3->item = vframe->item;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        vframe->attached = next->frameFlags;
        vframe->pickUpSucceeded = *(volatile u8 *)&frame->drinkFlags;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = vframe->clip;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        goto copy_drink_pickup_result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Useable_Useable_Barguest_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Barguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->guestScript = 0;
        pScriptVariables->drinkServed = 0;
        pScriptVariables->inUse = 0;
        pScriptVariables->bartenderReady = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Barguest_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Barguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->bartenderScript, sizeof(pScriptVariables->bartenderScript));
}

void Alllevels_Useable_Useable_Barguest_WaitForDrinkState_on_ev_bartenderallready(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Useable_Useable_Barguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->bartenderReady = 1;
}

void Alllevels_Useable_Useable_Barguest_WaitForDrinkState_on_ev_takedrink(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef enum { DrinkFromGlass,
        DrinkChampagne } DrinkAnimation;
    typedef struct {
        u32 flags;
        REF bartenderScript;
        REF drink;
        REF drinkPosition;
        REF guestScript;
        DrinkAnimation drinkAnimation;
    } BarguestVariables;

    typedef struct {
        REF drink;
        REF drinkPosition;
        DrinkAnimation animation;
    } TakeDrinkMessage;
    BarguestVariables *variables = pSS->m_pScriptVariables;
    const TakeDrinkMessage *message = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (variables->guestScript) {
        variables->drink = message->drink;
        variables->drinkPosition = message->drinkPosition;
        variables->drinkAnimation = message->animation;
        ((ScriptStateChangeArguments *)frame)->target = &Alllevels_Useable_Useable_Barguest_TakeDrinkState;
        __ob_rt_call_state(pSS, frame, 3, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void Alllevels_Useable_Useable_Barguest_WaitForDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_ev_takedrink:
        Alllevels_Useable_Useable_Barguest_WaitForDrinkState_on_ev_takedrink(pSS, msg, pData);
        return;
    case MSG_ev_bartenderallready:
        Alllevels_Useable_Useable_Barguest_WaitForDrinkState_on_ev_bartenderallready(pSS, msg, pData);
        return;
    }
    return;
}

f32 Alllevels_Useable_Useable_Barguest_WaitForDrinkState_run(ScriptState *pSS) {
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

f32 Alllevels_Useable_Useable_Barguest_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_Frame *frame;
    const volatile Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_Frame *vframe;
    s32 flags2;
    Alllevels_Useable_Useable_Barguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        flags2 = pScriptVariables->flags;
        if (flags2 & 4) {
            frame->result = 0;
            break;
        }
        pScriptVariables->flags = flags2 | 4;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation(ScriptState *pSS) {
    typedef enum { DrinkFromGlass,
        DrinkChampagne } DrinkAnimation;
    typedef struct {
        u32 flags;
        REF bartenderScript;
        REF drink;
        REF drinkPosition;
        REF guestScript;
        DrinkAnimation drinkAnimation;
    } BarguestVariables;
    typedef struct {
        LocalVarEntry entry;
        s32 mode;
        f32 end;
        f32 landing;
        f32 speed;
        f32 start;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        v3 direction;
        v3 position;
    } PositionAnimation;
    typedef struct {
        LocalVarEntry entry;
        u8 loop : 1;
        u8 : 7;
        anim clip;
    } DrinkAnimationArguments;
    typedef struct {
        LocalVarEntry entry;
        volatile REF guest;
        volatile anim idleClip;
        volatile REF usePoint;
        v3 direction;
        v3 position;
    } DrinkFrame;

    enum { PlayAnimation = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    DrinkFrame *frame;
    volatile DrinkFrame *vframe;
    const BarguestVariables *variables;
    volatile PositionAnimation *movement;
    volatile DrinkAnimationArguments *drink;
    anim *const drinkClip = (anim *)&Alllevels_Useable_Useable_Barguest_savedAnim_Eat_Drink_UB_Drink_Drink;
    ScriptState *guest;
    v3 *direction;
    f32 missingGuest;

    pFrame = __ob_rt_frame(pSS);
    frame = (DrinkFrame *)pFrame;
    vframe = (volatile DrinkFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(PositionAnimation));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(PositionAnimation);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->drinkAnimation == DrinkFromGlass) {
            guest = SF.GetAlienScriptState(frame->guest);
            missingGuest = SC_TERMINATE;
            if (guest == NULL) {
                return missingGuest;
            }
            *drinkClip = ScriptImports.Zlink__Getanim(guest->m_rThis, "/Eat_Drink/UB_Drink_Drink");
        } else if (variables->drinkAnimation == DrinkChampagne) {
            guest = SF.GetAlienScriptState(frame->guest);
            missingGuest = SC_TERMINATE;
            if (guest == NULL) {
                return missingGuest;
            }
            *drinkClip = ScriptImports.Zlink__Getanim(guest->m_rThis, "/Eat_Drink/UB_Drink_Champagne");
        } else {
            guest = SF.GetAlienScriptState(frame->guest);
            missingGuest = SC_TERMINATE;
            if (guest == NULL) {
                return missingGuest;
            }
            *drinkClip = ScriptImports.Zlink__Getanim(guest->m_rThis, "/Eat_Drink/UB_Stand_Drink");
        }
        frame->usePoint = pSS->m_rThis;
        frame->idleClip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        direction = &frame->direction;
        ScriptImports.Zgeom__Getposdir(frame->usePoint, &frame->position, direction);
        ScriptImports.Math__Vneg(direction);
        movement = (volatile PositionAnimation *)pFrame->m_pNextVariables;
        movement->clip = frame->idleClip;
        movement->position = vframe->position;
        movement->direction = vframe->direction;
        movement->landing = 5.0f;
        movement->start = 0.0f;
        movement->end = 5.0f;
        movement->speed = 1.0f;
        movement->mode = PlayAnimation;
        movement->followUp = NULL;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
    case 2:
        drink = (volatile DrinkAnimationArguments *)pFrame->m_pNextVariables;
        drink->clip = *drinkClip;
        drink->loop = 0;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Barguest_GuestArrived(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Barguest_GuestLeaving(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Barguest_TakeDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    ScriptState *alien;
    Alllevels_Useable_Useable_Barguest_Variables *pScriptVariables;
    Alllevels_Perceptionconverter_Variables *alienVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if (pScriptVariables->guestScript == 0) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Barguest_WaitForDrinkState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        alien = SF.GetAlienScriptState(pScriptVariables->guestScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        alienVariables = alien->m_pScriptVariables;
        alienVariables->lookAtEnabled = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy(ScriptState *pSS) {
    Alllevels_Human_DetachItemFromLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_Frame *frame;
    volatile Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    ScriptState *alien2;
    u32 guestScript;
    Alllevels_Useable_Useable_Barguest_Variables *pScriptVariables;
    Alllevels_Perceptionconverter_Variables *alienVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_Frame *)pFrame;
    vframe = (volatile Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_DetachItemFromLeftHand_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_DetachItemFromLeftHand_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        guestScript = pScriptVariables->guestScript;
        if (guestScript == 0) {
            break;
        }
        alien = SF.GetAlienScriptState(guestScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        alienVariables = alien->m_pScriptVariables;
        alienVariables->lookAtEnabled = 1;
        ScriptImports.Zhm3Actor__Lockubanim(alien->m_rThis, 1);
        if (ScriptImports.Item__Getlhanditem(alien->m_rThis) != 0) {
            alien2 = SF.GetAlienScriptState(pScriptVariables->guestScript);
            if (alien2 == NULL) {
                return SC_TERMINATE;
            }
            next = (Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables;
            next->actor = alien2->m_rThis;
            next->item = pScriptVariables->drink;
            return __ob_rt_alien_call(pSS, pScriptVariables->guestScript, pFrame, 2U, &Alllevels_Human_DetachItemFromLeftHand_fc);
        }
        break;
    case 2:
        vframe->detachedFlags = (frame->detachedFlags & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        vframe->drink = pScriptVariables->drink;
        ScriptImports.Zgeom__Copyobjectposdir(vframe->drink, pScriptVariables->drinkPosition);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Barguest_TakeDrinkState_on_message_a41(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Useable_Useable_Barguest_WaitForDrinkState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Useable_Useable_Barguest_TakeDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_evswitchtoidle:
        Alllevels_Useable_Useable_Barguest_TakeDrinkState_on_message_a41(pSS, msg, pData);
        return;
    }
}

f32 Alllevels_Useable_Useable_Barguest_TakeDrinkState_run(ScriptState *pSS) {
    typedef enum { DrinkFromGlass,
        DrinkChampagne } DrinkAnimation;
    typedef struct {
        volatile u32 flags;
        REF bartenderScript;
        REF drink;
        REF drinkPosition;
        REF guestScript;
        DrinkAnimation drinkAnimation;
    } BarguestVariables;
    typedef struct {
        LocalVarEntry entry;
        s32 mode;
        f32 end;
        f32 landing;
        f32 speed;
        f32 start;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        v3 direction;
        v3 position;
    } PositionAnimation;
    typedef struct {
        LocalVarEntry entry;
        u8 resultFlags;
        volatile REF guest;
        volatile anim idleClip;
        volatile REF usePoint;
        v3 direction;
        v3 position;
    } ServiceFrame;
    typedef struct {
        LocalVarEntry entry;
        s32 mode;
        anim clip;
    } IdleArguments;
    typedef struct {
        LocalVarEntry entry;
        u8 pickupResult;
        u8 takeGlass : 1;
        u8 : 7;
        REF drink;
    } PickupArguments;
    typedef struct {
        LocalVarEntry entry;
        u8 restorePosition : 1;
        u8 lowerGlass : 1;
        u8 : 6;
        REF drink;
        REF destination;
    } PutDownArguments;
    typedef struct {
        LocalVarEntry entry;
        REF guest;
    } DrinkArguments;
    enum { PlayIdle = 1,
        ServeComplete = 1,
        PickupSucceeded = 1,
        DrinkCallbackSlot = 9 };

    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    ServiceFrame *frame;
    volatile ServiceFrame *vframe;
    BarguestVariables *variables;
    v3 *direction;
    ScriptState *guest;
    volatile IdleArguments *idle;
    volatile PositionAnimation *movement;
    volatile PickupArguments *pickup;
    PickupArguments *pickupReturn;
    volatile PutDownArguments *putDown;
    volatile PutDownArguments *lowering;
    u16 frameSize = sizeof(PositionAnimation);
    u16 drinkSize;
    f32 missingGuest;

    pFrame = __ob_rt_frame(pSS);
    volatile LocalVarEntry *vpFrame = pFrame;
    frame = (ServiceFrame *)pFrame;
    vframe = (volatile ServiceFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        drinkSize = SC_VIRTUAL_FUNCTION(pSS, DrinkCallbackSlot)->m_lInputSize;
        if (frameSize < drinkSize) {
            frameSize = drinkSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            vpFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->idleClip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        if (variables->drink == 0) {
            idle = (volatile IdleArguments *)pFrame->m_pNextVariables;
            idle->clip = frame->idleClip;
            idle->mode = PlayIdle;
            return __ob_rt_alien_call(pSS, variables->guestScript, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        }
    case 3:
        direction = &frame->direction;
        frame->guest = variables->guestScript;
        frame->usePoint = pSS->m_rThis;
        ScriptImports.Zgeom__Getposdir(frame->usePoint, &frame->position, direction);
        ScriptImports.Math__Vneg(direction);
        guest = SF.GetAlienScriptState(variables->guestScript);
        missingGuest = SC_TERMINATE;
        if (guest == NULL) {
            return missingGuest;
        }
        ScriptImports.Zhm3Actor__Lockubanim(guest->m_rThis, 0);
        movement = (volatile PositionAnimation *)pFrame->m_pNextVariables;
        movement->clip = frame->idleClip;
        movement->position = vframe->position;
        movement->direction = vframe->direction;
        movement->landing = 5.0f;
        movement->start = 0.0f;
        movement->end = 5.0f;
        movement->speed = 1.0f;
        movement->mode = PlayIdle;
        movement->followUp = NULL;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 4, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
    case 2:
        variables->flags |= ServeComplete;
        ((volatile ScriptStateChangeArguments *)vpFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Barguest_WaitForDrinkState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        pickup = (volatile PickupArguments *)pFrame->m_pNextVariables;
        pickup->drink = variables->drink;
        pickup->takeGlass = variables->drinkAnimation == DrinkFromGlass;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 5, &Alllevels_Human_PickUpDrinkWithLeftHand_fc);
    case 5:
        pickupReturn = (PickupArguments *)pFrame->m_pNextVariables;
        vframe->resultFlags = (vframe->resultFlags & ~PickupSucceeded) | (((Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_Frame *)pickupReturn)->guest & PickupSucceeded);
        ((DrinkArguments *)pickupReturn)->guest = frame->guest;
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, DrinkCallbackSlot));
        return SC_CONTINUE;
    case 6:
        putDown = (volatile PutDownArguments *)pFrame->m_pNextVariables;
        putDown->drink = variables->drink;
        putDown->destination = variables->drinkPosition;
        putDown->restorePosition = 1;
        lowering = (volatile PutDownArguments *)pFrame->m_pNextVariables;
        lowering->lowerGlass = variables->drinkAnimation == DrinkFromGlass;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 7, &Alllevels_Human_PutDownDrinkFromLeftHand_fc);
    case 7:
        guest = SF.GetAlienScriptState(variables->guestScript);
        missingGuest = SC_TERMINATE;
        if (guest == NULL) {
            return missingGuest;
        }
        ScriptImports.Zhm3Actor__Lockubanim(guest->m_rThis, 1);
        variables->flags |= ServeComplete;
        ((volatile ScriptStateChangeArguments *)vpFrame->m_pNextVariables)->target = &Alllevels_Useable_Useable_Barguest_WaitForDrinkState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    }
}

f32 Alllevels_Useable_Useable_Barguest_ChooseGlassOption(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Barguest_ChooseGlassOption_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Barguest_ChooseGlassOption_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = -1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Barguest_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Barguest_root_enter_fc);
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

void Alllevels_Useable_Useable_Barguest_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Barguest_Initialize(void) {
    Alllevels_Useable_Useable_Barguest_savedAnim_Eat_Drink_UB_Drink_Drink = 0;
}

void Alllevels_Useable_Useable_Barguest_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Barguest_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} Alllevels_Useable_Useable_Barguest_UseObject_Children;

f32 Alllevels_Useable_Useable_Barguest_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF guest;
        u8 results;
        volatile s8 glassOption;
        volatile s8 requestedOption;
        volatile f32 waitStart;
        volatile anim idleClip;
        volatile REF drink;
        volatile REF usePoint;
    } UseFrame;
    typedef char check_use_frame[(sizeof(void *) != 4 || sizeof(UseFrame) == 0x2C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF guest;
    } GuestArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef struct {
        LocalVarEntry header;
        s8 option;
        REF guest;
    } GlassOptionArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        REF actor;
        REF item;
    } PutDownArguments;
    typedef enum __attribute__((packed)) { NoGlassPreference = -1 } GlassPreference;
    typedef struct {
        REF guest;
        GlassPreference option;
    } GlassRequest;
    typedef char check_glass_request[(sizeof(void *) != 4 || sizeof(GlassRequest) == 8) ? 1 : -1];
    typedef struct {
        u32 : 12;
        u32 trackLookTarget : 1;
    } GuestPerceptionVariables;
    enum { GlassPutDown = 1,
        Turned = 2,
        Waiting = 4 };
    enum { FaceTargetOffset = 200,
        BaseFrameSize = sizeof(Alllevels_Useable_Useable_Barguest_UseObject_Children) };
    enum { GuestArrived = 7,
        GuestLeaving = 8,
        ChooseGlassOption = 10 };
    enum { PlayIdle = 5 };
    enum { Leave = 20 };
    u16 frameSize = BaseFrameSize;
    u16 inputSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    UseFrame *frame = (UseFrame *)pFrame;
    volatile UseFrame *vframe = (volatile UseFrame *)pFrame;
    Alllevels_Useable_Useable_Barguest_Variables *variables = pSS->m_pScriptVariables;
    const FUNCTIONCONTROLLER *turnToTarget;
    volatile TurnArguments *turn;
    volatile AnimationArguments *idle;
    PutDownArguments *putDown;
    ScriptState *guest;
    REF guestRef;
    REF sender;
    GlassRequest request;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->guest != 0) {
            inputSize = SF.GetAlienVirtualTableEntry(frame->guest, FaceTargetOffset)->m_lInputSize;
            if (frameSize < inputSize) {
                frameSize = inputSize;
            }
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, GuestArrived)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, GuestLeaving)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, ChooseGlassOption)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = Leave;
    case 1:
        ((volatile GuestArguments *)pFrame->m_pNextVariables)->guest = frame->guest;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, GuestArrived));
        return SC_CONTINUE;
    case 2:
        vframe->results |= Waiting;
        guestRef = frame->guest;
        variables->bartenderReady = 0;
        variables->guestScript = guestRef;
        SF.SendScriptCommand(variables->bartenderScript, MSG_ev_bartenderallready, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        frame->idleClip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        turnToTarget = SF.GetAlienVirtualTableEntry(frame->guest, FaceTargetOffset);
        if (frame->guest != 0) {
            u16 turnSize = turnToTarget->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < turnSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, turnSize);
            }
        }
        turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = pSS->m_rThis;
        turn->quickTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 4, turnToTarget);
    case 4:
        idle = (volatile AnimationArguments *)pFrame->m_pNextVariables;
        vframe->results = (frame->results & ~Turned) |
            (((const volatile TurnArguments *)pFrame->m_pNextVariables)->turned * Turned);
        idle->clip = frame->idleClip;
        idle->mode = PlayIdle;
        return __ob_rt_alien_call(pSS, frame->guest, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
    case 5:
        frame->waitStart = ScriptImports.Engine__Gettime();
    case 6:
    case 7:
    case 10:
        if (!variables->drinkServed && !variables->bartenderReady) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            if (ScriptImports.Engine__Gettime() - frame->waitStart > 40.0f) {
                SF.SendScriptCommand(variables->bartenderScript, MSG_evguestleavingbar, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 9)) {
                    return 0.0f;
                }
                break;
            }
            pFrame->m_lFunctionIndex = 10;
            return 0.2f;
        }
    case 11:
        pFrame->m_lFunctionIndex = 12;
        return 3.0f;
    case 12:
        ((volatile GlassOptionArguments *)pFrame->m_pNextVariables)->guest = frame->guest;
        __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, ChooseGlassOption));
        return SC_CONTINUE;
    case 13:
        frame->glassOption = ((volatile GlassOptionArguments *)pFrame->m_pNextVariables)->option;
        frame->requestedOption = frame->glassOption;
        guest = SF.GetAlienScriptState(variables->guestScript);
        if (guest == NULL) {
            return SC_TERMINATE;
        }
        sender = pSS->m_rThis;
        request.guest = guest->m_rThis;
        request.option = frame->requestedOption;
        SF.SendScriptCommand(variables->bartenderScript, MSG_ev_giveglass, &request, sender);
        if (__ob_rt_check_timeout(pSS, 14)) {
            return 0.0f;
        }
    case 14:
        frame->waitStart = ScriptImports.Engine__Gettime();
    case 15:
    case 16:
    case 18:
        if (!variables->drinkServed && !(ScriptImports.Engine__Gettime() - frame->waitStart >= 40.0f)) {
            if (__ob_rt_check_timeout(pSS, 17)) {
                return 0.0f;
            }
        case 17:
            pFrame->m_lFunctionIndex = 18;
            return 0.1f;
        }
    case 19:
        vframe->results &= ~Waiting;
        if (__ob_rt_check_timeout(pSS, Leave)) {
            return 0.0f;
        }
    case Leave:
        ((volatile GuestArguments *)pFrame->m_pNextVariables)->guest = frame->guest;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        __ob_rt_call(pSS, pFrame, 21, SC_VIRTUAL_FUNCTION(pSS, GuestLeaving));
        return SC_CONTINUE;
    case 21:
        guest = SF.GetAlienScriptState(variables->guestScript);
        if (guest == NULL) {
            return SC_TERMINATE;
        }
        ((GuestPerceptionVariables *)guest->m_pScriptVariables)->trackLookTarget = 1;
        ScriptImports.Zhm3Actor__Lockubanim(guest->m_rThis, 1);
        variables->drinkServed = 0;
        if (vframe->results & Waiting) {
            guest = SF.GetAlienScriptState(variables->guestScript);
            if (guest == NULL) {
                return SC_TERMINATE;
            }
            if (ScriptImports.Item__Getlhanditem(guest->m_rThis) != 0) {
                guest = SF.GetAlienScriptState(variables->guestScript);
                if (guest == NULL) {
                    return SC_TERMINATE;
                }
                putDown = (PutDownArguments *)pFrame->m_pNextVariables;
                putDown->actor = guest->m_rThis;
                putDown->item = variables->drink;
                return __ob_rt_alien_call(pSS, variables->guestScript, pFrame, 22, &Alllevels_Human_DetachItemFromLeftHand_fc);
            case 22:
                vframe->results = (frame->results & ~GlassPutDown) |
                    (((volatile PutDownArguments *)pFrame->m_pNextVariables)->result & GlassPutDown);
                frame->drink = variables->drink;
                ScriptImports.Zgeom__Copyobjectposdir(frame->drink, variables->drinkPosition);
            }
            SF.SendScriptCommand(variables->bartenderScript, MSG_evguestleavingbar, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 23)) {
                return 0.0f;
            }
        }
    case 23:
        variables->inUse = 0;
        frame->usePoint = pSS->m_rThis;
        variables->guestScript = 0;
        ScriptImports.Zusepoint__Unlock(frame->usePoint);
        SF.SendScriptCommand(pSS->m_rThis, MSG_evswitchtoidle, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 24)) {
            return 0.0f;
        }
    case 9:
    case 24:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
