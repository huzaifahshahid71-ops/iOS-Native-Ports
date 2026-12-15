#include "openblood/decompiled.h"
#include "M08_Socializingtourist.h"

typedef struct {
    LocalVarEntry header;
    s32 spot;
    s32 tourist;
    s32 firstSpot;
    s32 touristCount;
    s32 spotBase;
    s32 spotCount;
    REF touristObject;
    REF touristScript;
    REF spots;
    REF tourists;
} M08_M08_Socializingtouristlistscript_root_enter_Frame;
typedef char check_m08_m08_socializingtouristlistscript_root_enter_frame[(sizeof(void *) != 4 || sizeof(M08_M08_Socializingtouristlistscript_root_enter_Frame) == 0x3c) ? 1 : -1];

#define M08_M08_SOCIALIZINGTOURISTLISTSCRIPT_VARIABLES

extern u32 M08_Socializingtourist_savedRegisteredTourists;
extern u32 M08_Socializingtourist_savedRegisteredSpots;

extern REF M08_Socializingtourist_savedTouristScripts[50];

extern s32 M08_Socializingtourist_savedSpotOwners[50];

const FUNCTIONCONTROLLER M08_M08_Socializingtouristlistscript_root_enter_fc;
const FUNCTIONCONTROLLER M08_M08_Socializingtouristlistscript_root_run_fc;
const STATECONTROLLER M08_M08_Socializingtouristlistscript_root;
f32 M08_M08_Socializingtouristlistscript_root_enter(ScriptState *pSS);
void M08_M08_Socializingtouristlistscript_Imports(ScriptState *pSS);
f32 M08_M08_Socializingtouristlistscript_root_run(ScriptState *pSS);
void M08_M08_Socializingtouristlistscript_StaticImports(ScriptState *pSS);
void M08_M08_Socializingtouristlistscript_Initialize(void);
void M08_M08_Socializingtouristlistscript_UnpackResources(ScriptState *pSS);
void M08_M08_Socializingtouristlistscript_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M08_M08_Socializingtouristlistscript_root_enter_fc = { M08_M08_Socializingtouristlistscript_root_enter, sizeof(M08_M08_Socializingtouristlistscript_root_enter_Frame), SC_LOCALS_SIZE(M08_M08_Socializingtouristlistscript_root_enter_Frame, spot), 0 };
const FUNCTIONCONTROLLER M08_M08_Socializingtouristlistscript_root_run_fc = { M08_M08_Socializingtouristlistscript_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M08_M08_Socializingtouristlistscript_root = { &M08_M08_Socializingtouristlistscript_root_run_fc, &M08_M08_Socializingtouristlistscript_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
static const SAVEGAMESTATICS M08_M08_Socializingtouristlistscript_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_M08_Socializingtouristlistscript = {
    "M08_M08_Socializingtouristlistscript",
    0x0,
    0x0,
    &M08_M08_Socializingtouristlistscript_root,
    0,
    0,
    0,
    M08_M08_Socializingtouristlistscript_Initialize,
    M08_M08_Socializingtouristlistscript_statics,
    M08_M08_Socializingtouristlistscript_Imports,
    M08_M08_Socializingtouristlistscript_StaticImports,
    M08_M08_Socializingtouristlistscript_UnpackResources,
    M08_M08_Socializingtouristlistscript_UnpackStaticResources,
    0
};

f32 M08_M08_Socializingtouristlistscript_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 spot;
        s32 tourist;
        s32 firstSpot;
        s32 touristCount;
        s32 spotBase;
        s32 spotCount;
        REF touristObject;
        REF touristScript;
        REF spots;
        REF tourists;
    } TouristListFrame;
    typedef char check_tourist_list_frame[(sizeof(void *) != 4 || sizeof(TouristListFrame) == 0x3C) ? 1 : -1];
    typedef struct {
        u8 beforeGroupSize[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, groupCount)];
        s32 groupSize;
        u8 beforeGroupFirstTourist[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, groupStart) - SC_MEMBER_END(M08_Socializingtourist_Variables, groupCount)];
        s32 groupFirstTourist;
        s32 firstSpot;
        u8 beforeTouristIndex[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, selfIndex) - SC_MEMBER_END(M08_Socializingtourist_Variables, firstSpotIndex)];
        s32 touristIndex;
        u8 beforeSpots[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, spotList) - SC_MEMBER_END(M08_Socializingtourist_Variables, selfIndex)];
        REF spots;
    } SocializingTouristVariables;
    typedef char check_tourist_variables[(sizeof(void *) != 4 || sizeof(SocializingTouristVariables) == 0x398) ? 1 : -1];
    typedef struct {
        REF scripts[50];
    } TouristScriptTable;
    typedef struct {
        s32 owners[50];
    } SpotOwnerTable;
    enum { NoSpotOwner = -1,
        SpotLabelOffset = 200,
        SpotLabelRed = 0xFF0000 };
#define registeredTourists (M08_Socializingtourist_savedRegisteredTourists)
#define registeredSpots (M08_Socializingtourist_savedRegisteredSpots)
#define touristScripts (((TouristScriptTable *)M08_Socializingtourist_savedTouristScripts)->scripts)
#define spotOwners (((SpotOwnerTable *)M08_Socializingtourist_savedSpotOwners)->owners)
    volatile TouristListFrame *frame = (volatile TouristListFrame *)__ob_rt_frame(pSS);
    ScriptState *tourist;
    SocializingTouristVariables *variables;
    f32 missingTourist;

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->touristObject = pSS->m_rThis;
        frame->tourists = frame->touristObject;
        frame->touristCount = ScriptImports.Zlist__Getcount(frame->tourists);
        frame->spotBase = registeredSpots;
        frame->tourist = 0;
touristLoop:
    case 2:
    case 8:
        if (frame->tourist >= frame->touristCount) {
            goto touristsRegistered;
        }
        frame->touristObject = ScriptImports.Zlist__Getref(frame->tourists, frame->tourist);
        touristScripts[frame->tourist + registeredTourists] =
            SF.FindScriptStateByRef(frame->touristObject, "m08.socializingtourist");
        frame->touristScript = SF.FindScriptStateByRef(frame->touristObject, "m08.socializingtourist");
        tourist = SF.GetAlienScriptState(frame->touristScript);
        missingTourist = SC_TERMINATE;
        if (tourist == NULL) {
            return missingTourist;
        }
        variables = tourist->m_pScriptVariables;
        variables->groupSize = frame->touristCount;
        variables->touristIndex = frame->tourist + registeredTourists;
        variables->groupFirstTourist = registeredTourists;
        variables->firstSpot = frame->spotBase;
        if (frame->tourist == 0) {
            tourist = SF.GetAlienScriptState(frame->touristScript);
            missingTourist = SC_TERMINATE;
            if (tourist == NULL) {
                return missingTourist;
            }
            frame->spots = ((SocializingTouristVariables *)tourist->m_pScriptVariables)->spots;
            frame->spotCount = ScriptImports.Zlist__Getcount(frame->spots);
            frame->firstSpot = ((SocializingTouristVariables *)tourist->m_pScriptVariables)->firstSpot;
            frame->spot = 0;
spotLoop:
        case 3:
        case 5:
            if (frame->spot >= frame->spotCount) {
                goto spotsFreed;
            }
            spotOwners[frame->firstSpot + frame->spot] = NoSpotOwner;
            tourist = SF.GetAlienScriptState(frame->touristScript);
            missingTourist = SC_TERMINATE;
            if (tourist == NULL) {
                return missingTourist;
            }
            ScriptImports.Debugfunctions__Addpermanentscripttext(
                ScriptImports.Zlist__Getref(frame->spots, frame->tourist), SpotLabelOffset, SpotLabelRed, "%d",
                frame->spot + ((SocializingTouristVariables *)tourist->m_pScriptVariables)->groupFirstTourist);
        case 4:
            frame->spot++;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
            goto spotLoop;
spotsFreed:
        case 6:
            registeredSpots += frame->spotCount;
        }
    case 7:
        frame->tourist++;
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
        goto touristLoop;
touristsRegistered:
    case 9:
        registeredTourists += frame->touristCount;
    }
    return __ob_rt_return(pSS);
#undef registeredTourists
#undef registeredSpots
#undef touristScripts
#undef spotOwners
}

void M08_M08_Socializingtouristlistscript_Imports(ScriptState *pSS) {
}

f32 M08_M08_Socializingtouristlistscript_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M08_M08_Socializingtouristlistscript_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M08_M08_Socializingtouristlistscript_root_enter_fc);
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
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M08_M08_Socializingtouristlistscript_StaticImports(ScriptState *pSS) {
}

void M08_M08_Socializingtouristlistscript_Initialize(void) {
}

void M08_M08_Socializingtouristlistscript_UnpackResources(ScriptState *pSS) {
}

void M08_M08_Socializingtouristlistscript_UnpackStaticResources(ScriptState *pSS) {
}
