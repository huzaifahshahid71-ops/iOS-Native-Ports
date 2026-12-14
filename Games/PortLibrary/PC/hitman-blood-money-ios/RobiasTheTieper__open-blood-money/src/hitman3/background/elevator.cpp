#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/elevator.h"
#include "hitman3/background/zelevatorbound.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/eventsbase/action.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/abs.h"
#include "engine/globals/globals.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3actormovesets.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/background/keycardreader.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/system/sysinput.h"
#include "engine/audio/soundengine/sound.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/dooropen.h"
#include "engine/zstdlib/zscriptc_messages.h"

static const char *MSG_GETNAME = "GetName";

// 0x002dbf30: CRequestElevatorManager::CRequestElevatorManager (40 bytes)
CRequestElevatorManager::CRequestElevatorManager() {
    m_RequestArray.m_lNrEntries = 0;
    m_rElevatorHouse = 0;
    RemoveHitmanRequest();
}

// 0x002dbf58: CRequestElevatorManager::~CRequestElevatorManager (16 bytes)
CRequestElevatorManager::~CRequestElevatorManager() {}

// 0x002dbf88: CRequestElevatorManager::PlaceActorRequest (240 bytes)
void CRequestElevatorManager::PlaceActorRequest(REF rActor, REF rFloor) {
    if (m_RequestArray.Count() != 0) {
        for (uint32 i = 0; i < m_RequestArray.Count(); i++) {
            if (m_RequestArray[i].rRequester == rActor) {
                m_RequestArray[i].rRequester = rActor;
                m_RequestArray[i].rTargetFloor = rFloor;
                m_RequestArray[i].nDirection = DecideDirection(rActor);
                return;
            }
        }
    }
    sRequest req;
    req.nDirection = DecideDirection(rActor);
    req.rRequester = rActor;
    req.rTargetFloor = rFloor;
    m_RequestArray.Add(req);
}

// 0x002dc078: CRequestElevatorManager::DecideDirection (64 bytes)
int CRequestElevatorManager::DecideDirection(REF rActor) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
    if (pActor) {
        return pActor->m_sActorElevatorInfo.eAEState == AE_WAITING_FORELEVATOR ? ES_MOVING_UP : ES_MOVING_DOWN;
    }
    return 0;
}

// 0x002dc0b8: CRequestElevatorManager::PlaceHitmanRequest (28 bytes)
void CRequestElevatorManager::PlaceHitmanRequest(REF rFloor) {
    m_sHitmanRequest.nDirection = 0;
    m_sHitmanRequest.rRequester = GetHM3GameData()->m_rHitman;
    m_sHitmanRequest.rTargetFloor = rFloor;
}

// 0x002dc0d4: CRequestElevatorManager::GetNextActorRequest (108 bytes)
bool CRequestElevatorManager::GetNextActorRequest(sRequest &Request) {
    if (m_RequestArray.m_lNrEntries != 0) {
        const sRequest &next = m_RequestArray.m_Array[0];
        int nDirection = next.nDirection;
        REF rRequester = next.rRequester;
        REF rTargetFloor = next.rTargetFloor;
        Request.nDirection = nDirection;
        Request.rRequester = rRequester;
        Request.rTargetFloor = rTargetFloor;
        m_RequestArray.RemoveAt(0);
        return true;
    }
    return false;
}

// 0x002dc140: CRequestElevatorManager::GetHitmanRequest (60 bytes)
bool CRequestElevatorManager::GetHitmanRequest(sRequest &Request) {
    if (m_sHitmanRequest.rTargetFloor == 0) {
        return false;
    }
    int nDirection = m_sHitmanRequest.nDirection;
    REF rRequester = m_sHitmanRequest.rRequester;
    Request.rTargetFloor = m_sHitmanRequest.rTargetFloor;
    Request.rRequester = rRequester;
    Request.nDirection = nDirection;
    RemoveHitmanRequest();
    return true;
}

// 0x002dc17c: CRequestElevatorManager::RemoveHitmanRequest (16 bytes)
void CRequestElevatorManager::RemoveHitmanRequest() {
    m_sHitmanRequest.rTargetFloor = 0;
    m_sHitmanRequest.rRequester = 0;
    m_sHitmanRequest.nDirection = 0;
}

// 0x002dc18c: CRequestElevatorManager::SetElevatorHouse (8 bytes)
void CRequestElevatorManager::SetElevatorHouse(REF rElevatorHouse) {
    m_rElevatorHouse = rElevatorHouse;
}

// 0x002dc194: CRequestElevatorManager::IsHitmanRequestPresent (12 bytes)
bool CRequestElevatorManager::IsHitmanRequestPresent() {
    return m_sHitmanRequest.rTargetFloor != 0;
}

// 0x002dc1a0: CRequestElevatorManager::IsActorRequestPresent (12 bytes)
bool CRequestElevatorManager::IsActorRequestPresent() {
    return m_RequestArray.m_lNrEntries != 0;
}

// 0x002dc1ac: sElevCell::IsPointInside (80 bytes)
bool sElevCell::IsPointInside(float *vLocPoint) {
    if (ZAbs(vLocPoint[0] - vCenter[0]) <= 60.0f) {
        if (ZAbs(vLocPoint[2] - vCenter[2]) <= 60.0f) {
            return true;
        }
    }
    return false;
}

ZROUTCLASSINFO ZGEOM_ElevatorHouse_ClassInfo("ZGEOM_ElevatorHouse", sizeof(CElevatorHouse), 0,
    "ElevatorHouse", "ZGEOM", 5, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CElevatorHouse> CElevatorHouse_Producer("ZGEOM_ElevatorHouse", ZGEOM_ElevatorHouse_ClassInfo);
ZFactoryProducer<CElevatorHouse> CElevatorHouse_Producer2("ElevatorHouse", ZGEOM_ElevatorHouse_ClassInfo);
ZMessageResolver CElevatorHouse::m_msgAddObserver("MSG_ADDOBSERVER");
ZMessageResolver CElevatorHouse::m_msgRemoveObserver("MSG_REMOVEOBSERVER");
ZMessageResolver CElevatorHouse::m_msgElevatorLocation("MSG_ELEVATOR_LOCATION");
ZMessageResolver CElevatorHouse::m_msgElevatorMoving("MSG_ELEVATOR_MOVING");
ZMessageResolver CElevatorHouse::m_msgCanMove("MSG_CANMOVE");
ZMessageResolver CElevatorHouse::m_msgActive("MSG_ACTIVE");
ZMessageResolver CElevatorHouse::m_msgRegisterElevator("RegisterElevator");
ZMessageResolver CElevatorHouse::m_msgRequestElevatorInfo("RequestElevatorInfo");
ZMessageResolver CElevatorHouse::m_msgElevatorStarted("ElevatorStarted");
ZMessageResolver CElevatorHouse::m_msgElevatorStoped("ElevatorStopped");
ZMessageResolver CElevatorHouse::m_msgActorRequestElevator("ActorRequestElevator");
ZMessageResolver CElevatorHouse::m_msgRequestFloorDef("RequestFloorDef");
ZMessageResolver CElevatorHouse::m_msgRequestDeltaY("RequestDeltaY");
ZMessageResolver CElevatorHouse::m_msgSetIgnoreBlockingProperty("SetIgnoreBlockingProperty");
ZMessageResolver CElevatorHouse::m_msgGetHatchCameraGeom("GetHatchCameraGeom");
ZMessageResolver CElevatorHouse::m_msgGetBodyPosGeom("GetBodyPosGeom");
ZMessageResolver CElevatorHouse::m_msgPauseElevator("PauseElevator");
ZMessageResolver CElevatorHouse::m_msgUnpauseElevator("UnPauseElevator");
ZMessageResolver CElevatorHouse::m_msgGetHatchGeom("GetHatchGeom");
ZMessageResolver CElevatorHouse::m_msgRegisterPanel("REGISTERPANEL");
ZMessageResolver CElevatorHouse::m_msgGetActionForFloor("GETACTIONFORFLOOR");
ZMessageResolver CElevatorHouse::m_msgReqCell("REQCELL");
ZMessageResolver CElevatorHouse::m_msgUnReserveCell("UNRESERVECELL");
ZMessageResolver CElevatorHouse::m_msgGetFloorPivotDelta("GETPIVOTDELTA");
ZMessageResolver CElevatorHouse::m_msgGetElevBound("GETELEVBOUND");

// 0x002dc1fc: CElevatorHouse::CElevatorHouse (168 bytes)
CElevatorHouse::CElevatorHouse()
    : m_Doors(3, 0), m_Buttons(3, 0), m_rtObservers(2, 0), m_tWaitStart(0) {}

// 0x002dc2a4: CElevatorHouse::Init (224 bytes)
void CElevatorHouse::Init() {
    m_eState = ES_STOPPED;
    m_Doors.Count();
    m_rMovingSound = 0;
    m_rMoveToLocation = 0;
    rActorRequester = 0;
    rRequestedFloor = 0;
    m_CurrentRequest.nDirection = 0;
    m_CurrentRequest.rTargetFloor = 0;
    m_CurrentRequest.rRequester = 0;
    m_bActive = true;
    m_fDeltaY = 0.0f;
    m_tWaitStart = 0;
    m_ReqManager.SetElevatorHouse(m_pBaseGeom->GetRef());
    if (m_eElevatorType == E_NORMAL && m_fSpeed > 3.0f) {
        m_fSpeed = 3.0f;
    }
    m_pElevatorBound = 0;
    m_rMainDoor = 0;
    m_rPanel = 0;
    m_nHatchCellIdx = -1;
    m_rHiddenPanelAction = 0;
    m_pAction = 0;
    m_bSlowDownBump = false;
    m_fPivotFloorDelta = -1.0f;
    m_fWaitTime = 2.0f;
}

// 0x002dc384: CElevatorHouse::Init2 (628 bytes)
void CElevatorHouse::Init2() {
    if (m_eElevatorType == E_NORMAL) {
        CloseDoors();
        OpenDoors();
        if (&m_Doors) {
            RefRun RRun;
            (&m_Doors)->RunInitNxtRef(&RRun);
            REF rDoor = (&m_Doors)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                if (rDoor) {
                    ZGEOM *pDoor = ZGEOM::RefToPtr(rDoor);
                    pDoor->SendCommand(g_pEngineData->RegisterZMsg("ForceFastCloseDoor", 0, 0, 0), 0, 0);
                }
                rDoor = (&m_Doors)->RunNxtRef(&RRun);
            }
        }
    } else {
        CloseDoors();
        bool bVal = false;
        if (&m_Doors) {
            RefRun RRun;
            (&m_Doors)->RunInitNxtRef(&RRun);
            REF rDoor = (&m_Doors)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                if (rDoor) {
                    ZGEOM *pDoor = ZGEOM::RefToPtr(rDoor);
                    pDoor->SendCommand(g_pEngineData->RegisterZMsg("SetAutoClose", 0, 0, 0), &bVal, 0);
                }
                rDoor = (&m_Doors)->RunNxtRef(&RRun);
            }
        }
        m_eState = ES_INITFOOD;
    }
    if (m_Buttons.Count() != 0) {
        REF rElevator = m_pBaseGeom->GetRef();
        if (&m_Buttons) {
            RefRun RRun;
            (&m_Buttons)->RunInitNxtRef(&RRun);
            REF rButton = (&m_Buttons)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                m_pBaseGeom->SendCommand(rButton, m_msgRegisterElevator, reinterpret_cast<void *>(rElevator));
                rButton = (&m_Buttons)->RunNxtRef(&RRun);
            }
        }
    }
    GetHM3GameData()->AddElevator(m_pBaseGeom->GetRef());
    SetDoorsIgnoreBlockingObject();
    CreateLinkDoors();
    InitElevBound();
}

// 0x002dc5f8: CElevatorHouse::PostInit2 (56 bytes)
void CElevatorHouse::PostInit2() {
    CreateClimbHatchAction();
    InitCells();
    InitShaftController();
    CalcPivotDelta();
}

// 0x002dc630: CElevatorHouse::InitElevBound (200 bytes)
void CElevatorHouse::InitElevBound() {
    ZGROUP *pBaseGroup = static_cast<ZGROUP *>(m_pBaseGeom);
    for (const ZBaseGeom *pBaseGeom = pBaseGroup->m_pBaseGeom; pBaseGeom; pBaseGroup->RecurGetNext(&pBaseGeom)) {
        if (!pBaseGeom)
            continue;
        if (IsGeomType<ZELEVATORBOUND>(pBaseGeom)) {
            m_pElevatorBound = static_cast<ZELEVATORBOUND *>(pBaseGeom->m_pExtraGeom);
            return;
        }
    }
    m_pElevatorBound = 0;
}

// 0x002dc6f8: CElevatorHouse::CalcPivotDelta (288 bytes)
void CElevatorHouse::CalcPivotDelta() {
    if (m_fPivotFloorDelta > -1.0f) {
        return;
    }
    M33 orientation;
    V3 position;
    V3 lineStart;
    m_pBaseGeom->GetRootTM(orientation, position);
    lineStart[0] = 0.0f;
    lineStart[2] = 0.0f;
    lineStart[1] = 100.0f;
    m_pBaseGeom->GetRootPoint(lineStart);
    COLI collision;
    vcopy(collision.lp, lineStart);
    collision.m_bBothSides = true;
    collision.ln[0] = 0.0f;
    collision.ln[2] = 0.0f;
    collision.ln[1] = -150.0f;
    if (g_pEngineData->m_pRoot->ChkLineColi(&collision, GT_StdObjs, COLIMASK_Sight, -1, true, true)) {
        m_fPivotFloorDelta = collision.cp[1] - position[1];
        if (m_fPivotFloorDelta < 0.0f) {
            m_fPivotFloorDelta = 0.0f;
        }
    } else {
        m_fPivotFloorDelta = 5.0f;
    }
}

// 0x002dc818: CElevatorHouse::InitShaftController (252 bytes)
void CElevatorHouse::InitShaftController() {
    ZGEOM *pHouse = m_pBaseGeom;
    ZGROUP *pParent = pHouse->m_pBaseGeom->ParentGroup();
    while (pParent) {
        if (IsGeomType<ZROOM>(pParent)) {
            break;
        }
        pParent = pParent->m_pBaseGeom->ParentGroup();
    }
    if (pParent && IsGeomType<ZROOM>(pParent) && pParent != g_pEngineData->m_pRoot && !pParent->FindEvent("ElevatorShaft")) {
        CElevatorShaft *pShaft = static_cast<CElevatorShaft *>(pParent->AddEvent("ZROOM_ElevatorShaft"));
        if (pShaft) {
            pShaft->m_rElevatorHouse = pHouse->GetRef();
        }
    }
}

// 0x002dc914: CElevatorHouse::InitCells (824 bytes)
void CElevatorHouse::InitCells() {
    if (m_sCells.Count() != 0) {
        return;
    }
    V3 c0;
    V3 s0;
    M33 m0;
    m_pBaseGeom->GetRootTM(m0, c0);
    m_pBaseGeom->GetCen(c0);
    m_pBaseGeom->GetRootPoint(c0);
    m_pBaseGeom->GetSize(s0);
    s0[0] -= 110.0f;
    s0[2] -= 110.0f;
    int mod = static_cast<int>(s0[0] / 60.0f);
    s0[0] = static_cast<float>(mod) * 60.0f;
    mod = static_cast<int>(s0[2] / 60.0f);
    s0[2] = static_cast<float>(mod) * 60.0f;
    int32 x;
    for (x = static_cast<int>(s0[0]); -s0[0] <= static_cast<float>(x); x -= 120.0f) {
        for (int z = static_cast<int>(s0[2]); -s0[2] <= static_cast<float>(z); z -= 120.0f) {
            sElevCell cell;
            vset(cell.vCenter, static_cast<float>(x), 0.0f, static_cast<float>(z));
            m_sCells.Add(cell);
        }
    }
    for (x = 0; x < m_sCells.Count(); x++) {
        V3 c;
        v3copy(c, m_sCells[x].vCenter);
        m_pBaseGeom->GetRootPoint(c);
        if (!g_pSysInterface->m_pEngineData->m_pPathfinder4Data->PositionInside(c)) {
            m_sCells.RemoveAt(x);
            x--;
        }
    }
    REF r = LookForNamedGeom("hatch");
    if (!r) {
        return;
    }
    vreset(c0);
    ZGEOM::RefToPtr(r)->GetRootPoint(c0);
    m_pBaseGeom->GetLocalPoint(c0);
    for (x = 0; x < m_sCells.Count(); x++) {
        if (m_sCells[x].IsPointInside(c0)) {
            m_nHatchCellIdx = x;
            break;
        }
    }
}

// 0x002dcc4c: CElevatorHouse::ResetCellsOccupiedFlag (60 bytes)
void CElevatorHouse::ResetCellsOccupiedFlag() {
    for (uint32 iCell = 0; iCell < m_sCells.m_lNrEntries; iCell++) {
        m_sCells.m_Array[iCell].bOccupied = false;
    }
}

// 0x002dcc88: CElevatorHouse::GetFreeCell (576 bytes)
sElevCell *CElevatorHouse::GetFreeCell(int &idx) {
    ZHM3Actor *pActorsInElev[64];
    V3 v;
    const ZBaseGeom *pBaseGeom = 0;
    int nCounter = 0;
    int i;
    int j;
    pBaseGeom = m_pBaseGeom->m_pBaseGeom;
    idx = -1;
    while (pBaseGeom) {
        if (IsGeomType<ZHM3Actor>(pBaseGeom)) {
            ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pBaseGeom->m_pExtraGeom);
            if (pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE) {
                pActorsInElev[nCounter] = pActor;
                nCounter++;
            }
        }
        m_pBaseGeom->RecurGetNext(&pBaseGeom);
    }
    if (nCounter < m_sCells.Count()) {
        ResetCellsOccupiedFlag();
        for (i = 0; i < nCounter; i++) {
            vset(v, 0.0f, 0.0f, 0.0f);
            pActorsInElev[i]->GetRootPoint(v);
            m_pBaseGeom->GetLocalPoint(v);
            for (j = 0; j < m_sCells.Count(); j++) {
                if (m_sCells[j].IsPointInside(v)) {
                    m_sCells[j].bOccupied = true;
                    break;
                }
            }
        }
        if (m_nHatchCellIdx != -1) {
            sElevCell *pCell = &m_sCells[m_nHatchCellIdx];
            if (!pCell->bOccupied && !pCell->bReserved) {
                idx = m_nHatchCellIdx;
                return pCell;
            }
        }
        for (i = 0; i < m_sCells.Count(); i++) {
            if (!m_sCells[i].bOccupied && !m_sCells[i].bReserved) {
                idx = i;
                return &m_sCells[i];
            }
        }
    }
    return 0;
}

// 0x002dcec8: CElevatorHouse::CreateClimbHatchAction (196 bytes)
void CElevatorHouse::CreateClimbHatchAction() {
    if (m_pAction) {
        return;
    }
    ZGEOM *pHatch = ZGEOM::RefToPtr(LookForNamedGeom("hatch"));
    if (!pHatch) {
        return;
    }
    const char *szClimbHatch = "AllLevels/Actions/ClimbHatch";
    m_pAction = ZAction::AddAction(pHatch, szClimbHatch, szClimbHatch, AT_CLIMBHATCH, 0, m_pBaseGeom->GetRef(),
        200, 0);
    if (!m_pAction) {
        return;
    }
    const char *szStrangle = "AllLevels/Actions/Strangle";
    ZAction::AddAction(pHatch, szStrangle, szStrangle, AT_STRANGELINELEVATOR, 0, m_pBaseGeom->GetRef(), 200, 0);
}

// 0x002dcf8c: CElevatorHouse::FrameUpdate (1540 bytes)
void CElevatorHouse::FrameUpdate() {
    V3 v0;
    V3 v1;
    vreset(v0);
    vreset(v1);
    GetBaseGeom()->GetPos(v0);
    switch (m_eState) {
    case ES_INITFOOD:
        vreset(m_vDestination);
        m_pBaseGeom->GetRootPoint(m_vDestination);
        m_eState = ES_WAITING;
        break;
    case ES_MOVING_UP:
    case ES_MOVING_DOWN: {
        V3 CurrentPos;
        if (m_rHiddenPanelAction) {
            static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rHiddenPanelAction))->Show();
            m_rHiddenPanelAction = 0;
        }
        GetBaseGeom()->GetPos(CurrentPos);
        float deltay = m_vDestination[1] - CurrentPos[1];
        float fSpeed = m_fSpeed * g_pSysInterface->DeltaFrameTime * 10.0f;
        if (ZAbs(deltay) < fSpeed * 3.0f) {
            m_eState = ES_ARRIVED;
            if (g_pGameData && GetHM3GameData()->GetHitman() && GetHM3GameData()->GetHitman()->IsInElevator()) {
                SysInput::instance
                    ->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)
                    ->StartHaptic(HE_BUMP_SMALL, 0.0f, 1.0f, false);
            }
            fSpeed = deltay;
            if (m_iStopSound) {
                AddSound(m_iStopSound);
            }
        } else if (ZAbs(deltay) < static_cast<float>(m_iShortDistance)) {
            if (deltay > 0.0f) {
                fSpeed = fSpeed * 3.0f;
            } else {
                fSpeed = fSpeed * -3.0f;
            }
            if (m_bSlowDownBump) {
                if (g_pGameData && GetHM3GameData()->GetHitman() && GetHM3GameData()->GetHitman()->IsInElevator()) {
                    SysInput::instance
                        ->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)
                        ->StartHaptic(HE_BUMP_EXTRASMALL, 0.0f, 1.0f, false);
                }
                m_bSlowDownBump = false;
            }
        } else {
            if (deltay > 0.0f) {
                fSpeed = fSpeed * 10.0f;
            } else {
                fSpeed = fSpeed * -10.0f;
            }
        }
        CurrentPos[1] = CurrentPos[1] + fSpeed;
        GetBaseGeom()->SetPos(CurrentPos);
        break;
    }
    case ES_ARRIVED:
        if (m_rMovingSound) {
            ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rMovingSound);
            if (pSound) {
                delete pSound;
            }
            m_rMovingSound = 0;
        }
        StopSparks();
        OpenDoors();
        if (DoorsOpen()) {
            m_eState = ES_STOPPED;
        }
        break;
    case ES_STOPPED:
        NotifyObservers(m_msgElevatorLocation);
        NotifyButtons(m_msgElevatorStoped);
        ElevatorStoppedAtFloor(m_rMoveToLocation);
        m_rMoveToLocation = 0;
        if (!m_ReqManager.IsHitmanRequestPresent() && !m_ReqManager.IsActorRequestPresent()) {
            DeactivateFrameUpdate();
        } else {
            if (m_ReqManager.IsActorRequestPresent()) {
                m_ReqManager.GetNextActorRequest(m_CurrentRequest);
            } else {
                m_ReqManager.GetHitmanRequest(m_CurrentRequest);
            }
            OnReqMoveTo(ZGEOM::RefToPtr(m_CurrentRequest.rTargetFloor));
        }
        break;
    case ES_WAITING: {
        bool bStart = false;
        if (m_eElevatorType == E_NORMAL) {
            if (m_tWaitStart + m_fWaitTime < g_pSysInterface->FrameTime && !ActorsEnteringExitingElevator()) {
                bStart = true;
            } else if (!ActorsEnteringExitingElevator()) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(m_CurrentRequest.rRequester);
                if (pGeom && IsGeomType<ZHitman3>(pGeom) && m_fWaitTime == 2.0f) {
                    bStart = true;
                } else {
                    bStart = false;
                }
            }
        } else {
            bStart = true;
        }
        if (bStart) {
            CloseDoors();
            if (DoorsClosed()) {
                StartSparks();
                V3 CurrentPos;
                GetBaseGeom()->GetPos(CurrentPos);
                float deltay = m_vDestination[1] - CurrentPos[1];
                if (deltay < 0.0f) {
                    m_eState = ES_MOVING_DOWN;
                } else {
                    m_eState = ES_MOVING_UP;
                }
                m_bSlowDownBump = true;
                if (g_pGameData && GetHM3GameData()->GetHitman() && GetHM3GameData()->GetHitman()->IsInElevator()) {
                    SysInput::instance
                        ->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)
                        ->StartHaptic(HE_BUMP_SMALL, 0.0f, 1.0f, false);
                }
                NotifyButtons(m_msgElevatorStarted);
                if (m_iStartSound) {
                    AddSound(m_iStartSound);
                }
                if (!m_rMovingSound) {
                    if (m_iMovingSound) {
                        m_rMovingSound = AddSound(m_iMovingSound);
                    } else {
                        m_rMovingSound = 0;
                    }
                }
                m_tWaitStart = 0;
            }
        }
        break;
    }
    }
    GetBaseGeom()->GetPos(v1);
    m_fDeltaY = v1[1] - v0[1];
}

// 0x002dd590: CElevatorHouse::StartSparks (260 bytes)
void CElevatorHouse::StartSparks() {
    ZGROUP *pBaseGroup = static_cast<ZGROUP *>(m_pBaseGeom);
    for (const ZBaseGeom *pBaseGeom = pBaseGroup->m_pBaseGeom; pBaseGeom; pBaseGroup->RecurGetNext(&pBaseGeom)) {
        if (!pBaseGeom)
            continue;
        if (!IsGeomType<ZParticleEmitter>(pBaseGeom))
            continue;
        ZGEOM *pParticle = pBaseGeom->m_pExtraGeom;
        ZMSG msg = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
        pParticle->SendCommand(msg, 0, 0);
    }
}

// 0x002dd694: CElevatorHouse::StopSparks (260 bytes)
void CElevatorHouse::StopSparks() {
    ZGROUP *pBaseGroup = static_cast<ZGROUP *>(m_pBaseGeom);
    for (const ZBaseGeom *pBaseGeom = pBaseGroup->m_pBaseGeom; pBaseGeom; pBaseGroup->RecurGetNext(&pBaseGeom)) {
        if (!pBaseGeom)
            continue;
        if (!IsGeomType<ZParticleEmitter>(pBaseGeom))
            continue;
        ZGEOM *pParticle = pBaseGeom->m_pExtraGeom;
        ZMSG msg = g_pEngineData->RegisterZMsg("Deactivate", 0, 0, 0);
        pParticle->SendCommand(msg, 0, 0);
    }
}

// 0x002dd798: CElevatorHouse::Command (840 bytes)
int32 CElevatorHouse::Command(ZMSG Msg, void *pData) {
    if (Msg == m_dwMoveToMsg) {
        if (m_bActive) {
            m_ReqManager.PlaceHitmanRequest(reinterpret_cast<REF>(pData));
            ActivateFrameUpdate(false);
        }
    } else if (Msg == m_dwStopMsg) {
        OnReqStop(ZGEOM::RefToPtr(reinterpret_cast<REF>(pData)));
    } else if (Msg == m_msgAddObserver) {
        m_rtObservers.Add(reinterpret_cast<REF>(pData));
    } else if (Msg == m_msgRemoveObserver) {
        m_rtObservers.Remove(reinterpret_cast<REF>(pData));
    } else if (Msg == m_msgCanMove) {
        if (pData) {
            static_cast<CCom *>(pData)->SetVal("fcmpersecond", m_fSpeed * 10.0f);
        }
    } else if (Msg == m_msgActive) {
        m_bActive = pData != 0;
    } else if (Msg == m_msgRequestElevatorInfo) {
        sQueryElevatorState *pQuery = static_cast<sQueryElevatorState *>(pData);
        pQuery->ElevatorState = m_eState;
        pQuery->bDoorsClosed = DoorsClosed();
        pQuery->rElevatorDoors = &m_Doors;
        pQuery->ElevatorType = m_eElevatorType;
    } else if (Msg == m_msgRequestFloorDef) {
        sFloorDefRequest *pRequest = static_cast<sFloorDefRequest *>(pData);
        pRequest->rTarget = ReqFloorDefFromPos(pRequest->vPos);
    } else if (Msg == m_msgActorRequestElevator) {
        sActorElevatorRequest *pRequest = static_cast<sActorElevatorRequest *>(pData);
        rRequestedFloor = pRequest->rTarget;
        if (rRequestedFloor) {
            rActorRequester = pRequest->rRequester;
            m_ReqManager.PlaceActorRequest(rActorRequester, rRequestedFloor);
            ActivateFrameUpdate(false);
        }
    } else if (Msg == m_msgRequestDeltaY) {
        *static_cast<float *>(pData) = m_fDeltaY;
    } else if (Msg == m_msgGetHatchCameraGeom) {
        *static_cast<REF *>(pData) = LookForNamedGeom("camera");
    } else if (Msg == m_msgGetBodyPosGeom) {
        *static_cast<REF *>(pData) = LookForNamedGeom("bodypos");
    } else if (Msg == m_msgPauseElevator) {
        m_eTmpState = m_eState;
        m_eState = ES_PAUSED;
    } else if (Msg == m_msgUnpauseElevator) {
        m_eState = m_eTmpState;
    } else if (Msg == m_msgGetHatchGeom) {
        *static_cast<REF *>(pData) = LookForNamedGeom("hatch");
    } else if (Msg == m_msgRegisterPanel) {
        m_rPanel = reinterpret_cast<REF>(pData);
    } else if (Msg == m_msgUnReserveCell) {
        uint32 lIdx = static_cast<uint32>(reinterpret_cast<uintptr>(pData));
        if (lIdx < m_sCells.Count() && lIdx != static_cast<uint32>(-1)) {
            m_sCells[lIdx].bReserved = false;
        }
    } else if (Msg == m_msgReqCell) {
        scellrequest *pRequest = static_cast<scellrequest *>(pData);
        int idx = -1;
        sElevCell *pCell = GetFreeCell(idx);
        if (pCell && idx != -1) {
            v3copy(pRequest->pos, pCell->vCenter);
            m_pBaseGeom->GetRootPoint(pRequest->pos);
            pRequest->idx = idx;
            pCell->bReserved = true;
        } else {
            pRequest->idx = -1;
            vreset(pRequest->pos);
        }
    } else if (Msg == m_msgGetFloorPivotDelta) {
        *static_cast<float *>(pData) = m_fPivotFloorDelta;
    } else if (Msg == m_msgGetElevBound) {
        *static_cast<ZELEVATORBOUND **>(pData) = m_pElevatorBound;
    }
    return 0;
}

// 0x002ddae0: CElevatorHouse::LookForNamedGeom (264 bytes)
REF CElevatorHouse::LookForNamedGeom(const char *pName) {
    ZGROUP *pBaseGroup = static_cast<ZGROUP *>(m_pBaseGeom);
    REF retRef = 0;
    for (const ZBaseGeom *pBaseGeom = pBaseGroup->m_pBaseGeom; pBaseGeom; pBaseGroup->RecurGetNext(&pBaseGeom)) {
        if (!pBaseGeom)
            continue;
        if (IsGeomType<ZLNKOBJ>(pBaseGeom))
            continue;
        if (stristr(pBaseGeom->m_pExtraGeom->m_pBaseGeom->Name(), pName)) {
            retRef = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
            break;
        }
    }
    return retRef;
}

// 0x002ddbe8: CElevatorHouse::End (8 bytes)
void CElevatorHouse::End() {}

// 0x002ddbf0: CElevatorHouse::NotifyObservers (156 bytes)
void CElevatorHouse::NotifyObservers(ZMSG obsMsg) {
    if (m_rMoveToLocation) {
        if (&m_rtObservers) {
            RefRun run;
            (&m_rtObservers)->RunInitNxtRef(&run);
            REF rObserver = (&m_rtObservers)->RunNxtRef(&run);
            while (run._RunPtr) {
                m_pBaseGeom->SendCommand(rObserver, obsMsg, reinterpret_cast<void *>(m_rMoveToLocation));
                rObserver = (&m_rtObservers)->RunNxtRef(&run);
            }
        }
    }
}

// 0x002ddc8c: CElevatorHouse::NotifyButtons (148 bytes)
void CElevatorHouse::NotifyButtons(ZMSG Msg) {
    if (&m_Buttons) {
        RefRun run;
        (&m_Buttons)->RunInitNxtRef(&run);
        REF rButton = (&m_Buttons)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_pBaseGeom->SendCommand(rButton, Msg, 0);
            rButton = (&m_Buttons)->RunNxtRef(&run);
        }
    }
}

// 0x002ddd20: CElevatorHouse::OpenDoors (324 bytes)
void CElevatorHouse::OpenDoors() {
    V3 vPos;
    m_pBaseGeom->GetPos(vPos);
    m_pBaseGeom->m_pBaseGeom->ParentGroup()->GetRootPoint(vPos);
    float fElevatorY = vPos[1];
    if (&m_Doors) {
        RefRun run;
        (&m_Doors)->RunInitNxtRef(&run);
        REF rDoor = (&m_Doors)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pDoor = ZGEOM::RefToPtr(rDoor);
            if (pDoor) {
                vset(vPos, 0.0f, 0.0f, 0.0f);
                pDoor->GetRootPoint(vPos);
                if (ZAbs(fElevatorY - vPos[1]) < 40.0f) {
                    zmsg_dooropen _xmit_data;
                    _xmit_data.roperator = 0;
                    pDoor->SendCommand(ZMSG_RequestDoorOpen, &_xmit_data, 0);
                }
            }
            rDoor = (&m_Doors)->RunNxtRef(&run);
        }
    }
}

// 0x002dde64: CElevatorHouse::ClearDoorWay (244 bytes)
void CElevatorHouse::ClearDoorWay() {
    V3 vPos;
    V3 vSize;
    m_pBaseGeom->GetPos(vPos);
    m_pBaseGeom->m_pBaseGeom->ParentGroup()->GetRootPoint(vPos);
    if (&m_Doors) {
        RefRun run;
        (&m_Doors)->RunInitNxtRef(&run);
        REF rDoor = (&m_Doors)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pDoor = ZGEOM::RefToPtr(rDoor);
            if (pDoor) {
                vcopy(vPos, pDoor->m_pBaseGeom->m_vCen);
                vcopy(vSize, pDoor->m_pBaseGeom->m_vSize);
                pDoor->GetRootPoint(vPos);
            }
            rDoor = (&m_Doors)->RunNxtRef(&run);
        }
    }
}

// 0x002ddf58: CElevatorHouse::CloseDoors (164 bytes)
void CElevatorHouse::CloseDoors() {
    ClearDoorWay();
    if (&m_Doors) {
        RefRun run;
        (&m_Doors)->RunInitNxtRef(&run);
        REF rDoor = (&m_Doors)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rDoor) {
                ZGEOM *pDoor = ZGEOM::RefToPtr(rDoor);
                REF rRequester = 0;
                pDoor->SendCommand(ZMSG_RequestDoorClose, &rRequester, 0);
            }
            rDoor = (&m_Doors)->RunNxtRef(&run);
        }
    }
}

// 0x002ddffc: CElevatorHouse::DoorsClosed (272 bytes)
bool CElevatorHouse::DoorsClosed() {
    ZMSG msgDoorStatus = g_pEngineData->RegisterZMsg("DoorStatus", 0, 0, 0);
    int32 lStatus;
    if (m_rMainDoor) {
        m_pBaseGeom->SendCommand(m_rMainDoor, msgDoorStatus, &lStatus);
        if (lStatus != 1) {
            return false;
        }
    } else if (&m_Doors) {
        RefRun run;
        (&m_Doors)->RunInitNxtRef(&run);
        REF rDoor = (&m_Doors)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_pBaseGeom->SendCommand(rDoor, msgDoorStatus, &lStatus);
            if (lStatus != 1) {
                return false;
            }
            rDoor = (&m_Doors)->RunNxtRef(&run);
        }
    }
    return true;
}

// 0x002de10c: CElevatorHouse::DoorsOpen (420 bytes)
bool CElevatorHouse::DoorsOpen() {
    ZMSG msgDoorStatus = g_pEngineData->RegisterZMsg("DoorStatus", 0, 0, 0);
    int32 lStatus;
    if (m_rMainDoor) {
        m_pBaseGeom->SendCommand(m_rMainDoor, msgDoorStatus, &lStatus);
        if (lStatus >= 1 && lStatus <= 3) {
            return false;
        }
    } else {
        V3 vPos;
        m_pBaseGeom->GetPos(vPos);
        m_pBaseGeom->m_pBaseGeom->ParentGroup()->GetRootPoint(vPos);
        float fElevatorY = vPos[1];
        if (&m_Doors) {
            RefRun run;
            (&m_Doors)->RunInitNxtRef(&run);
            REF rDoor = (&m_Doors)->RunNxtRef(&run);
            while (run._RunPtr) {
                ZGEOM *pDoor = ZGEOM::RefToPtr(rDoor);
                if (pDoor) {
                    vset(vPos, 0.0f, 0.0f, 0.0f);
                    pDoor->GetRootPoint(vPos);
                    if (ZAbs(fElevatorY - vPos[1]) < 40.0f) {
                        pDoor->SendCommand(msgDoorStatus, &lStatus, 0);
                        if (lStatus >= 1 && lStatus <= 3) {
                            return false;
                        }
                    }
                }
                rDoor = (&m_Doors)->RunNxtRef(&run);
            }
        }
    }
    return true;
}

// 0x002de2b0: CElevatorHouse::AddSound (164 bytes)
SREF CElevatorHouse::AddSound(uint32 lIdx) {
    if (!g_pSysInterface->m_pSoundDll) {
        return 0;
    }
    if (m_rSoundEmitter) {
        ZGEOM *pEmitter = ZGEOM::RefToPtr(m_rSoundEmitter);
        if (pEmitter) {
            M33 m;
            V3 p;
            pEmitter->GetMatPos(m, p);
            return pEmitter->m_pBaseGeom->ParentGroup()->AddSound3d(m, p, lIdx, 0, 0, 0);
        }
    }
    return 0;
}

// 0x002de354: CElevatorHouse::OnReqMoveTo (236 bytes)
void CElevatorHouse::OnReqMoveTo(ZGEOM *pWhere) {
    if (m_eState != ES_STOPPED) {
        return;
    }
    m_rMoveToLocation = pWhere->GetRef();
    pWhere->GetPos(m_vDestination);
    pWhere->Parent()->GetRootPoint(m_vDestination);
    m_pBaseGeom->Parent()->GetLocalPoint(m_vDestination);
    V3 vPos;
    m_pBaseGeom->GetPos(vPos);
    if (ZAbs(vPos[1] - m_vDestination[1]) < 10.0f) {
        m_eState = ES_ARRIVED;
    } else {
        m_eState = ES_WAITING;
        ActivateFrameUpdate(false);
        NotifyObservers(m_msgElevatorMoving);
    }
}

// 0x002de440: CElevatorHouse::OnReqStop (8 bytes)
void CElevatorHouse::OnReqStop(void *Parm1) {
    m_eState = ES_STOPPED;
}

// 0x002de448: CElevatorHouse::ReqFloorDefFromPos (264 bytes)
REF CElevatorHouse::ReqFloorDefFromPos(float *vTargetPos) {
    REF rResult = 0;
    if (!m_rPanel) {
        return rResult;
    }
    ZGEOM *pGeom = ZGEOM::RefToPtr(m_rPanel);
    if (pGeom) {
        ZEventBase *pEV = pGeom->FindEvent("ElevatorPanel");
        if (!pEV) {
            ZDebugBreak();
        }
        CElevatorPanel *pPanel = static_cast<CElevatorPanel *>(pEV);
        if (&pPanel->m_TargetsTab) {
            RefRun RRun;
            (&pPanel->m_TargetsTab)->RunInitNxtRef(&RRun);
            REF *pRef = (&pPanel->m_TargetsTab)->RunNxtRefPtr(&RRun);
            while (pRef) {
                REF rTarget = pRef[1];
                ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
                if (pTarget) {
                    V3 v0;
                    M33 m0;
                    pTarget->GetRootTM(m0, v0);
                    if (ZAbs(v0[1] - vTargetPos[1]) < 50.0f) {
                        return rTarget;
                    }
                }
                pRef = (&pPanel->m_TargetsTab)->RunNxtRefPtr(&RRun);
            }
        }
    }
    return rResult;
}

// 0x002de550: CElevatorHouse::ElevatorStoppedAtFloor (304 bytes)
void CElevatorHouse::ElevatorStoppedAtFloor(REF rFloor) {
    m_tWaitStart = g_pSysInterface->FrameTime;
    m_fWaitTime = 2.0f;
    if (rFloor) {
        if (m_rPanel && m_eElevatorType == E_NORMAL) {
            sGetActionForFloor Req;
            Req.rFloor = rFloor;
            m_pBaseGeom->SendCommand(m_rPanel, m_msgGetActionForFloor, &Req);
            m_rHiddenPanelAction = Req.rAction;
            if (Req.rAction) {
                static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(Req.rAction))->Hide();
            }
        }
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_CurrentRequest.rRequester);
        bool bIsActor = IsGeomType<ZHM3Actor>(pGeom);
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pGeom);
        if (bIsActor && pActor && rFloor == m_CurrentRequest.rTargetFloor) {
            if (pActor->m_sActorElevatorInfo.eAEState == AE_WAITING_FORELEVATOR) {
                pActor->m_sActorElevatorInfo.eAEState = AE_MOVE_INSIDEELEVATOR;
            } else {
                pActor->m_sActorElevatorInfo.eAEState = AE_MOVE_OUTSIDEELEVATOR;
            }
            m_fWaitTime = 5.0f;
        }
    }
}

// 0x002de680: CElevatorHouse::ActorsEnteringExitingElevator (292 bytes)
bool CElevatorHouse::ActorsEnteringExitingElevator() {
    for (int32 i = 0; i < m_sCells.Count(); i++) {
        if (m_sCells[i].bReserved) {
            return true;
        }
    }
    const ZBaseGeom *pBaseGeom = 0;
    for (pBaseGeom = m_pBaseGeom->m_pBaseGeom; pBaseGeom; m_pBaseGeom->RecurGetNext(&pBaseGeom)) {
        if (!IsGeomType<ZHM3Actor>(pBaseGeom))
            continue;
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pBaseGeom->m_pExtraGeom);
        if (pActor->GetActorState() != ZActor::ACTORSTATE_AWAKE)
            continue;
        if (pActor->m_sActorElevatorInfo.eAEState != AE_MOVE_OUTSIDEELEVATOR)
            continue;
        if (pActor->m_sActorElevatorInfo.bMoving) {
            return true;
        }
    }
    return false;
}

// 0x002de7a4: CElevatorHouse::SetDoorsIgnoreBlockingObject (156 bytes)
void CElevatorHouse::SetDoorsIgnoreBlockingObject() {
    bool bIgnore = false;
    if (&m_Doors) {
        RefRun run;
        (&m_Doors)->RunInitNxtRef(&run);
        REF rDoor = (&m_Doors)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_pBaseGeom->SendCommand(rDoor, m_msgSetIgnoreBlockingProperty, &bIgnore);
            rDoor = (&m_Doors)->RunNxtRef(&run);
        }
    }
}

// 0x002de840: CElevatorHouse::CreateLinkDoors (336 bytes)
void CElevatorHouse::CreateLinkDoors() {
    RefRun RRun;
    REF rDoor;
    if (&m_Doors) {
        (&m_Doors)->RunInitNxtRef(&RRun);
        rDoor = (&m_Doors)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pDoor = ZGEOM::RefToPtr(rDoor);
            if (pDoor && pDoor->m_pBaseGeom->ParentGroup() == m_pBaseGeom) {
                m_rMainDoor = rDoor;
                break;
            }
            rDoor = (&m_Doors)->RunNxtRef(&RRun);
        }
    }
    if (m_rMainDoor) {
        ZMSG msg_LinkDoor = g_pEngineData->RegisterZMsg("SetLinkedDoor", 0, 0, 0);
        if (&m_Doors) {
            RefRun RRun;
            (&m_Doors)->RunInitNxtRef(&RRun);
            rDoor = (&m_Doors)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                if (rDoor != m_rMainDoor) {
                    m_pBaseGeom->SendCommand(rDoor, msg_LinkDoor, reinterpret_cast<void *>(m_rMainDoor));
                }
                rDoor = (&m_Doors)->RunNxtRef(&RRun);
            }
        }
    }
}

ZROUTCLASSINFO ZGEOM_ElevatorButton_ClassInfo("ZGEOM_ElevatorButton", sizeof(CElevatorButton), 0,
    "ElevatorButton", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CElevatorButton> CElevatorButton_Producer("ZGEOM_ElevatorButton", ZGEOM_ElevatorButton_ClassInfo);
ZFactoryProducer<CElevatorButton> CElevatorButton_Producer2("ElevatorButton", ZGEOM_ElevatorButton_ClassInfo);
ZMessageResolver CElevatorButton::m_msgActionMessage("PushButton");
ZMessageResolver CElevatorButton::m_msgRegisterElevator("RegisterElevator");
ZMessageResolver CElevatorButton::m_msgRegisterKeyCardReader("MSG_REGISTERKEYCARDREADER");
ZMessageResolver CElevatorButton::m_msgRequestElevatorInfo("RequestElevatorInfo");

// 0x002de990: CElevatorButton::CElevatorButton (56 bytes)
CElevatorButton::CElevatorButton() {
    m_pDefaultAction = 0;
    m_rKeyCardReader = 0;
}

// 0x002de9c8: CElevatorButton::Init (16 bytes)
void CElevatorButton::Init() {
    m_szOptionString = "AllLevels/Actions/CallElevator";
}

// 0x002de9d8: CElevatorButton::Init2 (8 bytes)
void CElevatorButton::Init2() {}

// 0x002de9e0: CElevatorButton::PostInit2 (92 bytes)
void CElevatorButton::PostInit2() {
    if (m_pDefaultAction) {
        return;
    }
    REF rButton = m_pBaseGeom->GetRef();
    ZGEOM *pGeom = m_pBaseGeom;
    m_pDefaultAction = ZAction::AddAction(pGeom, m_szOptionString, m_szOptionString, AT_ELEVATORBUTTON,
        m_msgActionMessage, rButton, 100, 50);
}

// 0x002dea3c: CElevatorButton::Command (592 bytes)
int32 CElevatorButton::Command(ZMSG Msg, void *pData) {
    uint32 lMsg = Msg;
    if (lMsg == m_msgActionMessage) {
        if (m_rElevatorHouse && ZGEOM::RefToPtr(m_rTarget)) {
            m_pBaseGeom->SendCommand(m_rElevatorHouse, m_dwCallMsg, reinterpret_cast<void *>(m_rTarget));
            if (m_rClickSound) {
                if (!m_rKeyCardReader && g_pSysInterface->m_pSoundDll) {
                    V3 vCen;
                    M33 m;
                    ZBaseGeom *pCenterGeom = m_pBaseGeom->m_pBaseGeom;
                    const float *pCenter = pCenterGeom->m_vCen;
                    float x = pCenterGeom->m_vCen[0];
                    float y = pCenter[1];
                    float z = pCenter[2];
                    vCen[0] = x;
                    vCen[1] = y;
                    vCen[2] = z;
                    vmtmul(vCen, pCenterGeom->m_mMat);
                    ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom;
                    const float *pPos = pBaseGeom->m_vPos;
                    vCen[0] += pBaseGeom->m_vPos[0];
                    vCen[1] += pPos[1];
                    vCen[2] += pPos[2];
                    m_pBaseGeom->GetMat(m);
                    m_pBaseGeom->m_pBaseGeom->ParentGroup()->AddSound3d(m, vCen, m_rClickSound, 0, 0, 0);
                }
            }
        }
    } else if (lMsg == m_msgRegisterElevator) {
        ZGEOM *pGeom = m_pBaseGeom;
        m_rElevatorHouse = reinterpret_cast<REF>(pData);
        pGeom->GetRef();
    } else if (lMsg == m_msgRegisterKeyCardReader) {
        if (m_rKeyCardReader) {
            ZDebugBreak();
        } else {
            m_rKeyCardReader = reinterpret_cast<REF>(pData);
            if (m_pDefaultAction) {
                m_pDefaultAction->Hide();
            }
        }
    } else if (lMsg == m_msgRequestElevatorInfo) {
        if (m_rElevatorHouse) {
            m_pBaseGeom->SendCommand(m_rElevatorHouse, lMsg, pData);
            ZGEOM *pElevator = ZGEOM::RefToPtr(m_rElevatorHouse);
            ZGEOM *pThisTarget = ZGEOM::RefToPtr(m_rTarget);
            V3 v0;
            V3 v1;
            pElevator->GetPos(v0);
            pThisTarget->GetPos(v1);
            sQueryElevatorState *pQuery = static_cast<sQueryElevatorState *>(pData);
            pQuery->bThisLevel = ZAbs(v0[1] - v1[1]) < 30.0f;
            pQuery->rElevatorHouse = m_rElevatorHouse;
        }
    }
    return 0;
}

ZROUTCLASSINFO ZGEOM_ElevatorPanel_ClassInfo("ZGEOM_ElevatorPanel", sizeof(CElevatorPanel), 0,
    "ElevatorPanel", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CElevatorPanel> CElevatorPanel_Producer("ZGEOM_ElevatorPanel", ZGEOM_ElevatorPanel_ClassInfo);
ZFactoryProducer<CElevatorPanel> CElevatorPanel_Producer2("ElevatorPanel", ZGEOM_ElevatorPanel_ClassInfo);
ZMessageResolver CElevatorPanel::m_msgOpenElevatorDoor("OPENELEVATORDOOR");
ZMessageResolver CElevatorPanel::m_msgRegisterPanel("REGISTERPANEL");
ZMessageResolver CElevatorPanel::m_msgGetActionForFloor("GETACTIONFORFLOOR");

// 0x002dec8c: CElevatorPanel::CElevatorPanel (60 bytes)
CElevatorPanel::CElevatorPanel() : m_TargetsTab(8, 2) {}

// 0x002decc8: CElevatorPanel::GetTargets (12 bytes)
void CElevatorPanel::GetTargets(REF &targets) {
    ZDebugBreak();
}

// 0x002decd4: CElevatorPanel::SetTargets (44 bytes)
void CElevatorPanel::SetTargets(const REF &targets) {
    m_pTargetsTemp = static_cast<ZLIST *>(ZGEOM::RefToPtr(targets));
}

// 0x002ded00: CElevatorPanel::Init (8 bytes)
void CElevatorPanel::Init() {}

// 0x002ded08: CElevatorPanel::Init2 (92 bytes)
void CElevatorPanel::Init2() {
    if (m_rElevatorHouse) {
        m_pBaseGeom->SendCommand(m_rElevatorHouse, m_msgRegisterPanel, reinterpret_cast<void *>(m_pBaseGeom->GetRef()));
    }
}

// 0x002ded64: CElevatorPanel::PostInit2 (44 bytes)
void CElevatorPanel::PostInit2() {
    if (m_pTargetsTemp != 0) {
        InitTargets(m_pTargetsTemp);
    }
}

// 0x002ded90: CElevatorPanel::IsActionExist (588 bytes)
bool CElevatorPanel::IsActionExist(ZMSG msg, char *szName) {
    ZGEOM *pGeom = GetBaseGeom();
    if (!pGeom->ChkEvents()) {
        return false;
    }
    if (&pGeom->pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pGeom->pExData->_Events.InitValueRun(RRun);
        REF Ref = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
            if (pAction) {
                if (pAction->EventName() && !striwcmp(pAction->EventName(), "Action") && pAction->GetType() == AT_ELEVATORBUTTON && pAction->GetMessage() == msg && pAction->IsOriginalName(szName)) {
                    return true;
                }
            }
            pGeom->pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
        }
        return false;
    }
    return false;
}

// 0x002defdc: CElevatorPanel::InitTargets (916 bytes)
void CElevatorPanel::InitTargets(ZLIST *pTargets) {
    sQueryElevatorState pQuery;
    pQuery.ElevatorState = ES_NOTINIT;
    m_pBaseGeom->SendCommand(m_rElevatorHouse, g_pEngineData->RegisterZMsg("RequestElevatorInfo", 0, 0, 0), &pQuery);
    if (pQuery.rElevatorDoors && pQuery.rElevatorDoors->Count() != 0 && pQuery.ElevatorType == E_NORMAL) {
        char *s = "AllLevels/Actions/OpenDoor";
        REF *pR = m_TargetsTab.AddSort(reinterpret_cast<REF>(s), -100000.0f, 0);
        pR[0] = 0;
        pR[1] = reinterpret_cast<REF>(s);
    }
    ZMSG msgGetName = g_pEngineData->RegisterZMsg(MSG_GETNAME, 0, 0, 0);
    RefRun RRun;
    if (pTargets->m_pZList) {
        pTargets->m_pZList->RunInitNxtRef(&RRun);
        REF rTarget = pTargets->m_pZList->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            char *szName = 0;
            ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
            if (pTarget) {
                m_pBaseGeom->SendCommand(pTarget, msgGetName, &szName);
                if (szName) {
                    V3 vTargetpos;
                    vsetzero(vTargetpos);
                    pTarget->GetRootPoint(vTargetpos);
                    REF *pR = m_TargetsTab.AddSort(reinterpret_cast<REF>(szName), -vTargetpos[1], 0);
                    pR[0] = rTarget;
                    pR[1] = reinterpret_cast<REF>(szName);
                }
            }
            rTarget = pTargets->m_pZList->RunNxtRef(&RRun);
        }
    }
    if (&m_TargetsTab) {
        RefRun RRun;
        (&m_TargetsTab)->RunInitNxtRef(&RRun);
        REF *pRef = (&m_TargetsTab)->RunNxtRefPtr(&RRun);
        int32 lPriority = 100;
        int32 lActionNr = 0;
        while (pRef) {
            char *szName = reinterpret_cast<char *>(pRef[2]);
            if (strcasecmp(szName, "AllLevels/Actions/OpenDoor") == 0) {
                pRef[2] = m_msgOpenElevatorDoor;
                if (!IsActionExist(pRef[2], szName)) {
                    ZAction::AddAction(m_pBaseGeom, szName, szName, AT_ELEVATORBUTTON, pRef[2],
                        m_pBaseGeom->GetRef(), lPriority, 50);
                }
            } else {
                char szActionName[100];
                g_pSysInterface->BeforeFormat()->SPrintF(szActionName, "ElevatorPanelActivate%03d", lActionNr++);
                pRef[2] = g_pEngineData->RegisterZMsg(szActionName, 0, 0, 0);
                if (!IsActionExist(pRef[2], szName)) {
                    ZAction::AddAction(m_pBaseGeom, szName, szName, AT_ELEVATORBUTTON, pRef[2],
                        m_pBaseGeom->GetRef(), lPriority, 50);
                }
            }
            pRef = (&m_TargetsTab)->RunNxtRefPtr(&RRun);
            lPriority -= 5;
        }
    }
}

// 0x002df370: CElevatorPanel::Command (1232 bytes)
int32 CElevatorPanel::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgGetActionForFloor) {
        sGetActionForFloor *pReq = static_cast<sGetActionForFloor *>(pData);
        pReq->rAction = 0;
        char *szName = 0;
        m_pBaseGeom->SendCommand(pReq->rFloor, g_pEngineData->RegisterZMsg(MSG_GETNAME, 0, 0, 0), &szName);
        if (&GetBaseGeom()->pExData->_Events) {
            ZGeomEventListBuffers::ValueRun valueRun;
            GetBaseGeom()->pExData->_Events.InitValueRun(valueRun);
            REF Ref = GetBaseGeom()->pExData->_Events.GetValueFromValueRun(valueRun);
            while (valueRun.m_bFin != true) {
                ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
                if (pAction) {
                    if (pAction->EventName() && !striwcmp(pAction->EventName(), "Action") && pAction->GetType() == AT_ELEVATORBUTTON && striwcmp(pAction->GetOriginalName(), szName) == 0) {
                        pReq->rAction = Ref;
                        break;
                    }
                }
                GetBaseGeom()->pExData->_Events.NextValueRun(valueRun);
                valueRun.m_bRunRemove = false;
                Ref = GetBaseGeom()->pExData->_Events.GetValueFromValueRun(valueRun);
            }
        }
    } else if (&m_TargetsTab) {
        RefRun RRun;
        (&m_TargetsTab)->RunInitNxtRef(&RRun);
        REF *pRef = (&m_TargetsTab)->RunNxtRefPtr(&RRun);
        while (pRef) {
            if (Msg == pRef[2]) {
                ZGEOM *pElevator = ZGEOM::RefToPtr(m_rElevatorHouse);
                ZGEOM *pTarget;
                if (Msg == m_msgOpenElevatorDoor) {
                    float fDeltaY = 0.0f;
                    pElevator->SendCommand(g_pEngineData->RegisterZMsg("RequestDeltaY", 0, 0, 0), &fDeltaY, 0);
                    if (ZAbs(fDeltaY) > 0.0f) {
                        break;
                    }
                    sFloorDefRequest floorReq;
                    vreset(floorReq.vPos);
                    pElevator->GetRootPoint(floorReq.vPos);
                    pElevator->SendCommand(g_pEngineData->RegisterZMsg("RequestFloorDef", 0, 0, 0), &floorReq, 0);
                    pTarget = ZGEOM::RefToPtr(floorReq.rTarget);
                } else {
                    pTarget = ZGEOM::RefToPtr(pRef[1]);
                }
                if (pElevator && pTarget) {
                    pElevator->SendCommand(m_msgCallElevator, reinterpret_cast<void *>(pTarget->GetRef()), 0);
                    if (m_rClickSound && g_pSysInterface->m_pSoundDll) {
                        V3 vCen;
                        M33 m;
                        v3copy(vCen, GetBaseGeom()->BaseGeom()->Cen());
                        vmtmul(vCen, GetBaseGeom()->BaseGeom()->m_mMat);
                        vadd(vCen, GetBaseGeom()->BaseGeom()->Pos());
                        GetBaseGeom()->GetMat(m);
                        GetBaseGeom()->BaseGeom()->ParentGroup()->AddSound3d(m, vCen, m_rClickSound, 0, 0, 0);
                    }
                }
                break;
            }
            pRef = (&m_TargetsTab)->RunNxtRefPtr(&RRun);
        }
    }
    return 0;
}

// 0x002df840: CElevatorPanel::End (8 bytes)
void CElevatorPanel::End() {}

ZROUTCLASSINFO ZGEOM_ElevatorTarget_ClassInfo("ZGEOM_ElevatorTarget", sizeof(CElevatorTarget), 0,
    "ElevatorTarget", "ZGEOM", 10, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CElevatorTarget> CElevatorTarget_Producer("ZGEOM_ElevatorTarget", ZGEOM_ElevatorTarget_ClassInfo);
ZFactoryProducer<CElevatorTarget> CElevatorTarget_Producer2("ElevatorTarget", ZGEOM_ElevatorTarget_ClassInfo);

// 0x002df848: CElevatorTarget::Init (100 bytes)
void CElevatorTarget::Init() {
    m_msgGetName = g_pEngineData->RegisterZMsg(MSG_GETNAME, 0, 0, 0);
    m_pBaseGeom->Hide(true);
}

// 0x002df8ac: CElevatorTarget::End (8 bytes)
void CElevatorTarget::End() {}

// 0x002df8b4: CElevatorTarget::Command (40 bytes)
int32 CElevatorTarget::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgGetName) {
        *static_cast<const char **>(pData) = m_szName;
    }
    return 0;
}

ZROUTCLASSINFO ZROOM_ElevatorShaft_ClassInfo("ZROOM_ElevatorShaft", sizeof(CElevatorShaft), 0,
    "ElevatorShaft", "ZROOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CElevatorShaft> CElevatorShaft_Producer("ZROOM_ElevatorShaft", ZROOM_ElevatorShaft_ClassInfo);
ZFactoryProducer<CElevatorShaft> CElevatorShaft_Producer2("ElevatorShaft", ZROOM_ElevatorShaft_ClassInfo);
ZMessageResolver CElevatorShaft::m_msgGetElevHouse("GETELEVATORHOUSE");

// 0x002df8dc: CElevatorShaft::Command (36 bytes)
int32 CElevatorShaft::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgGetElevHouse) {
        *static_cast<REF *>(pData) = m_rElevatorHouse;
    }
    return 0;
}

// 0x002df900: __static_initialization_and_destruction_0 (4800 bytes)

// 0x002e0bc0: global constructors keyed to CRequestElevatorManager::CRequestElevatorManager() (28 bytes)

// 0x002e0bdc: global destructors keyed to CRequestElevatorManager::CRequestElevatorManager() (28 bytes)

// 0x0045df94: CElevatorHouse::~CElevatorHouse (96 bytes)
CElevatorHouse::~CElevatorHouse() {}

// 0x0045e064: CElevatorButton::~CElevatorButton (36 bytes)
CElevatorButton::~CElevatorButton() {}

// 0x0045e0c8: CElevatorPanel::~CElevatorPanel (72 bytes)
CElevatorPanel::~CElevatorPanel() {}

// 0x0045e168: CElevatorTarget::~CElevatorTarget (148 bytes)
CElevatorTarget::~CElevatorTarget() {}

// 0x0045e1fc: CElevatorTarget::~CElevatorTarget (164 bytes)

// 0x0045e2a0: CElevatorShaft::~CElevatorShaft (36 bytes)
CElevatorShaft::~CElevatorShaft() {}

// 0x0045e304: CRequestElevatorManager::GetProperties (12 bytes)
const ZPropertyInfo &CRequestElevatorManager::GetProperties() const {
    return Info;
}

// 0x0045e310: CElevatorHouse::GetProperties (12 bytes)
const ZPropertyInfo &CElevatorHouse::GetProperties() const {
    return Info;
}

// 0x0045e31c: CElevatorHouse::GetEventPriority (8 bytes)
EEventPriority CElevatorHouse::GetEventPriority() const {
    return PRIORITY_Elevator;
}

// 0x0045e324: CElevatorButton::GetProperties (12 bytes)
const ZPropertyInfo &CElevatorButton::GetProperties() const {
    return Info;
}

// 0x0045e330: CElevatorPanel::GetProperties (12 bytes)
const ZPropertyInfo &CElevatorPanel::GetProperties() const {
    return Info;
}

// 0x0045e33c: CElevatorTarget::GetProperties (12 bytes)
const ZPropertyInfo &CElevatorTarget::GetProperties() const {
    return Info;
}

// 0x0045e348: CElevatorTarget::GetEventPriority (8 bytes)
EEventPriority CElevatorTarget::GetEventPriority() const {
    return PRIORITY_High;
}

// 0x0045e350: CElevatorShaft::GetProperties (12 bytes)
const ZPropertyInfo &CElevatorShaft::GetProperties() const {
    return Info;
}

// 0x0045e35c: ZFactoryProducer<CElevatorHouse>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CElevatorHouse>::Create(ZROUTCLASSINFO &);

// 0x0045e3b8: ZFactoryProducer<CElevatorButton>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CElevatorButton>::Create(ZROUTCLASSINFO &);

// 0x0045e414: ZFactoryProducer<CElevatorPanel>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CElevatorPanel>::Create(ZROUTCLASSINFO &);

// 0x0045e470: ZFactoryProducer<CElevatorTarget>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<CElevatorTarget>::Create(ZROUTCLASSINFO &);

// 0x0045e4d8: ZFactoryProducer<CElevatorShaft>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<CElevatorShaft>::Create(ZROUTCLASSINFO &);

