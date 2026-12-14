#include "openblood/decompiled.h"
#include "M08_Foodcyclecontroller.h"
#include "Alllevels/Vehicles_Car.h"
#include "Alllevels/Basefunc.h"
#include "Alllevels/Human.h"
#include "module-support.h"

typedef struct {
    LocalVarEntry header;
    s32 savedPathStatus;
    const FUNCTIONCONTROLLER *functionController;
} M08_CallFunctionByController_Frame;
typedef char check_m08_callfunctionbycontroller_frame[(sizeof(void *) != 4 || sizeof(M08_CallFunctionByController_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 waypointList;
    sptr nextState;
    u32 controller;
} M08_FollowWaypointList_Frame;
typedef char check_m08_followwaypointlist_frame[(sizeof(void *) != 4 || sizeof(M08_FollowWaypointList_Frame) == 0x20) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    REF slot;
} M08_EnableElevatorPickup_Frame;
typedef char check_m08_enableelevatorpickup_frame[(sizeof(void *) != 4 || sizeof(M08_EnableElevatorPickup_Frame) == 0x1c) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    u32 actor;
    u8 unknown18[4];
} M08_ReportCharacterKilled_Frame;
typedef char check_m08_reportcharacterkilled_frame[(sizeof(void *) != 4 || sizeof(M08_ReportCharacterKilled_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 actor;
    u8 unknown18[4];
} M08_ReportCharacterKilled2_Frame;
typedef char check_m08_reportcharacterkilled2_frame[(sizeof(void *) != 4 || sizeof(M08_ReportCharacterKilled2_Frame) == 0x1c) ? 1 : -1];



typedef struct {
    LocalVarEntry header;
    f32 stopDist;
} M08_StopCar_Frame;
typedef char check_m08_stopcar_frame[(sizeof(void *) != 4 || sizeof(M08_StopCar_Frame) == 0x18) ? 1 : -1];


extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Basefunc_GetStatusBit10_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForMovementToFinish_fc;
const FUNCTIONCONTROLLER M08_FollowWaypointList_fc;
const FUNCTIONCONTROLLER M08_ReportCharacterKilled_fc;
const FUNCTIONCONTROLLER M08_ReportCharacterKilled2_fc;
const FUNCTIONCONTROLLER SendDamagePerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
const FUNCTIONCONTROLLER SendPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClearPriorityOverride_fc;
const FUNCTIONCONTROLLER M08_NoOpStub1_fc;
const FUNCTIONCONTROLLER M08_MoveCarToPosition_fc;
const FUNCTIONCONTROLLER M08_MoveCarToPositionAndWait_fc;
const FUNCTIONCONTROLLER M08_StopCar_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarAnimEnds_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarStartsMoving_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarArrives_fc;
const FUNCTIONCONTROLLER M08_ReturnFoodItemToStock_fc;
const FUNCTIONCONTROLLER M08_GetBurgerInElevatorSlot_fc;
const FUNCTIONCONTROLLER M08_GetElevatorContainer_fc;
const FUNCTIONCONTROLLER M08_SetTrackedItem_fc;
const FUNCTIONCONTROLLER M08_EmptyCriticalStub_fc;
const FUNCTIONCONTROLLER M08_TakeItemFromElevator_fc;
const FUNCTIONCONTROLLER M08_EnableElevatorPickup_fc;
const FUNCTIONCONTROLLER M08_NoOpStub2_fc;
const FUNCTIONCONTROLLER TerminateState_run_fc;
const STATECONTROLLER TerminateState;
f32 Alllevels_Basefunc_GetStatusBit10(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayIdleInterpolatedAnimation(ScriptState *pSS);
f32 Alllevels_Basefunc_WaitForMovementToFinish(ScriptState *pSS);
f32 M08_FollowWaypointList(ScriptState *pSS);
f32 M08_ReportCharacterKilled(ScriptState *pSS);
f32 M08_ReportCharacterKilled2(ScriptState *pSS);
f32 SendDamagePerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_SetMinInterestLevel(ScriptState *pSS);
f32 SendPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ClearPriorityOverride(ScriptState *pSS);
f32 M08_NoOpStub1(ScriptState *pSS);
f32 M08_MoveCarToPosition(ScriptState *pSS);
f32 M08_MoveCarToPositionAndWait(ScriptState *pSS);
f32 M08_StopCar(ScriptState *pSS);
f32 Alllevels_Vehicles_Car_WaitUntilCarAnimEnds(ScriptState *pSS);
f32 Alllevels_Vehicles_Car_WaitUntilCarStartsMoving(ScriptState *pSS);
f32 Alllevels_Vehicles_Car_WaitUntilCarArrives(ScriptState *pSS);
f32 M08_ReturnFoodItemToStock(ScriptState *pSS);
f32 M08_GetBurgerInElevatorSlot(ScriptState *pSS);
f32 M08_GetElevatorContainer(ScriptState *pSS);
f32 M08_SetTrackedItem(ScriptState *pSS);
f32 M08_EmptyCriticalStub(ScriptState *pSS);
f32 M08_TakeItemFromElevator(ScriptState *pSS);
f32 M08_EnableElevatorPickup(ScriptState *pSS);
f32 M08_NoOpStub2(ScriptState *pSS);
f32 TerminateState_run(ScriptState *pSS);

typedef Alllevels_Vehicles_Car_MoveCarToAndWait_Frame M08_MoveCarToPosition_Frame;
typedef Alllevels_Vehicles_Car_MoveCarToAndWait_Frame M08_MoveCarToPositionAndWait_Frame;
const FUNCTIONCONTROLLER Alllevels_Basefunc_GetStatusBit10_fc = { Alllevels_Basefunc_GetStatusBit10, sizeof(Alllevels_Basefunc_GetStatusBit10_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimation_fc = { Alllevels_Basefunc_PlayIdleInterpolatedAnimation, sizeof(M08_PlayInterpolatedAnimation_Frame), 0, 0 };
static unsigned short Alllevels_Basefunc_WaitForMovementToFinish_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M08_CallFunctionByController_Frame, functionController), SC_MEMBER_END(M08_CallFunctionByController_Frame, functionController), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForMovementToFinish_fc = { Alllevels_Basefunc_WaitForMovementToFinish, sizeof(M08_CallFunctionByController_Frame), 0, Alllevels_Basefunc_WaitForMovementToFinish_fc_strings };
static unsigned short M08_FollowWaypointList_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M08_FollowWaypointList_Frame, nextState), SC_MEMBER_END(M08_FollowWaypointList_Frame, nextState), FIXUP_END };
const FUNCTIONCONTROLLER M08_FollowWaypointList_fc = { M08_FollowWaypointList, sizeof(M08_FollowWaypointList_Frame), SC_LOCALS_SIZE(M08_FollowWaypointList_Frame, controller), M08_FollowWaypointList_fc_strings };
const FUNCTIONCONTROLLER M08_ReportCharacterKilled_fc = { M08_ReportCharacterKilled, sizeof(M08_ReportCharacterKilled_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_ReportCharacterKilled2_fc = { M08_ReportCharacterKilled2, sizeof(M08_ReportCharacterKilled2_Frame), 0, 0 };
const FUNCTIONCONTROLLER SendDamagePerception_fc = { SendDamagePerception, sizeof(SendDamagePerception_Frame), SC_LOCALS_SIZE(SendDamagePerception_Frame, interest), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc = { Alllevels_Perceptionconverter_SetMinInterestLevel, sizeof(M08_SetAlertLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER SendPerception_fc = { SendPerception, sizeof(ScriptSendPerceptionFrame), SC_LOCALS_SIZE(ScriptSendPerceptionFrame, perception), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClearPriorityOverride_fc = { Alllevels_Perceptionconverter_ClearPriorityOverride, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_NoOpStub1_fc = { M08_NoOpStub1, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_MoveCarToPosition_fc = { M08_MoveCarToPosition, sizeof(M08_MoveCarToPosition_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_MoveCarToPositionAndWait_fc = { M08_MoveCarToPositionAndWait, sizeof(M08_MoveCarToPositionAndWait_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_StopCar_fc = { M08_StopCar, sizeof(M08_StopCar_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarAnimEnds_fc = { Alllevels_Vehicles_Car_WaitUntilCarAnimEnds, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarStartsMoving_fc = { Alllevels_Vehicles_Car_WaitUntilCarStartsMoving, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarArrives_fc = { Alllevels_Vehicles_Car_WaitUntilCarArrives, sizeof(LocalVarEntry), 0, 0 };
static unsigned short __ob_rt_transition_strings[] = { FIXUP_ENTERS, 0, sizeof(ScriptStateTransitionFrame), FIXUP_END };
const FUNCTIONCONTROLLER __ob_rt_transition = { __ob_rt_transition_function, sizeof(ScriptStateTransitionFrame), 0, __ob_rt_transition_strings };
static unsigned short __ob_rt_change_state_strings[] = { FIXUP_ENTERS, 0, sizeof(ScriptStateTransitionFrame), FIXUP_END };
const FUNCTIONCONTROLLER __ob_rt_change_state = { __ob_rt_change_state_function, sizeof(ScriptStateTransitionFrame), 0, __ob_rt_change_state_strings };
const FUNCTIONCONTROLLER M08_ReturnFoodItemToStock_fc = { M08_ReturnFoodItemToStock, sizeof(M08_ReturnFoodItemToStock_Frame), SC_LOCALS_SIZE(M08_ReturnFoodItemToStock_Frame, rebirthPosition), 0 };
const FUNCTIONCONTROLLER M08_GetBurgerInElevatorSlot_fc = { M08_GetBurgerInElevatorSlot, sizeof(M08_GetBurgerInElevatorSlot_Frame), SC_LOCALS_SIZE(M08_GetBurgerInElevatorSlot_Frame, burger), 0 };
const FUNCTIONCONTROLLER M08_GetElevatorContainer_fc = { M08_GetElevatorContainer, sizeof(M08_GetElevatorContainer_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_SetTrackedItem_fc = { M08_SetTrackedItem, sizeof(M08_SetTrackedItem_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_EmptyCriticalStub_fc = { M08_EmptyCriticalStub, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_TakeItemFromElevator_fc = { M08_TakeItemFromElevator, sizeof(M08_TakeItemFromElevator_Frame), SC_LOCALS_SIZE(M08_TakeItemFromElevator_Frame, firstItem), 0 };
const FUNCTIONCONTROLLER M08_EnableElevatorPickup_fc = { M08_EnableElevatorPickup, sizeof(M08_EnableElevatorPickup_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_NoOpStub2_fc = { M08_NoOpStub2, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER TerminateState_run_fc = { TerminateState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER TerminateState = { &TerminateState_run_fc, 0, 0, 0, 0, 0, 0, 0, 0 };

f32 Alllevels_Basefunc_GetStatusBit10(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_GetStatusBit10_Frame *frame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_GetStatusBit10_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((u32)pScriptVariables->status >> 0xA) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayIdleInterpolatedAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_PlayInterpolatedAnimation_Frame *frame;
    const volatile M08_PlayInterpolatedAnimation_Frame *vframe;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_PlayInterpolatedAnimation_Frame *)pFrame;
    vframe = (const volatile M08_PlayInterpolatedAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->linkAnimEnded = 0;
        pScriptVariables->idleAnimation = ScriptImports.Zlink__Playaniminterpolated(pSS->m_rThis, (s16)vframe->clip, &frame->position, &frame->direction, vframe->land, vframe->start, vframe->end, vframe->speed, vframe->mode);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WaitForMovementToFinish(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_CallFunctionByController_Frame *frame;
    const volatile M08_CallFunctionByController_Frame *vframe;
    LocalVarEntry *child;
    u16 flags;
    u16 inputSize;
    Alllevels_Basefunc_Variables *pScriptVariables;

    inputSize = 0;
    pFrame = __ob_rt_frame(pSS);
    frame = (M08_CallFunctionByController_Frame *)pFrame;
    vframe = (const volatile M08_CallFunctionByController_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (vframe->functionController != NULL) {
            inputSize = vframe->functionController->m_lInputSize;
        }
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->functionController == NULL) {
        case 2:
            if (pScriptVariables->pathStatus == 0) {
                flags = pSS->m_Flags;
                if (!(flags & SC_NO_MESSAGES)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 2;
                        return SC_YIELD;
                    }
                }
            }
        } else {
            for (;;) {
            case 3:
            case 4:
            case 6:
                if (pScriptVariables->pathStatus == 0) {
                    if (__ob_rt_check_timeout(pSS, 5)) {
                        return 0.0f;
                    }
                case 5:
                    if (vframe->functionController == NULL) {
                        continue;
                    }
                    __ob_rt_call(pSS, pFrame, 6, vframe->functionController);
                    return SC_CONTINUE;
                } else {
                case 7:
resume_case_7:
                    frame->savedPathStatus = pScriptVariables->pathStatus;
                    goto cleanup_next_frame;
                }
            }
        }
        goto resume_case_7;
    }
cleanup_next_frame:
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M08_FollowWaypointList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_FollowWaypointList_Frame *frame;
    const volatile M08_FollowWaypointList_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_FollowWaypointList_Frame *)pFrame;
    vframe = (const volatile M08_FollowWaypointList_Frame *)pFrame;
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
        pScriptVariables->pathEndState = (sptr)vframe->nextState;
        frame->controller = ScriptImports.Zgeom__Getcontroller((*(ScriptReference *)&pSS->m_rThis), "PathFollower");
        pScriptVariables->pathtype = ScriptImports.Pathfollower__Getpathtype(vframe->controller);
        ScriptImports.Pathfollower__Setpathtype(vframe->controller, eScriptPathType_ONEWAY);
        ScriptImports.Pathfollower__Setexternalwaypointlist(vframe->controller, vframe->waypointList);
        ScriptImports.Pathfollower__Useclosestonstart(vframe->controller, 0);
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        pScriptVariables->pathReached = 1;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_ReportCharacterKilled(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M08_ReportCharacterKilled_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M08_ReportCharacterKilled_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Characterkilled(vframe->actor);
    }
    return __ob_rt_return(pSS);
}

f32 M08_ReportCharacterKilled2(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M08_ReportCharacterKilled2_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M08_ReportCharacterKilled2_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Characterkilled(vframe->actor);
    }
    return __ob_rt_return(pSS);
}

f32 SendDamagePerception(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF damageSource;
        eInterestlevel interest;
        ScriptPerception perception;
    } DamagePerceptionFrame;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel interest;
        eInterestlevel initialInterest;
        ScriptPerception perception;
    } ClassifyPerceptionFrame;
    typedef char check_damage_perception_layout[(sizeof(void *) != 4 ||
                                                    (SC_MEMBER_OFFSET(DamagePerceptionFrame, damageSource) == 0x14 &&
                                                        SC_MEMBER_OFFSET(DamagePerceptionFrame, interest) == 0x18 &&
                                                        SC_MEMBER_OFFSET(DamagePerceptionFrame, perception) == 0x1C &&
                                                        SC_MEMBER_OFFSET(ClassifyPerceptionFrame, interest) == 0x14 &&
                                                        SC_MEMBER_OFFSET(ClassifyPerceptionFrame, initialInterest) == 0x18 &&
                                                        SC_MEMBER_OFFSET(ClassifyPerceptionFrame, perception) == 0x1C &&
                                                        sizeof(DamagePerceptionFrame) == 0x44 &&
                                                        sizeof(ClassifyPerceptionFrame) == 0x44))
            ? 1
            : -1];
    enum { ClassifyPerception = 13 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DamagePerceptionFrame *frame = (DamagePerceptionFrame *)pFrame;
    volatile DamagePerceptionFrame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, ClassifyPerception)->m_lInputSize;
        if (frameSize != 0) {
            LocalVarEntry *child = SF.Alloc(frameSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        ClassifyPerceptionFrame *child;
        saved->perception.type = ePerceptionType_Damage;
        saved->perception.distance = 0.0f;
        ScriptImports.Scene__Getobjectposition(&frame->perception.pos, pSS->m_rThis);
        child = (ClassifyPerceptionFrame *)pFrame->m_pNextVariables;
        saved->perception.source = saved->damageSource;
        saved->perception.level = eInterestlevel_Threatening;
        child->perception = frame->perception;
        child->initialInterest = saved->perception.level;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, ClassifyPerception));
        return SC_CONTINUE;
    }
    case 2: {
        union {
            volatile ScriptPerception snapshot;
            ScriptPerception payload;
        } packet;
        ScriptPerception report;
        REF actor;
        saved->interest = ((const volatile ClassifyPerceptionFrame *)pFrame->m_pNextVariables)->interest;
        saved->perception.level = saved->interest;
        saved->perception.dress = 0;
        saved->perception.time = ScriptImports.Engine__Gettime();
        saved->perception.info = ePerceptionInfo_NONE;
        if (saved->perception.source == Alllevels_Perceptionconverter_savedHitman &&
            (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) ||
                ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 300.0f)) {
            saved->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        }
        {
            volatile ScriptPerception *copy = &report;
            ePerceptionType type;
            f32 distance;
            f32 z;
            REF source;
            eInterestlevel level;
            ScriptReference dress;
            f32 time;
            ePerceptionInfo info;
            type = saved->perception.type;
            distance = saved->perception.distance;
            actor = ((const volatile ScriptState *)pSS)->m_rThis;
            report.distance = distance;
            copy->type = type;
            copy->pos.x = saved->perception.pos.x;
            copy->pos.y = saved->perception.pos.y;
            z = saved->perception.pos.z;
            source = saved->perception.source;
            copy->pos.z = z;
            copy->source = source;
            level = saved->perception.level;
            dress = saved->perception.dress;
            copy->level = level;
            time = saved->perception.time;
            copy->dress = dress;
            info = saved->perception.info;
            copy->time = time;
            copy->info = info;
        }
        packet.snapshot = report;
        SF.SendScriptCommand(actor, MSG_perception, &packet.payload, actor);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    }
    case 3:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_SetMinInterestLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M08_SetAlertLevel_Frame *vframe;
    Alllevels_Human_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M08_SetAlertLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->speechContext = vframe->alertLevel;
    }
    return __ob_rt_return(pSS);
}

f32 SendPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile ScriptSendPerceptionFrame *frame = (volatile ScriptSendPerceptionFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        union {
            volatile ScriptPerception snapshot;
            ScriptPerception payload;
        } packet;
        ScriptPerception report;
        REF actor;
        frame->perception.type = frame->type;
        frame->perception.level = frame->level;
        frame->perception.distance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, frame->obj);
        ScriptImports.Scene__Getobjectposition((v3 *)&frame->perception.pos, frame->obj);
        frame->perception.source = frame->obj;
        frame->perception.dress = 0;
        if (frame->obj == Alllevels_Perceptionconverter_savedHitman) {
            frame->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        }
        frame->perception.time = ScriptImports.Engine__Gettime();
        frame->perception.info = frame->info;
        actor = pSS->m_rThis;
        {
            volatile ScriptPerception *copy = &report;
            ePerceptionType type;
            f32 distance;
            f32 z;
            REF source;
            eInterestlevel level;
            ScriptReference dress;
            f32 time;
            ePerceptionInfo info;

            type = frame->perception.type;
            distance = frame->perception.distance;
            copy->type = type;
            copy->distance = distance;
            copy->pos.x = frame->perception.pos.x;
            copy->pos.y = frame->perception.pos.y;
            z = frame->perception.pos.z;
            source = frame->perception.source;
            copy->pos.z = z;
            copy->source = source;
            level = frame->perception.level;
            dress = frame->perception.dress;
            copy->level = level;
            time = frame->perception.time;
            copy->dress = dress;
            info = frame->perception.info;
            copy->time = time;
            copy->info = info;
        }
        packet.snapshot = report;
        SF.SendScriptCommand(actor, MSG_perception, &packet.payload, actor);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    }
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ClearPriorityOverride(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->hasPriorityOverride = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M08_NoOpStub1(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M08_MoveCarToPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_MoveCarToAndWait_Frame *frame;
    Alllevels_Vehicles_Car_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Vehicles_Car_MoveCarToAndWait_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->pathFinished = 0;
        ScriptImports.Zcar__Moveto(pSS->m_rThis, &frame->destination, 1);
    }
    return __ob_rt_return(pSS);
}

f32 M08_MoveCarToPositionAndWait(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_MoveCarToAndWait_Frame *frame;
    Alllevels_Vehicles_Car_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Vehicles_Car_MoveCarToAndWait_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->pathFinished = 0;
        ScriptImports.Zcar__Moveto(pSS->m_rThis, &frame->destination, 0);
    case 2:
        if (!(pScriptVariables->carFlags & 8) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M08_StopCar(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M08_StopCar_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M08_StopCar_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zcar__Stop(pSS->m_rThis, vframe->stopDist);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Vehicles_Car_WaitUntilCarAnimEnds(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
        if ((pScriptVariables->carFlags & 0x10) || (pSS->m_Flags & SC_IN_MESSAGE)) {
            break;
        }
        pFrame->m_lFunctionIndex = 2;
        return SC_YIELD;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Vehicles_Car_WaitUntilCarStartsMoving(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
        if (!(pScriptVariables->carFlags & 8) || (pSS->m_Flags & SC_IN_MESSAGE)) {
            break;
        }
        pFrame->m_lFunctionIndex = 2;
        return SC_YIELD;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Vehicles_Car_WaitUntilCarArrives(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
        if ((pScriptVariables->carFlags & 8) || (pSS->m_Flags & SC_IN_MESSAGE)) {
            break;
        }
        pFrame->m_lFunctionIndex = 2;
        return SC_YIELD;
    }
    return __ob_rt_return(pSS);
}

void __ob_rt_unwind(ScriptState *pSS) {
    AsyncCall_Struct *call = pSS->m_pAsyncCall;
    ScriptState *alien = pSS->m_pAlienCall;
    if (alien != NULL) {
        __ob_rt_unwind(alien);
    }

    while (call != NULL) {
        LocalVarEntry *frame = call->m_pLVE;
        AsyncCall_Struct *nextCall = call->m_pNext;
        if (frame->m_pFunctionController != &__ob_rt_change_state) {
            LocalVarEntry *first = frame;
            for (;;) {
                if (first == NULL || first->m_pPrevVariables == NULL) {
                    break;
                }
                LocalVarEntry *const volatile *parent = &first->m_pPrevVariables;
                first = *parent;
            }
            if (first != NULL) {
                LocalVarEntry *pending = first;
                do {
                    LocalVarEntry *next = pending->m_pNextVariables;
                    pending->m_lFunctionIndex = SC_EXIT;
                    pending = next;
                } while (pending != NULL);
            }
        }
        call = nextCall;
    }
}

float __ob_rt_return(ScriptState *pSS) {
    if (sc_uses_async_frame(pSS)) {
        AsyncCall_Struct *call = pSS->m_pAsyncCall;
        LocalVarEntry *previous = call->m_pLVE->m_pPrevVariables;
        if (previous != NULL) {
            call->m_pLVE = previous;
        } else {
            __ob_rt_free_async(pSS, call);
        }
    } else {
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (pSS->m_Flags & SC_IN_MESSAGE) {
            pSS->m_pVariables->m_pFunctionController = NULL;
        } else {
            LocalVarEntry *frame = pSS->m_pVariables;
            LocalVarEntry *previous = frame->m_pPrevVariables;
            if (previous != NULL) {
                pSS->m_pVariables = previous;
            } else if (pSS->m_Flags & SC_WAITING_ON_ALIEN_CALL) {
                frame->m_pFunctionController = NULL;
            }
        }
    }
    return SC_CONTINUE;
}

float __ob_rt_change_state_function(ScriptState *pSS) {
    LocalVarEntry *frame = pSS->m_pVariables;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));
    pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
    if (transition == NULL) {
        return 0.0f;
    }

    const ScriptStateChangeArguments *arguments = (const ScriptStateChangeArguments *)__ob_rt_frame(pSS);
    pSS->m_Flags |= SC_BLOCKS_ASYNC;
    while (frame != NULL) {
        union {
            u16 raw;
            s16 index;
        } exit = { frame->m_lExitFunctionIndex };
        if (frame->m_lFunctionIndex < (u16)exit.index) {
            frame->m_lFunctionIndex = exit.raw;
        }
        if (frame->m_pPrevVariables == NULL) {
            LocalVarEntry *next = frame->m_pNextVariables;
            transition->target = arguments->target;
            transition->header.m_pNextVariables = next;
            pSS->m_pNextStateController = arguments->target;
            if (next != NULL) {
                next->m_pPrevVariables = &transition->header;
            }
            transition->header.m_pPrevVariables = frame;
            transition->header.m_lExitFunctionIndex = (u16)-1;
            frame->m_pNextVariables = &transition->header;
            transition->header.m_lFunctionIndex = 0;
            transition->header.m_pFunctionController = &__ob_rt_transition;
            if (pSS->m_pVariables->m_pPrevVariables == NULL) {
                pSS->m_pVariables = &transition->header;
            }
        }
        frame = frame->m_pPrevVariables;
    }

    if (sc_uses_async_frame(pSS)) {
        AsyncCall_Struct *call = pSS->m_pAsyncCall;
        while (call != NULL) {
            call->m_fStoredNextRun = 0.0f;
            call = call->m_pNext;
        }
        return __ob_rt_return(pSS);
    }
    pSS->m_pVariables = pSS->m_pVariables->m_pPrevVariables;
    return SC_CONTINUE;
}

float __ob_rt_transition_function(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterTable;
        u16 enterCount;
        s16 exitCount;
        const STATECONTROLLER *targetState;
        const STATECONTROLLER *previousState;
    } TransitionFrame;
    typedef char check_transition_frame[(sizeof(void *) != 4 ||
                                            (SC_MEMBER_OFFSET(TransitionFrame, enterTable) == 0x14 &&
                                                SC_MEMBER_OFFSET(TransitionFrame, enterCount) == 0x18 &&
                                                SC_MEMBER_OFFSET(TransitionFrame, exitCount) == 0x1A &&
                                                SC_MEMBER_OFFSET(TransitionFrame, targetState) == 0x1C &&
                                                SC_MEMBER_OFFSET(TransitionFrame, previousState) == 0x20))
            ? 1
            : -1];
    enum { TransitionDoneClearMask = 0x0024 };
    TransitionFrame *frame = (TransitionFrame *)pSS->m_pVariables;
    u16 i;
    const STATECONTROLLER *cur;
    switch (frame->header.m_lFunctionIndex) {
    case 0:
        __ob_rt_state_distance(pSS->m_pStateController, frame->targetState,
            (u16 *)&frame->enterCount, (u16 *)&frame->exitCount);
    case 1:
        if (frame->enterCount != 0) {
            frame->enterTable = SF.Alloc((u32)(u16)frame->enterCount * sizeof(const STATECONTROLLER *));
            if (frame->enterTable == NULL) {
                frame->header.m_lFunctionIndex = 1;
                return 0.0f;
            }
            {
                u16 maxSize = sizeof(LocalVarEntry);
                cur = frame->targetState;
                for (i = 0; i < frame->enterCount; i++) {
                    frame->enterTable[i] = cur;
                    if (cur->m_pEnter != NULL && maxSize < cur->m_pEnter->m_lInputSize) {
                        maxSize = cur->m_pEnter->m_lInputSize;
                    }
                    cur = cur->m_pParent;
                }
                frame->header.m_lNextVariablesSize = maxSize;
            }
            frame->previousState = pSS->m_pStateController;
        case 2:
            if (frame->header.m_pNextVariables != NULL) {
                SF.Free(frame->header.m_pNextVariables);
            }
            frame->header.m_pNextVariables = SF.Alloc(frame->header.m_lNextVariablesSize);
            if (frame->header.m_pNextVariables == NULL) {
                frame->header.m_lFunctionIndex = 2;
                return 0.0f;
            }
        }
    case 3:
        if (frame->targetState == NULL) {
            return SC_TERMINATE;
        }
    case 4:
retry_exit:
        if ((u16)frame->exitCount != 0) {
            const STATECONTROLLER *cur = pSS->m_pStateController;
            const FUNCTIONCONTROLLER *destroy = cur->m_pDestroy;
            if (destroy == NULL) {
                pSS->m_pStateController = cur->m_pParent;
                frame->exitCount--;
                goto retry_exit;
            }
            if (frame->header.m_pNextVariables == NULL) {
                frame->header.m_lNextVariablesSize = destroy->m_lInputSize;
                frame->header.m_pNextVariables = SF.Alloc(frame->header.m_lNextVariablesSize);
                if (frame->header.m_pNextVariables == NULL) {
                    frame->header.m_lFunctionIndex = 4;
                    return 0.0f;
                }
            } else {
                u16 req = destroy->m_lInputSize;
                if (frame->header.m_lNextVariablesSize < req) {
                    __ob_rt_copy_async(pSS, &frame->header.m_lNextVariablesSize, req);
                }
            }
            __ob_rt_call(pSS, &frame->header, 5, pSS->m_pStateController->m_pDestroy);
            return SC_CONTINUE;
        }
        pSS->m_pPreviousStateController = frame->previousState;
        pSS->m_pNextStateController = NULL;
    case 11:
retry_enter:
        if ((u16)frame->enterCount != 0) {
            {
                u16 idx = --frame->enterCount;
                cur = frame->enterTable[idx];
                pSS->m_pStateController = cur;
                if (cur->m_pEnter != NULL) {
                    __ob_rt_call(pSS, &frame->header, 11, cur->m_pEnter);
                    return SC_CONTINUE;
                }
            }
            goto retry_enter;
        }
        frame->header.m_lFunctionIndex = SC_EXIT;
    default:
finish:
        if (frame->enterTable != NULL) {
            SF.Free(frame->enterTable);
        }
        frame->enterTable = NULL;
        SF.Free(frame->header.m_pNextVariables);
        {
            const STATECONTROLLER *target = frame->targetState;
            const STATECONTROLLER *rootState;
            pSS->m_pStateController = target;
            rootState = pSS->m_pCreator->m_pStateController;
            frame->header.m_pNextVariables = NULL;
            if (target->m_lScriptLevel >= rootState->m_lScriptLevel) {
                pSS->m_pFunctionsVirtualTable = target->m_pFunctionsVirtualTable;
            } else {
                pSS->m_pFunctionsVirtualTable = rootState->m_pFunctionsVirtualTable;
            }
        }
        pSS->m_pVariables = pSS->m_pVariables->m_pPrevVariables;
        pSS->m_pVariables->m_pNextVariables = NULL;
        SF.Free(frame);
        if (pSS->m_pVariables->m_pFunctionController != &__ob_rt_transition) {
            pSS->m_pVariables->m_pFunctionController = NULL;
            pSS->m_Flags &= (u16)~TransitionDoneClearMask;
        }
        return SC_CONTINUE;
    case 5: {
        AsyncCall_Struct *async;
        const STATECONTROLLER *parent = pSS->m_pStateController->m_pParent;
        frame->exitCount--;
        pSS->m_pStateController = parent;
        for (async = pSS->m_pAsyncCall; async != NULL; async = async->m_pNext) {
            if (async->m_pLVE->m_pFunctionController == &__ob_rt_change_state) {
                pSS->m_pPreviousStateController = frame->previousState;
                pSS->m_pNextStateController = NULL;
                goto finish;
            }
        }
        goto retry_exit;
    }
    }
}

void __ob_rt_state_distance(const STATECONTROLLER *pFrom, const STATECONTROLLER *pTo, unsigned short *pUp, unsigned short *pDown) {
    int fromLevel = pFrom ? pFrom->m_lLevel : 0;
    int toLevel = pTo->m_lLevel;
    *pUp = 0;
    *pDown = 0;
    while (toLevel != fromLevel) {
        if (fromLevel < toLevel) {
            toLevel -= 1;
            pTo = pTo->m_pParent;
            *pUp += 1;
        } else {
            fromLevel -= 1;
            pFrom = pFrom->m_pParent;
            *pDown += 1;
        }
    }
    while (fromLevel >= 2 && pTo != pFrom) {
        fromLevel -= 1;
        pTo = pTo->m_pParent;
        pFrom = pFrom->m_pParent;
        *pUp += 1;
        *pDown += 1;
    }
    if (*pUp == 0 && *pDown == 0) {
        ++*pUp;
        ++*pDown;
    }
}

LocalVarEntry *__ob_rt_frame(ScriptState *pSS) {
    if (sc_uses_async_frame(pSS)) {
        return pSS->m_pAsyncCall->m_pLVE;
    }
    return pSS->m_pVariables;
}

float __ob_rt_alien_call(ScriptState *pSS, REF rAlien, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    if (pSS->m_Flags & SC_IN_MESSAGE) {
        return SC_CONTINUE;
    }
    if (pSS->m_pAlienCall != NULL) {
        return SC_CONTINUE;
    }
    pFrame->m_lFunctionIndex = (u16)lResume;
    ScriptState *target = SF.GetAlienScriptState(rAlien);
    if (target == NULL) {
        return SC_TERMINATE;
    }
    ScriptState *alien = SF.Alloc(sizeof(*alien));
    if (alien == NULL) {
        --pFrame->m_lFunctionIndex;
        return 0.0f;
    }

    LocalVarEntry *callee = pFrame->m_pNextVariables;
    callee->m_lExitFunctionIndex = SC_EXIT;
    callee->m_lFunctionIndex = 0;
    callee->m_pPrevVariables = NULL;
    u16 localSize = pFunction->m_lDataSize;
    callee->m_pFunctionController = pFunction;
    SF.Memset((s8 *)callee + pFunction->m_lInputSize - localSize, 0, localSize);

    typedef union {
        u16 raw;
        struct {
            u16 : 1;
            u16 runningAsync : 1;
            u16 : 14;
        } bits;
    } CallFlags;
    CallFlags incoming = { pSS->m_Flags };
    alien->m_pStateController = NULL;
    alien->m_pCreator = target->m_pCreator;
    u32 alienFlags = incoming.raw;
    alienFlags &= ~(SC_RUNNING_ASYNC | SC_ALIEN_RETURN_TO_ASYNC);
    if (incoming.bits.runningAsync) {
        alienFlags |= SC_ALIEN_RETURN_TO_ASYNC;
    }
    alien->m_pStateVariables = NULL;
    alien->m_msgWaitForEvent = 0;
    pSS->m_pAlienCall = alien;
    alien->m_Flags = alienFlags;

    alien->m_pScriptVariables = target->m_pScriptVariables;
    pSS->m_Flags |= SC_WAITING_ON_ALIEN_CALL;
    alien->m_pVariables = pFrame->m_pNextVariables;
    alien->m_rThis = target->m_rThis;
    alien->m_pFunctionsVirtualTable = target->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    alien->m_Flags |= SC_WAITING_ON_ALIEN_CALL;
    pFrame->m_pNextVariables = NULL;
    if (SF.CheckTimeout()) {
        return 0.0f;
    }
    return SC_CONTINUE;
}

void __ob_rt_call_any(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    if (!(pSS->m_Flags & SC_IN_MESSAGE)) {
        __ob_rt_call(pSS, pFrame, lResume, pFunction);
        return;
    }
    __ob_rt_queue_call(pSS, pFrame, lResume, pFunction);
}

void __ob_rt_call(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    LocalVarEntry *topFrame;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    u16 dataSize;

    if (pSS->m_Flags & SC_IN_MESSAGE) {
        topFrame = pSS->m_pVariables;
        if (!(topFrame->m_lFunctionIndex & SC_FRAME_IN_MESSAGE)) {
            topFrame->m_lFunctionIndex = (u16)lResume;
        }
        next2 = pFrame->m_pNextVariables;
        if (next2 != NULL) {
            pFrame = next2;
        }
        pFrame->m_pNextVariables = NULL;
        pFrame->m_pPrevVariables = NULL;
        pFrame->m_pFunctionController = pFunction;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
        pFrame->m_lFunctionIndex = 0;
        pSS->m_pVariables = pFrame;
        SF.RunNoBreak(pSS);
        pSS->m_pVariables = topFrame;
    } else {
        pFrame->m_lFunctionIndex = (u16)lResume;
        pFrame->m_pNextVariables->m_pNextVariables = NULL;
        next = pFrame->m_pNextVariables;
        next->m_lExitFunctionIndex = SC_EXIT;
        next->m_lFunctionIndex = 0;
        next->m_pPrevVariables = pFrame;
        next->m_pFunctionController = pFunction;
        if (pSS->m_Flags & SC_RUNNING_ASYNC) {
            pSS->m_pAsyncCall->m_pLVE = next;
        } else {
            pSS->m_pVariables = next;
        }
        s8 *frameEnd = (s8 *)pFrame->m_pNextVariables;
        frameEnd += pFunction->m_lInputSize;
        dataSize = pFunction->m_lDataSize;
        SF.Memset(frameEnd - dataSize, 0, dataSize);
    }
}

void __ob_rt_queue_call(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    enum { MAX_PENDING_CALLS = 16 };
    s32 queued = 0;
    AsyncCall_Struct *call = pSS->m_pAsyncCall;
    if (pFunction == &__ob_rt_change_state) {
        for (; call != NULL; ++queued) {
            const FUNCTIONCONTROLLER *controller = call->m_pLVE->m_pFunctionController;
            AsyncCall_Struct *next = call->m_pNext;
            if (controller == &__ob_rt_change_state) {
                return;
            }
            call = next;
        }
    }
    if (queued > MAX_PENDING_CALLS || pFunction == NULL) {
        return;
    }

    pFrame->m_lFunctionIndex = (u16)lResume;
    call = SF.AllocNM(sizeof(*call));
    if (call == NULL) {
        return;
    }
    LocalVarEntry *destination = SF.AllocNM(pFunction->m_lInputSize);
    call->m_pLVE = destination;
    if (destination == NULL) {
        SF.FreeNM(call);
        return;
    }
    LocalVarEntry *nextFrame = pFrame->m_pNextVariables;
    if (nextFrame != NULL) {
        pFrame = nextFrame;
    }
    SF.Memcpy(destination, pFrame, pFunction->m_lInputSize - pFunction->m_lDataSize);
    s8 *frameEnd = (s8 *)call->m_pLVE;
    frameEnd += pFunction->m_lInputSize;
    u16 localSize = pFunction->m_lDataSize;
    SF.Memset(frameEnd - localSize, 0, localSize);

    LocalVarEntry *callee = call->m_pLVE;
    callee->m_pNextVariables = NULL;
    AsyncCall_Struct *first = pSS->m_pAsyncCall;
    callee->m_lFunctionIndex = 0;
    callee->m_pFunctionController = pFunction;
    call->m_pLVE->m_pPrevVariables = NULL;
    if (first != NULL) {
        if (pFunction == &__ob_rt_change_state) {
            call->m_pNext = first;
            pSS->m_pAsyncCall = call;
        } else {
            pSS->m_pAsyncCallLast->m_pNext = call;
            pSS->m_pAsyncCallLast = call;
        }
    } else {
        pSS->m_pAsyncCall = call;
        pSS->m_pAsyncCallLast = call;
    }
}

void __ob_rt_call_state(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    enum {
        ASYNC_BLOCK_MASK = (SC_BLOCKS_ASYNC | SC_IN_MESSAGE) << 16,
        ASYNC_BLOCKED = SC_BLOCKS_ASYNC << 16,
        ALIEN_MESSAGE_MASK = (SC_WAITING_ON_ALIEN_CALL | SC_IN_MESSAGE) << 16,
        ALIEN_WAITING = SC_WAITING_ON_ALIEN_CALL << 16
    };
    typedef union {
        u16 raw;
        s16 index;
    } ExitIndex;
    u16 flags = pSS->m_Flags;

    if (((flags & SC_MESSAGE_CUE) && (sc_scheduler_word(pSS) & ASYNC_BLOCK_MASK) != ASYNC_BLOCKED) ||
        (sc_scheduler_word(pSS) & ALIEN_MESSAGE_MASK) == ALIEN_WAITING) {
        pFrame->m_lFunctionIndex = (u16)lResume;
        return;
    }

    LocalVarEntry *next;
    if (flags & SC_IN_MESSAGE) {
        next = pFrame->m_pNextVariables;
        next = next != NULL ? next : pFrame;
    } else {
        next = pFrame->m_pNextVariables;
    }
    u16 newFlags = flags | SC_MESSAGE_CUE | SC_FORCE_TIMEOUT;
    ScriptStateTransitionFrame *transition = (ScriptStateTransitionFrame *)next;
    transition->enterStates = NULL;
    transition->previousState = NULL;
    pSS->m_Flags = newFlags;
    if (newFlags & (SC_IN_MESSAGE | SC_RUNNING_ASYNC)) {
        __ob_rt_queue_call(pSS, pFrame, lResume, pFunction);
        while ((pSS = pSS->m_pAlienCall) != NULL) {
            LocalVarEntry *pending = pSS->m_pVariables;
            for (;;) {
                if (pending == NULL) {
                    break;
                }
                ExitIndex exit = { pending->m_lExitFunctionIndex };
                if (pending->m_lFunctionIndex < (u16)exit.index) {
                    pending->m_lFunctionIndex = exit.raw;
                }
                pending = pending->m_pPrevVariables;
            }
        }
        return;
    }
    __ob_rt_call(pSS, pFrame, lResume, pFunction);
}

int __ob_rt_check_timeout(ScriptState *pSS, unsigned int lResume) {
    int timedOut = SF.CheckTimeout() || (pSS->m_Flags & SC_FORCE_TIMEOUT);
    if (timedOut) {
        if (sc_can_resume_async(pSS)) {
            pSS->m_pAsyncCall->m_pLVE->m_lFunctionIndex = (u16)lResume;
        } else {
            pSS->m_pVariables->m_lFunctionIndex = (u16)lResume;
        }
    }
    return timedOut;
}

f32 M08_ReturnFoodItemToStock(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_ReturnFoodItemToStock_Frame *frame;
    const volatile M08_ReturnFoodItemToStock_Frame *vframe;
    M08_Foodcyclecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_ReturnFoodItemToStock_Frame *)pFrame;
    vframe = (const volatile M08_ReturnFoodItemToStock_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ScriptImports.Zlist__Add(pScriptVariables->objectList, vframe->item);
        ScriptImports.Item__Setowner(0, vframe->item);
        ScriptImports.Item__Resetedibleitem(vframe->item, &frame->rebirthPosition);
        ScriptImports.Item__Hideitem(vframe->item);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 M08_GetBurgerInElevatorSlot(ScriptState *pSS) {
    struct FoodElevatorVars {
        s32 flags;
        REF slot1;
        u8 pad_08[4];
        REF container1;
        REF slot2;
        u8 pad_14[4];
        REF container2;
    };
    struct ElevatorBurgerFrame {
        LocalVarEntry header;
        REF result;
        REF slot;
        REF burger;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct FoodElevatorVars) == 0x1C ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct ElevatorBurgerFrame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct FoodElevatorVars *vars = (const struct FoodElevatorVars *)pSS->m_pScriptVariables;
    const volatile struct FoodElevatorVars *vvars = (const volatile struct FoodElevatorVars *)pSS->m_pScriptVariables;
    M08_GetBurgerInElevatorSlot_Frame *frame = (M08_GetBurgerInElevatorSlot_Frame *)pFrame;
    volatile M08_GetBurgerInElevatorSlot_Frame *vframe = (volatile M08_GetBurgerInElevatorSlot_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        u16 flags;
        frame->burger = 0;
        flags = pSS->m_Flags | SC_KEEP_RUNNING;
        ((volatile ScriptState *)pSS)->m_Flags = flags;
        if (vframe->slot == vvars->slot1 && vars->container1 != 0) {
            frame->burger = ScriptImports.Item__Getitemincontainer(vars->container1, "Food_Burger_01");
        } else if (vframe->slot == vars->slot2 && vars->container2 != 0) {
            frame->burger = ScriptImports.Item__Getitemincontainer(vars->container2, "Food_Burger_01");
        }
        frame->result = vframe->burger;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M08_GetElevatorContainer(ScriptState *pSS) {
    struct FoodElevatorVars {
        s32 flags;
        REF slot1;
        u8 pad_08[4];
        REF container1;
        REF slot2;
        u8 pad_14[4];
        REF container2;
    };
    struct ElevatorContainerFrame {
        LocalVarEntry header;
        REF result;
        REF slot;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct FoodElevatorVars) == 0x1C ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct ElevatorContainerFrame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct FoodElevatorVars *vars = (const struct FoodElevatorVars *)pSS->m_pScriptVariables;
    M08_GetElevatorContainer_Frame *frame = (M08_GetElevatorContainer_Frame *)pFrame;
    volatile M08_GetElevatorContainer_Frame *vframe = (volatile M08_GetElevatorContainer_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        REF slot1;
        REF slot2;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        slot1 = vars->slot1;
        if (vframe->slot == slot1) {
            frame->result = vars->container1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            break;
        }
        slot2 = vars->slot2;
        if (vframe->slot == slot2) {
            frame->result = vars->container2;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            break;
        }
        frame->result = 0;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M08_SetTrackedItem(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M08_SetTrackedItem_Frame *vframe;
    M08_Foodcyclecontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M08_SetTrackedItem_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->trackedItem = vframe->trackedItem;
        pSS->m_Flags = (pSS->m_Flags | SC_KEEP_RUNNING) & ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 M08_EmptyCriticalStub(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags = (pSS->m_Flags | SC_KEEP_RUNNING) & ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 M08_TakeItemFromElevator(ScriptState *pSS) {
    typedef struct {
        u8 beforeFirstPoint[SC_MEMBER_OFFSET(M08_Foodcyclecontroller_Variables, firstPickupKey)];
        REF firstPoint;
        u8 beforeFirstContainer[SC_MEMBER_OFFSET(M08_Foodcyclecontroller_Variables, firstItem) - SC_MEMBER_END(M08_Foodcyclecontroller_Variables, firstPickupKey)];
        REF firstContainer;
        REF secondPoint;
        u8 beforeSecondContainer[SC_MEMBER_OFFSET(M08_Foodcyclecontroller_Variables, secondItem) - SC_MEMBER_END(M08_Foodcyclecontroller_Variables, secondPickupKey)];
        REF secondContainer;
    } ServingVariables;
    typedef struct {
        LocalVarEntry header;
        REF result;
        volatile REF servingPoint;
        volatile REF firstItem;
        volatile REF secondItem;
        volatile REF selectedItem;
    } ServingFrame;
    typedef struct {
        LocalVarEntry header;
        volatile REF result;
        volatile REF servingPoint;
        REF foundItem;
    } LookupArguments;
    typedef char check_serving_layout[(sizeof(void *) != 4 ||
                                          (sizeof(ServingFrame) == 0x28 && sizeof(LookupArguments) == 0x20 &&
                                              SC_MEMBER_OFFSET(ServingVariables, secondContainer) == 0x18))
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ServingFrame *frame = (ServingFrame *)pFrame;
    const ServingVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(LookupArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LookupArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->selectedItem = 0;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (frame->servingPoint == variables->firstPoint) {
            ((LookupArguments *)pFrame->m_pNextVariables)->servingPoint = frame->servingPoint;
            __ob_rt_call(pSS, pFrame, 2, &M08_GetBurgerInElevatorSlot_fc);
            return SC_CONTINUE;
        } else if (frame->servingPoint == variables->secondPoint) {
            ((LookupArguments *)pFrame->m_pNextVariables)->servingPoint = frame->servingPoint;
            __ob_rt_call(pSS, pFrame, 3, &M08_GetBurgerInElevatorSlot_fc);
            return SC_CONTINUE;
        }
        goto finished;
    case 2:
        frame->firstItem = ((const LookupArguments *)pFrame->m_pNextVariables)->result;
        frame->selectedItem = frame->firstItem;
        if (frame->selectedItem != 0) {
            ScriptImports.Item__Removeitemfromcontainer(frame->selectedItem, variables->firstContainer);
        }
        goto finished;
    case 3:
        frame->secondItem = ((const LookupArguments *)pFrame->m_pNextVariables)->result;
        frame->selectedItem = frame->secondItem;
        if (frame->selectedItem != 0) {
            ScriptImports.Item__Removeitemfromcontainer(frame->selectedItem, variables->secondContainer);
        }
finished:
        frame->result = frame->selectedItem;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_EnableElevatorPickup(ScriptState *pSS) {
    struct FoodElevatorVars {
        ScriptFlagWord flags;
        REF slot1;
        u8 pad_08[4];
        REF container1;
        REF slot2;
        u8 pad_14[4];
        REF container2;
    };
    struct ElevatorLockFrame {
        LocalVarEntry header;
        s8 result;
        u8 pad_15[3];
        REF slot;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct FoodElevatorVars) == 0x1C ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct ElevatorLockFrame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct FoodElevatorVars *vars = (struct FoodElevatorVars *)pSS->m_pScriptVariables;
    M08_EnableElevatorPickup_Frame *frame = (M08_EnableElevatorPickup_Frame *)pFrame;
    volatile M08_EnableElevatorPickup_Frame *vframe = (volatile M08_EnableElevatorPickup_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->slot == vars->slot1 && vars->flags.bits.b0 && vars->container1 != 0) {
            vars->flags.bits.b0 = 0;
            ScriptImports.Item__Enablepickup(vars->container1, 0);
            frame->result = 1;
            break;
        }
        if (vframe->slot == vars->slot2 && vars->flags.bits.b1 && vars->container2 != 0) {
            vars->flags.bits.b1 = 0;
            ScriptImports.Item__Enablepickup(vars->container2, 0);
            frame->result = 1;
            break;
        }
        frame->result = 0;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M08_NoOpStub2(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void __ob_rt_free_async(ScriptState *pSS, AsyncCall_Struct *pCall) {
    AsyncCall_Struct *firstAsyncCall;
    AsyncCall_Struct *previousCall;

    firstAsyncCall = pSS->m_pAsyncCall;
    if (firstAsyncCall == pCall) {
        pSS->m_pAsyncCall = pCall->m_pNext;
    } else {
        previousCall = firstAsyncCall;
        while (previousCall->m_pNext != pCall) {
            previousCall = previousCall->m_pNext;
        }
        previousCall->m_pNext = pCall->m_pNext;
    }
    if (pSS->m_pAsyncCallLast == pCall) {
        pSS->m_pAsyncCall = pCall->m_pNext;
    }
    SF.Free(pCall->m_pLVE);
    SF.Free(pCall);
}

void *__ob_rt_copy_async(ScriptState *pSS, void *pData, unsigned int lSize) {
    LocalVarEntry *previous;
    LocalVarEntry *copy;
    u32 copySize;
    void *result;

    copySize = lSize & 0xFFFF;
    copy = SF.Alloc(copySize);
    result = NULL;
    if (copy != NULL) {
        previous = pSS->m_pVariables->m_pNextVariables;
        if ((*(s32 *)&pSS->m_msgWaitForEvent & 0xA0000) == 0x20000) {
            ZDebugBreak();
        }
        if (previous != NULL) {
            SF.Memcpy(copy, previous, (u32) * (u16 *)pData);
            SF.Free(previous);
        }
        result = (void *)1;
        *(u16 *)pData = (u16)copySize;
        pSS->m_pVariables->m_pNextVariables = copy;
    }
    return result;
}

f32 TerminateState_run(ScriptState *pSS) {
    return SC_TERMINATE;
}

extern const SCRIPTCREATOR __ob_script_Alllevels_Armed;
extern const SCRIPTCREATOR __ob_script_Alllevels_Basefunc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Civilian;
extern const SCRIPTCREATOR __ob_script_Alllevels_Guard;
extern const SCRIPTCREATOR __ob_script_Alllevels_Human;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const SCRIPTCREATOR __ob_script_Alllevels_Perceptionconverter;
extern const SCRIPTCREATOR __ob_script_Alllevels_Radiocontroller;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Consumeobject;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Liedown;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Lightswitch;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Lookaround;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Piss;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playanim;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playoneliner;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playubanim;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Sitdown;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Smoking;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Talk;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Wait;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Waypointnotify;
extern const SCRIPTCREATOR __ob_script_Alllevels_Vehicles_Car;
extern const SCRIPTCREATOR __ob_script_M08_Basewaiter;
extern const SCRIPTCREATOR __ob_script_M08_Boatboss;
extern const SCRIPTCREATOR __ob_script_M08_Bosshallwaiter;
extern const SCRIPTCREATOR __ob_script_M08_Bosswaiter;
extern const SCRIPTCREATOR __ob_script_M08_Buffetwaitergator;
extern const SCRIPTCREATOR __ob_script_M08_Cakechef;
extern const SCRIPTCREATOR __ob_script_M08_Captain;
extern const SCRIPTCREATOR __ob_script_M08_Champagnetourist;
extern const SCRIPTCREATOR __ob_script_M08_Chef;
extern const SCRIPTCREATOR __ob_script_M08_Drunktourist;
extern const SCRIPTCREATOR __ob_script_M08_Eatingtourist;
extern const SCRIPTCREATOR __ob_script_M08_Engineguy;
extern const SCRIPTCREATOR __ob_script_M08_Foodcyclecontroller;
extern const SCRIPTCREATOR __ob_script_M08_Foodelevatorguy;
extern const SCRIPTCREATOR __ob_script_M08_Keyguard;
extern const SCRIPTCREATOR __ob_script_M08_M08_Buffetwaiter;
extern const SCRIPTCREATOR __ob_script_M08_M08_Gangmember;
extern const SCRIPTCREATOR __ob_script_M08_M08_Gangmemberfrisk;
extern const SCRIPTCREATOR __ob_script_M08_M08_Kissingguard;
extern const SCRIPTCREATOR __ob_script_M08_M08_Kissingguest;
extern const SCRIPTCREATOR __ob_script_M08_M08_Levelcontrol;
extern const SCRIPTCREATOR __ob_script_M08_M08_Pianoplayer;
extern const SCRIPTCREATOR __ob_script_M08_M08_Pokerplayer;
extern const SCRIPTCREATOR __ob_script_M08_M08_Socializingtouristlistscript;
extern const SCRIPTCREATOR __ob_script_M08_M08_Useable_Drunkatdoor;
extern const SCRIPTCREATOR __ob_script_M08_M08_Useable_Randomtalk;
extern const SCRIPTCREATOR __ob_script_M08_M08_Vipwaiteratdoor;
extern const SCRIPTCREATOR __ob_script_M08_Pokerguy;
extern const SCRIPTCREATOR __ob_script_M08_Shovelguy;
extern const SCRIPTCREATOR __ob_script_M08_Socializingtourist;
extern const SCRIPTCREATOR __ob_script_M08_Socializingtouriststartup;
extern const SCRIPTCREATOR __ob_script_M08_Waitforcheckinside;

const struct {
    u32 reserved;
    const SCRIPTCREATOR *const creators[56];
} __ob_scene_creators = {
    0x3B4U,
    {
        &__ob_script_Alllevels_Useable_Useable_Consumeobject,
        &__ob_script_Alllevels_Useable_Useable_Liedown,
        &__ob_script_Alllevels_Useable_Useable_Lightswitch,
        &__ob_script_Alllevels_Useable_Useable_Lookaround,
        &__ob_script_Alllevels_Useable_Useable_Object,
        &__ob_script_Alllevels_Useable_Useable_Piss,
        &__ob_script_Alllevels_Useable_Useable_Playanim,
        &__ob_script_Alllevels_Useable_Useable_Playoneliner,
        &__ob_script_Alllevels_Useable_Useable_Playubanim,
        &__ob_script_Alllevels_Useable_Useable_Sitdown,
        &__ob_script_Alllevels_Useable_Useable_Smoking,
        &__ob_script_Alllevels_Useable_Useable_Talk,
        &__ob_script_Alllevels_Useable_Useable_Wait,
        &__ob_script_Alllevels_Useable_Useable_Waypointnotify,
        &__ob_script_Alllevels_Radiocontroller,
        &__ob_script_M08_Foodcyclecontroller,
        &__ob_script_M08_Keyguard,
        &__ob_script_M08_Boatboss,
        &__ob_script_M08_Captain,
        &__ob_script_M08_Waitforcheckinside,
        &__ob_script_M08_M08_Kissingguard,
        &__ob_script_M08_M08_Kissingguest,
        &__ob_script_M08_Bosswaiter,
        &__ob_script_M08_Bosshallwaiter,
        &__ob_script_M08_Pokerguy,
        &__ob_script_M08_Engineguy,
        &__ob_script_M08_Foodelevatorguy,
        &__ob_script_M08_Eatingtourist,
        &__ob_script_M08_Buffetwaitergator,
        &__ob_script_M08_Champagnetourist,
        &__ob_script_M08_Drunktourist,
        &__ob_script_M08_Shovelguy,
        &__ob_script_M08_Chef,
        &__ob_script_M08_Cakechef,
        &__ob_script_M08_Socializingtourist,
        &__ob_script_M08_Socializingtouriststartup,
        &__ob_script_M08_M08_Levelcontrol,
        &__ob_script_M08_Basewaiter,
        &__ob_script_M08_M08_Vipwaiteratdoor,
        &__ob_script_M08_M08_Pokerplayer,
        &__ob_script_M08_M08_Pianoplayer,
        &__ob_script_M08_M08_Buffetwaiter,
        &__ob_script_M08_M08_Gangmember,
        &__ob_script_M08_M08_Useable_Randomtalk,
        &__ob_script_M08_M08_Useable_Drunkatdoor,
        &__ob_script_M08_M08_Socializingtouristlistscript,
        &__ob_script_M08_M08_Gangmemberfrisk,
        &__ob_script_Alllevels_Levelcontrol,
        &__ob_script_Alllevels_Perceptionconverter,
        &__ob_script_Alllevels_Basefunc,
        &__ob_script_Alllevels_Vehicles_Car,
        &__ob_script_Alllevels_Human,
        &__ob_script_Alllevels_Civilian,
        &__ob_script_Alllevels_Armed,
        &__ob_script_Alllevels_Guard,
        0,
    }
};

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
anim Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain;
anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
anim Alllevels_Human_savedAnim_Eat_Drink_UB_Stand_Drink;
anim Alllevels_Human_savedAnim_Eat_Drink_UB_Stand_Eat;
anim Alllevels_Human_savedAnim__Special_BarAmbient;
anim Alllevels_Human_savedAnim__Special_BarGetUp;
anim Alllevels_Human_savedAnim_Movement_Run_Barrelroll;
anim Alllevels_Human_savedAnim__Special_BarSitDown;
anim Alllevels_Human_savedAnim_Cover_Blindfire_Rifle_Right;
anim Alllevels_Human_savedAnim_UpperBody_Cough;
anim Alllevels_Human_savedAnim_Cover_Cover_Walk_Left;
anim Alllevels_Human_savedAnim_Sit_GetUpFront;
anim Alllevels_Human_savedAnim_Sit_GetUpFrontFast;
anim Alllevels_Human_savedAnim_Sit_GetUpLeft;
anim Alllevels_Human_savedAnim_Sit_GetUpLeftFast;
anim Alllevels_Human_savedAnim_Sit_SitDownFront;
anim Alllevels_Human_savedAnim_Sit_SitDownLeft;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
anim Alllevels_Human_savedAnim_AI_Deny_Access_01;
anim Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
anim Alllevels_Human_savedAnim_AI_Deny_Access_02;
anim Alllevels_Human_savedAnim_AI_Deny_Access_03;
anim Alllevels_Human_savedAnim_AI_Deny_Access_04;
anim Alllevels_Human_savedAnim_Ambient_02_Spot_Body_Kneel;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_01;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared;
anim Alllevels_Human_savedAnim_FriskSearch_Search;
anim Alllevels_Human_savedAnim_FriskSearch_SearchOKShort;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back_Fast;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach_Fast;
anim Alllevels_Human_savedAnim_UpperBody_Grumble;
anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
anim Alllevels_Human_savedAnim_UpperBody_Headset;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
anim Alllevels_Human_savedAnim_AI_JumpBack;
anim Alllevels_Human_savedAnim_Turn_Left_135;
anim Alllevels_Human_savedAnim_Turn_Left_135_Quick;
anim Alllevels_Human_savedAnim_Turn_Left_180;
anim Alllevels_Human_savedAnim_Turn_Left_180_Quick;
anim Alllevels_Human_savedAnim_Turn_Left_45;
anim Alllevels_Human_savedAnim_Turn_Left_90;
anim Alllevels_Human_savedAnim_Turn_Left_90_Quick;
anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
anim Alllevels_Human_savedAnim_UpperBody_LookWatch;
anim Alllevels_Human_savedAnim_Sit_SitPushChair;
anim Alllevels_Human_savedAnim_Sit_SitPullChair;
anim Alllevels_Human_savedAnim_Die_Near_Death_Ambient_01;
anim Alllevels_Human_savedAnim_Die_Near_Death_Ambient_02;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_01_2;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_02;
anim Alllevels_Human_savedAnim_Hero_Generic_PushButtonLeft;
anim Alllevels_Human_savedAnim_AI_Point_Direction;
anim Alllevels_Human_savedAnim_Weapon_PullGun_Left;
anim Alllevels_Human_savedAnim_Movement_Ambient_ChangeClothes;
anim Alllevels_Human_savedAnim_Weapon_PutGun_Left;
anim Alllevels_Human_savedAnim_PickPut_Put_Suitcase_On_Ground;
anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun_02;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun_Kneel;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseRifle;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseRifle_Kneel;
anim Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Lean;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Start;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Stop;
anim Alllevels_Human_savedAnim_Sit_SitSedated;
anim Alllevels_Human_savedAnim_Sit_SitSedated_Fall;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_GetUp;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_LieDown;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_StandUp;
anim Alllevels_Human_savedAnim_UpperBody_Yawn;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
anim Alllevels_Human_savedAnim_Patrol_UB_Stand_Guard;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Sedated;
anim Alllevels_Human_savedAnim_Ambient_02_Startle;
anim Alllevels_Human_savedAnim_AI_Surrender;
anim Alllevels_Human_savedAnim_AI_Surrender_Crouch;
anim Alllevels_Human_savedAnim_UpperBody_Sedated;
anim Alllevels_Human_savedAnim_Hit_UB_Hit_Torso;
anim Alllevels_Human_savedAnim_Ambient_02_UB_Greeting_02;
anim Alllevels_Human_savedAnim_Movement_Walk_Backwards;
anim Alllevels_Human_savedAnim_Movement_Walk_Left;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_01;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_02;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_04;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_01;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_02;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_04;
u8 Alllevels_Basefunc_savedCoverListLookupPending;
u32 Alllevels_Basefunc_savedDamageAnesthetic;
u32 Alllevels_Basefunc_savedDamageAphrodisiac;
u32 Alllevels_Basefunc_savedDamageCloseCombat;
u32 Alllevels_Basefunc_savedDamageCutThroat;
u32 Alllevels_Basefunc_savedDamageExplosive;
u32 Alllevels_Basefunc_savedDamagePoison;
u32 Alllevels_Basefunc_savedDamageStrangleInElevator;
u32 Alllevels_Basefunc_savedDamageStrangulate;
u32 Alllevels_Basefunc_savedDamageUnarmed;
eEventCameraPosition Alllevels_Basefunc_savedEventCameraPosition;
eEventCameraType Alllevels_Basefunc_savedEventCameraType;
f32 Alllevels_Basefunc_savedEventCameraDuration;
s32 Alllevels_Basefunc_savedEventCameraBoneAnimation;
s32 Alllevels_Basefunc_savedEventCameraPriority;
REF Alllevels_Basefunc_savedEventCameraOwner;
REF Alllevels_Basefunc_savedEventCameraLookAt;
REF Alllevels_Basefunc_savedEventCameraSubject;
f32 Alllevels_Basefunc_savedLastNearDeathTime;
REF Alllevels_Basefunc_savedCoverList;
f32 Alllevels_Civilian_savedStatic3;
REF Alllevels_Guard_savedTrespassResponder;
u8 Alllevels_Guard_savedReverseStorageDirection;
s32 Alllevels_Guard_savedStorageApproachCount;
f32 Alllevels_Guard_savedLastTrespassCheckTime;
REF Alllevels_Guard_savedBodyToBag;
u8 Alllevels_Human_savedBurstShotLimit;
u8 Alllevels_Human_savedBackupRequested;
f32 Alllevels_Human_savedNextRadioChatterTime;
f32 Alllevels_Human_savedLastRelaxedIdleTime;
f32 Alllevels_Human_savedLastBackupResponseTime;
f32 Alllevels_Perceptionconverter_savedStatic10;
u32 Alllevels_Perceptionconverter_savedDifficultyLevel;
REF Alllevels_Perceptionconverter_savedHitman;
f32 Alllevels_Perceptionconverter_savedStatic11;
anim Alllevels_Useable_Useable_Piss_savedAnim_Piss_Start;
anim Alllevels_Useable_Useable_Piss_savedAnim_Piss_Stop;
anim Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PullGun_Left;
anim Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PutGun_Left;
anim Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PullGun_Left;
anim Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PutGun_Left;
anim Alllevels_Useable_Useable_Smoking_savedAnim_Ambient_02_Smoking;
anim Alllevels_Useable_Useable_Smoking_savedAnim_Movement_Ambient_Stand_Relaxed;
anim M08_M08_Useable_Drunkatdoor_savedAnim_Special_TryDoor;
REF M08_Socializingtourist_savedTouristScripts[50];
s32 M08_Socializingtourist_savedSpotOwners[50];
u32 Alllevels_Civilian_savedLockpickingWarner;
u32 Alllevels_Civilian_savedPuzzlingSourceWalker;
u32 Alllevels_Civilian_savedTrespassWarner;
u32 Alllevels_Human_savedLeftFlankerCount;
u32 Alllevels_Human_savedRightFlankerCount;
u32 Alllevels_Human_savedElevatorAlertSender;
u8 Alllevels_Human_savedBodyReported;
u32 Alllevels_Human_savedItemRetriever;
u32 Alllevels_Human_savedWeaponPickupActor;
u32 Alllevels_Human_savedMissingClothesSuit;
u32 Alllevels_Human_savedStatic97;
u32 Alllevels_Human_savedStatic96;
u32 Alllevels_Human_savedStatic94;
u32 Alllevels_Human_savedStatic95;
u8 Alllevels_Perceptionconverter_savedDebugOutput;
u8 Alllevels_Perceptionconverter_savedStatic0;
u8 Alllevels_Perceptionconverter_savedStatic2;
u32 Alllevels_Perceptionconverter_savedHitmanActor;
u8 Alllevels_Perceptionconverter_savedDifficultyRead;
u32 Alllevels_Perceptionconverter_savedNotoriety;
anim Alllevels_Useable_Useable_Lookaround_savedAnim_UpperBody_HeadLook;
u32 M08_M08_Pokerplayer_savedChatLineIndex;
u8 M08_Socializingtourist_savedDebugOutput;
u32 M08_Socializingtourist_savedRegisteredTourists;
u32 M08_Socializingtourist_savedSocialAnimationTourist;
u32 M08_Socializingtourist_savedRegisteredSpots;
u8 M08_Socializingtourist_savedSocialAnimationActive;
u8 M08_Buffetwaitergator_savedStatic0[0x10] __attribute__((aligned(8)));
u8 M08_Buffetwaitergator_savedStatic1[0x4] __attribute__((aligned(4)));
sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings = { 0 };
ScriptBloodTrailStatus Alllevels_Perceptionconverter_savedBloodTrails[5] = { 0 };
#endif

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
anim Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain;
anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
anim Alllevels_Human_savedAnim_Eat_Drink_UB_Stand_Drink;
anim Alllevels_Human_savedAnim_Eat_Drink_UB_Stand_Eat;
anim Alllevels_Human_savedAnim__Special_BarAmbient;
anim Alllevels_Human_savedAnim__Special_BarGetUp;
anim Alllevels_Human_savedAnim_Movement_Run_Barrelroll;
anim Alllevels_Human_savedAnim__Special_BarSitDown;
anim Alllevels_Human_savedAnim_Cover_Blindfire_Rifle_Right;
anim Alllevels_Human_savedAnim_UpperBody_Cough;
anim Alllevels_Human_savedAnim_Cover_Cover_Walk_Left;
anim Alllevels_Human_savedAnim_Sit_GetUpFront;
anim Alllevels_Human_savedAnim_Sit_GetUpFrontFast;
anim Alllevels_Human_savedAnim_Sit_GetUpLeft;
anim Alllevels_Human_savedAnim_Sit_GetUpLeftFast;
anim Alllevels_Human_savedAnim_Sit_SitDownFront;
anim Alllevels_Human_savedAnim_Sit_SitDownLeft;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
anim Alllevels_Human_savedAnim_AI_Deny_Access_01;
anim Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
anim Alllevels_Human_savedAnim_AI_Deny_Access_02;
anim Alllevels_Human_savedAnim_AI_Deny_Access_03;
anim Alllevels_Human_savedAnim_AI_Deny_Access_04;
anim Alllevels_Human_savedAnim_Ambient_02_Spot_Body_Kneel;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_01;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared;
anim Alllevels_Human_savedAnim_FriskSearch_Search;
anim Alllevels_Human_savedAnim_FriskSearch_SearchOKShort;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back_Fast;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach_Fast;
anim Alllevels_Human_savedAnim_UpperBody_Grumble;
anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
anim Alllevels_Human_savedAnim_UpperBody_Headset;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
anim Alllevels_Human_savedAnim_AI_JumpBack;
anim Alllevels_Human_savedAnim_Turn_Left_135;
anim Alllevels_Human_savedAnim_Turn_Left_135_Quick;
anim Alllevels_Human_savedAnim_Turn_Left_180;
anim Alllevels_Human_savedAnim_Turn_Left_180_Quick;
anim Alllevels_Human_savedAnim_Turn_Left_45;
anim Alllevels_Human_savedAnim_Turn_Left_90;
anim Alllevels_Human_savedAnim_Turn_Left_90_Quick;
anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
anim Alllevels_Human_savedAnim_UpperBody_LookWatch;
anim Alllevels_Human_savedAnim_Sit_SitPushChair;
anim Alllevels_Human_savedAnim_Sit_SitPullChair;
anim Alllevels_Human_savedAnim_Die_Near_Death_Ambient_01;
anim Alllevels_Human_savedAnim_Die_Near_Death_Ambient_02;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_01_2;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_02;
anim Alllevels_Human_savedAnim_Hero_Generic_PushButtonLeft;
anim Alllevels_Human_savedAnim_AI_Point_Direction;
anim Alllevels_Human_savedAnim_Weapon_PullGun_Left;
anim Alllevels_Human_savedAnim_Movement_Ambient_ChangeClothes;
anim Alllevels_Human_savedAnim_Weapon_PutGun_Left;
anim Alllevels_Human_savedAnim_PickPut_Put_Suitcase_On_Ground;
anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun_02;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun_Kneel;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseRifle;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseRifle_Kneel;
anim Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Lean;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Start;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Stop;
anim Alllevels_Human_savedAnim_Sit_SitSedated;
anim Alllevels_Human_savedAnim_Sit_SitSedated_Fall;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_GetUp;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_LieDown;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_StandUp;
anim Alllevels_Human_savedAnim_UpperBody_Yawn;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
anim Alllevels_Human_savedAnim_Patrol_UB_Stand_Guard;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Sedated;
anim Alllevels_Human_savedAnim_Ambient_02_Startle;
anim Alllevels_Human_savedAnim_AI_Surrender;
anim Alllevels_Human_savedAnim_AI_Surrender_Crouch;
anim Alllevels_Human_savedAnim_UpperBody_Sedated;
anim Alllevels_Human_savedAnim_Hit_UB_Hit_Torso;
anim Alllevels_Human_savedAnim_Ambient_02_UB_Greeting_02;
anim Alllevels_Human_savedAnim_Movement_Walk_Backwards;
anim Alllevels_Human_savedAnim_Movement_Walk_Left;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_01;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_02;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_04;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_01;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_02;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_04;
#endif

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
eEventCameraPosition Alllevels_Basefunc_savedEventCameraPosition;
eEventCameraType Alllevels_Basefunc_savedEventCameraType;
f32 Alllevels_Basefunc_savedEventCameraDuration;
s32 Alllevels_Basefunc_savedEventCameraBoneAnimation;
s32 Alllevels_Basefunc_savedEventCameraPriority;
REF Alllevels_Basefunc_savedEventCameraOwner;
REF Alllevels_Basefunc_savedEventCameraLookAt;
REF Alllevels_Basefunc_savedEventCameraSubject;
REF Alllevels_Basefunc_savedCoverList;
#endif

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
u8 Alllevels_Basefunc_savedCoverListLookupPending;
u32 Alllevels_Basefunc_savedDamageUnarmed;
u32 Alllevels_Basefunc_savedDamageStrangulate;
u32 Alllevels_Basefunc_savedDamageCutThroat;
u32 Alllevels_Basefunc_savedDamageExplosive;
u32 Alllevels_Basefunc_savedDamageCloseCombat;
u32 Alllevels_Basefunc_savedDamageStrangleInElevator;
u32 Alllevels_Basefunc_savedDamagePoison;
u32 Alllevels_Basefunc_savedDamageAnesthetic;
u32 Alllevels_Basefunc_savedDamageAphrodisiac;
f32 Alllevels_Basefunc_savedLastNearDeathTime;
u8 Alllevels_Human_savedBurstShotLimit;
f32 Alllevels_Human_savedLastRelaxedIdleTime;
u8 Alllevels_Human_savedBackupRequested;
f32 Alllevels_Human_savedLastBackupResponseTime;
f32 Alllevels_Human_savedNextRadioChatterTime;
#endif

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
REF Alllevels_Guard_savedBodyToBag;
REF Alllevels_Guard_savedTrespassResponder;
f32 Alllevels_Guard_savedLastTrespassCheckTime;
s32 Alllevels_Guard_savedStorageApproachCount;
u8 Alllevels_Guard_savedReverseStorageDirection;
#endif
