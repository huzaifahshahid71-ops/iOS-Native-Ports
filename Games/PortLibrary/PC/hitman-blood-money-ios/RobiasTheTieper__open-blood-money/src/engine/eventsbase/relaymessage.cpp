#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/relaymessage.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zgroup.h"

ZROUTCLASSINFO ZGEOM_RelayMessage_ClassInfo("ZGEOM_RelayMessage", sizeof(ZRelayMessage), 0, "RelayMessage", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZRelayMessage> ZRelayMessage_Producer("ZGEOM_RelayMessage",
    ZGEOM_RelayMessage_ClassInfo);
ZFactoryProducer<ZRelayMessage> ZRelayMessage_Producer2("RelayMessage",
    ZGEOM_RelayMessage_ClassInfo);
ZROUTCLASSINFO ZGEOM_RelayMessageList_ClassInfo("ZGEOM_RelayMessageList", sizeof(ZRelayMessageList), 0, "RelayMessageList", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZRelayMessageList> ZRelayMessageList_Producer("ZGEOM_RelayMessageList",
    ZGEOM_RelayMessageList_ClassInfo);
ZFactoryProducer<ZRelayMessageList> ZRelayMessageList_Producer2("RelayMessageList",
    ZGEOM_RelayMessageList_ClassInfo);

// 0x001e4d50: ZRelayMessage::Init (8 bytes)
void ZRelayMessage::Init() {}

// 0x001e4d58: ZRelayMessage::CopyData (28 bytes)
void ZRelayMessage::CopyData(ZEventBase *pSource) {
    m_msgIn = static_cast<ZRelayMessage *>(pSource)->m_msgIn;
    m_msgOut = static_cast<ZRelayMessage *>(pSource)->m_msgOut;
    m_rReceiver = static_cast<ZRelayMessage *>(pSource)->m_rReceiver;
}

// 0x001e4d74: ZRelayMessage::Command (340 bytes)
int32 ZRelayMessage::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgIn) {
        ZGEOM *pReceiver = ZGEOM::RefToPtr(m_rReceiver);
        if (pReceiver && m_bSendRecursive && IsGeomType<ZGROUP>(pReceiver)) {
            pReceiver->SendCommandRecursive(m_msgOut, pData, 0);
        } else {
            m_pBaseGeom->SendCommand(m_rReceiver, m_msgOut, pData);
        }
    } else if (!m_msgIn && !m_msgOut) {
        ZGEOM *pReceiver = ZGEOM::RefToPtr(m_rReceiver);
        if (pReceiver && m_bSendRecursive && IsGeomType<ZGROUP>(pReceiver)) {
            pReceiver->SendCommandRecursive(Msg, pData, 0);
        } else {
            m_pBaseGeom->SendCommand(m_rReceiver, Msg, pData);
        }
    }
    return 0;
}

// 0x001e4ec8: ZRelayMessageList::ZRelayMessageList (60 bytes)
ZRelayMessageList::ZRelayMessageList() : m_Receivers(8, 0) {}

// 0x001e4f04: ZRelayMessageList::~ZRelayMessageList (72 bytes)
ZRelayMessageList::~ZRelayMessageList() {}

// 0x001e4f4c: ZRelayMessageList::~ZRelayMessageList (88 bytes)

// 0x001e4fa4: ZRelayMessageList::CopyData (164 bytes)
void ZRelayMessageList::CopyData(ZEventBase *pSource) {
    ZRelayMessageList *pOther = static_cast<ZRelayMessageList *>(pSource);
    m_msgIn = pOther->m_msgIn;
    m_msgOut = pOther->m_msgOut;
    if (&pOther->m_Receivers) {
        RefRun run;
        (&pOther->m_Receivers)->RunInitNxtRef(&run);
        REF rReceiver = (&pOther->m_Receivers)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_Receivers.Add(rReceiver);
            rReceiver = (&pOther->m_Receivers)->RunNxtRef(&run);
        }
    }
    m_fTimeDelay = pOther->m_fTimeDelay;
    m_fActivationTime = pOther->m_fActivationTime;
}

// 0x001e5048: ZRelayMessageList::Init (8 bytes)
void ZRelayMessageList::Init() {}

// 0x001e5050: ZRelayMessageList::Command (116 bytes)
int32 ZRelayMessageList::Command(ZMSG Msg, void *pData) {
    if (m_msgIn == Msg) {
        if (m_fTimeDelay != 0.0f) {
            m_fActivationTime = g_pSysInterface->FrameTime;
            ActivateFrameUpdate(false);
        } else {
            RelayMessage(pData);
        }
    }
    return 0;
}

// 0x001e50c4: ZRelayMessageList::FrameUpdate (108 bytes)
void ZRelayMessageList::FrameUpdate() {
    if (!(g_pSysInterface->FrameTime < m_fActivationTime + m_fTimeDelay)) {
        RelayMessage(0);
        DeactivateFrameUpdate();
    }
}

// 0x001e5130: ZRelayMessageList::RelayMessage (148 bytes)
void ZRelayMessageList::RelayMessage(void *pData) {
    if (&m_Receivers) {
        RefRun run;
        (&m_Receivers)->RunInitNxtRef(&run);
        REF rReceiver = (&m_Receivers)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_pBaseGeom->SendCommand(rReceiver, m_msgOut, pData);
            rReceiver = (&m_Receivers)->RunNxtRef(&run);
        }
    }
}

// 0x0044837c: ZRelayMessage::~ZRelayMessage (36 bytes)
ZRelayMessage::~ZRelayMessage() {}

// 0x004483a0: ZRelayMessage::~ZRelayMessage (64 bytes)

// 0x004483e0: ZRelayMessage::GetProperties (12 bytes)
const ZPropertyInfo &ZRelayMessage::GetProperties() const {
    return Info;
}

// 0x004483ec: ZRelayMessageList::GetProperties (12 bytes)
const ZPropertyInfo &ZRelayMessageList::GetProperties() const {
    return Info;
}

// 0x004483f8: ZFactoryProducer<ZRelayMessage>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZRelayMessage>::Create(ZROUTCLASSINFO &);

// 0x0044845c: ZFactoryProducer<ZRelayMessageList>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZRelayMessageList>::Create(ZROUTCLASSINFO &);

