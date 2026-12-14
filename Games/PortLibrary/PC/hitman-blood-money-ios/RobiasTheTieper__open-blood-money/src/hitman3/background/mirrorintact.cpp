#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/mirrorintact.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZGEOM_MirrorIntact_ClassInfo("ZGEOM_MirrorIntact", sizeof(ZMirrorIntact), 0,
    "MirrorIntact", "ZGEOM", 0, ZEventBase::ROUTCASE_TimeUpdate, 0);
ZFactoryProducer<ZMirrorIntact> ZMirrorIntact_Producer("ZGEOM_MirrorIntact", ZGEOM_MirrorIntact_ClassInfo);
ZFactoryProducer<ZMirrorIntact> ZMirrorIntact_Producer2("MirrorIntact", ZGEOM_MirrorIntact_ClassInfo);

// 0x002f3e0c: ZMirrorIntact::ZMirrorIntact (56 bytes)
ZMirrorIntact::ZMirrorIntact() {
    m_bMirrorBroken = false;
    m_bHaveShotActivate = false;
}

// 0x002f3e44: ZMirrorIntact::Init2 (216 bytes)
void ZMirrorIntact::Init2() {
    if (m_rMirror) {
        ZGEOM *mirror = ZGEOM::RefToPtr(m_rMirror);
        if (mirror) {
            if (IsGeomType<ZGROUP>(mirror)) {
                ZBaseGeom *child = static_cast<ZGROUP *>(mirror)->m_pGroupFirst;
                for (; child; child = child->Next()) {
                    if (child->m_pExtraGeom->FindEvent("ShotActivate")) {
                        m_bHaveShotActivate = true;
                        break;
                    }
                }
            } else if (mirror->FindEvent("ShotActivate")) {
                m_bHaveShotActivate = true;
            }
        }
    }
}

// 0x002f3f1c: ZMirrorIntact::SendMessage (324 bytes)
void ZMirrorIntact::SendMessage(ZMSG Msg) {
    bool sendMessage = false;
    if (Msg == ZMSG_EnterMirror) {
        if (m_rMirror && m_bHaveShotActivate) {
            if (!m_bMirrorBroken) {
                ZGEOM *mirror = ZGEOM::RefToPtr(m_rMirror);
                if (mirror) {
                    if (IsGeomType<ZGROUP>(mirror)) {
                        ZBaseGeom *child = static_cast<ZGROUP *>(mirror)->m_pGroupFirst;
                        for (; child; child = child->Next()) {
                            if (child->m_pExtraGeom->FindEvent("ShotActivate")) {
                                sendMessage = true;
                                break;
                            }
                        }
                        if (!sendMessage) {
                            m_bMirrorBroken = true;
                        }
                    } else if (!mirror->FindEvent("ShotActivate")) {
                        m_bMirrorBroken = true;
                    } else {
                        sendMessage = true;
                    }
                } else {
                    m_bMirrorBroken = true;
                }
            }
        } else {
            sendMessage = true;
        }
    } else {
        sendMessage = true;
    }
    if (sendMessage) {
        CCheckInside::SendMessage(Msg);
    }
}

// 0x002f4060: __static_initialization_and_destruction_0 (616 bytes)

// 0x002f42c8: global constructors keyed to ZGEOM_MirrorIntact_ClassInfo (28 bytes)

// 0x002f42e4: global destructors keyed to ZGEOM_MirrorIntact_ClassInfo (28 bytes)

// 0x0045f534: ZMirrorIntact::~ZMirrorIntact (36 bytes)
ZMirrorIntact::~ZMirrorIntact() {}
// 0x0045f558: ZMirrorIntact::~ZMirrorIntact (64 bytes)

// 0x0045f598: ZMirrorIntact::GetProperties (12 bytes)
const ZPropertyInfo &ZMirrorIntact::GetProperties() const {
    return Info;
}

// 0x0045f5a4: ZFactoryProducer<ZMirrorIntact>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZMirrorIntact>::Create(ZROUTCLASSINFO &);

