#include "openblood/decompiled.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "Alllevels/Basefunc.h"
#include "M12_M12_Levelcontrol.h"
#include "M12_Useable_Marinedrillpoint.h"
#include "Alllevels/Human.h"

enum {
    AlienCopyActorToReferenceOffset = 0xC8
};

#define M12_USEABLE_MARINEDRILLPOINT_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 flags; \
        struct { \
            u8 flag0_0 : 1; \
            u8 flag0_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 importedFloat4; \
    u32 levelControl; \
    s32 importedIntC;

typedef struct {
    M12_USEABLE_MARINEDRILLPOINT_VARIABLES
} M12_Useable_Marinedrillpoint_Variables;
typedef char check_m12_useable_marinedrillpoint_variables[(sizeof(void *) != 4 || sizeof(M12_Useable_Marinedrillpoint_Variables) == 0x10) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    REF selfRef;
} M12_Useable_Marinedrillpoint_TryReserveUsePoint_Frame;
typedef char check_m12_useable_marinedrillpoint_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Marinedrillpoint_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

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
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 holdStart;
    REF selfRef;
} M12_Useable_Marinedrillpoint_UseObject_Frame;
typedef char check_m12_useable_marinedrillpoint_useobject_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Marinedrillpoint_UseObject_Frame) == 0x24) ? 1 : -1];


extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F5_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_GetUseableObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_IsReserved_fc;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_F4_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const STATECONTROLLER Alllevels_Useable_Useable_Object_root;
extern const FUNCTIONCONTROLLER Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc;
extern const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_fc;
void Alllevels_Useable_Useable_Object_Imports(ScriptState *pSS);
extern anim M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_Shoulder_ToGuard;

extern anim M12_Useable_Marinedrillpoint_savedAnim_Special_Attention_ToGuard;

extern anim M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToAttention;

extern anim M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Gun_ToShoulder;

extern anim M12_Useable_Marinedrillpoint_savedAnim_Weapon_UB_HoldRifle;

extern anim M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToGun_Shoulder;

extern anim M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Attention;

extern anim M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Guard;

const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_root_enter_fc;
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_IdleState_run_fc;
const STATECONTROLLER M12_Useable_Marinedrillpoint_IdleState;
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_TryReserveUsePoint_fc;
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_root_run_fc;
const STATECONTROLLER M12_Useable_Marinedrillpoint_root;
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_UseObject_fc;
f32 M12_Useable_Marinedrillpoint_IsWearingRequiredSuit(ScriptState *pSS);
f32 M12_Useable_Marinedrillpoint_root_enter(ScriptState *pSS);
void M12_Useable_Marinedrillpoint_Imports(ScriptState *pSS);
f32 M12_Useable_Marinedrillpoint_IdleState_run(ScriptState *pSS);
f32 M12_Useable_Marinedrillpoint_TryReserveUsePoint(ScriptState *pSS);
f32 M12_Useable_Marinedrillpoint_root_run(ScriptState *pSS);
void M12_Useable_Marinedrillpoint_StaticImports(ScriptState *pSS);
void M12_Useable_Marinedrillpoint_Initialize(void);
void M12_Useable_Marinedrillpoint_UnpackResources(ScriptState *pSS);
void M12_Useable_Marinedrillpoint_UnpackStaticResources(ScriptState *pSS);
f32 M12_Useable_Marinedrillpoint_UseObject(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_Useable_Marinedrillpoint_functions[] = {
    &M12_Useable_Marinedrillpoint_TryReserveUsePoint_fc,
    &Alllevels_Useable_Useable_Object_ReleaseUsePoint_fc,
    &Alllevels_Useable_Useable_Object_IsReserved_fc,
    &Alllevels_Useable_Useable_Object_GetUseableObject_fc,
    &Alllevels_Useable_Useable_Object_F4_fc,
    &Alllevels_Useable_Useable_Object_F5_fc,
    &M12_Useable_Marinedrillpoint_UseObject_fc,
};
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_root_enter_fc = { M12_Useable_Marinedrillpoint_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_IdleState_run_fc = { M12_Useable_Marinedrillpoint_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_TryReserveUsePoint_fc = { M12_Useable_Marinedrillpoint_TryReserveUsePoint, sizeof(M12_Useable_Marinedrillpoint_TryReserveUsePoint_Frame), SC_LOCALS_SIZE(M12_Useable_Marinedrillpoint_TryReserveUsePoint_Frame, selfRef), 0 };
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_root_run_fc = { M12_Useable_Marinedrillpoint_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_Useable_Marinedrillpoint_UseObject_fc = { M12_Useable_Marinedrillpoint_UseObject, sizeof(M12_Useable_Marinedrillpoint_UseObject_Frame), SC_LOCALS_SIZE(M12_Useable_Marinedrillpoint_UseObject_Frame, callFlags), 0 };
const STATECONTROLLER M12_Useable_Marinedrillpoint_root = { &M12_Useable_Marinedrillpoint_root_run_fc, &M12_Useable_Marinedrillpoint_root_enter_fc, 0, 0, M12_Useable_Marinedrillpoint_functions, 1, 2, &Alllevels_Useable_Useable_Object_root, 0 };
const STATECONTROLLER M12_Useable_Marinedrillpoint_IdleState = { &M12_Useable_Marinedrillpoint_IdleState_run_fc, 0, 0, 0, M12_Useable_Marinedrillpoint_functions, 2, 2, &M12_Useable_Marinedrillpoint_root, 0 };
static const SCRIPTIMPORT M12_Useable_Marinedrillpoint_properties[] = { { SIT_LONG, 1 }, { SIT_FLOAT, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
extern anim M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_Shoulder_ToGuard;
static const SAVEGAMESTATICS M12_Useable_Marinedrillpoint_statics[] = { { SGST_RAW, sizeof(M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_Shoulder_ToGuard), &M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_Shoulder_ToGuard }, { SGST_RAW, sizeof(M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToGun_Shoulder), &M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToGun_Shoulder }, { SGST_RAW, sizeof(M12_Useable_Marinedrillpoint_savedAnim_Special_Attention_ToGuard), &M12_Useable_Marinedrillpoint_savedAnim_Special_Attention_ToGuard }, { SGST_RAW, sizeof(M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToAttention), &M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToAttention }, { SGST_RAW, sizeof(M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Gun_ToShoulder), &M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Gun_ToShoulder }, { SGST_RAW, sizeof(M12_Useable_Marinedrillpoint_savedAnim_Weapon_UB_HoldRifle), &M12_Useable_Marinedrillpoint_savedAnim_Weapon_UB_HoldRifle }, { SGST_RAW, sizeof(M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Guard), &M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Guard }, { SGST_RAW, sizeof(M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Attention), &M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Attention }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_Useable_Marinedrillpoint = {
    "M12_Useable_Marinedrillpoint",
    sizeof(M12_Useable_Marinedrillpoint_Variables),
    0x0,
    &M12_Useable_Marinedrillpoint_root,
    &__ob_script_Alllevels_Useable_Useable_Object,
    0,
    0,
    M12_Useable_Marinedrillpoint_Initialize,
    M12_Useable_Marinedrillpoint_statics,
    M12_Useable_Marinedrillpoint_Imports,
    M12_Useable_Marinedrillpoint_StaticImports,
    M12_Useable_Marinedrillpoint_UnpackResources,
    M12_Useable_Marinedrillpoint_UnpackStaticResources,
    M12_Useable_Marinedrillpoint_properties
};

f32 M12_Useable_Marinedrillpoint_IsWearingRequiredSuit(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_Frame *frame;
    M12_M12_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isWearingRequiredSuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == pScriptVariables->requiredSuit;
    }
    return __ob_rt_return(pSS);
}

f32 M12_Useable_Marinedrillpoint_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_Useable_Marinedrillpoint_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag0_1 = 0;
        pScriptVariables->levelControl = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m12.m12_levelcontrol");
    }
    return __ob_rt_return(pSS);
}

void M12_Useable_Marinedrillpoint_Imports(ScriptState *pSS) {
    u8 importedValue;
    M12_Useable_Marinedrillpoint_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Useable_Useable_Object_Imports(pSS);
    SF.Input(&pScriptVariables->importedIntC, sizeof(pScriptVariables->importedIntC));
    SF.Input(&pScriptVariables->importedFloat4, sizeof(pScriptVariables->importedFloat4));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag0_0 = importedValue;
}

f32 M12_Useable_Marinedrillpoint_IdleState_run(ScriptState *pSS) {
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

f32 M12_Useable_Marinedrillpoint_TryReserveUsePoint(ScriptState *pSS) {
    struct DrillPointVars {
        s32 flags;
    };
    struct DrillLockFrame {
        LocalVarEntry header;
        s8 locked;
        u8 pad_15[3];
        REF actorSS;
        REF selfRef;
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_Useable_Marinedrillpoint_Variables *vars = pSS->m_pScriptVariables;
    M12_Useable_Marinedrillpoint_TryReserveUsePoint_Frame *frame = (M12_Useable_Marinedrillpoint_TryReserveUsePoint_Frame *)pFrame;
    volatile M12_Useable_Marinedrillpoint_TryReserveUsePoint_Frame *vframe = (volatile M12_Useable_Marinedrillpoint_TryReserveUsePoint_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        ScriptState *actor = SF.GetAlienScriptState(vframe->speaker);
        const char *shoulderToGuard = "/_Special/Guard_Shoulder_ToGuard";
        s32 curFlags;
        if (actor == NULL) {
            return SC_TERMINATE;
        }
        M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_Shoulder_ToGuard = ScriptImports.Zlink__Getanim(actor->m_rThis, shoulderToGuard);
        M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToGun_Shoulder = ScriptImports.Zlink__Getanim(actor->m_rThis, "/_Special/Guard_ToGun_Shoulder");
        M12_Useable_Marinedrillpoint_savedAnim_Special_Attention_ToGuard = ScriptImports.Zlink__Getanim(actor->m_rThis, "/_Special/Attention_ToGuard");
        M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToAttention = ScriptImports.Zlink__Getanim(actor->m_rThis, "/_Special/Guard_ToAttention");
        M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Gun_ToShoulder = ScriptImports.Zlink__Getanim(actor->m_rThis, "/_Special/UB_Gun_ToShoulder");
        M12_Useable_Marinedrillpoint_savedAnim_Weapon_UB_HoldRifle = ScriptImports.Zlink__Getanim(actor->m_rThis, "/Weapon/UB_HoldRifle");
        M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Guard = ScriptImports.Zlink__Getanim(actor->m_rThis, "/_Special/UB_Guard");
        M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Attention = ScriptImports.Zlink__Getanim(actor->m_rThis, "/_Special/UB_Attention");
        curFlags = vars->flags;
        if (curFlags & 2) {
            frame->result = 0;
        } else {
            REF self;
            void (*lockFn)(REF);
            vars->flags = curFlags | 2;
            self = ((volatile ScriptState *)pSS)->m_rThis;
            lockFn = *(void (*volatile *)(REF))&ScriptImports.Zusepoint__Lock;
            vframe->selfRef = self;
            lockFn(vframe->selfRef);
            frame->result = 1;
        }
    }
    }
    return __ob_rt_return(pSS);
}

f32 M12_Useable_Marinedrillpoint_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_Useable_Marinedrillpoint_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_Useable_Marinedrillpoint_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_Useable_Marinedrillpoint_StaticImports(ScriptState *pSS) {
}

void M12_Useable_Marinedrillpoint_Initialize(void) {
    M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_Shoulder_ToGuard = 0;
    M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToGun_Shoulder = 0;
    M12_Useable_Marinedrillpoint_savedAnim_Special_Attention_ToGuard = 0;
    M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToAttention = 0;
    M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Gun_ToShoulder = 0;
    M12_Useable_Marinedrillpoint_savedAnim_Weapon_UB_HoldRifle = 0;
    M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Guard = 0;
    M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Attention = 0;
}

void M12_Useable_Marinedrillpoint_UnpackResources(ScriptState *pSS) {
}

void M12_Useable_Marinedrillpoint_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    LocalVarEntry header;
    M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_Frame M12_Useable_Marinedrillpoint_IsWearingRequiredSuit;
} M12_Useable_Marinedrillpoint_UseObject_Children;

f32 M12_Useable_Marinedrillpoint_UseObject(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DrillPointVars {
        ScriptFlagWord flags;
        f32 holdDuration;
        REF checkHelperSS;
        s32 drillMode;
    };
    enum HoldStyle { HOLD_STYLE_0 = 0,
        HOLD_STYLE_7 = 7 };
    struct ActorVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(Alllevels_Human_Variables, moveSet) - SC_MEMBER_OFFSET(Alllevels_Human_Variables, lastVisualFlags)];
        enum HoldStyle holdStyle;
        u8 pad_044[SC_MEMBER_OFFSET(Alllevels_Human_Variables, status) - SC_MEMBER_END(Alllevels_Human_Variables, moveSet)];
        ScriptFlagWord humanFlags;
    };
    struct DrillUseFrame {
        LocalVarEntry header;
        REF actorSS;
        u8 flags;
        u8 pad_19[3];
        f32 holdStart;
        REF selfRef;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        REF target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlayUbArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    struct BoolResultArgs {
        LocalVarEntry header;
        u8 result;
    };
    typedef char CheckActorVars[sizeof(void *) != 4 || sizeof(struct ActorVars) == 0xF0 ? 1 : -1];

    u16 frameSize = sizeof(M12_Useable_Marinedrillpoint_UseObject_Children);
    ScriptState *actor;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct DrillPointVars *vars = (struct DrillPointVars *)pSS->m_pScriptVariables;
    struct DrillUseFrame *frame = (struct DrillUseFrame *)pFrame;
    volatile struct DrillUseFrame *vframe = (volatile struct DrillUseFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars;
        if (vframe->actorSS != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(vframe->actorSS, AlienCopyActorToReferenceOffset)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        if (vframe->actorSS != 0) {
            u16 need = SF.GetAlienVirtualTableEntry(vframe->actorSS, AlienCopyActorToReferenceOffset)->m_lInputSize;
            if (frameSize < need) {
                frameSize = need;
            }
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = 19;
    }
    case 1:
        if (vars->flags.bits.b0) {
            const FUNCTIONCONTROLLER *fc = SF.GetAlienVirtualTableEntry(vframe->actorSS, AlienCopyActorToReferenceOffset);
            volatile struct TurnArgs *turn;
            if (vframe->actorSS != 0) {
                u16 need = fc->m_lInputSize;
                if ((u16)pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = pSS->m_rThis;
            ((volatile FlagBits8 *)&turn->options)->b0 = 0;
            ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 2, fc);
        case 2:
            ((volatile FlagBits8 *)&frame->flags)->b1 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
        }
        switch ((u32)vars->drillMode) {
        case 0:
            goto drill_mode_0;
        case 1:
            goto drill_mode_1;
        case 2: {
            void (*setHold)(REF, anim);
            struct ActorVars *av;
            REF ref;
            actor = SF.GetAlienScriptState(vframe->actorSS);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            ((volatile struct ActorVars *)((volatile ScriptState *)actor)->m_pScriptVariables)->baseFlags.word &= ~0x1000U;
            setHold = *(void (*volatile *)(REF, anim))&ScriptImports.Zlink__Setholdweaponubanim;
            av = (struct ActorVars *)((volatile ScriptState *)actor)->m_pScriptVariables;
            ref = ((volatile ScriptState *)actor)->m_rThis;
            av->holdStyle = HOLD_STYLE_7;
            setHold(ref, M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Gun_ToShoulder);
            break;
        }
        case 3: {
            actor = SF.GetAlienScriptState(vframe->actorSS);
            anim holdAnim;
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            holdAnim = M12_Useable_Marinedrillpoint_savedAnim_Weapon_UB_HoldRifle;
            ((struct ActorVars *)actor->m_pScriptVariables)->baseFlags.bits.b12 = 1;
            ((struct ActorVars *)actor->m_pScriptVariables)->holdStyle = HOLD_STYLE_0;
            ScriptImports.Zlink__Setholdweaponubanim(actor->m_rThis, holdAnim);
            break;
        }
        }
        goto after_drill_mode;
drill_mode_0:
        {
            actor = SF.GetAlienScriptState(vframe->actorSS);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            if (((struct ActorVars *)actor->m_pScriptVariables)->humanFlags.bits.b7) {
                volatile struct PlayAnimArgs *animArgs;
                actor = SF.GetAlienScriptState(vframe->actorSS);
                if (actor == NULL) {
                    return SC_TERMINATE;
                }
                animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = ScriptImports.Zlink__Getanim(actor->m_rThis, "/_Special/Turn_180");
                ((volatile struct PlayAnimArgs *)pFrame->m_pNextVariables)->mode = ANIMCON_StopMatching;
                return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            }
            goto after_drill_mode;
        }
drill_mode_1:
        {
            const FUNCTIONCONTROLLER *fc = SF.GetAlienVirtualTableEntry(vframe->actorSS, AlienCopyActorToReferenceOffset);
            volatile struct TurnArgs *turn;
            if (vframe->actorSS != 0) {
                u16 need = fc->m_lInputSize;
                if ((u16)pFrame->m_lNextVariablesSize < need) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                }
            }
            turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = pSS->m_rThis;
            ((volatile FlagBits8 *)&turn->options)->b0 = 0;
            ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 4, fc);
        }
    case 4:
        ((volatile FlagBits8 *)&frame->flags)->b2 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
        actor = SF.GetAlienScriptState(vframe->actorSS);
        if (actor == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zhm3Actor__Disableubholdanims(actor->m_rThis);
        if (((struct ActorVars *)actor->m_pScriptVariables)->humanFlags.bits.b7) {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_Shoulder_ToGuard;
            animArgs->mode = ANIMCON_StopMatching;
            return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        case 5: {
            volatile struct PlayUbArgs *ub = (volatile struct PlayUbArgs *)pFrame->m_pNextVariables;
            ub->clip = M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Guard;
            ((volatile FlagBits8 *)&ub->flags)->b0 = 0;
            return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        }
        }
    case 6:
        ((volatile FlagBits8 *)&frame->flags)->b3 = 0;
        vframe->holdStart = ScriptImports.Engine__Gettime();
    case 7:
    case 8:
    case 14:
hold_loop:
        if (!(ScriptImports.Engine__Gettime() - vframe->holdStart >= vars->holdDuration) || vars->holdDuration == 0.0f) {
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            pFrame->m_lFunctionIndex = 10;
            return 3.0f;
        case 10:
            actor = SF.GetAlienScriptState(vframe->actorSS);
            if (actor == NULL) {
                return SC_TERMINATE;
            }
            if (((struct ActorVars *)actor->m_pScriptVariables)->humanFlags.bits.b7 && !((volatile FlagBits8 *)&frame->flags)->b3) {
                if (ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, ScriptImports.Silevelcontrol__Gethitman()) < 200.0f) {
                    return __ob_rt_alien_call(pSS, vars->checkHelperSS, pFrame, 11, &M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_fc);
                case 11:
                    ((volatile FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&((struct BoolResultArgs *)pFrame->m_pNextVariables)->result)->b0;
                    if (((volatile FlagBits8 *)&frame->flags)->b0) {
                        ((volatile FlagBits8 *)&frame->flags)->b3 = 1;
                        return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 12, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
                    case 12: {
                        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                        animArgs->clip = M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToAttention;
                        animArgs->mode = ANIMCON_StopMatching;
                        return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    }
                    case 13: {
                        volatile struct PlayUbArgs *ub = (volatile struct PlayUbArgs *)pFrame->m_pNextVariables;
                        ub->clip = M12_Useable_Marinedrillpoint_savedAnim_Special_UB_Attention;
                        ((volatile FlagBits8 *)&ub->flags)->b0 = 0;
                        return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 14, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
                    }
                    }
                }
            }
            goto hold_loop;
        }
    case 15:
        actor = SF.GetAlienScriptState(vframe->actorSS);
        if (actor == NULL) {
            return SC_TERMINATE;
        }
        if (((struct ActorVars *)actor->m_pScriptVariables)->humanFlags.bits.b7) {
            return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 16, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        case 16:
            if (((volatile FlagBits8 *)&frame->flags)->b3) {
                volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = M12_Useable_Marinedrillpoint_savedAnim_Special_Attention_ToGuard;
                animArgs->mode = ANIMCON_StopMatching;
                return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 17, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            }
        case 17: {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = M12_Useable_Marinedrillpoint_savedAnim_Special_Guard_ToGun_Shoulder;
            animArgs->mode = ANIMCON_StopMatching;
            return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 18, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        }
        }
after_drill_mode:
    case 3:
    case 18:
        if (__ob_rt_check_timeout(pSS, 19)) {
            return 0.0f;
        }
    case 19:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        return __ob_rt_alien_call(pSS, vframe->actorSS, pFrame, 20, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
    case 20:
        actor = SF.GetAlienScriptState(vframe->actorSS);
        if (actor == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zhm3Actor__Enableubholdanims(actor->m_rThis);
        vars->flags.bits.b1 = 0;
        vframe->selfRef = pSS->m_rThis;
        ScriptImports.Zusepoint__Unlock(vframe->selfRef);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
