#include "openblood/decompiled.h"
#include "M06_M06_Socializingtourist.h"

typedef struct {
    LocalVarEntry header;
    s32 alternateSpot;
    s32 primarySpot;
    s32 tourist;
    s32 touristCount;
    s32 primarySpotBase;
    s32 primarySpotCount;
    s32 alternateSpotBase;
    s32 alternateSpotCount;
    REF touristObject;
    REF touristScript;
    REF primarySpots;
    REF tourists;
    REF alternateSpots;
} M06_M06_Socializingtouristlistscript_root_enter_Frame;
typedef char check_m06_m06_socializingtouristlistscript_root_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Socializingtouristlistscript_root_enter_Frame) == 0x48) ? 1 : -1];

#define M06_M06_SOCIALIZINGTOURISTLISTSCRIPT_VARIABLES

extern s8 M06_M06_Socializingtourist_savedPrimarySpotsExhausted[3];
extern s8 M06_M06_Socializingtourist_savedAlternateSpotsExhausted[3];
extern s8 M06_M06_Socializingtourist_savedPrimarySpotOwners[33];
extern u8 M06_M06_Socializingtourist_savedPrimarySpotCount;
extern u8 M06_M06_Socializingtourist_savedGroupCount;
extern u8 M06_M06_Socializingtourist_savedTouristCount;
extern u8 M06_M06_Socializingtourist_savedAlternateSpotCount;
extern REF M06_M06_Socializingtourist_savedScripts[60];
extern s8 M06_M06_Socializingtourist_savedAlternateSpotOwners[63];

const FUNCTIONCONTROLLER M06_M06_Socializingtouristlistscript_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Socializingtouristlistscript_root_run_fc;
const STATECONTROLLER M06_M06_Socializingtouristlistscript_root;
f32 M06_M06_Socializingtouristlistscript_root_enter(ScriptState *pSS);
void M06_M06_Socializingtouristlistscript_Imports(ScriptState *pSS);
f32 M06_M06_Socializingtouristlistscript_root_run(ScriptState *pSS);
void M06_M06_Socializingtouristlistscript_StaticImports(ScriptState *pSS);
void M06_M06_Socializingtouristlistscript_Initialize(void);
void M06_M06_Socializingtouristlistscript_UnpackResources(ScriptState *pSS);
void M06_M06_Socializingtouristlistscript_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M06_M06_Socializingtouristlistscript_root_enter_fc = { M06_M06_Socializingtouristlistscript_root_enter, sizeof(M06_M06_Socializingtouristlistscript_root_enter_Frame), SC_LOCALS_SIZE(M06_M06_Socializingtouristlistscript_root_enter_Frame, alternateSpot), 0 };
const FUNCTIONCONTROLLER M06_M06_Socializingtouristlistscript_root_run_fc = { M06_M06_Socializingtouristlistscript_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M06_M06_Socializingtouristlistscript_root = { &M06_M06_Socializingtouristlistscript_root_run_fc, &M06_M06_Socializingtouristlistscript_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
static const SAVEGAMESTATICS M06_M06_Socializingtouristlistscript_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Socializingtouristlistscript = {
    "M06_M06_Socializingtouristlistscript",
    0x0,
    0x0,
    &M06_M06_Socializingtouristlistscript_root,
    0,
    0,
    0,
    M06_M06_Socializingtouristlistscript_Initialize,
    M06_M06_Socializingtouristlistscript_statics,
    M06_M06_Socializingtouristlistscript_Imports,
    M06_M06_Socializingtouristlistscript_StaticImports,
    M06_M06_Socializingtouristlistscript_UnpackResources,
    M06_M06_Socializingtouristlistscript_UnpackStaticResources,
    0
};

f32 M06_M06_Socializingtouristlistscript_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 alternateSpot;
        s32 primarySpot;
        s32 tourist;
        s32 touristCount;
        s32 primarySpotBase;
        s32 primarySpotCount;
        s32 alternateSpotBase;
        s32 alternateSpotCount;
        REF touristObject;
        REF touristScript;
        REF primarySpots;
        REF tourists;
        REF alternateSpots;
    } TouristListFrame;
    typedef char check_tourist_list_frame[(sizeof(void *) != 4 || sizeof(TouristListFrame) == 0x48) ? 1 : -1];
    typedef struct {
        u8 beforeGroupSize[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, socialFlags) + 0x1];
        s8 groupSize;
        s8 primarySpotBase;
        u8 group;
        u8 groupFirstTourist;
        s8 alternateSpotBase;
        u8 beforeTouristIndex[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, selfIndex) - SC_MEMBER_END(M06_M06_Socializingtourist_Variables, alternateBase)];
        s8 touristIndex;
        u8 beforePrimarySpots[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, primarySpotList) - SC_MEMBER_END(M06_M06_Socializingtourist_Variables, selfIndex)];
        REF primarySpots;
        u8 beforeAlternateSpots[SC_MEMBER_OFFSET(M06_M06_Socializingtourist_Variables, alternateSpotList) - SC_MEMBER_END(M06_M06_Socializingtourist_Variables, primarySpotList)];
        REF alternateSpots;
    } SocializingTouristVariables;
    typedef char check_tourist_variables[(sizeof(void *) != 4 || sizeof(SocializingTouristVariables) == 0x2AC) ? 1 : -1];
    enum { NoSpotOwner = -1 };
#define touristVariables ((SocializingTouristVariables *)tourist->m_pScriptVariables)
    volatile TouristListFrame *frame = (volatile TouristListFrame *)__ob_rt_frame(pSS);
    ScriptState *tourist;
    f32 missingTourist;

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->touristObject = pSS->m_rThis;
        frame->tourists = frame->touristObject;
        frame->touristCount = ScriptImports.Zlist__Getcount(frame->tourists);
        frame->alternateSpotBase = (s8)M06_M06_Socializingtourist_savedAlternateSpotCount;
        frame->primarySpotBase = (s8)M06_M06_Socializingtourist_savedPrimarySpotCount;
        frame->tourist = 0;
touristLoop:
    case 2:
    case 12:
        if (frame->tourist >= frame->touristCount) {
            goto touristsRegistered;
        }
        frame->touristObject = ScriptImports.Zlist__Getref(frame->tourists, frame->tourist);
        M06_M06_Socializingtourist_savedScripts[frame->tourist + (s8)M06_M06_Socializingtourist_savedTouristCount] =
            SF.FindScriptStateByRef(frame->touristObject, "m06.m06_socializingtourist");
        frame->touristScript = SF.FindScriptStateByRef(frame->touristObject, "m06.m06_socializingtourist");
        tourist = SF.GetAlienScriptState(frame->touristScript);
        missingTourist = SC_TERMINATE;
        if (tourist == NULL) {
            return missingTourist;
        }
        touristVariables->groupSize = frame->touristCount;
        touristVariables->touristIndex = frame->tourist + M06_M06_Socializingtourist_savedTouristCount;
        touristVariables->group = M06_M06_Socializingtourist_savedGroupCount;
        touristVariables->groupFirstTourist = M06_M06_Socializingtourist_savedTouristCount;
        touristVariables->alternateSpotBase = frame->alternateSpotBase;
        touristVariables->primarySpotBase = frame->primarySpotBase;
        if (frame->tourist == 0) {
            tourist = SF.GetAlienScriptState(frame->touristScript);
            missingTourist = SC_TERMINATE;
            if (tourist == NULL) {
                return missingTourist;
            }
            frame->alternateSpots = touristVariables->alternateSpots;
            frame->alternateSpotCount = ScriptImports.Zlist__Getcount(frame->alternateSpots);
            frame->alternateSpot = 0;
alternateSpotLoop:
        case 3:
        case 5:
            if (frame->alternateSpot >= frame->alternateSpotCount) {
                goto alternateSpotsFreed;
            }
            tourist = SF.GetAlienScriptState(frame->touristScript);
            missingTourist = SC_TERMINATE;
            if (tourist == NULL) {
                return missingTourist;
            }
            M06_M06_Socializingtourist_savedAlternateSpotOwners[touristVariables->alternateSpotBase + frame->alternateSpot] =
                NoSpotOwner;
        case 4:
            frame->alternateSpot++;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
            goto alternateSpotLoop;
alternateSpotsFreed:
        case 6:
            M06_M06_Socializingtourist_savedAlternateSpotCount += frame->alternateSpotCount;
            tourist = SF.GetAlienScriptState(frame->touristScript);
            missingTourist = SC_TERMINATE;
            if (tourist == NULL) {
                return missingTourist;
            }
            frame->primarySpots = touristVariables->primarySpots;
            frame->primarySpotCount = ScriptImports.Zlist__Getcount(frame->primarySpots);
            frame->primarySpot = 0;
primarySpotLoop:
        case 7:
        case 9:
            if (frame->primarySpot >= frame->primarySpotCount) {
                goto primarySpotsFreed;
            }
            tourist = SF.GetAlienScriptState(frame->touristScript);
            missingTourist = SC_TERMINATE;
            if (tourist == NULL) {
                return missingTourist;
            }
            M06_M06_Socializingtourist_savedPrimarySpotOwners[touristVariables->primarySpotBase + frame->primarySpot] =
                NoSpotOwner;
        case 8:
            frame->primarySpot++;
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
            goto primarySpotLoop;
primarySpotsFreed:
        case 10:
            M06_M06_Socializingtourist_savedPrimarySpotCount += frame->primarySpotCount;
        }
    case 11:
        frame->tourist++;
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
        goto touristLoop;
touristsRegistered:
    case 13:
        M06_M06_Socializingtourist_savedTouristCount += frame->touristCount;
        M06_M06_Socializingtourist_savedPrimarySpotsExhausted[(s8)M06_M06_Socializingtourist_savedGroupCount] = 0;
        M06_M06_Socializingtourist_savedAlternateSpotsExhausted[(s8)M06_M06_Socializingtourist_savedGroupCount] = 0;
        M06_M06_Socializingtourist_savedGroupCount += 1;
    }
    return __ob_rt_return(pSS);
#undef touristVariables
}

void M06_M06_Socializingtouristlistscript_Imports(ScriptState *pSS) {
}

f32 M06_M06_Socializingtouristlistscript_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M06_M06_Socializingtouristlistscript_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Socializingtouristlistscript_root_enter_fc);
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

void M06_M06_Socializingtouristlistscript_StaticImports(ScriptState *pSS) {
}

void M06_M06_Socializingtouristlistscript_Initialize(void) {
}

void M06_M06_Socializingtouristlistscript_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Socializingtouristlistscript_UnpackStaticResources(ScriptState *pSS) {
}
