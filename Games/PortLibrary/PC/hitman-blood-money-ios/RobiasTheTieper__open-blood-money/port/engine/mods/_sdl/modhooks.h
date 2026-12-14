#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODHOOKS_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODHOOKS_H

#include "openblood/engine_types.h"
#include <stddef.h>

// What the port's versions of game functions tell the Lua mod runtime
// (modlua.cpp, docs/modding/README.md). The game source has no calls to them: the
// port replaces the game functions concerned (port/overrides.json,
// docs/development/port/overrides.md).

class ZScriptC;
struct _SCRIPTIMPORTS;
typedef _SCRIPTIMPORTS SCRIPTIMPORT;
struct _sDifficultySettings;

// The vanilla HUD elements a mod can hide (obm.hud.set_vanilla_visible).
enum EModHudElement {
    MOD_HUD_HEALTH = 0,
    MOD_HUD_WEAPON = 1,
    MOD_HUD_COMPASS = 2,
    MOD_HUD_CROSSHAIR = 3,
    MOD_HUD_INFO = 4,
    MOD_HUD_ACTIONS = 5,
    MOD_HUD_RATING = 6,
    MOD_HUD_COUNT = 7
};

bool PortModHudElementHidden(int32 lElement);

// obm.map: an icon or label a mod put on the pause map, drawn after the game's
// own (CIngameMap::UpdateIconPositions, modluamap.cpp). An icon (lIcon, a
// CMapObject::EIconType) stands at rGeom; a label (szText) stands at vPos when
// bHasPos, else at rGeom, and rGeom decides the map (floor) it shows on.
struct SModMapEntry {
    bool bOverride;
    bool bLabel;
    bool bHasPos;
    REF rGeom;
    uint32 lIcon;
    uint32 lColor;
    float vPos[3];
    char szText[128];
};

// The entries in the order they were added, and how many there are.
uint32 PortModMapIcon(REF rGeom, uint32 lIcon);
int32 PortModMapEntries(const SModMapEntry **ppEntries);

// A string a mod set in the scene's locale table (obm.mission.add_objective,
// modluaobjectives.cpp), as ResourceCollection::Lookup returns one: a pointer
// to its flags byte, the text after it. 0 when no mod set the key.
char *PortModLocaleLookup(const char *pszKey);

void PortModOnActorKilled(REF rActor);
// ZHM3LevelControl::WeaponUsed: the weapon a death is credited to.
void PortModOnWeaponUsed(REF rWeapon, REF rVictim);
void PortModOnWeaponFired(REF rWeapon);
// A gun not held by 47 fired a round (actor_fired).
void PortModOnActorFired(REF rShooter, REF rWeapon);
// A bomb or an explosive object went off at pPos with that reach (explosion).
void PortModOnExplosion(const float *pPos, float fRadius, REF rObject);
void PortModOnPlayerDamaged(float fDamage, REF rSource);
void PortModNoteDamageSource(REF rActor, REF rSource);
void PortModOnActorDamaged(REF rActor, float fDamage, bool bByHitman);
void PortModOnBodyFound(REF rBody, REF rFinder);
// 47 carried out a menu entry: eAction is its ZHM3ActionControl::EHM3Action, or
// -1 with eActionType the ZAction's EActionType (a pickup, a change of clothes).
void PortModOnActionPerformed(int32 eAction, int32 eActionType, REF rObject);
// True when a gamemode with custom mission rules takes over the outcome.
bool PortModSuppressMissionOutcome(bool bFailed, const char *pszReason);
void PortModApplyDifficulty(_sDifficultySettings *pSettings);
char *PortModSaveDataText();
void PortModOnGameLoading(int32 lSlot, const char *pText, size_t lSize);
void PortModOnGameSaved(int32 lSlot);

// The scene scripts: a script finished loading, its scheduled update is due
// (true when a Lua replacement or a disabled script consumed it), a message
// arrived (false when Lua consumed it), and the scene's script library is about
// to be unloaded.
void PortModScriptLoaded(ZScriptC *pScript, const char *pszScriptName, const SCRIPTIMPORT *pImports, const char *pDataBlock);
bool PortModScriptUpdate(ZScriptC *pScript);
bool PortModScriptOnMessage(ZScriptC *pScript, uint16 lMsg, void *pData);
void PortModScriptsUnloaded();

// The Lua intercepts (obm.intercept, modluaintercept.cpp): the game asks the mods
// before it applies damage, raises suspicion, picks up, changes clothes or credits
// a kill. Each one costs nothing while no mod intercepts it.
class ZHM3Actor;

// Who credits a kill (the kill intercept).
enum EModKillCredit {
    MOD_KILL_PLAYER = 0,
    MOD_KILL_ACCIDENT = 1,
    MOD_KILL_OTHER = 2
};

// A damage message on its way to an actor's script: who sent it and of what kind,
// for the damage the script then takes (zmsg_actordamage).
void PortModNoteActorDamageMessage(REF rTarget, const void *pMessage);
// False cancels the damage; otherwise *pfDamage is what to take.
bool PortModInterceptActorDamage(ZHM3Actor *pActor, float *pfDamage);
bool PortModInterceptPlayerDamage(float *pfDamage, REF rSource, int32 eKind);
// Whether a mod made this actor ignore damage (obm.ai.set_invulnerable).
bool PortModActorInvulnerable(REF rActor);
// How much of 47's disguise this observer sees through this tick.
float PortModInterceptSuspicion(REF rObserver, float fLoss);
// False keeps 47 from picking the item up, or from putting on the outfit.
bool PortModInterceptPickup(REF rItem);
bool PortModInterceptDisguise(REF rOutfit, REF rFrom);
// The credit a kill gets (an EModKillCredit).
int32 PortModInterceptKill(REF rActor, int32 eCredit);

#endif
