#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/itemwatch.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/eventsbase/scriptc.h"

ZROUTCLASSINFO ZItem_ItemWatch_ClassInfo("ZItem_ItemWatch", sizeof(ZItemWatch), 0,
    "ItemWatch", "ZItem", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZItemWatch> ZItemWatch_Producer("ZItem_ItemWatch", ZItem_ItemWatch_ClassInfo);
ZFactoryProducer<ZItemWatch> ZItemWatch_Producer2("ItemWatch", ZItem_ItemWatch_ClassInfo);

// 0x00300904: ZItemWatch::ZItemWatch (60 bytes)
ZItemWatch::ZItemWatch() : m_Receivers(1, 0) {}

// 0x00300940: ZItemWatch::~ZItemWatch (72 bytes)
ZItemWatch::~ZItemWatch() {}

// 0x00300988: ZItemWatch::~ZItemWatch (88 bytes)

// 0x003009e0: ZItemWatch::OnPickup (188 bytes)
void ZItemWatch::OnPickup() {
    if (&m_Receivers) {
        RefRun run;
        (&m_Receivers)->RunInitNxtRef(&run);
        REF rReceiver = (&m_Receivers)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pReceiver = ZGEOM::RefToPtr(rReceiver);
            SItemWatchNotify notify;
            notify.rWatcher = m_pBaseGeom->GetRef();
            notify.bPickedUp = 0;
            ScriptSendCommand(pReceiver, MSG_ItemWatchNotify, &notify);
            rReceiver = (&m_Receivers)->RunNxtRef(&run);
        }
    }
}

// 0x00300a9c: ZItemWatch::OnPutdown (192 bytes)
void ZItemWatch::OnPutdown() {
    if (&m_Receivers) {
        RefRun run;
        (&m_Receivers)->RunInitNxtRef(&run);
        REF rReceiver = (&m_Receivers)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pReceiver = ZGEOM::RefToPtr(rReceiver);
            SItemWatchNotify notify;
            notify.rWatcher = m_pBaseGeom->GetRef();
            notify.bPickedUp = 1;
            ScriptSendCommand(pReceiver, MSG_ItemWatchNotify, &notify);
            rReceiver = (&m_Receivers)->RunNxtRef(&run);
        }
    }
}

// 0x00300b5c: __static_initialization_and_destruction_0 (616 bytes)

// 0x00300dc4: global constructors keyed to ZItem_ItemWatch_ClassInfo (28 bytes)

// 0x00300de0: global destructors keyed to ZItem_ItemWatch_ClassInfo (28 bytes)

// 0x004608ac: CBaseEvent<ZItem>::~CBaseEvent (64 bytes)

// 0x004608ec: CBaseEvent<ZItem>::~CBaseEvent (36 bytes)

// 0x00460910: ZItemWatch::GetProperties (12 bytes)
const ZPropertyInfo &ZItemWatch::GetProperties() const {
    return Info;
}

// 0x0046091c: ZFactoryProducer<ZItemWatch>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZItemWatch>::Create(ZROUTCLASSINFO &);

