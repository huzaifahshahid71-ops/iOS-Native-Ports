// The level's music for Lua (obm.music: its state, playing a track, stopping
// it, holding off the action music) and mod sound emitters that follow an
// object (obm.audio.attach and detach).

#include "engine/mods/_sdl/modluastate.h"
#include "hitman3/levelcontrol/musiccontroller.h"

enum {
    // As many attachments as there are mod voices (soundsdl.cpp).
    MUSIC_MAX_ATTACHMENTS = 16,
    MUSIC_TRACK_COUNT = Audio::Definitions::Project::Music::LastEntry
};

// The tracks of Music::EType by number, without the enum's "e".
static const char *const s_apTrackNames[MUSIC_TRACK_COUNT] = {
    "Silence", "C02_Lounge", "Exploration", "Action3End", "AmbZone", "ClubHeaven", "ClubHell", "AmbientLight",
    "AmbientDark", "Apocalypse", "BeforeTheStorm", "Hunter", "HunterIntro", "Scary", "ScaryIntro", "ScaryNoIntro",
    "ScaryShort1", "ScaryShort2", "ScaryShort3", "Tosca", "MainTheme", "OperaPlayBackLong", "OperaSingerLong",
    "SecretInvasion", "SalsaShort", "M06PartySalsa", "M06PartyBlues", "M06PartyRock", "AmbientBeats", "SuspenseFast",
    "SuspenseSlow", "SniperSlow", "SniperFast", "HarpEnd", "HarpLoop", "HarpMixed", "M09_BallRoom",
    "M06PartySalsaRadio", "M06PartyBluesRadio", "M06PartyRockRadio", "ThemeInGame", "TomorrowNeverDies_Mix",
    "TomorrowNeverDies_Vocal", "TomorrowNeverDies_Music", "Funeral", "Ethnic_Mix2", "Elevator_EQ",
    "ClubHeavenMaster44Mix", "DeathSound", "Choir5", "Choir3", "Cello", "Ave_Maria", "Action3endElectronics", "Action5",
    "Action4", "Action3", "Action2", "Action1", "47MenuBounce", "SecretInvasionSuspense", "SecretInvasionSuspenseEnd",
    "Credits"
};

static ZMusicController *Music()
{
    ZHM3GameData *pGame = HM3Game();
    ZHM3LevelControl *pLevel = pGame ? pGame->GetLevelControl() : 0;
    return pLevel ? pLevel->GetMusicController() : 0;
}

static const char *ModeName(EMode eMode)
{
    switch (eMode) {
    case ZMC_LOCATION:
        return "location";
    case ZMC_ACTION:
        return "action";
    case ZMC_EVENT:
        return "event";
    case ZMC_IDLE:
        return "idle";
    default:
        return "";
    }
}

// obm.music.prevent_action: whether a mod holds the action music off, and the
// level's own setting from before, put back when the mod lets go.
static bool s_bPreventAction;
static bool s_bLevelPrevented;
static ZMusicController *s_pPreventedMusic;

// state(): nil outside a level, else { track, id, mode, playing, action }.
static int LuaMusicState(lua_State *L)
{
    ZMusicController *pMusic = Music();
    if (!pMusic) {
        lua_pushnil(L);
        return 1;
    }
    const int32 lTrack = static_cast<int32>(pMusic->GetCurrentMusic());
    lua_createtable(L, 0, 5);
    lua_pushstring(L, lTrack >= 0 && lTrack < MUSIC_TRACK_COUNT ? s_apTrackNames[lTrack] : "");
    lua_setfield(L, -2, "track");
    lua_pushinteger(L, lTrack);
    lua_setfield(L, -2, "id");
    lua_pushstring(L, ModeName(pMusic->GetMode()));
    lua_setfield(L, -2, "mode");
    lua_pushboolean(L, pMusic->Playing() ? 1 : 0);
    lua_setfield(L, -2, "playing");
    lua_pushboolean(L, pMusic->m_bLocationPreventsAction ? 0 : 1);
    lua_setfield(L, -2, "action");
    return 1;
}

// The track a name or number names, or -1.
static int32 TrackArg(lua_State *L, int lArg)
{
    if (lua_type(L, lArg) == LUA_TNUMBER) {
        const lua_Integer lTrack = luaL_checkinteger(L, lArg);
        return lTrack >= 0 && lTrack < MUSIC_TRACK_COUNT ? static_cast<int32>(lTrack) : -1;
    }
    const char *pszName = luaL_checkstring(L, lArg);
    for (int32 i = 0; i < MUSIC_TRACK_COUNT; i++) {
        if (SDL_strcasecmp(s_apTrackNames[i], pszName) == 0)
            return i;
    }
    return -1;
}

// play(track): the level plays the track as event music, as its scripts start
// one (ZHM3LevelControl::StartEventMusic).
static int LuaMusicPlay(lua_State *L)
{
    const int32 lTrack = TrackArg(L, 1);
    ZMusicController *pMusic = Music();
    if (!pMusic) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "no level music");
        return 2;
    }
    if (lTrack < 0) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "no such track");
        return 2;
    }
    // The tracks the level's sound definitions do not have are 0
    // (ZMusicController::AddMusic).
    if (!pMusic->m_Music[lTrack].m_lWaveIdx) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "the level has no such music");
        return 2;
    }
    if (!pMusic->EventMusic(static_cast<EType>(lTrack), 0)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "the event playlist is full");
        return 2;
    }
    lua_pushboolean(L, 1);
    return 1;
}

// stop([fade=2]): ends the music playing; the level chooses its next as usual.
static int LuaMusicStop(lua_State *L)
{
    const float fFade = static_cast<float>(ModOptFinite(L, 1, 2.0));
    ZMusicController *pMusic = Music();
    if (pMusic)
        pMusic->StopCurrentMusic(SDL_max(fFade, 0.0f));
    lua_pushboolean(L, pMusic ? 1 : 0);
    return 1;
}

// prevent_action(on): the tension no longer starts the action music.
static int LuaMusicPreventAction(lua_State *L)
{
    const bool bOn = lua_toboolean(L, 1) != 0;
    ZMusicController *pMusic = Music();
    if (!pMusic) {
        lua_pushboolean(L, 0);
        return 1;
    }
    if (bOn && !s_bPreventAction) {
        s_bLevelPrevented = pMusic->m_bLocationPreventsAction;
        s_bPreventAction = true;
        s_pPreventedMusic = pMusic;
        pMusic->PreventActionMode(true);
        pMusic->ExitActionModeAtOnce();
    } else if (!bOn && s_bPreventAction) {
        s_bPreventAction = false;
        pMusic->PreventActionMode(s_bLevelPrevented);
    }
    lua_pushboolean(L, 1);
    return 1;
}

// --- Sound emitters that follow an object ---

struct SEmitterAttachment {
    char szEmitter[64];
    REF rGeom;
};

static SEmitterAttachment s_aAttachments[MUSIC_MAX_ATTACHMENTS];

static bool Detach(const char *pszEmitter)
{
    bool bFound = false;
    for (SEmitterAttachment &Attachment : s_aAttachments) {
        if (Attachment.rGeom && SDL_strcmp(Attachment.szEmitter, pszEmitter) == 0) {
            SDL_zero(Attachment);
            bFound = true;
        }
    }
    return bFound;
}

// Moves the emitter to the object; false (and the attachment ends) when
// either has gone.
static bool Follow(SEmitterAttachment &Attachment)
{
    ZGEOM *pGeom = ModRefToGeom(Attachment.rGeom);
    float vPos[3] = { 0.0f, 0.0f, 0.0f };
    if (pGeom)
        pGeom->GetRootPoint(vPos);
    if (!pGeom || !SoundModSetEmitterPos(Attachment.szEmitter, vPos[0], vPos[1], vPos[2])) {
        SDL_zero(Attachment);
        return false;
    }
    return true;
}

// attach(emitter, ref): the named voice follows the object; ref 0 detaches.
static int LuaAudioAttach(lua_State *L)
{
    const char *pszEmitter = luaL_checkstring(L, 1);
    const REF rGeom = static_cast<REF>(luaL_checkinteger(L, 2));
    Detach(pszEmitter);
    if (!rGeom || !pszEmitter[0] || SDL_strlen(pszEmitter) >= sizeof(s_aAttachments[0].szEmitter)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    for (SEmitterAttachment &Attachment : s_aAttachments) {
        if (Attachment.rGeom)
            continue;
        SDL_strlcpy(Attachment.szEmitter, pszEmitter, sizeof(Attachment.szEmitter));
        Attachment.rGeom = rGeom;
        lua_pushboolean(L, Follow(Attachment) ? 1 : 0);
        return 1;
    }
    lua_pushboolean(L, 0);
    return 1;
}

static int LuaAudioDetach(lua_State *L)
{
    lua_pushboolean(L, Detach(luaL_checkstring(L, 1)) ? 1 : 0);
    return 1;
}

void ModLuaMusicFrame()
{
    for (SEmitterAttachment &Attachment : s_aAttachments) {
        if (Attachment.rGeom)
            Follow(Attachment);
    }
    // The level's locations set the action music's prevention as 47 moves
    // (ZMusicController::PreventActionMode); a mod's holds over them.
    ZMusicController *pMusic = s_bPreventAction ? Music() : 0;
    if (pMusic)
        pMusic->PreventActionMode(true);
}

void ModLuaMusicReset()
{
    SDL_zeroa(s_aAttachments);
    // The controller goes with the level; on a reload of the mods in a level
    // it gets the level's own setting back.
    const bool bLoaded = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded;
    ZMusicController *pMusic = s_bPreventAction && bLoaded ? Music() : 0;
    if (pMusic && pMusic == s_pPreventedMusic)
        pMusic->PreventActionMode(s_bLevelPrevented);
    s_bPreventAction = false;
    s_bLevelPrevented = false;
    s_pPreventedMusic = 0;
}

static const luaL_Reg s_aObmMusicFunctions[] = {
    { "state", LuaMusicState },
    { "play", LuaMusicPlay },
    { "stop", LuaMusicStop },
    { "prevent_action", LuaMusicPreventAction },
    { 0, 0 }
};

static const luaL_Reg s_aObmAudioAttachFunctions[] = {
    { "attach", LuaAudioAttach },
    { "detach", LuaAudioDetach },
    { 0, 0 }
};

void ModLuaRegisterMusic(lua_State *L)
{
    ModLuaAddNamespace(L, "music", s_aObmMusicFunctions);
    ModLuaAddNamespace(L, "audio", s_aObmAudioAttachFunctions);
}
