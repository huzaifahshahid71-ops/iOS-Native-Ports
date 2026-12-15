#include "openblood/decompiled.h"
#include "payloads.h"
#include "M10_M10_Levelcontrol.h"


typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    u32 suit;
    union {
        u16 extraFlags;
        struct {
            u16 isMatchingSuit : 1;
            u16 : 15;
        };
    };
    u8 unknown1E;
    u8 unknown1F;
} M10_M10_Levelcontrol_IsSuitMatchingOrInList_LocalFrame;
typedef char check_m10_m10_levelcontrol_issuitmatchingorinlist_localframe[(sizeof(void *) != 4 || sizeof(M10_M10_Levelcontrol_IsSuitMatchingOrInList_LocalFrame) == 0x20) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Levelcontrol_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const STATECONTROLLER Alllevels_Levelcontrol_root;
extern const STATECONTROLLER TerminateState;
void Alllevels_Levelcontrol_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Levelcontrol_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_SendCarsAlongPathsState_run_fc;
const STATECONTROLLER M10_M10_Levelcontrol_SendCarsAlongPathsState;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitInListB_fc;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitMatchingOrInList_fc;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitInListA_fc;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitMatching_fc;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitInListC_fc;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_root_run_fc;
const STATECONTROLLER M10_M10_Levelcontrol_root;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_StartDelayedCommandFork_fc;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_SendDelayedCommandState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_SendDelayedCommandState_run_fc;
const STATECONTROLLER M10_M10_Levelcontrol_SendDelayedCommandState;
f32 M10_M10_Levelcontrol_root_enter(ScriptState *pSS);
void M10_M10_Levelcontrol_Imports(ScriptState *pSS);
f32 M10_M10_Levelcontrol_SendCarsAlongPathsState_run(ScriptState *pSS);
f32 M10_M10_Levelcontrol_IsSuitInListB(ScriptState *pSS);
f32 M10_M10_Levelcontrol_IsSuitMatchingOrInList(ScriptState *pSS);
f32 M10_M10_Levelcontrol_IsSuitInListA(ScriptState *pSS);
f32 M10_M10_Levelcontrol_IsSuitMatching(ScriptState *pSS);
f32 M10_M10_Levelcontrol_IsSuitInListC(ScriptState *pSS);
void M10_M10_Levelcontrol_on_car_path_finished(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_on_m10_exit(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_on_m10_hmmeetingsheik(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_on_m10_passengerarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Levelcontrol_root_run(ScriptState *pSS);
void M10_M10_Levelcontrol_StaticImports(ScriptState *pSS);
void M10_M10_Levelcontrol_Initialize(void);
f32 M10_M10_Levelcontrol_StartDelayedCommandFork(ScriptState *pSS);
f32 M10_M10_Levelcontrol_SendDelayedCommandState_enter(ScriptState *pSS);
void M10_M10_Levelcontrol_SendDelayedCommandState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_SendDelayedCommandState_on_killthread(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Levelcontrol_SendDelayedCommandState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Levelcontrol_SendDelayedCommandState_run(ScriptState *pSS);
void M10_M10_Levelcontrol_UnpackResources(ScriptState *pSS);
void M10_M10_Levelcontrol_UnpackStaticResources(ScriptState *pSS);

struct M10_M10_Levelcontrol_SendDelayedCommandState_enter_CommandSettings {
    unsigned char before_delay[8];
    float delay;
    unsigned char before_target[48];
    REF target;
    unsigned char before_event[12];
    ZSC_EVENT event;
};
static const FUNCTIONCONTROLLER *const M10_M10_Levelcontrol_functions[] = { &M10_M10_Levelcontrol_IsSuitMatching_fc, &M10_M10_Levelcontrol_IsSuitInListA_fc, &M10_M10_Levelcontrol_IsSuitInListB_fc };
static const STATECONTROLLER *const M10_M10_Levelcontrol_virtual_states[] = { &M10_M10_Levelcontrol_SendCarsAlongPathsState };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_root_enter_fc = { M10_M10_Levelcontrol_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_SendCarsAlongPathsState_run_fc = { M10_M10_Levelcontrol_SendCarsAlongPathsState_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 suit;
} M10_M10_Levelcontrol_IsSuitInListA_Frame;
typedef char check_m10_m10_levelcontrol_issuitinlista_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Levelcontrol_IsSuitInListA_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 suit;
} M10_M10_Levelcontrol_IsSuitInListB_Frame;
typedef char check_m10_m10_levelcontrol_issuitinlistb_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Levelcontrol_IsSuitInListB_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 suit;
} M10_M10_Levelcontrol_IsSuitInListC_Frame;
typedef char check_m10_m10_levelcontrol_issuitinlistc_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Levelcontrol_IsSuitInListC_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 suit;
} M10_M10_Levelcontrol_IsSuitMatching_Frame;
typedef char check_m10_m10_levelcontrol_issuitmatching_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Levelcontrol_IsSuitMatching_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    u32 suit;
    u8 unknown1C[3];
    u8 unknown1F;
} M10_M10_Levelcontrol_IsSuitMatchingOrInList_Frame;
typedef char check_m10_m10_levelcontrol_issuitmatchingorinlist_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Levelcontrol_IsSuitMatchingOrInList_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptState *result;
    f32 delay;
    REF target;
    ZSC_EVENT event;
    ScriptState *unknown28;
} M10_M10_Levelcontrol_StartDelayedCommandFork_Frame;
typedef char check_m10_m10_levelcontrol_startdelayedcommandfork_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Levelcontrol_StartDelayedCommandFork_Frame) == 0x2c) ? 1 : -1];

const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitInListB_fc = { M10_M10_Levelcontrol_IsSuitInListB, sizeof(M10_M10_Levelcontrol_IsSuitInListB_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitMatchingOrInList_fc = { M10_M10_Levelcontrol_IsSuitMatchingOrInList, sizeof(M10_M10_Levelcontrol_IsSuitMatchingOrInList_Frame), SC_LOCALS_SIZE(M10_M10_Levelcontrol_IsSuitMatchingOrInList_Frame, unknown1F), 0 };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitInListA_fc = { M10_M10_Levelcontrol_IsSuitInListA, sizeof(M10_M10_Levelcontrol_IsSuitInListA_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitMatching_fc = { M10_M10_Levelcontrol_IsSuitMatching, sizeof(M10_M10_Levelcontrol_IsSuitMatching_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_IsSuitInListC_fc = { M10_M10_Levelcontrol_IsSuitInListC, sizeof(M10_M10_Levelcontrol_IsSuitInListC_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_root_run_fc = { M10_M10_Levelcontrol_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Levelcontrol_StartDelayedCommandFork_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M10_M10_Levelcontrol_StartDelayedCommandFork_Frame, event), SC_MEMBER_END(M10_M10_Levelcontrol_StartDelayedCommandFork_Frame, event.pData), FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M10_M10_Levelcontrol_StartDelayedCommandFork_Frame, unknown28), SC_MEMBER_END(M10_M10_Levelcontrol_StartDelayedCommandFork_Frame, unknown28), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_StartDelayedCommandFork_fc = { M10_M10_Levelcontrol_StartDelayedCommandFork, sizeof(M10_M10_Levelcontrol_StartDelayedCommandFork_Frame), SC_LOCALS_SIZE(M10_M10_Levelcontrol_StartDelayedCommandFork_Frame, unknown28), M10_M10_Levelcontrol_StartDelayedCommandFork_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_SendDelayedCommandState_enter_fc = { M10_M10_Levelcontrol_SendDelayedCommandState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Levelcontrol_SendDelayedCommandState_run_fc = { M10_M10_Levelcontrol_SendDelayedCommandState_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Levelcontrol_root_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M10_M10_Levelcontrol_Variables, event), SC_MEMBER_END(M10_M10_Levelcontrol_Variables, event.pData), FIXUP_END };
const STATECONTROLLER M10_M10_Levelcontrol_root = { &M10_M10_Levelcontrol_root_run_fc, &M10_M10_Levelcontrol_root_enter_fc, 0, 0, M10_M10_Levelcontrol_functions, 1, 2, &Alllevels_Levelcontrol_root, M10_M10_Levelcontrol_root_strings };
const STATECONTROLLER M10_M10_Levelcontrol_SendCarsAlongPathsState = { &M10_M10_Levelcontrol_SendCarsAlongPathsState_run_fc, 0, 0, 0, M10_M10_Levelcontrol_functions, 2, 2, &M10_M10_Levelcontrol_root, 0 };
typedef struct {
    f32 delay;
    REF target;
    ZSC_EVENT event;
} M10_M10_Levelcontrol_SendDelayedCommandState_Variables;
typedef char check_m10_m10_levelcontrol_senddelayedcommandstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Levelcontrol_SendDelayedCommandState_Variables) == 0x10) ? 1 : -1];
static unsigned short M10_M10_Levelcontrol_SendDelayedCommandState_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M10_M10_Levelcontrol_SendDelayedCommandState_Variables, event), SC_MEMBER_END(M10_M10_Levelcontrol_SendDelayedCommandState_Variables, event.pData), FIXUP_END };
const STATECONTROLLER M10_M10_Levelcontrol_SendDelayedCommandState = { &M10_M10_Levelcontrol_SendDelayedCommandState_run_fc, &M10_M10_Levelcontrol_SendDelayedCommandState_enter_fc, 0, M10_M10_Levelcontrol_SendDelayedCommandState_messages, M10_M10_Levelcontrol_functions, 2, 2, &M10_M10_Levelcontrol_root, M10_M10_Levelcontrol_SendDelayedCommandState_strings };
static const SCRIPTIMPORT M10_M10_Levelcontrol_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Levelcontrol_statics[] = { { SGST_END, 0, 0 } };
const f32 M10_M10_Levelcontrol_constFollowSpeedMultiplier = 1.0f;
const f32 M10_M10_Levelcontrol_constInitialRouteDelay = 26.0f;

const SCRIPTCREATOR __ob_script_M10_M10_Levelcontrol = {
    "M10_M10_Levelcontrol",
    sizeof(M10_M10_Levelcontrol_Variables),
    sizeof(M10_M10_Levelcontrol_SendDelayedCommandState_Variables),
    &M10_M10_Levelcontrol_root,
    &__ob_script_Alllevels_Levelcontrol,
    M10_M10_Levelcontrol_virtual_states,
    M10_M10_Levelcontrol_ProcessMessage,
    M10_M10_Levelcontrol_Initialize,
    M10_M10_Levelcontrol_statics,
    M10_M10_Levelcontrol_Imports,
    M10_M10_Levelcontrol_StaticImports,
    M10_M10_Levelcontrol_UnpackResources,
    M10_M10_Levelcontrol_UnpackStaticResources,
    M10_M10_Levelcontrol_properties
};



f32 M10_M10_Levelcontrol_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Levelcontrol_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->sheikKilled = 0;
        pScriptVariables->scientistKilled = 0;
        pScriptVariables->afrikaanerKilled = 0;
        pScriptVariables->insideCheckArea = 0;
        pScriptVariables->carPathFinished = 0;
        pScriptVariables->passengerArrived = 0;
        pScriptVariables->flag4_1 = 0;
        pScriptVariables->wearingMatchingOrListSuit = 1;
        pScriptVariables->wearingMatchingSuit = 1;
        pScriptVariables->wearingSuitInListA = 0;
        pScriptVariables->wearingSuitInListC = 0;
        pScriptVariables->wearingSuitInListB = 0;
        pScriptVariables->levelcontrol = ScriptImports.Silevelcontrol__Getlevelcontrol();
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->deactivatedObject);
        SF.SendCommand(pScriptVariables->activateTarget, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->hiddenObject);
        ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->firstTarget, 1);
        ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->secondTarget, 2);
        ScriptImports.Silevelcontrol__Settargetnum(pScriptVariables->sheikArrivalTarget, 3);
        SF.SendCommand(pScriptVariables->levelcontrol, MSG_m10_start, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 4)) {
            break;
        }
        return 0.0f;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Levelcontrol_Imports(ScriptState *pSS) {
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Levelcontrol_Imports(pSS);
    SF.Input(&pScriptVariables->firstTarget, sizeof(pScriptVariables->firstTarget));
    SF.Input(&pScriptVariables->importedRef88, sizeof(pScriptVariables->importedRef88));
    SF.Input(&pScriptVariables->importedRef7C, sizeof(pScriptVariables->importedRef7C));
    SF.Input(&pScriptVariables->importedRef80, sizeof(pScriptVariables->importedRef80));
    SF.Input(&pScriptVariables->importedRef84, sizeof(pScriptVariables->importedRef84));
    SF.Input(&pScriptVariables->secondTarget, sizeof(pScriptVariables->secondTarget));
    SF.Input(&pScriptVariables->importedRef70, sizeof(pScriptVariables->importedRef70));
    SF.Input(&pScriptVariables->importedRef74, sizeof(pScriptVariables->importedRef74));
    SF.Input(&pScriptVariables->sheikArrivalTarget, sizeof(pScriptVariables->sheikArrivalTarget));
    SF.Input(&pScriptVariables->importedRef1C, sizeof(pScriptVariables->importedRef1C));
    SF.Input(&pScriptVariables->importedRef20, sizeof(pScriptVariables->importedRef20));
    SF.Input(&pScriptVariables->importedRef24, sizeof(pScriptVariables->importedRef24));
    SF.Input(&pScriptVariables->deactivatedObject, sizeof(pScriptVariables->deactivatedObject));
    SF.Input(&pScriptVariables->activateTarget, sizeof(pScriptVariables->activateTarget));
    SF.Input(&pScriptVariables->firstTriggerArea, sizeof(pScriptVariables->firstTriggerArea));
    SF.Input(&pScriptVariables->eventBox, sizeof(pScriptVariables->eventBox));
    SF.Input(&pScriptVariables->secondTriggerArea, sizeof(pScriptVariables->secondTriggerArea));
    SF.Input(&pScriptVariables->importedRef14, sizeof(pScriptVariables->importedRef14));
    SF.Input(&pScriptVariables->secondCar, sizeof(pScriptVariables->secondCar));
    SF.Input(&pScriptVariables->thirdCar, sizeof(pScriptVariables->thirdCar));
    SF.Input(&pScriptVariables->firstCar, sizeof(pScriptVariables->firstCar));
    SF.Input(&pScriptVariables->firstPath, sizeof(pScriptVariables->firstPath));
    SF.Input(&pScriptVariables->secondPath, sizeof(pScriptVariables->secondPath));
    SF.Input(&pScriptVariables->secondBodyguard, sizeof(pScriptVariables->secondBodyguard));
    SF.Input(&pScriptVariables->firstBodyguard, sizeof(pScriptVariables->firstBodyguard));
    SF.Input(&pScriptVariables->hiddenObject, sizeof(pScriptVariables->hiddenObject));
    SF.Input(&pScriptVariables->matchingSuit, sizeof(pScriptVariables->matchingSuit));
    SF.Input(&pScriptVariables->matchingSuitList, sizeof(pScriptVariables->matchingSuitList));
    SF.Input(&pScriptVariables->suitListA, sizeof(pScriptVariables->suitListA));
    SF.Input(&pScriptVariables->suitListC, sizeof(pScriptVariables->suitListC));
    SF.Input(&pScriptVariables->suitListB, sizeof(pScriptVariables->suitListB));
    SF.Input(&pScriptVariables->recipientList, sizeof(pScriptVariables->recipientList));
}

f32 M10_M10_Levelcontrol_SendCarsAlongPathsState_run(ScriptState *pSS) {
    ScriptCarFollowPath followPath;
    u32 messageData;
    u32 messageData2;
    LocalVarEntry *pFrame;
    s32 resume2;
    u32 self;
    u32 self2;
    u32 self3;
    u32 self4;
    u32 self5;
    u32 self6;
    u32 self7;
    u32 self8;
    M10_M10_Levelcontrol_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self5 = pSS->m_rThis;
        followPath.path = pScriptVariables->secondPath;
        followPath.notifyOnFinish = self5;
        followPath.speedMultiplier = 1.0f;
        followPath.initDirPos = 1;
        SF.SendCommand(pScriptVariables->firstCar, MSG_car_follow_path, &followPath, self5);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
    case 3:
        if (!((*(ScriptFlagWord *)&pScriptVariables->levelFlags).word & 4) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 3;
            return SC_YIELD;
        }
        (*(ScriptFlagWord *)&pScriptVariables->levelFlags).word &= ~4;
        pFrame->m_lFunctionIndex = 4;
        return 20.0f;
    case 4:
        self6 = pSS->m_rThis;
        followPath.path = pScriptVariables->firstPath;
        followPath.notifyOnFinish = self6;
        followPath.speedMultiplier = 1.0f;
        followPath.initDirPos = 0;
        SF.SendCommand(pScriptVariables->secondCar, MSG_car_follow_path, &followPath, self6);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 26.0f;
    case 6:
        SF.SendCommand(pScriptVariables->secondTarget, MSG_evm10_showeventcam, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
    case 8:
        if (!((*(ScriptFlagWord *)&pScriptVariables->levelFlags).word & 4) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 8;
            return SC_YIELD;
        }
        (*(ScriptFlagWord *)&pScriptVariables->levelFlags).word &= ~4;
        SF.SendCommand(pScriptVariables->secondTarget, MSG_m10_getoutofcar, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
    case 10:
    case 11:
    case 13:
        if (!(pScriptVariables->levelFlags & 0x200) && ScriptImports.Zactor__Isawake(pScriptVariables->secondTarget)) {
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        case 12:
            pFrame->m_lFunctionIndex = 13;
            return 0.0f;
        }
    case 14:
        pScriptVariables->passengerArrived = 0;
        pFrame->m_lFunctionIndex = 15;
        return 5.0f;
    case 15:
        self7 = pSS->m_rThis;
        followPath.path = pScriptVariables->secondPath;
        followPath.notifyOnFinish = self7;
        followPath.speedMultiplier = 1.0f;
        followPath.initDirPos = 0;
        SF.SendCommand(pScriptVariables->secondCar, MSG_car_follow_path, &followPath, self7);
        if (__ob_rt_check_timeout(pSS, 16)) {
            return 0.0f;
        }
    case 16:
    case 17:
        if (!((*(ScriptFlagWord *)&pScriptVariables->levelFlags).word & 4) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 17;
            return SC_YIELD;
        }
        (*(ScriptFlagWord *)&pScriptVariables->levelFlags).word &= ~4;
        pFrame->m_lFunctionIndex = 18;
        return 20.0f;
    case 18:
        messageData = pScriptVariables->firstCar;
        SF.SendCommand(pScriptVariables->firstBodyguard, MSG_m10_teleportintocar, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 19)) {
            return 0.0f;
        }
    case 19:
        self8 = pSS->m_rThis;
        followPath.path = pScriptVariables->firstPath;
        followPath.notifyOnFinish = self8;
        followPath.speedMultiplier = 1.0f;
        followPath.initDirPos = 0;
        SF.SendCommand(pScriptVariables->firstCar, MSG_car_follow_path, &followPath, self8);
        if (__ob_rt_check_timeout(pSS, 20)) {
            return 0.0f;
        }
    case 20:
    case 21:
        if (!((*(ScriptFlagWord *)&pScriptVariables->levelFlags).word & 4) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 21;
            return SC_YIELD;
        }
        (*(ScriptFlagWord *)&pScriptVariables->levelFlags).word &= ~4;
        SF.SendCommand(pScriptVariables->firstBodyguard, MSG_m10_getoutofcar, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 22)) {
            return 0.0f;
        }
    case 22:
    case 23:
    case 24:
    case 26:
        if (!(pScriptVariables->levelFlags & 0x200) && ScriptImports.Zactor__Isawake(pScriptVariables->firstBodyguard)) {
            if (__ob_rt_check_timeout(pSS, 25)) {
                return 0.0f;
            }
        case 25:
            pFrame->m_lFunctionIndex = 26;
            return 0.0f;
        }
    case 27:
        pScriptVariables->passengerArrived = 0;
        pFrame->m_lFunctionIndex = 28;
        return 5.0f;
    case 28:
        self = pSS->m_rThis;
        followPath.path = pScriptVariables->secondPath;
        followPath.notifyOnFinish = self;
        followPath.speedMultiplier = 1.0f;
        followPath.initDirPos = 0;
        SF.SendCommand(pScriptVariables->firstCar, MSG_car_follow_path, &followPath, self);
        if (__ob_rt_check_timeout(pSS, 29)) {
            return 0.0f;
        }
    case 29:
    case 30:
        if (!((*(ScriptFlagWord *)&pScriptVariables->levelFlags).word & 4) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 30;
            return SC_YIELD;
        }
        (*(ScriptFlagWord *)&pScriptVariables->levelFlags).word &= ~4;
        pFrame->m_lFunctionIndex = 31;
        return 20.0f;
    case 31:
        messageData2 = pScriptVariables->firstCar;
        SF.SendCommand(pScriptVariables->secondBodyguard, MSG_m10_teleportintocar, &messageData2, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 32)) {
            return 0.0f;
        }
    case 32:
        self2 = pSS->m_rThis;
        followPath.path = pScriptVariables->firstPath;
        followPath.notifyOnFinish = self2;
        followPath.speedMultiplier = 1.0f;
        followPath.initDirPos = 0;
        SF.SendCommand(pScriptVariables->firstCar, MSG_car_follow_path, &followPath, self2);
        if (__ob_rt_check_timeout(pSS, 33)) {
            return 0.0f;
        }
    case 33:
    case 34:
        if (!((*(ScriptFlagWord *)&pScriptVariables->levelFlags).word & 4) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 34;
            return SC_YIELD;
        }
        (*(ScriptFlagWord *)&pScriptVariables->levelFlags).word &= ~4;
        SF.SendCommand(pScriptVariables->secondBodyguard, MSG_m10_getoutofcar, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 35)) {
            return 0.0f;
        }
    case 35:
    case 36:
    case 37:
    case 39:
        if (!(pScriptVariables->levelFlags & 0x200) && ScriptImports.Zactor__Isawake(pScriptVariables->secondBodyguard)) {
            if (__ob_rt_check_timeout(pSS, 38)) {
                return 0.0f;
            }
        case 38:
            pFrame->m_lFunctionIndex = 39;
            return 0.0f;
        }
    case 40:
        pScriptVariables->passengerArrived = 0;
        pFrame->m_lFunctionIndex = 41;
        return 5.0f;
    case 41:
        self4 = pSS->m_rThis;
        followPath.path = pScriptVariables->secondPath;
        followPath.notifyOnFinish = self4;
        followPath.speedMultiplier = 1.0f;
        followPath.initDirPos = 0;
        SF.SendCommand(pScriptVariables->firstCar, MSG_car_follow_path, &followPath, self4);
        if (__ob_rt_check_timeout(pSS, 42)) {
            return 0.0f;
        }
    case 42:
    case 43:
        if (!((*(ScriptFlagWord *)&pScriptVariables->levelFlags).word & 4) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 43;
            return SC_YIELD;
        }
        (*(ScriptFlagWord *)&pScriptVariables->levelFlags).word &= ~4;
        pFrame->m_lFunctionIndex = 44;
        return 10.0f;
    case 44:
        SF.SendCommand(pScriptVariables->sheikArrivalTarget, MSG_evm10_sheikarrivalimminent, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 45)) {
            return 0.0f;
        }
    case 45:
        pFrame->m_lFunctionIndex = 46;
        return 10.0f;
    case 46:
        self3 = pSS->m_rThis;
        followPath.path = pScriptVariables->firstPath;
        followPath.notifyOnFinish = self3;
        followPath.speedMultiplier = 1.0f;
        followPath.initDirPos = 0;
        SF.SendCommand(pScriptVariables->thirdCar, MSG_car_follow_path, &followPath, self3);
        if (__ob_rt_check_timeout(pSS, 47)) {
            return 0.0f;
        }
    case 47:
        pFrame->m_lFunctionIndex = 48;
        return 31.0f;
    case 48:
        SF.SendCommand(pScriptVariables->firstTarget, MSG_evm10_showeventcam, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 49)) {
            return 0.0f;
        }
    case 49:
    case 50:
        if (!((*(ScriptFlagWord *)&pScriptVariables->levelFlags).word & 4) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 50;
            return SC_YIELD;
        }
        (*(ScriptFlagWord *)&pScriptVariables->levelFlags).word &= ~4;
        SF.SendCommand(pScriptVariables->firstTarget, MSG_m10_getoutofcar, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 51)) {
            return 0.0f;
        }
    case 51:
        pFrame->m_lFunctionIndex = 52;
        return SC_SUSPEND;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 52:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        } else {
            goto resume;
        }
    }
    return 0.0f;
}

f32 M10_M10_Levelcontrol_IsSuitInListB(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Levelcontrol_IsSuitInListB_Frame *frame;
    const volatile M10_M10_Levelcontrol_IsSuitInListB_Frame *vframe;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Levelcontrol_IsSuitInListB_Frame *)pFrame;
    vframe = (const volatile M10_M10_Levelcontrol_IsSuitInListB_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ScriptImports.Zlist__Contains(pScriptVariables->suitListB, vframe->suit);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Levelcontrol_IsSuitMatchingOrInList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Levelcontrol_IsSuitMatchingOrInList_Frame *frame;
    volatile M10_M10_Levelcontrol_IsSuitMatchingOrInList_LocalFrame *vframe;
    LocalVarEntry *child;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Levelcontrol_IsSuitMatchingOrInList_Frame *)pFrame;
    vframe = (volatile M10_M10_Levelcontrol_IsSuitMatchingOrInList_LocalFrame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Levelcontrol_IsSuitMatching_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Levelcontrol_IsSuitMatching_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Levelcontrol_IsSuitMatching_Frame *)pFrame->m_pNextVariables)->suit = vframe->suit;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Levelcontrol_IsSuitMatching_fc);
        return SC_CONTINUE;
    case 2:
        vframe->isMatchingSuit = ((M10_M10_Levelcontrol_IsSuitMatching_Frame *)pFrame->m_pNextVariables)->result;
        frame->result = vframe->isMatchingSuit || ScriptImports.Zlist__Contains(pScriptVariables->matchingSuitList, vframe->suit);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Levelcontrol_IsSuitInListA(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Levelcontrol_IsSuitInListA_Frame *frame;
    const volatile M10_M10_Levelcontrol_IsSuitInListA_Frame *vframe;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Levelcontrol_IsSuitInListA_Frame *)pFrame;
    vframe = (const volatile M10_M10_Levelcontrol_IsSuitInListA_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ScriptImports.Zlist__Contains(pScriptVariables->suitListA, vframe->suit);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Levelcontrol_IsSuitMatching(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Levelcontrol_IsSuitMatching_Frame *frame;
    const volatile M10_M10_Levelcontrol_IsSuitMatching_Frame *vframe;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Levelcontrol_IsSuitMatching_Frame *)pFrame;
    vframe = (const volatile M10_M10_Levelcontrol_IsSuitMatching_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = vframe->suit == pScriptVariables->matchingSuit;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Levelcontrol_IsSuitInListC(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Levelcontrol_IsSuitInListC_Frame *frame;
    const volatile M10_M10_Levelcontrol_IsSuitInListC_Frame *vframe;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Levelcontrol_IsSuitInListC_Frame *)pFrame;
    vframe = (const volatile M10_M10_Levelcontrol_IsSuitInListC_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ScriptImports.Zlist__Contains(pScriptVariables->suitListC, vframe->suit);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Levelcontrol_on_car_path_finished(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->carPathFinished = 1;
}

void M10_M10_Levelcontrol_on_characterkilled(ScriptState *pSS, ZMSG msg, void *pData) {
    ZSC_EVENT event;
    s32 payload;
    s32 killedCharacter;
    s32 recipientIndex;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    recipientIndex = 0;
    pScriptVariables = pSS->m_pScriptVariables;
    for (;;) {
        if (recipientIndex >= ScriptImports.Zlist__Getcount(*(u32 *)&pScriptVariables->recipientList)) {
            break;
        }
        event.pData = &payload;
        payload = ((const MSG_characterkilled_Payload *)pData)->character;
        event.zmsg = MSG_characterkilled;
        SF.SendCommand(ScriptImports.Zlist__Getref(*(u32 *)&pScriptVariables->recipientList, recipientIndex++), event.zmsg, event.pData, pSS->m_rThis);
    }
    killedCharacter = ((const MSG_characterkilled_Payload *)pData)->character;
    if (killedCharacter == *(s32 *)&pScriptVariables->firstTarget) {
        pScriptVariables->sheikKilled = 1;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m10_killed_sheik, NULL, pSS->m_rThis);
        ScriptImports.Silevelcontrol__Completeobjective(1);
    } else if (killedCharacter == *(s32 *)&pScriptVariables->secondTarget) {
        pScriptVariables->scientistKilled = 1;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m10_killed_scientist, NULL, pSS->m_rThis);
        ScriptImports.Silevelcontrol__Completeobjective(2);
    } else if (killedCharacter == *(s32 *)&pScriptVariables->sheikArrivalTarget) {
        pScriptVariables->afrikaanerKilled = 1;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m10_killed_afrikaaner, NULL, pSS->m_rThis);
        ScriptImports.Silevelcontrol__Completeobjective(3);
    }
    if ((*(s32 *)&pScriptVariables->levelFlags & 0xC01) == 0xC01) {
        ScriptImports.Zgeom__Makeactive(*(u32 *)&pScriptVariables->hiddenObject);
        SF.SendCommand(*(u32 *)&pScriptVariables->levelcontrol, MSG_m10_opengate, NULL, pSS->m_rThis);
        if (*(s32 *)&pScriptVariables->levelFlags & 8) {
            SF.SendCommand(*(u32 *)&pScriptVariables->levelcontrol, MSG_m10_activateexit, NULL, pSS->m_rThis);
        }
    }
}

void M10_M10_Levelcontrol_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    ZSC_EVENT event;
    s32 triggerArea;
    s32 levelFlags;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    triggerArea = payload->area;
    if (triggerArea == pScriptVariables->firstTriggerArea) {
        event.pData = NULL;
        event.zmsg = MSG_pausescript;
        ScriptImports.Actorcommunication__Sendeventtoactorsinbox2_with_event(pScriptVariables->eventBox, event);
    } else if (triggerArea == pScriptVariables->secondTriggerArea) {
        event.pData = NULL;
        event.zmsg = MSG_pausescript;
    } else {
        levelFlags = pScriptVariables->levelFlags | 8;
        pScriptVariables->levelFlags = levelFlags;
        if ((levelFlags & 0xC01) == 0xC01) {
            REF commandTarget = pScriptVariables->levelcontrol;
            REF commandSender = pSS->m_rThis;
            SF.SendCommand(commandTarget, MSG_m10_activateexit, NULL, commandSender);
        }
    }
}

void M10_M10_Levelcontrol_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    ZSC_EVENT event;
    s32 triggerArea;
    s32 levelFlags2;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    triggerArea = payload->area;
    if (triggerArea == pScriptVariables->firstTriggerArea) {
        event.pData = NULL;
        event.zmsg = MSG_unpausescript;
        ScriptImports.Actorcommunication__Sendeventtoactorsinbox2_with_event(pScriptVariables->eventBox, event);
    } else if (triggerArea == pScriptVariables->secondTriggerArea) {
        event.pData = NULL;
        event.zmsg = MSG_unpausescript;
    } else {
        levelFlags2 = pScriptVariables->levelFlags;
        pScriptVariables->levelFlags = levelFlags2 & ~8;
        if ((levelFlags2 & 0xC01) == 0xC01) {
            REF commandTarget = pScriptVariables->levelcontrol;
            REF commandSender = pSS->m_rThis;
            SF.SendCommand(commandTarget, MSG_m10_deactivateexit, NULL, commandSender);
        }
    }
}

typedef union {
    M10_M10_Levelcontrol_IsSuitInListA_Frame M10_M10_Levelcontrol_IsSuitInListA;
    M10_M10_Levelcontrol_IsSuitInListB_Frame M10_M10_Levelcontrol_IsSuitInListB;
    M10_M10_Levelcontrol_IsSuitInListC_Frame M10_M10_Levelcontrol_IsSuitInListC;
    M10_M10_Levelcontrol_IsSuitMatching_Frame M10_M10_Levelcontrol_IsSuitMatching;
    M10_M10_Levelcontrol_IsSuitMatchingOrInList_Frame M10_M10_Levelcontrol_IsSuitMatchingOrInList;
} M10_M10_Levelcontrol_on_hitmanchangeclothes_Children;

void M10_M10_Levelcontrol_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData) {
    volatile u8 callbackResult1;
    volatile u8 callbackResult2;
    volatile u8 callbackResult3;
    volatile u8 callbackResult4;
    volatile u8 callbackResult5;
    LocalVarEntry *callFrame;
    u32 currenthitmansuit;
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Levelcontrol_on_hitmanchangeclothes_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    currenthitmansuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
    ((M10_M10_Levelcontrol_IsSuitMatching_Frame *)callFrame)->suit = currenthitmansuit;
    __ob_rt_call(pSS, callFrame, 0x35, &M10_M10_Levelcontrol_IsSuitMatching_fc);
    callbackResult1 = ((M10_M10_Levelcontrol_IsSuitMatchingOrInList_Frame *)callFrame)->result;
    if (callbackResult1) {
        pScriptVariables->wearingMatchingSuit = 1;
    } else {
        pScriptVariables->wearingMatchingSuit = 0;
    }
    ((M10_M10_Levelcontrol_IsSuitMatchingOrInList_Frame *)callFrame)->suit = currenthitmansuit;
    __ob_rt_call(pSS, callFrame, 0x36, &M10_M10_Levelcontrol_IsSuitMatchingOrInList_fc);
    callbackResult2 = ((u8)((M10_M10_Levelcontrol_IsSuitInListA_Frame *)callFrame)->result);
    if (callbackResult2) {
        pScriptVariables->wearingMatchingOrListSuit = 1;
    } else {
        pScriptVariables->wearingMatchingOrListSuit = 0;
    }
    ((M10_M10_Levelcontrol_IsSuitInListA_Frame *)callFrame)->suit = currenthitmansuit;
    __ob_rt_call(pSS, callFrame, 0x37, &M10_M10_Levelcontrol_IsSuitInListA_fc);
    callbackResult3 = ((M10_M10_Levelcontrol_IsSuitInListC_Frame *)callFrame)->result;
    if (callbackResult3) {
        pScriptVariables->wearingSuitInListA = 1;
    } else {
        pScriptVariables->wearingSuitInListA = 0;
    }
    ((M10_M10_Levelcontrol_IsSuitInListC_Frame *)callFrame)->suit = currenthitmansuit;
    __ob_rt_call(pSS, callFrame, 0x38, &M10_M10_Levelcontrol_IsSuitInListC_fc);
    callbackResult4 = ((M10_M10_Levelcontrol_IsSuitInListB_Frame *)callFrame)->result;
    if (callbackResult4) {
        pScriptVariables->wearingSuitInListC = 1;
    } else {
        pScriptVariables->wearingSuitInListC = 0;
    }
    ((M10_M10_Levelcontrol_IsSuitInListB_Frame *)callFrame)->suit = currenthitmansuit;
    __ob_rt_call(pSS, callFrame, 0x39, &M10_M10_Levelcontrol_IsSuitInListB_fc);
    callbackResult5 = ((M10_M10_Levelcontrol_IsSuitInListB_Frame *)callFrame)->result;
    if (callbackResult5) {
        pScriptVariables->wearingSuitInListB = 1;
    } else {
        pScriptVariables->wearingSuitInListB = 0;
    }
    SF.Free(callFrame);
}

void M10_M10_Levelcontrol_on_m10_exit(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Silevelcontrol__Missioncompleted();
}

void M10_M10_Levelcontrol_on_m10_hmmeetingsheik(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Levelcontrol_on_m10_passengerarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Levelcontrol_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->passengerArrived = 1;
}

void M10_M10_Levelcontrol_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hitmanchangeclothes:
        M10_M10_Levelcontrol_on_hitmanchangeclothes(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M10_M10_Levelcontrol_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_characterkilled:
        M10_M10_Levelcontrol_on_characterkilled(pSS, msg, pData);
        return;
    case MSG_m10_hmmeetingsheik:
        M10_M10_Levelcontrol_on_m10_hmmeetingsheik(pSS, msg, pData);
        return;
    case MSG_m10_passengerarrived:
        M10_M10_Levelcontrol_on_m10_passengerarrived(pSS, msg, pData);
        return;
    case MSG_m10_exit:
        M10_M10_Levelcontrol_on_m10_exit(pSS, msg, pData);
        return;
    case MSG_car_path_finished:
        M10_M10_Levelcontrol_on_car_path_finished(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M10_M10_Levelcontrol_on_checkinsideleave(pSS, msg, pData);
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

f32 M10_M10_Levelcontrol_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Levelcontrol_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Levelcontrol_SendCarsAlongPathsState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M10_M10_Levelcontrol_StaticImports(ScriptState *pSS) {
}

void M10_M10_Levelcontrol_Initialize(void) {
}

f32 M10_M10_Levelcontrol_StartDelayedCommandFork(ScriptState *pSS) {
    ScriptDelayedCommandFrame *frame;
    M10_M10_Levelcontrol_Variables *settings;

    frame = (ScriptDelayedCommandFrame *)__ob_rt_frame(pSS);
    settings = pSS->m_pScriptVariables;
    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        settings->target = frame->arguments.target;
        settings->event = frame->arguments.event;
        settings->delay = frame->arguments.delay;
    case 2:
        SF.SetForkStateController(&M10_M10_Levelcontrol_SendDelayedCommandState);
        frame->header.m_lFunctionIndex = 3;
        return SC_FORK;
    case 3:
        if (SF.GetForkThread() == NULL) {
            frame->header.m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        frame->thread = SF.GetForkThread();
        frame->result = frame->thread;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Levelcontrol_SendDelayedCommandState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const M10_M10_Levelcontrol_Variables *settings;
    M10_M10_Levelcontrol_SendDelayedCommandState_Variables *command;

    pFrame = __ob_rt_frame(pSS);
    settings = pSS->m_pScriptVariables;
    command = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        command->delay = settings->delay;
        command->target = settings->target;
        command->event = settings->event;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Levelcontrol_SendDelayedCommandState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Levelcontrol_SendDelayedCommandState_on_killthread(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_killthread_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->thread == pSS) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &TerminateState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M10_M10_Levelcontrol_SendDelayedCommandState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_killthread:
        M10_M10_Levelcontrol_SendDelayedCommandState_on_killthread(pSS, msg, pData);
        return;
    }
    M10_M10_Levelcontrol_SendDelayedCommandState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M10_M10_Levelcontrol_SendDelayedCommandState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 delay2;
    M10_M10_Levelcontrol_SendDelayedCommandState_Variables *command;

    pFrame = __ob_rt_frame(pSS);
    command = pSS->m_pStateVariables;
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
        delay2 = command->delay;
        pFrame->m_lFunctionIndex = 2;
        return delay2;
    case 2:
        SF.SendCommand(command->target, command->event.zmsg, command->event.pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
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

void M10_M10_Levelcontrol_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Levelcontrol_UnpackStaticResources(ScriptState *pSS) {
}
