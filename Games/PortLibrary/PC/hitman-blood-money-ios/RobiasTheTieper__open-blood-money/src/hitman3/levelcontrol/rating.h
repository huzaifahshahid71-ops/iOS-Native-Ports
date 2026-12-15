#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_RATING_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_RATING_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levellinking.h"

enum ENoiseRating {
    INVISIBLE = 0,
    WHISPER = 1,
    STEALTHY = 2,
    ORDINARY = 3,
    CLUMSY = 4,
    NOISY = 5,
    TEMPEST = 6,
    NUM_NOISE_RATINGS = 7
};

enum EViolenceRating {
    PACIFIST = 0,
    MERCIFUL = 1,
    CAREFUL = 2,
    PRAGMATIC = 3,
    BRISK = 4,
    RUTHLESS = 5,
    MURDEROUS = 6,
    NUM_VIOLENCE_RATINGS = 7
};

enum ESpecialRating {
    eNOSPECIALRATING = 0,
    eNeedlePumper = 1,
    eThejackal = 2,
    eInsuranceAgent = 3,
    ePianoman = 4,
    eGarrotteer = 5,
    eInsaneFlorist = 6,
    eSushiChef = 7,
    eKingoftheJungle = 8,
    eServantofDarkness = 9,
    eHellraiser = 10,
    eSwashbuckler = 11,
    eDrDeath = 12,
    eSkullSplitter = 13,
    eRagingBluecollar = 14,
    eFrenziedFirefighter = 15,
    eEvilEyeGouger = 16,
    eMurderousManicurist = 17,
    eSlugger = 18,
    eElectrocuter = 19,
    NUM_SPECIAL_RATINGS = 20
};

class ZRatingSystem {
public:
    ZRatingSystem();
    uint32 CalculateRating(sStatStruct *stats);
    ESpecialRating CalculateSpecialRating(sStatStruct *stats);
    const char *GetRatingName(EViolenceRating eViolence, ENoiseRating eNoise, ESpecialRating eSpecial);
    uint32 GetRatingMoney(EViolenceRating eViolence, ENoiseRating eNoise, ESpecialRating eSpecial);

private:
    float CalcStatForRating(uint32 iStat, uint32 iWeight);

    static const float m_afRatingCalcIndex[34];
    static const uint32 s_aRatingMoney[7][7];
    static const uint32 s_aSpecialRatingMoney[20];
};

#endif
