#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Human.h"

enum {
    AlienCopyActorToReferenceOffset = 0xC8
};

#define M04_USEABLE_DRINKCOFFEEANDREFILL_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 user; \
        struct { \
            u8 flag0_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF cupItem; \
    REF cupHolder; \
    REF coffeeMachine; \
    const char *coffeeComplaintSpeech1; \
    const char *coffeeComplaintSpeech2; \
    const char *coffeeComplaintSpeech3;

typedef struct {
    M04_USEABLE_DRINKCOFFEEANDREFILL_VARIABLES
} M04_Useable_Drinkcoffeeandrefill_Variables;
typedef char check_m04_useable_drinkcoffeeandrefill_variables[(sizeof(void *) != 4 || sizeof(M04_Useable_Drinkcoffeeandrefill_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_Frame;
typedef char check_m04_useable_drinkcoffeeandrefill_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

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
    s32 idleResult;
    s32 putMoveResult;
    s32 pickupMoveResult;
    u32 machineScriptRef;
    u8 unknown2C[16];
    REF selfRef;
} M04_Useable_Drinkcoffeeandrefill_UseObject_Frame;
typedef char check_m04_useable_drinkcoffeeandrefill_useobject_frame[(sizeof(void *) != 4 || sizeof(M04_Useable_Drinkcoffeeandrefill_UseObject_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 user;
} M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_Frame;
typedef char check_m04_useable_drinkcoffeeandrefill_releaseuserreservation_frame[(sizeof(void *) != 4 || sizeof(M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 reserved;
    u8 unknown15[3];
    REF user;
} M04_Useable_Drinkcoffeeandrefill_ReserveForUser_Frame;
typedef char check_m04_useable_drinkcoffeeandrefill_reserveforuser_frame[(sizeof(void *) != 4 || sizeof(M04_Useable_Drinkcoffeeandrefill_ReserveForUser_Frame) == 0x1c) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ConsumeItem_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayStandAnimationByTension_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnToFaceObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_ReserveForUser_fc;
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_fc;
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_root_enter_fc;
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_state1_run_fc;
const STATECONTROLLER M04_Useable_Drinkcoffeeandrefill_state1;
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_root_run_fc;
const STATECONTROLLER M04_Useable_Drinkcoffeeandrefill_root;
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_UseObject_fc;
f32 M04_Useable_Drinkcoffeeandrefill_ReserveForUser(ScriptState *pSS);
f32 M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation(ScriptState *pSS);
f32 M04_Useable_Drinkcoffeeandrefill_root_enter(ScriptState *pSS);
void M04_Useable_Drinkcoffeeandrefill_Imports(ScriptState *pSS);
f32 M04_Useable_Drinkcoffeeandrefill_state1_run(ScriptState *pSS);
f32 M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint(ScriptState *pSS);
f32 M04_Useable_Drinkcoffeeandrefill_root_run(ScriptState *pSS);
void M04_Useable_Drinkcoffeeandrefill_StaticImports(ScriptState *pSS);
void M04_Useable_Drinkcoffeeandrefill_Initialize(void);
void M04_Useable_Drinkcoffeeandrefill_UnpackResources(ScriptState *pSS);
void M04_Useable_Drinkcoffeeandrefill_UnpackStaticResources(ScriptState *pSS);
f32 M04_Useable_Drinkcoffeeandrefill_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_Useable_Drinkcoffeeandrefill_functions[] = {
    &M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M04_Useable_Drinkcoffeeandrefill_UseObject_fc,
};
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_ReserveForUser_fc = { M04_Useable_Drinkcoffeeandrefill_ReserveForUser, sizeof(M04_Useable_Drinkcoffeeandrefill_ReserveForUser_Frame), 0, 0 };
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_fc = { M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation, sizeof(M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_Frame), 0, 0 };
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_root_enter_fc = { M04_Useable_Drinkcoffeeandrefill_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_state1_run_fc = { M04_Useable_Drinkcoffeeandrefill_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_fc = { M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint, sizeof(M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_root_run_fc = { M04_Useable_Drinkcoffeeandrefill_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_Useable_Drinkcoffeeandrefill_UseObject_fc = { M04_Useable_Drinkcoffeeandrefill_UseObject, sizeof(M04_Useable_Drinkcoffeeandrefill_UseObject_Frame), SC_LOCALS_SIZE(M04_Useable_Drinkcoffeeandrefill_UseObject_Frame, callFlags), 0 };
static unsigned short M04_Useable_Drinkcoffeeandrefill_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M04_Useable_Drinkcoffeeandrefill_Variables, coffeeComplaintSpeech1), SC_MEMBER_END(M04_Useable_Drinkcoffeeandrefill_Variables, coffeeComplaintSpeech3), FIXUP_END };
const STATECONTROLLER M04_Useable_Drinkcoffeeandrefill_root = { &M04_Useable_Drinkcoffeeandrefill_root_run_fc, &M04_Useable_Drinkcoffeeandrefill_root_enter_fc, 0, 0, M04_Useable_Drinkcoffeeandrefill_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, M04_Useable_Drinkcoffeeandrefill_root_strings };
const STATECONTROLLER M04_Useable_Drinkcoffeeandrefill_state1 = { &M04_Useable_Drinkcoffeeandrefill_state1_run_fc, 0, 0, 0, M04_Useable_Drinkcoffeeandrefill_functions, 2, 2, &M04_Useable_Drinkcoffeeandrefill_root, 0 };
static const SCRIPTIMPORT M04_Useable_Drinkcoffeeandrefill_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_Useable_Drinkcoffeeandrefill_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_Useable_Drinkcoffeeandrefill = {
    "M04_Useable_Drinkcoffeeandrefill",
    sizeof(M04_Useable_Drinkcoffeeandrefill_Variables),
    0x0,
    &M04_Useable_Drinkcoffeeandrefill_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M04_Useable_Drinkcoffeeandrefill_Initialize,
    M04_Useable_Drinkcoffeeandrefill_statics,
    M04_Useable_Drinkcoffeeandrefill_Imports,
    M04_Useable_Drinkcoffeeandrefill_StaticImports,
    M04_Useable_Drinkcoffeeandrefill_UnpackResources,
    M04_Useable_Drinkcoffeeandrefill_UnpackStaticResources,
    M04_Useable_Drinkcoffeeandrefill_properties
};

f32 M04_Useable_Drinkcoffeeandrefill_ReserveForUser(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_Useable_Drinkcoffeeandrefill_ReserveForUser_Frame *frame;
    M04_Useable_Drinkcoffeeandrefill_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_Useable_Drinkcoffeeandrefill_ReserveForUser_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (((REF)variables->user) == 0) {
            variables->user = frame->user;
            frame->reserved = 1;
        } else {
            frame->reserved = 0;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_Frame *vframe;
    M04_Useable_Drinkcoffeeandrefill_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->user == vframe->user) {
            pScriptVariables->user = 0;
        }
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 M04_Useable_Drinkcoffeeandrefill_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_Useable_Drinkcoffeeandrefill_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag0_0 = 0;
        pScriptVariables->coffeeComplaintSpeech1 = "M04/Oneliners/GuardsHateCoffee/M04_GHC_01HGM";
        pScriptVariables->coffeeComplaintSpeech2 = "M04/Oneliners/GuardsHateCoffee/M04_GHC_02HGM";
        pScriptVariables->coffeeComplaintSpeech3 = "M04/Oneliners/GuardsHateCoffee/M04_GHC_03HGM";
    }
    return __ob_rt_return(pSS);
}

void M04_Useable_Drinkcoffeeandrefill_Imports(ScriptState *pSS) {
    M04_Useable_Drinkcoffeeandrefill_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->cupItem, sizeof(pScriptVariables->cupItem));
    SF.Input(&pScriptVariables->cupHolder, sizeof(pScriptVariables->cupHolder));
    SF.Input(&pScriptVariables->coffeeMachine, sizeof(pScriptVariables->coffeeMachine));
}

f32 M04_Useable_Drinkcoffeeandrefill_state1_run(ScriptState *pSS) {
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

f32 M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_Frame *frame;
    const volatile M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_Frame *vframe;
    s32 user2;
    M04_Useable_Drinkcoffeeandrefill_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_Frame *)pFrame;
    vframe = (const volatile M04_Useable_Drinkcoffeeandrefill_TryReserveUsePoint_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        user2 = pScriptVariables->user;
        if (user2 & 1) {
            frame->result = 0;
            break;
        }
        pScriptVariables->user = user2 | 1;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zusepoint__Lock(vframe->m_rThis);
        frame->result = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M04_Useable_Drinkcoffeeandrefill_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_Useable_Drinkcoffeeandrefill_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_Useable_Drinkcoffeeandrefill_state1;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_Useable_Drinkcoffeeandrefill_StaticImports(ScriptState *pSS) {
}

void M04_Useable_Drinkcoffeeandrefill_Initialize(void) {
}

void M04_Useable_Drinkcoffeeandrefill_UnpackResources(ScriptState *pSS) {
}

void M04_Useable_Drinkcoffeeandrefill_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_Frame M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation;
    M04_Useable_Drinkcoffeeandrefill_ReserveForUser_Frame M04_Useable_Drinkcoffeeandrefill_ReserveForUser;
} M04_Useable_Drinkcoffeeandrefill_UseObject_Children;

f32 M04_Useable_Drinkcoffeeandrefill_UseObject(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum MoveResult { MOVE_RESULT_OK = 0 };
    enum IdleChoice { IDLE_CHOICE_0 = 0 };
    struct DrinkCoffeeVars {
        ScriptFlagWord flags;
        REF cupItem;
        REF cupHolder;
        REF coffeeMachine;
        /* The coffeeComplaintSpeech strings: pointer-wide on the host. */
        SC_POINTER_SLOT(enum IdleChoice) idleChoices[4];
    };
    struct DrinkCoffeeFrame {
        LocalVarEntry header;
        u32 actorScriptRef;
        u8 flags;
        u8 pad_19[3];
        s32 idleResult;
        s32 putMoveResult;
        s32 pickupMoveResult;
        u32 machineScriptRef;
        enum MoveResult machineMoveResult;
        enum MoveResult returnMoveResult;
        enum MoveResult drinkMoveResult;
        enum MoveResult queueMoveResult;
        REF selfRef;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    /* slot 50 of the actor (CopyActorToReference) takes the same words, with a REF target */
    struct ActorReferenceArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        REF target;
    };
    struct FollowObjectWalkingArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        REF target;
    };
    struct FollowArgs {
        LocalVarEntry header;
        s32 result;
        f32 stopDist;
        REF target;
        sptr mode;
    };
    struct PickupArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        uptr item;
    };
    struct MachineQueryArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        u32 actorScriptRef;
    };
    struct MachineReleaseArgs {
        LocalVarEntry header;
        u32 actorScriptRef;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct WaitArgs {
        LocalVarEntry header;
        sptr duration;
    };
    struct AnimCallArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct DrinkArgs {
        LocalVarEntry header;
        u8 flag0 : 1;
        u8 flag1 : 1;
        u32 minBites;
        u32 maxBites;
        REF item;
    };
    struct IdleChoiceArgs {
        LocalVarEntry header;
        s32 result;
        SC_POINTER_SLOT(enum IdleChoice) choice;
    };
    struct PutItemArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        REF item;
        REF container;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct DrinkCoffeeVars) == 0x20 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct DrinkCoffeeFrame) == 0x40 ? 1 : -1];

    u16 frameSize = sizeof(M04_Useable_Drinkcoffeeandrefill_UseObject_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ScriptState *actorSS;
    struct DrinkCoffeeVars *vars = (struct DrinkCoffeeVars *)pSS->m_pScriptVariables;
    struct DrinkCoffeeFrame *frame = (struct DrinkCoffeeFrame *)pFrame;
    volatile struct DrinkCoffeeFrame *vframe = (volatile struct DrinkCoffeeFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (vframe->actorScriptRef != 0) {
            u16 slotSize = SF.GetAlienVirtualTableEntry(vframe->actorScriptRef, AlienCopyActorToReferenceOffset)->m_lInputSize;
            if (frameSize < slotSize) {
                frameSize = slotSize;
            }
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = 25;
    }
    case 1: {
        const FUNCTIONCONTROLLER *fc;
        volatile struct ActorReferenceArgs *turn;
        vframe->machineScriptRef = SF.FindScriptStateByRef(vars->coffeeMachine, "m04.m04_coffeemachinecontroller");
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        fc = SF.GetAlienVirtualTableEntry(vframe->actorScriptRef, AlienCopyActorToReferenceOffset);
        if (vframe->actorScriptRef != 0) {
            u16 req = fc->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < req) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, req);
            }
        }
        turn = (volatile struct ActorReferenceArgs *)pFrame->m_pNextVariables;
        turn->target = pSS->m_rThis;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((volatile struct ActorReferenceArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 2, fc);
    }
    case 2: {
        ((FlagBits8 *)&frame->flags)->b2 =
            ((volatile FlagBits8 *)&((struct FollowObjectWalkingArgs *)pFrame->m_pNextVariables)->result)->b0;
        ((volatile FlagBits8 *)&frame->flags)->b6 = 0;
        actorSS = SF.GetAlienScriptState(vframe->actorScriptRef);
        if (actorSS == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Item__Getowner(vars->cupItem) == actorSS->m_rThis) {
            ((volatile FlagBits8 *)&frame->flags)->b6 = 1;
        }
        if (!((volatile FlagBits8 *)&frame->flags)->b6) {
            if (ScriptImports.Item__Getowner(vars->cupItem) != ScriptImports.Silevelcontrol__Gethitman()) {
                volatile struct FollowArgs *follow = (volatile struct FollowArgs *)pFrame->m_pNextVariables;
                follow->target = vars->cupItem;
                follow->stopDist = -40.0f;
                follow->mode = 0;
                return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 3, &Alllevels_Basefunc_FollowObjectWalking_fc);
            }
            break;
        }
check_bites:
        actorSS = SF.GetAlienScriptState(vframe->actorScriptRef);
        if (actorSS == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Zhm3Actor__Getitemnumbites(actorSS->m_rThis, vars->cupItem) <= 0) {
            ((volatile struct MachineQueryArgs *)pFrame->m_pNextVariables)->actorScriptRef = vframe->actorScriptRef;
            return __ob_rt_alien_call(pSS, vframe->machineScriptRef, pFrame, 6, &M04_Useable_Drinkcoffeeandrefill_ReserveForUser_fc);
        }
check_drink:
        actorSS = SF.GetAlienScriptState(vframe->actorScriptRef);
        if (actorSS == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Zhm3Actor__Getitemnumbites(actorSS->m_rThis, vars->cupItem) >= 2) {
            if (SF.GetAlienScriptState(vframe->actorScriptRef) == NULL) {
                return SC_TERMINATE;
            }
            {
                volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
                move->target = pSS->m_rThis;
                move->followUp = NULL;
                move->faceTarget = 1;
            }
            return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 18, &Alllevels_Basefunc_WalkToWaypoint_fc);
        } else {
            volatile struct AnimCallArgs *args;
            actorSS = SF.GetAlienScriptState(vframe->actorScriptRef);
            if (actorSS == NULL) {
                return SC_TERMINATE;
            }
            args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
            args->clip = ScriptImports.Zlink__Getanim(actorSS->m_rThis, "/UpperBody/Shrug_Shoulder");
            ((volatile struct AnimCallArgs *)pFrame->m_pNextVariables)->mode = ANIMCON_StopMatching;
            return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 21, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        }
    }
    case 3: {
        volatile struct FollowArgs *prev = (volatile struct FollowArgs *)pFrame->m_pNextVariables;
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)prev;
        vframe->pickupMoveResult = prev->result;
        turn->target = vars->cupItem;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
    }
    case 4: {
        volatile struct TurnArgs *prev = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        ((FlagBits8 *)&frame->flags)->b3 = ((volatile FlagBits8 *)&prev->result)->b0;
        ((volatile struct PickupArgs *)prev)->item = vars->cupItem;
        return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 5, &Alllevels_Human_PickUpItemWithLeftHand_fc);
    }
    case 5:
        ((FlagBits8 *)&frame->flags)->b4 =
            ((volatile FlagBits8 *)&((struct PickupArgs *)pFrame->m_pNextVariables)->result)->b0;
        goto check_bites;
    case 6:
        ((FlagBits8 *)&frame->flags)->b5 =
            ((volatile FlagBits8 *)&((struct MachineQueryArgs *)pFrame->m_pNextVariables)->result)->b0;
        if (!((volatile FlagBits8 *)&frame->flags)->b5) {
            volatile struct MoveObjArgs *move;
            actorSS = SF.GetAlienScriptState(vframe->actorScriptRef);
            if (actorSS == NULL) {
                return SC_TERMINATE;
            }
            ScriptImports.Zactor__Setstopdistance(actorSS->m_rThis, -150.0f);
            move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
            move->target = vars->coffeeMachine;
            move->followUp = NULL;
            move->faceTarget = 0;
            return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
        }
    case 13:
use_machine:
        {
            volatile struct MoveObjArgs *move;
            if (SF.GetAlienScriptState(vframe->actorScriptRef) == NULL) {
                return SC_TERMINATE;
            }
            move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
            move->target = vars->coffeeMachine;
            move->followUp = NULL;
            move->faceTarget = 1;
            return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
        }
    case 7:
        vframe->queueMoveResult = ((volatile struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
    case 8:
    case 9:
    case 12:
        ((volatile struct MachineQueryArgs *)pFrame->m_pNextVariables)->actorScriptRef = vframe->actorScriptRef;
        return __ob_rt_alien_call(pSS, vframe->machineScriptRef, pFrame, 10, &M04_Useable_Drinkcoffeeandrefill_ReserveForUser_fc);
    case 10:
        ((FlagBits8 *)&frame->flags)->b0 =
            ((volatile FlagBits8 *)&((struct MachineQueryArgs *)pFrame->m_pNextVariables)->result)->b0;
        if (((volatile FlagBits8 *)&frame->flags)->b0) {
            goto use_machine;
        }
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        ((volatile struct WaitArgs *)pFrame->m_pNextVariables)->duration = 0;
        return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 12, &Alllevels_Human_PlayStandAnimationByTension_fc);
    case 14: {
        volatile struct AnimCallArgs *args;
        vframe->machineMoveResult = ((volatile struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        actorSS = SF.GetAlienScriptState(vframe->actorScriptRef);
        if (actorSS == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zhm3Actor__Lockubanim(actorSS->m_rThis, 0);
        actorSS = SF.GetAlienScriptState(vframe->actorScriptRef);
        if (actorSS == NULL) {
            return SC_TERMINATE;
        }
        args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = ScriptImports.Zlink__Getanim(actorSS->m_rThis, "/_Special/CoffeeMachine");
        ((volatile struct AnimCallArgs *)pFrame->m_pNextVariables)->mode = ANIMCON_StopMatching;
        return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 15, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
    }
    case 15:
        actorSS = SF.GetAlienScriptState(vframe->actorScriptRef);
        if (actorSS == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zhm3Actor__Lockubanim(actorSS->m_rThis, 1);
        ScriptImports.Zhm3Actor__Restoreitembites(actorSS->m_rThis, vars->cupItem, 0);
        ((volatile struct MachineReleaseArgs *)pFrame->m_pNextVariables)->actorScriptRef = vframe->actorScriptRef;
        return __ob_rt_alien_call(pSS, vframe->machineScriptRef, pFrame, 16, &M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_fc);
    case 16: {
        volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = pSS->m_rThis;
        move->followUp = NULL;
        move->faceTarget = 1;
        return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 17, &Alllevels_Basefunc_WalkToWaypoint_fc);
    }
    case 17:
        vframe->returnMoveResult = ((volatile struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        goto check_drink;
    case 18:
        vframe->drinkMoveResult = ((struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        ((volatile struct DrinkArgs *)pFrame->m_pNextVariables)->item = vars->cupItem;
        ((volatile struct DrinkArgs *)pFrame->m_pNextVariables)->minBites = 2;
        ((volatile struct DrinkArgs *)pFrame->m_pNextVariables)->maxBites = 5;
        ((volatile struct DrinkArgs *)pFrame->m_pNextVariables)->flag0 = 1;
        ((volatile struct DrinkArgs *)pFrame->m_pNextVariables)->flag1 = 0;
        return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 19, &Alllevels_Human_ConsumeItem_fc);
    case 19: {
        struct IdleChoiceArgs *idle = (struct IdleChoiceArgs *)pFrame->m_pNextVariables;
        idle->choice = vars->idleChoices[ScriptImports.Engine__Randomrange(0, 3)];
        return __ob_rt_alien_call(pSS, frame->actorScriptRef, pFrame, 20, &Alllevels_Human_PlaySpeechLine_fc);
    }
    case 20:
        vframe->idleResult = ((volatile struct IdleChoiceArgs *)pFrame->m_pNextVariables)->result;
        if (SF.GetAlienScriptState(vframe->actorScriptRef) == NULL) {
            return SC_TERMINATE;
        }
    case 21:
        if (!((volatile FlagBits8 *)&frame->flags)->b6) {
            volatile struct FollowArgs *follow = (volatile struct FollowArgs *)pFrame->m_pNextVariables;
            follow->target = vars->cupHolder;
            follow->stopDist = -40.0f;
            follow->mode = 0;
            return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 22, &Alllevels_Basefunc_FollowObjectWalking_fc);
        }
    case 24:
        if (__ob_rt_check_timeout(pSS, 25)) {
            return 0.0f;
        }
    case 25:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ((volatile struct MachineReleaseArgs *)pFrame->m_pNextVariables)->actorScriptRef = vframe->actorScriptRef;
        return __ob_rt_alien_call(pSS, vframe->machineScriptRef, pFrame, 26, &M04_Useable_Drinkcoffeeandrefill_ReleaseUserReservation_fc);
    case 22: {
        volatile struct FollowArgs *prev = (volatile struct FollowArgs *)pFrame->m_pNextVariables;
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)prev;
        vframe->putMoveResult = prev->result;
        turn->target = vars->cupHolder;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 23, &Alllevels_Human_TurnToFaceObject_fc);
    }
    case 23: {
        volatile struct TurnArgs *prev = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        volatile struct PutItemArgs *put = (volatile struct PutItemArgs *)prev;
        ((FlagBits8 *)&frame->flags)->b1 = ((volatile FlagBits8 *)&prev->result)->b0;
        put->item = vars->cupItem;
        put->container = vars->cupHolder;
        ((volatile FlagBits8 *)&put->flags)->b0 = 1;
        return __ob_rt_alien_call(pSS, vframe->actorScriptRef, pFrame, 24, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
    }
    case 26:
        vars->flags.bits.b0 = 0;
        vframe->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->selfRef);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
