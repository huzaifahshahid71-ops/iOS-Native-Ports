#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/checkdistance.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/checkdistanceenter.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/checkdistanceleave.h"

ZROUTCLASSINFO ZGEOM_CheckDistance_ClassInfo("ZGEOM_CheckDistance", sizeof(ZCheckDistance), 0,
    "CheckDistance", "ZGEOM", 0, ZEventBase::ROUTCASE_TimeUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZCheckDistance> ZCheckDistance_Producer("ZGEOM_CheckDistance", ZGEOM_CheckDistance_ClassInfo);
ZFactoryProducer<ZCheckDistance> ZCheckDistance_Producer2("CheckDistance", ZGEOM_CheckDistance_ClassInfo);
ZMessageResolver ZCheckDistance::m_msgActivate("activate");
ZMessageResolver ZCheckDistance::m_msgDeactivate("deactivate");

// 0x002e392c: ZCheckDistance::ZCheckDistance (92 bytes)
ZCheckDistance::ZCheckDistance() : m_TrackedObjects(32, 0) {
    m_fXZDistance = 1.0f;
    m_nInside = 0;
    m_bActive = true;
}

// 0x002e3988: ZCheckDistance::CopyData (164 bytes)
void ZCheckDistance::CopyData(ZEventBase *pSource) {
    ZCheckDistance *pSourceDistance = static_cast<ZCheckDistance *>(pSource);
    for (int i = 0; i < pSourceDistance->m_TrackedObjects.Count(); i++) {
        m_TrackedObjects.Add(pSourceDistance->m_TrackedObjects[i]);
    }
    float fXZDistance = pSourceDistance->m_fXZDistance;
    float fYDistance = pSourceDistance->m_fYDistance;
    bool bActive = pSourceDistance->m_bActive;
    int32 nInside = pSourceDistance->m_nInside;
    m_fXZDistance = fXZDistance;
    m_fYDistance = fYDistance;
    m_bActive = bActive;
    m_nInside = nInside;
}

// 0x002e3a2c: ZCheckDistance::Init (8 bytes)
void ZCheckDistance::Init() {}

// 0x002e3a34: ZCheckDistance::PostLoad (28 bytes)
// The check has no post-load work of its own; the event base restores the
// serialized state. The explicit qualification matches the direct call to
// ZEventBase::PostLoad at 0x0017481c rather than a virtual dispatch.
bool ZCheckDistance::PostLoad(ISerializerStream &stream) {
    return ZEventBase::PostLoad(stream);
}

// 0x002e3a50: ZCheckDistance::TimeUpdate (468 bytes)
void ZCheckDistance::TimeUpdate() {
    enum { MSG_CheckDistanceEnter = 0x837,
        MSG_CheckDistanceLeave = 0x838 };
    if (!m_bActive) {
        return;
    }
    REF rObject = GetBaseGeom()->GetRef();
    if (&m_TrackedObjects) {
        RefRun RRun;
        (&m_TrackedObjects)->RunInitNxtRef(&RRun);
        rObject = (&m_TrackedObjects)->RunNxtRef(&RRun);
        int32 nIndex = 0;
        while (RRun._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rObject);
            if (pGeom) {
                V3 TrackPos;
                pGeom->GetCen(TrackPos);
                pGeom->GetRootPoint(TrackPos);
                GetBaseGeom()->GetLocalPoint(TrackPos);
                if (ZAbs(TrackPos[1]) < m_fYDistance && ZSqrt(TrackPos[0] * TrackPos[0] + TrackPos[2] * TrackPos[2]) < m_fXZDistance) {
                    if (!GetBit(nIndex, m_nInside)) {
                        SetBit(nIndex, m_nInside);
                        zmsg_checkdistanceenter _xmit_data;
                        _xmit_data.robject = rObject;
                        GetBaseGeom()->SendCommand(MSG_CheckDistanceEnter, &_xmit_data, 0);
                    }
                } else {
                    if (GetBit(nIndex, m_nInside)) {
                        ZeroBit(nIndex, m_nInside);
                        zmsg_checkdistanceleave _xmit_data;
                        _xmit_data.robject = rObject;
                        GetBaseGeom()->SendCommand(MSG_CheckDistanceLeave, &_xmit_data, 0);
                    }
                }
            }
            nIndex++;
            rObject = (&m_TrackedObjects)->RunNxtRef(&RRun);
        }
    }
}

// 0x002e3c24: ZCheckDistance::Command (120 bytes)
int32 ZCheckDistance::Command(ZMSG Msg, void *pData) {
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

// 0x002e3c9c: ZCheckDistance::ZeroBit (28 bytes)
void ZCheckDistance::ZeroBit(int32 nBitIdx, int32 &BitField) {
    BitField &= ~(1 << nBitIdx);
}

// 0x002e3cb8: ZCheckDistance::SetBit (24 bytes)
void ZCheckDistance::SetBit(int32 nBitIdx, int32 &BitField) {
    BitField |= 1 << nBitIdx;
}

// 0x002e3cd0: ZCheckDistance::GetBit (24 bytes)
bool ZCheckDistance::GetBit(int32 nBitIdx, int32 &BitField) {
    int32 mask = 1 << nBitIdx;
    return (BitField & mask) != 0;
}

// 0x002e3ce8: __static_initialization_and_destruction_0 (776 bytes)

// 0x002e3ff0: global constructors keyed to ZGEOM_CheckDistance_ClassInfo (28 bytes)

// 0x002e400c: global destructors keyed to ZGEOM_CheckDistance_ClassInfo (28 bytes)

// 0x0045e784: ZCheckDistance::~ZCheckDistance (72 bytes)
ZCheckDistance::~ZCheckDistance() {}

// 0x0045e824: ZCheckDistance::GetProperties (12 bytes)
const ZPropertyInfo &ZCheckDistance::GetProperties() const {
    return Info;
}

// 0x0045e830: ZFactoryProducer<ZCheckDistance>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZCheckDistance>::Create(ZROUTCLASSINFO &);

