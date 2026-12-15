#include "hitman3/levelcontrol/levelcontrolm07.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZBoxPrimitive_LevelControlM07_ClassInfo("ZBoxPrimitive_LevelControlM07", sizeof(ZHM3LevelControlM07), 0, "LevelControlM07", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM07> ZHM3LevelControlM07_Producer("ZBoxPrimitive_LevelControlM07", ZBoxPrimitive_LevelControlM07_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM07> ZHM3LevelControlM07_Producer2("LevelControlM07", ZBoxPrimitive_LevelControlM07_ClassInfo);

// 0x003f4214: ZHM3LevelControlM07::Init (144 bytes)
void ZHM3LevelControlM07::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M07");
    }
    m_bCrabBossKilled = false;
    m_bNegotiatorKilled = false;
    m_bGamblerKilled = false;
    m_bMessengerKilled = false;
    m_bPilotKilled = false;
    m_bMissionCompleted = false;
}

// 0x003f42a4: ZHM3LevelControlM07::Init2 (20 bytes)
void ZHM3LevelControlM07::Init2() {
    ZHM3LevelControl::Init2();
}

// 0x003f42b8: ZHM3LevelControlM07::MusicInit (20 bytes)
void ZHM3LevelControlM07::MusicInit() {
    ZHM3LevelControl::MusicInit();
}

// 0x003f42cc: ZHM3LevelControlM07::End (20 bytes)
void ZHM3LevelControlM07::End() {
    ZHM3LevelControl::End();
}

// 0x003f42e0: ZHM3LevelControlM07::CopyData (20 bytes)
void ZHM3LevelControlM07::CopyData(ZEventBase *pSource) {
    ZHM3LevelControl::CopyData(pSource);
}

// 0x003f42f4: ZHM3LevelControlM07::CharacterKilled (424 bytes)
void ZHM3LevelControlM07::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    ZGEOM *pCharacter = ZGEOM::RefToPtr(rCharacter);
    if (!strcasecmp(BaseGeomName(pCharacter->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "Gambler")) {
        m_bGamblerKilled = true;
    } else if (!strcasecmp(BaseGeomName(pCharacter->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "Negotiator")) {
        m_bNegotiatorKilled = true;
    } else if (!strcasecmp(BaseGeomName(pCharacter->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "CrabGangBoss")) {
        m_bCrabBossKilled = true;
    } else if (!strcasecmp(BaseGeomName(pCharacter->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "Messenger")) {
        m_bMessengerKilled = true;
    } else if (!strcasecmp(BaseGeomName(pCharacter->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "Pilot")) {
        m_bPilotKilled = true;
    }
    if (m_bNegotiatorKilled && m_bCrabBossKilled && m_bGamblerKilled && m_bMessengerKilled && m_bPilotKilled) {
        m_bMissionCompleted = true;
    }
}

// 0x003f449c: ZHM3LevelControlM07::FrameUpdate (48 bytes)
void ZHM3LevelControlM07::FrameUpdate() {
    if (m_bMissionCompleted) {
        MissionCompleted();
    }
}

// 0x003f44cc: __static_initialization_and_destruction_0 (616 bytes)

// 0x003f4734: global constructors keyed to ZBoxPrimitive_LevelControlM07_ClassInfo (28 bytes)

// 0x003f4750: global destructors keyed to ZBoxPrimitive_LevelControlM07_ClassInfo (28 bytes)

// 0x004779ec: ZHM3LevelControlM07::~ZHM3LevelControlM07 (144 bytes)
ZHM3LevelControlM07::~ZHM3LevelControlM07() {}

// 0x00477a7c: ZHM3LevelControlM07::~ZHM3LevelControlM07 (160 bytes)

// 0x00477b1c: ZHM3LevelControlM07::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM07::GetProperties() const {
    return Info;
}

// 0x00477b28: ZFactoryProducer<ZHM3LevelControlM07>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM07>::Create(ZROUTCLASSINFO &);
