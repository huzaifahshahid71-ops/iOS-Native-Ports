#include "engine/enginedata/static_game_level_data.h"

ZStaticGameLevelData *ZStaticGameLevelData::m_Instance = 0;

// 0x0014e244: ZStaticGameLevelData::ZStaticGameLevelData (8 bytes)
ZStaticGameLevelData::ZStaticGameLevelData() {
    m_pFirstDataBlock = 0;
}

// 0x0014e24c: ZStaticGameLevelData::~ZStaticGameLevelData (56 bytes)
ZStaticGameLevelData::~ZStaticGameLevelData() {
    if (m_pFirstDataBlock) {
        operator delete(const_cast<SStaticGameLevelDataBlock *>(m_pFirstDataBlock));
        m_pFirstDataBlock = 0;
    }
}

// 0x0014e284: ZStaticGameLevelData::Create (56 bytes)
void ZStaticGameLevelData::Create() {
    m_Instance = new ZStaticGameLevelData;
}

// 0x0014e2bc: ZStaticGameLevelData::Destroy (72 bytes)
void ZStaticGameLevelData::Destroy() {
    ZStaticGameLevelData *pInstance = m_Instance;
    if (pInstance) {
        delete pInstance;
    }
    m_Instance = 0;
}

// 0x0014e304: ZStaticGameLevelData::Instance (12 bytes)
ZStaticGameLevelData *ZStaticGameLevelData::Instance() {
    return m_Instance;
}

// 0x0014e310: ZStaticGameLevelData::Load (8 bytes)
void ZStaticGameLevelData::Load(const void *pStaticGameData) {
    m_pFirstDataBlock = static_cast<const SStaticGameLevelDataBlock *>(pStaticGameData);
}

