#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/teleportlist.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"

ZROUTCLASSINFO ZLIST_TeleportList_ClassInfo("ZLIST_TeleportList", sizeof(CTelePortList), 0, "TeleportList", "ZLIST", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<CTelePortList> CTelePortList_Producer("ZLIST_TeleportList",
    ZLIST_TeleportList_ClassInfo);
ZFactoryProducer<CTelePortList> CTelePortList_Producer2("TeleportList",
    ZLIST_TeleportList_ClassInfo);

// 0x001d1264: CTelePortList::Init (76 bytes)
void CTelePortList::Init() {
    m_iCurPos = 0;
    g_pEngineData->GetSceneCom()->SetVal("rTeleportList", static_cast<int32>(m_Ref));
}

// 0x001d12b0: CTelePortList::CopyData (20 bytes)
void CTelePortList::CopyData(ZEventBase *pSource) {
    m_iKey = static_cast<CTelePortList *>(pSource)->m_iKey;
    m_rObject = static_cast<CTelePortList *>(pSource)->m_rObject;
}

// 0x001d12c4: CTelePortList::FrameUpdate (8 bytes)
void CTelePortList::FrameUpdate() {}

// 0x00445d94: CTelePortList::~CTelePortList (36 bytes)
CTelePortList::~CTelePortList() {}

// 0x00445db8: CTelePortList::~CTelePortList (64 bytes)

// 0x00445df8: CTelePortList::GetProperties (12 bytes)
const ZPropertyInfo &CTelePortList::GetProperties() const {
    return Info;
}

// 0x00445e04: ZFactoryProducer<CTelePortList>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<CTelePortList>::Create(ZROUTCLASSINFO &);

