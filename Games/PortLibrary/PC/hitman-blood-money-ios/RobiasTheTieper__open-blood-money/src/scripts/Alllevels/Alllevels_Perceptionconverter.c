#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Perceptionconverter.h"
#include "shared-scripts.h"
#include "Alllevels/Human.h"
#include "Alllevels/Civilian.h"

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit16_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    ScriptPerception event;
} Alllevels_Perceptionconverter_IsInterestPointPerception_Frame;
typedef char check_alllevels_perceptionconverter_isinterestpointperception_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IsInterestPointPerception_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    ScriptPerception event;
} Alllevels_Perceptionconverter_IsSoundPerceptionResult_Frame;
typedef char check_alllevels_perceptionconverter_issoundperceptionresult_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IsSoundPerceptionResult_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isVisual;
    u8 unknown15[3];
    u32 unknown18;
    u8 unknown1C[36];
} Alllevels_Perceptionconverter_IsVisualPerceptionResult_Frame;
typedef char check_alllevels_perceptionconverter_isvisualperceptionresult_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IsVisualPerceptionResult_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sDifficultySettings settings;
} Alllevels_Perceptionconverter_DebugLogDifficultySettings_Frame;
typedef char check_alllevels_perceptionconverter_debuglogdifficultysettings_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_DebugLogDifficultySettings_Frame) == 0xb8) ? 1 : -1];

extern u8 Alllevels_Perceptionconverter_savedDebugOutput;
extern u8 Alllevels_Perceptionconverter_savedStatic0;
extern u8 Alllevels_Perceptionconverter_savedStatic2;
extern u32 Alllevels_Perceptionconverter_savedHitmanActor;
extern ScriptBloodTrailStatus Alllevels_Perceptionconverter_savedBloodTrails[5];
extern u8 Alllevels_Perceptionconverter_savedDifficultyRead;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern u32 Alllevels_Perceptionconverter_savedDifficultyLevel;
extern u32 Alllevels_Perceptionconverter_savedNotoriety;
extern REF Alllevels_Perceptionconverter_savedHitman;

extern f32 Alllevels_Perceptionconverter_savedStatic10;

extern f32 Alllevels_Perceptionconverter_savedStatic11;

const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HandleBloodStainPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HandleLostPerceptionSource_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyVisualPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IdleState_run_fc;
const STATECONTROLLER Alllevels_Perceptionconverter_IdleState;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifySoundPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_RollRecognitionLevel_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_fc;
#ifndef ALLLEVELS_VISUAL_KIND_BITS_IN_MISSION_AND_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsMovementVisible_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit25_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit22_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit18_fc;
#endif
#ifdef ALLLEVELS_HIDE_VISIBLE_AND_MIN_INTEREST_IN_PERCEPTIONCONVERTER
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
const FUNCTIONCONTROLLER Alllevels_Human_HideVisibleTypes_fc;
#endif
#ifndef ALLLEVELS_VISUAL_KIND_BITS_IN_MISSION_AND_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit16_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit26_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit20_fc;
#endif
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit17_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit23_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit27_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit19_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit11_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsInterestPointPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSoundPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsVisualPerception_fc;
#ifndef ALLLEVELS_PERCEPTION_HELPERS_IN_MODULE_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetScriptPriority_fc;
#endif
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToDangerousPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToInterestingPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_EnterIdle_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToStrangePerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ScriptPausedState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ScriptPausedState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_CallEnterIdle_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ScriptPausedState_run_fc;
const STATECONTROLLER Alllevels_Perceptionconverter_ScriptPausedState;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DebugLogDifficultySettings_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_NoOpStub1_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_NoOpStub2_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_NoOpStub3_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_NoOpStub4_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_root_run_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_RestoreSavedBehaviorStates_fc;
const STATECONTROLLER Alllevels_Perceptionconverter_root;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SaveBehaviorStates_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
f32 Alllevels_Perceptionconverter_HandleBloodStainPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HandleLostPerceptionSource(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ClassifyVisualPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_IdleState_run(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_root_enter(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ClassifySoundPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ClassifyPerceptionLevel(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_RollRecognitionLevel(ScriptState *pSS);
void Alllevels_Perceptionconverter_Imports(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_IdleLookAtIfNotLooking(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_FilterPerceptionEvent(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored(ScriptState *pSS);
#ifndef ALLLEVELS_VISUAL_KIND_BITS_IN_MISSION_AND_SUPPORT
f32 Alllevels_Perceptionconverter_IsMovementVisible(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit25(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit22(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit18(ScriptState *pSS);
#endif
#ifdef ALLLEVELS_HIDE_VISIBLE_AND_MIN_INTEREST_IN_PERCEPTIONCONVERTER
f32 Alllevels_Perceptionconverter_SetMinInterestLevel(ScriptState *pSS);
f32 Alllevels_Human_HideVisibleTypes(ScriptState *pSS);
#endif
#ifndef ALLLEVELS_VISUAL_KIND_BITS_IN_MISSION_AND_SUPPORT
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit16(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit26(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit20(ScriptState *pSS);
#endif
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit17(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit23(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit27(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit19(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit11(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_IsInterestPointPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_IsSoundPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_IsContainerSuspicious(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_IsSameTargetAndDress(ScriptState *pSS);
#ifndef ALLLEVELS_PERCEPTION_HELPERS_IN_MODULE_SUPPORT
f32 Alllevels_Perceptionconverter_IsVisualPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_SetScriptPriority(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_LookAtIfNotAlready(ScriptState *pSS);
#endif
void Alllevels_Perceptionconverter_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_on_decalvisible(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_on_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_on_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_on_pausescript(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_on_settarget(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_on_updatescriptpriority(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Perceptionconverter_ReactToDangerousPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ReactToInterestingPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_EnterIdle(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_DispatchPerceptionToHandler(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ReactToStrangePerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ReactToSuspiciousPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ReactToThreateningPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_F13(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel(ScriptState *pSS);
void Alllevels_Perceptionconverter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Perceptionconverter_ScriptPausedState_enter(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ScriptPausedState_destroy(ScriptState *pSS);
void Alllevels_Perceptionconverter_ScriptPausedState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_ScriptPausedState_on_unpausescript(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Perceptionconverter_ScriptPausedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Perceptionconverter_CallEnterIdle(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ScriptPausedState_run(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_DebugLogDifficultySettings(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_NoOpStub1(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_NoOpStub2(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_NoOpStub3(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_NoOpStub4(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_root_run(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_RestoreSavedBehaviorStates(ScriptState *pSS);
void Alllevels_Perceptionconverter_StaticImports(ScriptState *pSS);
void Alllevels_Perceptionconverter_Initialize(void);
f32 Alllevels_Perceptionconverter_SaveBehaviorStates(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_StorePerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ComputePerceptionPriority(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_SetFightTarget(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_SetAlertLevel(ScriptState *pSS);
void Alllevels_Perceptionconverter_UnpackResources(ScriptState *pSS);
void Alllevels_Perceptionconverter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Perceptionconverter_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Perceptionconverter_EnterIdle_fc,
    &Alllevels_Perceptionconverter_ReactToInterestingPerception_fc,
    &Alllevels_Perceptionconverter_ReactToStrangePerception_fc,
    &Alllevels_Perceptionconverter_ReactToSuspiciousPerception_fc,
    &Alllevels_Perceptionconverter_ReactToThreateningPerception_fc,
    &Alllevels_Perceptionconverter_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_F13_fc,
    &Alllevels_Perceptionconverter_FilterPerceptionEvent_fc,
    &Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc,
};
enum {
    VSlot_ComputePerceptionPriority = 1,
    VSlot_EnterIdle = 3
};
typedef struct {
    LocalVarEntry header;
    SC_POINTER_SLOT(u32) arguments[1];
} Alllevels_Perceptionconverter_NoOpStub1_Frame;
typedef struct {
    LocalVarEntry header;
    SC_POINTER_SLOT(u32) arguments[10];
} Alllevels_Perceptionconverter_NoOpStub2_Frame;
typedef struct {
    LocalVarEntry header;
    SC_POINTER_SLOT(u32) arguments[1];
} Alllevels_Perceptionconverter_NoOpStub3_Frame;
typedef struct {
    LocalVarEntry header;
    SC_POINTER_SLOT(u32) arguments[1];
} Alllevels_Perceptionconverter_NoOpStub4_Frame;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HandleBloodStainPerception_fc = { Alllevels_Perceptionconverter_HandleBloodStainPerception, sizeof(Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame), SC_LOCALS_SIZE(Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame, type), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HandleLostPerceptionSource_fc = { Alllevels_Perceptionconverter_HandleLostPerceptionSource, sizeof(Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame), SC_LOCALS_SIZE(Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame, flags), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyVisualPerception_fc = { Alllevels_Perceptionconverter_ClassifyVisualPerception, sizeof(Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame), SC_LOCALS_SIZE(Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame, optionFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IdleState_run_fc = { Alllevels_Perceptionconverter_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_root_enter_fc = { Alllevels_Perceptionconverter_root_enter, sizeof(Alllevels_Perceptionconverter_root_enter_Frame), SC_LOCALS_SIZE(Alllevels_Perceptionconverter_root_enter_Frame, trailIndex), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifySoundPerception_fc = { Alllevels_Perceptionconverter_ClassifySoundPerception, sizeof(Alllevels_Perceptionconverter_ClassifySoundPerception_Frame), SC_LOCALS_SIZE(Alllevels_Perceptionconverter_ClassifySoundPerception_Frame, resultLevel), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc = { Alllevels_Perceptionconverter_ClassifyPerceptionLevel, sizeof(Alllevels_Perceptionconverter_ClassifyPerceptionLevel_Frame), SC_LOCALS_SIZE(Alllevels_Perceptionconverter_ClassifyPerceptionLevel_Frame, classifyFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_RollRecognitionLevel_fc = { Alllevels_Perceptionconverter_RollRecognitionLevel, sizeof(Alllevels_Perceptionconverter_RollRecognitionLevel_Frame), SC_LOCALS_SIZE(Alllevels_Perceptionconverter_RollRecognitionLevel_Frame, threateningChance), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_fc = { Alllevels_Perceptionconverter_IdleLookAtIfNotLooking, sizeof(Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc = { Alllevels_Perceptionconverter_FilterPerceptionEvent, sizeof(Alllevels_Perceptionconverter_FilterPerceptionEvent_Frame), SC_LOCALS_SIZE(Alllevels_Perceptionconverter_FilterPerceptionEvent_Frame, unknown43), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_fc = { Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored, sizeof(Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_Frame), 0, 0 };
#ifndef ALLLEVELS_VISUAL_KIND_BITS_IN_MISSION_AND_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsMovementVisible_fc = { Alllevels_Perceptionconverter_IsMovementVisible, sizeof(Alllevels_Perceptionconverter_IsMovementVisible_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit25_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit25, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit25_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit22_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit22, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit22_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit18_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit18, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit18_Frame), 0, 0 };
#endif
#ifdef ALLLEVELS_HIDE_VISIBLE_AND_MIN_INTEREST_IN_PERCEPTIONCONVERTER
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc = { Alllevels_Perceptionconverter_SetMinInterestLevel, sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Human_HideVisibleTypes_fc = { Alllevels_Human_HideVisibleTypes, sizeof(Alllevels_Human_HideVisibleTypes_Frame), SC_LOCALS_SIZE(Alllevels_Human_HideVisibleTypes_Frame, visibleMask), 0 };
#endif
#ifndef ALLLEVELS_VISUAL_KIND_BITS_IN_MISSION_AND_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit16_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit16, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit26_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit26, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit26_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit20_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit20, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit20_Frame), 0, 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit17_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit17, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit17_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit23_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit23, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit27_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit27, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit27_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit19_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit19, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit19_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit11_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit11, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit11_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsInterestPointPerception_fc = { Alllevels_Perceptionconverter_IsInterestPointPerception, sizeof(Alllevels_Perceptionconverter_IsInterestPointPerception_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSoundPerception_fc = { Alllevels_Perceptionconverter_IsSoundPerception, sizeof(Alllevels_Perceptionconverter_IsSoundPerception_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc = { Alllevels_Perceptionconverter_IsContainerSuspicious, sizeof(Alllevels_Perceptionconverter_IsContainerSuspicious_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc = { Alllevels_Perceptionconverter_IsSameTargetAndDress, sizeof(Alllevels_Perceptionconverter_IsSameTargetAndDress_Frame), 0, 0 };
#ifndef ALLLEVELS_PERCEPTION_HELPERS_IN_MODULE_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsVisualPerception_fc = { Alllevels_Perceptionconverter_IsVisualPerception, sizeof(Alllevels_Perceptionconverter_IsVisualPerception_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetScriptPriority_fc = { Alllevels_Perceptionconverter_SetScriptPriority, sizeof(Alllevels_Perceptionconverter_SetScriptPriority_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc = { Alllevels_Perceptionconverter_LookAtIfNotAlready, sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame), 0, 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToDangerousPerception_fc = { Alllevels_Perceptionconverter_ReactToDangerousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToInterestingPerception_fc = { Alllevels_Perceptionconverter_ReactToInterestingPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_EnterIdle_fc = { Alllevels_Perceptionconverter_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc = { Alllevels_Perceptionconverter_DispatchPerceptionToHandler, sizeof(Alllevels_Perceptionconverter_DispatchPerceptionToHandler_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToStrangePerception_fc = { Alllevels_Perceptionconverter_ReactToStrangePerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToSuspiciousPerception_fc = { Alllevels_Perceptionconverter_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToThreateningPerception_fc = { Alllevels_Perceptionconverter_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc = { Alllevels_Perceptionconverter_F13, sizeof(Alllevels_Perceptionconverter_F13_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc = { Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel, sizeof(Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc = { Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel, sizeof(Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ScriptPausedState_enter_fc = { Alllevels_Perceptionconverter_ScriptPausedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ScriptPausedState_destroy_fc = { Alllevels_Perceptionconverter_ScriptPausedState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_CallEnterIdle_fc = { Alllevels_Perceptionconverter_CallEnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ScriptPausedState_run_fc = { Alllevels_Perceptionconverter_ScriptPausedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DebugLogDifficultySettings_fc = { Alllevels_Perceptionconverter_DebugLogDifficultySettings, sizeof(Alllevels_Perceptionconverter_DebugLogDifficultySettings_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_NoOpStub1_fc = { Alllevels_Perceptionconverter_NoOpStub1, sizeof(Alllevels_Perceptionconverter_NoOpStub1_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_NoOpStub2_fc = { Alllevels_Perceptionconverter_NoOpStub2, sizeof(Alllevels_Perceptionconverter_NoOpStub2_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_NoOpStub3_fc = { Alllevels_Perceptionconverter_NoOpStub3, sizeof(Alllevels_Perceptionconverter_NoOpStub3_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_NoOpStub4_fc = { Alllevels_Perceptionconverter_NoOpStub4, sizeof(Alllevels_Perceptionconverter_NoOpStub4_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_root_run_fc = { Alllevels_Perceptionconverter_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_Frame, behaviorState), SC_MEMBER_END(Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_Frame, behaviorState), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_fc = { Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates, sizeof(Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_Frame), 0, Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_RestoreSavedBehaviorStates_fc = { Alllevels_Perceptionconverter_RestoreSavedBehaviorStates, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SaveBehaviorStates_fc = { Alllevels_Perceptionconverter_SaveBehaviorStates, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc = { Alllevels_Perceptionconverter_StorePerception, sizeof(Alllevels_Perceptionconverter_StorePerception_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc = { Alllevels_Perceptionconverter_ComputePerceptionPriority, sizeof(Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame), SC_LOCALS_SIZE(Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame, alertBonus), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc = { Alllevels_Perceptionconverter_SetFightTarget, sizeof(Alllevels_Perceptionconverter_SetFightTarget_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc = { Alllevels_Perceptionconverter_SetAlertLevel, sizeof(Alllevels_Perceptionconverter_SetAlertLevel_Frame), 0, 0 };
static unsigned short Alllevels_Perceptionconverter_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_Variables, objectInteraction), SC_MEMBER_END(Alllevels_Perceptionconverter_Variables, respondToThreat), FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_Variables, savedTurnTowardSource), SC_MEMBER_END(Alllevels_Perceptionconverter_Variables, savedObjectInteraction), FIXUP_END };
const STATECONTROLLER Alllevels_Perceptionconverter_root = { &Alllevels_Perceptionconverter_root_run_fc, &Alllevels_Perceptionconverter_root_enter_fc, 0, 0, Alllevels_Perceptionconverter_functions, 1, 1, 0, Alllevels_Perceptionconverter_root_strings };
const STATECONTROLLER Alllevels_Perceptionconverter_IdleState = { &Alllevels_Perceptionconverter_IdleState_run_fc, 0, 0, 0, Alllevels_Perceptionconverter_functions, 2, 1, &Alllevels_Perceptionconverter_root, 0 };
const STATECONTROLLER Alllevels_Perceptionconverter_ScriptPausedState = { &Alllevels_Perceptionconverter_ScriptPausedState_run_fc, &Alllevels_Perceptionconverter_ScriptPausedState_enter_fc, &Alllevels_Perceptionconverter_ScriptPausedState_destroy_fc, Alllevels_Perceptionconverter_ScriptPausedState_messages, Alllevels_Perceptionconverter_functions, 2, 1, &Alllevels_Perceptionconverter_root, 0 };
static const SCRIPTIMPORT Alllevels_Perceptionconverter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
extern u8 Alllevels_Perceptionconverter_savedStatic0;
extern u8 Alllevels_Perceptionconverter_savedDebugOutput;
extern u8 Alllevels_Perceptionconverter_savedStatic2;
extern ScriptBloodTrailStatus Alllevels_Perceptionconverter_savedBloodTrails[5];
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u32 Alllevels_Perceptionconverter_savedHitmanActor;
extern u32 Alllevels_Perceptionconverter_savedDifficultyLevel;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern u8 Alllevels_Perceptionconverter_savedDifficultyRead;
extern u32 Alllevels_Perceptionconverter_savedNotoriety;
static const SAVEGAMESTATICS Alllevels_Perceptionconverter_statics[] = { { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedStatic0), &Alllevels_Perceptionconverter_savedStatic0 }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedDebugOutput), &Alllevels_Perceptionconverter_savedDebugOutput }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedStatic2), &Alllevels_Perceptionconverter_savedStatic2 }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedBloodTrails), Alllevels_Perceptionconverter_savedBloodTrails }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedHitman), &Alllevels_Perceptionconverter_savedHitman }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedHitmanActor), &Alllevels_Perceptionconverter_savedHitmanActor }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedDifficultyLevel), &Alllevels_Perceptionconverter_savedDifficultyLevel }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedDifficultySettings), &Alllevels_Perceptionconverter_savedDifficultySettings }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedDifficultyRead), &Alllevels_Perceptionconverter_savedDifficultyRead }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedNotoriety), &Alllevels_Perceptionconverter_savedNotoriety }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedStatic10), &Alllevels_Perceptionconverter_savedStatic10 }, { SGST_RAW, sizeof(Alllevels_Perceptionconverter_savedStatic11), &Alllevels_Perceptionconverter_savedStatic11 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Perceptionconverter = {
    "Alllevels_Perceptionconverter",
    sizeof(Alllevels_Perceptionconverter_Variables),
    0x0,
    &Alllevels_Perceptionconverter_root,
    0,
    0,
    Alllevels_Perceptionconverter_ProcessMessage,
    Alllevels_Perceptionconverter_Initialize,
    Alllevels_Perceptionconverter_statics,
    Alllevels_Perceptionconverter_Imports,
    Alllevels_Perceptionconverter_StaticImports,
    Alllevels_Perceptionconverter_UnpackResources,
    Alllevels_Perceptionconverter_UnpackStaticResources,
    Alllevels_Perceptionconverter_properties
};

f32 Alllevels_Perceptionconverter_HandleBloodStainPerception(ScriptState *pSS) {
    enum { SuppressBloodStainPerception = 2,
        RemoveBloodDecals = 0x400 };
    ScriptPerception packet;
    ScriptPerception report;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    u16 resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    const Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame *frame = (Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame *)pFrame;
    volatile Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame *saved = (volatile Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame *)pFrame;
    f32 *const lastDecalRemoval = &Alllevels_Perceptionconverter_savedStatic10;
    REF actor;
    void (*send)(REF, ZMSG, void *, REF);
    ePerceptionType event;
    f32 distance;

    switch (resumeIndex) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags & SuppressBloodStainPerception) {
            break;
        }
        saved->time = ScriptImports.Engine__Gettime();
        saved->level = eInterestlevel_Strange;
        saved->type = ePerceptionType_BloodStain;
        saved->pos = saved->position;
        saved->distancetopos = ScriptImports.Zgeom__Getdistancetopos(pSS->m_rThis, &frame->position);
        saved->info = ePerceptionInfo_NONE;
        if ((((const volatile Alllevels_Perceptionconverter_Variables *)variables)->flags & RemoveBloodDecals) &&
            0.5f < (saved->time - *lastDecalRemoval)) {
            ScriptImports.Zhm3Actor__Removedecal(pSS->m_rThis, saved->decalId);
            *lastDecalRemoval = saved->time;
        }
        event = saved->type;
        send = SF.SendScriptCommand;
        distance = saved->distancetopos;
        actor = ((const volatile ScriptState *)pSS)->m_rThis;
        report.distance = distance;
        ((volatile ScriptPerception *)&report)->type = event;
        ((volatile v3 *)&report.pos)->x = saved->pos.x;
        ((volatile v3 *)&report.pos)->y = saved->pos.y;
        report.pos.z = saved->pos.z;
        ((volatile ScriptPerception *)&report)->source = saved->source;
        report.level = saved->level;
        report.dress = saved->dress;
        {
            f32 time = saved->time;
            ePerceptionInfo info = saved->info;
            report.time = time;
            report.info = info;
        }
        packet = report;
        send(actor, MSG_perception, &packet, actor);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HandleLostPerceptionSource(ScriptState *pSS) {
    enum { AppearanceSlot = 2,
        AppearanceMatches = 1 };
    ScriptPerception packet;
    ScriptPerception report;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    u16 resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame *frame = (Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame *)pFrame;
    volatile Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame *saved = (volatile Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame *)pFrame;
    Alllevels_Perceptionconverter_IsSameTargetAndDress_Frame *appearance;
    u16 frameSize;
    REF actor;

    switch (resumeIndex) {
    case 0:
        frameSize = SC_VIRTUAL_FUNCTION(pSS, AppearanceSlot)->m_lInputSize;
        if (frameSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(frameSize);
            if (pFrame->m_pNextVariables == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        saved->perception.dress = 0;
        if (saved->source == Alllevels_Perceptionconverter_savedHitman) {
            variables->lastVisualKind = 0;
            variables->lastVisualFlags = 0;
            saved->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            variables->lastHitmanSeen = ScriptImports.Engine__Gettime();
        }
        appearance = (Alllevels_Perceptionconverter_IsSameTargetAndDress_Frame *)pFrame->m_pNextVariables;
        appearance->target = saved->source;
        appearance->dress = *(const volatile REF *)&saved->perception.dress;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, AppearanceSlot));
        return SC_CONTINUE;
    case 2:
        frame->flags = (frame->flags & ~AppearanceMatches) |
            (((const volatile Alllevels_Perceptionconverter_IsSameTargetAndDress_Frame *)pFrame->m_pNextVariables)->result & AppearanceMatches);
        if (saved->flags & AppearanceMatches & 0xff) {
            variables->flags &= ~PERCEPTION_FLAG_BLOWN_DISGUISE;
        }
        if (saved->source != variables->perception.source ||
            variables->perception.dress != saved->perception.dress) {
            break;
        }
        if ((u32)variables->perception.type >= ePerceptionType_SourceNotVisible) {
            break;
        }
        frame->perception.type = ePerceptionType_SourceNotVisible;
        saved->perception.distance =
            ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, saved->source);
        ScriptImports.Scene__Getobjectposition(&frame->perception.pos, saved->source);
        saved->perception.time = ScriptImports.Engine__Gettime();
        {
            eInterestlevel level = variables->perception.level;
            saved->perception.source = saved->source;
            saved->perception.level = level;
        }
        saved->perception.info = ePerceptionInfo_NONE;
        variables->perception.distance = saved->perception.distance;
        variables->perception.pos = saved->perception.pos;
        variables->perception.time = saved->perception.time;
        ((volatile Alllevels_Perceptionconverter_Variables *)variables)->perception.dress = saved->perception.dress;
        {
            ePerceptionType kind = saved->perception.type;
            f32 distance = saved->perception.distance;
            report.type = kind;
            ((volatile ScriptPerception *)&report)->distance = distance;
        }
        ((volatile v3 *)&report.pos)->x = saved->perception.pos.x;
        ((volatile v3 *)&report.pos)->y = saved->perception.pos.y;
        report.pos.z = saved->perception.pos.z;
        ((volatile ScriptPerception *)&report)->source = saved->perception.source;
        ((volatile ScriptPerception *)&report)->level = saved->perception.level;
        {
            __typeof__(report.dress) dress = saved->perception.dress;
            f32 time = saved->perception.time;
            report.dress = dress;
            ePerceptionInfo info = saved->perception.info;
            actor = pSS->m_rThis;
            report.info = info;
            report.time = time;
        }
        packet = report;
        SF.SendScriptCommand(actor, MSG_perception, &packet, actor);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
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

typedef union {
    Alllevels_Perceptionconverter_HasLastVisualKindBit27_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit27;
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
} Alllevels_Perceptionconverter_ClassifyVisualPerception_Children;

f32 Alllevels_Perceptionconverter_ClassifyVisualPerception(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 0x10];
        u8 checkRes : 1;
        u8 containerRes : 1;
        u8 bodyCheckRes : 1;
        u8 blownDisguise : 1;
    } FrameBitFlags;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
    } BitResultArgs;
    typedef struct {
        LocalVarEntry header;
        s32 flags;
        u32 extraFlags;
        REF cameraRef;
        REF subject;
        u8 flagsByte;
        u8 pad25[3];
        s32 trailNum;
        REF bodyOrigSuit;
        REF bodyOrigSuit2;
        REF hitmanSuit2;
        REF hitmanSuit1;
        REF alienCiv;
        eInterestlevel evaluatedLevel;
        ScriptPerception perception;
    } VisualPercFrame;
    typedef char check_visual_perc_frame[(sizeof(void *) != 4 ||
                                             (SC_MEMBER_OFFSET(VisualPercFrame, cameraRef) == 0x1C &&
                                                 SC_MEMBER_OFFSET(VisualPercFrame, subject) == 0x20 &&
                                                 SC_MEMBER_OFFSET(VisualPercFrame, perception) == 0x44 &&
                                                 sizeof(VisualPercFrame) == 0x6C))
            ? 1
            : -1];
    typedef struct {
        u8 pad0[SC_MEMBER_OFFSET(Alllevels_Civilian_Variables, gender)];
        s32 civType;
    } AlienCivVars;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF dress;
        REF target;
    } CheckDisguiseArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF container;
    } ContainerCheckArgs;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        s32 flags;
        u32 extraFlags;
        ScriptPerception perception;
    } ClassifyPercArgs;
    typedef struct {
        LocalVarEntry header;
        REF dress;
        REF target;
    } BlowDisguiseArgs;
    typedef struct {
        eInterestlevel cameraRef;
        ScriptPerception perception;
    } CameraPerceptionMsg;
    typedef char check_camera_perc_msg[(sizeof(void *) != 4 ||
                                           (SC_MEMBER_OFFSET(CameraPerceptionMsg, perception) == 4 &&
                                               sizeof(CameraPerceptionMsg) == 0x2C))
            ? 1
            : -1];
    enum {
        BaseFrameSize = sizeof(Alllevels_Perceptionconverter_ClassifyVisualPerception_Children),
        SlotCheckDisguise = 2,
        SlotCheckContainer = 10,
        SlotClassify = 12,
    };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    FrameBitFlags *frameBits = (FrameBitFlags *)pFrame;
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;
    VisualPercFrame *frame = (VisualPercFrame *)pFrame;
    volatile VisualPercFrame *vframe = (volatile VisualPercFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotCheckDisguise)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotCheckContainer)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotClassify)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags & PERCEPTION_FLAG_VISION_SUPPRESSED) {
            break;
        }
        variables->speechReason = ePerceptionInfo_NONE;
        vframe->perception.time = ScriptImports.Engine__Gettime();
        vframe->perception.dress = 0;
        if (vframe->subject == Alllevels_Perceptionconverter_savedHitman) {
            variables->lastVisualKind = vframe->flags;
            variables->lastVisualFlags = vframe->extraFlags;
            vframe->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        }
        {
            volatile CheckDisguiseArgs *args = (volatile CheckDisguiseArgs *)pFrame->m_pNextVariables;
            args->target = vframe->subject;
            args->dress = vframe->perception.dress;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, SlotCheckDisguise));
            return SC_CONTINUE;
        }
    case 2:
        vframeBits->checkRes =
            ((const BitResultArgs *)pFrame->m_pNextVariables)->status.result;
        vframeBits->blownDisguise =
            vframeBits->checkRes;
        if (vframe->flags & VISIBLE_InCloset) {
            vframe->perception.type = ePerceptionType_HitmanHidingInCloset;
        } else if (vframeBits->blownDisguise) {
            vframe->perception.type = ePerceptionType_TargetVisible;
            variables->blownDisguise = 1;
        } else if (vframe->flags & VISIBLE_IntrudedFriskBox) {
            vframe->perception.type = ePerceptionType_HitmanIntrudedFriskBox;
        } else if ((vframe->flags & VISIBLE_InUnallowedZone) && !(variables->flags & PERCEPTION_FLAG_CIVILIAN_PERCEPTION)) {
            vframe->perception.type = ePerceptionType_HitmanTrespasing;
        } else if ((vframe->flags & VISIBLE_Climbing) && !(variables->flags & PERCEPTION_FLAG_CIVILIAN_PERCEPTION)) {
            vframe->perception.type = ePerceptionType_HitmanClimbing;
        } else if (vframe->flags & VISIBLE_HumanShield) {
            vframe->perception.type = ePerceptionType_HitmanHumanShield;
        } else if (vframe->flags & VISIBLE_Hitman) {
            vframe->perception.type = ePerceptionType_HitmanVisible;
        } else if (vframe->flags & VISIBLE_Body) {
            vframe->perception.type = ePerceptionType_CorpseVisible;
            if (!(variables->flags & 0x400)) {
                if (ScriptImports.Zhm3Actor__Isbodybag(pSS->m_rThis, vframe->subject)) {
                    break;
                }
            }
        } else if (vframe->flags & VISIBLE_Weapon) {
            if (ScriptImports.Item__Isitemontopofelevator(vframe->subject)) {
                break;
            }
            if (ScriptImports.Zhm3Actor__Isinorusingelevator(pSS->m_rThis)) {
                break;
            }
            vframe->perception.type = ePerceptionType_WeaponVisible;
        } else if (vframe->flags < 0) {
            if (!ScriptImports.Item__Isitemcontainer(vframe->subject)) {
                break;
            }
            if (variables->flags & PERCEPTION_FLAG_NO_RAGDOLL_DEATH) {
                break;
            }
            if (ScriptImports.Item__Isitemontopofelevator(vframe->subject)) {
                break;
            }
            if (ScriptImports.Zhm3Actor__Isinorusingelevator(pSS->m_rThis)) {
                break;
            }
            if (ScriptImports.Silevelcontrol__Iscontainerallowedhere(vframe->subject)) {
                ScriptImports.Zhm3Actor__Makeiteminvisible(pSS->m_rThis, vframe->subject);
                break;
            }
            if (ScriptImports.Scene__Getdistancebetweenobjects(
                    Alllevels_Perceptionconverter_savedHitman, vframe->subject) < 150.0f) {
                ((volatile ContainerCheckArgs *)pFrame->m_pNextVariables)->container = vframe->subject;
                __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, SlotCheckContainer));
                return SC_CONTINUE;
            }
            vframe->perception.type = ePerceptionType_ItemVisible;
        } else if (ScriptImports.Bloodtrail__Isbloodtrail(vframe->subject)) {
            vframe->trailNum = ScriptImports.Bloodtrail__Gettrailnumber(vframe->subject);
            if (Alllevels_Perceptionconverter_savedBloodTrails[vframe->trailNum].investigators >= 3) {
                break;
            }
            if (!(variables->flags & 0x400) &&
                Alllevels_Perceptionconverter_savedBloodTrails[vframe->trailNum].skipped != 0) {
                break;
            }
            vframe->perception.type = ePerceptionType_BloodTrail;
        }
check_body:
        if (vframe->perception.type == ePerceptionType_CorpseVisible) {
            if (vframe->flags & VISIBLE_HitmanNearBody) {
                vframe->hitmanSuit1 = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
                vframe->bodyOrigSuit2 = ScriptImports.Zhm3Actor__Getoriginalsuit(pSS->m_rThis, vframe->subject);
                if (ScriptImports.Zhm3Actor__Ishitmandraggingactor(pSS->m_rThis, vframe->subject)) {
                    vframe->alienCiv = SF.FindScriptStateByRef(vframe->subject, "alllevels.civilian");
                    if (vframe->alienCiv != 0) {
                        ScriptState *alien = SF.GetAlienScriptState(vframe->alienCiv);
                        if (alien == NULL) {
                            return SC_TERMINATE;
                        }
                        if (((const AlienCivVars *)alien->m_pScriptVariables)->civType == 1) {
                            variables->speechReason = ePerceptionInfo_DRAGGINGFEMALEBODY;
                        } else {
                            variables->speechReason = ePerceptionInfo_DRAGGINGMALEBODY;
                        }
                    }
                    vframe->subject = Alllevels_Perceptionconverter_savedHitman;
                    vframe->perception.type = ePerceptionType_TargetVisible;
                    vframe->perception.dress = vframe->hitmanSuit1;
                    vframe->flags = VISIBLE_DraggingBody;
                    {
                        volatile BlowDisguiseArgs *args = (volatile BlowDisguiseArgs *)pFrame->m_pNextVariables;
                        args->target = Alllevels_Perceptionconverter_savedHitman;
                        args->dress = vframe->hitmanSuit1;
                        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_SetFightTarget_fc);
                        return SC_CONTINUE;
                    }
                }
                if (ScriptImports.Zhm3Actor__Isactorbeingkilled(pSS->m_rThis, vframe->subject)) {
                    vframe->subject = Alllevels_Perceptionconverter_savedHitman;
                    vframe->perception.type = ePerceptionType_TargetVisible;
                    vframe->perception.dress = vframe->hitmanSuit1;
                    vframe->flags = VISIBLE_Attacking;
                    {
                        volatile BlowDisguiseArgs *args = (volatile BlowDisguiseArgs *)pFrame->m_pNextVariables;
                        args->target = Alllevels_Perceptionconverter_savedHitman;
                        args->dress = vframe->hitmanSuit1;
                        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_SetFightTarget_fc);
                        return SC_CONTINUE;
                    }
                }
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_HasLastVisualKindBit27_fc);
                return SC_CONTINUE;
            }
        }
    case 4:
    case 5:
    case 7:
    case 8:
classify_perc:
        vframe->perception.source = vframe->subject;
        vframe->perception.distance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vframe->subject);
        ScriptImports.Scene__Getobjectposition(&frame->perception.pos, vframe->subject);
        {
            ClassifyPercArgs *args = (ClassifyPercArgs *)pFrame->m_pNextVariables;
            args->perception = frame->perception;
            args->flags = vframe->flags;
            args->extraFlags = vframe->extraFlags;
            __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, SlotClassify));
            return SC_CONTINUE;
        }
    case 3:
        frameBits->containerRes =
            ((const BitResultArgs *)pFrame->m_pNextVariables)->status.result;
        if (!vframeBits->containerRes) {
            break;
        }
        vframe->perception.type = ePerceptionType_ItemVisible;
        goto check_body;
    case 6:
        frameBits->bodyCheckRes =
            ((const BitResultArgs *)pFrame->m_pNextVariables)->status.result;
        if (vframeBits->bodyCheckRes &&
            ((vframe->flags & VISIBLE_NewBody) || (vframe->flags & VISIBLE_BodyStripped))) {
            vframe->subject = Alllevels_Perceptionconverter_savedHitman;
            vframe->perception.type = ePerceptionType_TargetVisible;
            vframe->perception.dress = vframe->hitmanSuit1;
            vframe->flags = VISIBLE_Attacking;
            {
                volatile BlowDisguiseArgs *args = (volatile BlowDisguiseArgs *)pFrame->m_pNextVariables;
                args->target = Alllevels_Perceptionconverter_savedHitman;
                args->dress = vframe->hitmanSuit1;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_SetFightTarget_fc);
                return SC_CONTINUE;
            }
        }
        if (ScriptImports.Zhm3Actor__Iswearingclothes(pSS->m_rThis, vframe->subject) == 0 &&
            vframe->hitmanSuit1 == vframe->bodyOrigSuit2) {
            vframe->subject = Alllevels_Perceptionconverter_savedHitman;
            vframe->perception.type = ePerceptionType_TargetVisible;
            vframe->perception.dress = vframe->hitmanSuit1;
            vframe->flags = VISIBLE_Attacking;
            {
                volatile BlowDisguiseArgs *args = (volatile BlowDisguiseArgs *)pFrame->m_pNextVariables;
                args->target = Alllevels_Perceptionconverter_savedHitman;
                args->dress = vframe->hitmanSuit1;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_SetFightTarget_fc);
                return SC_CONTINUE;
            }
        }
        goto classify_perc;
    case 9:
        vframe->evaluatedLevel = ((const volatile ClassifyPercArgs *)pFrame->m_pNextVariables)->result;
        vframe->perception.level = vframe->evaluatedLevel;
        vframe->perception.info = variables->speechReason;
        if (vframe->perception.level == eInterestlevel_Threatening &&
            vframe->perception.source == Alllevels_Perceptionconverter_savedHitman) {
            vframe->perception.type = ePerceptionType_TargetVisible;
            variables->blownDisguise = 1;
            frameBits->blownDisguise = 1;
            {
                volatile BlowDisguiseArgs *args = (volatile BlowDisguiseArgs *)pFrame->m_pNextVariables;
                args->target = Alllevels_Perceptionconverter_savedHitman;
                args->dress = vframe->perception.dress;
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Perceptionconverter_SetFightTarget_fc);
                return SC_CONTINUE;
            }
        }
    case 10:
        if (vframeBits->blownDisguise) {
            variables->perception.distance = vframe->perception.distance;
            variables->perception.pos = vframe->perception.pos;
            variables->perception.time = vframe->perception.time;
            variables->perception.dress = vframe->perception.dress;
        }
        if (vframe->perception.type == ePerceptionType_CorpseVisible &&
            ScriptImports.Zhm3Actor__Iswearingclothes(pSS->m_rThis, vframe->perception.source) == 0) {
            vframe->bodyOrigSuit = ScriptImports.Zhm3Actor__Getoriginalsuit(pSS->m_rThis, vframe->perception.source);
            vframe->hitmanSuit2 = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            if (vframe->hitmanSuit2 == vframe->bodyOrigSuit) {
                ScriptImports.Zhm3Actor__Setsuspectedsuit(pSS->m_rThis, vframe->hitmanSuit2);
            }
        }
        if (vframe->cameraRef != 0) {
            CameraPerceptionMsg msg;
            volatile CameraPerceptionMsg *copy = &msg;
            REF camRef = frame->cameraRef;
            typedef void (*SendCmdFn)(REF, s32, void *, REF);
            SendCmdFn sendCmd = *(SendCmdFn volatile *)&SF.SendCommand;
            ePerceptionType type = vframe->perception.type;
            f32 dist;
            REF source;
            eInterestlevel level;
            REF dress;
            f32 time;
            ePerceptionInfo info;
            msg.cameraRef = (eInterestlevel)camRef;
            dist = vframe->perception.distance;
            copy->perception.type = type;
            copy->perception.distance = dist;
            copy->perception.pos.x = vframe->perception.pos.x;
            copy->perception.pos.y = vframe->perception.pos.y;
            {
                f32 z = vframe->perception.pos.z;
                source = vframe->perception.source;
                copy->perception.pos.z = z;
                copy->perception.source = source;
            }
            level = vframe->perception.level;
            dress = vframe->perception.dress;
            copy->perception.level = level;
            time = vframe->perception.time;
            copy->perception.dress = dress;
            info = vframe->perception.info;
            copy->perception.time = time;
            msg.perception.info = info;
            (*sendCmd)(pSS->m_rThis, MSG_cameraperception, &msg, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
        } else {
            union {
                volatile ScriptPerception snapshot;
                ScriptPerception payload;
            } packet;
            ScriptPerception msg;
            volatile ScriptPerception *copy = &msg;
            ePerceptionType type = vframe->perception.type;
            f32 dist = vframe->perception.distance;
            REF actor = *(volatile REF *)&pSS->m_rThis;
            REF source;
            eInterestlevel level;
            REF dress;
            f32 time;
            ePerceptionInfo info;
            msg.distance = dist;
            copy->type = type;
            copy->pos.x = vframe->perception.pos.x;
            copy->pos.y = vframe->perception.pos.y;
            {
                f32 z = vframe->perception.pos.z;
                source = vframe->perception.source;
                copy->pos.z = z;
                copy->source = source;
            }
            level = vframe->perception.level;
            dress = vframe->perception.dress;
            copy->level = level;
            time = vframe->perception.time;
            copy->dress = dress;
            info = vframe->perception.info;
            copy->time = time;
            copy->info = info;
            packet.snapshot = msg;
            SF.SendScriptCommand(actor, MSG_perception, &packet.payload, actor);
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        }
        break;
    case 11:
    case 12:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_IdleState_run(ScriptState *pSS) {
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

f32 Alllevels_Perceptionconverter_root_enter(ScriptState *pSS) {
    typedef struct {
        u32 flags;
        u32 lastVisualFlags;
        s32 lastVisualKind;
        f32 moveSpeedMultiplier;
        f32 lastHitmanSeen;
        f32 lastInterestTime;
        u8 pad18[SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_Variables, lastInterestSource) - SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_Variables, dress)];
        s32 lastInterestSource;
        SC_POINTER_SLOT(eInterestlevel) objectInteraction;
        SC_POINTER_SLOT(eInterestlevel) turnTowardSource;
        SC_POINTER_SLOT(eInterestlevel) idleState;
        SC_POINTER_SLOT(eInterestlevel) approachSource;
        SC_POINTER_SLOT(eInterestlevel) protectDoor;
        SC_POINTER_SLOT(eInterestlevel) respondToThreat;
        eInterestlevel alertLevel;
        eInterestlevel speechContext;
        eInterestlevel moveSet;
        eInterestlevel pathStatus;
        u8 beforePerception[SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_Variables, perception) - SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_Variables, speechReason)];
        ScriptPerception initialPerception;
        u8 beforeLevels[SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_Variables, cutThroatLevel) - SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_Variables, lastPerception)];
        eInterestlevel cutThroatLevel;
        eInterestlevel dieLevel;
        eInterestlevel distractionLevel;
        eInterestlevel doorLevel;
        eInterestlevel emptyLevel;
        eInterestlevel explosionLevel;
        eInterestlevel footStepLevel;
        eInterestlevel helpRequestLevel;
        eInterestlevel impactLevel;
        eInterestlevel moaningLevel;
        eInterestlevel painLevel;
        eInterestlevel shotLevel;
        eInterestlevel silentShotLevel;
        eInterestlevel strangulatedLevel;
    } PerceptionConverterVariables;
    typedef char check_perc_vars[(sizeof(void *) != 4 || sizeof(PerceptionConverterVariables) == 0xEC) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile s32 trailIndex;
    } PerceptionRootFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptPerception perception;
    } PerceptionCallArgs;
    typedef struct {
        LocalVarEntry header;
        sDifficultySettings settings;
    } DifficultyCallArgs;
    enum {
        MinimumChildFrameSize = sizeof(Alllevels_Perceptionconverter_DebugLogDifficultySettings_Frame),
        VirtualClassifySlot = 1,
        BloodTrailSlotCount = 5,
        PercFlagVisionSuppressed = 1 << 1,
        PercFlagHearingSuppressed = 1 << 2,
        PercFlagUpperBodyLocked = 1 << 4,
        PercFlagIgnoreHelpRequests = 1 << 5,
        PercFlag6 = 1 << 6,
        PercFlagIgnoreNotoriety = 1 << 7,
        PercFlagNoRagdollDeath = 1 << 8,
        PercFlagCivilianPerception = 1 << 9,
        PercFlag10 = 1 << 10,
        PercFlagRunToPositionActive = 1 << 11,
        PercFlagLookAtEnabled = 1 << 12,
        PercFlagHasPriorityOverride = 1 << 13,
        PercFlagBlownDisguise = 1 << 14,
        PercFlag15 = 1 << 15,
    };

    u32 childSize = MinimumChildFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PerceptionConverterVariables *variables = pSS->m_pScriptVariables;
    PerceptionRootFrame *frame = (PerceptionRootFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u32 slotSize = SC_VIRTUAL_FUNCTION(pSS, VirtualClassifySlot)->m_lInputSize;
        if (slotSize > childSize) {
            childSize = slotSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(childSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = (u16)childSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->lastInterestSource = 0;
        variables->lastVisualKind = 0;
        variables->lastVisualFlags = 0;
        variables->moveSpeedMultiplier = 1.0f;
        variables->footStepLevel = eInterestlevel_Neutral;
        variables->doorLevel = eInterestlevel_Neutral;
        variables->idleState = eInterestlevel_Neutral;
        variables->turnTowardSource = eInterestlevel_Neutral;
        variables->approachSource = eInterestlevel_Neutral;
        variables->protectDoor = eInterestlevel_Neutral;
        variables->respondToThreat = eInterestlevel_Neutral;
        variables->objectInteraction = eInterestlevel_Neutral;
        variables->speechContext = eInterestlevel_Neutral;
        variables->lastInterestTime = 0.0f;
        variables->lastHitmanSeen = 0.0f;
        variables->moveSet = eInterestlevel_Neutral;
        variables->alertLevel = eInterestlevel_Neutral;
        variables->shotLevel = eInterestlevel_Suspicious;
        variables->painLevel = eInterestlevel_Suspicious;
        variables->dieLevel = eInterestlevel_Suspicious;
        variables->helpRequestLevel = eInterestlevel_Suspicious;
        variables->flags &= ~PercFlagVisionSuppressed;
        variables->flags &= ~PercFlagHearingSuppressed;
        variables->flags &= ~PercFlag10;
        variables->flags |= PercFlagCivilianPerception;
        variables->flags &= ~PercFlagUpperBodyLocked;
        variables->flags &= ~PercFlagIgnoreHelpRequests;
        variables->flags |= PercFlag6;
        variables->flags |= PercFlagNoRagdollDeath;
        variables->flags &= ~PercFlagIgnoreNotoriety;
        variables->flags &= ~PercFlagBlownDisguise;
        variables->flags &= ~PercFlag15;
        variables->flags &= ~PercFlagRunToPositionActive;
        variables->flags |= PercFlagLookAtEnabled;
        variables->flags &= ~PercFlagHasPriorityOverride;
        variables->strangulatedLevel = eInterestlevel_Strange;
        variables->explosionLevel = eInterestlevel_Suspicious;
        variables->impactLevel = eInterestlevel_Threatening;
        variables->silentShotLevel = eInterestlevel_Strange;
        variables->cutThroatLevel = eInterestlevel_Strange;
        variables->emptyLevel = eInterestlevel_Strange;
        variables->moaningLevel = eInterestlevel_Strange;
        variables->distractionLevel = eInterestlevel_Strange;
        variables->pathStatus = eInterestlevel_Strange;
        for (frame->trailIndex = 0;;) {
        case 2:
        case 4:
            if (frame->trailIndex >= BloodTrailSlotCount) {
                break;
            }
            Alllevels_Perceptionconverter_savedBloodTrails[frame->trailIndex].investigators = 0;
            Alllevels_Perceptionconverter_savedBloodTrails[frame->trailIndex].finishedInvestigations = 0;
            Alllevels_Perceptionconverter_savedBloodTrails[frame->trailIndex].skipped = 0;
        case 3:
            frame->trailIndex++;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5: {
        REF hitman;
        ScriptImports.Zhm3Actor__Setignoredisguise(pSS->m_rThis, 1);
        ScriptImports.Zhm3Actor__Setignorehelprequests(pSS->m_rThis, (variables->flags & PercFlagIgnoreHelpRequests) != 0);
        variables->initialPerception.level = eInterestlevel_Neutral;
        hitman = ScriptImports.Silevelcontrol__Gethitman();
        Alllevels_Perceptionconverter_savedHitman = hitman;
        Alllevels_Perceptionconverter_savedHitmanActor = hitman;
        ((PerceptionCallArgs *)pFrame->m_pNextVariables)->perception = variables->initialPerception;
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VirtualClassifySlot));
        return SC_CONTINUE;
    }
    case 6:
        if (!Alllevels_Perceptionconverter_savedDifficultyRead) {
            Alllevels_Perceptionconverter_savedDifficultyLevel =
                (u32)ScriptImports.Silevelcontrol__Getdifficulty();
            Alllevels_Perceptionconverter_savedDifficultyRead = 1;
            ScriptImports.Silevelcontrol__Getdifficultysettings(&Alllevels_Perceptionconverter_savedDifficultySettings);
            if (Alllevels_Perceptionconverter_savedDebugOutput) {
                ((DifficultyCallArgs *)pFrame->m_pNextVariables)->settings =
                    Alllevels_Perceptionconverter_savedDifficultySettings;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_DebugLogDifficultySettings_fc);
                return SC_CONTINUE;
            }
        }
    case 7:
        Alllevels_Perceptionconverter_savedNotoriety = ScriptImports.Silevelcontrol__Getnotoriety();
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(
            pSS->m_rThis,
            Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange,
            Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov,
            Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange,
            Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        variables->initialPerception.type = ePerceptionType_Uninitialized;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ClassifySoundPerception(ScriptState *pSS) {
    enum { ClassifySoundSlot = 9,
        FootstepsIgnored = 0x10 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    u16 resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    const Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Perceptionconverter_ClassifySoundPerception_Frame *frame = (Alllevels_Perceptionconverter_ClassifySoundPerception_Frame *)pFrame;
    volatile Alllevels_Perceptionconverter_ClassifySoundPerception_Frame *saved = (volatile Alllevels_Perceptionconverter_ClassifySoundPerception_Frame *)pFrame;
    Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame *arguments;
    u16 frameSize;
    LocalVarEntry *allocated;

    switch (resumeIndex) {
    case 0:
        frameSize = SC_VIRTUAL_FUNCTION(pSS, ClassifySoundSlot)->m_lInputSize;
        if (frameSize != 0) {
            allocated = SF.Alloc(frameSize);
            pFrame->m_pNextVariables = allocated;
            if (allocated == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        saved->level2 = eInterestlevel_Neutral;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        switch (saved->perception.type) {
        case ePerceptionType_Sound_Shot:
            saved->level2 = variables->shotLevel;
            break;
        case ePerceptionType_Sound_Pain:
            saved->level2 = variables->painLevel;
            break;
        case ePerceptionType_Sound_Impact:
            saved->level2 = variables->impactLevel;
            break;
        case ePerceptionType_Sound_Explosion:
            saved->level2 = variables->explosionLevel;
            break;
        case ePerceptionType_Sound_Die:
            saved->level2 = variables->dieLevel;
            break;
        case ePerceptionType_Sound_Strangulated:
            saved->level2 = variables->strangulatedLevel;
            break;
        case ePerceptionType_Sound_SilentShot:
            saved->level2 = variables->silentShotLevel;
            break;
        case ePerceptionType_Sound_CutThroat:
            saved->level2 = variables->cutThroatLevel;
            break;
        case ePerceptionType_Sound_Empty:
            saved->level2 = variables->emptyLevel;
            break;
        case ePerceptionType_Sound_Moaning:
            saved->level2 = variables->moaningLevel;
            break;
        case ePerceptionType_Sound_FootStep:
            if (!(variables->flags & FootstepsIgnored) &&
                2.5f < ScriptImports.Engine__Gettime() - variables->lastHitmanSeen &&
                !ScriptImports.Zhm3Actor__Objectisinfront(pSS->m_rThis, frame->perception.source)) {
                saved->level2 = eInterestlevel_Interesting;
                break;
            }
            if (saved->perception.info == ePerceptionInfo_FORCEDPERCEPTION) {
                saved->level2 = eInterestlevel_Interesting;
            } else {
                saved->level2 = variables->footStepLevel;
            }
            break;
        case ePerceptionType_Sound_Distraction:
            saved->level2 = variables->distractionLevel;
            break;
        case ePerceptionType_Sound_HelpRequest:
            saved->level2 = variables->helpRequestLevel;
            break;
        case ePerceptionType_Sound_Door:
            saved->level2 = variables->doorLevel;
            break;
        case ePerceptionType_Sound_HitmanSuspicious:
            saved->level2 = eInterestlevel_Suspicious;
            break;
        case ePerceptionType_Sound_HitmanThreatening:
            saved->level2 = eInterestlevel_Threatening;
            break;
        }
        arguments = (Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame *)pFrame->m_pNextVariables;
        arguments->perception = frame->perception;
        arguments->level = frame->level2;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, ClassifySoundSlot));
        return SC_CONTINUE;
    case 2:
        frame->resultLevel = ((Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame *)pFrame->m_pNextVariables)->result;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        frame->level2 = saved->resultLevel;
        frame->level = saved->level2;
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ClassifyPerceptionLevel(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 0x34];
        u8 checkResult : 1;
        u8 isAttacking : 1;
        u8 urgentFlag : 1;
    } FrameBitFlags;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
    } BitResultArgs;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        u32 flagsLo;
        u32 flagsHi;
        ScriptPerception perception;
        u8 bitFlags;
        u8 pad49[3];
        f32 maxDist;
        REF weaponTemplate;
        eInterestlevel subResult3;
        eInterestlevel subResult4;
        eInterestlevel level;
        eInterestlevel checkLevel;
        eWeaponType weaponType;
    } ClassifyFrame;
    typedef char check_f12_frame[(sizeof(void *) != 4 ||
                                     SC_MEMBER_OFFSET(ClassifyFrame, weaponType) == 0x64)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 result : 1;
        u8 : 7;
        u8 pad15[3];
        ScriptReference dress;
        REF source;
    } CheckTargetArgs;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        ScriptPerception perception;
    } CheckNearArgs;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        u32 flagsLo;
        u32 flagsHi;
        eInterestlevel level;
        ScriptPerception perception;
    } FinalClassifyArgs;
    enum {
        BaseFrameSize = sizeof(Alllevels_Perceptionconverter_RollRecognitionLevel_Frame),
        VirtualCheckTargetSlot = 2,
        VirtualFinalClassifySlot = 11,
    };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;
    ClassifyFrame *frame = (ClassifyFrame *)pFrame;
    volatile ClassifyFrame *vframe = (volatile ClassifyFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, VirtualCheckTargetSlot)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, VirtualFinalClassifySlot)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->maxDist = 300.0f;
        vframe->level = eInterestlevel_Neutral;
        vframeBits->isAttacking = (vframe->flagsLo & VISIBLE_Attacking) != 0;
        vframeBits->urgentFlag =
            (vframe->flagsLo & (VISIBLE_DraggingBody | VISIBLE_ChangingClothes | VISIBLE_IntrudedFriskBox | VISIBLE_VisiblyArmed)) != 0 || vframeBits->isAttacking;
        if ((variables->alertLevel) >= 3 && (vframe->flagsLo & VISIBLE_WeaponsNotAllowed)) {
            vframeBits->urgentFlag = 1;
        }
        if (vframe->flagsLo & VISIBLE_InCloset) {
            variables->speechReason = 15;
            vframe->level = eInterestlevel_Suspicious;
            goto after_classify;
        }
        {
            volatile CheckTargetArgs *args = (volatile CheckTargetArgs *)pFrame->m_pNextVariables;
            args->source = vframe->perception.source;
            args->dress = vframe->perception.dress;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VirtualCheckTargetSlot));
            return SC_CONTINUE;
        }
    case 2:
        vframeBits->checkResult = ((const BitResultArgs *)pFrame->m_pNextVariables)->status.result;
        if (vframeBits->urgentFlag) {
            goto high_threat;
        }
        {
            REF source = vframe->perception.source;
            if (source == Alllevels_Perceptionconverter_savedHitman &&
                variables->lastPerception.source == source &&
                ScriptImports.Engine__Gettime() < variables->lastPerception.time + 2.0f) {
                goto high_threat;
            }
        }
        if (vframeBits->checkResult) {
high_threat:
            if (vframeBits->isAttacking) {
                variables->speechReason = 7;
                vframe->level = eInterestlevel_Threatening;
            } else if ((vframe->flagsLo & VISIBLE_VisiblyArmed) || (vframe->flagsLo & VISIBLE_WeaponsNotAllowed)) {
                vframe->weaponTemplate = ScriptImports.Silevelcontrol__Getcurrenthitmanweapontemplate();
                vframe->weaponType = ScriptImports.Hm3Weapon__Getweapontype(vframe->weaponTemplate);
                if (vframe->weaponType == eWeaponType_CloseCombat || vframe->weaponType == eWeaponType_OtherWeapon) {
                    variables->speechReason = 12;
                } else {
                    variables->speechReason = 11;
                }
                vframe->level = eInterestlevel_Threatening;
            } else if ((vframe->flagsLo & VISIBLE_ChangingClothes) && (vframe->flagsLo & VISIBLE_HitmanNearBody)) {
                variables->speechReason = 8;
                vframe->level = eInterestlevel_Threatening;
            } else if (vframe->flagsLo & VISIBLE_IntrudedFriskBox) {
                variables->speechReason = 22;
                vframe->level = eInterestlevel_Threatening;
            } else {
                vframe->level = eInterestlevel_Threatening;
            }
        } else if (vframe->flagsLo & VISIBLE_HumanShield) {
            vframe->level = eInterestlevel_Threatening;
        } else if ((vframe->flagsLo & VISIBLE_Climbing) && !(variables->flags & PERCEPTION_FLAG_CIVILIAN_PERCEPTION)) {
            variables->speechReason = 13;
            frame->result = eInterestlevel_Suspicious;
            break;
        } else if ((vframe->flagsLo & VISIBLE_InUnallowedZone) && !(variables->flags & PERCEPTION_FLAG_CIVILIAN_PERCEPTION)) {
            vframe->level = eInterestlevel_Suspicious;
            variables->speechReason = 5;
            if (vframe->flagsLo & VISIBLE_VisiblyLockpicking) {
                vframe->level = eInterestlevel_Threatening;
            }
        } else if ((vframe->flagsLo & VISIBLE_VisiblyLockpicking) || ((vframe->flagsLo & VISIBLE_StealthyTooLong) && vframe->perception.distance < vframe->maxDist)) {
            if (vframe->flagsLo & VISIBLE_VisiblyLockpicking) {
                variables->speechReason = 3;
            }
            if ((vframe->flagsLo & VISIBLE_StealthyTooLong) && vframe->perception.distance < vframe->maxDist) {
                variables->speechReason = 4;
            }
            vframe->level = eInterestlevel_Suspicious;
        } else if ((vframe->flagsLo & VISIBLE_RunningTooLong) &&
            vframe->perception.distance < Alllevels_Perceptionconverter_savedDifficultySettings.frunsuspiciousrange) {
            variables->speechReason = 6;
            vframe->level = eInterestlevel_Suspicious;
        } else if (vframe->perception.type == ePerceptionType_BloodTrail) {
            vframe->level = eInterestlevel_Strange;
        } else if ((vframe->flagsLo & VISIBLE_Body) &&
            ((vframe->flagsLo & VISIBLE_NewBody) || (vframe->flagsLo & VISIBLE_BodyMoved) || (vframe->flagsLo & VISIBLE_BodyStripped))) {
            if (vframe->flagsLo & VISIBLE_NewBody) {
                variables->speechReason = 0;
            }
            if (vframe->flagsLo & VISIBLE_BodyMoved) {
                variables->speechReason = 0;
            }
            if (vframe->flagsLo & VISIBLE_BodyStripped) {
                variables->speechReason = 1;
            }
            if ((vframe->flagsLo & VISIBLE_HitmanNearBody) && ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) {
                variables->speechReason = 2;
            }
            vframe->level = eInterestlevel_Strange;
        } else if ((vframe->flagsLo & VISIBLE_Body) &&
            ScriptImports.Zhm3Actor__Maybebodybagged(pSS->m_rThis, vframe->perception.source) != 0 &&
            !(variables->flags & 0x40) &&
            ScriptImports.Zhm3Actor__Getnumberofavailableragdolls(pSS->m_rThis) >= 4) {
            variables->speechReason = 17;
            vframe->level = eInterestlevel_Strange;
        } else if (vframe->flagsLo & VISIBLE_Weapon) {
            vframe->level = eInterestlevel_Strange;
            if (ScriptImports.Hm3Weapon__Weaponfiresprojectiles(vframe->perception.source) != 0) {
                variables->speechReason = 21;
            }
        } else if (vframe->flagsHi & ATTACK_Throwing) {
            vframe->level = eInterestlevel_Strange;
            variables->speechReason = 26;
        } else if ((s32)vframe->flagsLo < 0) {
            vframe->level = eInterestlevel_Strange;
            variables->speechReason = 18;
        } else if (vframe->flagsLo & VISIBLE_KeyholeCamera) {
            vframe->level = eInterestlevel_Strange;
            variables->speechReason = 19;
        }
after_classify:
        if (!(variables->flags & PERCEPTION_FLAG_IGNORE_NOTORIETY) && vframe->perception.type == ePerceptionType_HitmanVisible &&
            vframe->level < eInterestlevel_Threatening && vframe->perception.distance < 500.0f) {
            ((volatile CheckNearArgs *)pFrame->m_pNextVariables)->perception = frame->perception;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_RollRecognitionLevel_fc);
            return SC_CONTINUE;
        }
final_call:
        {
            volatile FinalClassifyArgs *args = (volatile FinalClassifyArgs *)pFrame->m_pNextVariables;
            args->perception = frame->perception;
            args->flagsLo = vframe->flagsLo;
            args->flagsHi = vframe->flagsHi;
            args->level = vframe->level;
            __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, VirtualFinalClassifySlot));
            return SC_CONTINUE;
        }
    case 3:
        vframe->subResult3 = ((const volatile CheckNearArgs *)pFrame->m_pNextVariables)->result;
        vframe->checkLevel = vframe->subResult3;
        if (vframe->checkLevel > vframe->level) {
            variables->speechReason = 20;
            vframe->level = vframe->checkLevel;
        }
        goto final_call;
    case 4:
        vframe->subResult4 = ((const volatile FinalClassifyArgs *)pFrame->m_pNextVariables)->result;
        vframe->level = vframe->subResult4;
        frame->result = vframe->level;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_RollRecognitionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Perceptionconverter_RollRecognitionLevel_Frame *frame = (Alllevels_Perceptionconverter_RollRecognitionLevel_Frame *)pFrame;
    volatile Alllevels_Perceptionconverter_RollRecognitionLevel_Frame *saved = (volatile Alllevels_Perceptionconverter_RollRecognitionLevel_Frame *)pFrame;
    f32 *const lastCheck = &Alllevels_Perceptionconverter_savedStatic11;
    const s32 *const notoriety = (const s32 *)&Alllevels_Perceptionconverter_savedNotoriety;
    f32 extraNotoriety;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (saved->perception.time < *lastCheck + 1.0f) {
            break;
        }
        *lastCheck = saved->perception.time;
        if (!ScriptImports.Silevelcontrol__Ishitmanrecognizable()) {
            frame->result = eInterestlevel_Neutral;
            break;
        }
        saved->recognitionRoll = ScriptImports.Engine__Random();
        if (ScriptImports.Silevelcontrol__Ishitmanwearinghitmansuit()) {
            saved->recognitionRoll *= 0.5f;
        }
        if (0.03f < saved->recognitionRoll) {
            frame->result = eInterestlevel_Neutral;
            break;
        }
        saved->notoriety = (f32)*notoriety;
        if (saved->notoriety < 40.0f) {
            if (saved->notoriety < 20.0f) {
                if (saved->notoriety < 10.0f) {
                    frame->result = eInterestlevel_Neutral;
                } else {
                    if (saved->recognitionRoll <= 0.015f) {
                        frame->result = eInterestlevel_Interesting;
                    } else {
                        frame->result = eInterestlevel_Neutral;
                    }
                }
            } else {
                if (saved->notoriety < 30.0f) {
                    if (saved->recognitionRoll <= 0.02f) {
                        frame->result = eInterestlevel_Interesting;
                    } else {
                        frame->result = eInterestlevel_Neutral;
                    }
                } else {
                    if (saved->recognitionRoll <= 0.025f) {
                        frame->result = eInterestlevel_Interesting;
                    } else {
                        frame->result = eInterestlevel_Neutral;
                    }
                }
            }
        } else {
            if (saved->notoriety < 60.0f) {
                if (saved->notoriety < 50.0f) {
                    if (saved->recognitionRoll <= 0.03f) {
                        frame->result = eInterestlevel_Interesting;
                    } else {
                        frame->result = eInterestlevel_Neutral;
                    }
                } else {
                    if (!(saved->recognitionRoll <= 0.03f)) {
                        frame->result = eInterestlevel_Neutral;
                        break;
                    }
                    if (saved->recognitionRoll <= 0.0075f) {
                        frame->result = eInterestlevel_Suspicious;
                    } else {
                        frame->result = eInterestlevel_Interesting;
                    }
                }
            } else {
                if (saved->notoriety < 70.0f) {
                    if (!(saved->recognitionRoll <= 0.03f)) {
                        frame->result = eInterestlevel_Neutral;
                        break;
                    }
                    if (saved->recognitionRoll <= 0.015f) {
                        frame->result = eInterestlevel_Suspicious;
                    } else {
                        frame->result = eInterestlevel_Interesting;
                    }
                } else {
                    if (saved->recognitionRoll <= 0.03f) {
                        extraNotoriety = (f32)(*notoriety - 70);
                        saved->threateningChance = extraNotoriety * 0.024999999f;
                        saved->suspiciousChance = 0.75f - extraNotoriety * 0.018333333f;
                        saved->interestingChance = 0.25f - extraNotoriety * 0.0066666664f;
                        saved->severityRoll = ScriptImports.Engine__Random();
                        if (saved->severityRoll <= saved->threateningChance) {
                            frame->result = eInterestlevel_Threatening;
                            break;
                        }
                        if (saved->severityRoll <= saved->threateningChance + saved->suspiciousChance) {
                            frame->result = eInterestlevel_Suspicious;
                        } else {
                            frame->result = eInterestlevel_Interesting;
                        }
                    } else {
                        frame->result = eInterestlevel_Neutral;
                    }
                }
            }
        }
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Perceptionconverter_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->allowScriptPause = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->recalculatePriority = importedValue;
}

f32 Alllevels_Perceptionconverter_IdleLookAtIfNotLooking(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zactor__Getlookat(pSS->m_rThis) != 0) {
            break;
        }
        ScriptImports.Zhm3Actor__Idlelookat(pSS->m_rThis, vframe->target);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_IsSoundPerception_Frame Alllevels_Perceptionconverter_IsSoundPerception;
    Alllevels_Perceptionconverter_IsInterestPointPerception_Frame Alllevels_Perceptionconverter_IsInterestPointPerception;
} Alllevels_Perceptionconverter_FilterPerceptionEvent_Children;

f32 Alllevels_Perceptionconverter_FilterPerceptionEvent(ScriptState *pSS) {
    enum {
        DetectedSound = 1,
        DetectedInterestPoint = 2,
        AllowSound = 1 << 2,
        AllowHelpRequest = 1 << 5
    };
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 padding[3];
        ScriptPerception event;
    } PerceptionProbeFrame;
    Alllevels_Perceptionconverter_FilterPerceptionEvent_Frame *filter;
    const volatile Alllevels_Perceptionconverter_FilterPerceptionEvent_Frame *observed;
    PerceptionProbeFrame *child;
    LocalVarEntry *pFrame;
    LocalVarEntry *child2;
    const Alllevels_Perceptionconverter_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    filter = (Alllevels_Perceptionconverter_FilterPerceptionEvent_Frame *)pFrame;
    observed = filter;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child2 = SF.Alloc(sizeof(Alllevels_Perceptionconverter_FilterPerceptionEvent_Children));
        pFrame->m_pNextVariables = child2;
        if (child2 == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_FilterPerceptionEvent_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_IsSoundPerception_Frame *)pFrame->m_pNextVariables)->perception = filter->event;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        return SC_CONTINUE;
    case 2:
        child = (PerceptionProbeFrame *)pFrame->m_pNextVariables;
        filter->flags = (filter->flags & ~DetectedSound) | (((u8)((Alllevels_Perceptionconverter_IsSoundPerceptionResult_Frame *)child)->result) & DetectedSound);
        if ((observed->flags & DetectedSound) && (variables->flags & AllowSound)) {
            filter->result = 1;
            break;
        }
        if ((u32)observed->event.level >= (u32)variables->perception.level && (u32)observed->event.level >= (u32)variables->speechContext) {
            if (observed->event.type == ePerceptionType_Sound_HelpRequest && (variables->flags & AllowHelpRequest)) {
accept:
                filter->result = 1;
                break;
            }
            ((Alllevels_Perceptionconverter_IsInterestPointPerception_Frame *)child)->event = filter->event;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_IsInterestPointPerception_fc);
            return SC_CONTINUE;
        }
        goto accept;
    case 3:
        filter->flags = (filter->flags & ~DetectedInterestPoint) |
            ((((u8)((volatile Alllevels_Perceptionconverter_IsInterestPointPerception_Frame *)pFrame->m_pNextVariables)->result) & 1) << 1);
        if (!(observed->flags & DetectedInterestPoint)) {
            filter->result = 0;
            break;
        }
        if (observed->event.source != variables->lastInterestSource) {
            filter->result = 0;
            break;
        }
        if (observed->event.time - variables->lastInterestTime < 60.0f) {
            filter->result = 1;
        } else {
            filter->result = 0;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_Frame *frame;
    const volatile Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_Frame *)pFrame;
    vframe = (const volatile Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(LocalVarEntry) + 4);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry) + 4;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->level != pScriptVariables->perception.level) {
            frame->isStronger = 0;
            break;
        }
        if ((u32)vframe->type < (u32)pScriptVariables->perception.type) {
            frame->isStronger = 1;
            break;
        }
        frame->isStronger = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_VISUAL_KIND_BITS_IN_MISSION_AND_SUPPORT
f32 Alllevels_Perceptionconverter_IsMovementVisible(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        enum {
            VISIBLE_Near = 0x10,
            VISIBLE_RunningTooLong = 0x200,
            VISIBLE_StealthyTooLong = 0x400,
            VISIBLE_Crouching = 0x10000,
            VISIBLE_Running = 0x20000,
            VISIBLE_Sneaking = 0x800000
        };
        const Alllevels_Perceptionconverter_Variables *variables = pScriptVariables;
        Alllevels_Perceptionconverter_IsMovementVisible_Frame *result = (Alllevels_Perceptionconverter_IsMovementVisible_Frame *)pFrame;
        const u32 runningNearby = VISIBLE_Near | VISIBLE_Running;
        s32 movementVisible = 0;
        u32 flags = variables->lastVisualKind;
        if ((flags & (VISIBLE_RunningTooLong | VISIBLE_StealthyTooLong | VISIBLE_Crouching | VISIBLE_Sneaking)) ||
            (flags & runningNearby) == runningNearby) {
            movementVisible = 1;
        }
        result->movementVisible = movementVisible;
    }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit25(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit25_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit25_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x19) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit22(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit22_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit22_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x16) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit18(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit18_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit18_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = ((s32)pScriptVariables->lastVisualKind >> 0x12) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit16(ScriptState *pSS) {
    s32 resultFlags;
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        resultFlags = ((s16 *)&pScriptVariables->lastVisualKind)[1];
        frame->isSet = resultFlags & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit26(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit26_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit26_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x1A) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit20(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit20_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit20_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x14) & 1;
    }
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit17(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit17_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit17_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x11) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit23(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ((s32)pScriptVariables->lastVisualKind >> 0x17) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit27(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit27_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit27_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = ((s32)pScriptVariables->lastVisualKind >> 0x1B) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit19(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit19_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit19_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x13) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit11(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit11_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit11_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0xB) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_IsInterestPointPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_IsInterestPointPerception_Frame *frame;
    const volatile Alllevels_Perceptionconverter_IsInterestPointPerception_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_IsInterestPointPerception_Frame *)pFrame;
    vframe = (const volatile Alllevels_Perceptionconverter_IsInterestPointPerception_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)vframe->event.type < ePerceptionType_InterestPoint) {
            frame->result = 0;
            break;
        }
        if ((u32)vframe->event.type < ePerceptionType_BeingPushed) {
            frame->result = 1;
            break;
        }
        frame->result = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_IsSoundPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_IsSoundPerceptionResult_Frame *frame;
    const volatile Alllevels_Perceptionconverter_IsSoundPerception_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_IsSoundPerceptionResult_Frame *)pFrame;
    vframe = (const volatile Alllevels_Perceptionconverter_IsSoundPerception_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)vframe->perception.type < ePerceptionType_Sound_Shot) {
            frame->result = 0;
            break;
        }
        if ((u32)vframe->perception.type < ePerceptionType_Sound_EndMarker) {
            frame->result = 1;
            break;
        }
        frame->result = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_IsContainerSuspicious(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_IsContainerSuspicious_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_IsContainerSuspicious_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_IsSameTargetAndDress(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        typedef struct {
            LocalVarEntry header;
            ScriptBool matches;
            u8 pad15[0x3];
            volatile REF dress;
            volatile REF target;
        } TargetTestFrame;
        TargetTestFrame *targetTest = (TargetTestFrame *)pFrame;
        const Alllevels_Perceptionconverter_Variables *storedTarget = pScriptVariables;
        if (targetTest->target == storedTarget->target && storedTarget->dress == targetTest->dress) {
            targetTest->matches = 1;
        } else {
            targetTest->matches = 0;
        }
    }
    }
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_PERCEPTION_HELPERS_IN_MODULE_SUPPORT
f32 Alllevels_Perceptionconverter_IsVisualPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_IsVisualPerceptionResult_Frame *frame;
    const volatile Alllevels_Perceptionconverter_IsVisualPerception_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_IsVisualPerceptionResult_Frame *)pFrame;
    vframe = (const volatile Alllevels_Perceptionconverter_IsVisualPerception_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)vframe->perception.type < ePerceptionType_Sound_Shot) {
            frame->isVisual = 1;
            break;
        }
        frame->isVisual = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_SetScriptPriority(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile Alllevels_Perceptionconverter_SetScriptPriority_Frame *frame = (volatile Alllevels_Perceptionconverter_SetScriptPriority_Frame *)pFrame;
    Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (frame->priority < 0) {
            pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
            break;
        }
        if (frame->priority >= 16) {
            pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
            break;
        }
        variables->hasPriorityOverride = 1;
        SF.SetPriority(pSS, frame->priority);
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_LookAtIfNotAlready(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->target == ScriptImports.Zactor__Getlookat(pSS->m_rThis)) {
            break;
        }
        ScriptImports.Zactor__Lookat(pSS->m_rThis, vframe->target);
    }
    return __ob_rt_return(pSS);
}
#endif

void Alllevels_Perceptionconverter_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *frame;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ComputePerceptionPriority)->m_lInputSize;
    Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;

    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    variables->flags |= PERCEPTION_FLAG_DISABLE_EVENT_CAMERA;
    Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *arguments = (Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *)frame;
    arguments->perception = variables->perception;
    __ob_rt_call(pSS, frame, 0x1D, SC_VIRTUAL_FUNCTION(pSS, VSlot_ComputePerceptionPriority));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void Alllevels_Perceptionconverter_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *frame;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ComputePerceptionPriority)->m_lInputSize;
    Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;

    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    variables->flags &= ~PERCEPTION_FLAG_DISABLE_EVENT_CAMERA;
    Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *arguments = (Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *)frame;
    arguments->perception = variables->perception;
    __ob_rt_call(pSS, frame, 0x1E, SC_VIRTUAL_FUNCTION(pSS, VSlot_ComputePerceptionPriority));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void Alllevels_Perceptionconverter_on_decalvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    const MSG_decalvisible_Payload *event = pData;
    Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame *arguments = (Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame *)callFrame;
    volatile Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame *saved = arguments;
    arguments->decalId = event->id;
    saved->decalType = event->type;
    saved->position = event->position;
    __ob_rt_call(pSS, callFrame, 8, &Alllevels_Perceptionconverter_HandleBloodStainPerception_fc);
    SF.Free(callFrame);
}

typedef union {
    Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame Alllevels_Perceptionconverter_HandleLostPerceptionSource;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} Alllevels_Perceptionconverter_on_objectnotvisible_Children;

void Alllevels_Perceptionconverter_on_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectnotvisible_Payload *payload = pData;
    LocalVarEntry *callFrame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_on_objectnotvisible_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->flags & PERCEPTION_FLAG_LOOK_AT_ENABLED) {
        if (ScriptImports.Zactor__Getlookat(pSS->m_rThis) == payload->subject) {
            ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)callFrame)->target = 0;
            __ob_rt_call(pSS, callFrame, 6, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        }
    }
    ((volatile Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame *)callFrame)->source = payload->subject;
    __ob_rt_call(pSS, callFrame, 7, &Alllevels_Perceptionconverter_HandleLostPerceptionSource_fc);
    SF.Free(callFrame);
}

void Alllevels_Perceptionconverter_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    {
        Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *args = (Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *)callFrame;
        args->subject = payload->subject;
        args->flags = payload->flags;
    }
    {
        volatile Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *vargs = (volatile Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *)callFrame;
        vargs->extraFlags = payload->extraFlags;
        vargs->cameraRef = 0;
    }
    __ob_rt_call(pSS, &callFrame->header, 4, &Alllevels_Perceptionconverter_ClassifyVisualPerception_fc);
    SF.Free(callFrame);
}

void Alllevels_Perceptionconverter_on_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisibleupdate_Payload *payload = pData;
    Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    {
        Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *args = (Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *)callFrame;
        args->subject = payload->subject;
        args->flags = payload->flags;
    }
    {
        volatile Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *vargs = (volatile Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *)callFrame;
        vargs->extraFlags = payload->extraFlags;
        vargs->cameraRef = 0;
    }
    __ob_rt_call(pSS, &callFrame->header, 5, &Alllevels_Perceptionconverter_ClassifyVisualPerception_fc);
    SF.Free(callFrame);
}

void Alllevels_Perceptionconverter_on_pausescript(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->flags & PERCEPTION_FLAG_ALLOW_SCRIPT_PAUSE) && (ScriptImports.Zhm3Actor__Isinorusingelevator(pSS->m_rThis) == 0)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Perceptionconverter_ScriptPausedState;
        __ob_rt_call_state(pSS, stateFrame, 0x20, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Perceptionconverter_ClassifySoundPerception_Frame Alllevels_Perceptionconverter_ClassifySoundPerception;
    Alllevels_Perceptionconverter_HasLastVisualKindBit17_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit17;
    Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit23;
    Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_Frame Alllevels_Perceptionconverter_IdleLookAtIfNotLooking;
    Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_Frame Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored;
    Alllevels_Perceptionconverter_IsSoundPerception_Frame Alllevels_Perceptionconverter_IsSoundPerception;
    Alllevels_Perceptionconverter_IsVisualPerception_Frame Alllevels_Perceptionconverter_IsVisualPerception;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    Alllevels_Perceptionconverter_IsInterestPointPerception_Frame Alllevels_Perceptionconverter_IsInterestPointPerception;
} Alllevels_Perceptionconverter_on_perception_Children;

void Alllevels_Perceptionconverter_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        union {
            ScriptBool flag;
            eInterestlevel level;
            REF target;
        } value;
        ScriptPerception perception;
    } PerceptionCallArgs;
    typedef char check_perc_msg_args[(sizeof(void *) != 4 || sizeof(PerceptionCallArgs) == 0x40) ? 1 : -1];
    enum {
        BaseFrameSize = sizeof(Alllevels_Perceptionconverter_on_perception_Children),
        SlotFilter = 14,
        SlotDispatch = 15,
    };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;
    ScriptPerception *incoming = (ScriptPerception *)pData;
    LocalVarEntry *child;
    volatile ScriptBool isSound;
    volatile eInterestlevel classifiedLevel;
    volatile ScriptBool isVisual;
    volatile ScriptBool check1;
    volatile ScriptBool check2;
    volatile ScriptBool isIgnored;
    volatile ScriptBool shouldReplace;
    volatile ScriptBool savedIsSound;
    volatile ScriptBool savedIsVisual;
    volatile ScriptBool savedIsNoise;
    volatile ScriptBool savedIsVisual2;

    requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFilter)->m_lInputSize;
    if (frameSize < requiredSize) {
        frameSize = requiredSize;
    }
    requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotDispatch)->m_lInputSize;
    if (frameSize < requiredSize) {
        frameSize = requiredSize;
    }
    child = SF.Alloc(frameSize);
    if (child == NULL) {
        ZDebugBreak();
    }
    {
        PerceptionCallArgs *args = (PerceptionCallArgs *)child;
        args->perception = *incoming;
        __ob_rt_call(pSS, child, 9, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        isSound = args->value.flag;
        if (isSound && !(variables->flags & PERCEPTION_FLAG_HEARING_SUPPRESSED)) {
            args->perception = *incoming;
            __ob_rt_call(pSS, child, 10, &Alllevels_Perceptionconverter_ClassifySoundPerception_fc);
            classifiedLevel = args->value.level;
            incoming->level = classifiedLevel;
            if (incoming->type == ePerceptionType_Sound_Shot || incoming->type == ePerceptionType_Sound_SilentShot) {
                variables->lastPerception = *incoming;
            }
        }
        args->perception = *incoming;
        __ob_rt_call(pSS, child, 11, &Alllevels_Perceptionconverter_IsVisualPerception_fc);
        isVisual = args->value.flag;
        if (!(variables->flags & PERCEPTION_FLAG_VISION_SUPPRESSED) && (variables->flags & PERCEPTION_FLAG_LOOK_AT_ENABLED) &&
            variables->perception.level == eInterestlevel_Neutral &&
            isVisual) {
            if (incoming->distance < 400.0f) {
                args->value.target = incoming->source;
                __ob_rt_call(pSS, child, 12, &Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_fc);
            } else {
                __ob_rt_call(pSS, child, 13, &Alllevels_Perceptionconverter_HasLastVisualKindBit17_fc);
                check1 = args->value.flag;
                __ob_rt_call(pSS, child, 14, &Alllevels_Perceptionconverter_HasLastVisualKindBit23_fc);
                check2 = args->value.flag;
                if (incoming->source == Alllevels_Perceptionconverter_savedHitman && (check1 || check2)) {
                    ((volatile Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_Frame *)child)->target = incoming->source;
                    __ob_rt_call(pSS, child, 15, &Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_fc);
                } else if (ScriptImports.Zactor__Getlookat(pSS->m_rThis) == incoming->source) {
                    ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)args)->target = 0;
                    __ob_rt_call(pSS, child, 16, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                }
            }
        }
        args->perception = *incoming;
        __ob_rt_call(pSS, child, 17, SC_VIRTUAL_FUNCTION(pSS, SlotFilter));
        isIgnored = args->value.flag;
        if (!isIgnored) {
            if (30.0f < ScriptImports.Zhm3Actor__Gettension(pSS->m_rThis) &&
                incoming->level == eInterestlevel_Neutral) {
                incoming->level = eInterestlevel_Interesting;
            }
            if (incoming->type == ePerceptionType_Radio_DeadBodyFound) {
                if (incoming->dress != 0) {
                    ScriptImports.Zhm3Actor__Setsuspectedsuit(pSS->m_rThis, incoming->dress);
                }
                if (!ScriptImports.Zhm3Actor__Isbodyknownandunchanged(pSS->m_rThis, incoming->source)) {
                    ScriptImports.Zhm3Actor__Registerdeadbody(pSS->m_rThis, incoming->source);
                } else {
                    incoming->level = eInterestlevel_Neutral;
                }
            }
            args->perception = *incoming;
            __ob_rt_call(pSS, child, 20, &Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_fc);
            shouldReplace = args->value.flag;
            if (incoming->level > variables->perception.level || shouldReplace) {
                if (incoming->type == ePerceptionType_Sound_HitmanSuspicious || incoming->type == ePerceptionType_Sound_HitmanThreatening) {
                    if (incoming->source != 0) {
                        ScriptState *alien = SF.GetAlienScriptState(SF.FindScriptStateByRef(incoming->source, "alllevels.human"));
                        if (alien == NULL) {
                            SF.Sleep(-2.0f);
                            return;
                        }
                        variables->perception = ((const Alllevels_Perceptionconverter_Variables *)alien->m_pScriptVariables)->perception;
                    }
                } else {
                    variables->perception = *incoming;
                }
                args->perception = variables->perception;
                __ob_rt_call(pSS, child, 21, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
                savedIsSound = args->value.flag;
                if (savedIsSound) {
                    ScriptImports.Pathfinder__Getposaroundpos(&variables->perception.pos, &variables->perception.pos, 300.0f);
                }
                args->perception = variables->perception;
                __ob_rt_call(pSS, child, 22, &Alllevels_Perceptionconverter_IsVisualPerception_fc);
                savedIsVisual = args->value.flag;
                if (savedIsVisual && (variables->flags & PERCEPTION_FLAG_LOOK_AT_ENABLED)) {
                    ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)args)->target = variables->perception.source;
                    __ob_rt_call(pSS, child, 23, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                }
                args->perception = variables->perception;
                __ob_rt_call(pSS, child, 24, &Alllevels_Perceptionconverter_IsInterestPointPerception_fc);
                savedIsNoise = args->value.flag;
                if (savedIsNoise) {
                    variables->lastInterestSource = variables->perception.source;
                    variables->lastInterestTime = variables->perception.time;
                }
                args->perception = variables->perception;
                __ob_rt_call(pSS, child, 25, &Alllevels_Perceptionconverter_IsVisualPerception_fc);
                savedIsVisual2 = args->value.flag;
                if (savedIsVisual2 &&
                    variables->perception.source == Alllevels_Perceptionconverter_savedHitman &&
                    variables->perception.level == eInterestlevel_Threatening) {
                    ScriptImports.Zhm3Actor__Blowhitmandisguise(pSS->m_rThis);
                }
                if (!ScriptImports.Zactor__Isdead(Alllevels_Perceptionconverter_savedHitmanActor)) {
                    ((Alllevels_Perceptionconverter_DispatchPerceptionToHandler_Frame *)child)->perception = variables->perception;
                    __ob_rt_call(pSS, child, 26, SC_VIRTUAL_FUNCTION(pSS, SlotDispatch));
                }
            }
        }
    }
    SF.Free(child);
}

void Alllevels_Perceptionconverter_on_settarget(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_settarget_Payload *payload = pData;
    Alllevels_Perceptionconverter_SetFightTarget_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_SetFightTarget_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    {
        Alllevels_Perceptionconverter_SetFightTarget_Frame *args = (Alllevels_Perceptionconverter_SetFightTarget_Frame *)callFrame;
        args->target = payload->target;
        args->dress = payload->dress;
    }
    __ob_rt_call(pSS, &callFrame->header, 0x1C, &Alllevels_Perceptionconverter_SetFightTarget_fc);
    SF.Free(callFrame);
}

void Alllevels_Perceptionconverter_on_updatescriptpriority(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *frame;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ComputePerceptionPriority)->m_lInputSize;
    Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;

    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    if (variables->flags & PERCEPTION_FLAG_RECALCULATE_PRIORITY) {
        Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *arguments = (Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *)frame;
        arguments->perception = variables->perception;
        __ob_rt_call(pSS, frame, 0x1F, SC_VIRTUAL_FUNCTION(pSS, VSlot_ComputePerceptionPriority));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

f32 Alllevels_Perceptionconverter_ReactToDangerousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ReactToInterestingPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_DispatchPerceptionToHandler(ScriptState *pSS) {
    enum {
        ProcessPerceptionSlot = 1,
        InterestingSlot = 4,
        StrangeSlot = 5,
        SuspiciousSlot = 6,
        ThreateningSlot = 7,
        DangerousSlot = 8
    };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Perceptionconverter_DispatchPerceptionToHandler_Frame *frame = (Alllevels_Perceptionconverter_DispatchPerceptionToHandler_Frame *)pFrame;
    Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *child;
    const FUNCTIONCONTROLLER *const *callbacks;
    u16 frameSize;
    u16 requiredSize;
    LocalVarEntry *allocated;
    u16 resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;

    switch (resumeIndex) {
    case 0:
        callbacks = pSS->m_pFunctionsVirtualTable;
        frameSize = callbacks[ProcessPerceptionSlot]->m_lInputSize;
        requiredSize = callbacks[InterestingSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = callbacks[StrangeSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = callbacks[SuspiciousSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = callbacks[ThreateningSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = callbacks[DangerousSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        if (frameSize != 0) {
            allocated = SF.Alloc(frameSize);
            pFrame->m_pNextVariables = allocated;
            if (allocated == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        child = (Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *)pFrame->m_pNextVariables;
        child->perception = frame->perception;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, ProcessPerceptionSlot));
        return SC_CONTINUE;
    case 2:
        switch (frame->perception.level) {
        case eInterestlevel_Interesting:
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, InterestingSlot));
            return SC_CONTINUE;
        case eInterestlevel_Strange:
            __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, StrangeSlot));
            return SC_CONTINUE;
        case eInterestlevel_Suspicious:
            __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, SuspiciousSlot));
            return SC_CONTINUE;
        case eInterestlevel_Threatening:
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, ThreateningSlot));
            return SC_CONTINUE;
        case eInterestlevel_Dangerous:
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, DangerousSlot));
            return SC_CONTINUE;
        }
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ReactToStrangePerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ReactToSuspiciousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_F13(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_F13_Frame *frame;
    const volatile Alllevels_Perceptionconverter_F13_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_F13_Frame *)pFrame;
    vframe = (const volatile Alllevels_Perceptionconverter_F13_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = vframe->value;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame *frame;
    const volatile Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Perceptionconverter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    switch (msg) {
    case MSG_cam_leavecamera:
        Alllevels_Perceptionconverter_on_cam_leavecamera(pSS, msg, pData);
        return;
    case MSG_objectnotvisible:
        Alllevels_Perceptionconverter_on_objectnotvisible(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        Alllevels_Perceptionconverter_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_cam_entercamera:
        Alllevels_Perceptionconverter_on_cam_entercamera(pSS, msg, pData);
        return;
    case MSG_settarget:
        Alllevels_Perceptionconverter_on_settarget(pSS, msg, pData);
        return;
    case MSG_pausescript:
        Alllevels_Perceptionconverter_on_pausescript(pSS, msg, pData);
        return;
    case MSG_objectvisibleupdate:
        Alllevels_Perceptionconverter_on_objectvisibleupdate(pSS, msg, pData);
        return;
    case MSG_perception:
        Alllevels_Perceptionconverter_on_perception(pSS, msg, pData);
        return;
    case MSG_updatescriptpriority:
        Alllevels_Perceptionconverter_on_updatescriptpriority(pSS, msg, pData);
        return;
    case MSG_decalvisible:
        Alllevels_Perceptionconverter_on_decalvisible(pSS, msg, pData);
        return;
    }
    return;
}

f32 Alllevels_Perceptionconverter_ScriptPausedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setscriptpaused(pSS->m_rThis, 1);
        ScriptImports.Zhm3Actor__Setseerblind(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ScriptPausedState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setscriptpaused(pSS->m_rThis, 0);
        ScriptImports.Zhm3Actor__Setseerblind(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Perceptionconverter_ScriptPausedState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Perceptionconverter_ScriptPausedState_on_unpausescript(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 3, &Alllevels_Perceptionconverter_CallEnterIdle_fc);
    SF.Free(callFrame);
}

void Alllevels_Perceptionconverter_ScriptPausedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    default:
        Alllevels_Perceptionconverter_ScriptPausedState_on_other(pSS, msg, pData);
        return;
    case MSG_unpausescript:
        Alllevels_Perceptionconverter_ScriptPausedState_on_unpausescript(pSS, msg, pData);
        bHandled = 0;
    }
}

f32 Alllevels_Perceptionconverter_CallEnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ScriptPausedState_run(ScriptState *pSS) {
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

f32 Alllevels_Perceptionconverter_DebugLogDifficultySettings(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_NoOpStub1(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_NoOpStub2(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    if ((u16)(pFrame->m_lFunctionIndex & SC_EXIT) == 0) {
        LocalVarEntry *child = SF.Alloc(sizeof(LocalVarEntry) + 4);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry) + 4;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_NoOpStub3(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_NoOpStub4(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Perceptionconverter_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_Frame *)pFrame;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SaveBehaviorStates_fc);
        return SC_CONTINUE;
    case 2:
        *(sptr *)&pScriptVariables->turnTowardSource = (sptr)vframe->behaviorState;
        *(sptr *)&pScriptVariables->approachSource = (sptr)vframe->behaviorState;
        *(sptr *)&pScriptVariables->protectDoor = (sptr)vframe->behaviorState;
        *(sptr *)&pScriptVariables->respondToThreat = (sptr)vframe->behaviorState;
        *(sptr *)&pScriptVariables->objectInteraction = (sptr)vframe->behaviorState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_RestoreSavedBehaviorStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(sptr *)&pScriptVariables->turnTowardSource = (sptr)pScriptVariables->savedTurnTowardSource;
        *(sptr *)&pScriptVariables->approachSource = (sptr)pScriptVariables->savedApproachSource;
        *(sptr *)&pScriptVariables->protectDoor = (sptr)pScriptVariables->savedProtectDoor;
        *(sptr *)&pScriptVariables->respondToThreat = (sptr)pScriptVariables->savedRespondToThreat;
        *(sptr *)&pScriptVariables->objectInteraction = (sptr)pScriptVariables->savedObjectInteraction;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Perceptionconverter_StaticImports(ScriptState *pSS) {
}

void Alllevels_Perceptionconverter_Initialize(void) {
    Alllevels_Perceptionconverter_savedDifficultyLevel = 1;
    Alllevels_Perceptionconverter_savedStatic11 = -1.0f;
    (Alllevels_Perceptionconverter_savedStatic0) = 0;
    (Alllevels_Perceptionconverter_savedDebugOutput) = 0;
    (Alllevels_Perceptionconverter_savedStatic2) = 0;
    (Alllevels_Perceptionconverter_savedDifficultyRead) = 0;
    Alllevels_Perceptionconverter_savedNotoriety = 0;
    Alllevels_Perceptionconverter_savedStatic10 = 0.0f;
}

f32 Alllevels_Perceptionconverter_SaveBehaviorStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->savedTurnTowardSource = (sptr)pScriptVariables->turnTowardSource;
        pScriptVariables->savedApproachSource = (sptr)pScriptVariables->approachSource;
        pScriptVariables->savedProtectDoor = (sptr)pScriptVariables->protectDoor;
        pScriptVariables->savedRespondToThreat = (sptr)pScriptVariables->respondToThreat;
        pScriptVariables->savedObjectInteraction = (sptr)pScriptVariables->objectInteraction;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_StorePerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Perceptionconverter_StorePerception_Frame *perceptionArgs;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    perceptionArgs = (const volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.type = perceptionArgs->type;
        pScriptVariables->perception.level = perceptionArgs->level;
        pScriptVariables->perception.distance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, perceptionArgs->target);
        ScriptImports.Scene__Getobjectposition(&pScriptVariables->perception.pos, perceptionArgs->target);
        pScriptVariables->perception.dress = 0;
        pScriptVariables->perception.source = perceptionArgs->target;
        if (perceptionArgs->target == Alllevels_Perceptionconverter_savedHitman) {
            pScriptVariables->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        }
        pScriptVariables->perception.time = ScriptImports.Engine__Gettime();
        pScriptVariables->perception.info = perceptionArgs->info;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ComputePerceptionPriority(ScriptState *pSS) {
    enum { DistancePriority = 0x8,
        NoAlertBonus = 0x400,
        FixedPriority = 0x2000 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    u16 resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    const Alllevels_Perceptionconverter_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *frame = (Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *)pFrame;
    volatile Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *saved = (volatile Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame *)pFrame;

    switch (resumeIndex) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags & FixedPriority) {
            break;
        }
        frame->alertBonus = 0;
        if (!(variables->flags & NoAlertBonus)) {
            frame->alertBonus = 1;
        }
        if (ScriptImports.Zgeom__Isinview(pSS->m_rThis)) {
            switch (saved->perception.level) {
            case eInterestlevel_Neutral:
                saved->priority = 6;
                break;
            case eInterestlevel_Interesting:
                saved->priority = 5;
                break;
            case eInterestlevel_Strange:
                saved->priority = 4;
                break;
            case eInterestlevel_Suspicious:
                saved->priority = saved->alertBonus + 2;
                break;
            case eInterestlevel_Threatening:
                saved->priority = saved->alertBonus;
                break;
            }
        } else {
            saved->distanceRank = 0;
            if (variables->flags & DistancePriority) {
                frame->hitmanDistance = ScriptImports.Scene__Getdistancebetweenobjects(
                    pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
                if (8000.0f < saved->hitmanDistance) {
                    frame->hitmanDistance = 8000.0f;
                }
                frame->hitmanDistance2 = saved->hitmanDistance;
                if (saved->hitmanDistance2 < 4000.0f) {
                    if (saved->hitmanDistance2 < 2000.0f) {
                        if (saved->hitmanDistance2 < 1000.0f) {
                            frame->distanceRank = 1;
                        } else {
                            frame->distanceRank = 2;
                        }
                    } else {
                        if (saved->hitmanDistance2 < 3000.0f) {
                            frame->distanceRank = 3;
                        } else {
                            frame->distanceRank = 4;
                        }
                    }
                } else {
                    if (saved->hitmanDistance2 < 6000.0f) {
                        if (saved->hitmanDistance2 < 5000.0f) {
                            frame->distanceRank = 5;
                        } else {
                            frame->distanceRank = 6;
                        }
                    } else {
                        if (saved->hitmanDistance2 < 7000.0f) {
                            frame->distanceRank = 7;
                        } else {
                            frame->distanceRank = 8;
                        }
                    }
                }
            }
            switch (saved->perception.level) {
            case eInterestlevel_Neutral:
                saved->priority = saved->distanceRank + 8;
                break;
            case eInterestlevel_Interesting:
                saved->priority = saved->distanceRank + 8;
                break;
            case eInterestlevel_Strange:
                saved->priority = saved->distanceRank + 8;
                break;
            case eInterestlevel_Suspicious:
                saved->priority = saved->distanceRank + 6;
                break;
            case eInterestlevel_Threatening:
                saved->priority = saved->distanceRank + saved->alertBonus + 2;
                break;
            }
        }
        if (saved->priority != SF.GetPriority(pSS)) {
            SF.SetPriority(pSS, saved->priority);
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_SetFightTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Perceptionconverter_SetFightTarget_Frame *vframe;
    u32 dress;
    u32 fightTarget;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Perceptionconverter_SetFightTarget_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        fightTarget = vframe->target;
        pScriptVariables->target = fightTarget;
        dress = vframe->dress;
        pScriptVariables->dress = dress;
        ScriptImports.Fightcontroller__Updatetargetinfo(pSS->m_rThis, fightTarget, dress);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_SetAlertLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Perceptionconverter_SetAlertLevel_Frame *vframe;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Releasetension(pSS->m_rThis, pScriptVariables->alertLevel);
        ScriptImports.Zhm3Actor__Settension(pSS->m_rThis, vframe->tension);
        pScriptVariables->alertLevel = vframe->tension;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Perceptionconverter_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Perceptionconverter_UnpackStaticResources(ScriptState *pSS) {
}

#ifdef ALLLEVELS_HIDE_VISIBLE_AND_MIN_INTEREST_IN_PERCEPTIONCONVERTER
f32 Alllevels_Perceptionconverter_SetMinInterestLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *vframe;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->speechContext = vframe->animArg;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Human_HideVisibleTypes(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Human_HideVisibleTypes_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile Alllevels_Human_HideVisibleTypes_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->visibletypes = ScriptImports.Zhm3Actor__Getvisibletypes(pSS->m_rThis);
        vframe->visibleMask = SEEABLE_All - vframe->hiddenTypes;
        vframe->visibletypes = vframe->visibletypes & vframe->visibleMask;
        ScriptImports.Zhm3Actor__Setvisibletypes(pSS->m_rThis, vframe->visibletypes);
    }
    return __ob_rt_return(pSS);
}
#endif
