#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_WEAPONUPGRADEUTILS_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_WEAPONUPGRADEUTILS_H

#include "openblood/engine_types.h"
#include "hitman3/characters/hm3itemtype.h"

struct REFTAB;
class ZHM3WeaponUpgrade;
class zstring;
class ZBuyUpgrade;

namespace std {
template <class T, unsigned int Capacity>
struct vectorS;
}

enum EWeaponTypes {
    eWTSniper = 0,
    eWTHandgun = 1,
    eWTMachineGun = 2,
    eWTSubMachineGun = 3,
    eWTShotgun = 4,
    eWTLast = 5
};

enum EUpgradeType {
    UT_Dummy = 0,
    UT_AmmoACP = 1,
    UT_AmmoArmorPiercing = 2,
    UT_Ammo127mm = 3,
    UT_AmmoMagnum = 4,
    UT_AmmoFlechetteSlugs = 5,
    UT_AmmoGaugesSlugs = 6,
    UT_AmmoLowVelocity = 7,
    UT_Magazine = 8,
    UT_Silencer1 = 9,
    UT_Silencer2 = 10,
    UT_LaserSight = 11,
    UT_DualAction = 12,
    UT_DualActionAuto = 13,
    UT_DoubleCapMag = 14,
    UT_FullAuto = 15,
    UT_ReloadBoost = 16,
    UT_BeltFeeding = 17,
    UT_BiPod = 18,
    UT_ScopeType1 = 19,
    UT_ScopeType2 = 20,
    UT_ScopeType3 = 21,
    UT_NightVision = 22,
    UT_Lightweight = 23,
    UT_DefaultAmmo = 24,
    UT_DefaultNoScope = 25,
    UT_DefaultBarrel = 26,
    UT_DefaultMagazine = 27,
    UT_RailMount = 28,
    UT_CarbonBarrel = 29,
    UT_Buttstock = 30,
    UT_Suitcase = 31,
    UT_DefaultButtStock = 32,
    UT_DefaultGrip = 33,
    UT_DefaultHandguard = 34,
    UT_DefaultHandle = 35,
    UT_DefaultSight = 36,
    UT_BoltAction = 37,
    UT_RedDotSight = 38,
    UT_ShortBarrel = 39,
    UT_PistolGrip = 40,
    UT_HandGuard = 41,
    UT_RapidFire = 42,
    UT_LongSlide = 43,
    UT_ClipX2 = 44,
    UT_ClipX3 = 45,
    UT_ClipX4 = 46,
    UT_NumUpgradeTypes = 47
};

enum EUpgradeCatagory {
    SOUND = 0,
    PRECISION_AIM = 1,
    CAPACITY = 2,
    DAMAGE = 3,
    NUM_OF_CATAGORIES = 4
};

enum EUpgradeState {
    NOT_AVAILABLE = 0,
    EQUIPPED = 1,
    UNEQUIPED = 2
};

class ZWeaponUpgradeUtils {
    friend class ZBuyUpgrade;
public:
    ZWeaponUpgradeUtils();
    ~ZWeaponUpgradeUtils();
    void Clear(EHM3ItemType itemType);
    void SetAvailableUpgrades(EHM3ItemType itemType);
    ZHM3WeaponUpgrade *GetAbsUpgrade(EHM3ItemType itemType, int32 lNum);
    int32 GetUpgradeCount();
    bool GetNextEnabledUpgrade(EHM3ItemType itemType, EUpgradeType &upgradeType, bool bFirst);
    bool IsUpgradeEquipped(EHM3ItemType itemType, EUpgradeType upgradeType);
    bool IsEnabled(EHM3ItemType itemType, EUpgradeType upgradeType);
    const char *UpgradeTypeToName(EUpgradeType eUpgradeType);
    EWeaponTypes ItemTypeToWeaponType(EHM3ItemType itemType);
    EUpgradeCatagory GetUpgradeCatagory(EUpgradeType eUpgradeType) const;
    EUpgradeState GetUpgradeState(EUpgradeType upgradeType);
    void GetNotBoughtDependentUpgrades(EUpgradeType upgradeType, std::vectorS<EUpgradeType, 16> &Upgrades);
    int32 GetUpgradeTier(EUpgradeType upgradeType);
    bool IsAffordable(EUpgradeType upgradeType);
    void Buy(EUpgradeType upgradeType);
    void UnequipUpgrade(EHM3ItemType itemType, EUpgradeType upgradeType);
    void EnableUpgrade(EHM3ItemType itemType, EUpgradeType upgradeType);
    void EquipUpgrade(EHM3ItemType itemType, EUpgradeType upgradeType);
    ZHM3WeaponUpgrade *GetUpgrade(EUpgradeType upgradeType);
    void CreateCostString(zstring &Text, EUpgradeType upgradeType);
    EHM3ItemType GetCurrentSelectedItem() { return m_eCurrentSelectedItem; }
    EUpgradeType GetCurrentUpgrade() { return m_eCurrentUpgrade; }
    void SetCurrentUpgrade(EUpgradeType eUpgradeType) { m_eCurrentUpgrade = eUpgradeType; }

private:
    int32 GetTotalUpgradeCostRecur(EUpgradeType upgradeType, unsigned long &iUpgradesHandled);
    void GetNotBoughtDependentUpgradesRecur(EUpgradeType upgradeType, std::vectorS<EUpgradeType, 16> &Upgrades, unsigned long &iUpgradesHandled);

    REFTAB *m_prtUpgradeList;              // 0x00
    unsigned char unknown_004[0x4];
    uint64 m_lAvailableUpgradesMask;       // 0x08
    uint32 m_lLastUpgrade;                 // 0x10
    uint32 m_lCurrentUpgrade;              // 0x14
    EHM3ItemType m_eCurrentSelectedItem;   // 0x18
    EUpgradeType m_eCurrentUpgrade;        // 0x1c
};

extern const char *aUpgradeNames[48];

#endif
