#include "openblood/decompiled.h"
#include "M00_Entrancebird.h"

#define M00_ENTRANCEBIRDSGROUNDBOX_VARIABLES \
    u32 boidList;

typedef struct {
    M00_ENTRANCEBIRDSGROUNDBOX_VARIABLES
} M00_Entrancebirdsgroundbox_Variables;
typedef char check_m00_entrancebirdsgroundbox_variables[(sizeof(void *) != 4 || sizeof(M00_Entrancebirdsgroundbox_Variables) == 0x4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 position;
    REF actor;
} M00_Entrancebirdsgroundbox_SetBoidPosition_Frame;
typedef char check_m00_entrancebirdsgroundbox_setboidposition_frame[(sizeof(void *) != 4 || sizeof(M00_Entrancebirdsgroundbox_SetBoidPosition_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 nr;
    s32 count;
    u32 ref;
    u32 boidScript;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} M00_Entrancebirdsgroundbox_PositionBoidsState_enter_Frame;
typedef char check_m00_entrancebirdsgroundbox_positionboidsstate_enter_frame[(sizeof(void *) != 4 || sizeof(M00_Entrancebirdsgroundbox_PositionBoidsState_enter_Frame) == 0x30) ? 1 : -1];

const FUNCTIONCONTROLLER M00_Entrancebirdsgroundbox_SetBoidPosition_fc;
const FUNCTIONCONTROLLER M00_Entrancebirdsgroundbox_PositionBoidsState_enter_fc;
const FUNCTIONCONTROLLER M00_Entrancebirdsgroundbox_PositionBoidsState_run_fc;
const STATECONTROLLER M00_Entrancebirdsgroundbox_PositionBoidsState;
const FUNCTIONCONTROLLER M00_Entrancebirdsgroundbox_root_run_fc;
const STATECONTROLLER M00_Entrancebirdsgroundbox_root;
f32 M00_Entrancebirdsgroundbox_SetBoidPosition(ScriptState *pSS);
void M00_Entrancebirdsgroundbox_Imports(ScriptState *pSS);
f32 M00_Entrancebirdsgroundbox_PositionBoidsState_enter(ScriptState *pSS);
f32 M00_Entrancebirdsgroundbox_PositionBoidsState_run(ScriptState *pSS);
f32 M00_Entrancebirdsgroundbox_root_run(ScriptState *pSS);
void M00_Entrancebirdsgroundbox_StaticImports(ScriptState *pSS);
void M00_Entrancebirdsgroundbox_Initialize(void);
void M00_Entrancebirdsgroundbox_UnpackResources(ScriptState *pSS);
void M00_Entrancebirdsgroundbox_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M00_Entrancebirdsgroundbox_SetBoidPosition_fc = { M00_Entrancebirdsgroundbox_SetBoidPosition, sizeof(M00_Entrancebirdsgroundbox_SetBoidPosition_Frame), SC_LOCALS_SIZE(M00_Entrancebirdsgroundbox_SetBoidPosition_Frame, actor), 0 };
const FUNCTIONCONTROLLER M00_Entrancebirdsgroundbox_PositionBoidsState_enter_fc = { M00_Entrancebirdsgroundbox_PositionBoidsState_enter, sizeof(M00_Entrancebirdsgroundbox_PositionBoidsState_enter_Frame), SC_LOCALS_SIZE(M00_Entrancebirdsgroundbox_PositionBoidsState_enter_Frame, nr), 0 };
const FUNCTIONCONTROLLER M00_Entrancebirdsgroundbox_PositionBoidsState_run_fc = { M00_Entrancebirdsgroundbox_PositionBoidsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Entrancebirdsgroundbox_root_run_fc = { M00_Entrancebirdsgroundbox_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M00_Entrancebirdsgroundbox_root = { &M00_Entrancebirdsgroundbox_root_run_fc, 0, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M00_Entrancebirdsgroundbox_PositionBoidsState = { &M00_Entrancebirdsgroundbox_PositionBoidsState_run_fc, &M00_Entrancebirdsgroundbox_PositionBoidsState_enter_fc, 0, 0, 0, 2, 1, &M00_Entrancebirdsgroundbox_root, 0 };
static const SCRIPTIMPORT M00_Entrancebirdsgroundbox_properties[] = { { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_Entrancebirdsgroundbox_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_Entrancebirdsgroundbox = {
    "M00_Entrancebirdsgroundbox",
    sizeof(M00_Entrancebirdsgroundbox_Variables),
    0x0,
    &M00_Entrancebirdsgroundbox_root,
    0,
    0,
    0,
    M00_Entrancebirdsgroundbox_Initialize,
    M00_Entrancebirdsgroundbox_statics,
    M00_Entrancebirdsgroundbox_Imports,
    M00_Entrancebirdsgroundbox_StaticImports,
    M00_Entrancebirdsgroundbox_UnpackResources,
    M00_Entrancebirdsgroundbox_UnpackStaticResources,
    M00_Entrancebirdsgroundbox_properties
};

f32 M00_Entrancebirdsgroundbox_SetBoidPosition(ScriptState *pSS) {
    typedef struct {
        u8 beforeCurrentPosition[SC_MEMBER_OFFSET(M00_Entrancebird_Variables, position)];
        v3 currentPosition;
        u8 beforeTargetPosition[SC_MEMBER_OFFSET(M00_Entrancebird_Variables, stayPosition) - SC_MEMBER_END(M00_Entrancebird_Variables, position)];
        v3 targetPosition;
    } BirdVariables;
    typedef struct {
        LocalVarEntry header;
        volatile v3 position;
        volatile REF actor;
    } SetPositionFrame;
    typedef char check_position_layout[(sizeof(void *) != 4 ||
                                           (sizeof(SetPositionFrame) == 0x24 &&
                                               SC_MEMBER_OFFSET(SetPositionFrame, actor) == 0x20 &&
                                               SC_MEMBER_OFFSET(BirdVariables, targetPosition) == 0x84))
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BirdVariables *variables = pSS->m_pScriptVariables;
    SetPositionFrame *frame = (SetPositionFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        __typeof__(ScriptImports.Zhm3Boid__Setpos) setPosition = ScriptImports.Zhm3Boid__Setpos;
        variables->targetPosition = frame->position;
        frame->actor = pSS->m_rThis;
        variables->currentPosition = variables->targetPosition;
        setPosition(frame->actor, frame->position.x, frame->position.y, frame->position.z);
        break;
    }
    }
    return __ob_rt_return(pSS);
}

void M00_Entrancebirdsgroundbox_Imports(ScriptState *pSS) {
    SF.Input(pSS->m_pScriptVariables, 4);
}

f32 M00_Entrancebirdsgroundbox_PositionBoidsState_enter(ScriptState *pSS) {
    M00_Entrancebirdsgroundbox_SetBoidPosition_Frame *next;
    LocalVarEntry *pFrame;
    M00_Entrancebirdsgroundbox_PositionBoidsState_enter_Frame *frame;
    volatile M00_Entrancebirdsgroundbox_PositionBoidsState_enter_Frame *vframe;
    LocalVarEntry *child;
    M00_Entrancebirdsgroundbox_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Entrancebirdsgroundbox_PositionBoidsState_enter_Frame *)pFrame;
    vframe = (volatile M00_Entrancebirdsgroundbox_PositionBoidsState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Entrancebirdsgroundbox_SetBoidPosition_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Entrancebirdsgroundbox_SetBoidPosition_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->count = ScriptImports.Zlist__Getcount(pScriptVariables->boidList);
        vframe->nr = 0;
    case 2:
    case 5:
position_next_boid:
        if (vframe->nr < vframe->count) {
            ScriptImports.Scene__Getposinbox((v3 *)&frame->positionX, pSS->m_rThis);
            vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->boidList, vframe->nr);
            vframe->boidScript = SF.FindScriptStateByRef(vframe->ref, "m00.entrancebird");
            next = (M00_Entrancebirdsgroundbox_SetBoidPosition_Frame *)pFrame->m_pNextVariables;
            *(s32 *)&next->position.x = vframe->positionX;
            *(s32 *)&next->position.y = vframe->positionY;
            *(s32 *)&next->position.z = vframe->positionZ;
            return __ob_rt_alien_call(pSS, vframe->boidScript, pFrame, 3U, &M00_Entrancebirdsgroundbox_SetBoidPosition_fc);
        }
        break;
    case 3:
    case 4:
        vframe->nr++;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        } else {
            goto position_next_boid;
        }
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Entrancebirdsgroundbox_PositionBoidsState_run(ScriptState *pSS) {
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

f32 M00_Entrancebirdsgroundbox_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Entrancebirdsgroundbox_PositionBoidsState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M00_Entrancebirdsgroundbox_StaticImports(ScriptState *pSS) {
}

void M00_Entrancebirdsgroundbox_Initialize(void) {
}

void M00_Entrancebirdsgroundbox_UnpackResources(ScriptState *pSS) {
}

void M00_Entrancebirdsgroundbox_UnpackStaticResources(ScriptState *pSS) {
}
