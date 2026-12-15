#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/checkinsidemulti.h"
#include "engine/geomsbase/zgeom.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/checkinsideenter.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/checkinsideleave.h"

ZROUTCLASSINFO ZGEOM_CheckInsideMulti_ClassInfo("ZGEOM_CheckInsideMulti", sizeof(HM3CheckInsideMulti), 0,
    "CheckInsideMulti", "ZGEOM", 0, ZEventBase::ROUTCASE_TimeUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<HM3CheckInsideMulti> HM3CheckInsideMulti_Producer(
    "ZGEOM_CheckInsideMulti", ZGEOM_CheckInsideMulti_ClassInfo);
ZFactoryProducer<HM3CheckInsideMulti> HM3CheckInsideMulti_Producer2(
    "CheckInsideMulti", ZGEOM_CheckInsideMulti_ClassInfo);
ZMessageResolver HM3CheckInsideMulti::m_msgActivate("activate");
ZMessageResolver HM3CheckInsideMulti::m_msgDeactivate("deactivate");

// 0x002e3194: HM3CheckInsideMulti::HM3CheckInsideMulti (76 bytes)
HM3CheckInsideMulti::HM3CheckInsideMulti() : m_ActorList(32, 0) {
    m_nInside = 0;
    m_bActive = true;
}

// 0x002e31e0: HM3CheckInsideMulti::CopyData (172 bytes)
void HM3CheckInsideMulti::CopyData(ZEventBase *pSource) {
    HM3CheckInsideMulti *pSourceObject = static_cast<HM3CheckInsideMulti *>(pSource);
    for (int i = 0; i < pSourceObject->m_ActorList.Count(); i++) {
        m_ActorList.Add(pSourceObject->m_ActorList[i]);
    }
    ZMSG l_m_msgEnter = pSourceObject->m_msgEnter;
    ZMSG l_m_msgLeave = pSourceObject->m_msgLeave;
    bool l_m_bHide = pSourceObject->m_bHide;
    bool l_m_bActive = pSourceObject->m_bActive;
    int32 l_m_nInside = pSourceObject->m_nInside;
    m_msgEnter = l_m_msgEnter;
    m_msgLeave = l_m_msgLeave;
    m_bHide = l_m_bHide;
    m_bActive = l_m_bActive;
    m_nInside = l_m_nInside;
}

// 0x002e328c: HM3CheckInsideMulti::Init (8 bytes)
void HM3CheckInsideMulti::Init() {}

// 0x002e3294: HM3CheckInsideMulti::PostLoad (28 bytes)
// The check has no post-load work of its own; the event base restores the
// serialized state. The explicit qualification matches the direct call to
// ZEventBase::PostLoad at 0x0017481c rather than a virtual dispatch.
bool HM3CheckInsideMulti::PostLoad(ISerializerStream &stream) {
    return ZEventBase::PostLoad(stream);
}

// 0x002e32b0: HM3CheckInsideMulti::TimeUpdate (632 bytes)
void HM3CheckInsideMulti::TimeUpdate() {
    if (!m_bActive) {
        return;
    }
#if defined(OPENBLOOD_TARGET_PS2)
    REF message = GetBaseGeom()->GetRef();
#else
    // A configured enter/leave message can carry both the trigger and actor.
    // Keep the last transition's actor for the single notification to self.
    zmsg_checkinsideenter message = { GetBaseGeom()->GetRef(), 0 };
#endif
    ZMSG msgToSelf = 0;
    if (&m_ActorList) {
        RefRun RRun;
        (&m_ActorList)->RunInitNxtRef(&RRun);
        REF rActor = (&m_ActorList)->RunNxtRef(&RRun);
        int32 nIndex = 0;
        while (RRun._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rActor);
            if (pGeom) {
                V3 TrackPos;
                pGeom->GetCen(TrackPos);
                pGeom->GetRootPoint(TrackPos);
                GetBaseGeom()->GetLocalPoint(TrackPos);
                if (GetBaseGeom()->CheckPointInside(TrackPos, -10.0f)) {
                    if (!GetBit(nIndex, m_nInside)) {
                        SetBit(nIndex, m_nInside);
#if !defined(OPENBLOOD_TARGET_PS2)
                        message.ractor = rActor;
#endif
                        if (m_bSendToTrackObjs) {
                            GetBaseGeom()->SendCommand(pGeom, m_msgEnter, &message);
                        }
                        msgToSelf = m_msgEnter;
                        if (m_rReceiver) {
#if defined(OPENBLOOD_TARGET_PS2)
                            SendCheckInsideEnter(ZGEOM::RefToPtr(m_rReceiver), message, pGeom->GetRef());
#else
                            SendCheckInsideEnter(ZGEOM::RefToPtr(m_rReceiver), message.rsender, pGeom->GetRef());
#endif
                        }
                    }
                } else {
                    if (GetBit(nIndex, m_nInside)) {
                        ZeroBit(nIndex, m_nInside);
#if !defined(OPENBLOOD_TARGET_PS2)
                        message.ractor = rActor;
#endif
                        if (m_bSendToTrackObjs) {
                            GetBaseGeom()->SendCommand(pGeom, m_msgLeave, &message);
                        }
                        msgToSelf = m_msgLeave;
                        if (m_rReceiver) {
#if defined(OPENBLOOD_TARGET_PS2)
                            SendCheckInsideLeave(ZGEOM::RefToPtr(m_rReceiver), message, pGeom->GetRef());
#else
                            SendCheckInsideLeave(ZGEOM::RefToPtr(m_rReceiver), message.rsender, pGeom->GetRef());
#endif
                        }
                    }
                }
            }
            nIndex++;
            rActor = (&m_ActorList)->RunNxtRef(&RRun);
        }
    }
    if (msgToSelf) {
        GetBaseGeom()->SendCommand(GetBaseGeom(), msgToSelf, &message);
    }
}

// 0x002e3528: HM3CheckInsideMulti::Command (120 bytes)
int32 HM3CheckInsideMulti::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgActivate) {
        m_bActive = true;
        TimeUpdate();
    }
    if (Msg == m_msgDeactivate) {
        TimeUpdate();
        m_bActive = false;
    }
    return 0;
}

// 0x002e35a0: HM3CheckInsideMulti::ZeroBit (28 bytes)
void HM3CheckInsideMulti::ZeroBit(int32 nBitIdx, int32 &BitField) {
    BitField &= ~(1 << nBitIdx);
}

// 0x002e35bc: HM3CheckInsideMulti::SetBit (24 bytes)
void HM3CheckInsideMulti::SetBit(int32 nBitIdx, int32 &BitField) {
    BitField |= 1 << nBitIdx;
}

// 0x002e35d4: HM3CheckInsideMulti::GetBit (24 bytes)
bool HM3CheckInsideMulti::GetBit(int32 nBitIdx, int32 &BitField) {
    int32 mask = 1 << nBitIdx;
    return (BitField & mask) != 0;
}

// 0x002e35ec: __static_initialization_and_destruction_0 (776 bytes)

// 0x002e38f4: global constructors keyed to ZGEOM_CheckInsideMulti_ClassInfo (28 bytes)

// 0x002e3910: global destructors keyed to ZGEOM_CheckInsideMulti_ClassInfo (28 bytes)

// 0x0045e67c: HM3CheckInsideMulti::~HM3CheckInsideMulti (72 bytes)
HM3CheckInsideMulti::~HM3CheckInsideMulti() {}

// 0x0045e71c: HM3CheckInsideMulti::GetProperties (12 bytes)
const ZPropertyInfo &HM3CheckInsideMulti::GetProperties() const {
    return Info;
}

// 0x0045e728: ZFactoryProducer<HM3CheckInsideMulti>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<HM3CheckInsideMulti>::Create(ZROUTCLASSINFO &);

