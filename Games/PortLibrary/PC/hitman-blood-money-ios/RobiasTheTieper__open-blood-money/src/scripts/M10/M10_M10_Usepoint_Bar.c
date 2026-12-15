#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Human.h"

#define M10_M10_USEPOINT_BAR_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 orderFlags; \
        struct { \
            u8 orderPending : 1; \
            u8 flag0_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF bartender; \
    REF bartenderPos; \
    REF bottlePos; \
    REF glassPos; \
    REF bottleItem; \
    REF glassItem;

typedef struct {
    M10_M10_USEPOINT_BAR_VARIABLES
} M10_M10_Usepoint_Bar_Variables;
typedef char check_m10_m10_usepoint_bar_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Usepoint_Bar_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} M10_M10_Usepoint_Bar_TryReserveUsePoint_Frame;
typedef char check_m10_m10_usepoint_bar_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Usepoint_Bar_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 pickupRes : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 orderTime;
    u8 unknown20[4];
    REF bartender;
    anim shrugAnim;
    anim drinkAnim;
    REF selfRef;
} M10_M10_Usepoint_Bar_UseObject_Frame;
typedef char check_m10_m10_usepoint_bar_useobject_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Usepoint_Bar_UseObject_Frame) == 0x30) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_state1_run_fc;
const STATECONTROLLER M10_M10_Usepoint_Bar_state1;
const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_root_run_fc;
const STATECONTROLLER M10_M10_Usepoint_Bar_root;
const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_UseObject_fc;
void M10_M10_Usepoint_Bar_state1_on_message_ab2(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Usepoint_Bar_state1_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Usepoint_Bar_state1_run(ScriptState *pSS);
f32 M10_M10_Usepoint_Bar_root_enter(ScriptState *pSS);
void M10_M10_Usepoint_Bar_Imports(ScriptState *pSS);
f32 M10_M10_Usepoint_Bar_TryReserveUsePoint(ScriptState *pSS);
f32 M10_M10_Usepoint_Bar_root_run(ScriptState *pSS);
void M10_M10_Usepoint_Bar_StaticImports(ScriptState *pSS);
void M10_M10_Usepoint_Bar_Initialize(void);
void M10_M10_Usepoint_Bar_UnpackResources(ScriptState *pSS);
void M10_M10_Usepoint_Bar_UnpackStaticResources(ScriptState *pSS);
f32 M10_M10_Usepoint_Bar_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Usepoint_Bar_functions[] = {
    &M10_M10_Usepoint_Bar_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M10_M10_Usepoint_Bar_UseObject_fc,
};
const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_state1_run_fc = { M10_M10_Usepoint_Bar_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_root_enter_fc = { M10_M10_Usepoint_Bar_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_TryReserveUsePoint_fc = { M10_M10_Usepoint_Bar_TryReserveUsePoint, sizeof(M10_M10_Usepoint_Bar_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M10_M10_Usepoint_Bar_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_root_run_fc = { M10_M10_Usepoint_Bar_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Usepoint_Bar_UseObject_fc = { M10_M10_Usepoint_Bar_UseObject, sizeof(M10_M10_Usepoint_Bar_UseObject_Frame), SC_LOCALS_SIZE(M10_M10_Usepoint_Bar_UseObject_Frame, callFlags), 0 };
const STATECONTROLLER M10_M10_Usepoint_Bar_root = { &M10_M10_Usepoint_Bar_root_run_fc, &M10_M10_Usepoint_Bar_root_enter_fc, 0, 0, M10_M10_Usepoint_Bar_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER M10_M10_Usepoint_Bar_state1 = { &M10_M10_Usepoint_Bar_state1_run_fc, 0, 0, M10_M10_Usepoint_Bar_state1_messages, M10_M10_Usepoint_Bar_functions, 2, 2, &M10_M10_Usepoint_Bar_root, 0 };
static const SCRIPTIMPORT M10_M10_Usepoint_Bar_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Usepoint_Bar_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Usepoint_Bar = {
    "M10_M10_Usepoint_Bar",
    sizeof(M10_M10_Usepoint_Bar_Variables),
    0x0,
    &M10_M10_Usepoint_Bar_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M10_M10_Usepoint_Bar_Initialize,
    M10_M10_Usepoint_Bar_statics,
    M10_M10_Usepoint_Bar_Imports,
    M10_M10_Usepoint_Bar_StaticImports,
    M10_M10_Usepoint_Bar_UnpackResources,
    M10_M10_Usepoint_Bar_UnpackStaticResources,
    M10_M10_Usepoint_Bar_properties
};

void M10_M10_Usepoint_Bar_state1_on_message_ab2(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Usepoint_Bar_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->orderPending = 1;
}

void M10_M10_Usepoint_Bar_state1_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_evm10_drinkserved:
        M10_M10_Usepoint_Bar_state1_on_message_ab2(pSS, msg, pData);
        return;
    }
}

f32 M10_M10_Usepoint_Bar_state1_run(ScriptState *pSS) {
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

f32 M10_M10_Usepoint_Bar_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Usepoint_Bar_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag0_1 = 0;
        pScriptVariables->orderPending = 0;
        ScriptImports.Zgeom__Copyobjectposdir(pScriptVariables->glassItem, pScriptVariables->glassPos);
        ScriptImports.Zgeom__Copyobjectposdir(pScriptVariables->bottleItem, pScriptVariables->bottlePos);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Usepoint_Bar_Imports(ScriptState *pSS) {
    M10_M10_Usepoint_Bar_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->bartender, sizeof(pScriptVariables->bartender));
    SF.Input(&pScriptVariables->bartenderPos, sizeof(pScriptVariables->bartenderPos));
    SF.Input(&pScriptVariables->bottleItem, sizeof(pScriptVariables->bottleItem));
    SF.Input(&pScriptVariables->glassItem, sizeof(pScriptVariables->glassItem));
    SF.Input(&pScriptVariables->bottlePos, sizeof(pScriptVariables->bottlePos));
    SF.Input(&pScriptVariables->glassPos, sizeof(pScriptVariables->glassPos));
}

f32 M10_M10_Usepoint_Bar_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Usepoint_Bar_TryReserveUsePoint_Frame *frame;
    const volatile M10_M10_Usepoint_Bar_TryReserveUsePoint_Frame *vframe;
    s32 orderFlags2;
    M10_M10_Usepoint_Bar_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Usepoint_Bar_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile M10_M10_Usepoint_Bar_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        orderFlags2 = pScriptVariables->orderFlags;
        if (orderFlags2 & 2) {
            frame->result = 0;
            break;
        }
        pScriptVariables->orderFlags = orderFlags2 | 2;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Usepoint_Bar_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Usepoint_Bar_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Usepoint_Bar_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M10_M10_Usepoint_Bar_StaticImports(ScriptState *pSS) {
}

void M10_M10_Usepoint_Bar_Initialize(void) {
}

void M10_M10_Usepoint_Bar_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Usepoint_Bar_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
} M10_M10_Usepoint_Bar_UseObject_Children;

f32 M10_M10_Usepoint_Bar_UseObject(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 4];
        u8 pickupRes : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        REF actor;
        u8 callFlags;
        u8 pad19[3];
        f32 orderTime;
        MoveResult moveRes;
        REF bartender;
        anim shrugAnim;
        anim drinkAnim;
        REF selfRef;
    } BarFrame;
    typedef char check_bar_frame[(sizeof(void *) != 4 ||
                                     (SC_MEMBER_OFFSET(BarFrame, actor) == 0x14 &&
                                         SC_MEMBER_OFFSET(BarFrame, callFlags) == 0x18 &&
                                         SC_MEMBER_OFFSET(BarFrame, orderTime) == 0x1C &&
                                         SC_MEMBER_OFFSET(BarFrame, moveRes) == 0x20 &&
                                         SC_MEMBER_OFFSET(BarFrame, bartender) == 0x24 &&
                                         SC_MEMBER_OFFSET(BarFrame, shrugAnim) == 0x28 &&
                                         SC_MEMBER_OFFSET(BarFrame, drinkAnim) == 0x2A &&
                                         SC_MEMBER_OFFSET(BarFrame, selfRef) == 0x2C))
            ? 1
            : -1];
    typedef struct {
        REF bartenderPos;
        REF bottleItem;
        REF glassItem;
        REF bottlePos;
        REF glassPos;
        REF barPoint;
    } DrinkOrderMessage;
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 4];
        u8 run : 1;
        u8 : 7;
    } MoveBitView;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        u8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveTargetArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        uptr item;
    } PickupArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag0 : 1;
        u8 : 7;
    } FlagBitView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15;
        anim clip;
    } PlayUbArgs;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        REF item;
        REF target;
    } PlaceItemArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Usepoint_Bar_UseObject_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Usepoint_Bar_Variables *variables = pSS->m_pScriptVariables;
    volatile BarFrame *vframe = (volatile BarFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = 13;
    case 1:
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = pSS->m_rThis;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        }
    case 2:
        vframe->moveRes = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        vframe->bartender = variables->bartender;
        if (ScriptImports.Zactor__Isawake(vframe->bartender) != 0 &&
            ScriptImports.Zgeom__Getdistancetoobject(vframe->bartender, vframe->actor) < 1000.0f) {
            SF.SendCommand(variables->bartender, MSG_evm10_orderdrink,
                &(DrinkOrderMessage){
                    variables->bartenderPos,
                    variables->bottleItem,
                    variables->glassItem,
                    variables->bottlePos,
                    variables->glassPos,
                    pSS->m_rThis },
                pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
            vframe->orderTime = ScriptImports.Engine__Gettime();
        case 4:
        case 5:
        case 7:
            if (!variables->orderPending && !(20.0f <= ScriptImports.Engine__Gettime() - vframe->orderTime)) {
                if (__ob_rt_check_timeout(pSS, 6)) {
                    return 0.0f;
                }
            case 6:
                pFrame->m_lFunctionIndex = 7;
                return 0.5f;
            }
        }
    case 8:
        if (variables->orderPending) {
            ((volatile PickupArgs *)pFrame->m_pNextVariables)->item = variables->glassItem;
            return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 9, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        case 9: {
            ScriptState *alien;
            ((volatile FrameBitFlags *)pFrame)->pickupRes = ((const PickupArgs *)pFrame->m_pNextVariables)->status.result;
            alien = SF.GetAlienScriptState(vframe->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            vframe->drinkAnim = ScriptImports.Zlink__Getanim(alien->m_rThis, "/Eat_Drink/UB_Stand_Drink");
            {
                volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                args->clip = vframe->drinkAnim;
                ((volatile FlagBitView *)args)->flag0 = 0;
                return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 10, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            }
        }
        case 10: {
            volatile PlaceItemArgs *args = (volatile PlaceItemArgs *)pFrame->m_pNextVariables;
            args->item = variables->glassItem;
            args->target = variables->glassPos;
            ((volatile FlagBitView *)args)->flag0 = 1;
            return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 11, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        }
        } else {
            ScriptState *alien = SF.GetAlienScriptState(vframe->actor);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            vframe->shrugAnim = ScriptImports.Zlink__Getanim(alien->m_rThis, "/UpperBody/Shrug_Shoulder");
            {
                volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                args->clip = vframe->shrugAnim;
                ((volatile FlagBitView *)args)->flag0 = 0;
                return __ob_rt_alien_call(pSS, vframe->actor, pFrame, 12, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            }
        }
    case 11:
    case 12:
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
    case 13:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        variables->orderPending = 0;
        variables->flag0_1 = 0;
        vframe->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->selfRef);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
