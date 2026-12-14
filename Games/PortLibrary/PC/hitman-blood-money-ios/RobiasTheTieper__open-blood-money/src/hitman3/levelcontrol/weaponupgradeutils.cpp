#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "hitman3/levelcontrol/money.h"
#include "common/zstl/vectorS"
#include "hitman3/characters/hm3weaponupgrade.h"
#include "hitman3/characters/hm3weaponupgradecontrol.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/zstdlib/reftab.h"

const char *aUpgradeNames[48] = {
    "Dummy", "AmmoACP", "AmmoArmorPiercing", "Ammo127mm",
    "AmmoMagnum", "AmmoFlechetteSlugs", "AmmoGaugesSlugs", "AmmoLowVelocity",
    "Magazine", "Silencer1", "Silencer2", "LaserSight",
    "DualAction", "DualActionAuto", "DoubleCapMag", "FullAuto",
    "ReloadBoost", "BeltFeeding", "BiPod", "ScopeType1",
    "ScopeType2", "ScopeType3", "NightVision", "Lightweight",
    "DefaultAmmo", "DefaultNoScope", "DefaultBarrel", "DefaultMagazine",
    "RailMount", "CarbonBarrel", "Buttstock", "Suitcase",
    "DefaultButtStock", "DefaultGrip", "DefaultHandguard", "DefaultHandle",
    "DefaultSight", "BoltAction", "RedDotSight", "ShortBarrel",
    "PistolGrip", "HandGuard", "RapidFire", "LongSlide",
    "ClipX2", "ClipX3", "ClipX4", 0
};

// 0x003e18d4: ZWeaponUpgradeUtils::ZWeaponUpgradeUtils (80 bytes)
ZWeaponUpgradeUtils::ZWeaponUpgradeUtils() {
    m_eCurrentSelectedItem = eHM3NoType;
    m_prtUpgradeList = new REFTAB(0x20, 0);
    m_lAvailableUpgradesMask = 0;
}

// 0x003e1924: ZWeaponUpgradeUtils::~ZWeaponUpgradeUtils (48 bytes)
ZWeaponUpgradeUtils::~ZWeaponUpgradeUtils() {
    delete m_prtUpgradeList;
}

// 0x003e1954: ZWeaponUpgradeUtils::Clear (100 bytes)
void ZWeaponUpgradeUtils::Clear(EHM3ItemType itemType) {
    m_prtUpgradeList->Clear();
    if (ItemTypeToWeaponType(itemType) != eWTLast) {
        SetAvailableUpgrades(itemType);
        m_eCurrentSelectedItem = itemType;
    }
}

// 0x003e19b8: ZWeaponUpgradeUtils::EnableUpgrade (324 bytes)
void ZWeaponUpgradeUtils::EnableUpgrade(EHM3ItemType itemType, EUpgradeType upgradeType) {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    uint64 lAvailableBit = m_lAvailableUpgradesMask & (static_cast<uint64>(1) << upgradeType);
    if (lAvailableBit) {
        sSuitcaseItem availableSuitcaseItem;
        if (pLevelLinking->GetAvailableItem(itemType, availableSuitcaseItem) >= 0) {
            ZHM3WeaponUpgrade *pUpgrade = GetUpgrade(upgradeType);
            availableSuitcaseItem.lUpgradesAvailable |= static_cast<uint64>(1) << upgradeType;
            pLevelLinking->AddAvailableItem(availableSuitcaseItem, true);
            REFTAB *pRefTab = pUpgrade->m_pRequires;
            if (pRefTab) {
                int32 iSize = pRefTab->Count();
                for (int32 i = 0; i < iSize; i++) {
                    REF rRef = pRefTab->GetRefNr(i);
                    ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
                    if (GetUpgradeState(static_cast<ZHM3WeaponUpgrade *>(pGeom)->GetUpgradeType())) {
                        continue;
                    }
                    EnableUpgrade(itemType, static_cast<ZHM3WeaponUpgrade *>(pGeom)->GetUpgradeType());
                }
            }
        }
    }
}

// 0x003e1afc: ZWeaponUpgradeUtils::IsEnabled (92 bytes)
bool ZWeaponUpgradeUtils::IsEnabled(EHM3ItemType itemType, EUpgradeType upgradeType) {
    sSuitcaseItem availableSuitcaseItem;
    int32 found = GetHM3GameData()->GetLevelLinking()->GetAvailableItem(itemType, availableSuitcaseItem);
    uint64 upgradeBit = static_cast<uint64>(1) << upgradeType;
    if (found >= 0 && (availableSuitcaseItem.lUpgradesAvailable & upgradeBit))
        return true;
    return false;
}

// 0x003e1b58: ZWeaponUpgradeUtils::EquipUpgrade (428 bytes)
void ZWeaponUpgradeUtils::EquipUpgrade(EHM3ItemType itemType, EUpgradeType upgradeType) {
    uint64 lUpgradeBit = static_cast<uint64>(1) << upgradeType;
    uint64 lAvailableBit = m_lAvailableUpgradesMask & lUpgradeBit;
    if (lAvailableBit) {
        if (IsUpgradeEquipped(itemType, upgradeType)) {
            return;
        }
        ZHM3WeaponUpgrade *pUpgrade = GetUpgrade(upgradeType);
        REFTAB *pExcludes = pUpgrade->m_pExcludes;
        if (pExcludes) {
            int32 iSize = pExcludes->Count();
            for (int32 i = 0; i < iSize; i++) {
                REF rRef = pExcludes->GetRefNr(i);
                ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
                UnequipUpgrade(itemType, static_cast<ZHM3WeaponUpgrade *>(pGeom)->GetUpgradeType());
            }
        }
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        sSuitcaseItem availableSuitcaseItem;
        if (pLevelLinking->GetAvailableItem(itemType, availableSuitcaseItem) >= 0) {
            availableSuitcaseItem.lUpgradeMask |= lUpgradeBit;
            pLevelLinking->AddAvailableItem(availableSuitcaseItem, true);
            REFTAB *pRequires = pUpgrade->m_pRequires;
            if (pRequires) {
                int32 iNumRequires = pRequires->Count();
                for (int32 i = 0; i < iNumRequires; i++) {
                    REF rRef = pRequires->GetRefNr(i);
                    ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
                    EquipUpgrade(itemType, static_cast<ZHM3WeaponUpgrade *>(pGeom)->GetUpgradeType());
                }
            }
        }
    }
}

// 0x003e1d04: ZWeaponUpgradeUtils::UnequipUpgrade (388 bytes)
void ZWeaponUpgradeUtils::UnequipUpgrade(EHM3ItemType itemType, EUpgradeType upgradeType) {
    if (!IsUpgradeEquipped(itemType, upgradeType)) {
        return;
    }
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    sSuitcaseItem availableSuitcaseItem;
    if (pLevelLinking->GetAvailableItem(itemType, availableSuitcaseItem) >= 0) {
        uint64 lUpgradeBit = static_cast<uint64>(1) << upgradeType;
        availableSuitcaseItem.lUpgradeMask &= ~lUpgradeBit;
        pLevelLinking->AddAvailableItem(availableSuitcaseItem, true);
    }
    int32 iSize = m_prtUpgradeList->Count();
    for (int32 i = 0; i < iSize; i++) {
        ZHM3WeaponUpgrade *pUpgrade = reinterpret_cast<ZHM3WeaponUpgrade *>(m_prtUpgradeList->GetRefNr(i));
        REFTAB *pRefTab = pUpgrade->m_pRequires;
        if (!pRefTab) {
            continue;
        }
        int32 iNumRequires = pRefTab->Count();
        for (int32 j = 0; j < iNumRequires; j++) {
            REF rRef = pRefTab->GetRefNr(j);
            ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
            if (static_cast<ZHM3WeaponUpgrade *>(pGeom)->GetUpgradeType() != upgradeType) {
                continue;
            }
            UnequipUpgrade(itemType, pUpgrade->GetUpgradeType());
        }
    }
}

// 0x003e1e88: ZWeaponUpgradeUtils::IsUpgradeEquipped (92 bytes)
bool ZWeaponUpgradeUtils::IsUpgradeEquipped(EHM3ItemType itemType, EUpgradeType upgradeType) {
    sSuitcaseItem availableSuitcaseItem;
    int32 found = GetHM3GameData()->GetLevelLinking()->GetAvailableItem(itemType, availableSuitcaseItem);
    uint64 upgradeBit = static_cast<uint64>(1) << upgradeType;
    if (found >= 0 && (availableSuitcaseItem.lUpgradeMask & upgradeBit))
        return true;
    return false;
}

// 0x003e1ee4: ZWeaponUpgradeUtils::GetAbsUpgrade (140 bytes)
ZHM3WeaponUpgrade *ZWeaponUpgradeUtils::GetAbsUpgrade(EHM3ItemType itemType, int32 lNum) {
    if (ItemTypeToWeaponType(itemType) == eWTLast) {
        return 0;
    }
    if (!m_prtUpgradeList) {
        return 0;
    }
    if (lNum < m_prtUpgradeList->Count()) {
        return reinterpret_cast<ZHM3WeaponUpgrade *>(m_prtUpgradeList->GetRefNr(lNum));
    }
    return 0;
}

// 0x003e1f70: ZWeaponUpgradeUtils::GetUpgrade (140 bytes)
ZHM3WeaponUpgrade *ZWeaponUpgradeUtils::GetUpgrade(EUpgradeType upgradeType) {
    if (m_prtUpgradeList) {
        RefRun run;
        m_prtUpgradeList->RunInitNxtRef(&run);
        ZHM3WeaponUpgrade *upgrade = reinterpret_cast<ZHM3WeaponUpgrade *>(m_prtUpgradeList->RunNxtRef(&run));
        while (run._RunPtr) {
            if (upgrade->GetUpgradeType() == upgradeType) {
                return upgrade;
            }
            upgrade = reinterpret_cast<ZHM3WeaponUpgrade *>(m_prtUpgradeList->RunNxtRef(&run));
        }
    }
    return 0;
}

// 0x003e1ffc: ZWeaponUpgradeUtils::GetUpgradeCount (40 bytes)
int32 ZWeaponUpgradeUtils::GetUpgradeCount() {
    return m_prtUpgradeList->Count();
}

// 0x003e2024: ZWeaponUpgradeUtils::GetNextEnabledUpgrade (156 bytes)
bool ZWeaponUpgradeUtils::GetNextEnabledUpgrade(EHM3ItemType itemType, EUpgradeType &upgradeType, bool bFirst) {
    if (bFirst) {
        m_lLastUpgrade = 0;
    }
    sSuitcaseItem availableSuitcaseItem;
    GetHM3GameData()->GetLevelLinking()->GetAvailableItem(itemType, availableSuitcaseItem);
    uint64 lMask = availableSuitcaseItem.lUpgradeMask;
    uint64 lBit = 1;
    m_lCurrentUpgrade = m_lLastUpgrade + 1;
    while (m_lCurrentUpgrade < UT_NumUpgradeTypes) {
        if (lMask & (lBit << m_lCurrentUpgrade)) {
            m_lLastUpgrade = m_lCurrentUpgrade;
            upgradeType = static_cast<EUpgradeType>(m_lCurrentUpgrade);
            return true;
        }
        m_lCurrentUpgrade++;
    }
    return false;
}

// 0x003e20c0: ZWeaponUpgradeUtils::UpgradeTypeToName (24 bytes)
const char *ZWeaponUpgradeUtils::UpgradeTypeToName(EUpgradeType eUpgradeType) {
    return aUpgradeNames[eUpgradeType];
}

// 0x003e20d8: ZWeaponUpgradeUtils::ItemTypeToWeaponType (88 bytes)
EWeaponTypes ZWeaponUpgradeUtils::ItemTypeToWeaponType(EHM3ItemType itemType) {
    switch (itemType) {
    case eHM3CustomSniper:
        return eWTSniper;
    case eHM3CustomHardballer:
        return eWTHandgun;
    case eHM3CustomHardballerPickup:
    default:
        return eWTLast;
    case eHM3CustomSMG:
        return eWTSubMachineGun;
    case eHM3CustomMG:
        return eWTMachineGun;
    case eHM3CustomSG:
        return eWTShotgun;
    }
}

// 0x003e2130: ZWeaponUpgradeUtils::SetAvailableUpgrades (196 bytes)
void ZWeaponUpgradeUtils::SetAvailableUpgrades(EHM3ItemType itemType) {
    GetHM3GameData()->GetWeaponUpgradeControl()->GetUpgradeList(ItemTypeToWeaponType(itemType), m_prtUpgradeList);
    m_lAvailableUpgradesMask = 0;
    if (m_prtUpgradeList) {
        RefRun RRun;
        uint64 lBit = 1;
        m_prtUpgradeList->RunInitNxtRef(&RRun);
        REF ref = m_prtUpgradeList->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (ref) {
                m_lAvailableUpgradesMask |= lBit << reinterpret_cast<ZHM3WeaponUpgrade *>(ref)->GetUpgradeType();
            }
            ref = m_prtUpgradeList->RunNxtRef(&RRun);
        }
    }
}

// 0x003e21f4: ZWeaponUpgradeUtils::GetUpgradeCatagory (80 bytes)
EUpgradeCatagory ZWeaponUpgradeUtils::GetUpgradeCatagory(EUpgradeType eUpgradeType) const {
    switch (eUpgradeType) {
    case UT_AmmoACP:
    case UT_AmmoArmorPiercing:
    case UT_Ammo127mm:
    case UT_AmmoMagnum:
    case UT_AmmoFlechetteSlugs:
    case UT_AmmoGaugesSlugs:
    case UT_DualAction:
    case UT_DualActionAuto:
    case UT_FullAuto:
    case UT_DefaultAmmo:
    case UT_ShortBarrel:
    case UT_PistolGrip:
    case UT_RapidFire:
    case UT_LongSlide:
        return DAMAGE;
    case UT_AmmoLowVelocity:
    case UT_Silencer1:
    case UT_Silencer2:
    case UT_Suitcase:
        return SOUND;
    default:
        return NUM_OF_CATAGORIES;
    case UT_LaserSight:
    case UT_BiPod:
    case UT_ScopeType1:
    case UT_ScopeType2:
    case UT_ScopeType3:
    case UT_NightVision:
    case UT_Lightweight:
    case UT_DefaultBarrel:
    case UT_RailMount:
    case UT_CarbonBarrel:
    case UT_Buttstock:
    case UT_DefaultButtStock:
    case UT_DefaultHandguard:
    case UT_BoltAction:
    case UT_RedDotSight:
    case UT_HandGuard:
        return PRECISION_AIM;
    case UT_Magazine:
    case UT_DoubleCapMag:
    case UT_ReloadBoost:
    case UT_BeltFeeding:
    case UT_ClipX2:
    case UT_ClipX3:
    case UT_ClipX4:
        return CAPACITY;
    }
}

// 0x003e2244: ZWeaponUpgradeUtils::GetUpgradeState (100 bytes)
EUpgradeState ZWeaponUpgradeUtils::GetUpgradeState(EUpgradeType upgradeType) {
    if (IsEnabled(m_eCurrentSelectedItem, upgradeType)) {
        return IsUpgradeEquipped(m_eCurrentSelectedItem, upgradeType) ? EQUIPPED : UNEQUIPED;
    } else {
        return NOT_AVAILABLE;
    }
}

// 0x003e22a8: ZWeaponUpgradeUtils::IsAffordable (76 bytes)
bool ZWeaponUpgradeUtils::IsAffordable(EUpgradeType upgradeType) {
    unsigned long iUpgradesHandled = 0;
    int32 cost = GetTotalUpgradeCostRecur(upgradeType, iUpgradesHandled);
    return GetHM3GameData()->GetLevelLinking()->GetHitmanMoney() >= static_cast<uint32>(cost);
}

// 0x003e22f4: ZWeaponUpgradeUtils::Buy (52 bytes)
void ZWeaponUpgradeUtils::Buy(EUpgradeType upgradeType) {
    unsigned long iUpgradesHandled = 0;
    int32 cost = GetTotalUpgradeCostRecur(upgradeType, iUpgradesHandled);
    GetHM3GameData()->GetLevelLinking()->IncMoney(-cost);
}

// 0x003e2328: ZWeaponUpgradeUtils::CreateCostString (176 bytes)
void ZWeaponUpgradeUtils::CreateCostString(zstring &Text, EUpgradeType upgradeType) {
    unsigned long iHandledUpgrades = 0;
    int32 iTotalCost = GetTotalUpgradeCostRecur(upgradeType, iHandledUpgrades);
    ZHM3WeaponUpgrade *pUpgrade = GetUpgrade(upgradeType);
    int32 iTierPrice = GetHM3GameData()->GetMoneySystem()->UpgradePrice(pUpgrade->GetTier());
    if (iTotalCost != iTierPrice) {
        Text.format("%i (%i)", iTotalCost, iTierPrice);
    } else {
        Text.format("%i", iTotalCost);
    }
}

// 0x003e23d8: ZWeaponUpgradeUtils::GetTotalUpgradeCostRecur (296 bytes)
int32 ZWeaponUpgradeUtils::GetTotalUpgradeCostRecur(EUpgradeType upgradeType, unsigned long &iUpgradesHandled) {
    uint64 iBit = static_cast<uint64>(1) << upgradeType;
    if (iUpgradesHandled & iBit) {
        return 0;
    }
    iUpgradesHandled |= iBit;
    ZHM3WeaponUpgrade *pUpgrade = GetUpgrade(upgradeType);
    int32 iTotalCost = GetHM3GameData()->GetMoneySystem()->UpgradePrice(pUpgrade->GetTier());
    REFTAB *pRefTab = pUpgrade->m_pRequires;
    if (pRefTab) {
        int32 iSize = pRefTab->Count();
        for (int32 i = 0; i < iSize; i++) {
            REF rRef = pRefTab->GetRefNr(i);
            ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
            if (GetUpgradeState(static_cast<ZHM3WeaponUpgrade *>(pGeom)->GetUpgradeType())) {
                continue;
            }
            iUpgradesHandled |= iBit;
            iTotalCost += GetTotalUpgradeCostRecur(static_cast<ZHM3WeaponUpgrade *>(pGeom)->GetUpgradeType(), iUpgradesHandled);
        }
    }
    return iTotalCost;
}

// 0x003e2500: ZWeaponUpgradeUtils::GetNotBoughtDependentUpgrades (32 bytes)
void ZWeaponUpgradeUtils::GetNotBoughtDependentUpgrades(EUpgradeType upgradeType, std::vectorS<EUpgradeType, 16> &Upgrades) {
    unsigned long iUpgradesHandled = 0;
    GetNotBoughtDependentUpgradesRecur(upgradeType, Upgrades, iUpgradesHandled);
}

// 0x003e2520: ZWeaponUpgradeUtils::GetNotBoughtDependentUpgradesRecur (316 bytes)
void ZWeaponUpgradeUtils::GetNotBoughtDependentUpgradesRecur(EUpgradeType upgradeType, std::vectorS<EUpgradeType, 16> &Upgrades, unsigned long &iUpgradesHandled) {
    ZHM3WeaponUpgrade *pUpgrade = GetUpgrade(upgradeType);
    uint64 iBit = 1;
    if (iUpgradesHandled & (iBit << upgradeType)) {
        return;
    }
    iUpgradesHandled |= iBit << upgradeType;
    REFTAB *pRefTab = pUpgrade->m_pRequires;
    if (pRefTab) {
        int32 iSize = pRefTab->Count();
        for (int32 i = 0; i < iSize; i++) {
            REF rRef = pRefTab->GetRefNr(i);
            ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
            if (GetUpgradeState(static_cast<ZHM3WeaponUpgrade *>(pGeom)->GetUpgradeType())) {
                continue;
            }
            EUpgradeType eType = static_cast<ZHM3WeaponUpgrade *>(pGeom)->GetUpgradeType();
            if (iUpgradesHandled & (iBit << eType)) {
                continue;
            }
            Upgrades.push_back(eType);
            GetNotBoughtDependentUpgradesRecur(eType, Upgrades, iUpgradesHandled);
        }
    }
}

// 0x003e265c: ZWeaponUpgradeUtils::GetUpgradeTier (32 bytes)
int32 ZWeaponUpgradeUtils::GetUpgradeTier(EUpgradeType upgradeType) {
    return GetUpgrade(upgradeType)->GetTier();
}

