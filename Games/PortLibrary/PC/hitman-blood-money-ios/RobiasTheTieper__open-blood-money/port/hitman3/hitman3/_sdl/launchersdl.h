#ifndef OPENBLOOD_PORT_HITMAN3_HITMAN3__SDL_LAUNCHERSDL_H
#define OPENBLOOD_PORT_HITMAN3_HITMAN3__SDL_LAUNCHERSDL_H

#include <SDL3/SDL.h>

// The window shown when the game starts without a game path on the command line:
// Play, Quick Play, Contracts, Mods and Settings. Returns true to play
// LauncherGameSource(); the game then keeps the launcher's window.
bool LauncherRun();
void LauncherRequestReturn();

// The launcher's settings over the game, which the game's Options entries open
// in place of its own options menus. GpuOpen gives them the game's device and
// window; the frame draws them after the game's picture. While they are open,
// and until the key or button that closed them is let go, the game reads no
// input (LauncherSettingsTakesInput). Closing them saves the settings and gives
// the game those it took at startup (the volumes, subtitles, bindings, dead
// zone, frame rate limit, vertical sync and draw distance).
void LauncherSettingsInitialize(SDL_GPUDevice *pDevice, SDL_Window *pWindow, SDL_GPUTextureFormat Format);
void LauncherSettingsShutdown();
// False when they cannot be shown (no window), for the game's own menu.
bool LauncherSettingsOpen();
bool LauncherSettingsIsOpen();
bool LauncherSettingsTakesInput();
// True for the input events they take from the game.
bool LauncherSettingsProcessEvent(const SDL_Event &Event);
void LauncherSettingsBeginFrame();
void LauncherSettingsRender(SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pTarget);

class ZLevelLinking;
void ApplyLauncherLoadout(ZLevelLinking *level);

// The mission page's loadout (launcherloadoutsdl.cpp), packed as the game's
// briefing packs the suitcase: one weapon of each kind it counts (a pistol, an
// SMG and a large weapon, ZHM3ItemTool::MaxNumOfItem), each a custom weapon
// with its upgrades or a collected one, and the equipment upgrades.
enum ELoadoutGunSlot {
    LOADOUT_GUN_PISTOL = 0,
    LOADOUT_GUN_SMG,
    LOADOUT_GUN_LARGE,
    LOADOUT_GUN_SLOTS
};
// What kind of weapon it is.
enum ELoadoutWeaponKind {
    LOADOUT_KIND_PISTOL = 0,
    LOADOUT_KIND_SMG,
    LOADOUT_KIND_ASSAULT,
    LOADOUT_KIND_SHOTGUN,
    LOADOUT_KIND_SNIPER
};
// A gun slot's choices: None (0), then its custom weapons, then the collected
// ones (ZLevelLinking::IsItemAllowedAvailable).
int LoadoutGunOptionCount(int slot);
const char *LoadoutGunOptionName(int slot, int option);
// The choice's ELoadoutWeaponKind, or -1 for None.
int LoadoutGunOptionKind(int slot, int option);
// The choice's model in the hideout's weapon library, for its picture
// (LauncherModelWeaponPicture); 0 for None.
const char *LoadoutGunOptionModel(int slot, int option);
// The custom weapon a choice is, for its upgrades below, or -1.
int LoadoutGunOptionWeapon(int slot, int option);
// The choice's upgrades taken, as a mask of 1 << EUpgradeType.
unsigned long long LoadoutGunOptionUpgrades(int slot, int option);
// The slot's choice.
int *LoadoutGun(int slot);
// A custom weapon's upgrades. Setting one applies its prerequisites and
// exclusions.
int LoadoutUpgradeCount(int weapon);
const char *LoadoutUpgradeName(int weapon, int upgrade);
bool LoadoutUpgradeOn(int weapon, int upgrade);
void LoadoutSetUpgrade(int weapon, int upgrade, bool enabled);
void LoadoutSetAllUpgrades(int weapon, bool enabled);
int LoadoutEquipmentCount();
const char *LoadoutEquipmentName(int index);
bool LoadoutEquipmentOn(int index);
void LoadoutSetEquipment(int index, bool enabled);
void LoadoutSetAllEquipment(bool enabled);
// The loadout as one line for a saved slot, and back.
void LoadoutToText(char *pszText, int lSize);
void LoadoutFromText(const char *pszText);
const char *LauncherQuickStartScene();
// Game data is recreated on scene changes. Only the first gets Play's profile.
const char *LauncherTakePlayProfile();
void LauncherApplyQuickStart(ZLevelLinking *pLevel);
// The notoriety Quick Play chose for the mission it started, when lLevel is
// that mission, else -1 (ZHM3LevelControl::PostInit2 rebuilds the rest).
int LauncherQuickStartNotoriety(int lLevel);
// Configures quick-start directly from CLI (--mission / --difficulty / --loadout / --contract)
// without opening the launcher window.
void LauncherSetCliQuickStart(int lMission, int lDifficulty, const char *pszLoadout, const char *pszContract);

// The PC installation folder or ZIP archive the launcher plays.
const char *LauncherGameSource();

// The launcher's text font (Barlow Medium, TrueType), for the in-game HUD
// elements the port draws itself.
const unsigned char *LauncherFontData(int *plSize);
// Barlow Condensed SemiBold: the launcher's titles and the HUD's labels.
const unsigned char *LauncherCondensedFontData(int *plSize);
// Barlow Condensed Bold: the HUD's heavy lettering.
const unsigned char *LauncherHeavyFontData(int *plSize);

#endif
