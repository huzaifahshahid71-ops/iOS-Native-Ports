#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Human.h"
#include "Alllevels_Basefunc.h"

#define M01_M01_USEABLE_TASTEWINE_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 tasteFlags; \
        struct { \
            u8 flag0_0 : 1; \
            u8 isReserved : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF wineGlass; \
    REF glassHomeSpot;

typedef struct {
    M01_M01_USEABLE_TASTEWINE_VARIABLES
} M01_M01_Useable_Tastewine_Variables;
typedef char check_m01_m01_useable_tastewine_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Tastewine_Variables) == 0xc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} M01_M01_Useable_Tastewine_TryReserveUsePoint_Frame;
typedef char check_m01_m01_useable_tastewine_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Tastewine_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 flag18_1 : 1;
            u8 flag18_2 : 1;
            u8 flag18_3 : 1;
            u8 flag18_4 : 1;
            u8 flag18_5 : 1;
            u8 flag18_6 : 1;
            u8 : 1;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 infectionType;
    s32 pickupFrame;
    s32 putDownFrame;
    u8 unknown28[12];
    REF unlockUsepoint;
    REF pickupActor;
    REF userScriptCopy;
    REF cleanupActor;
} M01_M01_Useable_Tastewine_UseObject_Frame;
typedef char check_m01_m01_useable_tastewine_useobject_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Tastewine_UseObject_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 usePoint;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 flag14_8 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
} M01_M01_Useable_Tastewine_UnlockUsePoint_Frame;
typedef char check_m01_m01_useable_tastewine_unlockusepoint_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Useable_Tastewine_UnlockUsePoint_Frame) == 0x18) ? 1 : -1];

extern anim M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine;
extern anim M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp;
extern anim M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PutDown;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_BeginInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItemAtObject_fc;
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

const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_UnlockUsePoint_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_state1_run_fc;
const STATECONTROLLER M01_M01_Useable_Tastewine_state1;
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_root_run_fc;
const STATECONTROLLER M01_M01_Useable_Tastewine_root;
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_UseObject_fc;
f32 M01_M01_Useable_Tastewine_root_enter(ScriptState *pSS);
f32 M01_M01_Useable_Tastewine_UnlockUsePoint(ScriptState *pSS);
void M01_M01_Useable_Tastewine_Imports(ScriptState *pSS);
f32 M01_M01_Useable_Tastewine_state1_run(ScriptState *pSS);
f32 M01_M01_Useable_Tastewine_TryReserveUsePoint(ScriptState *pSS);
f32 M01_M01_Useable_Tastewine_root_run(ScriptState *pSS);
void M01_M01_Useable_Tastewine_StaticImports(ScriptState *pSS);
void M01_M01_Useable_Tastewine_Initialize(void);
void M01_M01_Useable_Tastewine_UnpackResources(ScriptState *pSS);
void M01_M01_Useable_Tastewine_UnpackStaticResources(ScriptState *pSS);
f32 M01_M01_Useable_Tastewine_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Useable_Tastewine_functions[] = {
    &M01_M01_Useable_Tastewine_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M01_M01_Useable_Tastewine_UseObject_fc,
};
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_root_enter_fc = { M01_M01_Useable_Tastewine_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_UnlockUsePoint_fc = { M01_M01_Useable_Tastewine_UnlockUsePoint, sizeof(M01_M01_Useable_Tastewine_UnlockUsePoint_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Tastewine_UnlockUsePoint_Frame, usePoint), 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_state1_run_fc = { M01_M01_Useable_Tastewine_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_TryReserveUsePoint_fc = { M01_M01_Useable_Tastewine_TryReserveUsePoint, sizeof(M01_M01_Useable_Tastewine_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Tastewine_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_root_run_fc = { M01_M01_Useable_Tastewine_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Useable_Tastewine_UseObject_fc = { M01_M01_Useable_Tastewine_UseObject, sizeof(M01_M01_Useable_Tastewine_UseObject_Frame), SC_LOCALS_SIZE(M01_M01_Useable_Tastewine_UseObject_Frame, callFlags), 0 };
const STATECONTROLLER M01_M01_Useable_Tastewine_root = { &M01_M01_Useable_Tastewine_root_run_fc, &M01_M01_Useable_Tastewine_root_enter_fc, 0, 0, M01_M01_Useable_Tastewine_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER M01_M01_Useable_Tastewine_state1 = { &M01_M01_Useable_Tastewine_state1_run_fc, 0, 0, 0, M01_M01_Useable_Tastewine_functions, 2, 2, &M01_M01_Useable_Tastewine_root, 0 };
static const SCRIPTIMPORT M01_M01_Useable_Tastewine_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Useable_Tastewine_statics[] = { { SGST_RAW, sizeof(M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine), &M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine }, { SGST_RAW, sizeof(M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp), &M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp }, { SGST_RAW, sizeof(M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PutDown), &M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PutDown }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Useable_Tastewine = {
    "M01_M01_Useable_Tastewine",
    sizeof(M01_M01_Useable_Tastewine_Variables),
    0x0,
    &M01_M01_Useable_Tastewine_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M01_M01_Useable_Tastewine_Initialize,
    M01_M01_Useable_Tastewine_statics,
    M01_M01_Useable_Tastewine_Imports,
    M01_M01_Useable_Tastewine_StaticImports,
    M01_M01_Useable_Tastewine_UnpackResources,
    M01_M01_Useable_Tastewine_UnpackStaticResources,
    M01_M01_Useable_Tastewine_properties
};

f32 M01_M01_Useable_Tastewine_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Useable_Tastewine_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isReserved = 0;
        pScriptVariables->flag0_0 = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Useable_Tastewine_UnlockUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Useable_Tastewine_UnlockUsePoint_Frame *frame;
    const volatile M01_M01_Useable_Tastewine_UnlockUsePoint_Frame *vframe;
    M01_M01_Useable_Tastewine_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Useable_Tastewine_UnlockUsePoint_Frame *)pFrame;
    vframe = (const volatile M01_M01_Useable_Tastewine_UnlockUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isReserved = 0;
        *(u32 *)&frame->usePoint = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->usePoint);
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Useable_Tastewine_Imports(ScriptState *pSS) {
    M01_M01_Useable_Tastewine_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->wineGlass, sizeof(pScriptVariables->wineGlass));
    SF.Input(&pScriptVariables->glassHomeSpot, sizeof(pScriptVariables->glassHomeSpot));
}

f32 M01_M01_Useable_Tastewine_state1_run(ScriptState *pSS) {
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

f32 M01_M01_Useable_Tastewine_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Useable_Tastewine_TryReserveUsePoint_Frame *frame;
    const volatile M01_M01_Useable_Tastewine_TryReserveUsePoint_Frame *vframe;
    M01_M01_Useable_Tastewine_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Useable_Tastewine_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile M01_M01_Useable_Tastewine_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->tasteFlags & 2) {
            frame->result = 0;
            break;
        }
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        pScriptVariables->isReserved = 1;
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Useable_Tastewine_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Useable_Tastewine_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Useable_Tastewine_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M01_M01_Useable_Tastewine_StaticImports(ScriptState *pSS) {
}

void M01_M01_Useable_Tastewine_Initialize(void) {
    M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine = 0;
    M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp = 0;
    M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PutDown = 0;
}

void M01_M01_Useable_Tastewine_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Useable_Tastewine_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    Alllevels_Human_PlaceRightHandItemAtObject_Frame Alllevels_Human_PlaceRightHandItemAtObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    Alllevels_Perceptionconverter_SetMinInterestLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    M01_M01_Useable_Tastewine_UnlockUsePoint_Frame M01_M01_Useable_Tastewine_UnlockUsePoint;
    Alllevels_Basefunc_BeginInfectionCountdown_Frame Alllevels_Basefunc_BeginInfectionCountdown;
} M01_M01_Useable_Tastewine_UseObject_Children;

f32 M01_M01_Useable_Tastewine_UseObject(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord baseFlags;
        u8 beforeInfection[SC_MEMBER_OFFSET(Alllevels_Human_Variables, status) + 0x3 - SC_MEMBER_OFFSET(Alllevels_Human_Variables, lastVisualFlags)];
        s8 infectionType;
    } AlienHumanWineVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum { TasteMoveNone } TasteMoveResult;
    typedef struct {
        LocalVarEntry header;
        volatile REF userScript;
        FlagBits8 actionFlags;
        u8 pad19[3];
        s32 infectionType;
        s32 pickupFrame;
        s32 putDownFrame;
        TasteMoveResult moveToPointResult;
        TasteMoveResult moveToGlassResult;
        TasteMoveResult returnMoveResult;
        REF unlockUsepoint;
        REF pickupActor;
        REF userScriptCopy;
        REF cleanupActor;
    } TasteWineFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } ModeArguments;
    typedef struct {
        LocalVarEntry header;
        TasteMoveResult moveResult;
        FlagBits8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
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
        FlagBits8 result;
        u8 pad15[3];
        REF item;
    } PickUpItemArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15[3];
        REF item;
        REF targetSpot;
    } PlaceItemArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } HandPropArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    enum {
        BaseCallFrameSize = sizeof(M01_M01_Useable_Tastewine_UseObject_Children),
        SlotTurnToObject = 0xC8,
        ExitIndex = 24,
        PlayOnce = 1,
        InfectionPoison = 0xD,
        InfectionSedative = 0xE
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Useable_Tastewine_Variables *vars = pSS->m_pScriptVariables;
    TasteWineFrame *frame = (TasteWineFrame *)pFrame;
    volatile TasteWineFrame *vframe = frame;
    ScriptState *alien;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (frame->userScript != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        if (frame->userScript != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        if (frame->userScript != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        if (frame->userScript != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = ExitIndex;
    case 1: {
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Item__Getrhanditem(alien->m_rThis) != 0) {
            alien = SF.GetAlienScriptState(frame->userScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            if (ScriptImports.Item__Getrhanditem(alien->m_rThis) != vars->wineGlass) {
                break;
            }
        }
        ((volatile ModeArguments *)pFrame->m_pNextVariables)->mode = 2;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
    }
    case 2: {
        MoveArguments *move;
        if ((s16)M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine == 0) {
            alien = SF.GetAlienScriptState(frame->userScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine = ScriptImports.Zlink__Getanim(alien->m_rThis, "/_Special/TasteWine");
        }
        if ((s16)M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp == 0) {
            alien = SF.GetAlienScriptState(frame->userScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp = ScriptImports.Zlink__Getanim(alien->m_rThis, "/_Special/TasteWine_PickUp");
        }
        if ((s16)M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PutDown == 0) {
            alien = SF.GetAlienScriptState(frame->userScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PutDown = ScriptImports.Zlink__Getanim(alien->m_rThis, "/_Special/TasteWine_PutDown");
        }
        move = (MoveArguments *)pFrame->m_pNextVariables;
        ((volatile MoveArguments *)move)->target = pSS->m_rThis;
        pSS->m_Flags &= (u16)~SC_DEFER_ASYNC_CALLS;
        {
            volatile MoveArguments *vargs = (volatile MoveArguments *)move;
            vargs->callback = NULL;
            vargs->flags.b0 = 0;
        }
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
    }
    case 3:
        vframe->moveToPointResult = *(const TasteMoveResult *)&((M01_M01_Useable_Tastewine_UnlockUsePoint_Frame *)pFrame->m_pNextVariables)->usePoint;
        vframe->userScriptCopy = frame->userScript;
        if (vars->flag0_0) {
            volatile MoveArguments *move;
            alien = SF.GetAlienScriptState(frame->userScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zactor__Setstopdistance(alien->m_rThis, -40.0f);
            move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->wineGlass;
            move->callback = NULL;
            move->flags.b0 = 0;
            return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        } else {
            alien = SF.GetAlienScriptState(frame->userScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            if (170.0f < ScriptImports.Scene__Getdistancebetweenobjects(alien->m_rThis, vars->wineGlass)) {
                __ob_rt_call(pSS, pFrame, 9, &M01_M01_Useable_Tastewine_UnlockUsePoint_fc);
                return SC_CONTINUE;
            }
            if (ScriptImports.Item__Getowner(vars->wineGlass) == 0) {
                const FUNCTIONCONTROLLER *turnFn = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject);
                volatile TurnArguments *turn;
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
                return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 10, turnFn);
            } else {
                alien = SF.GetAlienScriptState(frame->userScript);
                if (alien == NULL) {
                    return SC_TERMINATE;
                }
                if (ScriptImports.Item__Getowner(vars->wineGlass) == alien->m_rThis) {
                    const FUNCTIONCONTROLLER *turnFn = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject);
                    volatile TurnArguments *turn;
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
                    return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 15, turnFn);
                } else {
                    __ob_rt_call(pSS, pFrame, 16, &M01_M01_Useable_Tastewine_UnlockUsePoint_fc);
                    return SC_CONTINUE;
                }
            }
        }
    case 4: {
        volatile PickUpItemArguments *pickup = (volatile PickUpItemArguments *)pFrame->m_pNextVariables;
        vframe->moveToGlassResult = ((const MoveArguments *)pickup)->moveResult;
        pickup->item = vars->wineGlass;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 5, &Alllevels_Human_PickUpItemWithRightHand_fc);
    }
    case 5: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        vframe->actionFlags.b5 = ((const PickUpItemArguments *)move)->result.b0;
        move->target = pSS->m_rThis;
        move->callback = NULL;
        move->flags.b0 = 0;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
    }
    case 6: {
        const FUNCTIONCONTROLLER *turnFn;
        volatile TurnArguments *turn;
        vframe->returnMoveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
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
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 7, turnFn);
    }
    case 7: {
        volatile PlaceItemArguments *place = (volatile PlaceItemArguments *)pFrame->m_pNextVariables;
        vframe->actionFlags.b6 = ((const TurnArguments *)place)->result.b0;
        place->item = vars->wineGlass;
        place->targetSpot = vars->glassHomeSpot;
        place->flags.b0 = 1;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 8, &Alllevels_Human_PlaceRightHandItemAtObject_fc);
    }
    case 8:
        vars->flag0_0 = 0;
    case 22:
    case 23:
finish_cleanup:
        if (__ob_rt_check_timeout(pSS, ExitIndex)) {
            return 0.0f;
        }
    case ExitIndex: {
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        vframe->cleanupActor = alien->m_rThis;
        ScriptImports.Zhm3Actor__Lockubanim(vframe->cleanupActor, 0);
        if (ScriptImports.Item__Getowner(vars->wineGlass) == alien->m_rThis) {
            alien = SF.GetAlienScriptState(frame->userScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Item__Sliprighthanditem(alien->m_rThis);
            vars->flag0_0 = 1;
        }
        ((volatile ModeArguments *)pFrame->m_pNextVariables)->mode = 0;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 25, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
    }
    case 10: {
        vframe->actionFlags.b0 = ((const TurnArguments *)pFrame->m_pNextVariables)->result.b0;
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((AlienHumanWineVariables *)alien->m_pScriptVariables)->baseFlags.bits.b12 = 0;
        ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 11, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
    }
    case 11: {
        volatile ScriptAnimationSegmentFrame *seg;
        ScriptImports.Zgeom__Copyobjectposdir(vars->glassHomeSpot, vars->wineGlass);
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        vframe->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(alien->m_rThis, M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp, eMeta_PICKUP);
        vframe->pickupActor = alien->m_rThis;
        ScriptImports.Zhm3Actor__Lockubanim(vframe->pickupActor, 0);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp;
        seg->mode = PlayOnce;
        seg->from = 0.0f;
        seg->to = (f32)vframe->pickupFrame;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
    }
    case 12: {
        volatile HandPropArguments *hand;
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        hand = (volatile HandPropArguments *)pFrame->m_pNextVariables;
        hand->actor = alien->m_rThis;
        hand->item = vars->wineGlass;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 13, &Alllevels_Human_AttachItemToRightHand_fc);
    }
    case 13: {
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        vframe->actionFlags.b1 = ((const HandPropArguments *)seg)->result.b0;
        seg->clip = M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->pickupFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 14, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
    }
    case 15:
        vframe->actionFlags.b2 = ((const TurnArguments *)pFrame->m_pNextVariables)->result.b0;
    case 14: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine;
        animArgs->mode = PlayOnce;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 17, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    }
    case 17: {
        const FUNCTIONCONTROLLER *turnFn = SF.GetAlienVirtualTableEntry(frame->userScript, SlotTurnToObject);
        volatile TurnArguments *turn;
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
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 18, turnFn);
    }
    case 18: {
        volatile ScriptAnimationSegmentFrame *seg;
        vframe->actionFlags.b3 = ((const TurnArguments *)pFrame->m_pNextVariables)->result.b0;
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        vframe->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(alien->m_rThis, M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PutDown, eMeta_END);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PutDown;
        seg->mode = PlayOnce;
        seg->from = 0.0f;
        seg->to = (f32)vframe->putDownFrame;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 19, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
    }
    case 19: {
        volatile HandPropArguments *hand;
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        hand = (volatile HandPropArguments *)pFrame->m_pNextVariables;
        hand->actor = alien->m_rThis;
        hand->item = vars->wineGlass;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 20, &Alllevels_Human_DetachItemFromRightHand_fc);
    }
    case 20: {
        volatile ScriptAnimationSegmentFrame *seg;
        vframe->actionFlags.b4 = ((const HandPropArguments *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Zgeom__Copyobjectposdir(vars->wineGlass, vars->glassHomeSpot);
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PutDown;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->putDownFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 21, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
    }
    case 21: {
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        vframe->infectionType = ScriptImports.Zhm3Actor__Getiteminfectiontype(alien->m_rThis, vars->wineGlass);
        ((AlienHumanWineVariables *)alien->m_pScriptVariables)->infectionType = (s8)vframe->infectionType;
        if (vframe->infectionType == InfectionPoison) {
            ((volatile ModeArguments *)pFrame->m_pNextVariables)->mode = 3;
            return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 22, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
        }
        if (vframe->infectionType == InfectionSedative) {
            ((volatile ModeArguments *)pFrame->m_pNextVariables)->mode = 10;
            return __ob_rt_alien_call(pSS, frame->userScript, pFrame, 23, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
        }
        goto finish_cleanup;
    }
    case 25: {
        vars->isReserved = 0;
        alien = SF.GetAlienScriptState(frame->userScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((AlienHumanWineVariables *)alien->m_pScriptVariables)->baseFlags.bits.b12 = 1;
        vframe->unlockUsepoint = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->unlockUsepoint);
        break;
    }
    case 9:
    case 16:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
