#include "hitman3/hitman3/_sdl/launchersdl.h"
#include "hitman3/gui/menu/elements/weaponupgradeselector.h"
#include "imgui.h"
#include <SDL3/SDL_stdinc.h>

namespace {
constexpr uint64 Bit(EUpgradeType type)
{
    return uint64(1) << type;
}

struct WeaponUpgrade {
    EUpgradeType type;
    const char *name;
    EUpgradeType prerequisite = UT_Dummy;
    uint64 excludes = 0;
};

// The launcher runs before the scene owns a ZHM3WeaponUpgradeControl. These
// are its five authored upgrade lists, in briefing tier order.
static const WeaponUpgrade Sniper[] = {
    { UT_AmmoLowVelocity, "Low-velocity ammo", UT_Dummy, Bit(UT_AmmoArmorPiercing) },
    { UT_DoubleCapMag, "Double capacity clip", UT_Dummy, Bit(UT_BoltAction) },
    { UT_ScopeType1, "Scope type 1", UT_Dummy, Bit(UT_ScopeType2) },
    { UT_Lightweight, "Lightweight frame" },
    { UT_ClipX2, "Extra ammo (+1)", UT_Dummy, Bit(UT_ClipX3) },
    { UT_AmmoArmorPiercing, "Armor-piercing ammo", UT_Dummy, Bit(UT_AmmoLowVelocity) },
    { UT_Silencer1, "Silencer type 1", UT_Dummy, Bit(UT_Silencer2) },
    { UT_CarbonBarrel, "Carbon-fiber barrel" },
    { UT_BoltAction, "Bolt action", UT_Lightweight, Bit(UT_DoubleCapMag) },
    { UT_ClipX3, "Extra ammo (+2)", UT_Dummy, Bit(UT_ClipX2) },
    { UT_Silencer2, "Silencer type 2", UT_Dummy, Bit(UT_Silencer1) },
    { UT_ScopeType2, "Scope type 2", UT_Dummy, Bit(UT_ScopeType1) },
};

static const WeaponUpgrade Silverballer[] = {
    { UT_AmmoLowVelocity, "Low-velocity ammo", UT_Dummy, Bit(UT_AmmoMagnum) },
    { UT_Silencer1, "Silencer type 1", UT_Dummy, Bit(UT_Silencer2) | Bit(UT_LongSlide) },
    { UT_LaserSight, "Laser sight" },
    { UT_RailMount, "Rail mount" },
    { UT_ClipX3, "Extra ammo (+2)" },
    { UT_AmmoMagnum, "Magnum ammo", UT_Dummy, Bit(UT_AmmoLowVelocity) },
    { UT_DualAction, "Dual Silverballers" },
    { UT_LongSlide, "Long slide", UT_Dummy, Bit(UT_Silencer1) | Bit(UT_Silencer2) },
    { UT_DoubleCapMag, "Large clip" },
    { UT_RedDotSight, "Red dot sight", UT_RailMount, Bit(UT_ScopeType1) },
    { UT_Silencer2, "Silencer type 2", UT_Dummy, Bit(UT_Silencer1) | Bit(UT_LongSlide) },
    { UT_FullAuto, "Full auto fire", UT_DoubleCapMag },
    { UT_ScopeType1, "Scope type 1", UT_RailMount, Bit(UT_RedDotSight) },
};

static const WeaponUpgrade Assault[] = {
    { UT_AmmoLowVelocity, "Low-velocity ammo", UT_Dummy, Bit(UT_AmmoArmorPiercing) },
    { UT_Buttstock, "Buttstock" },
    { UT_HandGuard, "R.I.S. handguard" },
    { UT_AmmoArmorPiercing, "Armor-piercing ammo", UT_Dummy, Bit(UT_AmmoLowVelocity) },
    { UT_LaserSight, "Laser sight", UT_HandGuard },
    { UT_RailMount, "Rail mount" },
    { UT_ClipX3, "Extra ammo (+2)" },
    { UT_Silencer1, "Silencer type 1", UT_Dummy, Bit(UT_Silencer2) },
    { UT_PistolGrip, "Pistol grip", UT_HandGuard },
    { UT_ReloadBoost, "Double clip", UT_Dummy, Bit(UT_BeltFeeding) },
    { UT_RedDotSight, "Red dot sight", UT_RailMount, Bit(UT_ScopeType1) },
    { UT_Silencer2, "Silencer type 2", UT_Dummy, Bit(UT_Silencer1) },
    { UT_BeltFeeding, "Drum magazine", UT_Dummy, Bit(UT_ReloadBoost) },
    { UT_ScopeType1, "Scope type 1", UT_RailMount, Bit(UT_RedDotSight) },
};

static const WeaponUpgrade Smg[] = {
    { UT_AmmoLowVelocity, "Low-velocity ammo", UT_Dummy, Bit(UT_AmmoMagnum) },
    { UT_Buttstock, "Buttstock", UT_Dummy, Bit(UT_DefaultButtStock) },
    { UT_DefaultButtStock, "Standard buttstock", UT_Dummy, Bit(UT_Buttstock) },
    { UT_AmmoMagnum, "Magnum ammo", UT_Dummy, Bit(UT_AmmoLowVelocity) },
    { UT_RailMount, "Rail mount" },
    { UT_ClipX3, "Extra ammo (+2)" },
    { UT_Silencer1, "Silencer type 1", UT_Dummy, Bit(UT_Silencer2) },
    { UT_ShortBarrel, "Short barrel" },
    { UT_RapidFire, "Rapid fire" },
    { UT_LaserSight, "Laser sight" },
    { UT_ReloadBoost, "Double clip" },
    { UT_Silencer2, "Silencer type 2", UT_Dummy, Bit(UT_Silencer1) },
    { UT_RedDotSight, "Red dot sight", UT_RailMount },
};

static const WeaponUpgrade Shotgun[] = {
    { UT_AmmoFlechetteSlugs, "Flechette ammo", UT_Dummy, Bit(UT_AmmoGaugesSlugs) },
    { UT_Buttstock, "Buttstock" },
    { UT_AmmoGaugesSlugs, "12 gauge slugs", UT_Dummy, Bit(UT_AmmoFlechetteSlugs) },
    { UT_ReloadBoost, "Reload boost" },
    { UT_ClipX3, "Extra ammo (+2)" },
    { UT_RailMount, "Rail mount" },
    { UT_ShortBarrel, "Short barrel", UT_Dummy, Bit(UT_Silencer1) },
    { UT_Magazine, "Magazine" },
    { UT_LaserSight, "Laser sight" },
    { UT_Silencer1, "Silencer type 1", UT_Dummy, Bit(UT_AmmoFlechetteSlugs) | Bit(UT_AmmoGaugesSlugs) | Bit(UT_ShortBarrel) },
    { UT_RedDotSight, "Red dot sight", UT_RailMount },
};

struct Weapon {
    const char *name;
    EHM3ItemType item;
    const WeaponUpgrade *upgrades;
    int count;
    int kind; // ELoadoutWeaponKind
    const char *model; // in the weapon library (LauncherModelWeaponPicture)
    uint64 selected = 0;
};

static Weapon weapons[] = {
    { "Silverballer", eHM3CustomHardballer, Silverballer, IM_ARRAYSIZE(Silverballer), LOADOUT_KIND_PISTOL, "Custom_Pistol" },
    { "SP12 Shotgun", eHM3CustomSG, Shotgun, IM_ARRAYSIZE(Shotgun), LOADOUT_KIND_SHOTGUN, "Custom_ShotGun" },
    { "SMG Tactical", eHM3CustomSMG, Smg, IM_ARRAYSIZE(Smg), LOADOUT_KIND_SMG, "Custom_SubMachineGun" },
    { "M4", eHM3CustomMG, Assault, IM_ARRAYSIZE(Assault), LOADOUT_KIND_ASSAULT, "Custom_AssaultRifle" },
    { "W2000", eHM3CustomSniper, Sniper, IM_ARRAYSIZE(Sniper), LOADOUT_KIND_SNIPER, "Custom_SniperRifle" }
};

struct ExtraWeapon {
    const char *name;
    EHM3ItemType item;
    int kind; // ELoadoutWeaponKind, or -1
    const char *model; // in the weapon library, or 0
};

// Collectible non-custom weapons (ZLevelLinking::IsItemAllowedAvailable).
static const ExtraWeapon extraWeapons[] = {
    { "None", eHM3NoType, -1, 0 },
    { "Desert Eagle", eHM3Gun_DesertEagle_01, LOADOUT_KIND_PISTOL, "Gun_DesertEagle_01" },
    { "SLP .40", eHM3Gun_HKusp_01, LOADOUT_KIND_PISTOL, "Gun_HKusp_01" },
    { "SLP .40 .S", eHM3Gun_HKusp_Silenced_01, LOADOUT_KIND_PISTOL, "Gun_HKusp_Silenced_01" },
    { "Bull .480", eHM3Gun_Taurus_01, LOADOUT_KIND_PISTOL, "Gun_Taurus_01" },
    { "Six Shooter", eHM3Gun_SixShooter_01, LOADOUT_KIND_PISTOL, "Gun_SixShooter_01" },
    { "Snub Nosed", eHM3Gun_StubNosed_01, LOADOUT_KIND_PISTOL, "Gun_SnubNosed_01" },
    { "Nailer", eHM3Gun_NailGun_01, LOADOUT_KIND_PISTOL, "Gun_NailGun_01" },
    { "MP5", eHM3SMG_MP5_01, LOADOUT_KIND_SMG, "SMG_MP5_01" },
    { "MP7", eHM3SMG_MP7_01, LOADOUT_KIND_SMG, "SMG_MP7_01" },
    { "MP9", eHM3SMG_RugerMP9_01, LOADOUT_KIND_SMG, "SMG_RugerMP9_01" },
    { "SAF SMG", eHM3SMG_FamaeSAF_01, LOADOUT_KIND_SMG, "SMG_FamaeSAF_01" },
    { "TMP", eHM3SMG_SteyrTMP_01, LOADOUT_KIND_SMG, "SMG_SteyrTMP_01" },
    { "Shotgun", eHM3Rifle_Remington_01, LOADOUT_KIND_SHOTGUN, "Rifle_Remington_01" },
    { "Air Rifle", eHM3Rifle_Airrifle_Tranquilizer_01, LOADOUT_KIND_SNIPER, "Rifle_Airrifle_Tranquilizer_01" },
    { "Elephant Rifle", eHM3Rifle_Enfield_01, LOADOUT_KIND_SNIPER, "Rifle_Enfield_01" },
    { "FN-2000", eHM3Rifle_FN2000_01, LOADOUT_KIND_ASSAULT, "Rifle_FN2000_01" },
    { "M14", eHM3Rifle_M14_01, LOADOUT_KIND_ASSAULT, "Rifle_M14_01" },
    { "SG552", eHM3Rifle_SG552_01, LOADOUT_KIND_ASSAULT, "Rifle_SG552_01" },
    { "Kazo TRG", eHM3SniperRifle_SakoTRG_01, LOADOUT_KIND_SNIPER, "SniperRifle_SakoTRG_01" },
    { "Dragunov SVD", eHM3SniperRifle_Dragunov_01, LOADOUT_KIND_SNIPER, "SniperRifle_Dragunov_01" },
    { "Browning Sniper", eHM3SniperRifle_Browning_01, LOADOUT_KIND_SNIPER, "SniperRifle_Browning_01" },
};

// A gun slot's choices, each 0 for None, a custom weapon as CUSTOM + its index
// in weapons, or a collected one as its index in extraWeapons.
enum {
    CUSTOM = 1000,
    MAX_GUN_OPTIONS = 24
};
static int gunOptions[LOADOUT_GUN_SLOTS][MAX_GUN_OPTIONS];
static int gunOptionCount[LOADOUT_GUN_SLOTS];
static int gunChoice[LOADOUT_GUN_SLOTS]; // Index in gunOptions; zero means None.
static uint64 equipmentMask;

// The slot a kind of weapon goes in: the game allows one of each
// ZHM3ItemTool::GetItemCategory in the suitcase (GUN, SMG, NONCONCEALABLE).
static int GunSlotOfKind(int kind)
{
    return kind == LOADOUT_KIND_PISTOL ? LOADOUT_GUN_PISTOL : (kind == LOADOUT_KIND_SMG ? LOADOUT_GUN_SMG : LOADOUT_GUN_LARGE);
}

static void BuildGunOptions()
{
    if (gunOptionCount[0])
        return;
    for (int slot = 0; slot < LOADOUT_GUN_SLOTS; ++slot) {
        int &count = gunOptionCount[slot];
        gunOptions[slot][count++] = 0;
        for (int i = 0; i < IM_ARRAYSIZE(weapons) && count < MAX_GUN_OPTIONS; ++i) {
            if (GunSlotOfKind(weapons[i].kind) == slot)
                gunOptions[slot][count++] = CUSTOM + i;
        }
        for (int i = 1; i < IM_ARRAYSIZE(extraWeapons) && count < MAX_GUN_OPTIONS; ++i) {
            if (GunSlotOfKind(extraWeapons[i].kind) == slot)
                gunOptions[slot][count++] = i;
        }
    }
}

static int GunOption(int slot, int option)
{
    BuildGunOptions();
    if (slot < 0 || slot >= LOADOUT_GUN_SLOTS || option < 0 || option >= gunOptionCount[slot])
        return 0;
    return gunOptions[slot][option];
}

static EHM3ItemType GunOptionItem(int value)
{
    return value >= CUSTOM ? weapons[value - CUSTOM].item : extraWeapons[value].item;
}

// The slot and choice holding an item, or false.
static bool FindGunOption(int item, int *pSlot, int *pOption)
{
    BuildGunOptions();
    for (int slot = 0; slot < LOADOUT_GUN_SLOTS; ++slot) {
        for (int option = 1; option < gunOptionCount[slot]; ++option) {
            if (GunOptionItem(gunOptions[slot][option]) == item) {
                *pSlot = slot;
                *pOption = option;
                return true;
            }
        }
    }
    return false;
}

// Packs item in its slot unless the slot already holds a weapon.
static void PackGunIfFree(int item)
{
    int slot = 0;
    int option = 0;
    if (item != eHM3NoType && FindGunOption(item, &slot, &option) && gunChoice[slot] == 0)
        gunChoice[slot] = option;
}
static const char *const equipmentNames[] = {
    "Painkillers", "7x50 zoom binoculars", "Improved lockpick", "Kevlar vest",
    "Enhanced detonator", "Adrenaline", "Flak vest", "Extra mine",
    "Cratt Schultz lockpick", "Foil-padded suitcase", "Flexible flak vest"
};

static ZItemUpgrades &Catalogue()
{
    static ZItemUpgrades s_Catalogue;
    return s_Catalogue;
}

static void PackWeapon(ZLevelLinking *level, const Weapon &weapon)
{
    sSuitcaseItem item;
    if (level->GetAvailableItem(weapon.item, item) < 0)
        return;
    item.lUpgradeMask = weapon.selected;
    item.lUpgradesAvailable |= weapon.selected;
    level->AddAvailableItem(item, true);
    if (weapon.item == eHM3CustomHardballer && (weapon.selected & Bit(UT_DualAction))) {
        // The briefing packs the dual pickup so inventory creates both pistols.
        item.ItemType = eHM3CustomHardballerPickup;
        item.bInSuitcase = true;
        level->AddAvailableItem(item, true);
    } else {
        level->PutItemInSuitcase(weapon.item);
    }
}
} // namespace

// The launcher's Quick Play screen shows the loadout as cards (launchersdl.cpp).
int LoadoutGunOptionCount(int slot)
{
    BuildGunOptions();
    return slot >= 0 && slot < LOADOUT_GUN_SLOTS ? gunOptionCount[slot] : 0;
}

const char *LoadoutGunOptionName(int slot, int option)
{
    const int value = GunOption(slot, option);
    return value >= CUSTOM ? weapons[value - CUSTOM].name : extraWeapons[value].name;
}

int LoadoutGunOptionKind(int slot, int option)
{
    const int value = GunOption(slot, option);
    return value >= CUSTOM ? weapons[value - CUSTOM].kind : extraWeapons[value].kind;
}

const char *LoadoutGunOptionModel(int slot, int option)
{
    const int value = GunOption(slot, option);
    return value >= CUSTOM ? weapons[value - CUSTOM].model : extraWeapons[value].model;
}

int LoadoutGunOptionWeapon(int slot, int option)
{
    const int value = GunOption(slot, option);
    return value >= CUSTOM ? value - CUSTOM : -1;
}

unsigned long long LoadoutGunOptionUpgrades(int slot, int option)
{
    const int weapon = LoadoutGunOptionWeapon(slot, option);
    return weapon >= 0 ? weapons[weapon].selected : 0;
}

int *LoadoutGun(int slot)
{
    return &gunChoice[SDL_clamp(slot, 0, LOADOUT_GUN_SLOTS - 1)];
}

int LoadoutUpgradeCount(int weapon)
{
    return weapons[weapon].count;
}

const char *LoadoutUpgradeName(int weapon, int upgrade)
{
    return weapons[weapon].upgrades[upgrade].name;
}

bool LoadoutUpgradeOn(int weapon, int upgrade)
{
    return (weapons[weapon].selected & Bit(weapons[weapon].upgrades[upgrade].type)) != 0;
}

void LoadoutSetUpgrade(int weapon, int upgrade, bool enabled)
{
    Weapon &item = weapons[weapon];
    const WeaponUpgrade &option = item.upgrades[upgrade];
    uint64 bit = Bit(option.type);
    if (enabled) {
        item.selected &= ~option.excludes;
        item.selected |= bit;
        if (option.prerequisite != UT_Dummy)
            item.selected |= Bit(option.prerequisite);
    } else {
        item.selected &= ~bit;
    }
    for (int j = 0; j < item.count; ++j) {
        const WeaponUpgrade &other = item.upgrades[j];
        // Some exclusions are listed on only one of the two scene objects.
        if ((enabled && (other.excludes & bit)) || (other.prerequisite != UT_Dummy && !(item.selected & Bit(other.prerequisite))))
            item.selected &= ~Bit(other.type);
    }
}

void LoadoutSetAllUpgrades(int weapon, bool enabled)
{
    weapons[weapon].selected = 0;
    if (!enabled)
        return;
    // Enabling top-to-bottom lets the lower option win any conflict.
    for (int i = 0; i < weapons[weapon].count; ++i)
        LoadoutSetUpgrade(weapon, i, true);
}

int LoadoutEquipmentCount()
{
    return Catalogue().GetSize();
}

const char *LoadoutEquipmentName(int index)
{
    return equipmentNames[index];
}

bool LoadoutEquipmentOn(int index)
{
    return (equipmentMask & (uint64(1) << Catalogue().GetUpgrade(index)->iBitShift)) != 0;
}

void LoadoutSetEquipment(int index, bool enabled)
{
    const ZItemUpgrades::SItemUpgrade &option = *Catalogue().GetUpgrade(index);
    const uint64 bit = uint64(1) << option.iBitShift;
    equipmentMask &= ~bit;
    if (!enabled)
        return;
    // Only one model of a vest or lockpick can be worn or carried.
    for (int j = 0; j < Catalogue().GetSize(); ++j) {
        const ZItemUpgrades::SItemUpgrade &other = *Catalogue().GetUpgrade(j);
        if (other.eItemType == option.eItemType)
            equipmentMask &= ~(uint64(1) << other.iBitShift);
    }
    equipmentMask |= bit;
}

void LoadoutSetAllEquipment(bool enabled)
{
    equipmentMask = 0;
    if (!enabled)
        return;
    // Enabling top-to-bottom lets the lower vest/lockpick win any conflict.
    for (int i = 0; i < LoadoutEquipmentCount(); ++i)
        LoadoutSetEquipment(i, true);
}

void ApplyLauncherLoadout(ZLevelLinking *level)
{
    for (int slot = 0; slot < LOADOUT_GUN_SLOTS; ++slot) {
        const int value = GunOption(slot, gunChoice[slot]);
        if (value >= CUSTOM) {
            PackWeapon(level, weapons[value - CUSTOM]);
        } else if (value > 0) {
            // A collected weapon, made available and packed.
            sSuitcaseItem item;
            item.set(extraWeapons[value].item, 0, 0, 0, true);
            level->AddAvailableItem(item, true);
        }
    }

    for (int i = 0; i < Catalogue().GetSize(); ++i) {
        const ZItemUpgrades::SItemUpgrade &option = *Catalogue().GetUpgrade(i);
        const uint64 bit = uint64(1) << option.iBitShift;
        sSuitcaseItem item;
        if (!(equipmentMask & bit) || level->GetAvailableItem(option.eItemType, item) < 0)
            continue;
        item.lUpgradeMask |= bit;
        item.lUpgradesAvailable |= bit;
        level->AddAvailableItem(item, true);
        // The lockpick timer reads the suitcase entry. The lined case is a
        // profile flag on the sniper case. GiveDefaultWeapons packs the rest.
        if (option.eItemType == eHM3Lockpick)
            level->PutItemInSuitcase(option.eItemType);
    }
}

// A loadout as one line of text for the launcher's saved slots
// (launcher.loadouts in obm.config.json), comma separated: v2, the pistol's, the
// SMG's and the large weapon's item (EHM3ItemType, 0 for none), each custom
// weapon's upgrade mask and the equipment mask.
void LoadoutToText(char *pszText, int lSize)
{
    SDL_snprintf(pszText, lSize, "v2");
    for (int slot = 0; slot < LOADOUT_GUN_SLOTS; ++slot) {
        const int value = GunOption(slot, gunChoice[slot]);
        const size_t lUsed = SDL_strlen(pszText);
        SDL_snprintf(pszText + lUsed, lSize - lUsed, ",%d", value ? static_cast<int>(GunOptionItem(value)) : 0);
    }
    for (int i = 0; i < IM_ARRAYSIZE(weapons); ++i) {
        const size_t lUsed = SDL_strlen(pszText);
        SDL_snprintf(pszText + lUsed, lSize - lUsed, ",%llx", static_cast<unsigned long long>(weapons[i].selected));
    }
    const size_t lUsed = SDL_strlen(pszText);
    SDL_snprintf(pszText + lUsed, lSize - lUsed, ",%llx", static_cast<unsigned long long>(equipmentMask));
}

// An empty or unreadable line is an empty loadout. A line saved before v2
// (the Silverballer, a briefcase weapon, the upgrade and equipment masks and
// an extra weapon) keeps its custom weapons, and the extra weapon when its
// slot is free.
void LoadoutFromText(const char *pszText)
{
    for (int slot = 0; slot < LOADOUT_GUN_SLOTS; ++slot)
        gunChoice[slot] = 0;
    equipmentMask = 0;
    for (int i = 0; i < IM_ARRAYSIZE(weapons); ++i)
        weapons[i].selected = 0;
    if (!pszText || !pszText[0])
        return;
    char *pszEnd = 0;
    if (pszText[0] == 'v' && pszText[1] == '2') {
        pszEnd = const_cast<char *>(pszText + 2);
        for (int slot = 0; slot < LOADOUT_GUN_SLOTS && *pszEnd == ','; ++slot) {
            const int item = static_cast<int>(SDL_strtol(pszEnd + 1, &pszEnd, 10));
            int found = 0;
            int option = 0;
            if (item != eHM3NoType && FindGunOption(item, &found, &option) && found == slot)
                gunChoice[slot] = option;
        }
        for (int i = 0; i < IM_ARRAYSIZE(weapons) && *pszEnd == ','; ++i)
            weapons[i].selected = SDL_strtoull(pszEnd + 1, &pszEnd, 16);
        if (*pszEnd == ',')
            equipmentMask = SDL_strtoull(pszEnd + 1, &pszEnd, 16);
        return;
    }
    const bool carrySilverballer = SDL_strtol(pszText, &pszEnd, 10) != 0;
    if (carrySilverballer)
        PackGunIfFree(weapons[0].item);
    if (*pszEnd != ',')
        return;
    const int longGun = static_cast<int>(SDL_strtol(pszEnd + 1, &pszEnd, 10));
    if (longGun > 0 && longGun < IM_ARRAYSIZE(weapons))
        PackGunIfFree(weapons[longGun].item);
    for (int i = 0; i < IM_ARRAYSIZE(weapons) && *pszEnd == ','; ++i)
        weapons[i].selected = SDL_strtoull(pszEnd + 1, &pszEnd, 16);
    if (*pszEnd == ',')
        equipmentMask = SDL_strtoull(pszEnd + 1, &pszEnd, 16);
    if (*pszEnd == ',') {
        const int extra = static_cast<int>(SDL_strtol(pszEnd + 1, &pszEnd, 10));
        if (extra > 0 && extra < IM_ARRAYSIZE(extraWeapons))
            PackGunIfFree(extraWeapons[extra].item);
    }
}
