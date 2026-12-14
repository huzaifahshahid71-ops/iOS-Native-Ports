#include "engine/system/sysinterface.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/firealarm.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/characters/actorcommunication.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/eventsbase/action.h"
#include "engine/zstdlib/zstring.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZGEOM_FireAlarm_ClassInfo("ZGEOM_FireAlarm", sizeof(ZFireAlarm), 0,
    "FireAlarm", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZFireAlarm> ZFireAlarm_Producer("ZGEOM_FireAlarm", ZGEOM_FireAlarm_ClassInfo);
ZFactoryProducer<ZFireAlarm> ZFireAlarm_Producer2("FireAlarm", ZGEOM_FireAlarm_ClassInfo);
ZMessageResolver ZFireAlarm::s_msgActivate("Activate");
ZMessageResolver ZFireAlarm::s_msgActivateForGood("ActivateForGood");
ZMessageResolver ZFireAlarm::s_msgActivateSound("ActivateSound");
ZMessageResolver ZFireAlarm::s_msgDeactivateSound("DeactivateSound");

// 0x002f4474: ZFireAlarm::ZFireAlarm (120 bytes)
ZFireAlarm::ZFireAlarm() {
    m_pSwitches = new REFTAB(4, 0);
    m_pBells = new REFTAB(4, 0);
}

// 0x002f44ec: ZFireAlarm::~ZFireAlarm (120 bytes)
ZFireAlarm::~ZFireAlarm() {
    delete m_pSwitches;
    delete m_pBells;
}

// 0x002f45ec: ZFireAlarm::Init (8 bytes)
void ZFireAlarm::Init() {}

// 0x002f45f4: ZFireAlarm::Init2 (48 bytes)
void ZFireAlarm::Init2() {
    FindSwitches();
    FindBells();
    Deactivate();
}

// 0x002f4624: ZFireAlarm::FindSwitches (452 bytes)
void ZFireAlarm::FindSwitches() {
    ZGROUP *pParentGroup = m_pBaseGeom->Parent();
    while (IsGeomType<ZEditorGroup>(pParentGroup)) {
        pParentGroup = pParentGroup->m_pBaseGeom->ParentGroup();
    }
    const ZBaseGeom *pBaseGeom = pParentGroup->m_pBaseGeom;
    if (!pBaseGeom) {
        return;
    }
    while (pBaseGeom) {
        if (!IsGeomType<ZGROUP>(pBaseGeom)) {
            if (strcasecmp(m_pBaseGeom->Name(), BaseGeomName(pBaseGeom)) != 0) {
                ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
                if (stristr(BaseGeomName(pGeom->m_pBaseGeom), "Al03_UtilitiesBox_C")) {
                    ZAction *pAction = static_cast<ZAction *>(pGeom->FindEvent("Action"));
                    if (pAction) {
                        REF rReciever = m_pBaseGeom->GetRef();
                        pAction->m_rReceiver = rReciever;
                        m_pSwitches->Add(pGeom->GetRef());
                    }
                }
            }
        }
        pParentGroup->RecurGetNext(&pBaseGeom);
    }
}

// 0x002f47e8: ZFireAlarm::FindBells (444 bytes)
void ZFireAlarm::FindBells() {
    ZGROUP *pParentGroup = m_pBaseGeom->Parent();
    while (IsGeomType<ZEditorGroup>(pParentGroup)) {
        pParentGroup = pParentGroup->m_pBaseGeom->ParentGroup();
    }
    const ZBaseGeom *pBaseGeom = pParentGroup->m_pBaseGeom;
    if (!pBaseGeom) {
        return;
    }
    while (pBaseGeom) {
        if (!IsGeomType<ZGROUP>(pBaseGeom)) {
            if (strcasecmp(m_pBaseGeom->Name(), BaseGeomName(pBaseGeom)) != 0) {
                ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
                if (stristr(BaseGeomName(pGeom->m_pBaseGeom), "AlarmSound")) {
                    if (IsGeomType<ZSNDOBJ>(pGeom)) {
                        m_pBells->Add(pGeom->GetRef());
                    }
                }
            }
        }
        pParentGroup->RecurGetNext(&pBaseGeom);
    }
}

// 0x002f49a4: ZFireAlarm::FrameUpdate (80 bytes)
void ZFireAlarm::FrameUpdate() {
    m_fTimeOutCounter += g_pSysInterface->DeltaFrameTime;
    if (m_iTime != 0 && static_cast<float>(m_iTime) <= m_fTimeOutCounter) {
        Deactivate();
    }
}

// 0x002f49f4: ZFireAlarm::End (8 bytes)
void ZFireAlarm::End() {}

// 0x002f49fc: ZFireAlarm::Command (68 bytes)
int32 ZFireAlarm::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgActivate) {
        Activate();
    } else if (Msg == s_msgActivateForGood) {
        m_iTime = 0;
        Activate();
    }
    return 0;
}

// 0x002f4a40: ZFireAlarm::Activate (292 bytes)
void ZFireAlarm::Activate() {
    m_fTimeOutCounter = 0.0f;
    ActivateFrameUpdate(false);
    zmsg_firealarm message;
    message.rpanicarea = m_rPanicArea;
    message.bstate = 1;
    ZActorCommunication::SendEventToActorsInBox(m_rAlarmArea, ZMSG_FireAlarm, &message);
    GetHM3GameData()->GetLevelControl()->Command(ZMSG_FireAlarm, 0);
    ZMSG msgActionHide = g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0);
    if (m_pSwitches) {
        RefRun RRun;
        m_pSwitches->RunInitNxtRef(&RRun);
        REF rSwitch = m_pSwitches->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pSwitchGeom = ZGEOM::RefToPtr(rSwitch);
            if (pSwitchGeom) {
                pSwitchGeom->SendCommand(msgActionHide, 0, 0);
            }
            rSwitch = m_pSwitches->RunNxtRef(&RRun);
        }
    }
    StartStopBellSounds(true);
}

// 0x002f4b64: ZFireAlarm::StartStopBellSounds (744 bytes)
void ZFireAlarm::StartStopBellSounds(bool start) {
    if (!m_pBells) {
        return;
    }
    RefRun RRun;
    m_pBells->RunInitNxtRef(&RRun);
    REF rBell = m_pBells->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pBellGeom = ZGEOM::RefToPtr(rBell);
        if (pBellGeom) {
            if (IsGeomType<ZSNDOBJ>(pBellGeom) && pBellGeom->ChkEvents()) {
                if (&pBellGeom->pExData->_Events) {
                    ZGeomEventListBuffers::ValueRun vRun;
                    pBellGeom->pExData->_Events.InitValueRun(vRun);
                    REF Ref = pBellGeom->pExData->_Events.GetValueFromValueRun(vRun);
                    while (vRun.m_bFin != true) {
                        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                        if (pEvent) {
                            if (start) {
                                if (!(pEvent->m_lRoutCases & ZEventBase::ROUTCASE_FrameUpdate)) {
                                    pEvent->ActivateFrameUpdate(false);
                                }
                                pBellGeom->SendCommand(static_cast<ZMSG>(s_msgActivateSound), 0, 0);
                            } else {
                                pBellGeom->SendCommand(static_cast<ZMSG>(s_msgDeactivateSound), 0, 0);
                                if (pEvent->m_lRoutCases & ZEventBase::ROUTCASE_FrameUpdate) {
                                    pEvent->DeactivateFrameUpdate();
                                }
                            }
                        }
                        pBellGeom->pExData->_Events.NextValueRun(vRun);
                        vRun.m_bRunRemove = false;
                        Ref = pBellGeom->pExData->_Events.GetValueFromValueRun(vRun);
                    }
                }
            }
        }
        rBell = m_pBells->RunNxtRef(&RRun);
    }
}

// 0x002f4e4c: ZFireAlarm::Deactivate (248 bytes)
void ZFireAlarm::Deactivate() {
    DeactivateFrameUpdate();
    zmsg_firealarm message;
    message.rpanicarea = m_rPanicArea;
    message.bstate = 0;
    ZActorCommunication::SendEventToActorsInBox(m_rAlarmArea, ZMSG_FireAlarm, &message);
    ZMSG msgActionShow = g_pEngineData->RegisterZMsg("ActionShow", 0, 0, 0);
    if (m_pSwitches) {
        RefRun RRun;
        m_pSwitches->RunInitNxtRef(&RRun);
        REF rSwitch = m_pSwitches->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pSwitchGeom = ZGEOM::RefToPtr(rSwitch);
            if (pSwitchGeom) {
                pSwitchGeom->SendCommand(msgActionShow, 0, 0);
            }
            rSwitch = m_pSwitches->RunNxtRef(&RRun);
        }
    }
    StartStopBellSounds(false);
}

// 0x002f4f44: __static_initialization_and_destruction_0 (936 bytes)

// 0x002f52ec: global constructors keyed to ZGEOM_FireAlarm_ClassInfo (28 bytes)

// 0x002f5308: global destructors keyed to ZGEOM_FireAlarm_ClassInfo (28 bytes)

// 0x0045f600: ZFireAlarm::GetProperties (12 bytes)
const ZPropertyInfo &ZFireAlarm::GetProperties() const {
    return Info;
}

// 0x0045f60c: ZFactoryProducer<ZFireAlarm>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZFireAlarm>::Create(ZROUTCLASSINFO &);

