#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODLUASTATE_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODLUASTATE_H

// The Lua mod runtime's shared state and helpers, for its own source files:
// modlua.cpp (state, sandbox, loading, events, the frame loop),
// modluaworld.cpp (scene, world, player, mission, AI), modluapresentation.cpp
// (HUD, UI, camera, lights, audio, shaders, 3D drawing), modluagameplay.cpp
// (actions, ghosts, networking, projectiles, contracts), modluascripts.cpp
// (the scene script bridge and obm.api), modluagame.cpp, modluaequipment.cpp
// and modluamission.cpp (described below), modluainstinct.cpp and
// modluaconsole.cpp (the F12 console). docs/modding/README.md documents the
// Lua side.

#include "engine/mods/_sdl/modlua.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/mods/_sdl/modglb.h"
#include "engine/mods/_sdl/modnet.h"
#include "engine/mods/_sdl/modcontracts.h"
#include "engine/audio/soundengine/_sdl/soundsdl.h"
#include "engine/debug/_sdl/debugui.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/old/_sdl/skinmeshsdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/drawing/old/_sdl/highlightsdl.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/zstdlib/_sdl/scriptcallsdl.h"
#include "openblood/scriptlevel.h"
#include "engine/system/_sdl/portoverride.h"
#include "hitman3/levelcontrol/_sdl/levelcontrolportsdl.h"
#include "hitman3/gui/_sdl/osdportsdl.h"
#include "engine/enginedata/scene.h"
#include "engine/eventsbase/coli.h"
#include "engine/eventsbase/scriptc.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/zitem.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zscriptc.h"
#include "hitman3/background/doors.h"
#include "hitman3/background/securitycamera.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/gui/ingamemap.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/_sdl/hudstylesdl.h"
#include "hitman3/gui/_sdl/mapiconssdl.h"
#include "hitman3/gui/interestlevel.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/system/_sdl/settingssdl.h"
#include "hitman3/hitman3/hm3difficultysettings.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/rating.h"
#include "imgui.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

extern "C" {
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
}

class ZActionMenuBase;
class ZSoundObject;

extern ZEngineDataBase *g_pEngineData;
extern ZGameData *g_pGameData;
extern ZSysInterface *g_pSysInterface;

enum {
    MOD_LUA_MAX_MODS = MOD_MAX_COUNT + 1, // the mods plus the F12 console
    MOD_LUA_MAX_LISTENERS = 256,
    // The first character of an interceptor's listener name (obm.intercept).
    MOD_LUA_INTERCEPT_PREFIX = '?',
    MOD_LUA_MAX_MSG_HOOKS = 64,
    MOD_LUA_MAX_API_HOOKS = 64,
    MOD_LUA_MAX_REPLACED_SCRIPTS = 64,
    MOD_LUA_MAX_DISABLED_SCRIPTS = 64,
    MOD_LUA_MAX_COROUTINES = 128,
    MOD_LUA_MAX_SCENE_SCRIPTS = 1024,
    MOD_LUA_MAX_HUD_IMAGES = 32,
    MOD_LUA_MAX_ACTIONS = 32,
    MOD_LUA_MAX_GHOSTS = 16,
    MOD_LUA_MAX_GHOST_FRAMES = 3600,
    MOD_LUA_MAX_PATROLS = 32,
    MOD_LUA_MAX_PATROL_PTS = 12,
    MOD_LUA_WEATHER_PARTICLES = 180,
    MOD_LUA_MAX_AI_TAGS = 64,
    MOD_LUA_MAX_PROJECTILES = 32,
    MOD_LUA_CONSOLE_LINES = 32,
    // Each call from the engine into Lua may run this many VM instructions,
    // counting everything it calls (docs/modding/README.md, "Limits").
    MOD_LUA_INSTRUCTION_LIMIT = 500000,
    // The count hook fires every MOD_LUA_HOOK_STEP instructions.
    MOD_LUA_HOOK_STEP = 1000,
    // A callback that raises this many errors is switched off until reload.
    MOD_LUA_MAX_CALLBACK_ERRORS = 5,
    // Copies of strings passed to obm.api; freed with the scene's scripts.
    MOD_LUA_MAX_API_STRINGS = 256,
    // Windows, popups and disabled blocks obm.ui may have begun at once.
    MOD_LUA_UI_SCOPE_DEPTH = 32,
    // Debug overlay tabs mods add (obm.debug.add_tab).
    MOD_LUA_MAX_DEBUG_TABS = 16,
    // Frames of per-mod timings the debug overlay's Mods tab averages.
    MOD_LUA_PROFILE_FRAMES = 120,
    // Named callers (events, hooks) timed separately per mod.
    MOD_LUA_PROFILE_CONTEXTS = 12,
    MOD_LUA_PROFILE_DEPTH = 32,
    // The heap owner of allocations made outside any mod's code.
    MOD_LUA_HEAP_RUNTIME = MOD_LUA_MAX_MODS
};

// The Lua heap of all mods together.
const size_t MOD_LUA_HEAP_LIMIT = 256u * 1024u * 1024u;

// A Lua function the engine calls back, with the mod it belongs to. lRef is
// LUA_NOREF once the callback has been switched off.
struct SLuaCallback {
    char szModId[64];
    int lRef;
    int32 lErrors;
    // Registered by a level's mission (or by a callback of one): removed when
    // the mission unloads (modluamission.cpp).
    bool bLevel;
};

struct SModDynamicLight {
    bool bActive;
    bool bSurface;
    bool bSpot;
    char szId[32];
    float vPos[3];
    float vDir[3];
    float vColor[3];
    float fRadius;
    float fIntensity;
    float fConeCos;
};

struct SModAiTag {
    bool bActive;
    REF rActor;
    bool bEnforcer;
    bool bAlly;
    float fSuspicion;
};

struct SModProjectile {
    bool bActive;
    char szId[32];
    char szGlb[128];
    char szModId[64];
    float vPos[3];
    float vVel[3];
    float fGravity;
    float fBounce;
    float fRadius;
    float fLife;
    uint32 lRgb;
    int lOnHitRef;
    // Tells a slot's projectile from one spawned into it by its own on_hit.
    uint32 lSerial;
};

struct SModContextAction {
    bool bActive;
    char szId[48];
    char szLabel[96];
    char szModId[64];
    REF rGeom;
    float vPos[3];
    float fRadius;
    bool bEnabled;
    int32 lPriority;
    int32 lMod;
    int32 lBinding;
    float fHold;
    float fHeld;
    bool bFired;
    SDL_Scancode Key;
    SLuaCallback Callback;
};

bool ModFindBinding(lua_State *L, int lArg, int32 *plMod, int32 *plBinding);
const char *ModActionButton(const SModContextAction &A, bool *pbPad);

struct SGhostFrame {
    float fTime;
    float x, y, z;
};

struct SModGhost {
    bool bActive;
    char szId[48];
    char szLabel[64];
    uint32 lRgb;
    float vPos[3];
    float vPrevPos[3];
    float fYaw;
    float fStride;
    bool bHoldingGun;
    float fPlayTime;
    bool bLoop;
    bool bPlayback;
    SGhostFrame *pFrames;
    int32 lFrameCount;
};

struct SModPatrol {
    bool bActive;
    REF rActor;
    float avPoints[MOD_LUA_MAX_PATROL_PTS][3];
    float afWait[MOD_LUA_MAX_PATROL_PTS];
    int32 lPointCount;
    int32 lCurrent;
    float fWaitTimer;
    float fSpeed;
};

struct SWeatherParticle {
    float x;
    float y;
    float speed;
    float drift;
    float len;
};

struct SLuaHudImage {
    char szKey[192];
    SDL_GPUTexture *pTexture;
    int32 lWidth;
    int32 lHeight;
    // obm.hud.snapshot: the part of the game picture to copy (0 to 1 of its
    // width and height), taken at the start of the next frame.
    bool bSnapshot;
    bool bSnapPending;
    bool bSnapLevels;
    float afSnapRect[4];
    int32 lSnapMaxWidth;
    int32 lSnapMaxHeight;
};

struct SDifficultyOverride {
    bool bActive;
    bool bHas[36];
    sDifficultySettings Values;
};

struct SLuaListener {
    char szEvent[32];
    SLuaCallback Callback;
};

struct SLuaMessageHook {
    char szMsgName[64];
    // The message's id, resolved from the name when the table that has it is
    // installed: GetZMsgName knows no names of script messages (ids from 1024).
    ZMSG lMsgId;
    SLuaCallback Callback;
};

struct SLuaApiHook {
    const ScriptInterface *pInterface;
    char szScriptFilter[64];
    SLuaCallback Callback;
};

struct SLuaScriptReplacement {
    char szScriptName[96];
    SLuaCallback Table;
};

// Time spent in one named caller of a mod (an event, a hook), for the debug
// overlay's breakdown.
struct SLuaProfileContext {
    char szName[32];
    uint64 lFrameTicks;
    float fAverageMs;
};

// One mod's Lua side: its global environment, its require() cache and what
// it costs (the debug overlay's Mods tab).
struct SLuaModRecord {
    char szId[64];
    int lEnvRef;
    int lModulesRef;
    // This frame so far: performance-counter ticks spent in the mod's own Lua
    // (nested calls into other mods excluded) and calls from the engine.
    uint64 lFrameTicks;
    int32 lFrameCalls;
    float afHistoryMs[MOD_LUA_PROFILE_FRAMES];
    int32 alHistoryCalls[MOD_LUA_PROFILE_FRAMES];
    SLuaProfileContext aContexts[MOD_LUA_PROFILE_CONTEXTS];
    int32 lContextCount;
    int32 lErrors;
    // What the mod asks of game time and of the look input
    // (obm.time.set_scale, obm.input.set_look_scale): every mod's factor
    // multiplies the others'. bTimeScalePitch: the audio pitch follows its
    // time scale.
    float fTimeScale;
    bool bTimeScalePitch;
    float fLookScale;
};

// A tab of the debug overlay (F1) a mod draws with obm.ui (obm.debug.add_tab).
struct SLuaDebugTab {
    char szTitle[48];
    SLuaCallback Callback;
};

// Timing of nested calls: the mod and caller each level charges.
struct SLuaProfileLevel {
    int32 lMod;
    int32 lContext;
};

struct SLuaApiString {
    char *pszText;
};

struct SLuaDisabledScript {
    char szScriptName[96];
    REF rObject;
    bool bLevel;
};

struct SLuaCoroutineInstance {
    ZScriptC *pScript;
    REF rGeom;
    char szScriptName[96];
    char szModId[64];
    int lThreadRef;
    int lSelfRef;
    int lDefRef;
    float fWakeTime;
    bool bFinished;
    bool bLevel;
};

struct SLuaSceneScriptRecord {
    ZScriptC *pScript;
    REF rGeom;
    char szScriptName[96];
};

// The mission of the custom level being played: a Lua file named by the
// level's "mission" in mod.json, run in an environment of its own (whose
// globals fall back to the mod's) while the level's scene is loaded.
struct SLuaLevelMission {
    bool bLoaded;
    // The scene's scripts unloaded (a restart): the next load starts afresh.
    bool bScriptsUnloaded;
    // An unload asked for while Lua code was running.
    bool bUnloadPending;
    // The frame loop has fired scene_loaded for the mission's scene.
    bool bSceneSeen;
    char szLevelId[64];
    char szModId[64];
    char szScene[128];
    char szFile[160];
    int lEnvRef;
};

struct SModLuaState {
    lua_State *L;
    bool bInitialized;
    bool bInHudDraw;
    bool bCustomMissionRules;
    bool bSceneLoadedFired;
    char szLastScene[128];
    // The mod whose Lua code is running (set by ProtectedCall).
    char szCurrentModId[64];
    SLuaModRecord aMods[MOD_LUA_MAX_MODS];
    int32 lModCount;
    // The record of the mod whose code runs, or -1.
    int32 lCurrentMod;
    // Live Lua heap bytes by owner (a mod record, or MOD_LUA_HEAP_RUNTIME).
    size_t alHeapByMod[MOD_LUA_MAX_MODS + 1];
    // Exclusive timing of nested calls, and the history ring's next slot.
    SLuaProfileLevel aProfileStack[MOD_LUA_PROFILE_DEPTH];
    int32 lProfileDepth;
    uint64 lProfileStart;
    int32 lProfileFrame;
    // Ticks spent in all mods' Lua (for the runtime's own share) and in the
    // runtime's C++ around it.
    uint64 lLuaTicksTotal;
    uint64 lRuntimeFrameTicks;
    float afRuntimeHistoryMs[MOD_LUA_PROFILE_FRAMES];
    // The instruction budget of the call from the engine that is running.
    int32 lCallDepth;
    int32 lBudget;
    bool bBudgetExceeded;
    size_t lHeapBytes;
    // What obm.ui has begun in the running callback and not ended, innermost
    // last (EModUiScope); ModUiScopeUnwind ends what a callback left open.
    uint8 aUiScopes[MOD_LUA_UI_SCOPE_DEPTH];
    int32 lUiScopeDepth;
    SLuaApiString aApiStrings[MOD_LUA_MAX_API_STRINGS];
    int32 lApiStringCount;
    char szWarning[256];
    SLuaListener aListeners[MOD_LUA_MAX_LISTENERS];
    int32 lListenerCount;
    SLuaMessageHook aMsgHooks[MOD_LUA_MAX_MSG_HOOKS];
    int32 lMsgHookCount;
    SLuaApiHook aApiHooks[MOD_LUA_MAX_API_HOOKS];
    int32 lApiHookCount;
    SLuaScriptReplacement aReplacements[MOD_LUA_MAX_REPLACED_SCRIPTS];
    int32 lReplacementCount;
    SLuaDisabledScript aDisabled[MOD_LUA_MAX_DISABLED_SCRIPTS];
    int32 lDisabledCount;
    SLuaCoroutineInstance aCoroutines[MOD_LUA_MAX_COROUTINES];
    int32 lCoroutineCount;
    // True while a level mission's code runs: what it registers is removed
    // with the mission.
    bool bLevelScope;
    SLuaLevelMission LevelMission;
    SHudPicture HudPicture;
    ImDrawList *pHudDrawList;
    // Clip rectangles obm.hud.push_clip left pushed on pHudDrawList.
    int32 lHudClipDepth;
    bool abHudHidden[MOD_HUD_COUNT];
    SDL_GPUTexture *weaponIconTexture;
    SDL_FRect weaponIconUV;
    SLuaHudImage aHudImages[MOD_LUA_MAX_HUD_IMAGES];
    int32 lHudImageCount;
    SDifficultyOverride Difficulty;
    SModAtmosphere Atmosphere;
    SModShaderConfig Shader;
    float fTimeScale;
    float fFovScale;
    float fShakeIntensity;
    float fShakeTimer;
    bool bLightTint;
    float afLightTint[3];
    bool bBlackout;
    bool bFlashlight;
    float fFlashlightIntensity;
    int32 lWeatherType; // 0=none, 1=rain, 2=snow, 3=ash
    float fWeatherIntensity;
    bool bWeatherInit;
    SWeatherParticle aParticles[MOD_LUA_WEATHER_PARTICLES];
    char szDialogSpeaker[64];
    char szDialogText[256];
    float fDialogTimer;
    SModContextAction aActions[MOD_LUA_MAX_ACTIONS];
    int32 lNearestAction;
    SModGhost aGhosts[MOD_LUA_MAX_GHOSTS];
    bool bRecordingGhost;
    SGhostFrame *pRecFrames;
    int32 lRecCount;
    float fRecTimer;
    float fRecAccum;
    SModPatrol aPatrols[MOD_LUA_MAX_PATROLS];
    bool bUiVisible;
    bool bInUiDraw;
    // A mesh cache clear asked for while the frame was being drawn
    // (ModLuaModelsChanged), done at the next frame start.
    bool bMeshCachePending;
    SLuaDebugTab aDebugTabs[MOD_LUA_MAX_DEBUG_TABS];
    int32 lDebugTabCount;
    // The mods' bindings this frame, by ModManager index (obm.input.binding_*).
    bool aabBindingDown[MOD_MAX_COUNT][MOD_MAX_BINDINGS];
    bool aabBindingPressed[MOD_MAX_COUNT][MOD_MAX_BINDINGS];
    bool aabBindingReleased[MOD_MAX_COUNT][MOD_MAX_BINDINGS];
    // The gamepad's buttons this frame (obm.input.pad_down, pad_pressed).
    bool abPadDown[SDL_GAMEPAD_BUTTON_COUNT];
    bool abPadPressed[SDL_GAMEPAD_BUTTON_COUNT];
    // The product of the mods' time scales whose pitch follows them, and of
    // their look scales.
    float fPitchTimeScale;
    float fLookScale;
    // obm.time.pause: the mods hold the game paused, and whether it was before.
    bool bPausedByMods;
    bool bPauseWasPaused;
    // obm.camera.set_override with move_camera: the game's main camera itself
    // goes to the override, so rooms and visibility follow it.
    bool bCamRenderOnly;
    bool bCamOvMove;
    // obm.movies: skip_intros (-1 as the launcher says), and a skip asked for
    // during movie_start.
    int32 lSkipIntros;
    bool bInMovieStart;
    bool bSkipMovie;
    bool bInventoryReady;
    bool bMissionReady;
    bool bReloading;
    int32 lReadyFrames;
    float fSceneElapsed;
    bool abPrevKeys[SDL_SCANCODE_COUNT];
    bool abJustPressed[SDL_SCANCODE_COUNT];
    // The last main camera pose and the camera override
    bool bHasCamPose;
    float vCamPos[3];
    float mCamMat[9];
    bool bCamOverride;
    float vCamOvPos[3];
    float vCamOvTarget[3];
    float fCamOvFovScale;
    float fCamOvHorizontalFov;
    // Point and spot lights
    SModDynamicLight aDynLights[MOD_LUA_MAX_DYN_LIGHTS];
    // AI tags: enforcers, allies, suspicion
    SModAiTag aAiTags[MOD_LUA_MAX_AI_TAGS];
    // Projectiles
    SModProjectile aProjectiles[MOD_LUA_MAX_PROJECTILES];
    uint32 lProjectileSerial;
    // The F12 console, its Lua prompt and the contract creator draft
    bool bConsoleOpen;
    bool bPendingHotReload;
    bool bAutoSlowMoPitch;
    char szReplInput[256];
    char aszConsoleLog[MOD_LUA_CONSOLE_LINES][256];
    int32 lConsoleLogCount;
    char szContractDraftTitle[64];
    char aszContractDraftTargets[MOD_CONTRACT_MAX_TARGETS][96];
    int32 lContractDraftTargets;
    bool bContractDraftSuitOnly;
};

// The scene's scripts as they loaded. They belong to the engine, not to the
// Lua state, so they survive a hot reload; PortModScriptsUnloaded clears them.
struct SLuaSceneScripts {
    SLuaSceneScriptRecord aScripts[MOD_LUA_MAX_SCENE_SCRIPTS];
    int32 lCount;
};

extern SModLuaState g_ModLua;
extern SLuaSceneScripts g_ModLuaSceneScripts;
extern SDL_GPUDevice *g_pModLuaGpuDevice;

void ModLuaAddNamespace(lua_State *L, const char *pszName, const luaL_Reg *pFunctions);
void ModLuaRegisterWorld(lua_State *L);
void ModLuaRegisterPresentation(lua_State *L);
void ModLuaRegisterGameplay(lua_State *L);
void ModLuaRegisterScripts(lua_State *L);
// modluagame.cpp: bindings, pad and mouse input, pausing, the debug overlay's
// tabs, cheats, quick saves, movies, highlights and the rest of the API the
// built-in mods need.
void ModLuaRegisterGame(lua_State *L);
// obm.world and obm.player items, outfits and weapons (modluaequipment.cpp).
void ModLuaRegisterEquipment(lua_State *L);
void ModLuaRegisterObject(lua_State *L);
void ModLuaRegisterNav(lua_State *L);
const char *ModItemClassName(EHM3ItemType eType);
const char *ModOutfitName(REF rHmAs);
void ModPushItemIdentity(lua_State *L, ZGEOM *pItem);
void ModPushKillInfo(lua_State *L, ZHM3Actor *pActor);
void ModLuaEquipmentFrameBegin();
void ModLuaEquipmentReset();
// modluaactors.cpp: facing, animations and patrols that use the pathfinder;
// modluamusic.cpp: obm.music and sound emitters that follow objects;
// modluamap.cpp: the pause map's mod icons and labels (obm.map);
// modluaobjectives.cpp: objectives mods add (obm.mission.add_objective).
// Registered from ModLuaRegisterEquipment; their frames run from
// ModLuaControlFrame and they reset with ModLuaGameReset.
void ModLuaRegisterActors(lua_State *L);
void ModLuaRegisterMusic(lua_State *L);
void ModLuaRegisterMap(lua_State *L);
void ModLuaRegisterObjectives(lua_State *L);
void ModLuaObjectivesReset();
void ModLuaActorsFrame(float fDt);
void ModLuaActorsReset();
void ModLuaMusicFrame();
void ModLuaMusicReset();
void ModLuaMapReset();
// Turns 47 or a person to face fDegrees (0 faces +Z, 90 faces +X); false for
// other objects.
bool ModSetGeomYaw(ZGEOM *pGeom, float fDegrees);
// obm.ai.play_anim's lock: the actor's own script does not update.
bool ModLuaActorLocked(REF rActor);
// obm.ai.set_patrol with pathfind: false when all patrol slots are taken.
bool ModLuaSetPathPatrol(REF rActor, const float (*avPoints)[3], const float *afWait, int32 lCount, bool bRun);
void ModLuaClearPathPatrol(REF rActor);
// Recomputes the time and look scales from every mod's factors.
void ModLuaUpdateScales();
// Once a frame before the events: binding and pad edges, the frame's
// highlights cleared, the look scale applied.
void ModLuaGameFrameBegin();
// The scene went away / the runtime stops: pauses and overrides the mods held end.
void ModLuaGameReset();
void ModLuaGameShutdown();
// obm.mission.hold: once a frame after scene_loaded (locks 47, counts the
// timeout, runs the release fade), and how much of the black covers the game
// (0 to 1) under the mods' HUD.
void ModLuaHoldFrame();
float ModLuaHoldCover();
// modluamission.cpp: the mission standard library (obm.mission.define and
// helpers) and the level mission's lifetime.
void ModLuaRegisterMissionLibrary(lua_State *L);
// Loads the active custom level's mission when its scene is the one loading
// (and unloads a mission whose scene has gone). bSceneLoaded: called as the
// frame loop fires scene_loaded, so the mission belongs to the loaded scene.
void ModLuaLevelMissionEnsure(bool bSceneLoaded);
void ModLuaLevelMissionUnload();
// The loaded scene went away (after scene_unload): its mission goes with it.
void ModLuaLevelMissionSceneUnloaded();
// The scene's script module unloaded.
void ModLuaLevelMissionScriptsUnloaded();
SLuaModRecord *ModLuaCreateModEnvironment(lua_State *L, const char *pszModId);

ZHM3GameData *HM3Game();
// 47 (0 before the level has him).
ZHitman3 *ModHitman();
// The mod of this id when it is active (loaded and switched on), else 0.
const SModInfo *ModLuaFindActiveMod(const char *pszModId);
// The record of the mod whose Lua code is running, or 0.
inline SLuaModRecord *ModLuaCallerRecord()
{
    return g_ModLua.lCurrentMod >= 0 && g_ModLua.lCurrentMod < g_ModLua.lModCount ? &g_ModLua.aMods[g_ModLua.lCurrentMod] : 0;
}
// The vanilla HUD element of this name (obm.hud's "health", "weapon" and so
// on, ignoring case: an EModHudElement), or -1.
int32 ModHudElementIndex(const char *pszName);
// Calls pfnVisit for each sound the level's music controller plays: its music
// (bMusic true), then the music its emitters play (its other sources and its
// 3D music). False, with no calls, outside a level.
bool ModVisitMusicSounds(void (*pfnVisit)(ZSoundObject *pSound, bool bMusic, void *pContext), void *pContext);
// An action or pickup menu's entries in the order the player meets them, from
// the focused one (the first while the menu is closed): how many there are (0
// for a missing or disabled menu), and the object of the nth, which is 0 for
// Cancel, an entry without one and 47 himself.
uint32 ModActionMenuCount(ZActionMenuBase *pMenu);
ZGEOM *ModActionMenuObject(ZActionMenuBase *pMenu, uint32 n);
void SceneBaseName(const char *pszScene, char *pszOut, size_t lSize);
void LuaCallBegin();
void LuaCallEnd();
void ReportLuaError(const char *pszModId, const char *pszContext, const char *pszMsg);
bool ProtectedCall(lua_State *L, int nArgs, int nResults, const char *pszModId, const char *pszContext);
bool ProtectedCallError(lua_State *L, int nArgs, int nResults, const char *pszModId, const char *pszContext, char *pszError, size_t lErrorSize);
bool PushCallback(lua_State *L, const SLuaCallback &Callback);
void StoreCallback(lua_State *L, int lIndex, SLuaCallback *pCallback);
void ReleaseCallback(lua_State *L, SLuaCallback *pCallback);
bool CallCallback(lua_State *L, SLuaCallback *pCallback, int nArgs, int nResults, const char *pszContext);
ZBaseGeom *ModRefToBaseGeom(lua_Integer lRef);
ZGEOM *ModRefToGeom(lua_Integer lRef);
ZGEOM *CheckGeomArg(lua_State *L, int lArg);
inline bool ModIsFinite(double fValue)
{
    return !SDL_isnan(fValue) && !SDL_isinf(fValue);
}
// The number at pszKey of the table at lIndex, when it is one (a numeric string
// too, as lua_isnumber says): false, leaving *pOut alone, otherwise.
inline bool ModReadNumberField(lua_State *L, int lIndex, const char *pszKey, lua_Number *pOut)
{
    lua_getfield(L, lIndex, pszKey);
    const bool bOk = lua_isnumber(L, -1) != 0;
    if (bOk)
        *pOut = lua_tonumber(L, -1);
    lua_pop(L, 1);
    return bOk;
}
inline bool ModReadFloatField(lua_State *L, int lIndex, const char *pszKey, float *pfOut)
{
    lua_Number fValue = 0.0;
    const bool bOk = ModReadNumberField(L, lIndex, pszKey, &fValue);
    if (bOk)
        *pfOut = static_cast<float>(fValue);
    return bOk;
}
// luaL_checknumber and luaL_optnumber for values the engine keeps (scales,
// places, colours): NaN and infinities raise an argument error.
lua_Number ModCheckFinite(lua_State *L, int lArg);
lua_Number ModOptFinite(lua_State *L, int lArg, lua_Number fDefault);
void PushJsonToLua(lua_State *L, const SModJson *pJson);
SModJson *ModLuaDescribeJson(lua_State *L, int lIndex);
SModJson *ModLuaToJson(lua_State *L, int lIndex, bool *pbTooLarge);
void ModLuaRegisterTask(lua_State *L);
void ModLuaTasksFrame(float fDt);
void ModLuaTasksClear();
void ModLuaTasksClearLevel();
bool ModLuaMenuPauseMenuOpen();
bool ModLuaDevFreeCamHoldsPause();
void ModLuaRegisterText(lua_State *L);
void ModLuaRegisterSave(lua_State *L);
void ModLuaSaveFrame(bool bSceneLoaded);
void ModLuaRegisterDev(lua_State *L, SLuaModRecord *pConsole);
void ModLuaRegisterMenu(lua_State *L);
void ModLuaMenuFrame();
void ModLuaMenuSceneUnload();
void ModLuaMenuNoteOutcome(bool bFailed, const char *pszReason);
void ModLuaDevShutdown();
void ModLuaRegisterControl(lua_State *L);
void ModLuaControlFrame(float fDt);
void ModLuaControlReset();
const char *ActionTypeName(int32 eType);
void PromptText(const char *pszRaw, char *pszOut, size_t lOutSize);
void ModLuaDevFrame();
void ModLuaDevSceneUnload();
SLuaModRecord *FindModRecord(const char *pszModId);
bool LoadModChunk(lua_State *L, const char *pBuffer, size_t lSize, const char *pszChunkName, int lEnvIndex);
int LuaDevModSave(lua_State *L);
void FireEvent(const char *pszEvent, int nArgs);
// obm.intercept: whether any mod intercepts `pszName` in a loaded scene, and
// the call of each interceptor with the nArgs values on the stack. pfnResult
// sees each one's result at the top, with the arguments from lFirstArg below
// it (it may replace them for the next interceptor), and returns false to stop
// there. The arguments are popped.
bool ModInterceptActive(const char *pszName);
void FireIntercept(const char *pszName, int nArgs, bool (*pfnResult)(lua_State *L, int lFirstArg, void *pUser), void *pUser);
void ClearCoroutines();
void MoveGeomWorldPos(ZGEOM *pGeom, const float vPos[3]);
bool PerformWorldRaycast(const float vStart[3], const float vEnd[3],
    float vOutHit[3], float vOutNorm[3], float *pfOutDist,
    REF *prOutGeom, char *pszOutName, size_t lNameSize, bool *pbOutActor);
SModAiTag *FindOrAllocAiTag(REF rActor, bool bCreate);
CDoorBase *FindDoorEvent(ZGEOM *pG);
void PushDoor(lua_State *L, ZGEOM *pG, CDoorBase *pDoor);
void PushActorTable(lua_State *L, ZHM3Actor *pActor);
void PushOutfit(lua_State *L, ZHM3HmAs *pOutfit, ZHitman3 *pHitman);
// A room table, as obm.world.rooms() lists them (modluanav.cpp).
void PushRoom(lua_State *L, ZROOM *pRoom);
const char *SuspicionLevelName(int lLevel);
void ModLuaEventsFrame();
void ModLuaEventsReset();
void ModLuaInterceptReset();
int LuaAiSetInvulnerable(lua_State *L);
int LuaAiIsInvulnerable(lua_State *L);
ZSecurityCamera *FindCameraEvent(ZGEOM *pG);
int LuaMissionShowInfo(lua_State *L);
int LuaMissionShowWarning(lua_State *L);
void PortModHudShutdownGpu();
// Takes the pending obm.hud.snapshot copies from the last frame's picture;
// called at the start of the frame, between frames.
void ModLuaHudSnapshotsFrame();
bool ModLuaCameraAxes(float *pForward, float *pRight);
int32 ModLuaFindModIndex(const char *pszModId);
void ModLuaProfileEnter(int32 lMod, const char *pszContext);
void ModLuaProfileLeave();
// Times the runtime's own C++ in a scope, minus the Lua it calls.
struct SModLuaRuntimeTimer {
    uint64 lStart;
    uint64 lLuaBefore;
    SModLuaRuntimeTimer();
    ~SModLuaRuntimeTimer();
};
void ClearProjectiles(lua_State *L);
// The model replacements changed: drop the built meshes (now, or at the next
// frame start when called while the frame is drawn).
void ModLuaModelsChanged();
// The prop a projectile with a .glb is drawn as, named by its slot: the
// projectile's own id ("proj" by default) is not unique, and a prop of that
// name may be a mod's own.
void ModProjectilePropId(int32 lSlot, char *pszOut, size_t lSize);
// obm.ui's open windows, popups and disabled blocks (modluapresentation.cpp).
enum EModUiScope {
    MOD_UI_WINDOW = 1,
    MOD_UI_POPUP = 2,
    MOD_UI_DISABLED = 3
};
// Records a scope about to begin; raises a Lua error when MOD_LUA_UI_SCOPE_DEPTH
// are open.
void ModUiScopeBegin(lua_State *L, EModUiScope eScope);
// The innermost open window or popup (disabled blocks skipped), or 0.
int32 ModUiScopeContainer();
// Ends the innermost window or popup if it is of this kind, with the disabled
// blocks begun inside it; false (nothing ended) otherwise.
bool ModUiScopeEnd(EModUiScope eScope);
// Ends the innermost disabled block if it is innermost of all.
bool ModUiScopeEndDisabled();
// Ends what is open above lDepth (everything for 0), innermost first.
void ModUiScopeUnwind(int32 lDepth = 0);
void ReleaseApiStrings();
void ConsoleAddLog(const char *pszFmt, ...);
void DrawBuiltinModConsole();

#endif
