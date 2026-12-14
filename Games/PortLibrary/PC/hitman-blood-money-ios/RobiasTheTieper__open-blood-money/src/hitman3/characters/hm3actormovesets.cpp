#include "hitman3/characters/hm3actormovesets.h"
#include "engine/boids/clients/human.h"
#include "engine/zstdlib/zmath.h"
#include "common/basic/zvector3.h"
#include "engine/geomsextend/zactor.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3actoractions.h"
#include "hitman3/characters/zhitman3actioncontrol.h"
#include "engine/shared/v3copy.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/background/doors.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/dooropen.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"

static inline void SendDoorOpen(ZGEOM *pDoor, REF roperator) {
    zmsg_dooropen _xmit_data;
    _xmit_data.roperator = roperator;
    pDoor->SendCommand(ZMSG_RequestDoorOpen, &_xmit_data, 0);
}

#if !defined(OPENBLOOD_HOST_TEST)
Locomotion::ZUseDoor kUseDoor;
Locomotion::ZEnterElevator kEnterElevator;
Locomotion::ZExitElevator kExitElevator;
Locomotion::ZTravelInElevator kTravelInElevator;
ZMessageResolver Locomotion::ZUseDoor::m_msgDoorStatus("DoorStatus");
ZMessageResolver Locomotion::ZUseDoor::m_msgRequestDoorInfo("RequestDoorInfo");
ZMessageResolver Locomotion::ZUseDoor::m_msgRegisterNearbyUser("RegisterNearbyUser");
ZMessageResolver Locomotion::ZUseDoor::m_msgGetUserInFrontOfMe("GetUserInFrontOfMe");
ZMessageResolver Locomotion::ZUseDoor::m_msgPathClosedDoor("PathClosedDoor");
ZMessageResolver Locomotion::ZEnterElevator::m_msgRequestFloorDef("RequestFloorDef");
ZMessageResolver Locomotion::ZEnterElevator::m_msgActorRequestElevator("ActorRequestElevator");
ZMessageResolver Locomotion::ZEnterElevator::m_msgGetHatchGeom("GetHatchGeom");
#endif

// 0x003834b4: ZHM3ActorMovesets::ZHM3ActorMovesets (20 bytes)
ZHM3ActorMovesets::ZHM3ActorMovesets() {
    Initialize();
}

// 0x003834c8: ZHM3ActorMovesets::Initialize (5812 bytes)
void ZHM3ActorMovesets::Initialize() {
    ZAnimTemplatesNames templateNames;
    if (!templateNames.Init()) {
        return;
    }
    memset(m_pMoveSets, 0, sizeof(m_pMoveSets));
    m_pMoveSets[0] = new Locomotion::ZSet;
    m_pMoveSets[1] = new Locomotion::ZSet;
    m_pMoveSets[2] = new Locomotion::ZSet;
    m_pMoveSets[3] = new Locomotion::ZSet;
    m_pMoveSets[4] = new Locomotion::ZSet;
    m_pMoveSets[5] = new Locomotion::ZSet;
    m_pMoveSets[6] = new Locomotion::ZSet;
    m_pMoveSets[7] = new Locomotion::ZSet;
    m_pMoveSets[8] = new Locomotion::ZSet;
    m_pMoveSets[9] = new Locomotion::ZSet;
    m_pMoveSets[10] = new Locomotion::ZSet;
    m_pMoveSets[11] = new Locomotion::ZSet;
    m_pMoveSets[12] = new Locomotion::ZSet;
    m_pMoveSets[13] = new Locomotion::ZSet;
    m_pMoveSets[14] = new Locomotion::ZSet;
    Locomotion::ZSet &standardMoveSet = *m_pMoveSets[0];
    Locomotion::ZSet &SlowMoveSet = *m_pMoveSets[1];
    Locomotion::ZSet &DrunkMoveSet = *m_pMoveSets[2];
    Locomotion::ZSet &DogMoveSet = *m_pMoveSets[3];
    Locomotion::ZSet &RatMoveSet = *m_pMoveSets[4];
    Locomotion::ZSet &DragMoveSet = *m_pMoveSets[5];
    Locomotion::ZSet &JoggMoveSet = *m_pMoveSets[6];
    Locomotion::ZSet &DrillMoveSet = *m_pMoveSets[7];
    Locomotion::ZSet &TourGuideMoveSet = *m_pMoveSets[8];
    Locomotion::ZSet &SneakMoveSet = *m_pMoveSets[9];
    Locomotion::ZSet &CrateMoveSet = *m_pMoveSets[10];
    Locomotion::ZSet &BellyDanceMoveSet = *m_pMoveSets[11];
    Locomotion::ZSet &M11AssassinCartWheelLeftMoveSet = *m_pMoveSets[12];
    Locomotion::ZSet &M11AssassinCartWheelRightMoveSet = *m_pMoveSets[13];
    Locomotion::ZSet &FastRunMoveSet = *m_pMoveSets[14];
    Locomotion::ZMoveSets::m_pSets[0] = m_pMoveSets[0];
    Locomotion::ZMoveSets::m_pSets[1] = m_pMoveSets[1];
    Locomotion::ZMoveSets::m_pSets[2] = m_pMoveSets[2];
    Locomotion::ZMoveSets::m_pSets[3] = m_pMoveSets[3];
    Locomotion::ZMoveSets::m_pSets[4] = m_pMoveSets[4];
    Locomotion::ZMoveSets::m_pSets[5] = m_pMoveSets[5];
    Locomotion::ZMoveSets::m_pSets[6] = m_pMoveSets[6];
    Locomotion::ZMoveSets::m_pSets[7] = m_pMoveSets[7];
    Locomotion::ZMoveSets::m_pSets[8] = m_pMoveSets[8];
    Locomotion::ZMoveSets::m_pSets[9] = m_pMoveSets[9];
    Locomotion::ZMoveSets::m_pSets[10] = m_pMoveSets[10];
    Locomotion::ZMoveSets::m_pSets[11] = m_pMoveSets[11];
    Locomotion::ZMoveSets::m_pSets[12] = m_pMoveSets[12];
    Locomotion::ZMoveSets::m_pSets[13] = m_pMoveSets[13];
    Locomotion::ZMoveSets::m_pSets[14] = m_pMoveSets[14];
    Locomotion::ZMoveSets::m_iSize = 15;
    int iEntries;
    int iTrans;
    V2 v2Forward = { 0.0f, 1.0f };
    V2 v2Backward = { 0.0f, -1.0f };
    V2 v2Left = { -1.0f, 0.0f };
    V2 v2Right = { 1.0f, 0.0f };
    V2 v2BackwardL = { -0.0001f, -1.0f };
    v2norm(v2BackwardL);
    V2 v2BackwardR = { 0.0001f, -1.0f };
    v2norm(v2BackwardR);

    iEntries = 0;
    standardMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Ambient/Stand_Relaxed");
    standardMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Forward");
    standardMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Run/Forward");
    int iWalk = 1;
    int iRun = 2;
    standardMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Stairs_Up")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSUP)->SetCompanionEntryTo(iWalk);
    standardMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Stairs_Down")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSDOWN)->SetCompanionEntryTo(iWalk);
    standardMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Run/Stairs_Up")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSUP)->SetCompanionEntryTo(iRun);
    standardMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Run/Stairs_Down")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSDOWN)->SetCompanionEntryTo(iRun);
    iTrans = 0;
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 1, "/Movement/Walk/Start", 0.0f, 1.0f)->SetManualAnimStart(0.41666663f);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 0, "/Movement/Walk/Stop_Right", 0.0f, 1.0f)->SetBlendIn(0.5f)->SetMirrored(true);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 0, "/Movement/Walk/Stop_Right", 0.0f, 1.0f);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 1, "/Movement/Walk/WalkTurn180", v2BackwardL);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 1, "/Movement/Walk/WalkTurn180", v2BackwardR)->SetBlendOut(1.0f, 0.5f)->SetMirrored(true);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 2, "/Movement/Run/Start", 0.0f, 1.0f)->SetBlendOut(0.32f, 0.0f);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 2, "/Movement/Run/Start_Left", v2Left)->SetBlendOut(0.5652173f, 0.5f);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 2, "/Movement/Run/Start_Right", v2Right);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 2, "/Movement/Run/Start_Backward", v2BackwardL)->SetBlendOut(0.6538461f, 0.5f);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 2, "/Movement/Run/Start_Backward", v2BackwardR)->SetBlendOut(0.6538461f, 0.0f)->SetMirrored(true);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 2, 0, "/Movement/Run/Stop", 0.0f, 1.0f);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 2, 0, "/Movement/Run/Stop", 0.0f, 1.0f)->SetMirrored(true);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 2, 0, "/Movement/Run/Stop_Right", 0.0f, 1.0f)->SetBlendIn(0.5f)->SetMirrored(true);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 2, 0, "/Movement/Run/Stop_Right", 0.0f, 1.0f);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 2, 2, "/Movement/Run/Turn_180", v2BackwardL)->SetBlendOut(1.0f, 0.5f)->SetMirrored(true);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 2, 2, "/Movement/Run/Turn_180", v2BackwardR);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 2, "/Movement/Run/Turn_180", v2BackwardL)->SetBlendOut(1.0f, 0.5f)->SetMirrored(true);
    standardMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 2, "/Movement/Run/Turn_180", v2BackwardR);
    standardMoveSet.SetOpenDoorAnim(templateNames, "/UpperBody/Open_Door");
    standardMoveSet.SetOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door");
    standardMoveSet.SetRunOpenDoorAnim(templateNames, "/UpperBody/UB_Open_Door_Run");
    standardMoveSet.SetRunOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door_Run");
    standardMoveSet.m_iEntries = iEntries;
    standardMoveSet.m_iTransitions = iTrans;
    standardMoveSet.m_DefaultState = iWalk;
    standardMoveSet.m_fTurnSpeed = 8.0f;

    iEntries = 0;
    DogMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 10000.0f, "/Movement/Stand");
    DogMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 10000.0f, "/Movement/Walk");
    DogMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 10000.0f, "/Movement/Run");
    DogMoveSet.m_iEntries = iEntries;
    DogMoveSet.m_iTransitions = 0;
    DogMoveSet.m_DefaultState = iRun;
    DogMoveSet.m_fTurnSpeed = 12.0f;
    DogMoveSet.m_AccelerationFactor = 3.0f;
    DogMoveSet.m_DecelerationFactor = 3.0f;

    iEntries = 0;
    RatMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Stand_Relaxed");
    RatMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk_Forward");
    RatMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Run_Forward");
    RatMoveSet.m_iEntries = iEntries;
    RatMoveSet.m_iTransitions = 0;
    RatMoveSet.m_DefaultState = iRun;
    RatMoveSet.m_fTurnSpeed = 20.0f;
    RatMoveSet.m_AccelerationFactor = 1.0f;
    RatMoveSet.m_DecelerationFactor = 2.0f;

    iEntries = 0;
    SlowMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Ambient/Stand_Relaxed");
    SlowMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Escort_Patient");
    SlowMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Stairs_Up")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSUP)->SetCompanionEntryTo(iWalk);
    SlowMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Stairs_Down")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSDOWN)->SetCompanionEntryTo(iWalk);
    iTrans = 0;
    SlowMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 1, "/Movement/Walk/Escort_Start", 0.0f, 1.0f);
    SlowMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 0, "/Movement/Walk/Escort_Stop", 0.0f, 1.0f);
    SlowMoveSet.SetOpenDoorAnim(templateNames, "/UpperBody/Open_Door");
    SlowMoveSet.SetOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door");
    SlowMoveSet.SetRunOpenDoorAnim(templateNames, "/UpperBody/UB_Open_Door_Run");
    SlowMoveSet.SetRunOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door_Run");
    SlowMoveSet.m_iEntries = iEntries;
    SlowMoveSet.m_iTransitions = iTrans;
    SlowMoveSet.m_DefaultState = iWalk;
    SlowMoveSet.m_fTurnSpeed = 8.0f;

    iEntries = 0;
    DrunkMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Drunk/Stand");
    DrunkMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Drunk/Walk");
    iTrans = 0;
    DrunkMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 1, "/Drunk/Start", 0.0f, 1.0f);
    DrunkMoveSet.SetOpenDoorAnim(templateNames, "/UpperBody/Open_Door");
    DrunkMoveSet.SetOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door");
    DrunkMoveSet.SetRunOpenDoorAnim(templateNames, "/UpperBody/UB_Open_Door_Run");
    DrunkMoveSet.SetRunOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door_Run");
    DrunkMoveSet.m_iEntries = iEntries;
    DrunkMoveSet.m_iTransitions = iTrans;
    DrunkMoveSet.m_DefaultState = iWalk;
    DrunkMoveSet.m_fTurnSpeed = 8.0f;

    iEntries = 0;
    iTrans = 0;
    DragMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Drag/Ambient");
    DragMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Drag/Forward");
    DragMoveSet.m_iEntries = iEntries;
    DragMoveSet.m_iTransitions = iTrans;
    DragMoveSet.m_DefaultState = iWalk;
    DragMoveSet.m_fTurnSpeed = 8.0f;

    iEntries = 0;
    JoggMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Ambient/Stand_Relaxed");
    JoggMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Forward");
    JoggMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/_Special_Walk_Run/Run_Forward");
    JoggMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Stairs_Up")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSUP)->SetCompanionEntryTo(iWalk);
    JoggMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Stairs_Down")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSDOWN)->SetCompanionEntryTo(iWalk);
    JoggMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Run/Stairs_Up")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSUP)->SetCompanionEntryTo(iRun);
    JoggMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Run/Stairs_Down")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSDOWN)->SetCompanionEntryTo(2);
    iTrans = 0;
    JoggMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 1, "/_Special_Walk_Run/Run_Start", 0.0f, 1.0f);
    JoggMoveSet.m_Transitions[iTrans++].Init(templateNames, 2, 0, "/_Special_Walk_Run/Run_Stop_Right", 0.0f, 1.0f)->SetBlendIn(0.5f)->SetMirrored(true);
    JoggMoveSet.m_Transitions[iTrans++].Init(templateNames, 2, 0, "/_Special_Walk_Run/Run_Stop_Right", 0.0f, 1.0f);
    JoggMoveSet.SetOpenDoorAnim(templateNames, "/UpperBody/Open_Door");
    JoggMoveSet.SetOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door");
    JoggMoveSet.SetRunOpenDoorAnim(templateNames, "/UpperBody/UB_Open_Door_Run");
    JoggMoveSet.SetRunOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door_Run");
    JoggMoveSet.m_iEntries = iEntries;
    JoggMoveSet.m_iTransitions = iTrans;
    JoggMoveSet.m_DefaultState = iWalk;
    JoggMoveSet.m_fTurnSpeed = 12.0f;

    iEntries = 0;
    DrillMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Ambient/Stand_Relaxed");
    DrillMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/_Special_Walk_Run/Walk_Forward");
    DrillMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/_Special_Walk_Run/Run_Forward");
    DrillMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Stairs_Up")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSUP)->SetCompanionEntryTo(iWalk);
    DrillMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Walk/Stairs_Down")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSDOWN)->SetCompanionEntryTo(iWalk);
    DrillMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Run/Stairs_Up")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSUP)->SetCompanionEntryTo(iRun);
    DrillMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Run/Stairs_Down")->SetFlags(Locomotion::ZEntry::FLAG_STAIRSDOWN)->SetCompanionEntryTo(iRun);
    iTrans = 0;
    DrillMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 1, "/_Special_Walk_Run/Walk_Start", 0.0f, 1.0f);
    DrillMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 0, "/_Special_Walk_Run/Walk_Stop", 0.0f, 1.0f);
    DrillMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 0, "/_Special_Walk_Run/Walk_Stop", 0.0f, 1.0f)->SetMirrored(true);
    DrillMoveSet.SetOpenDoorAnim(templateNames, "/UpperBody/Open_Door");
    DrillMoveSet.SetOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door");
    DrillMoveSet.SetRunOpenDoorAnim(templateNames, "/UpperBody/UB_Open_Door_Run");
    DrillMoveSet.SetRunOpenDoubleDoorAnim(templateNames, "/UpperBody/UB_Open_2_Door_Run");
    DrillMoveSet.m_iEntries = iEntries;
    DrillMoveSet.m_iTransitions = iTrans;
    DrillMoveSet.m_DefaultState = iWalk;
    DrillMoveSet.m_fTurnSpeed = 12.0f;

    TourGuideMoveSet = standardMoveSet;
    TourGuideMoveSet.m_Transitions[0].Init(templateNames, 0, 1, "/_Special/TouristGuideWalk", 0.0f, 1.0f);

    iEntries = 0;
    SneakMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Sneak/Ambient");
    SneakMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Sneak/Forward");
    SneakMoveSet.m_iEntries = iEntries;
    SneakMoveSet.m_iTransitions = 0;
    SneakMoveSet.m_DefaultState = iWalk;
    SneakMoveSet.m_fTurnSpeed = 8.0f;

    iEntries = 0;
    CrateMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Ambient/Stand_Relaxed");
    CrateMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/_Special/Barrell_WalkForward");
    iTrans = 0;
    CrateMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 1, "/_Special/Barrell_Start", 0.0f, 1.0f);
    CrateMoveSet.m_Transitions[iTrans++].Init(templateNames, 1, 0, "/_Special/Barrell_Stop", 0.0f, 1.0f);
    CrateMoveSet.m_iEntries = iEntries;
    CrateMoveSet.m_iTransitions = iTrans;
    CrateMoveSet.m_DefaultState = iWalk;
    CrateMoveSet.m_fTurnSpeed = 12.0f;

    iEntries = 0;
    BellyDanceMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Ambient/Stand_Relaxed");
    BellyDanceMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/_Special_Walk_Run/Walk_Forward");
    iTrans = 0;
    BellyDanceMoveSet.m_Transitions[iTrans++].Init(templateNames, 0, 1, "/_Special_Walk_Run/Walk_Start", 0.0f, 1.0f);
    BellyDanceMoveSet.m_iEntries = iEntries;
    BellyDanceMoveSet.m_iTransitions = iTrans;
    BellyDanceMoveSet.m_DefaultState = iWalk;
    BellyDanceMoveSet.m_fTurnSpeed = 8.0f;

    iEntries = 0;
    M11AssassinCartWheelLeftMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Ambient/Stand_Relaxed");
    M11AssassinCartWheelLeftMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/_Special/Cart_Wheel_Left")->SeekFullMoveCycles(true)->SetCycleCorrectionSpeed(0.5f);
    M11AssassinCartWheelLeftMoveSet.m_iEntries = iEntries;
    M11AssassinCartWheelLeftMoveSet.m_iTransitions = 0;
    M11AssassinCartWheelLeftMoveSet.m_DefaultState = iWalk;
    M11AssassinCartWheelLeftMoveSet.m_fTurnSpeed = 8.0f;

    iEntries = 0;
    M11AssassinCartWheelRightMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Ambient/Stand_Relaxed");
    M11AssassinCartWheelRightMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/_Special/Cart_Wheel_Right")->SeekFullMoveCycles(true)->SetCycleCorrectionSpeed(0.5f);
    M11AssassinCartWheelRightMoveSet.m_iEntries = iEntries;
    M11AssassinCartWheelRightMoveSet.m_iTransitions = 0;
    M11AssassinCartWheelRightMoveSet.m_DefaultState = iWalk;
    M11AssassinCartWheelRightMoveSet.m_fTurnSpeed = 8.0f;

    iEntries = 0;
    FastRunMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/Movement/Ambient/Stand_Relaxed");
    FastRunMoveSet.m_Entries[iEntries++].Init(templateNames, 1.0f, 0.0f, 0.0f, 100000.0f, "/_Special/Run_Forward_Fast");
    FastRunMoveSet.m_iEntries = iEntries;
    FastRunMoveSet.m_iTransitions = 0;
    FastRunMoveSet.m_DefaultState = iWalk;
    FastRunMoveSet.m_fTurnSpeed = 8.0f;

    Locomotion::ZStates::SetState(Locomotion::eUseDoor, &kUseDoor);
    Locomotion::ZStates::SetActionMap(PF4::PWA_DOOR, Locomotion::eUseDoor);
    Locomotion::ZStates::SetState(Locomotion::eEnterElevator, &kEnterElevator);
    Locomotion::ZStates::SetActionMap(PF4::PWA_ENTERELEVATOR, Locomotion::eEnterElevator);
    Locomotion::ZStates::SetState(Locomotion::eExitElevator, &kExitElevator);
    Locomotion::ZStates::SetActionMap(PF4::PWA_EXITELEVATOR, Locomotion::eExitElevator);
    Locomotion::ZStates::SetState(Locomotion::eTravelInElevator, &kTravelInElevator);
    Locomotion::ZStates::SetActionMap(PF4::PWA_RAPEL, Locomotion::eTravelInElevator);
}

// 0x00384b7c: Locomotion::ZUseDoor::TakeControl (2716 bytes)
bool Locomotion::ZUseDoor::TakeControl(ZActor *pEngineActor, bool bForce) {
    static bool bIsM13 = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M13;
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    if (pActor->m_UseDoorInfo.bits.m_bMovingThroughDoor) {
        return false;
    }
    if (!pActor->m_UseDoorInfo.m_CurrentDoorGeom) {
        pActor->m_UseDoorInfo.bits.m_bOpenDoorAnimStarted = false;
        int iStartIndex = pActor->m_ProgramQue[pActor->m_iQuePos + 1].m_StartIndex;
        PF4::ZDataRef nodeReference = pActor->m_Path.GetRef(iStartIndex);
        if (nodeReference.Type() == PF4::eLink) {
            V3 pos;
            V3 normal;
            PF4::EPathWayActions action;
            REF rData;
            pActor->GetPathFinder4()->MapNodeIdx(nodeReference, pos, normal, action, rData);
            if (rData) {
                ZGEOM *doorController = ZGEOM::RefToPtr(rData);
                if (doorController) {
                    if (CheckSetDoor(pEngineActor, &doorController)) {
                        pActor->ResetDoorUse();
                        pActor->m_UseDoorInfo.m_CurrentDoorGeom = doorController;
                        pActor->m_UseDoorInfo.m_LastDoorPing = 0;
                        pActor->m_UseDoorInfo.bits.m_bMovingThroughDoor = false;
                        FetchDoorInfo(pActor);
                    }
                }
            }
        }
    }
    ZGEOM *doorController = pActor->m_UseDoorInfo.m_CurrentDoorGeom;
    int32 timeNow = g_pSysInterface->FrameTime.secs;
    bool canOpenDoors = pActor->CanOpenDoors();
    if (bIsM13 && pActor->m_UseDoorInfo.bits.m_bDoorIsDouble) {
        SDoorInfoRequest doorInfo;
        pActor->SendCommand(doorController, m_msgRequestDoorInfo, &doorInfo);
        if (doorInfo.bLocked) {
            canOpenDoors = false;
        }
    }
    float remaining = pActor->m_pkBoid->Remaining();
    float boidRemaining = pActor->m_pkBoid->BoidRemaining();
    float speed = pActor->m_pkBoid->GetSpeed();
    float preferredSpeed = pActor->m_MoveSetBindings.m_PreferredSpeed;
    bool isFastMoving = false;
    if (speed >= 200.0f) {
        isFastMoving = true;
    }
    float startAnimSecondsBefore;
    float openDoorSecondsBefore;
    if (!isFastMoving) {
        if (pActor->m_UseDoorInfo.bits.m_bDoorIsDouble) {
            startAnimSecondsBefore = 1.0f;
            openDoorSecondsBefore = 0.6f;
        } else {
            startAnimSecondsBefore = 0.6f;
            openDoorSecondsBefore = 0.5f;
        }
    } else {
        startAnimSecondsBefore = 0.6f;
        openDoorSecondsBefore = 0.5f;
    }
    float startAnimDist = startAnimSecondsBefore * speed;
    float openDoorDist = openDoorSecondsBefore * speed;
    float cannotOpenDist = 100.0f;
    if (isFastMoving) {
        cannotOpenDist = 250.0f;
    }
    bool bRightHanded = false;
    if (pActor->m_UseDoorInfo.bits.m_iIsDoorOpen == 0) {
        pActor->m_UseDoorInfo.bits.m_iIsDoorOpen = 2;
    } else if (pActor->m_UseDoorInfo.bits.m_iIsDoorOpen == 1) {
        pActor->m_UseDoorInfo.bits.m_iIsDoorOpen = 2;
    }
    if (!canOpenDoors && doorController && boidRemaining <= cannotOpenDist && !IsDoorOpen(pActor)) {
        pActor->CancelPathWhenPossible();
        pActor->SendCommand(ZMSG(m_msgPathClosedDoor), 0, 0);
        pActor->GetBoid()->TeleportPosition(pActor->GetBoid()->GetTrackerPosition());
    }
    float registerUserSecondsBefore = 3.0f;
    float registerUserDist = preferredSpeed * registerUserSecondsBefore;
    if (doorController && remaining <= registerUserDist) {
        if (timeNow - pActor->m_UseDoorInfo.m_LastDoorPing >= 0x400) {
            pActor->m_UseDoorInfo.m_LastDoorPing = timeNow;
            SDoorUserInfo userInfo;
            userInfo.user = pActor;
            userInfo.direction = pActor->m_UseDoorInfo.bits.m_iMoveThroughDirection;
            userInfo.keepDoorOpen = false;
            pActor->SendCommand(doorController, m_msgRegisterNearbyUser, &userInfo);
        }
    }
    if (pActor->GetBoid()->IsMovementPausing()) {
        pActor->m_UseDoorInfo.m_HasPausedSecs += g_pSysInterface->DeltaFrameTime;
    }
    float pauseForOpenSecondsBefore = 3.0f;
    float pauseForOpenDist = preferredSpeed * pauseForOpenSecondsBefore;
    if (doorController && pActor->m_UseDoorInfo.m_LastDoorPing > 0 && !pActor->GetBoid()->IsMovementPausing()
        && remaining <= pauseForOpenDist && (!pActor->m_UseDoorInfo.bits.m_bDoorIsDouble || !IsDoorOpen(pActor))) {
        if (WaitForOtherActor(pActor)) {
            float pauseInSecs = 0.3f;
            float pauseForOpenDist = preferredSpeed * pauseInSecs;
            pActor->GetBoid()->SetPauseMovementAtDistance(pauseForOpenDist);
        }
    }
    if (doorController && pActor->m_UseDoorInfo.m_LastDoorPing > 0 && pActor->GetBoid()->IsMovementPausing()
        && pActor->m_UseDoorInfo.m_HasPausedSecs >= 1.0f) {
        if (!WaitForOtherActor(pActor)) {
            pActor->GetBoid()->UnpauseMovement();
        } else if (pActor->m_UseDoorInfo.bits.m_bDoorIsDouble && IsDoorOpen(pActor)) {
            pActor->GetBoid()->UnpauseMovement();
        }
    }
    float startAvoidingDist = speed * 2.0f;
    if (startAvoidingDist > 300.0f) {
        startAvoidingDist = 300.0f;
    }
    if (doorController && remaining <= startAvoidingDist && remaining >= 20.0f
        && pActor->m_UseDoorInfo.bits.m_bDoorIsDouble && pActor->m_UseDoorInfo.m_LastDoorPing > 0
        && pActor->GetBoid()->GetSpeedMultiplier() != 0.0f && IsDoorOpen(pActor)) {
        if (static_cast<float>(timeNow - pActor->m_UseDoorInfo.m_LastDirectPathQuery) >= 512.0f) {
            pActor->m_UseDoorInfo.m_LastDirectPathQuery = timeNow;
            V3 actorPos;
            V3 doorPos;
            pActor->GetActorWorldPosition(actorPos);
            int quePos = pActor->m_iQuePos;
            int iLast = pActor->m_ProgramQue[quePos].m_EndIndex;
            pActor->m_Path.GetPosition(iLast, doorPos);
            doorPos[1] = actorPos[1];
            V3 dirToDoor;
            vsub(dirToDoor, doorPos, actorPos);
            vnorm(dirToDoor);
            if (ZAbs(ZDot(dirToDoor, pActor->m_UseDoorInfo.m_DoorNormal)) >= 0.7f) {
                PF4::ZLocation location;
                pActor->GetPathFinder4()->MapLocation(doorPos, location);
                if (pActor->GetBoid()->HasDirectPathToPFLocation(location)) {
                    pActor->m_UseDoorInfo.m_LastDoorPing = timeNow;
                    SDoorUserInfo userInfo;
                    userInfo.user = pActor;
                    userInfo.direction = pActor->m_UseDoorInfo.bits.m_iMoveThroughDirection;
                    userInfo.keepDoorOpen = true;
                    pActor->SendCommand(doorController, m_msgRegisterNearbyUser, &userInfo);
                    pActor->m_UseDoorInfo.bits.m_bOpenDoorAnimStarted = false;
                    pActor->m_UseDoorInfo.bits.m_bDoorIsDouble = false;
                    if (pActor->GetBoid()->IsMovementPausing()) {
                        pActor->GetBoid()->UnpauseMovement();
                    }
                    pActor->m_UseDoorInfo.bits.m_bMovingThroughDoor = true;
                    return true;
                }
            }
        }
    }
    if (canOpenDoors && doorController && !pActor->m_UseDoorInfo.bits.m_bOpenDoorAnimStarted
        && remaining <= startAnimDist && !pActor->HasRunningUBAnim() && !pActor->HasScriptUBAnim()
        && !pActor->GetCurrentUBAnim(pActor->GetRHandItem(), pActor->GetLHandItem(), bRightHanded)
        && pActor->m_Locomotion.m_MoveSetNr >= 0) {
        if (!IsDoorOpen(pActor)) {
            Locomotion::ZSet *moveSet = Locomotion::ZMoveSets::m_pSets[pActor->m_Locomotion.m_MoveSetNr];
            ZAnimVariationHandle animHandle;
            bool mirror = false;

            if (isFastMoving) {
                if (!pActor->m_UseDoorInfo.bits.m_bDoorIsDouble) {
                    if (!IsLeftHingeDoor(pActor)) {
                        animHandle = moveSet->m_RunOpenDoorAnim;
                    } else {
                        mirror = true;
                        animHandle = moveSet->m_RunOpenDoorAnim;
                    }
                } else {
                    animHandle = moveSet->m_RunOpenDoubleDoorAnim;
                }
            } else {
                if (!pActor->m_UseDoorInfo.bits.m_bDoorIsDouble) {
                    if (!IsLeftHingeDoor(pActor)) {
                        animHandle = moveSet->m_OpenDoorAnim;
                    } else {
                        mirror = true;
                        animHandle = moveSet->m_OpenDoorAnim;
                    }
                } else {
                    animHandle = moveSet->m_OpenDoubleDoorAnim;
                }
            }
            if (animHandle.IsValid()) {
                pActor->SetScriptUBAnimToPlay(pActor->GetAnimHeaderFromVariation(animHandle), 1.0f, mirror);
            }
        }
        pActor->m_UseDoorInfo.bits.m_bOpenDoorAnimStarted = true;
    }
    if (canOpenDoors && doorController && remaining <= openDoorDist) {
        SendDoorOpen(doorController, pActor->GetRef());
    }
    if (bForce || (remaining <= openDoorDist && remaining <= startAnimDist)) {
        if (canOpenDoors && doorController) {
            SendDoorOpen(doorController, pActor->GetRef());
        }
        pActor->m_UseDoorInfo.bits.m_bOpenDoorAnimStarted = false;
        pActor->m_UseDoorInfo.bits.m_bDoorIsDouble = false;
        if (pActor->GetBoid()->IsMovementPausing()) {
            pActor->GetBoid()->UnpauseMovement();
        }
        pActor->m_UseDoorInfo.bits.m_bMovingThroughDoor = true;
        return true;
    }
    return false;
}

// 0x00385618: Locomotion::ZUseDoor::FetchDoorInfo (136 bytes)
void Locomotion::ZUseDoor::FetchDoorInfo(ZHM3Actor *pActor) {
    if (pActor->m_UseDoorInfo.m_CurrentDoorGeom) {
        SDoorInfoRequest request;
        pActor->SendCommand(pActor->m_UseDoorInfo.m_CurrentDoorGeom, m_msgRequestDoorInfo, &request);
        CopyV3(pActor->m_UseDoorInfo.m_DoorNormal, request.vRootNormal);
        FindDoorType(pActor);
        FindOurMoveThroughDirection(pActor);
    }
}

// 0x003856a0: Locomotion::ZUseDoor::FindDoorType (96 bytes)
void Locomotion::ZUseDoor::FindDoorType(ZHM3Actor *pActor) {
    if (pActor->m_UseDoorInfo.m_CurrentDoorGeom) {
        if (pActor->m_UseDoorInfo.m_CurrentDoorGeom->FindEvent("SingleDoor")) {
            pActor->m_UseDoorInfo.bits.m_bDoorIsDouble = false;
        } else {
            pActor->m_UseDoorInfo.bits.m_bDoorIsDouble = true;
        }
    }
}

// 0x00385700: Locomotion::ZUseDoor::FindOurMoveThroughDirection (256 bytes)
// The move-through direction is horizontal: it points from the door vertex
// back to the vertex the actor stands on, and the door bit records which side.
void Locomotion::ZUseDoor::FindOurMoveThroughDirection(ZHM3Actor *pActor) {
    pActor->m_UseDoorInfo.bits.m_iMoveThroughDirection = false;
    ZGEOM *doorController = pActor->m_UseDoorInfo.m_CurrentDoorGeom;
    if (!doorController && pActor->m_Path.GetSize() > 0) {
        return;
    }
    V3 actorPosAtDoor;
    V3 doorPos;
    pActor->m_Path.GetPosition(pActor->m_ProgramQue[pActor->m_iQuePos].m_EndIndex - 1, actorPosAtDoor);
    pActor->m_Path.GetPosition(pActor->m_ProgramQue[pActor->m_iQuePos].m_EndIndex, doorPos);
    doorPos[1] = actorPosAtDoor[1];
    V3 actorDir;
    vsub(actorDir, actorPosAtDoor, doorPos);
    if (ZDot(actorDir, pActor->m_UseDoorInfo.m_DoorNormal) >= 0.0f) {
        pActor->m_UseDoorInfo.bits.m_iMoveThroughDirection = false;
    } else {
        pActor->m_UseDoorInfo.bits.m_iMoveThroughDirection = true;
    }
}

// 0x00385800: Locomotion::ZUseDoor::IsLeftHingeDoor (236 bytes)
// Reads the door normal at the path vertex the actor stands on: a door whose
// normal points away from the walk direction has its hinge on the left.
bool Locomotion::ZUseDoor::IsLeftHingeDoor(ZHM3Actor *pActor) {
    ZGEOM *doorController = pActor->m_UseDoorInfo.m_CurrentDoorGeom;
    if (doorController) {
        if (pActor->m_UseDoorInfo.bits.m_bDoorIsDouble) {
            return false;
        }
        V3 actorPosAtDoor;
        V3 doorPos;
        pActor->m_Path.GetPosition(pActor->m_ProgramQue[pActor->m_iQuePos].m_EndIndex - 1, actorPosAtDoor);
        pActor->m_Path.GetPosition(pActor->m_ProgramQue[pActor->m_iQuePos].m_EndIndex, doorPos);
        V3 actorDir;
        doorPos[1] = actorPosAtDoor[1];
        vsub(actorDir, doorPos, actorPosAtDoor);
        bool bIsLeftHinge = false;
        if (ZDot(actorDir, pActor->m_UseDoorInfo.m_DoorNormal) >= 0.0f) {
            bIsLeftHinge = false;
        } else {
            bIsLeftHinge = true;
        }
        return bIsLeftHinge;
    }
    return false;
}

// 0x003858ec: Locomotion::ZUseDoor::IsDoorOpen (172 bytes)
bool Locomotion::ZUseDoor::IsDoorOpen(ZHM3Actor *pActor) {
    if (pActor->m_UseDoorInfo.bits.m_iIsDoorOpen < 2) {
        return pActor->m_UseDoorInfo.bits.m_iIsDoorOpen != 0;
    }
    ZGEOM *doorController = pActor->m_UseDoorInfo.m_CurrentDoorGeom;
    EDoorState state;
    if (doorController) {
        pActor->SendCommand(doorController, m_msgDoorStatus, &state);
        if (state == DSCLOSED || state == DSCLOSING) {
            pActor->m_UseDoorInfo.bits.m_iIsDoorOpen = false;
            return false;
        }
        pActor->m_UseDoorInfo.bits.m_iIsDoorOpen = true;
        return true;
    }
    return true;
}

// 0x00385998: Locomotion::ZUseDoor::ApproachSpeed (16 bytes)
float Locomotion::ZUseDoor::ApproachSpeed(ZActor *pBaseActor) { return 700.0f; }

// 0x003859a8: Locomotion::ZUseDoor::ReleaseControl (8 bytes)
bool Locomotion::ZUseDoor::ReleaseControl(ZActor *pActor, bool bForce) { return true; }

// 0x003859b0: Locomotion::ZUseDoor::UpdatePosition (8 bytes)
void Locomotion::ZUseDoor::UpdatePosition(ZActor *pEngineActor, float fDeltaTime) {}

// 0x003859b8: Locomotion::ZUseDoor::WaitForOtherActor (424 bytes)
bool Locomotion::ZUseDoor::WaitForOtherActor(ZHM3Actor *pActor) {
    ZGEOM *doorController = pActor->m_UseDoorInfo.m_CurrentDoorGeom;
    static const float MAX_DOOR_PAUSE_SECS = 10.0f;
    static const float DOOR_PAUSE_WITHIN_SECS_SAME = 0.4f;
    static const float DOOR_PAUSE_WITHIN_SECS_OPPOSITE = 1.5f;
    if (!doorController) {
        return false;
    }
    if (pActor->m_UseDoorInfo.m_HasPausedSecs >= MAX_DOOR_PAUSE_SECS) {
        return false;
    }
    if (pActor->m_pkBoid->IsMovementPausing()) {
        if (pActor->m_UseDoorInfo.m_HasPausedSecs < 1.0f) {
            return true;
        }
    }
    SDoorUserInfo userInfo;
    userInfo.user = pActor;
    pActor->SendCommand(doorController, m_msgGetUserInFrontOfMe, &userInfo);
    if (!userInfo.user) {
        return false;
    }
    if (userInfo.user == pActor) {
        return false;
    }
    V3 pos;
    pActor->GetActorWorldPosition(pos);
    V3 doorPos;
    doorController->GetWorldPosition(doorPos);
    float distToDoor = vdist(pos, doorPos);
    ZGEOM *otherUser = userInfo.user;
    otherUser->GetObjectId();
    float thisActorSpeed = pActor->m_MoveSetBindings.m_PreferredSpeed;
    if (distToDoor < userInfo.userToDoorDist) {
        return false;
    }
    float doorPauseWithinDistSame = thisActorSpeed * DOOR_PAUSE_WITHIN_SECS_SAME;
    float doorPauseWithinDistOpposite = thisActorSpeed * DOOR_PAUSE_WITHIN_SECS_OPPOSITE;
    if (doorPauseWithinDistSame > 300.0f) {
        doorPauseWithinDistSame = 300.0f;
    }
    if (doorPauseWithinDistOpposite > 300.0f) {
        doorPauseWithinDistOpposite = 300.0f;
    }
    if (pActor->m_UseDoorInfo.bits.m_iMoveThroughDirection == userInfo.direction
            ? distToDoor - userInfo.userToDoorDist < doorPauseWithinDistSame
            : distToDoor - userInfo.userToDoorDist < doorPauseWithinDistOpposite) {
        return true;
    }
    return false;
}

// 0x00385b60: Locomotion::ZUseDoor::CheckSetDoor (760 bytes)
bool Locomotion::ZUseDoor::CheckSetDoor(ZActor *pActor, ZGEOM **pDoorGeom) {
    if (IsGeomType<ZGROUP>(*pDoorGeom) && (*pDoorGeom)->FindEvent("MultiDoor")) {
        return true;
    }
    if (IsGeomType<ZGEOM>(*pDoorGeom) && (*pDoorGeom)->FindEvent("SingleDoor")) {
        return true;
    }
    int iStartIndex = pActor->m_ProgramQue[pActor->m_iQuePos + 1].m_StartIndex;
    PF4::ZDataRef nodeReference = pActor->m_Path.GetRef(iStartIndex);
    V3 pos;
    V3 normal;
    V3 size;
    M33 m0;
    PF4::EPathWayActions action;
    REF rData;
    ZBaseGeom *pBaseGeoms[32];
    uint32 iNumGeoms;
    uint32 i;
    SetV3(size, 50.0f, 50.0f, 50.0f);
    mreset(m0);
    pActor->GetPathFinder4()->MapNodeIdx(nodeReference, pos, normal, action, rData);
    pos[1] += 75.0f;
    iNumGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(pBaseGeoms, pBaseGeoms + 32, GT_Groups, m0, pos, size, COLIMASK_Background | COLIMASK_NoWalk | COLIMASK_Sight, true, true, true);
    for (i = 0; i < iNumGeoms; i++) {
        if (pBaseGeoms[i]->m_pExtraGeom->FindEvent("MultiDoor")) {
            *pDoorGeom = pBaseGeoms[i]->m_pExtraGeom;
            return true;
        }
    }
    iNumGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(pBaseGeoms, pBaseGeoms + 32, GT_StdObjs, m0, pos, size, COLIMASK_Background | COLIMASK_NoWalk | COLIMASK_Sight, true, true, true);
    for (i = 0; i < iNumGeoms; i++) {
        if (pBaseGeoms[i]->m_pExtraGeom->FindEvent("SingleDoor")) {
            *pDoorGeom = pBaseGeoms[i]->m_pExtraGeom;
            return true;
        }
    }
    return false;
}

// 0x00385e58: PrintActorState (8 bytes)
void PrintActorState(ZHM3Actor *pActor) {}

// 0x00385e60: CanActorActionInterruptLocoPrg (84 bytes)
bool CanActorActionInterruptLocoPrg(ZHM3Actor *pActor) {
    if (pActor == 0) {
        return false;
    }
    uint32 actionId = pActor->CurrentLnkActionId();
    if (actionId == ACTORACTION_Pushed || actionId == ACTORACTION_StrangleInElevator) {
        return true;
    }
    return false;
}

// 0x00385eb4: Locomotion::ZEnterElevator::TakeControl (760 bytes)
bool Locomotion::ZEnterElevator::TakeControl(ZActor *pEngineActor, bool bForce) {
    if (g_pEngineData->m_LoadingGame) {
        return false;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    float fTargetDistance = pActor->m_pkBoid->Remaining();
    if (bForce || fTargetDistance < 40.0f) {
        PrintActorState(pActor);
        REF rClosestElevator = GetHM3GameData()->FindClosestElevator(pActor->GetRef(), 1.0e38f);
        if (rClosestElevator) {
            V3 BoidStartPosition;
            int LinkStartIndex = pActor->m_ProgramQue[pActor->m_iQuePos].m_EndIndex;
            pActor->m_Path.GetPosition(LinkStartIndex, BoidStartPosition);
            V3 BoidEndPosition;
            int iEndIndex = pActor->m_ProgramQue[pActor->m_iQuePos + 1].m_EndIndex;
            pActor->m_Path.GetPosition(iEndIndex, BoidEndPosition);
            REF rHatch = 0;
            pActor->SendCommand(rClosestElevator, m_msgGetHatchGeom, &rHatch);
            if (rHatch) {
                V3 vHatch;
                vset(vHatch, 0.0f, 0.0f, 0.0f);
                ZGEOM::RefToPtr(rHatch)->GetRootPoint(vHatch);
                BoidEndPosition[0] = vHatch[0];
                BoidEndPosition[2] = vHatch[2];
            } else {
                V3 vTmp;
                vsub(vTmp, BoidEndPosition, BoidStartPosition);
                vscalar(vTmp, 0.5f);
                vadd(BoidEndPosition, BoidEndPosition, vTmp);
            }
            V3 v0;
            M33 m0;
            pActor->GetRootTM(m0, v0);
            sActorElevatorRequest EReq;
            sFloorDefRequest FReq;
            sUseElevatorInfo EInfo;
            CopyV3(EInfo.vLinkEndPos, BoidEndPosition);
            EInfo.rElevator = rClosestElevator;
            CopyV3(FReq.vPos, v0);
            pActor->SendCommand(rClosestElevator, m_msgRequestFloorDef, &FReq);
            EInfo.rTo = FReq.rTarget;
            EInfo.rFrom = FReq.rTarget;
            EInfo.eAEState = AE_WAITING_FORELEVATOR;
            EInfo.tEndPosReqTime = TIMETYPE(0);
            EInfo.nCellIdx = -1;
            EInfo.bMoving = false;
            EReq.rRequester = pActor->GetRef();
            EReq.rTarget = EInfo.rFrom;
            pActor->m_sActorElevatorInfo.eAEState = EInfo.eAEState;
            pActor->m_sActorElevatorInfo.rElevator = EInfo.rElevator;
            pActor->m_sActorElevatorInfo.rTo = EInfo.rTo;
            pActor->m_sActorElevatorInfo.rFrom = EInfo.rFrom;
            CopyV3(pActor->m_sActorElevatorInfo.vLinkEndPos, EInfo.vLinkEndPos);
            pActor->m_sActorElevatorInfo.tEndPosReqTime = EInfo.tEndPosReqTime;
            pActor->m_sActorElevatorInfo.nCellIdx = EInfo.nCellIdx;
            pActor->m_sActorElevatorInfo.bMoving = EInfo.bMoving;
            pActor->SendCommand(rClosestElevator, m_msgActorRequestElevator, &EReq);
            pActor->m_fCurrentBaseMoveFramePrc = 0.0f;
            PrintActorState(pActor);
            return true;
        }
    }
    return false;
}

// 0x003861ac: Locomotion::ZEnterElevator::UpdatePosition (432 bytes)
void Locomotion::ZEnterElevator::UpdatePosition(ZActor *pEngineActor, float fDeltaTime) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    pActor->m_sActorElevatorInfo.bMoving = false;
    if (pActor->m_sActorElevatorInfo.eAEState == AE_WAITING_FORELEVATOR) {
        if (pActor->GetEndPosReqTime() != 0) {
            if (pActor->GetEndPosReqTime() + 10.0f < g_pSysInterface->FrameTime) {
                pActor->SetEndPosReqTime(TIMETYPE(0));
                TakeControl(pEngineActor, true);
            }
        }
        StandActorStill(pEngineActor, fDeltaTime);
        return;
    }
    if (pActor->m_sActorElevatorInfo.nCellIdx == -1 && pActor->GetEndPosReqTime() == 0) {
        REF rElevator = pActor->m_sActorElevatorInfo.rElevator;
        scellrequest sReq;
        pActor->SendCommand(rElevator, g_pEngineData->RegisterZMsg("REQCELL", 0, 0, 0), &sReq);
        pActor->SetEndPosReqTime(g_pSysInterface->FrameTime);
        pActor->m_sActorElevatorInfo.nCellIdx = sReq.idx;
        CopyV3(pActor->m_sActorElevatorInfo.vLinkEndPos, sReq.pos);
    }
    if (pActor->m_sActorElevatorInfo.nCellIdx != -1) {
        MoveActorIntoElevator(pEngineActor, fDeltaTime);
    } else {
        pActor->m_sActorElevatorInfo.eAEState = AE_WAITING_FORELEVATOR;
    }
}

// 0x0038635c: Locomotion::ZEnterElevator::Interruptable (72 bytes)
bool Locomotion::ZEnterElevator::Interruptable(ZActor *pEngineActor) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    eActorElevatorState eState = pActor->m_sActorElevatorInfo.eAEState;
    if (eState == AE_WAITING_FORELEVATOR || eState == AE_INSIDE_ELEVATOR || CanActorActionInterruptLocoPrg(pActor)) {
        return true;
    }
    return false;
}

// 0x003863a4: Locomotion::ZEnterElevator::Breakable (72 bytes)
bool Locomotion::ZEnterElevator::Breakable(ZActor *pEngineActor) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    eActorElevatorState eState = pActor->m_sActorElevatorInfo.eAEState;
    if (eState == AE_WAITING_FORELEVATOR || eState == AE_INSIDE_ELEVATOR || CanActorActionInterruptLocoPrg(pActor)) {
        return true;
    }
    return false;
}

// 0x003863ec: Locomotion::ZEnterElevator::UnreserveCellInElevator (120 bytes)
void Locomotion::ZEnterElevator::UnreserveCellInElevator(REF rElevator, ZHM3Actor *pActor) {
    ZMSG msgUnreserveCell = g_pEngineData->RegisterZMsg("UNRESERVECELL", 0, 0, 0);
    pActor->SendCommand(rElevator, msgUnreserveCell, reinterpret_cast<void *>(pActor->m_sActorElevatorInfo.nCellIdx));
    pActor->m_sActorElevatorInfo.nCellIdx = -1;
}

// 0x00386464: Locomotion::ZEnterElevator::ReleaseControl (156 bytes)
bool Locomotion::ZEnterElevator::ReleaseControl(ZActor *pEngineActor, bool bForce) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    if (bForce) {
        if (pActor->m_sActorElevatorInfo.nCellIdx != -1 && pActor->m_sActorElevatorInfo.rElevator) {
            UnreserveCellInElevator(pActor->m_sActorElevatorInfo.rElevator, pActor);
        }
        pActor->m_sActorElevatorInfo.bMoving = false;
        return bForce;
    }
    if (pActor->m_sActorElevatorInfo.eAEState != AE_INSIDE_ELEVATOR) {
        return false;
    }
    if (pActor->m_sActorElevatorInfo.nCellIdx != -1 && pActor->m_sActorElevatorInfo.rElevator) {
        UnreserveCellInElevator(pActor->m_sActorElevatorInfo.rElevator, pActor);
        pActor->m_sActorElevatorInfo.bMoving = false;
    }
    return true;
}

// 0x00386500: Locomotion::ZEnterElevator::StandActorStill (172 bytes)
void Locomotion::ZEnterElevator::StandActorStill(ZActor *pEngineActor, float fDeltaTime) {
    M33 matrix;
    V3 position;
    V3 direction;
    pEngineActor->GetRootTM(matrix, position);
    vneg(direction, matrix);
    pEngineActor->m_MoveSetBindings.m_MoveSpeed = pEngineActor->m_MoveSetBindings.m_PreferredSpeed;
    ZVector3f boidPosition;
    boidPosition.x = position[0];
    boidPosition.y = position[1];
    boidPosition.z = position[2];
    pEngineActor->m_pkBoid->TeleportPositionBoidOnly(boidPosition);
    pEngineActor->LocoFromMotion(position, direction, position, direction, true, fDeltaTime);
}

// 0x003865ac: Locomotion::ZEnterElevator::MoveActorIntoElevator (492 bytes)
void Locomotion::ZEnterElevator::MoveActorIntoElevator(ZActor *pEngineActor, float fDeltaTime) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    REF rElevator = pActor->m_sActorElevatorInfo.rElevator;
    if (!rElevator) {
        return;
    }
    ZGEOM::RefToPtr(rElevator);
    M33 m1;
    V3 v0;
    V3 v1;
    V3 sLine;
    CopyV3(v0, pActor->m_sActorElevatorInfo.vLinkEndPos);
    pActor->GetRootTM(m1, v1);
    v0[1] = v1[1];
    sLine[0] = v0[0] - v1[0];
    sLine[1] = 0.0f;
    sLine[2] = v0[2] - v1[2];
    if (vlen(sLine) < 30.0f) {
        pActor->m_pkBoid->TeleportPosition(ZVector3f(v0[0], v0[1], v0[2]));
        pActor->m_sActorElevatorInfo.eAEState = AE_INSIDE_ELEVATOR;
        pActor->SetEndPosReqTime(TIMETYPE(0));
        UnreserveCellInElevator(rElevator, pActor);
        pActor->m_sActorElevatorInfo.bMoving = false;
    } else {
        V3 v2;
        V3 vCurDir;
        float speed = fDeltaTime * 170.0f;
        vsetlen(sLine, speed);
        vadd(v2, v1, sLine);
        vneg(vCurDir, m1);
        pActor->m_MoveSetBindings.m_MoveSpeed = pActor->m_MoveSetBindings.m_PreferredSpeed;
        pActor->m_pkBoid->TeleportPositionBoidOnly(ZVector3f(v0[0], v0[1], v0[2]));
        pActor->LocoFromMotion(v1, vCurDir, v2, vCurDir, true, fDeltaTime);
        pActor->m_sActorElevatorInfo.bMoving = true;
    }
}

// 0x00386798: Locomotion::ZExitElevator::TakeControl (684 bytes)
bool Locomotion::ZExitElevator::TakeControl(ZActor *pEngineActor, bool bForce) {
    if (g_pEngineData->m_LoadingGame) {
        return false;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    eActorElevatorState eAEState = pActor->m_sActorElevatorInfo.eAEState;
    if (eAEState == AE_MOVE_OUTSIDEELEVATOR) {
        V3 BoidEndPosition;
        int iEndIndex;
        V3 v0;
        M33 m0;
        sFloorDefRequest FReq;
        pActor->m_pkBoid->m_eState = eControlled;
        REF rUsedElevator = pActor->m_sActorElevatorInfo.rElevator;
        iEndIndex = pActor->m_ProgramQue[pActor->m_iQuePos + 1].m_EndIndex;
        pActor->m_Path.GetPosition(iEndIndex, BoidEndPosition);
        pActor->GetRootTM(m0, v0);
        sUseElevatorInfo EInfo;
        CopyV3(EInfo.vLinkEndPos, BoidEndPosition);
        EInfo.rElevator = rUsedElevator;
        CopyV3(FReq.vPos, v0);
        pActor->SendCommand(rUsedElevator, ZEnterElevator::m_msgRequestFloorDef, &FReq);
        EInfo.rTo = FReq.rTarget;
        EInfo.rFrom = FReq.rTarget;
        EInfo.eAEState = eAEState;
        pActor->m_sActorElevatorInfo.eAEState = EInfo.eAEState;
        pActor->m_sActorElevatorInfo.rElevator = EInfo.rElevator;
        pActor->m_sActorElevatorInfo.rTo = EInfo.rTo;
        pActor->m_sActorElevatorInfo.rFrom = EInfo.rFrom;
        CopyV3(pActor->m_sActorElevatorInfo.vLinkEndPos, EInfo.vLinkEndPos);
        pActor->m_sActorElevatorInfo.tEndPosReqTime = EInfo.tEndPosReqTime;
        pActor->m_sActorElevatorInfo.nCellIdx = EInfo.nCellIdx;
        pActor->m_sActorElevatorInfo.bMoving = EInfo.bMoving;
        pActor->m_fCurrentBaseMoveFramePrc = 0.0f;
        PrintActorState(pActor);
        return true;
    } else {
        REF rUsedElevator = pActor->m_sActorElevatorInfo.rElevator;
        V3 v0;
        M33 m0;
        V3 BoidEndPosition;
        int iEndIndex;
        sFloorDefRequest FReq;
        sActorElevatorRequest EReq;
        if (!rUsedElevator) {
            rUsedElevator = GetHM3GameData()->FindClosestElevator(pActor->GetRef(), 1.0e38f);
        }
        pActor->GetRootTM(m0, v0);
        pActor->m_pkBoid->m_eState = eControlled;
        iEndIndex = pActor->m_ProgramQue[pActor->m_iQuePos + 1].m_EndIndex;
        pActor->m_Path.GetPosition(iEndIndex, BoidEndPosition);
        sUseElevatorInfo EInfo;
        CopyV3(FReq.vPos, BoidEndPosition);
        pActor->SendCommand(rUsedElevator, ZEnterElevator::m_msgRequestFloorDef, &FReq);
        EInfo.rTo = FReq.rTarget;
        EInfo.rFrom = FReq.rTarget;
        EInfo.rElevator = rUsedElevator;
        EInfo.eAEState = AE_INSIDE_ELEVATOR;
        CopyV3(EInfo.vLinkEndPos, BoidEndPosition);
        pActor->m_sActorElevatorInfo.eAEState = EInfo.eAEState;
        pActor->m_sActorElevatorInfo.rElevator = EInfo.rElevator;
        pActor->m_sActorElevatorInfo.rTo = EInfo.rTo;
        pActor->m_sActorElevatorInfo.rFrom = EInfo.rFrom;
        CopyV3(pActor->m_sActorElevatorInfo.vLinkEndPos, EInfo.vLinkEndPos);
        pActor->m_sActorElevatorInfo.tEndPosReqTime = EInfo.tEndPosReqTime;
        pActor->m_sActorElevatorInfo.nCellIdx = EInfo.nCellIdx;
        pActor->m_sActorElevatorInfo.bMoving = EInfo.bMoving;
        EReq.rRequester = pActor->GetRef();
        EReq.rTarget = FReq.rTarget;
        pActor->SendCommand(rUsedElevator, ZEnterElevator::m_msgActorRequestElevator, &EReq);
        return true;
    }
}

// 0x00386a44: Locomotion::ZExitElevator::UpdatePosition (44 bytes)
void Locomotion::ZExitElevator::UpdatePosition(ZActor *pEngineActor, float fDeltaTime) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    pActor->m_sActorElevatorInfo.bMoving = false;
    if (pActor->m_sActorElevatorInfo.eAEState == AE_MOVE_OUTSIDEELEVATOR) {
        MoveActorOutElevator(pActor, fDeltaTime);
    } else {
        StandActorStill(pActor, fDeltaTime);
    }
}

// 0x00386a70: Locomotion::ZExitElevator::ReleaseControl (28 bytes)
bool Locomotion::ZExitElevator::ReleaseControl(ZActor *pEngineActor, bool bForce) {
    if (bForce) {
        return bForce;
    }
    return static_cast<ZHM3Actor *>(pEngineActor)->m_sActorElevatorInfo.eAEState == AE_NONE;
}

// 0x00386a8c: Locomotion::ZExitElevator::StandActorStill (172 bytes)
void Locomotion::ZExitElevator::StandActorStill(ZActor *pEngineActor, float fDeltaTime) {
    M33 matrix;
    V3 position;
    V3 direction;
    pEngineActor->GetRootTM(matrix, position);
    vneg(direction, matrix);
    pEngineActor->m_MoveSetBindings.m_MoveSpeed = pEngineActor->m_MoveSetBindings.m_PreferredSpeed;
    ZVector3f boidPosition;
    boidPosition.x = position[0];
    boidPosition.y = position[1];
    boidPosition.z = position[2];
    pEngineActor->m_pkBoid->TeleportPositionBoidOnly(boidPosition);
    pEngineActor->LocoFromMotion(position, direction, position, direction, true, fDeltaTime);
}

// 0x00386b38: Locomotion::ZExitElevator::MoveActorOutElevator (876 bytes)
void Locomotion::ZExitElevator::MoveActorOutElevator(ZActor *pEngineActor, float fDeltaTime) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    sUseElevatorInfo *EInfo = &pActor->m_sActorElevatorInfo;
    M33 m0;
    V3 vEndPos;
    V3 v0;
    V3 sLine;
    pActor->GetRootTM(m0, v0);
    if (!g_pSysInterface->m_pEngineData->m_pPathfinder4Data->PositionInside(EInfo->vLinkEndPos)) {
        V3 vTmpEndPos;
        CopyV3(vTmpEndPos, EInfo->vLinkEndPos);
        vTmpEndPos[1] = v0[1];
        for (int i = 0; i < 15; i++) {
            {
                V3 tmp;
                vsub(tmp, vTmpEndPos, v0);
                float f = vlen(tmp) + i;
                vnorm(tmp);
                vscalar(tmp, f);
                vadd(vTmpEndPos, v0, tmp);
            }
            if (g_pSysInterface->m_pEngineData->m_pPathfinder4Data->PositionInside(vTmpEndPos)) {
                CopyV3(EInfo->vLinkEndPos, vTmpEndPos);
                break;
            }
        }
    }
    CopyV3(vEndPos, EInfo->vLinkEndPos);
    vEndPos[1] = v0[1];
    vsub(sLine, vEndPos, v0);
    if (vlen(sLine) < 10.0f) {
        V3 BoidEndPosition;
        CopyV3(BoidEndPosition, pActor->m_sActorElevatorInfo.vLinkEndPos);
        pActor->m_pkBoid->TeleportPosition(ZVector3f(BoidEndPosition[0], BoidEndPosition[1], BoidEndPosition[2]));
        pActor->SetActorRootTM(m0, v0);
        sUseElevatorInfo info;
        info.rTo = 0;
        info.rFrom = 0;
        info.rElevator = 0;
        vset(info.vLinkEndPos, 0.0f, 0.0f, 0.0f);
        info.eAEState = AE_NONE;
        pActor->m_sActorElevatorInfo.eAEState = info.eAEState;
        pActor->m_sActorElevatorInfo.rElevator = info.rElevator;
        pActor->m_sActorElevatorInfo.rTo = info.rTo;
        pActor->m_sActorElevatorInfo.rFrom = info.rFrom;
        CopyV3(pActor->m_sActorElevatorInfo.vLinkEndPos, info.vLinkEndPos);
        pActor->m_sActorElevatorInfo.tEndPosReqTime = info.tEndPosReqTime;
        pActor->m_sActorElevatorInfo.nCellIdx = info.nCellIdx;
        pActor->m_sActorElevatorInfo.bMoving = info.bMoving;
        pActor->m_sActorElevatorInfo.bMoving = false;
    } else {
        V3 v2;
        V3 vCurDir;
        V3 vNewDir;
        float speed = fDeltaTime * 170.0f;
        vsetlen(sLine, speed);
        vadd(v2, v0, sLine);
        vnorm(sLine);
        CopyV3(vNewDir, sLine);
        vneg(vCurDir, m0);
        pActor->m_MoveSetBindings.m_MoveSpeed = pActor->m_MoveSetBindings.m_PreferredSpeed;
        pActor->m_pkBoid->TeleportPositionBoidOnly(ZVector3f(vEndPos[0], vEndPos[1], vEndPos[2]));
        pActor->LocoFromMotion(v0, vCurDir, v2, vCurDir, true, fDeltaTime);
        pActor->m_sActorElevatorInfo.bMoving = true;
    }
}

// 0x00386ea4: Locomotion::ZExitElevator::Interruptable (60 bytes)
bool Locomotion::ZExitElevator::Interruptable(ZActor *pEngineActor) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    if (pActor->m_sActorElevatorInfo.eAEState != AE_MOVE_OUTSIDEELEVATOR || CanActorActionInterruptLocoPrg(pActor)) {
        return true;
    }
    return false;
}

// 0x00386ee0: Locomotion::ZExitElevator::Breakable (60 bytes)
bool Locomotion::ZExitElevator::Breakable(ZActor *pEngineActor) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    if (pActor->m_sActorElevatorInfo.eAEState != AE_MOVE_OUTSIDEELEVATOR || CanActorActionInterruptLocoPrg(pActor)) {
        return true;
    }
    return false;
}

// 0x00386f1c: Locomotion::ZTravelInElevator::UpdatePosition (140 bytes)
void Locomotion::ZTravelInElevator::UpdatePosition(ZActor *pEngineActor, float fDeltaTime) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    M33 matrix;
    V3 position;
    V3 direction;
    pActor->m_sActorElevatorInfo.bMoving = false;
    pEngineActor->GetRootTM(matrix, position);
    vneg(direction, matrix);
    pEngineActor->m_MoveSetBindings.m_MoveSpeed = pEngineActor->m_MoveSetBindings.m_PreferredSpeed;
    pEngineActor->LocoFromMotion(position, direction, position, direction, true, fDeltaTime);
}

// 0x00386fa8: Locomotion::ZTravelInElevator::TakeControl (512 bytes)
bool Locomotion::ZTravelInElevator::TakeControl(ZActor *pEngineActor, bool bForce) {
    if (g_pEngineData->m_LoadingGame) {
        return false;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    if (pActor->m_sActorElevatorInfo.eAEState == AE_INSIDE_ELEVATOR) {
        REF rUsedElevator;
        int inc;
        V3 BoidEndPosition;
        int iEndIndex;
        V3 v0;
        M33 m0;
        sActorElevatorRequest EReq;
        sFloorDefRequest FReq;
        pActor->m_pkBoid->m_eState = eControlled;
        rUsedElevator = pActor->m_sActorElevatorInfo.rElevator;
        inc = 0;
        while (pActor->m_ProgramQue[pActor->m_iQuePos + inc].m_PathAction != PF4::PWA_EXITELEVATOR && pActor->m_iQuePos + inc < pActor->m_iProgramQueSize) {
            inc++;
        }
        if (pActor->m_ProgramQue[pActor->m_iQuePos + inc].m_PathAction != PF4::PWA_EXITELEVATOR) {
            inc = 0;
        }
        iEndIndex = pActor->m_ProgramQue[pActor->m_iQuePos + inc].m_EndIndex;
        pActor->m_Path.GetPosition(iEndIndex, BoidEndPosition);
        pActor->GetRootTM(m0, v0);
        sUseElevatorInfo EInfo;
        CopyV3(EInfo.vLinkEndPos, BoidEndPosition);
        CopyV3(FReq.vPos, BoidEndPosition);
        EInfo.rElevator = rUsedElevator;
        pActor->SendCommand(rUsedElevator, ZEnterElevator::m_msgRequestFloorDef, &FReq);
        EInfo.eAEState = AE_INSIDE_ELEVATOR;
        EInfo.rTo = FReq.rTarget;
        EInfo.rFrom = FReq.rTarget;
        EReq.rRequester = pActor->GetRef();
        EReq.rTarget = EInfo.rFrom;
        pActor->m_sActorElevatorInfo.eAEState = EInfo.eAEState;
        pActor->m_sActorElevatorInfo.rElevator = EInfo.rElevator;
        pActor->m_sActorElevatorInfo.rTo = EInfo.rTo;
        pActor->m_sActorElevatorInfo.rFrom = EInfo.rFrom;
        CopyV3(pActor->m_sActorElevatorInfo.vLinkEndPos, EInfo.vLinkEndPos);
        pActor->m_sActorElevatorInfo.tEndPosReqTime = EInfo.tEndPosReqTime;
        pActor->m_sActorElevatorInfo.nCellIdx = EInfo.nCellIdx;
        pActor->m_sActorElevatorInfo.bMoving = EInfo.bMoving;
        pActor->SendCommand(rUsedElevator, ZEnterElevator::m_msgActorRequestElevator, &EReq);
        pActor->m_fCurrentBaseMoveFramePrc = 0.0f;
        PrintActorState(pActor);
        return true;
    }
    return false;
}

// 0x003871a8: Locomotion::ZTravelInElevator::ReleaseControl (176 bytes)
bool Locomotion::ZTravelInElevator::ReleaseControl(ZActor *pEngineActor, bool bForce) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEngineActor);
    if (bForce) {
        return bForce;
    }
    if (pActor->m_sActorElevatorInfo.eAEState == AE_MOVE_OUTSIDEELEVATOR) {
        int inc = 0;
        while (pActor->m_ProgramQue[pActor->m_iQuePos + inc].m_PathAction != PF4::PWA_EXITELEVATOR && pActor->m_iQuePos + inc < pActor->m_iProgramQueSize) {
            inc++;
        }
        if (pActor->m_iQuePos + inc - 1 < pActor->m_iProgramQueSize) {
            pActor->m_iQuePos = pActor->m_iQuePos + inc - 1;
        }
        return true;
    }
    return false;
}

// 0x00387258: __static_initialization_and_destruction_0 (840 bytes)

// 0x003875a0: global constructors keyed to kUseDoor (28 bytes)

// 0x003875bc: global destructors keyed to kUseDoor (28 bytes)

// 0x00465ad0: Locomotion::ZTravelInElevator::Interruptable (8 bytes)
bool Locomotion::ZTravelInElevator::Interruptable(ZActor *pActor) { return false; }

