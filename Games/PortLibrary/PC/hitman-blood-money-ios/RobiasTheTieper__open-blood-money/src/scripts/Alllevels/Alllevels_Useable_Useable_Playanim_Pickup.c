#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Playanim_Pickup.h"
#include "Alllevels/Human.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItemAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_IdleState;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

extern anim Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PullGun_Left;

extern anim Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PutGun_Left;

const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_root_run_fc;
const STATECONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_root;
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_UseObject_fc;
f32 Alllevels_Useable_Useable_Playanim_Pickup_root_enter(ScriptState *pSS);
void Alllevels_Useable_Useable_Playanim_Pickup_Imports(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playanim_Pickup_root_run(ScriptState *pSS);
void Alllevels_Useable_Useable_Playanim_Pickup_StaticImports(ScriptState *pSS);
void Alllevels_Useable_Useable_Playanim_Pickup_Initialize(void);
void Alllevels_Useable_Useable_Playanim_Pickup_UnpackResources(ScriptState *pSS);
void Alllevels_Useable_Useable_Playanim_Pickup_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Useable_Useable_Playanim_Pickup_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Useable_Useable_Playanim_Pickup_functions[] = {
    &Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &Alllevels_Useable_Useable_Playanim_Pickup_UseObject_fc,
};
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_root_enter_fc = { Alllevels_Useable_Useable_Playanim_Pickup_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_fc = { Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint, sizeof(Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_root_run_fc = { Alllevels_Useable_Useable_Playanim_Pickup_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_UseObject_fc = { Alllevels_Useable_Useable_Playanim_Pickup_UseObject, sizeof(Alllevels_Useable_Useable_Playanim_Pickup_UseObject_Frame), SC_LOCALS_SIZE(Alllevels_Useable_Useable_Playanim_Pickup_UseObject_Frame, outcomes), 0 };
static unsigned short Alllevels_Useable_Useable_Playanim_Pickup_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Playanim_Pickup_Variables, firstPath), SC_MEMBER_END(Alllevels_Useable_Useable_Playanim_Pickup_Variables, thirdPath), FIXUP_END };
const STATECONTROLLER Alllevels_Useable_Useable_Playanim_Pickup_root = { &Alllevels_Useable_Useable_Playanim_Pickup_root_run_fc, &Alllevels_Useable_Useable_Playanim_Pickup_root_enter_fc, 0, 0, Alllevels_Useable_Useable_Playanim_Pickup_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, Alllevels_Useable_Useable_Playanim_Pickup_root_strings };
static const SCRIPTIMPORT Alllevels_Useable_Useable_Playanim_Pickup_properties[] = { { SIT_STRING, 1 }, { SIT_LONG, 1 }, { SIT_STRING, 1 }, { SIT_LONG, 1 }, { SIT_STRING, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Useable_Useable_Playanim_Pickup_statics[] = { { SGST_RAW, sizeof(Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PullGun_Left), &Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PullGun_Left }, { SGST_RAW, sizeof(Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PutGun_Left), &Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PutGun_Left }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playanim_Pickup = {
    "Alllevels_Useable_Useable_Playanim_Pickup",
    sizeof(Alllevels_Useable_Useable_Playanim_Pickup_Variables),
    0x0,
    &Alllevels_Useable_Useable_Playanim_Pickup_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    Alllevels_Useable_Useable_Playanim_Pickup_Initialize,
    Alllevels_Useable_Useable_Playanim_Pickup_statics,
    Alllevels_Useable_Useable_Playanim_Pickup_Imports,
    Alllevels_Useable_Useable_Playanim_Pickup_StaticImports,
    Alllevels_Useable_Useable_Playanim_Pickup_UnpackResources,
    Alllevels_Useable_Useable_Playanim_Pickup_UnpackStaticResources,
    Alllevels_Useable_Useable_Playanim_Pickup_properties
};

f32 Alllevels_Useable_Useable_Playanim_Pickup_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playanim_Pickup_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->firstClip = 0;
        pScriptVariables->secondClip = 0;
        pScriptVariables->thirdClip = 0;
        pScriptVariables->inUse = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Useable_Useable_Playanim_Pickup_Imports(ScriptState *pSS) {
    Alllevels_Useable_Useable_Playanim_Pickup_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->firstPath, sizeof(pScriptVariables->firstPath));
    SF.Input(&pScriptVariables->firstRepeats, sizeof(pScriptVariables->firstRepeats));
    SF.Input(&pScriptVariables->secondPath, sizeof(pScriptVariables->secondPath));
    SF.Input(&pScriptVariables->secondRepeats, sizeof(pScriptVariables->secondRepeats));
    SF.Input(&pScriptVariables->thirdPath, sizeof(pScriptVariables->thirdPath));
    SF.Input(&pScriptVariables->thirdRepeats, sizeof(pScriptVariables->thirdRepeats));
    SF.Input(&pScriptVariables->item, sizeof(pScriptVariables->item));
    SF.Input(&pScriptVariables->destination, sizeof(pScriptVariables->destination));
}

f32 Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_Frame *frame;
    const volatile Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_Frame *vframe;
    Alllevels_Useable_Useable_Playanim_Pickup_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile Alllevels_Useable_Useable_Playanim_Pickup_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->pickupFlags & 1) {
            frame->result = 0;
            break;
        }
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        ScriptImports.Zusepoint__Relocate(vframe->m_rThis);
        pScriptVariables->inUse = 1;
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Useable_Useable_Playanim_Pickup_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Useable_Useable_Playanim_Pickup_root_enter_fc);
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

void Alllevels_Useable_Useable_Playanim_Pickup_StaticImports(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Playanim_Pickup_Initialize(void) {
    Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PullGun_Left = 0;
    Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PutGun_Left = 0;
}

void Alllevels_Useable_Useable_Playanim_Pickup_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Useable_Useable_Playanim_Pickup_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    Alllevels_Human_PlaceRightHandItemAtObject_Frame Alllevels_Human_PlaceRightHandItemAtObject;
} Alllevels_Useable_Useable_Playanim_Pickup_UseObject_Children;

f32 Alllevels_Useable_Useable_Playanim_Pickup_UseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF actorScript;
        volatile u8 outcomes;
        volatile s32 repeatIndex;
        volatile REF usePoint;
    } PickupFrame;
    typedef struct {
        LocalVarEntry header;
        u8 reached;
        u8 flags;
        f32 stopDistance;
        REF usePoint;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 done;
        REF item;
        REF destination;
    } ItemArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    enum { ReturnApproach = 1,
        FirstApproach = 2,
        PickupResult = 4,
        SecondApproach = 8,
        CanPerform = 16 };
    enum { OneShot = 1,
        AlienApproachOffset = 0xC8,
        MinimumFrameSize = sizeof(Alllevels_Useable_Useable_Playanim_Pickup_UseObject_Children) };
    LocalVarEntry *pFrame;
    Alllevels_Useable_Useable_Playanim_Pickup_Variables *variables;
    PickupFrame *pickup;
    const FUNCTIONCONTROLLER *approach;
    ScriptState *actor;
    u16 frameSize = MinimumFrameSize;
    u16 size;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    pickup = (PickupFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (pickup->actorScript != 0) {
            size = SF.GetAlienVirtualTableEntry(pickup->actorScript, AlienApproachOffset)->m_lInputSize;
            if (frameSize < size) {
                frameSize = size;
            }
        }
        if (pickup->actorScript != 0) {
            size = SF.GetAlienVirtualTableEntry(pickup->actorScript, AlienApproachOffset)->m_lInputSize;
            if (frameSize < size) {
                frameSize = size;
            }
        }
        if (pickup->actorScript != 0) {
            size = SF.GetAlienVirtualTableEntry(pickup->actorScript, AlienApproachOffset)->m_lInputSize;
            if (frameSize < size) {
                frameSize = size;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = 22;
    case 1:
        if (variables->firstRepeats != 0 && variables->firstPath != "" && variables->firstClip == 0) {
            actor = SF.GetAlienScriptState(pickup->actorScript);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            variables->firstClip = ScriptImports.Zlink__Getanim(actor->m_rThis, variables->firstPath);
        }
        if (variables->secondRepeats != 0 && variables->secondPath != "" && variables->secondClip == 0) {
            actor = SF.GetAlienScriptState(pickup->actorScript);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            variables->secondClip = ScriptImports.Zlink__Getanim(actor->m_rThis, variables->secondPath);
        }
        if (variables->thirdRepeats != 0 && variables->thirdPath != "" && variables->thirdClip == 0) {
            actor = SF.GetAlienScriptState(pickup->actorScript);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            variables->thirdClip = ScriptImports.Zlink__Getanim(actor->m_rThis, variables->thirdPath);
        }
        if (Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PullGun_Left == 0) {
            actor = SF.GetAlienScriptState(pickup->actorScript);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PullGun_Left = ScriptImports.Zlink__Getanim(actor->m_rThis, "/Weapon/PullGun_Left");
        }
        if (Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PutGun_Left == 0) {
            actor = SF.GetAlienScriptState(pickup->actorScript);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            Alllevels_Useable_Useable_Playanim_Pickup_savedAnim_Weapon_PutGun_Left = ScriptImports.Zlink__Getanim(actor->m_rThis, "/Weapon/PutGun_Left");
        }
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        approach = SF.GetAlienVirtualTableEntry(pickup->actorScript, AlienApproachOffset);
        if (pickup->actorScript != 0) {
            u16 required = approach->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < required) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, required);
            }
        }
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->usePoint = pSS->m_rThis;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->flags &= ~1;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->stopDistance = 10.0f;
        return __ob_rt_alien_call(pSS, pickup->actorScript, pFrame, 2, approach);
    case 2:
        pickup->outcomes = (pickup->outcomes & ~FirstApproach) |
            ((((const ApproachArguments *)pFrame->m_pNextVariables)->reached & 1) << 1);
        pickup->outcomes |= CanPerform;
        if (variables->item != 0) {
            actor = SF.GetAlienScriptState(pickup->actorScript);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            if (ScriptImports.Item__Getowner(variables->item) == 0 &&
                ScriptImports.Scene__Getdistancebetweenobjects(actor->m_rThis, variables->item) < 170.0f) {
                ((ItemArguments *)pFrame->m_pNextVariables)->item = variables->item;
                return __ob_rt_alien_call(pSS, pickup->actorScript, pFrame, 3, &Alllevels_Human_PickUpItemWithRightHand_fc);
            }
            pickup->outcomes &= ~CanPerform;
        }
approachAgain:
        approach = SF.GetAlienVirtualTableEntry(pickup->actorScript, AlienApproachOffset);
        if (pickup->actorScript != 0) {
            u16 required = approach->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < required) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, required);
            }
        }
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->usePoint = pSS->m_rThis;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->flags &= ~1;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->stopDistance = 10.0f;
        return __ob_rt_alien_call(pSS, pickup->actorScript, pFrame, 4, approach);
    case 3:
        pickup->outcomes = (pickup->outcomes & ~PickupResult) |
            ((((const ItemArguments *)pFrame->m_pNextVariables)->done & 1) << 2);
        goto approachAgain;
    case 4:
        pickup->outcomes = (pickup->outcomes & ~SecondApproach) |
            ((((const ApproachArguments *)pFrame->m_pNextVariables)->reached & 1) << 3);
        if (pickup->outcomes & CanPerform) {
            if (variables->firstClip != 0) {
                pickup->repeatIndex = 0;
            case 5:
            case 8:
playFirst:
                if (pickup->repeatIndex < variables->firstRepeats) {
                    {
                        volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
                        args->clip = variables->firstClip;
                        args->mode = OneShot;
                    }
                    return __ob_rt_alien_call(pSS, pickup->actorScript, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                }
            }
        case 9:
            if (variables->secondClip != 0) {
                pickup->repeatIndex = 0;
            case 10:
            case 13:
playSecond:
                if (pickup->repeatIndex < variables->secondRepeats) {
                    {
                        volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
                        args->clip = variables->secondClip;
                        args->mode = OneShot;
                    }
                    return __ob_rt_alien_call(pSS, pickup->actorScript, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                }
            }
        case 14:
            if (variables->thirdClip != 0) {
                pickup->repeatIndex = 0;
            case 15:
            case 18:
playThird:
                if (pickup->repeatIndex < variables->thirdRepeats) {
                    {
                        volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
                        args->clip = variables->thirdClip;
                        args->mode = OneShot;
                    }
                    return __ob_rt_alien_call(pSS, pickup->actorScript, pFrame, 16, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                }
            }
        }
    case 19:
        actor = SF.GetAlienScriptState(pickup->actorScript);
        if (actor == NULL) {
            return SC_TERMINATE;
        }
        if (variables->item != 0 && ScriptImports.Item__Getowner(variables->item) == actor->m_rThis) {
            approach = SF.GetAlienVirtualTableEntry(pickup->actorScript, AlienApproachOffset);
            if (pickup->actorScript != 0) {
                u16 required = approach->m_lInputSize;
                if (pFrame->m_lNextVariablesSize < required) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, required);
                }
            }
            ((volatile ApproachArguments *)pFrame->m_pNextVariables)->usePoint = pSS->m_rThis;
            ((volatile ApproachArguments *)pFrame->m_pNextVariables)->flags &= ~1;
            ((volatile ApproachArguments *)pFrame->m_pNextVariables)->stopDistance = 10.0f;
            return __ob_rt_alien_call(pSS, pickup->actorScript, pFrame, 20, approach);
        } else {
        case 21:
            if (__ob_rt_check_timeout(pSS, 22)) {
                return 0.0f;
            }
        case 22:
            pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
            variables->inUse = 0;
            pickup->usePoint = pSS->m_rThis;
            ScriptImports.Zusepoint__Unlock(pickup->usePoint);
            break;
        }
    case 6:
    case 7:
        ++pickup->repeatIndex;
        if (!__ob_rt_check_timeout(pSS, 8)) {
            goto playFirst;
        }
        return 0.0f;
    case 11:
    case 12:
        ++pickup->repeatIndex;
        if (!__ob_rt_check_timeout(pSS, 13)) {
            goto playSecond;
        }
        return 0.0f;
    case 16:
    case 17:
        ++pickup->repeatIndex;
        if (!__ob_rt_check_timeout(pSS, 18)) {
            goto playThird;
        }
        return 0.0f;
    case 20: {
        volatile ItemArguments *putDown = (volatile ItemArguments *)pFrame->m_pNextVariables;
        u8 approached = ((const ApproachArguments *)putDown)->reached;
        pickup->outcomes = (pickup->outcomes & ~ReturnApproach) | (approached & 1);
        putDown->item = variables->item;
        putDown->destination = variables->destination;
        putDown->done |= 1;
        return __ob_rt_alien_call(pSS, pickup->actorScript, pFrame, 21, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
