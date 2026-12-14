#include "engine/enginedata/gamestats.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"

// 0x0014b174: ZGameStats::Intensity::GetFromPercent (40 bytes)
ZGameStats::Intensity::EType ZGameStats::Intensity::GetFromPercent(uint8 _percent) {
    if (_percent < 35) {
        return eStealth;
    }
    if (_percent < 75) {
        return eNormal;
    }
    return eIntense;
}

// 0x0014b19c: ZGameStats::ZGameStats (36 bytes)
ZGameStats::ZGameStats() : m_iStats_CurrentShotCount(0), m_iStats_LastShotTime(-1.0f) {}

// 0x0014b1c0: ZGameStats::ZGameStats (36 bytes)

// 0x0014b1e4: ZGameStats::~ZGameStats (16 bytes)
ZGameStats::~ZGameStats() {}

// 0x0014b1f4: ZGameStats::~ZGameStats (16 bytes)

// 0x0014b204: ZGameStats::~ZGameStats (32 bytes)

// 0x0014b224: ZGameStats::IncreaseCurrentShotCount (52 bytes)
void ZGameStats::IncreaseCurrentShotCount() {
    m_iStats_CurrentShotCount++;
    m_iStats_LastShotTime = g_pSysInterface->FrameTime;
}

// 0x0014b258: ZGameStats::DecreaseCurrentShotCount (16 bytes)
void ZGameStats::DecreaseCurrentShotCount() {
    m_iStats_CurrentShotCount--;
}

// 0x0014b268: ZGameStats::GetIntensity (216 bytes)
uint8 ZGameStats::GetIntensity() const {
    float lastshot = m_iStats_LastShotTime;
    if (lastshot == -1.0f) {
        return 0;
    }
    TIMETYPE ttTimePassed = g_pSysInterface->FrameTime - TIMETYPE(lastshot);
    float fTimePassed = ttTimePassed;
    if (fTimePassed > 55.0f) {
        fTimePassed = 55.0f;
    }
    float intensity = (55.0f - fTimePassed) / 0.55f;
    if (intensity < 50.0f && !(g_pGameData->GetPlayer(0)->m_CurrentStatus & PLAYER_STATUS_Sneaking)) {
        intensity = 50.0f;
    }
    return static_cast<uint8>(intensity);
}

