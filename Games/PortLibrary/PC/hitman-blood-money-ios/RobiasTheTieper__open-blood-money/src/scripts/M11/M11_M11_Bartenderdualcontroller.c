#include "openblood/decompiled.h"
#include "payloads.h"

#define M11_M11_BARTENDERDUALCONTROLLER_VARIABLES \
    union { \
        u32 controllerFlags; \
        struct { \
            u8 lightsLocked : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF dualRoomReceiver; \
    REF doorList; \
    REF importedRefC; \
    REF importedRef10; \
    REF importedRef14; \
    REF importedRef18; \
    REF importedRef1C; \
    REF importedRef20;

typedef struct {
    M11_M11_BARTENDERDUALCONTROLLER_VARIABLES
} M11_M11_Bartenderdualcontroller_Variables;
typedef char check_m11_m11_bartenderdualcontroller_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderdualcontroller_Variables) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 toggleFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 index;
    u8 unknown19[3];
    ZMSG zmsg;
    u8 unknown1E[2];
    void *pData;
} M11_M11_Bartenderdualcontroller_ToggleObjectList_Frame;
typedef char check_m11_m11_bartenderdualcontroller_toggleobjectlist_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderdualcontroller_ToggleObjectList_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 toggleFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 zoneIndex;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 index;
    u8 unknown19[3];
    ZMSG zmsg;
    u8 unknown1E[2];
    void *pData;
} M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame;
typedef char check_m11_m11_bartenderdualcontroller_togglezonelists_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_Frame;
typedef char check_m11_m11_bartenderdualcontroller_openorclosedoor_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 delay;
    u8 loopIndex;
    u8 unknown1D[2];
    u8 unknown1F;
} M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_Frame;
typedef char check_m11_m11_bartenderdualcontroller_openorclosedoors_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_Frame) == 0x20) ? 1 : -1];

const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_ToggleObjectList_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_ToggleZoneLists_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_IdleState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_IdleState_run_fc;
const STATECONTROLLER M11_M11_Bartenderdualcontroller_IdleState;
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_root_run_fc;
const STATECONTROLLER M11_M11_Bartenderdualcontroller_root;
f32 M11_M11_Bartenderdualcontroller_OpenOrCloseDoors(ScriptState *pSS);
f32 M11_M11_Bartenderdualcontroller_ToggleObjectList(ScriptState *pSS);
f32 M11_M11_Bartenderdualcontroller_ToggleZoneLists(ScriptState *pSS);
f32 M11_M11_Bartenderdualcontroller_root_enter(ScriptState *pSS);
f32 M11_M11_Bartenderdualcontroller_OpenOrCloseDoor(ScriptState *pSS);
void M11_M11_Bartenderdualcontroller_Imports(ScriptState *pSS);
f32 M11_M11_Bartenderdualcontroller_IdleState_enter(ScriptState *pSS);
f32 M11_M11_Bartenderdualcontroller_IdleState_run(ScriptState *pSS);
void M11_M11_Bartenderdualcontroller_on_evm11_bartenderdead(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor1(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor2(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor3(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderdualcontroller_on_evm11_dual_controldoor(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderdualcontroller_on_evm11_dual_controldoorend(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderdualcontroller_on_evm11_dual_controlenvironmentlight(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderdualcontroller_on_evm11_dual_controlspotlight(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bartenderdualcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Bartenderdualcontroller_root_run(ScriptState *pSS);
void M11_M11_Bartenderdualcontroller_StaticImports(ScriptState *pSS);
void M11_M11_Bartenderdualcontroller_Initialize(void);
void M11_M11_Bartenderdualcontroller_UnpackResources(ScriptState *pSS);
void M11_M11_Bartenderdualcontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_fc = { M11_M11_Bartenderdualcontroller_OpenOrCloseDoors, sizeof(M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_Frame, unknown1F), 0 };
static unsigned short M11_M11_Bartenderdualcontroller_ToggleObjectList_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M11_M11_Bartenderdualcontroller_ToggleObjectList_Frame, zmsg), SC_MEMBER_END(M11_M11_Bartenderdualcontroller_ToggleObjectList_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_ToggleObjectList_fc = { M11_M11_Bartenderdualcontroller_ToggleObjectList, sizeof(M11_M11_Bartenderdualcontroller_ToggleObjectList_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderdualcontroller_ToggleObjectList_Frame, index), M11_M11_Bartenderdualcontroller_ToggleObjectList_fc_strings };
static unsigned short M11_M11_Bartenderdualcontroller_ToggleZoneLists_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame, zmsg), SC_MEMBER_END(M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_ToggleZoneLists_fc = { M11_M11_Bartenderdualcontroller_ToggleZoneLists, sizeof(M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame), SC_LOCALS_SIZE(M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame, index), M11_M11_Bartenderdualcontroller_ToggleZoneLists_fc_strings };
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_root_enter_fc = { M11_M11_Bartenderdualcontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_fc = { M11_M11_Bartenderdualcontroller_OpenOrCloseDoor, sizeof(M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_IdleState_enter_fc = { M11_M11_Bartenderdualcontroller_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_IdleState_run_fc = { M11_M11_Bartenderdualcontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bartenderdualcontroller_root_run_fc = { M11_M11_Bartenderdualcontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Bartenderdualcontroller_root = { &M11_M11_Bartenderdualcontroller_root_run_fc, &M11_M11_Bartenderdualcontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M11_M11_Bartenderdualcontroller_IdleState = { &M11_M11_Bartenderdualcontroller_IdleState_run_fc, &M11_M11_Bartenderdualcontroller_IdleState_enter_fc, 0, 0, 0, 2, 1, &M11_M11_Bartenderdualcontroller_root, 0 };
static const SCRIPTIMPORT M11_M11_Bartenderdualcontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Bartenderdualcontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Bartenderdualcontroller = {
    "M11_M11_Bartenderdualcontroller",
    sizeof(M11_M11_Bartenderdualcontroller_Variables),
    0x0,
    &M11_M11_Bartenderdualcontroller_root,
    0,
    0,
    M11_M11_Bartenderdualcontroller_ProcessMessage,
    M11_M11_Bartenderdualcontroller_Initialize,
    M11_M11_Bartenderdualcontroller_statics,
    M11_M11_Bartenderdualcontroller_Imports,
    M11_M11_Bartenderdualcontroller_StaticImports,
    M11_M11_Bartenderdualcontroller_UnpackResources,
    M11_M11_Bartenderdualcontroller_UnpackStaticResources,
    M11_M11_Bartenderdualcontroller_properties
};

f32 M11_M11_Bartenderdualcontroller_OpenOrCloseDoors(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DualControllerVars {
        u8 pad_00[8];
        REF doorList;
    };
    struct DoorControlFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        volatile u8 doorIndex;
        u8 pad_16[2];
        f32 delay;
        volatile u8 loopIndex;
    };
    struct DoorCommandArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 doorIndex;
    };
    typedef char check_dual_9ce0_layout[(sizeof(void *) != 4 || (sizeof(struct DualControllerVars) == 0x0C && sizeof(struct DoorControlFrame) == 0x20 && sizeof(struct DoorCommandArgs) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Bartenderdualcontroller_Variables *vars = pSS->m_pScriptVariables;
    struct DoorControlFrame *frame = (struct DoorControlFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(struct DoorCommandArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct DoorCommandArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return frame->delay;
    case 2:
        if ((s8)frame->doorIndex == -1) {
            frame->loopIndex = 0;
            for (;;) {
            case 3:
            case 6: {
                s8 idx = (s8)frame->loopIndex;
                if (idx >= ScriptImports.Zlist__Getcount(vars->doorList)) {
                    break;
                }
                {
                    ((volatile struct DoorCommandArgs *)pFrame->m_pNextVariables)->doorIndex = frame->loopIndex;
                    ((volatile M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_Frame *)pFrame->m_pNextVariables)->flag14_0 = frame->flags.b0;
                    ((volatile M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_Frame *)pFrame->m_pNextVariables)->flag14_1 = frame->flags.b1;
                    __ob_rt_call(pSS, pFrame, 4, &M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_fc);
                    return SC_CONTINUE;
                }
            }
            case 4:
            case 5:
                frame->loopIndex++;
                if (__ob_rt_check_timeout(pSS, 6)) {
                    return 0.0f;
                }
            }
        } else {
            s8 idx = frame->doorIndex;
            if (ScriptImports.Zlist__Getcount(vars->doorList) >= idx) {
                ((volatile struct DoorCommandArgs *)pFrame->m_pNextVariables)->doorIndex = frame->doorIndex;
                ((volatile M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_Frame *)pFrame->m_pNextVariables)->flag14_0 = frame->flags.b0;
                ((volatile M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_Frame *)pFrame->m_pNextVariables)->flag14_1 = frame->flags.b1;
                __ob_rt_call(pSS, pFrame, 8, &M11_M11_Bartenderdualcontroller_OpenOrCloseDoor_fc);
                return SC_CONTINUE;
            }
        }
        break;
    case 7:
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderdualcontroller_ToggleObjectList(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DualControllerVars {
        u8 pad_00[0x0C];
        REF objectList;
    };
    struct ToggleListFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile u8 index;
        u8 pad_19[3];
        volatile ZSC_EVENT command;
    };
    typedef char check_dual_9cf8_layout[(sizeof(void *) != 4 || (sizeof(struct DualControllerVars) == 0x10 && sizeof(struct ToggleListFrame) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct DualControllerVars *vars = (const struct DualControllerVars *)pSS->m_pScriptVariables;
    struct ToggleListFrame *frame = (struct ToggleListFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->flags.b0) {
            frame->command.pData = NULL;
            frame->command.zmsg = MSG_activate;
        } else {
            frame->command.pData = NULL;
            frame->command.zmsg = MSG_deactivate;
        }
        frame->index = 0;
        for (;;) {
        case 2:
        case 5: {
            s8 idx = (s8)frame->index;
            if (idx >= ScriptImports.Zlist__Getcount(vars->objectList)) {
                break;
            }
            SF.SendCommand(
                ScriptImports.Zlist__Getref(vars->objectList, (s8)frame->index),
                frame->command.zmsg,
                frame->command.pData,
                pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
        case 3:
        case 4:
            frame->index++;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
        break;
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderdualcontroller_ToggleZoneLists(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DualControllerVars {
        u8 pad_00[0x10];
        REF zoneList1;
        REF zoneList2;
        REF zoneList3;
        REF zoneList4;
        REF zoneList5;
    };
    struct ToggleZonesFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        volatile u8 zoneId;
        u8 pad_16[2];
        volatile u8 index;
        u8 pad_19[3];
        volatile ZSC_EVENT command;
    };
    typedef char check_dual_9d10_layout[(sizeof(void *) != 4 || (sizeof(struct DualControllerVars) == 0x24 && sizeof(struct ToggleZonesFrame) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct DualControllerVars *vars = (const struct DualControllerVars *)pSS->m_pScriptVariables;
    struct ToggleZonesFrame *frame = (struct ToggleZonesFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->flags.b0) {
            frame->command.pData = NULL;
            frame->command.zmsg = MSG_activate;
        } else {
            frame->command.pData = NULL;
            frame->command.zmsg = MSG_deactivate;
        }
        if ((s8)frame->zoneId == 1 || (s8)frame->zoneId == -1) {
            frame->index = 0;
            for (;;) {
            case 2:
            case 5: {
                s8 idx = (s8)frame->index;
                if (idx >= ScriptImports.Zlist__Getcount(vars->zoneList1)) {
                    break;
                }
                SF.SendCommand(
                    ScriptImports.Zlist__Getref(vars->zoneList1, (s8)frame->index),
                    frame->command.zmsg,
                    frame->command.pData,
                    pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
            }
            case 3:
            case 4:
                frame->index++;
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            }
        }
    case 6:
        if ((s8)frame->zoneId == 2 || (s8)frame->zoneId == -1) {
            frame->index = 0;
            for (;;) {
            case 7:
            case 10: {
                s8 idx = frame->index;
                if (idx >= ScriptImports.Zlist__Getcount(vars->zoneList2)) {
                    break;
                }
                SF.SendCommand(
                    ScriptImports.Zlist__Getref(vars->zoneList2, (s8)frame->index),
                    frame->command.zmsg,
                    frame->command.pData,
                    pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 8)) {
                    return 0.0f;
                }
            }
            case 8:
            case 9:
                frame->index++;
                if (__ob_rt_check_timeout(pSS, 10)) {
                    return 0.0f;
                }
            }
        }
    case 11:
        if ((s8)frame->zoneId == 3 || (s8)frame->zoneId == -1) {
            frame->index = 0;
            for (;;) {
            case 12:
            case 15: {
                s8 idx = frame->index;
                if (idx >= ScriptImports.Zlist__Getcount(vars->zoneList3)) {
                    break;
                }
                SF.SendCommand(
                    ScriptImports.Zlist__Getref(vars->zoneList3, (s8)frame->index),
                    frame->command.zmsg,
                    frame->command.pData,
                    pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 13)) {
                    return 0.0f;
                }
            }
            case 13:
            case 14:
                frame->index++;
                if (__ob_rt_check_timeout(pSS, 15)) {
                    return 0.0f;
                }
            }
        }
    case 16:
        if ((s8)frame->zoneId == 4 || (s8)frame->zoneId == -1) {
            frame->index = 0;
            for (;;) {
            case 17:
            case 20: {
                s8 idx = frame->index;
                if (idx >= ScriptImports.Zlist__Getcount(vars->zoneList4)) {
                    break;
                }
                SF.SendCommand(
                    ScriptImports.Zlist__Getref(vars->zoneList4, (s8)frame->index),
                    frame->command.zmsg,
                    frame->command.pData,
                    pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 18)) {
                    return 0.0f;
                }
            }
            case 18:
            case 19:
                frame->index++;
                if (__ob_rt_check_timeout(pSS, 20)) {
                    return 0.0f;
                }
            }
        }
    case 21:
        if ((s8)frame->zoneId == 5 || (s8)frame->zoneId == -1) {
            frame->index = 0;
            for (;;) {
            case 22:
            case 25: {
                s8 idx = frame->index;
                if (idx >= ScriptImports.Zlist__Getcount(vars->zoneList5)) {
                    break;
                }
                SF.SendCommand(
                    ScriptImports.Zlist__Getref(vars->zoneList5, (s8)frame->index),
                    frame->command.zmsg,
                    frame->command.pData,
                    pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 23)) {
                    return 0.0f;
                }
            }
            case 23:
            case 24:
                frame->index++;
                if (__ob_rt_check_timeout(pSS, 25)) {
                    return 0.0f;
                }
            }
        }
        break;
    case 26:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderdualcontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bartenderdualcontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lightsLocked = 0;
        ScriptImports.Zlist__Getcount(pScriptVariables->doorList);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderdualcontroller_OpenOrCloseDoor(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DualControllerVars {
        u8 pad_00[8];
        REF doorList;
    };
    struct SetDoorFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        volatile u8 doorIndex;
    };
    typedef char check_dual_9d30_layout[(sizeof(void *) != 4 || (sizeof(struct DualControllerVars) == 0x0C && sizeof(struct SetDoorFrame) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Bartenderdualcontroller_Variables *vars = pSS->m_pScriptVariables;
    struct SetDoorFrame *frame = (struct SetDoorFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->flags.b0) {
            SF.SendCommand(
                ScriptImports.Zlist__Getref(vars->doorList, (s8)frame->doorIndex),
                MSG_msg_lockdoor,
                NULL,
                pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        } else {
            SF.SendCommand(
                ScriptImports.Zlist__Getref(vars->doorList, (s8)frame->doorIndex),
                MSG_msg_unlockdoor,
                NULL,
                pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 2:
    case 3:
        if (frame->flags.b1) {
            struct { s32 arg; } openArg = { 0 };
            SF.SendCommand(
                ScriptImports.Zlist__Getref(vars->doorList, (s8)frame->doorIndex),
                MSG_dooropen,
                &openArg,
                pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        } else {
            struct { s32 arg; } closeArg = { 0 };
            SF.SendCommand(
                ScriptImports.Zlist__Getref(vars->doorList, (s8)frame->doorIndex),
                MSG_doorclose,
                &closeArg,
                pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Bartenderdualcontroller_Imports(ScriptState *pSS) {
    M11_M11_Bartenderdualcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->dualRoomReceiver, sizeof(pScriptVariables->dualRoomReceiver));
    SF.Input(&pScriptVariables->importedRef10, sizeof(pScriptVariables->importedRef10));
    SF.Input(&pScriptVariables->importedRef14, sizeof(pScriptVariables->importedRef14));
    SF.Input(&pScriptVariables->importedRef18, sizeof(pScriptVariables->importedRef18));
    SF.Input(&pScriptVariables->importedRef1C, sizeof(pScriptVariables->importedRef1C));
    SF.Input(&pScriptVariables->importedRef20, sizeof(pScriptVariables->importedRef20));
    SF.Input(&pScriptVariables->importedRefC, sizeof(pScriptVariables->importedRefC));
    SF.Input(&pScriptVariables->doorList, sizeof(pScriptVariables->doorList));
}

f32 M11_M11_Bartenderdualcontroller_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bartenderdualcontroller_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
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

void M11_M11_Bartenderdualcontroller_on_evm11_bartenderdead(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Bartenderdualcontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->lightsLocked = 1;
}

typedef union {
    M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_Frame M11_M11_Bartenderdualcontroller_OpenOrCloseDoors;
    M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame M11_M11_Bartenderdualcontroller_ToggleZoneLists;
} M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor1_Children;

void M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor1(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 activate : 1;
        u8 immediately : 1;
        u8 : 6;
        s8 group;
        u8 pad16[2];
        f32 delay;
    } LightingArguments;
    typedef char check_lighting_arguments[(sizeof(void *) != 4 || sizeof(LightingArguments) == 0x1C) ? 1 : -1];
    const M11_M11_Bartenderdualcontroller_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor1_Children));
    volatile LightingArguments *arguments;

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    arguments = (volatile LightingArguments *)pFrame;
    if (!variables->lightsLocked) {
        arguments->group = 2;
        arguments->activate = 0;
        __ob_rt_call(pSS, pFrame, 10, &M11_M11_Bartenderdualcontroller_ToggleZoneLists_fc);
        arguments->group = 0;
        arguments->activate = 1;
        arguments->immediately = 0;
        arguments->delay = 0.0f;
        __ob_rt_call(pSS, pFrame, 11, &M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_fc);
        SF.SendScriptCommand(variables->dualRoomReceiver, MSG_evm11_dualroomafteradoor, NULL, pSS->m_rThis);
    }
    SF.Free(pFrame);
}

typedef union {
    M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_Frame M11_M11_Bartenderdualcontroller_OpenOrCloseDoors;
    M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame M11_M11_Bartenderdualcontroller_ToggleZoneLists;
} M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor2_Children;

void M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor2(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 activate : 1;
        u8 immediately : 1;
        u8 : 6;
        s8 group;
        u8 pad16[2];
        f32 delay;
    } LightingArguments;
    typedef char check_lighting_arguments[(sizeof(void *) != 4 || sizeof(LightingArguments) == 0x1C) ? 1 : -1];
    const M11_M11_Bartenderdualcontroller_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor2_Children));
    volatile LightingArguments *arguments;

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    arguments = (volatile LightingArguments *)pFrame;
    if (!variables->lightsLocked) {
        arguments->group = 3;
        arguments->activate = 0;
        __ob_rt_call(pSS, pFrame, 12, &M11_M11_Bartenderdualcontroller_ToggleZoneLists_fc);
        arguments->group = 1;
        arguments->activate = 1;
        arguments->immediately = 0;
        arguments->delay = 0.0f;
        __ob_rt_call(pSS, pFrame, 13, &M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_fc);
        SF.SendScriptCommand(variables->dualRoomReceiver, MSG_evm11_dualroomafteradoor, NULL, pSS->m_rThis);
    }
    SF.Free(pFrame);
}

typedef union {
    M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_Frame M11_M11_Bartenderdualcontroller_OpenOrCloseDoors;
    M11_M11_Bartenderdualcontroller_ToggleObjectList_Frame M11_M11_Bartenderdualcontroller_ToggleObjectList;
    M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame M11_M11_Bartenderdualcontroller_ToggleZoneLists;
} M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor3_Children;

void M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor3(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 activate : 1;
        u8 immediately : 1;
        u8 : 6;
        s8 group;
        u8 pad16[2];
        f32 delay;
    } LightingArguments;
    typedef char check_lighting_arguments[(sizeof(void *) != 4 || sizeof(LightingArguments) == 0x1C) ? 1 : -1];
    const M11_M11_Bartenderdualcontroller_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor3_Children));
    volatile LightingArguments *arguments;

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    arguments = (volatile LightingArguments *)pFrame;
    if (!variables->lightsLocked) {
        arguments->group = 4;
        arguments->activate = 0;
        __ob_rt_call(pSS, pFrame, 14, &M11_M11_Bartenderdualcontroller_ToggleZoneLists_fc);
        arguments->activate = 1;
        __ob_rt_call(pSS, pFrame, 15, &M11_M11_Bartenderdualcontroller_ToggleObjectList_fc);
        arguments->group = 2;
        arguments->activate = 1;
        arguments->immediately = 0;
        arguments->delay = 0.0f;
        __ob_rt_call(pSS, pFrame, 16, &M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_fc);
        SF.SendScriptCommand(variables->dualRoomReceiver, MSG_evm11_dualroomafteradoor, NULL, pSS->m_rThis);
    }
    SF.Free(pFrame);
}

void M11_M11_Bartenderdualcontroller_on_evm11_dual_controldoor(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u32 lightsLocked : 1;
        u32 : 31;
        REF dualRoomReceiver;
    } BartenderDualVariables;
    typedef struct {
        LocalVarEntry header;
        u8 activate : 1;
        u8 immediately : 1;
        u8 : 6;
        s8 group;
        u8 pad16[2];
        f32 delay;
    } LightingArguments;
    typedef char check_lighting_arguments[(sizeof(void *) != 4 || sizeof(LightingArguments) == 0x1C) ? 1 : -1];
    typedef struct {
        s8 bartender;
        u8 activate;
        u8 immediately;
    } BartenderLightsRequest;
    const BartenderLightsRequest *request = pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_Frame));
    volatile LightingArguments *arguments;

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    arguments = (volatile LightingArguments *)pFrame;
    arguments->group = request->bartender;
    arguments->activate = request->activate != 0;
    arguments->immediately = request->immediately != 0;
    arguments->delay = 0.0f;
    __ob_rt_call(pSS, pFrame, 8, &M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_fc);
    SF.Free(pFrame);
}

void M11_M11_Bartenderdualcontroller_on_evm11_dual_controldoorend(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u32 lightsLocked : 1;
        u32 : 31;
        REF dualRoomReceiver;
    } BartenderDualVariables;
    typedef struct {
        LocalVarEntry header;
        u8 activate : 1;
        u8 immediately : 1;
        u8 : 6;
        s8 group;
        u8 pad16[2];
        f32 delay;
    } LightingArguments;
    typedef char check_lighting_arguments[(sizeof(void *) != 4 || sizeof(LightingArguments) == 0x1C) ? 1 : -1];
    enum { EveryBartender = -1 };
    LocalVarEntry *pFrame = SF.Alloc(sizeof(M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_Frame));
    volatile LightingArguments *arguments;

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    arguments = (volatile LightingArguments *)pFrame;
    arguments->group = EveryBartender;
    arguments->activate = 0;
    arguments->immediately = 1;
    arguments->delay = 5.0f;
    __ob_rt_call(pSS, pFrame, 9, &M11_M11_Bartenderdualcontroller_OpenOrCloseDoors_fc);
    SF.Free(pFrame);
}

void M11_M11_Bartenderdualcontroller_on_evm11_dual_controlenvironmentlight(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm11_dual_controlenvironmentlight_Payload *payload = pData;
    M11_M11_Bartenderdualcontroller_ToggleObjectList_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M11_M11_Bartenderdualcontroller_ToggleObjectList_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    *(u8 *)&callFrame->toggleFlags = (*(u8 *)&callFrame->toggleFlags & 0xFE) | (payload->enabled != 0);
    __ob_rt_call(pSS, &callFrame->header, 7, &M11_M11_Bartenderdualcontroller_ToggleObjectList_fc);
    SF.Free(callFrame);
}

void M11_M11_Bartenderdualcontroller_on_evm11_dual_controlspotlight(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm11_dual_controlspotlight_Payload *payload = pData;
    M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M11_M11_Bartenderdualcontroller_ToggleZoneLists_Frame *)callFrame)->zoneIndex = payload->zoneIndex;
    *(volatile u8 *)&callFrame->toggleFlags = (*(volatile u8 *)&callFrame->toggleFlags & 0xFE) | (payload->enabled != 0);
    __ob_rt_call(pSS, &callFrame->header, 6, &M11_M11_Bartenderdualcontroller_ToggleZoneLists_fc);
    SF.Free(callFrame);
}

void M11_M11_Bartenderdualcontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_evm11_dualroomafterdoor1:
        M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor1(pSS, msg, pData);
        return;
    case MSG_evm11_dualroomafterdoor3:
        M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor3(pSS, msg, pData);
        return;
    case MSG_evm11_dualroomafterdoor2:
        M11_M11_Bartenderdualcontroller_on_evm11_dualroomafterdoor2(pSS, msg, pData);
        return;
    case MSG_evm11_bartenderdead:
        M11_M11_Bartenderdualcontroller_on_evm11_bartenderdead(pSS, msg, pData);
        return;
    case MSG_evm11_dual_controldoorend:
        M11_M11_Bartenderdualcontroller_on_evm11_dual_controldoorend(pSS, msg, pData);
        return;
    case MSG_evm11_dual_controlenvironmentlight:
        M11_M11_Bartenderdualcontroller_on_evm11_dual_controlenvironmentlight(pSS, msg, pData);
        return;
    case MSG_evm11_dual_controldoor:
        M11_M11_Bartenderdualcontroller_on_evm11_dual_controldoor(pSS, msg, pData);
        return;
    case MSG_evm11_dual_controlspotlight:
        M11_M11_Bartenderdualcontroller_on_evm11_dual_controlspotlight(pSS, msg, pData);
        return;
    }
    return;
}

f32 M11_M11_Bartenderdualcontroller_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Bartenderdualcontroller_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Bartenderdualcontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M11_M11_Bartenderdualcontroller_StaticImports(ScriptState *pSS) {
}

void M11_M11_Bartenderdualcontroller_Initialize(void) {
}

void M11_M11_Bartenderdualcontroller_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Bartenderdualcontroller_UnpackStaticResources(ScriptState *pSS) {
}
