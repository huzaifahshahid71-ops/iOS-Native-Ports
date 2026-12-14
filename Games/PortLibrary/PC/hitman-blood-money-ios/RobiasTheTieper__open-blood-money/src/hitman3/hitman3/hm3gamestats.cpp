#include "hitman3/hitman3/hm3gamestats.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

// 0x003da4c4: ZHM3GameStats::GetIntensity (28 bytes)
uint8 ZHM3GameStats::GetIntensity() const {
    return static_cast<uint8>(GetHM3GameData()->GetTension());
}

// 0x0046c230: ZHM3GameStats::~ZHM3GameStats (36 bytes)
ZHM3GameStats::~ZHM3GameStats() {}
