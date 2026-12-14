#ifndef OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3GAMESTATS_H
#define OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3GAMESTATS_H

#include "engine/enginedata/gamestats.h"

class ZHM3GameStats : public ZGameStats {
public:
    ZHM3GameStats() : m_iShotsHit(0), m_iShotCount(0) {}
    virtual ~ZHM3GameStats();
    virtual uint8 GetIntensity() const;

private:
    uint32 m_iShotsHit;     // 0x0c
    uint32 m_iShotCount;    // 0x10
};

typedef char check_zhm3gamestats_size[(sizeof(void *) != 4 || (sizeof(ZHM3GameStats) == 0x14)) ? 1 : -1];

#endif
