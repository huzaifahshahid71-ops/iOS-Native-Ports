#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_GAMESTATS_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_GAMESTATS_H

#include "openblood/engine_types.h"

class ZGameStats {
public:
    struct Intensity {
        enum EType {
            eStealth = 0,
            eNormal = 1,
            eIntense = 2,
            LastEntry = 3
        };

        static EType GetFromPercent(uint8 _percent);
    };

    ZGameStats();
    virtual ~ZGameStats();
    void IncreaseCurrentShotCount();
    void DecreaseCurrentShotCount();
    virtual uint8 GetIntensity() const;

private:
    int16 m_iStats_CurrentShotCount;    // 0x04
    float m_iStats_LastShotTime;        // 0x08
};

typedef char check_zgamestats_size[(sizeof(void *) != 4 || (sizeof(ZGameStats) == 0xc)) ? 1 : -1];

#endif
