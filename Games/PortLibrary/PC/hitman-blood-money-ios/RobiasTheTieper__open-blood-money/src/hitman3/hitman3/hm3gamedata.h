#ifndef OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3GAMEDATA_H
#define OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3GAMEDATA_H

#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/hm3itemtype.h"

enum EDifficulty {
    eROOKIE = 0,
    eNORMAL = 1,
    eEXPERT = 2,
    ePROFESSIONAL = 3
};

// Weapon a player keeps for a level, together with the suitcase upgrade bits
// that must be owned before it is handed out.
struct SAdditionalWeapons {
    EHM3ItemType eItemType;                     // 0x0
    uint64 iBitField;                           // 0x8
};

typedef char check_sadditionalweapons_size[(sizeof(SAdditionalWeapons) == 0x10) ? 1 : -1];

inline void ZHM3GameData::SetTension(float fTension, float fOldTension) {
    float d = fTension - fOldTension;
    m_fTension = fTension;
    m_fTensionDelta = d;
}

inline void ZHM3GameData::AddWantedPoster(REF rPoster) {
    m_rWantedPosters.Add(rPoster);
}

#endif
