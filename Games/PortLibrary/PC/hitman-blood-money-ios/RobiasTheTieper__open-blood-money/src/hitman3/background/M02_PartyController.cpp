#include "engine/zstdlib/zarray.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/M02_PartyController.h"
#include "engine/geomsbase/zgeom.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

struct SPartyLapdance {
    REF rPos;
    REF rGirl;
};

ZROUTCLASSINFO ZGEOM_M02_PartyController_ClassInfo("ZGEOM_M02_PartyController", sizeof(ZM02_PartyController), 0,
    "M02_PartyController", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZM02_PartyController> ZM02_PartyController_Producer(
    "ZGEOM_M02_PartyController", ZGEOM_M02_PartyController_ClassInfo);
ZFactoryProducer<ZM02_PartyController> ZM02_PartyController_Producer2(
    "M02_PartyController", ZGEOM_M02_PartyController_ClassInfo);

// 0x002fab4c: ZM02_PartyController::ZM02_PartyController (384 bytes)
ZM02_PartyController::ZM02_PartyController()
    : m_rtPartyGirls(2, 0),
      m_rtSmokePoses(2, 0),
      m_rtSlapPoses(2, 0),
      m_rtGuests(2, 0),
      m_rtGuestsAtParty(2, 0),
      m_rtChairs(2, 0),
      m_rtToilets(2, 0),
      m_rtIdleStandPoses(2, 0),
      m_rtVIPGuests(2, 0),
      m_rtVIPGuestsAtParty(2, 0),
      m_rtVIPChairs(2, 0),
      m_rtVIPToilets(2, 0),
      m_rtIdleVIPStandPoses(2, 0),
      m_rtLapdancePoses(2, 0) {
    m_fTimer_Needs = 0.5f;
    m_fTimer_Distance = 1.0f;
    m_fTimer_Control = 0.5f;
    m_fTimer_RemoveDead = 3.0f;
    m_fTimer_Init = 1.0f;
}

// 0x002faccc: ZM02_PartyController::Init (4236 bytes)
void ZM02_PartyController::Init() {
    SPartyEntity pe;
    pe.pActionPartner = 0;
    pe.fNeed_Drink = 0.0f;
    pe.fNeed_Smoke = 0.0f;
    pe.fNeed_Piss = 0.0f;
    pe.fNeed_Horny = 0.0f;
    pe.fNeed_Talk = 0.0f;
    pe.fNeed_Agression = 0.0f;
    pe.iNum_DrinksToConsume = 3;
    if (&m_rtPartyGirls) {
        RefRun RRun;
        (&m_rtPartyGirls)->RunInitNxtRef(&RRun);
        for (pe.rMyRef = (&m_rtPartyGirls)->RunNxtRef(&RRun); RRun._RunPtr; pe.rMyRef = (&m_rtPartyGirls)->RunNxtRef(&RRun)) {
            pe.eEntity = eParty_Girl;
            pe.eAction = eParty_WAITFORCOMMAND;
            m_PartyEntities.Add(pe);
        }
    }
    if (&m_rtGuests) {
        RefRun RRun;
        (&m_rtGuests)->RunInitNxtRef(&RRun);
        for (pe.rMyRef = (&m_rtGuests)->RunNxtRef(&RRun); RRun._RunPtr; pe.rMyRef = (&m_rtGuests)->RunNxtRef(&RRun)) {
            pe.eEntity = eParty_Guest;
            pe.eAction = ePreParty_Wait;
            m_PartyEntities.Add(pe);
        }
    }
    if (&m_rtVIPGuests) {
        RefRun RRun;
        (&m_rtVIPGuests)->RunInitNxtRef(&RRun);
        for (pe.rMyRef = (&m_rtVIPGuests)->RunNxtRef(&RRun); RRun._RunPtr; pe.rMyRef = (&m_rtVIPGuests)->RunNxtRef(&RRun)) {
            pe.eEntity = eParty_VIPGuest;
            pe.eAction = ePreParty_Wait;
            m_PartyEntities.Add(pe);
        }
    }
    if (&m_rtGuestsAtParty) {
        RefRun RRun;
        (&m_rtGuestsAtParty)->RunInitNxtRef(&RRun);
        for (pe.rMyRef = (&m_rtGuestsAtParty)->RunNxtRef(&RRun); RRun._RunPtr; pe.rMyRef = (&m_rtGuestsAtParty)->RunNxtRef(&RRun)) {
            pe.eEntity = eParty_Guest;
            pe.eAction = eParty_WAITFORCOMMAND;
            m_PartyEntities.Add(pe);
        }
    }
    if (&m_rtVIPGuestsAtParty) {
        RefRun RRun;
        (&m_rtVIPGuestsAtParty)->RunInitNxtRef(&RRun);
        for (pe.rMyRef = (&m_rtVIPGuestsAtParty)->RunNxtRef(&RRun); RRun._RunPtr; pe.rMyRef = (&m_rtVIPGuestsAtParty)->RunNxtRef(&RRun)) {
            pe.eEntity = eParty_VIPGuest;
            pe.eAction = eParty_WAITFORCOMMAND;
            m_PartyEntities.Add(pe);
        }
    }
    SPartyWaypoint pw;
    if (&m_rtVIPChairs) {
        RefRun RRun;
        (&m_rtVIPChairs)->RunInitNxtRef(&RRun);
        for (pw.rMyRef = (&m_rtVIPChairs)->RunNxtRef(&RRun); RRun._RunPtr; pw.rMyRef = (&m_rtVIPChairs)->RunNxtRef(&RRun)) {
            pw.eWPType = eParty_Idle_VIPSit;
            m_PartyWaypoints.Add(pw);
        }
    }
    if (&m_rtVIPToilets) {
        RefRun RRun;
        (&m_rtVIPToilets)->RunInitNxtRef(&RRun);
        for (pw.rMyRef = (&m_rtVIPToilets)->RunNxtRef(&RRun); RRun._RunPtr; pw.rMyRef = (&m_rtVIPToilets)->RunNxtRef(&RRun)) {
            pw.eWPType = eParty_VIPToilet;
            m_PartyWaypoints.Add(pw);
        }
    }
    if (&m_rtIdleVIPStandPoses) {
        RefRun RRun;
        (&m_rtIdleVIPStandPoses)->RunInitNxtRef(&RRun);
        for (pw.rMyRef = (&m_rtIdleVIPStandPoses)->RunNxtRef(&RRun); RRun._RunPtr; pw.rMyRef = (&m_rtIdleVIPStandPoses)->RunNxtRef(&RRun)) {
            pw.eWPType = eParty_Idle_VIPStand;
            m_PartyWaypoints.Add(pw);
        }
    }
    if (&m_rtSmokePoses) {
        RefRun RRun;
        (&m_rtSmokePoses)->RunInitNxtRef(&RRun);
        for (pw.rMyRef = (&m_rtSmokePoses)->RunNxtRef(&RRun); RRun._RunPtr; pw.rMyRef = (&m_rtSmokePoses)->RunNxtRef(&RRun)) {
            pw.eWPType = eParty_Idle_Smoke;
            m_PartyWaypoints.Add(pw);
        }
    }
    if (&m_rtChairs) {
        RefRun RRun;
        (&m_rtChairs)->RunInitNxtRef(&RRun);
        for (pw.rMyRef = (&m_rtChairs)->RunNxtRef(&RRun); RRun._RunPtr; pw.rMyRef = (&m_rtChairs)->RunNxtRef(&RRun)) {
            pw.eWPType = eParty_Idle_Sit;
            m_PartyWaypoints.Add(pw);
        }
    }
    if (&m_rtToilets) {
        RefRun RRun;
        (&m_rtToilets)->RunInitNxtRef(&RRun);
        for (pw.rMyRef = (&m_rtToilets)->RunNxtRef(&RRun); RRun._RunPtr; pw.rMyRef = (&m_rtToilets)->RunNxtRef(&RRun)) {
            pw.eWPType = eParty_Toilet;
            m_PartyWaypoints.Add(pw);
        }
    }
    if (&m_rtIdleStandPoses) {
        RefRun RRun;
        (&m_rtIdleStandPoses)->RunInitNxtRef(&RRun);
        for (pw.rMyRef = (&m_rtIdleStandPoses)->RunNxtRef(&RRun); RRun._RunPtr; pw.rMyRef = (&m_rtIdleStandPoses)->RunNxtRef(&RRun)) {
            pw.eWPType = eParty_Idle_Stand;
            m_PartyWaypoints.Add(pw);
        }
    }
    if (&m_rtLapdancePoses) {
        RefRun RRun;
        (&m_rtLapdancePoses)->RunInitNxtRef(&RRun);
        for (pw.rMyRef = (&m_rtLapdancePoses)->RunNxtRef(&RRun); RRun._RunPtr; pw.rMyRef = (&m_rtLapdancePoses)->RunNxtRef(&RRun)) {
            pw.eWPType = eParty_Lapdance;
            m_PartyWaypoints.Add(pw);
        }
    }
    if (&m_rtSlapPoses) {
        RefRun RRun;
        (&m_rtSlapPoses)->RunInitNxtRef(&RRun);
        for (pw.rMyRef = (&m_rtSlapPoses)->RunNxtRef(&RRun); RRun._RunPtr; pw.rMyRef = (&m_rtSlapPoses)->RunNxtRef(&RRun)) {
            pw.eWPType = eParty_Idle_SlapGirl;
            m_PartyWaypoints.Add(pw);
        }
    }
    pw.rMyRef = m_rBarPos;
    pw.eWPType = eParty_Drink;
    m_PartyWaypoints.Add(pw);
    pw.rMyRef = m_rPierDrinkPos;
    pw.eWPType = ePreParty_Drink;
    m_PartyWaypoints.Add(pw);
    pw.rMyRef = m_rElevatorPos_1;
    pw.eWPType = eMoveToParty;
    m_PartyWaypoints.Add(pw);
    pw.rMyRef = m_rElevatorPos_2;
    pw.eWPType = eParty_WAITFORCOMMAND;
    m_PartyWaypoints.Add(pw);
}

// 0x002fbd58: ZM02_PartyController::PostLoad (664 bytes)
bool ZM02_PartyController::PostLoad(ISerializerStream &stream) {
    bool bResult = ZEventBase::PostLoad(stream);
    msg_evM02_PartyController_Init = g_pEngineData->RegisterZMsg("evM02_PartyController_Init", 0, 0, 0);
    msg_evM02_WalkToParty = g_pEngineData->RegisterZMsg("evM02_WalkToParty", 0, 0, 0);
    msg_evM02_PartyDrink = g_pEngineData->RegisterZMsg("evM02_PartyDrink", 0, 0, 0);
    msg_evM02_Party_IdleStand = g_pEngineData->RegisterZMsg("evM02_Party_IdleStand", 0, 0, 0);
    msg_evM02_Party_IdleSit = g_pEngineData->RegisterZMsg("evM02_Party_IdleSit", 0, 0, 0);
    msg_evM02_Party_IdleSmoke = g_pEngineData->RegisterZMsg("evM02_Party_IdleSmoke", 0, 0, 0);
    msg_evM02_Party_Toilet = g_pEngineData->RegisterZMsg("evM02_Party_Toilet", 0, 0, 0);
    msg_evM02_Party_Lapdance = g_pEngineData->RegisterZMsg("evM02_Party_Lapdance", 0, 0, 0);
    msg_evM02_Party_Talk = g_pEngineData->RegisterZMsg("evM02_Party_Talk", 0, 0, 0);
    msg_evM02_Party_TalkIdle = g_pEngineData->RegisterZMsg("evM02_Party_TalkIdle", 0, 0, 0);
    msg_evM02_Party_TalkToHitman = g_pEngineData->RegisterZMsg("evM02_Party_TalkToHitman", 0, 0, 0);
    msg_evM02_Party_SlapGirl = g_pEngineData->RegisterZMsg("evM02_Party_SlapGirl", 0, 0, 0);
    msg_evM02_Party_Fight = g_pEngineData->RegisterZMsg("evM02_Party_Fight", 0, 0, 0);
    msg_evM02_Party_ChangeToDrunken = g_pEngineData->RegisterZMsg("evM02_Party_ChangeToDrunken", 0, 0, 0);
    msg_evM02_ActionFinished = g_pEngineData->RegisterZMsg("evM02_ActionFinished", 0, 0, 0);
    return bResult;
}

// 0x002fbff0: ZM02_PartyController::UpdateEntityNeeds (316 bytes)
void ZM02_PartyController::UpdateEntityNeeds() {
    for (uint32 i = 0; i < m_PartyEntities.Count(); i++) {
        SPartyEntity *pEntity = &m_PartyEntities.Get(i);
        bool bGuest = pEntity->eEntity == eParty_Guest || pEntity->eEntity == eParty_VIPGuest;
        bool bGirl = pEntity->eEntity == eParty_Girl;
        pEntity->fNeed_Drink += bGirl ? 0.005f : 0.008f;
        pEntity->fNeed_Smoke += 0.003f;
        if (bGuest) {
            pEntity->fNeed_Talk += 0.05f;
            pEntity->fNeed_Piss += 0.001f;
            pEntity->fNeed_Horny += 0.0005f;
            pEntity->fNeed_Agression += 0.0005f;
        }
    }
}

// 0x002fc12c: ZM02_PartyController::GetEntityByRef (240 bytes)
SPartyEntity *ZM02_PartyController::GetEntityByRef(REF rActor) {
    for (uint32 i = 0; i < m_PartyEntities.Count(); i++) {
        if (m_PartyEntities.Get(i).rMyRef == rActor) {
            return &m_PartyEntities.Get(i);
        }
    }
    return 0;
}

// 0x002fc21c: ZM02_PartyController::GetWaypointByRef (240 bytes)
SPartyWaypoint *ZM02_PartyController::GetWaypointByRef(REF rWaypoint) {
    for (uint32 i = 0; i < m_PartyWaypoints.Count(); i++) {
        if (m_PartyWaypoints.Get(i).rMyRef == rWaypoint) {
            return &m_PartyWaypoints.Get(i);
        }
    }
    return 0;
}

// 0x002fc30c: ZM02_PartyController::GetWaypointByUser (240 bytes)
SPartyWaypoint *ZM02_PartyController::GetWaypointByUser(SPartyEntity *pEntity) {
    for (uint32 i = 0; i < m_PartyWaypoints.Count(); i++) {
        if (m_PartyWaypoints.Get(i).pUsedBy == pEntity) {
            return &m_PartyWaypoints.Get(i);
        }
    }
    return 0;
}

// 0x002fc3fc: ZM02_PartyController::GetEntityByAction (252 bytes)
SPartyEntity *ZM02_PartyController::GetEntityByAction(int bfActionTypes) {
    if (!bfActionTypes) {
        return 0;
    }
    for (uint32 i = 0; i < m_PartyEntities.Count(); i++) {
        if (m_PartyEntities.Get(i).eAction & bfActionTypes) {
            return &m_PartyEntities.Get(i);
        }
    }
    return 0;
}

// 0x002fc4f8: ZM02_PartyController::IsGuestOnPier (32 bytes)
bool ZM02_PartyController::IsGuestOnPier(SPartyEntity *pEntity) {
    if (pEntity) {
        return (pEntity->eAction & (ePreParty_Wait | ePreParty_Drink)) != 0;
    }
    return false;
}

// 0x002fc518: ZM02_PartyController::GetCustomWaypoint (1592 bytes)
SPartyWaypoint *ZM02_PartyController::GetCustomWaypoint(int bfWPTypes, SPartyEntity *pClosest, int bfEntityType, bool bScramble) {
    V3 vActorPos;
    float fMinDist = 19771216.0f;
    int iMinIdx = -1;
    ZArray<int> aIndices;
    if (pClosest) {
        bScramble = false;
    }
    if (bScramble) {
        ZArray<int> aValues;
        for (int i = 0; i < m_PartyWaypoints.Count(); i++) {
            aValues.Add(i);
        }
        for (int i = 0; i < m_PartyWaypoints.Count(); i++) {
            uint32 iPick = g_pSysInterface->Rand(0, 0) % aValues.Count();
            aIndices.Add(aValues.Get(iPick));
            aValues.RemoveByIdx(iPick);
        }
    } else {
        for (int i = 0; i < m_PartyWaypoints.Count(); i++) {
            aIndices.Add(i);
        }
    }
    if (pClosest) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(pClosest->rMyRef);
        if (pGeom && IsGeomType<ZHM3Actor>(pGeom)) {
            static_cast<ZHM3Actor *>(pGeom)->GetVisionPos(vActorPos);
        } else {
            pClosest = 0;
        }
    }
    bool bFree = bfEntityType == 0;
    for (int i = 0; i < m_PartyWaypoints.Count(); i++) {
        SPartyWaypoint *pWaypoint = &m_PartyWaypoints.Get(aIndices.Get(i));
        if (!(pWaypoint->eWPType & bfWPTypes)) {
            continue;
        }
        if ((pWaypoint->pUsedBy == 0) != bFree) {
            continue;
        }
        if (!bFree && !(pWaypoint->pUsedBy && (pWaypoint->pUsedBy->eEntity & bfEntityType) && (pWaypoint->eWPType & pWaypoint->pUsedBy->eAction))) {
            continue;
        }
        if (!pClosest) {
            return pWaypoint;
        }
        ZGEOM *pGeom = ZGEOM::RefToPtr(pWaypoint->rMyRef);
        if (pGeom) {
            V3 v0;
            vreset(v0);
            pGeom->GetRootPoint(v0);
            float fDist = vdist(vActorPos, v0);
            if (fDist < fMinDist) {
                fMinDist = fDist;
                iMinIdx = aIndices.Get(i);
            }
        }
    }
    if (iMinIdx != -1) {
        return &m_PartyWaypoints.Get(iMinIdx);
    }
    return 0;
}

// 0x002fcb50: ZM02_PartyController::GetEntityNeed (700 bytes)
EPartyNeed ZM02_PartyController::GetEntityNeed(SPartyEntity *pEntity, bool bCheckAvailable) {
    if (pEntity) {
        int PissFlag = eParty_Toilet;
        bool bOnThePier;
        int DrinkFlag;
        switch (pEntity->eEntity) {
        case eParty_Girl:
            if (pEntity->fNeed_Drink >= 1.0f) {
                if (!bCheckAvailable || GetCustomWaypoint(eParty_Drink, 0, 0, false)) {
                    return eNeed_Drink;
                }
            }
            if (pEntity->fNeed_Smoke >= 1.0f) {
                if (!bCheckAvailable || GetCustomWaypoint(eParty_Idle_Smoke, 0, 0, false)) {
                    return eNeed_Smoke;
                }
            }
            if (pEntity->fNeed_Talk >= 1.0f) {
                return eNeed_Talk;
            }
            return eNeed_Idle;
        case eParty_Guest:
            break;
        case eParty_VIPGuest:
            PissFlag = eParty_Toilet | eParty_VIPToilet;
            break;
        default:
            return eNeed_Idle;
        }
        bOnThePier = IsGuestOnPier(pEntity);
        DrinkFlag = bOnThePier ? ePreParty_Drink : eParty_Drink;
        if (pEntity->fNeed_Drink >= 1.0f) {
            if (!bCheckAvailable || GetCustomWaypoint(DrinkFlag, 0, 0, false)) {
                return eNeed_Drink;
            }
        }
        if (pEntity->fNeed_Piss >= 1.0f && !bOnThePier) {
            if (!bCheckAvailable || GetCustomWaypoint(PissFlag, 0, 0, false)) {
                return eNeed_Piss;
            }
        }
        if (pEntity->fNeed_Smoke >= 1.0f && !bOnThePier) {
            if (!bCheckAvailable || GetCustomWaypoint(eParty_Idle_Smoke, 0, 0, false)) {
                return eNeed_Smoke;
            }
        }
        if (pEntity->fNeed_Horny >= 1.0f && !bOnThePier) {
            return eNeed_Sex;
        }
        if (pEntity->fNeed_Talk >= 1.0f && !bOnThePier) {
            return eNeed_Talk;
        }
        if (pEntity->fNeed_Agression >= 1.0f && !bOnThePier) {
            return eNeed_Fight;
        }
        if (!bOnThePier) {
            return eNeed_Idle;
        }
        if (bCheckAvailable && !GetCustomWaypoint(eMoveToParty, 0, 0, false)) {
            return eNeed_Nothing;
        }
        return eNeed_WalkToParty;
    }
    return eNeed_Idle;
}

// 0x002fce0c: ZM02_PartyController::CheckEntityDistances (8 bytes)
void ZM02_PartyController::CheckEntityDistances() {}

// 0x002fce14: ZM02_PartyController::ControlGuests (1516 bytes)
void ZM02_PartyController::ControlGuests() {
    REF r;
    SPartyEntity *pe = GetEntityByAction(eParty_WAITFORCOMMAND | ePreParty_Wait);
    if (!pe || !pe->rMyRef) {
        return;
    }
    SPartyWaypoint *pw = 0;
    EPartyNeed need = GetEntityNeed(pe, true);
    if (need == eNeed_Nothing) {
        pe = GetEntityByAction(eParty_WAITFORCOMMAND);
        need = pe ? GetEntityNeed(pe, true) : eNeed_Nothing;
    }
    if (!pe) {
        return;
    }
    m_fTimer_Control = 0.0f;
    switch (need) {
    case eNeed_Nothing:
        break;
    case eNeed_WalkToParty: {
        pw = GetWaypointByRef(m_rElevatorPos_1);
        LockWaypointForEntity(pw, pe);
        zmsg_evm02_walktoparty message;
        message.rElevatorPier = m_rElevatorPos_1;
        message.rElevatorUpstairs = m_rElevatorPos_2;
        m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_WalkToParty, &message);
        break;
    }
    case eNeed_Drink: {
        zmsg_evm02_partydrink message;
        message.bOnPier = IsGuestOnPier(pe);
        if (message.bOnPier) {
            pw = GetCustomWaypoint(ePreParty_Drink, pe, 0, true);
            message.rGlass = m_rPierDrinkGlass;
        } else {
            pw = GetCustomWaypoint(eParty_Drink, pe, 0, true);
            message.rBartender = m_rBartender;
        }
        LockWaypointForEntity(pw, pe);
        message.rDrinkPos = pw->rMyRef;
        m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_PartyDrink, &message);
        break;
    }
    case eNeed_Piss:
        switch (pe->eEntity) {
        case eParty_Guest:
            pw = GetCustomWaypoint(eParty_Toilet, pe, 0, true);
            break;
        case eParty_VIPGuest:
            pw = GetCustomWaypoint(eParty_Toilet | eParty_VIPToilet, pe, 0, true);
            break;
        }
        LockWaypointForEntity(pw, pe);
        r = pw->rMyRef;
        m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_Party_Toilet, &r);
        break;
    case eNeed_Smoke:
        pw = GetCustomWaypoint(eParty_Idle_Smoke, pe, 0, true);
        LockWaypointForEntity(pw, pe);
        r = pw->rMyRef;
        m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_Party_IdleSmoke, &r);
        break;
    case eNeed_Sex:
        if (pe->eEntity == eParty_Guest || pe->eEntity == eParty_VIPGuest) {
            pw = GetCustomWaypoint(eParty_Idle_SlapGirl, 0, eParty_Girl, true);
            if (g_pSysInterface->FRand(0, 0) < 0.3f && pw) {
                SPartyEntity *peGirl = pw->pUsedBy;
                r = peGirl->rMyRef;
                LockWaypointForEntityCouple(pw, pe, peGirl);
                m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_Party_SlapGirl, &r);
                m_pBaseGeom->SendCommand(peGirl->rMyRef, msg_evM02_Party_SlapGirl, &r);
            } else {
                int flags = eParty_Idle_Stand | eParty_Idle_Smoke | eParty_Idle_SlapGirl;
                if (pe->eEntity == eParty_VIPGuest) {
                    flags |= eParty_Idle_VIPStand;
                }
                SPartyWaypoint *pwGirl = GetCustomWaypoint(flags, pe, eParty_Girl, true);
                pw = GetCustomWaypoint(eParty_Lapdance, 0, 0, true);
                if (pwGirl && pwGirl->pUsedBy && pw) {
                    SPartyLapdance sld;
                    sld.rPos = pw->rMyRef;
                    sld.rGirl = pwGirl->pUsedBy->rMyRef;
                    LockWaypointForEntityCouple(pw, pe, pwGirl->pUsedBy);
                    m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_Party_Lapdance, &sld);
                    m_pBaseGeom->SendCommand(pwGirl->pUsedBy->rMyRef, msg_evM02_Party_Lapdance, &sld);
                } else {
                    pe->fNeed_Horny -= 0.5f;
                    pw = GetCustomWaypoint(pe->eEntity == eParty_VIPGuest ? eParty_Idle_Stand | eParty_Idle_VIPStand : eParty_Idle_Stand, pe, 0, false);
                    REF r = pw ? pw->rMyRef : 0;
                    LockWaypointForEntity(pw, pe);
                    pe->fNeed_Talk = 0.0f;
                    m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_Party_TalkIdle, &r);
                }
            }
        }
        break;
    case eNeed_Talk: {
        int flags = eParty_Idle_Stand;
        if (pe->eEntity == eParty_VIPGuest) {
            flags |= eParty_Idle_VIPStand;
        }
        pw = GetCustomWaypoint(flags, pe, eParty_Guest | eParty_VIPGuest | eParty_Girl, false);
        zmsg_evm02_party_talk message;
        if (pw) {
            SPartyEntity *pePartner = pw->pUsedBy;
            REF rPartner = pePartner->rMyRef;
            message.rPartner = rPartner;
            message.bFemalePartner = (pePartner->eEntity & eParty_Girl) != 0;
            LockWaypointForEntityCouple(pw, pe, pePartner);
            SetEntityCommand(pe, eParty_Talk);
            SetEntityCommand(pePartner, eParty_Talk);
            m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_Party_Talk, &message);
            message.rPartner = 0;
            m_pBaseGeom->SendCommand(rPartner, msg_evM02_Party_Talk, &message);
        } else {
            pw = GetCustomWaypoint(pe->eEntity == eParty_VIPGuest ? eParty_Idle_Stand | eParty_Idle_VIPStand : eParty_Idle_Stand, pe, 0, false);
            REF r = pw ? pw->rMyRef : 0;
            LockWaypointForEntity(pw, pe);
            pe->fNeed_Talk = 0.0f;
            m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_Party_TalkIdle, &r);
        }
        break;
    }
    case eNeed_Idle: {
        bool bGirl = pe->eEntity == eParty_Girl;
        bool bVIP = pe->eEntity == eParty_VIPGuest;
        if (bGirl) {
            pw = GetCustomWaypoint(eParty_Idle_Stand | eParty_Idle_VIPStand | eParty_Idle_Sit | eParty_Idle_VIPSit | eParty_Idle_SlapGirl, 0, 0, true);
        } else {
            pw = GetCustomWaypoint(bVIP ? eParty_Idle_Stand | eParty_Idle_VIPStand | eParty_Idle_Sit | eParty_Idle_VIPSit : eParty_Idle_Stand | eParty_Idle_Sit, 0, 0, true);
        }
        if (!pw) {
            break;
        }
        LockWaypointForEntity(pw, pe);
        r = pw->rMyRef;
        if (pw->eWPType & (eParty_Idle_Sit | eParty_Idle_VIPSit)) {
            m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_Party_IdleSit, &r);
        } else {
            m_pBaseGeom->SendCommand(pe->rMyRef, msg_evM02_Party_IdleStand, &r);
        }
        break;
    }
    }
}

// 0x002fd400: ZM02_PartyController::SetEntityCommand (16 bytes)
void ZM02_PartyController::SetEntityCommand(SPartyEntity *pEntity, EPartyAction eAction) {
    if (pEntity) {
        pEntity->eAction = eAction;
    }
}

// 0x002fd410: ZM02_PartyController::LockWaypointForEntity (72 bytes)
void ZM02_PartyController::LockWaypointForEntity(SPartyWaypoint *pWaypoint, SPartyEntity *pEntity) {
    if (pWaypoint && pEntity) {
        SetEntityCommand(pEntity, pWaypoint->eWPType);
        pWaypoint->pUsedBy = pEntity;
    }
}

// 0x002fd458: ZM02_PartyController::LockWaypointForEntityCouple (128 bytes)
void ZM02_PartyController::LockWaypointForEntityCouple(SPartyWaypoint *pWaypoint, SPartyEntity *pEntityMaster, SPartyEntity *pEntityPartner) {
    if (pWaypoint && pEntityMaster && pEntityPartner) {
        SetEntityCommand(pEntityMaster, pWaypoint->eWPType);
        SetEntityCommand(pEntityPartner, pWaypoint->eWPType);
        pWaypoint->pUsedBy = pEntityMaster;
        pEntityMaster->pActionPartner = pEntityPartner;
        pEntityPartner->pActionPartner = pEntityMaster;
    }
}

// 0x002fd4d8: ZM02_PartyController::UnlockWaypoint (16 bytes)
void ZM02_PartyController::UnlockWaypoint(SPartyWaypoint *pWaypoint) {
    if (pWaypoint) {
        pWaypoint->pUsedBy = 0;
    }
}

// 0x002fd4e8: ZM02_PartyController::UnlockCurrentEntityWaypoint (92 bytes)
void ZM02_PartyController::UnlockCurrentEntityWaypoint(SPartyEntity *pEntity) {
    if (pEntity) {
        SPartyEntity *pPartner = pEntity->pActionPartner;
        if (pPartner) {
            pPartner->pActionPartner = 0;
            pEntity->pActionPartner = 0;
        }
        SPartyWaypoint *pWaypoint = GetWaypointByUser(pEntity);
        if (pWaypoint) {
            UnlockWaypoint(pWaypoint);
        }
    }
}

// 0x002fd544: ZM02_PartyController::EntityCommandFinished (452 bytes)
void ZM02_PartyController::EntityCommandFinished(SPartyEntity *pEntity) {
    if (!pEntity) {
        return;
    }
    if (!pEntity->rMyRef) {
        return;
    }
    UnlockCurrentEntityWaypoint(pEntity);
    switch (pEntity->eAction) {
    case ePreParty_Drink:
    case eParty_Drink:
        pEntity->fNeed_Drink = 0.0f;
        pEntity->fNeed_Horny += 0.6f;
        pEntity->fNeed_Piss += 0.1f;
        if (pEntity->iNum_DrinksToConsume > 0) {
            pEntity->iNum_DrinksToConsume--;
            if (pEntity->iNum_DrinksToConsume == 0) {
                m_pBaseGeom->SendCommand(pEntity->rMyRef, msg_evM02_Party_ChangeToDrunken, 0);
            }
        }
        break;
    case eParty_Idle_Smoke:
        pEntity->fNeed_Smoke = 0.0f;
        break;
    case eParty_Idle_SlapGirl:
    case eParty_Lapdance: {
        float fHorny = 0.0f;
        if (pEntity->iNum_DrinksToConsume == 0) {
            fHorny = 0.5f;
        }
        pEntity->fNeed_Horny = fHorny;
        pEntity->fNeed_Agression -= 0.5f;
        break;
    }
    case eParty_Toilet:
    case eParty_VIPToilet:
        pEntity->fNeed_Piss = 0.0f;
        pEntity->fNeed_Drink += 0.1f;
        break;
    case eParty_Talk:
        pEntity->fNeed_Talk = 0.0f;
        break;
    case eParty_Fight:
        pEntity->fNeed_Agression = 0.0f;
        break;
    }
    if (IsGuestOnPier(pEntity)) {
        SetEntityCommand(pEntity, ePreParty_Wait);
    } else {
        SetEntityCommand(pEntity, eParty_WAITFORCOMMAND);
    }
}

// 0x002fd708: ZM02_PartyController::IsEntityDead (152 bytes)
bool ZM02_PartyController::IsEntityDead(SPartyEntity *pEntity) {
    if (!pEntity) {
        return false;
    }
    if (!pEntity->rMyRef) {
        return false;
    }
    bool bDead = false;
    ZGEOM *pGeom = ZGEOM::RefToPtr(pEntity->rMyRef);
    if (!pGeom || !IsGeomType<ZHM3Actor>(pGeom) || static_cast<ZHM3Actor *>(pGeom)->IsDead()) {
        bDead = true;
    }
    return bDead;
}

// 0x002fd7a0: ZM02_PartyController::RemoveDeadEntities (640 bytes)
void ZM02_PartyController::RemoveDeadEntities() {
    int i = 0;
    for (; i < m_PartyWaypoints.Count(); i++) {
        if (IsEntityDead(m_PartyWaypoints.Get(i).pUsedBy)) {
            m_PartyWaypoints.Get(i).pUsedBy = 0;
        }
    }
    for (i = 0; i < m_PartyEntities.Count(); i++) {
        if (IsEntityDead(&m_PartyEntities.Get(i))) {
            EntityCommandFinished(m_PartyEntities.Get(i).pActionPartner);
            m_PartyEntities.Get(i).rMyRef = 0;
            m_PartyEntities.Get(i).pActionPartner = 0;
        }
    }
}

// 0x002fda20: ZM02_PartyController::FrameUpdate (580 bytes)
void ZM02_PartyController::FrameUpdate() {
    if (m_fTimer_Init > 0.0f) {
        m_fTimer_Init -= g_pSysInterface->DeltaFrameTime;
        if (m_fTimer_Init > 0.0f) {
            return;
        }
        m_fTimer_Init = 0.0f;
        for (uint32 i = 0; i < m_PartyEntities.Count(); i++) {
            zmsg_evm02_partycontroller_init message;
            message.bVip = m_PartyEntities.Get(i).eEntity == eParty_VIPGuest;
            message.rThis = m_pBaseGeom->GetRef();
            ZGEOM *pGeom = m_pBaseGeom;
            pGeom->SendCommand(m_PartyEntities.Get(i).rMyRef, msg_evM02_PartyController_Init, &message);
        }
    }
    m_fTimer_Needs -= g_pSysInterface->DeltaFrameTime;
    if (m_fTimer_Needs <= 0.0f) {
        m_fTimer_Needs = 0.5f;
        UpdateEntityNeeds();
    }
    m_fTimer_Distance -= g_pSysInterface->DeltaFrameTime;
    if (m_fTimer_Distance <= 0.0f) {
        m_fTimer_Distance = 1.0f;
        CheckEntityDistances();
    }
    m_fTimer_Control -= g_pSysInterface->DeltaFrameTime;
    if (m_fTimer_Control <= 0.0f) {
        m_fTimer_Control = 0.5f;
        ControlGuests();
    }
    m_fTimer_RemoveDead -= g_pSysInterface->DeltaFrameTime;
    if (m_fTimer_RemoveDead <= 0.0f) {
        m_fTimer_RemoveDead = 3.0f;
        RemoveDeadEntities();
    }
}

// 0x002fdc64: ZM02_PartyController::Command (76 bytes)
int32 ZM02_PartyController::Command(ZMSG Msg, void *pData) {
    if (Msg == msg_evM02_ActionFinished) {
        SPartyEntity *pEntity = GetEntityByRef(*static_cast<REF *>(pData));
        if (pEntity) {
            EntityCommandFinished(pEntity);
        }
    }
    return 0;
}

// 0x002fdcb0: ZM02_PartyController::CopyData (24 bytes)
void ZM02_PartyController::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(uint32));
}

// 0x002fdcc8: ZM02_PartyController::LoadSave (720 bytes)
void ZM02_PartyController::LoadSave(ISerializerStream &stream, const bool isSaving) {
    int id;
    for (int i = 0; i < m_PartyEntities.Count(); i++) {
        m_PartyEntities.Get(i).iID = i;
    }
    for (int i = 0; i < m_PartyEntities.Count(); i++) {
        SPartyEntity *pEntity = &m_PartyEntities.Get(i);
        if (pEntity->pActionPartner == 0) {
            id = -1;
        } else {
            id = pEntity->pActionPartner->iID;
        }
        stream.Exchange("pActionPartner", id);
        if (id < 0) {
            pEntity->pActionPartner = 0;
        } else {
            pEntity->pActionPartner = &m_PartyEntities.Get(id);
        }
    }
    for (int i = 0; i < m_PartyWaypoints.Count(); i++) {
        SPartyWaypoint *pWaypoint = &m_PartyWaypoints.Get(i);
        if (pWaypoint->pUsedBy == 0) {
            id = -1;
        } else {
            id = pWaypoint->pUsedBy->iID;
        }
        stream.Exchange("pUsedBy", id);
        if (id < 0) {
            pWaypoint->pUsedBy = 0;
        } else {
            pWaypoint->pUsedBy = &m_PartyEntities.Get(id);
        }
    }
}

// 0x002fdf98: __static_initialization_and_destruction_0 (616 bytes)

// 0x002fe200: global constructors keyed to ZGEOM_M02_PartyController_ClassInfo (28 bytes)

// 0x002fe21c: global destructors keyed to ZGEOM_M02_PartyController_ClassInfo (28 bytes)

// 0x0045fedc: ZM02_PartyController::~ZM02_PartyController (256 bytes)
ZM02_PartyController::~ZM02_PartyController() {}

// 0x004601d4: ZM02_PartyController::GetProperties (12 bytes)
const ZPropertyInfo &ZM02_PartyController::GetProperties() const {
    return Info;
}

// 0x004601e0: ZM02_PartyController::Init2 (8 bytes)
void ZM02_PartyController::Init2() {}

// 0x004601e8: ZM02_PartyController::End (8 bytes)
void ZM02_PartyController::End() {}

// 0x004601f0: ZArray<int>::~ZArray (60 bytes)
template ZArray<int>::~ZArray();

// 0x0046022c: ZArray<int>::~ZArray (56 bytes)

// 0x00460264: ZBlockArrayBase2<int>::~ZBlockArrayBase2 (56 bytes)
template ZBlockArrayBase2<int>::~ZBlockArrayBase2();

// 0x0046029c: ZBlockArrayBase2<int>::~ZBlockArrayBase2 (60 bytes)

// 0x004602d8: ZBlockArrayBase2<int>::Construct (8 bytes)
template void ZBlockArrayBase2<int>::Construct(void *) const;

// 0x004602e0: ZBlockArrayBase2<int>::Destruct (8 bytes)
template void ZBlockArrayBase2<int>::Destruct(void *) const;

// 0x004602e8: ZBlockArrayBase2<int>::Copy (24 bytes)
template void ZBlockArrayBase2<int>::Copy(void *, const void *) const;

// 0x004603a0: ZFactoryProducer<ZM02_PartyController>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZM02_PartyController>::Create(ZROUTCLASSINFO &);

