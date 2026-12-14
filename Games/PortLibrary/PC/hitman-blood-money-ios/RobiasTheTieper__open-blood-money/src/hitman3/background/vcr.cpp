#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/vcr.h"
#include "engine/eventsbase/action.h"
#include "engine/geomsbase/zgeom.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"

ZROUTCLASSINFO ZGEOM_VCR_ClassInfo("ZGEOM_VCR", sizeof(ZVCR), 0, "VCR", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZVCR> ZVCR_Producer("ZGEOM_VCR", ZGEOM_VCR_ClassInfo);
ZFactoryProducer<ZVCR> ZVCR_Producer2("VCR", ZGEOM_VCR_ClassInfo);
ZMessageResolver ZVCR::m_msgStealTape("StealTape");
ZMessageResolver ZVCR::m_msgActionHide("ActionHide");

// 0x002e4cf0: ZVCR::ZVCR (52 bytes)
ZVCR::ZVCR() : m_pAction(0) {}

// 0x002e4d24: ZVCR::PostInit2 (116 bytes)
void ZVCR::PostInit2() {
    if (!m_pAction) {
        REF rSelf = m_pBaseGeom->GetRef();
        m_pAction = ZAction::AddAction(m_pBaseGeom, "AllLevels/Actions/StealTape", "AllLevels/Actions/StealTape", AT_STEALTAPE, m_msgStealTape, rSelf, 100, 0);
        m_pAction->Show();
    }
}

// 0x002e4d98: ZVCR::Command (116 bytes)
int32 ZVCR::Command(ZMSG Msg, void *pData) {
    if (Msg != m_msgStealTape) {
        return 0;
    }
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->m_bTapeStolen = true;
        ZHM3LevelControl::m_stats.lCaughtOnTape = 0;
    }
    m_pAction->Hide();
    GetHM3GameData()->GetHitman()->StartActionStealTape(GetBaseGeom());
    return 0;
}

// 0x002e4e0c: __static_initialization_and_destruction_0 (776 bytes)

// 0x002e5114: global constructors keyed to ZGEOM_VCR_ClassInfo (28 bytes)

// 0x002e5130: global destructors keyed to ZGEOM_VCR_ClassInfo (28 bytes)

// 0x0045e8f4: ZVCR::~ZVCR (36 bytes)
ZVCR::~ZVCR() {}

// 0x0045e958: ZVCR::GetProperties (12 bytes)
const ZPropertyInfo &ZVCR::GetProperties() const {
    return Info;
}

// 0x0045e964: ZFactoryProducer<ZVCR>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZVCR>::Create(ZROUTCLASSINFO &);

