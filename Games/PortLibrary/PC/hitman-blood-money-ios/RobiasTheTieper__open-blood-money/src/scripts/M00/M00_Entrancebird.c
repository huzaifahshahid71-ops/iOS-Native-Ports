#include "openblood/decompiled.h"
#include "M00_Entrancebird.h"

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BIRD_WAITTHENCHOOSENEXTBEHAVIOR_ARGUMENTS
    f32 distancetopos;
    f32 randomValue;
    u32 hitman;
} M00_Entrancebird_WaitThenChooseNextBehavior_Frame;
typedef char check_m00_entrancebird_waitthenchoosenextbehavior_frame[(sizeof(void *) != 4 || sizeof(M00_Entrancebird_WaitThenChooseNextBehavior_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M00_Entrancebird_GroundIdleState_run_Frame;
typedef char check_m00_entrancebird_groundidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Entrancebird_GroundIdleState_run_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc;
extern const STATECONTROLLER Alllevels_Bird_DescendingApproachState;
extern const STATECONTROLLER Alllevels_Bird_FlyToLandingSpotState;
extern const STATECONTROLLER Alllevels_Bird_WatchForPlayerState;
extern const STATECONTROLLER Alllevels_Bird_LandedState;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PlaySecondSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PlayProximitySound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PlayRandomStandingAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_PeckAtGroundRandomly_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_FallWhenShotDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Bird_ConfigureBoidFlocking_fc;
extern const FUNCTIONCONTROLLER M00_M00_Basebird_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M00_M00_Basebird;
extern const STATECONTROLLER M00_M00_Basebird_root;
extern const FUNCTIONCONTROLLER M00_M00_Basebird_DieAndLand_fc;
extern const FUNCTIONCONTROLLER M00_M00_Basebird_FlyToNewPosition_fc;
extern const STATECONTROLLER M00_M00_Basebird_FlyAwayFromHitmanState;
void M00_M00_Basebird_Imports(ScriptState *pSS);
extern REF Alllevels_Baseboid_savedHitman;

const FUNCTIONCONTROLLER M00_Entrancebird_WaitThenChooseNextBehavior_fc;
const FUNCTIONCONTROLLER M00_Entrancebird_root_enter_fc;
const FUNCTIONCONTROLLER M00_Entrancebird_GroundIdleState_enter_fc;
const FUNCTIONCONTROLLER M00_Entrancebird_GroundIdleState_destroy_fc;
const FUNCTIONCONTROLLER M00_Entrancebird_GroundIdleState_run_fc;
const FUNCTIONCONTROLLER M00_Entrancebird_StartBoidFlight_fc;
const STATECONTROLLER M00_Entrancebird_GroundIdleState;
const FUNCTIONCONTROLLER M00_Entrancebird_StartBoidFlightFromInitialClip_fc;
const FUNCTIONCONTROLLER M00_Entrancebird_root_run_fc;
const STATECONTROLLER M00_Entrancebird_root;
const FUNCTIONCONTROLLER M00_Entrancebird_Land_fc;
f32 M00_Entrancebird_WaitThenChooseNextBehavior(ScriptState *pSS);
f32 M00_Entrancebird_root_enter(ScriptState *pSS);
f32 M00_Entrancebird_GroundIdleState_enter(ScriptState *pSS);
f32 M00_Entrancebird_GroundIdleState_destroy(ScriptState *pSS);
void M00_Entrancebird_GroundIdleState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Entrancebird_GroundIdleState_on_stopcheckforhitmanthread(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Entrancebird_GroundIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Entrancebird_GroundIdleState_run(ScriptState *pSS);
f32 M00_Entrancebird_StartBoidFlight(ScriptState *pSS);
f32 M00_Entrancebird_StartBoidFlightFromInitialClip(ScriptState *pSS);
void M00_Entrancebird_Imports(ScriptState *pSS);
f32 M00_Entrancebird_root_run(ScriptState *pSS);
void M00_Entrancebird_StaticImports(ScriptState *pSS);
void M00_Entrancebird_Initialize(void);
f32 M00_Entrancebird_Land(ScriptState *pSS);
void M00_Entrancebird_UnpackResources(ScriptState *pSS);
void M00_Entrancebird_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_Entrancebird_functions[] = {
    &Alllevels_Bird_PlayProximitySound_fc,
    &Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc,
    &M00_Entrancebird_WaitThenChooseNextBehavior_fc,
    &M00_M00_Basebird_DieAndLand_fc,
    &Alllevels_Bird_FallWhenShotDown_fc,
    &M00_M00_Basebird_FlyToNewPosition_fc,
    &Alllevels_Bird_PlayRandomStandingAnimation_fc,
    &Alllevels_Bird_ConfigureBoidFlocking_fc,
    &M00_Entrancebird_Land_fc,
};
enum {
    VSlot_DieAndLand = 3,
    VSlot_FlyToNewPosition = 5
};
static const STATECONTROLLER *const M00_Entrancebird_virtual_states[] = { &Alllevels_Bird_LandedState, &M00_M00_Basebird_FlyAwayFromHitmanState };
const FUNCTIONCONTROLLER M00_Entrancebird_WaitThenChooseNextBehavior_fc = { M00_Entrancebird_WaitThenChooseNextBehavior, sizeof(M00_Entrancebird_WaitThenChooseNextBehavior_Frame), SC_LOCALS_SIZE(M00_Entrancebird_WaitThenChooseNextBehavior_Frame, distancetopos), 0 };
const FUNCTIONCONTROLLER M00_Entrancebird_root_enter_fc = { M00_Entrancebird_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Entrancebird_GroundIdleState_enter_fc = { M00_Entrancebird_GroundIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Entrancebird_GroundIdleState_destroy_fc = { M00_Entrancebird_GroundIdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Entrancebird_GroundIdleState_run_fc = { M00_Entrancebird_GroundIdleState_run, sizeof(M00_Entrancebird_GroundIdleState_run_Frame), SC_LOCALS_SIZE(M00_Entrancebird_GroundIdleState_run_Frame, roll), 0 };
const FUNCTIONCONTROLLER M00_Entrancebird_StartBoidFlight_fc = { M00_Entrancebird_StartBoidFlight, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Entrancebird_StartBoidFlightFromInitialClip_fc = { M00_Entrancebird_StartBoidFlightFromInitialClip, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Entrancebird_root_run_fc = { M00_Entrancebird_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Entrancebird_Land_fc = { M00_Entrancebird_Land, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M00_Entrancebird_root = { &M00_Entrancebird_root_run_fc, &M00_Entrancebird_root_enter_fc, 0, 0, M00_Entrancebird_functions, 1, 4, &M00_M00_Basebird_root, 0 };
const STATECONTROLLER M00_Entrancebird_GroundIdleState = { &M00_Entrancebird_GroundIdleState_run_fc, &M00_Entrancebird_GroundIdleState_enter_fc, &M00_Entrancebird_GroundIdleState_destroy_fc, M00_Entrancebird_GroundIdleState_messages, M00_Entrancebird_functions, 2, 4, &M00_Entrancebird_root, 0 };
static const SCRIPTIMPORT M00_Entrancebird_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_Entrancebird_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_Entrancebird = {
    "M00_Entrancebird",
    sizeof(M00_Entrancebird_Variables),
    sizeof(M00_M00_Basebird_StateVariables),
    &M00_Entrancebird_root,
    &__ob_script_M00_M00_Basebird,
    M00_Entrancebird_virtual_states,
    0,
    M00_Entrancebird_Initialize,
    M00_Entrancebird_statics,
    M00_Entrancebird_Imports,
    M00_Entrancebird_StaticImports,
    M00_Entrancebird_UnpackResources,
    M00_Entrancebird_UnpackStaticResources,
    M00_Entrancebird_properties
};

f32 M00_Entrancebird_WaitThenChooseNextBehavior(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Entrancebird_WaitThenChooseNextBehavior_Frame *frame;
    const volatile M00_Entrancebird_WaitThenChooseNextBehavior_Frame *vframe;
    LocalVarEntry *child;
    f32 timeoutSeconds;
    M00_Entrancebird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Entrancebird_WaitThenChooseNextBehavior_Frame *)pFrame;
    vframe = (const volatile M00_Entrancebird_WaitThenChooseNextBehavior_Frame *)pFrame;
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
        frame->hitman = Alllevels_Baseboid_savedHitman;
        frame->distancetopos = ScriptImports.Zgeom__Getdistancetopos(vframe->hitman, &pScriptVariables->stayPosition);
        if (400.0f < vframe->distancetopos) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_FlyToLandingSpotState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        frame->randomValue = ScriptImports.Engine__Random();
        if (vframe->randomValue < 0.5f) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_DescendingApproachState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
    case 3:
        pFrame->m_lFunctionIndex = 4;
        timeoutSeconds = (2.0f * ScriptImports.Engine__Random()) + 3.0f;
        return timeoutSeconds;
    case 4:
        frame->nextChance = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Entrancebird_root_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &M00_M00_Basebird_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Entrancebird_GroundIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 options2;
    M00_Entrancebird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        options2 = pScriptVariables->options;
        pScriptVariables->options = options2 & ~4;
        if (!(options2 & 8)) {
            break;
        }
    case 2:
        SF.SetForkStateController(&Alllevels_Bird_WatchForPlayerState);
        pFrame->m_lFunctionIndex = 3;
        return SC_FORK;
    case 3:
        if (SF.GetForkThread() == NULL) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        pScriptVariables->watchThread = SF.GetForkThread();
    }
    return __ob_rt_return(pSS);
}

f32 M00_Entrancebird_GroundIdleState_destroy(ScriptState *pSS) {
    ScriptState *messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    u32 self;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        messageData = NULL;
        SF.SendCommand(self, MSG_killthread, &messageData, self);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

void M00_Entrancebird_GroundIdleState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_DieAndLand)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_DieAndLand));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M00_Entrancebird_GroundIdleState_on_stopcheckforhitmanthread(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 lSize;
    LocalVarEntry *callFrame;
    u32 inputSize;

    inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition)->m_lInputSize;
    lSize = sizeof(LocalVarEntry);
    if (lSize < inputSize) {
        lSize = inputSize;
    }
    callFrame = SF.Alloc(lSize);
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 3, &Alllevels_Bird_PlaySecondSound_fc);
    __ob_rt_call(pSS, callFrame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition));
    SF.Free(callFrame);
}

void M00_Entrancebird_GroundIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_stopcheckforhitmanthread:
        M00_Entrancebird_GroundIdleState_on_stopcheckforhitmanthread(pSS, MSG_stopcheckforhitmanthread, pData);
        return;
    case MSG_actordamage:
        M00_Entrancebird_GroundIdleState_on_actordamage(pSS, MSG_actordamage, pData);
        return;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            bHandled = 0;
            return;
        }
    }
}

typedef union {
    LocalVarEntry header;
    Alllevels_Bird_PlayRandomStandingAnimation_Frame Alllevels_Bird_PlayRandomStandingAnimation;
} M00_Entrancebird_GroundIdleState_run_Children;

f32 M00_Entrancebird_GroundIdleState_run(ScriptState *pSS) {
    struct BirdVars {
        u8 pad_000[0x80];
        ScriptFlagWord birdFlags;
    };
    struct RollFrame {
        LocalVarEntry header;
        f32 roll;
    };
    typedef char CheckBirdVars[sizeof(void *) != 4 || sizeof(struct BirdVars) == 0x84 ? 1 : -1];
    typedef char CheckRollFrame[sizeof(void *) != 4 || sizeof(struct RollFrame) == 0x18 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_Entrancebird_Variables *vars = pSS->m_pScriptVariables;
    volatile M00_Entrancebird_GroundIdleState_run_Frame *vframe = (volatile M00_Entrancebird_GroundIdleState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_Entrancebird_GroundIdleState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Entrancebird_GroundIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->flag80_0) {
            vframe->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.5f) {
                if (vframe->roll < 0.15f) {
                    __ob_rt_call(pSS, pFrame, 2, &M00_Entrancebird_StartBoidFlight_fc);
                    return SC_CONTINUE;
                case 2:
                    goto next_iter;
                } else {
                    __ob_rt_call(pSS, pFrame, 3, &Alllevels_Bird_PeckAtGroundRandomly_fc);
                    return SC_CONTINUE;
                case 3:
                    goto next_iter;
                }
            } else {
                if (vframe->roll < 0.8f) {
                    __ob_rt_call(pSS, pFrame, 4, &M00_Entrancebird_StartBoidFlightFromInitialClip_fc);
                    return SC_CONTINUE;
                case 4:
                    goto next_iter4;
                } else {
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Bird_PlayRandomStandingAnimation_fc);
                    return SC_CONTINUE;
                case 5:
                    goto next_iter5;
                }
            }
        } else {
            vframe->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.8f) {
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Bird_PeckAtGroundRandomly_fc);
                return SC_CONTINUE;
            case 6:
                goto next_iter6;
            } else {
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Bird_PlayRandomStandingAnimation_fc);
                return SC_CONTINUE;
            case 7:
                goto next_iter7;
            }
        }
next_iter:
next_iter4:
next_iter5:
next_iter6:
next_iter7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M00_Entrancebird_StartBoidFlight(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 stayRadius;
    f32 playbackSpeed;
    f32 timeoutSeconds;
    M00_Entrancebird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        playbackSpeed = 1.0f;
        ScriptImports.Zhm3Boid__Shootintoground(pSS->m_rThis);
        stayRadius = 75.0f;
        ScriptImports.Zhm3Boid__Setforceconstraint(pSS->m_rThis, playbackSpeed, 0.0f, playbackSpeed);
        ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enableseparation(pSS->m_rThis, 25.0f, 1);
        ScriptImports.Zhm3Boid__Enablewander2D(pSS->m_rThis, 0.3f, 50.0f, 0.0f, stayRadius, 1);
        ScriptImports.Zhm3Boid__Enablestayinspherepos(pSS->m_rThis, &pScriptVariables->stayPosition, stayRadius, 1);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 100.0f);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 40.0f, 120.0f);
        next = pFrame->m_pNextVariables;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *playback = (volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)next;
            playback->clip = pScriptVariables->clip;
            playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            playback->from = 0.0f;
            playback->to = -1.0f;
            playback->speed = playbackSpeed;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        timeoutSeconds = (ScriptImports.Engine__Random() * 4.0f) + 1.0f;
        return timeoutSeconds;
    case 3:
        timeoutSeconds = 0.0f;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 0.0f, 0.0f);
        ScriptImports.Zhm3Boid__Shootintoground(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 0);
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Entrancebird_StartBoidFlightFromInitialClip(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 wanderRadius;
    f32 playbackSpeed;
    f32 timeoutSeconds;
    M00_Entrancebird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        playbackSpeed = 1.0f;
        ScriptImports.Zhm3Boid__Shootintoground(pSS->m_rThis);
        wanderRadius = 50.0f;
        ScriptImports.Zhm3Boid__Setforceconstraint(pSS->m_rThis, playbackSpeed, 0.0f, playbackSpeed);
        ScriptImports.Zhm3Boid__Enableseparation(pSS->m_rThis, 25.0f, 1);
        ScriptImports.Zhm3Boid__Enablewander2D(pSS->m_rThis, 0.3f, wanderRadius, 0.0f, 75.0f, 1);
        ScriptImports.Zhm3Boid__Enablestayinspherepos(pSS->m_rThis, &pScriptVariables->stayPosition, wanderRadius, 1);
        ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 100.0f);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 40.0f, 60.0f);
        next = pFrame->m_pNextVariables;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *playback = (volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)next;
            playback->clip = pScriptVariables->initialClip;
            playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            playback->from = 0.0f;
            playback->to = -1.0f;
            playback->speed = playbackSpeed;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        timeoutSeconds = (ScriptImports.Engine__Random() * 4.0f) + 1.0f;
        return timeoutSeconds;
    case 3:
        timeoutSeconds = 0.0f;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 0.0f, 0.0f);
        ScriptImports.Zhm3Boid__Shootintoground(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 0);
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_Entrancebird_Imports(ScriptState *pSS) {
    u8 importedValue;
    M00_Entrancebird_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M00_M00_Basebird_Imports(pSS);
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag80_0 = importedValue;
}

f32 M00_Entrancebird_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_Entrancebird_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Entrancebird_GroundIdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M00_Entrancebird_StaticImports(ScriptState *pSS) {
}

void M00_Entrancebird_Initialize(void) {
}

f32 M00_Entrancebird_Land(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Entrancebird_GroundIdleState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_Entrancebird_UnpackResources(ScriptState *pSS) {
}

void M00_Entrancebird_UnpackStaticResources(ScriptState *pSS) {
}
