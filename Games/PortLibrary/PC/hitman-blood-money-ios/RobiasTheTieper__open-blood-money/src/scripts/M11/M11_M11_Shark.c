#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Baseboid.h"

#define M11_M11_SHARK_VARIABLES \
    ALLLEVELS_BASEBOID_VARIABLES \
    REF prey; \
    REF seekTarget; \
    REF stayInBox; \
    REF followWaypoints; \
    anim eatClip; \
    anim killClip; \
    anim swimClip; \
    u8 unknown22[2]; \
    REF importedRef24;

typedef struct {
    M11_M11_SHARK_VARIABLES
} M11_M11_Shark_Variables;
typedef char check_m11_m11_shark_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Shark_Variables) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} M11_M11_Shark_PlayPrimaryAnimationSegment_Frame;
typedef char check_m11_m11_shark_playprimaryanimationsegment_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Shark_PlayPrimaryAnimationSegment_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame;
typedef char check_m11_m11_shark_playsecondaryanimationsegmentandwait_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 giveUpTime;
    REF preyScript;
    REF prey;
    f32 x;
    f32 y2;
    f32 z;
    u8 unknown2C[4];
    f32 y;
    u8 unknown34[4];
} M11_M11_Shark_AttackPreyState_run_Frame;
typedef char check_m11_m11_shark_attackpreystate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Shark_AttackPreyState_run_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 growth;
    f32 boneScale;
    REF prey;
} M11_M11_Shark_EatPreyState_run_Frame;
typedef char check_m11_m11_shark_eatpreystate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Shark_EatPreyState_run_Frame) == 0x20) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Baseboid_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Baseboid;
extern const STATECONTROLLER Alllevels_Baseboid_root;
void Alllevels_Baseboid_Imports(ScriptState *pSS);
extern f32 M11_M11_Shark_savedFedCount;

const FUNCTIONCONTROLLER M11_M11_Shark_PlayPrimaryAnimationSegment_fc;
const FUNCTIONCONTROLLER M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc;
const FUNCTIONCONTROLLER M11_M11_Shark_AttackPreyState_run_fc;
const STATECONTROLLER M11_M11_Shark_AttackPreyState;
const FUNCTIONCONTROLLER M11_M11_Shark_EatPreyState_run_fc;
const STATECONTROLLER M11_M11_Shark_EatPreyState;
const FUNCTIONCONTROLLER M11_M11_Shark_WaitForDinnerState_run_fc;
const STATECONTROLLER M11_M11_Shark_WaitForDinnerState;
const FUNCTIONCONTROLLER M11_M11_Shark_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Shark_SwimAroundState_run_fc;
const STATECONTROLLER M11_M11_Shark_SwimAroundState;
const FUNCTIONCONTROLLER M11_M11_Shark_root_run_fc;
const STATECONTROLLER M11_M11_Shark_root;
f32 M11_M11_Shark_PlayPrimaryAnimationSegment(ScriptState *pSS);
f32 M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait(ScriptState *pSS);
f32 M11_M11_Shark_AttackPreyState_run(ScriptState *pSS);
f32 M11_M11_Shark_EatPreyState_run(ScriptState *pSS);
void M11_M11_Shark_AttackPreyState_on_dinnerisserved(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Shark_AttackPreyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Shark_WaitForDinnerState_run(ScriptState *pSS);
f32 M11_M11_Shark_root_enter(ScriptState *pSS);
void M11_M11_Shark_Imports(ScriptState *pSS);
void M11_M11_Shark_on_dinnerisserved(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Shark_SwimAroundState_run(ScriptState *pSS);
void M11_M11_Shark_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Shark_root_run(ScriptState *pSS);
void M11_M11_Shark_StaticImports(ScriptState *pSS);
void M11_M11_Shark_Initialize(void);
void M11_M11_Shark_UnpackResources(ScriptState *pSS);
void M11_M11_Shark_UnpackStaticResources(ScriptState *pSS);

static const STATECONTROLLER *const M11_M11_Shark_virtual_states[] = { &M11_M11_Shark_WaitForDinnerState };
const FUNCTIONCONTROLLER M11_M11_Shark_PlayPrimaryAnimationSegment_fc = { M11_M11_Shark_PlayPrimaryAnimationSegment, sizeof(M11_M11_Shark_PlayPrimaryAnimationSegment_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc = { M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait, sizeof(M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Shark_AttackPreyState_run_fc = { M11_M11_Shark_AttackPreyState_run, sizeof(M11_M11_Shark_AttackPreyState_run_Frame), SC_LOCALS_SIZE(M11_M11_Shark_AttackPreyState_run_Frame, giveUpTime), 0 };
const FUNCTIONCONTROLLER M11_M11_Shark_EatPreyState_run_fc = { M11_M11_Shark_EatPreyState_run, sizeof(M11_M11_Shark_EatPreyState_run_Frame), SC_LOCALS_SIZE(M11_M11_Shark_EatPreyState_run_Frame, growth), 0 };
const FUNCTIONCONTROLLER M11_M11_Shark_WaitForDinnerState_run_fc = { M11_M11_Shark_WaitForDinnerState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Shark_root_enter_fc = { M11_M11_Shark_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Shark_SwimAroundState_run_fc = { M11_M11_Shark_SwimAroundState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Shark_root_run_fc = { M11_M11_Shark_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Shark_root = { &M11_M11_Shark_root_run_fc, &M11_M11_Shark_root_enter_fc, 0, 0, 0, 1, 2, &Alllevels_Baseboid_root, 0 };
const STATECONTROLLER M11_M11_Shark_AttackPreyState = { &M11_M11_Shark_AttackPreyState_run_fc, 0, 0, M11_M11_Shark_AttackPreyState_messages, 0, 3, 2, &M11_M11_Shark_WaitForDinnerState, 0 };
const STATECONTROLLER M11_M11_Shark_EatPreyState = { &M11_M11_Shark_EatPreyState_run_fc, 0, 0, M11_M11_Shark_AttackPreyState_messages, 0, 3, 2, &M11_M11_Shark_WaitForDinnerState, 0 };
const STATECONTROLLER M11_M11_Shark_WaitForDinnerState = { &M11_M11_Shark_WaitForDinnerState_run_fc, 0, 0, M11_M11_Shark_AttackPreyState_messages, 0, 2, 2, &M11_M11_Shark_root, 0 };
const STATECONTROLLER M11_M11_Shark_SwimAroundState = { &M11_M11_Shark_SwimAroundState_run_fc, 0, 0, 0, 0, 2, 2, &M11_M11_Shark_root, 0 };
static const SCRIPTIMPORT M11_M11_Shark_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern f32 M11_M11_Shark_savedFedCount;
static const SAVEGAMESTATICS M11_M11_Shark_statics[] = { { SGST_RAW, sizeof(M11_M11_Shark_savedFedCount), &M11_M11_Shark_savedFedCount }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Shark = {
    "M11_M11_Shark",
    sizeof(M11_M11_Shark_Variables),
    0x0,
    &M11_M11_Shark_root,
    &__ob_script_Alllevels_Baseboid,
    M11_M11_Shark_virtual_states,
    M11_M11_Shark_ProcessMessage,
    M11_M11_Shark_Initialize,
    M11_M11_Shark_statics,
    M11_M11_Shark_Imports,
    M11_M11_Shark_StaticImports,
    M11_M11_Shark_UnpackResources,
    M11_M11_Shark_UnpackStaticResources,
    M11_M11_Shark_properties
};

f32 M11_M11_Shark_PlayPrimaryAnimationSegment(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_M11_Shark_PlayPrimaryAnimationSegment_Frame *playback;
    M11_M11_Shark_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile M11_M11_Shark_PlayPrimaryAnimationSegment_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->primaryAnimId = 0;
        pScriptVariables->primaryAnimPlaying = 0;
        pScriptVariables->primaryAnimId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, playback->clip, playback->playbackMode, playback->from, playback->to, playback->speed);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *playback;
    s32 playbackId;
    M11_M11_Shark_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondaryAnimId = 0;
        pScriptVariables->secondaryAnimPlaying = 0;
        playbackId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, playback->clip, playback->playbackMode, playback->from, playback->to, playback->speed);
        pScriptVariables->secondaryAnimId = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->boidFlags & 2) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Shark_PlayPrimaryAnimationSegment_Frame M11_M11_Shark_PlayPrimaryAnimationSegment;
    M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Shark_AttackPreyState_run_Children;

f32 M11_M11_Shark_AttackPreyState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 giveUpTime;
        REF preyScript;
        REF prey;
        v3 dragOffset;
        v3 seekPosition;
    } SharkAttackFrame;
    typedef char check_shark_attack_frame[(sizeof(void *) != 4 || sizeof(SharkAttackFrame) == 0x38) ? 1 : -1];
    enum { MouthBone = 8 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Shark_Variables *variables = pSS->m_pScriptVariables;
    SharkAttackFrame *attack = (SharkAttackFrame *)pFrame;
    volatile M11_M11_Shark_AttackPreyState_run_Frame *liveAttack = (volatile M11_M11_Shark_AttackPreyState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M11_M11_Shark_AttackPreyState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Shark_AttackPreyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile ScriptAnimationSegmentFrame *playback;
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Scene__Getobjectposition(&attack->seekPosition, variables->prey);
        liveAttack->y -= 200.0f;
        ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, &attack->seekPosition, 1);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 10.0f, 300.0f);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 300.0f);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile M11_M11_Shark_PlayPrimaryAnimationSegment_Frame *vargs = (volatile M11_M11_Shark_PlayPrimaryAnimationSegment_Frame *)playback;
            vargs->clip = variables->swimClip;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            vargs->from = 0.0f;
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Shark_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        attack->giveUpTime = ScriptImports.Engine__Gettime() + 5.0f;
    case 3:
    case 4:
seek:
        if (!(ScriptImports.Zhm3Boid__Getdistancefrombonetoobject(pSS->m_rThis, MouthBone, variables->prey) <= 250.0f)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            if (liveAttack->giveUpTime < ScriptImports.Engine__Gettime()) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Shark_AttackPreyState;
                __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.1f;
        } else {
            ScriptState *preyState;
        case 8:
            liveAttack->preyScript = SF.FindScriptStateByRef(variables->prey, "alllevels.basefunc");
            preyState = SF.GetAlienScriptState(liveAttack->preyScript);
            if (preyState == NULL) {
                return SC_TERMINATE;
            }
            if (!ScriptImports.Zhm3Actor__Activateragdoll(preyState->m_rThis)) {
                pSS->m_Flags |= SC_KEEP_RUNNING;
                variables->prey = 0;
                ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, &attack->seekPosition, 0);
                ScriptImports.Zhm3Boid__Setforceconstraint(pSS->m_rThis, 1.0f, 0.0f, 1.0f);
                if (variables->stayInBox != 0) {
                    ScriptImports.Zhm3Boid__Enablestayinbox(pSS->m_rThis, variables->stayInBox, 1);
                }
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Shark_SwimAroundState;
                __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 9:
                pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
            }
            {
                volatile ScriptAnimationSegmentFrame *playback;
                ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, &attack->seekPosition, 0);
                ScriptImports.Zhm3Boid__Setforceconstraint(pSS->m_rThis, 1.0f, 0.0f, 1.0f);
                playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
                {
                    volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *vargs = (volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *)playback;
                    vargs->clip = variables->eatClip;
                    vargs->playbackMode = ANIMCON_StopMatching;
                    vargs->from = 0.0f;
                    vargs->to = 7.0f;
                    vargs->speed = 1.0f;
                }
                __ob_rt_call(pSS, pFrame, 10, &M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        }
    case 7:
        ScriptImports.Scene__Getobjectposition(&attack->seekPosition, variables->prey);
        liveAttack->y -= 200.0f;
        ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, &attack->seekPosition, 1);
        goto seek;
    case 10: {
        volatile ScriptAnimationSegmentFrame *playback;
        liveAttack->x = 0.0f;
        liveAttack->y2 = -20.0f;
        liveAttack->z = -100.0f;
        ScriptImports.Zhm3Boid__Setdragtarget(pSS->m_rThis, variables->prey, MouthBone, &attack->dragOffset);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *vargs = (volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *)playback;
            vargs->clip = variables->eatClip;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 8.0f;
            vargs->to = 25.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 11, &M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile ScriptAnimationSegmentFrame *playback;
        liveAttack->prey = variables->prey;
        if (!ScriptImports.Zactor__Isdead(liveAttack->prey)) {
            ScriptImports.Silevelcontrol__Incaccidentkill(variables->prey);
            ScriptImports.Zhm3Actor__Die(liveAttack->prey);
        }
        if (variables->stayInBox != 0) {
            ScriptImports.Zhm3Boid__Enablestayinbox(pSS->m_rThis, variables->stayInBox, 1);
        }
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *vargs = (volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *)playback;
            vargs->clip = variables->eatClip;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 26.0f;
            vargs->to = 90.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 12, &M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Shark_EatPreyState;
        __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 13:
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

typedef union {
    M11_M11_Shark_PlayPrimaryAnimationSegment_Frame M11_M11_Shark_PlayPrimaryAnimationSegment;
    M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Shark_EatPreyState_run_Children;

f32 M11_M11_Shark_EatPreyState_run(ScriptState *pSS) {
    enum { FirstGrowingMeal = 5,
        LastGrowingMeal = 12 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Shark_Variables *variables = pSS->m_pScriptVariables;
    M11_M11_Shark_EatPreyState_run_Frame *kill = (M11_M11_Shark_EatPreyState_run_Frame *)pFrame;
    volatile M11_M11_Shark_EatPreyState_run_Frame *liveKill = (volatile M11_M11_Shark_EatPreyState_run_Frame *)pFrame;
    f32 sharksFed;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M11_M11_Shark_EatPreyState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Shark_EatPreyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile M11_M11_Shark_PlayPrimaryAnimationSegment_Frame *vargs = (volatile M11_M11_Shark_PlayPrimaryAnimationSegment_Frame *)playback;
            vargs->clip = variables->swimClip;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            vargs->from = 0.0f;
            vargs->to = -1.0f;
            vargs->speed = 0.5f;
        }
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Shark_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enableseekref(pSS->m_rThis, variables->seekTarget, 1);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 10.0f, 200.0f);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 300.0f);
    case 3:
    case 4:
    case 6:
        if (!(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->seekTarget) <= 270.0f)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.1f;
        }
    case 7: {
        volatile ScriptAnimationSegmentFrame *playback;
        ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 0.0f, 0.0f);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 0.0f);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *vargs = (volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *)playback;
            vargs->clip = variables->killClip;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 0.0f;
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 8, &M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *vargs = (volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *)playback;
            vargs->clip = variables->killClip;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 0.0f;
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 9, &M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *vargs = (volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *)playback;
            vargs->clip = variables->killClip;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 0.0f;
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 10, &M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *vargs = (volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *)playback;
            vargs->clip = variables->killClip;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 0.0f;
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 11, &M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        {
            volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *vargs = (volatile M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_Frame *)playback;
            vargs->clip = variables->killClip;
            vargs->playbackMode = ANIMCON_StopMatching;
            vargs->from = 0.0f;
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 12, &M11_M11_Shark_PlaySecondaryAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ScriptImports.Zhm3Boid__Releasedragtarget(pSS->m_rThis, 1);
        kill->prey = variables->prey;
        ScriptImports.Zgeom__Hide(liveKill->prey, 1);
        ScriptImports.Zhm3Actor__Removefrommap(liveKill->prey);
        ScriptImports.Zhm3Boid__Enableseekref(pSS->m_rThis, variables->seekTarget, 0);
        ScriptImports.M11Levelcontrol__Removefromwaterbox(variables->prey);
        ScriptImports.Zhm3Boid__Setforceconstraint(pSS->m_rThis, 1.0f, 1.0f, 1.0f);
        sharksFed = M11_M11_Shark_savedFedCount + 1.0f;
        M11_M11_Shark_savedFedCount = sharksFed;
        if (sharksFed >= FirstGrowingMeal && sharksFed <= LastGrowingMeal) {
            kill->growth = sharksFed - (FirstGrowingMeal - 1);
            kill->boneScale = liveKill->growth * SC_FOLDED(1.0f / 10.0f, 0.099999994f) + 1.0f;
            ScriptImports.Zhm3Boid__Setglobalbonescale(pSS->m_rThis, liveKill->boneScale);
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Shark_SwimAroundState;
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 13:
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

void M11_M11_Shark_AttackPreyState_on_dinnerisserved(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M11_M11_Shark_AttackPreyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_dinnerisserved:
        M11_M11_Shark_AttackPreyState_on_dinnerisserved(pSS, msg, pData);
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

f32 M11_M11_Shark_WaitForDinnerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Shark_AttackPreyState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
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

f32 M11_M11_Shark_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Shark_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->swimClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Swimming");
        pScriptVariables->eatClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Eat_Human");
        pScriptVariables->killClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Kill");
        ScriptImports.Zhm3Boid__Setvisionrangeandangle(pSS->m_rThis, 500.0f, 180.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Shark_Imports(ScriptState *pSS) {
    M11_M11_Shark_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Baseboid_Imports(pSS);
    SF.Input(&pScriptVariables->stayInBox, sizeof(pScriptVariables->stayInBox));
    SF.Input(&pScriptVariables->followWaypoints, sizeof(pScriptVariables->followWaypoints));
    SF.Input(&pScriptVariables->seekTarget, sizeof(pScriptVariables->seekTarget));
    SF.Input(&pScriptVariables->importedRef24, sizeof(pScriptVariables->importedRef24));
}

void M11_M11_Shark_on_dinnerisserved(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_dinnerisserved_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 prey;
    M11_M11_Shark_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    prey = payload->prey;
    if (prey != pScriptVariables->prey) {
        pScriptVariables->prey = prey;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Shark_WaitForDinnerState;
        __ob_rt_call_state(pSS, stateFrame, 0xE, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M11_M11_Shark_SwimAroundState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    f32 speedRange;
    u32 stayInBox;
    u32 followWaypoints;
    M11_M11_Shark_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Shark_PlayPrimaryAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Shark_PlayPrimaryAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        speedRange = 40.0f;
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 10.0f, (ScriptImports.Engine__Random() * speedRange) + 80.0f);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 30.0f);
        stayInBox = pScriptVariables->stayInBox;
        if (stayInBox != 0) {
            ScriptImports.Zhm3Boid__Enablestayinbox(pSS->m_rThis, stayInBox, 1);
            ScriptImports.Zhm3Boid__Enablewander2D(pSS->m_rThis, 0.1f, 50.0f, 20.0f, speedRange, 1);
play_swimming_animation:
            next = pFrame->m_pNextVariables;
            {
                volatile M11_M11_Shark_PlayPrimaryAnimationSegment_Frame *playback = (volatile M11_M11_Shark_PlayPrimaryAnimationSegment_Frame *)next;
                playback->clip = pScriptVariables->swimClip;
                playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
                playback->from = 0.0f;
                playback->to = -1.0f;
                playback->speed = 0.5f;
            }
            __ob_rt_call(pSS, pFrame, 2, &M11_M11_Shark_PlayPrimaryAnimationSegment_fc);
            return SC_CONTINUE;
        }
        followWaypoints = pScriptVariables->followWaypoints;
        if (followWaypoints != 0) {
            ScriptImports.Zhm3Boid__Enablefollowwaypoints(pSS->m_rThis, followWaypoints, 300.0f, 1, 1);
        }
        goto play_swimming_animation;
    case 2:
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 10.0f;
    case 7:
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

void M11_M11_Shark_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_dinnerisserved:
        M11_M11_Shark_on_dinnerisserved(pSS, msg, pData);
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

f32 M11_M11_Shark_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Shark_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Shark_SwimAroundState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M11_M11_Shark_StaticImports(ScriptState *pSS) {
}

void M11_M11_Shark_Initialize(void) {
    M11_M11_Shark_savedFedCount = 0.0f;
}

void M11_M11_Shark_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Shark_UnpackStaticResources(ScriptState *pSS) {
}
