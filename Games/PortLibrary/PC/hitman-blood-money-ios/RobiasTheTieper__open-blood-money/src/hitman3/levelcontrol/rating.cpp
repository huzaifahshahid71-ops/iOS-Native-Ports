#include "hitman3/levelcontrol/rating.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

const uint32 ZRatingSystem::s_aRatingMoney[7][7] = {
    { 150000, 100000, 75000, 50000, 20000, 15000, 10000 },
    { 100000, 75000, 50000, 25000, 15000, 10000, 5000 },
    { 75000, 50000, 25000, 15000, 10000, 5000, 1000 },
    { 50000, 25000, 15000, 10000, 5000, 1000, 0 },
    { 20000, 15000, 10000, 5000, 1000, 0, 0 },
    { 15000, 10000, 5000, 1000, 0, 0, 0 },
    { 10000, 5000, 1000, 0, 0, 0, 0 }
};
const float ZRatingSystem::m_afRatingCalcIndex[34] = {
    0.0f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 3.25f, 3.5f,
    3.75f, 4.0f, 4.13f, 4.25f, 4.38f, 4.5f, 4.63f, 4.75f,
    4.88f, 5.0f, 5.06f, 5.13f, 5.19f, 5.25f, 5.31f, 5.38f,
    5.44f, 5.5f, 5.56f, 5.63f, 5.69f, 5.75f, 5.81f, 5.88f,
    5.94f, 6.0f
};
const uint32 ZRatingSystem::s_aSpecialRatingMoney[20] = {
    0, 80000, 75000, 100000, 90000, 70000, 65000, 50000,
    50000, 100000, 80000, 50000, 100000, 55000, 40000, 55000,
    60000, 65000, 55000, 80000
};

static inline float RoundRatingUp(float value) {
    float result = static_cast<float>(static_cast<int>(value));
    if (value == result) {
        return value;
    }
    if (value < 0.0f) {
        return result;
    }
    return static_cast<float>(static_cast<int>(value) + 1);
}

// 0x0040672c: ZRatingSystem::ZRatingSystem (8 bytes)
ZRatingSystem::ZRatingSystem() {}

// 0x00406734: ZRatingSystem::CalculateRating (736 bytes)
uint32 ZRatingSystem::CalculateRating(sStatStruct *stats) {
    ZLevelLinking *levelLinking = GetHM3GameData()->GetLevelLinking();
    float noise = CalcStatForRating(stats->lFriskFailed, 6);
    noise += CalcStatForRating(stats->lCoverBlown, 6);
    if (levelLinking->GetDifficulty() >= eEXPERT) {
        noise += CalcStatForRating(stats->lBodiesFound + stats->lTargetBodiesFound, 6);
    } else {
        noise += CalcStatForRating(stats->lBodiesFound, 6);
    }
    noise += CalcStatForRating(stats->lSedatedBodiesFound, 6);
    noise += CalcStatForRating(stats->lWitnesses, 8);
    noise += CalcStatForRating(stats->lCaughtOnTape, 10);
    if (levelLinking->GetDifficulty() == ePROFESSIONAL) {
        if (stats->lCustomWeaponsLeftOnLevel) {
            noise += 5.0f;
        }
        if (stats->lSuitLeftOnLevel) {
            noise += 5.0f;
        }
    }
    noise = ZMIN(noise, 100.0f);
    stats->lNoise = static_cast<uint32>(static_cast<float>(static_cast<int>(noise)) + 0.5f);
    stats->eNoise = static_cast<ENoiseRating>(static_cast<int>(RoundRatingUp(noise * 0.06f)));
    float violence = CalcStatForRating(stats->lInnocentsKilled, 12);
    violence += CalcStatForRating(stats->lInnocentsWounded, 6);
    violence += CalcStatForRating(stats->lEnemiesKilled, 6);
    violence += CalcStatForRating(stats->lEnemiesWounded, 3);
    violence += CalcStatForRating(stats->lPoliceMenKilled, 9);
    violence += CalcStatForRating(stats->lPoliceMenWounded, 5);
    violence = ZMIN(violence, 100.0f);
    stats->lViolence = static_cast<uint32>(static_cast<float>(static_cast<int>(violence)) + 0.5f);
    stats->eViolence = static_cast<EViolenceRating>(static_cast<int>(RoundRatingUp(violence * 0.06f)));
    return stats->lRatingScore = static_cast<uint32>((100.0f - noise) * (100.0f - violence));
}

// 0x00406a14: ZRatingSystem::CalculateSpecialRating (3116 bytes)
ESpecialRating ZRatingSystem::CalculateSpecialRating(sStatStruct *stats) {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    uint32 iActorCount = pLevelControl->GetActorCount();
    if (stats->ePreferredWeapon == eHM3Gun_NailGun_01
        && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.8f
        && stats->lNoise > 20
        && stats->lNoise < 80) {
        stats->eSpecial = eNeedlePumper;
    } else {
        uint32 sniperKills = pLevelControl->GetWeaponKills(eHM3CustomSniper) + pLevelControl->GetWeaponKills(eHM3SniperRifle_SakoTRG_01);
        uint32 rifleKills = pLevelControl->GetWeaponKills(eHM3SniperRifle_Browning_01) + pLevelControl->GetWeaponKills(eHM3Sniper);
        if (static_cast<float>(sniperKills + rifleKills + pLevelControl->GetWeaponKills(eHM3SniperRifle_Dragunov_01)) > static_cast<float>(iActorCount) * 0.5f
            && stats->lNoise > 30
            && stats->lNoise < 80) {
            stats->eSpecial = eThejackal;
        } else if (static_cast<float>(stats->lAccidentKills) > static_cast<float>(iActorCount) * 0.5f
            && stats->lNoise > 20
            && stats->lNoise < 70) {
            stats->eSpecial = eInsuranceAgent;
        } else if (stats->ePreferredWeapon == eHM3CC_FiberWire_01
            && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.5f
            && stats->lNoise < 40) {
            stats->eSpecial = ePianoman;
        } else if (stats->ePreferredWeapon == eHM3CC_FiberWire_01
            && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.5f
            && stats->lNoise > 40) {
            stats->eSpecial = eGarrotteer;
        } else if ((stats->ePreferredWeapon == eHM3CC_HedgeCutter_01 || stats->ePreferredWeapon == eHM3CC_HedgeCutter_Used_01)
            && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.65f
            && stats->lNoise > 20
            && stats->lNoise < 80) {
            stats->eSpecial = eInsaneFlorist;
        } else if (stats->ePreferredWeapon == eHM3CC_Knife_Kitchen_01
            && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.65f
            && stats->lNoise > 20
            && stats->lNoise < 80) {
            stats->eSpecial = eSushiChef;
        } else if (stats->ePreferredWeapon == eHM3CC_Knife_Bowie_01
            && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.65f
            && stats->lNoise > 20
            && stats->lNoise < 65) {
            stats->eSpecial = eKingoftheJungle;
        } else if (stats->ePreferredWeapon == eHM3CC_PitchFork_01
            && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.65f
            && stats->lNoise > 15
            && stats->lNoise < 45) {
            stats->eSpecial = eServantofDarkness;
        } else if (stats->ePreferredWeapon == eHM3CC_PitchFork_01
            && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.65f
            && stats->lNoise > 45
            && stats->lNoise < 80) {
            stats->eSpecial = eHellraiser;
        } else if (stats->ePreferredWeapon == eHM3CC_Sword_Marine_01
            && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.75f
            && stats->lNoise > 20
            && stats->lNoise < 70) {
            stats->eSpecial = eSwashbuckler;
        } else {
            uint32 medicalKills = pLevelControl->GetWeaponKills(eHM3CC_Syringe_Anastetic_01) + pLevelControl->GetWeaponKills(eHM3CC_Syringe_Poison_01);
            uint32 syringeKills = pLevelControl->GetWeaponKills(eHM3CC_Syringe_Laxative_01) + pLevelControl->GetWeaponKills(eHM3CC_Syringe_HeartAttack_01);
            if (static_cast<float>(medicalKills + syringeKills) > static_cast<float>(iActorCount) * 0.65f
                && stats->lNoise > 15
                && stats->lNoise < 55) {
                stats->eSpecial = eDrDeath;
            } else if ((stats->ePreferredWeapon == eHM3CC_PickAxe_01 || stats->ePreferredWeapon == eHM3CC_PickAxe_Used_01)
                && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.75f
                && stats->lNoise > 30
                && stats->lNoise < 85) {
                stats->eSpecial = eSkullSplitter;
            } else if ((stats->ePreferredWeapon == eHM3CCHammer || stats->ePreferredWeapon == eHM3CC_Hammer_Used_01)
                && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.75f
                && stats->lNoise > 20
                && stats->lNoise < 75) {
                stats->eSpecial = eRagingBluecollar;
            } else if ((stats->ePreferredWeapon == eHM3CC_FireExtinguisher_01 || stats->ePreferredWeapon == eHM3CC_FireExtinguisher_Used_01)
                && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.65f
                && stats->lNoise > 20
                && stats->lNoise < 70) {
                stats->eSpecial = eFrenziedFirefighter;
            } else if ((stats->ePreferredWeapon == eHM3CCScrewdriver01 || stats->ePreferredWeapon == eHM3CC_Screwdriver_Used_01)
                && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.65f
                && stats->lNoise > 20
                && stats->lNoise < 60) {
                stats->eSpecial = eEvilEyeGouger;
            } else if (stats->ePreferredWeapon == eHM3CC_NailFile_01
                && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.65f
                && stats->lNoise > 15
                && stats->lNoise < 55) {
                stats->eSpecial = eMurderousManicurist;
            } else if ((stats->ePreferredWeapon == eHM3CC_BaseballBat_01 || stats->ePreferredWeapon == eHM3CC_BaseballBat_Used_01)
                && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.75f
                && stats->lNoise > 25
                && stats->lNoise < 80) {
                stats->eSpecial = eSlugger;
            } else if (stats->ePreferredWeapon == eHM3CC_StunGun_01
                && static_cast<float>(stats->lPreferredWeaponKills) > static_cast<float>(iActorCount) * 0.75f
                && stats->lNoise > 15
                && stats->lNoise < 65) {
                stats->eSpecial = eElectrocuter;
            }
        }
    }
    return static_cast<ESpecialRating>(stats->eSpecial);
}

// 0x00407640: ZRatingSystem::CalcStatForRating (80 bytes)
float ZRatingSystem::CalcStatForRating(uint32 iStat, uint32 iWeight) {
    if (iStat > 33) {
        iStat = 33;
    }
    return m_afRatingCalcIndex[iStat] * static_cast<float>(iWeight);
}

// 0x00407690: ZRatingSystem::GetRatingName (132 bytes)
const char *ZRatingSystem::GetRatingName(EViolenceRating eViolence, ENoiseRating eNoise, ESpecialRating eSpecial) {
    char ratingKey[128];
    if (eSpecial != eNOSPECIALRATING) {
        sprintf(ratingKey, "NewsPaper/Statistics/Rating/SpecialRating%d", eSpecial);
    } else {
        sprintf(ratingKey, "NewsPaper/Statistics/Rating/%dx%d", eViolence, eNoise);
    }
    const char *ratingName = g_pEngineData->m_pLocaleResources->GetResourceText("", ratingKey);
    if (ratingName == ratingKey) {
        ratingName = "** ERROR **";
    }
    return ratingName;
}

// 0x00407714: ZRatingSystem::GetRatingMoney (64 bytes)
uint32 ZRatingSystem::GetRatingMoney(EViolenceRating eViolence, ENoiseRating eNoise, ESpecialRating eSpecial) {
    if (eSpecial != eNOSPECIALRATING) {
        return s_aSpecialRatingMoney[eSpecial];
    }
    return s_aRatingMoney[eNoise][eViolence];
}

