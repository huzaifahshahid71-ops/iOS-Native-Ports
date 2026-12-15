// Level missions: a custom level's mission logic in Lua (docs/modding/levels/mission-script.md).
//
// A level entry in mod.json may name a Lua file as its "mission". The file runs
// only while that level's scene is loaded: it is loaded with the scene's first
// script (so a script replacement it registers applies to the scene), in an
// environment of its own whose globals fall back to the mod's, and everything
// it or its callbacks register (listeners, message and API hooks, script
// replacements and disabled scripts) is removed when the scene goes. The
// standard library below (obm.mission.define and helpers) turns a table of
// targets, exits, objectives and events into the listeners a mission needs.

#include "engine/mods/_sdl/modluastate.h"

// --- The standard library ---
//
// Lua source, loaded once into the template environment; every mod's obm.mission
// gets its functions. It only uses the public obm API, so a mission that needs
// something it does not do can do it itself.

static const char s_szMissionLibrary[] = R"LUA(
local M = {}
local Mission = {}
Mission.__index = Mission

local MAX_TARGETS = 8      -- ZHM3BriefingControl keeps eight objective bits
local TARGET_SLOTS = 6     -- ZHM3LevelControl::m_arTargets

local function log(fmt, ...)
  obm.log("mission: " .. string.format(fmt, ...))
end

local function lower(s) return string.lower(tostring(s or "")) end

local function list(value)
  if value == nil or value == false then return {} end
  if type(value) ~= "table" then return { value } end
  if value[1] == nil and next(value) ~= nil then return { value } end
  return value
end

-- The ref of an actor named `name`: the name obm.world.actors() reports (an
-- actor called Ground takes its group's name), else an object of that name or
-- path that is an actor, else that path's Ground child.
function M.actor(name)
  if type(name) == "number" then return name end
  local key = lower(name)
  for _, a in ipairs(obm.world.actors() or {}) do
    if lower(a.name) == key then return a.ref end
  end
  local ref = obm.world.ref(name)
  if ref and obm.world.actor(ref) then return ref end
  if string.find(name, "\\", 1, true) then
    ref = obm.world.ref(name .. "\\Ground")
    if ref and obm.world.actor(ref) then return ref end
  end
  return nil
end

-- The ref of an object by exact name or scene path.
function M.object(name)
  if type(name) == "number" then return name end
  if name == nil or name == "" then return nil end
  return obm.world.ref(name)
end

-- The folder of the running level's mission file ("levels/x"), or "".
function M.dir()
  local info = obm.level.info()
  local file = info and info.mission or ""
  return string.match(file, "^(.*)/[^/]*$") or ""
end

-- Plays a sound: a WAV path (relative to the mission's folder, then to the
-- mod), or { file, at = object, pos = {x, y, z}, range, volume, loop }, or
-- { scene = packed Sound index of the scene's .SND, at = object }.
function M.play(sound)
  if type(sound) == "string" then sound = { file = sound } end
  if sound.scene then
    local at = sound.at and M.object(sound.at)
    local source
    if at then source = obm.api.Audio__Playsound3D(sound.scene, at)
    else source = obm.api.Audio__Playsound2D(sound.scene) end
    log("scene sound %x started as %x", sound.scene, source or 0)
    return source
  end
  local x, y, z
  if sound.at then
    local ref = M.object(sound.at)
    if ref then x, y, z = obm.world.get_pos(ref) end
    if not x then obm.warn("mission: no object " .. tostring(sound.at) .. " to play " .. tostring(sound.file) .. " at") end
  elseif sound.pos then
    x, y, z = sound.pos[1], sound.pos[2], sound.pos[3]
  end
  local paths = {}
  local dir = M.dir()
  if dir ~= "" then paths[#paths + 1] = dir .. "/" .. sound.file end
  paths[#paths + 1] = sound.file
  for _, path in ipairs(paths) do
    local ok
    if x then ok = obm.audio.play_3d(path, x, y, z, sound.range or 2500, sound.volume or 1.0, sound.loop or false)
    else ok = obm.audio.play(path, sound.volume or 0.85, sound.loop or false) end
    if ok then
      if x then log("sound %s started at %.0f %.0f %.0f", path, x, y, z) else log("sound %s started", path) end
      return true
    end
  end
  obm.warn("mission: sound " .. tostring(sound.file) .. " not found")
  return false
end

-- Shows a line of text: on the OSD ("info", the default, or "warning") or as
-- a subtitle for `seconds`.
function M.say(text, kind, seconds)
  text = tostring(text)
  if kind == "subtitle" then obm.api.Hm3Gui__Displaysubtitletimed(text, seconds or 4.0)
  elseif kind == "warning" then obm.mission.show_warning(text)
  else obm.mission.show_info(text) end
  log("text (%s): %s", kind or "info", text)
end

local function format(text, ctx)
  return (string.gsub(text, "{(%w+)}", function(key)
    local value = ctx and ctx[key]
    return value ~= nil and tostring(value) or "{" .. key .. "}"
  end))
end

-- Runs an event's actions: a function, a table of actions, or a list of them.
local function act(m, action, ctx)
  if action == nil or action == false then return end
  if type(action) == "function" then return action(m, ctx or {}) end
  if action[1] ~= nil then
    for _, a in ipairs(action) do act(m, a, ctx) end
    return
  end
  if action.text then M.say(format(action.text, ctx), "info") end
  if action.warning then M.say(format(action.warning, ctx), "warning") end
  if action.subtitle then M.say(format(action.subtitle, ctx), "subtitle", action.seconds) end
  if action.sound then M.play(action.sound) end
  if action.objective then m:complete_objective(action.objective) end
  for _, send in ipairs(list(action.send)) do
    local ref = M.object(send.to)
    if ref then obm.scripts.send(ref, send.msg) end
    log("sent %s to %s", tostring(send.msg), tostring(send.to))
  end
  if action.run then action.run(m, ctx or {}) end
  if action.fail then m:fail(type(action.fail) == "string" and action.fail or nil) end
  if action.complete then m:complete() end
end

function Mission:active()
  local def = self.def
  if def.level and lower(obm.level.active()) ~= lower(def.level) then return false end
  if def.scene and lower(obm.scene.name()) ~= lower(def.scene) then return false end
  return true
end

function Mission:complete_objective(number)
  if self.objectives_done[number] then return end
  self.objectives_done[number] = true
  obm.mission.complete_objective(number, true)
  log("objective %d complete", number)
end

function Mission:complete()
  if self.ended then return end
  self.ended = true
  log("mission complete")
  obm.mission.complete()
end

function Mission:fail(reason)
  if self.ended then return end
  self.ended = true
  log("mission failed (%s)", reason or "Mission Failed")
  obm.mission.fail(reason)
end

function Mission:send_exits(msg)
  for _, ref in ipairs(self.exits) do obm.scripts.send(ref, msg) end
end

function Mission:show_exits()
  if self.exits_shown then return end
  self.exits_shown = true
  self:send_exits("ActionShow")
  log("exits shown (%d)", #self.exits)
end

function Mission:start()
  local def = self.def
  local exit = def.exit or {}
  self.started, self.ended, self.escaped, self.exits_shown, self.all_dead = true, false, false, false, false
  self.time, self.poll, self.room, self.bodies = 0, 0, nil, 0
  self.targets, self.by_ref, self.objectives_done, self.rooms_done, self.times_done = {}, {}, {}, {}, {}
  local targets = list(def.targets)
  if #targets > MAX_TARGETS then error("a mission has at most " .. MAX_TARGETS .. " targets") end
  local last = 0
  for i, entry in ipairs(targets) do
    if type(entry) ~= "table" then entry = { name = entry } end
    local name = entry.name or entry.actor
    local target = { index = i, name = name, ref = M.actor(entry.actor or name), objective = entry.objective or i,
                     dead = false, on_killed = entry.on_killed }
    if target.objective > last then last = target.objective end
    self.targets[i] = target
    if target.ref then
      self.by_ref[target.ref] = target
      if i <= TARGET_SLOTS then obm.api.Silevelcontrol__Settargetnum(target.ref, i) end
      local actor = obm.world.actor(target.ref)
      if actor and actor.dead then target.dead = true end
    else
      obm.warn("mission: target " .. tostring(name) .. " not found")
    end
  end
  self.exit_objective = exit.objective or last + 1
  if self.exit_objective + #list(def.optional) > MAX_TARGETS then error("a mission has at most " .. MAX_TARGETS .. " objectives") end
  self.exits = {}
  for _, name in ipairs(list(exit.objects)) do
    local ref = M.object(name)
    if ref then self.exits[#self.exits + 1] = ref else obm.warn("mission: exit " .. tostring(name) .. " not found") end
  end
  if exit.show ~= "always" then self:send_exits("ActionHide") else self:show_exits() end
  log("started: %d targets, exit objective %d, %d exits", #self.targets, self.exit_objective, #self.exits)
  act(self, def.on and def.on.start, {})
  self:check_targets()
end

function Mission:remaining()
  local n = 0
  for _, t in ipairs(self.targets) do if not t.dead then n = n + 1 end end
  return n
end

-- Ticks off objectives whose targets are all dead and shows the exits when
-- every target is.
function Mission:check_targets()
  for _, t in ipairs(self.targets) do
    if t.dead then
      local all = true
      for _, o in ipairs(self.targets) do
        if o.objective == t.objective and not o.dead then all = false end
      end
      if all then self:complete_objective(t.objective) end
    end
  end
  if #self.targets > 0 and self:remaining() == 0 and not self.all_dead then
    self.all_dead = true
    local exit = self.def.exit
    if exit == false then
      self:complete()
      return true
    end
    if not (exit and exit.show == "never") then self:show_exits() end
    return true
  end
  return false
end

function Mission:killed(actor)
  local ref = type(actor) == "table" and actor.ref or actor
  local name = type(actor) == "table" and actor.name or tostring(ref)
  local on = self.def.on or {}
  local t = self.by_ref[ref]
  if t and not t.dead then
    t.dead = true
    local killed = #self.targets - self:remaining()
    local ctx = { name = t.name, index = t.index, killed = killed, total = #self.targets, remaining = self:remaining() }
    log("target %d of %d down: %s (objective %d)", killed, #self.targets, tostring(t.name), t.objective)
    local last = self:check_targets()
    act(self, t.on_killed, ctx)
    act(self, on.target_killed, ctx)
    if last then
      log("all targets down")
      act(self, on.all_targets_killed, ctx)
    end
    return
  end
  if t then return end
  for _, protected in ipairs(list(self.def.fail and self.def.fail.protect)) do
    if lower(protected) == lower(name) then
      log("%s was protected", name)
      act(self, on.protected_killed, { name = name })
      self:fail(self.def.fail.reason)
      return
    end
  end
  act(self, on.actor_killed, { name = name, ref = ref })
end

function Mission:exit_used(source)
  if self.escaped or self.ended then return end
  if self:remaining() > 0 then
    log("exit used with %d of %d targets down; ignored", #self.targets - self:remaining(), #self.targets)
    return
  end
  local exit = self.def.exit or {}
  self.escaped = true
  local on = self.def.on or {}
  for i, opt in ipairs(list(self.def.optional)) do
    local stats = obm.rating.live() or {}
    local number = opt.objective or self.exit_objective + i
    local ok = true
    if opt.type == "no_bodies_found" then ok = (stats.bodies_found or 0) == 0
    elseif opt.type == "no_witnesses" then ok = (stats.witnesses or 0) == 0
    elseif opt.type == "suit_only" then ok = (obm.world.player() or {}).suit_only ~= false
    elseif opt.check then ok = opt.check(self) end
    log("optional objective %d (%s): %s", number, tostring(opt.type or "check"), ok and "met" or "missed")
    if ok then self:complete_objective(number) end
  end
  self:complete_objective(self.exit_objective)
  obm.api.Silevelcontrol__Remove_Existing_Eventcam()
  act(self, on.exit, { source = source })
  local cut = exit.cutsequence and M.object(exit.cutsequence)
  if exit.cutsequence and not cut then obm.warn("mission: no cut sequence " .. tostring(exit.cutsequence)) end
  if cut then
    log("escape: objective %d complete, starting %s", self.exit_objective, tostring(exit.cutsequence))
    obm.scripts.send(cut, exit.cutsequence_message or "CutSequence_StartScene2")
  else
    log("escape: objective %d complete", self.exit_objective)
    self:complete()
  end
end

function Mission:frame(dt)
  if self.ended then return end
  local on = self.def.on or {}
  self.time = self.time + (dt or 0)
  for i, entry in ipairs(list(on.time)) do
    if not self.times_done[i] and self.time >= (entry.at or 0) then
      self.times_done[i] = true
      act(self, entry, { time = self.time })
    end
  end
  local limit = self.def.fail and self.def.fail.time_limit
  if limit and self.time >= limit then
    log("time limit %.0f s reached", limit)
    self:fail(self.def.fail.reason)
    return
  end
  self.poll = self.poll + (dt or 0)
  if self.poll < 0.25 then return end
  self.poll = 0
  local player = obm.world.player()
  if not player then return end
  if player.room ~= self.room then
    self.room = player.room
    for i, entry in ipairs(list(on.enter_room)) do
      if lower(entry.room) == lower(player.room) and not (entry.once ~= false and self.rooms_done[i]) then
        self.rooms_done[i] = true
        log("47 entered %s", tostring(player.room))
        act(self, entry, { room = player.room })
      end
    end
  end
  if on.body_found then
    local stats = obm.rating.live()
    local found = stats and stats.bodies_found or 0
    if found > self.bodies then
      self.bodies = found
      act(self, on.body_found, { bodies = found })
    end
  end
  local exit = self.def.exit
  if exit and exit.at and self.exits_shown then
    local ref = M.object(exit.at)
    local x, y, z
    if ref then x, y, z = obm.world.get_pos(ref) end
    if x then
      local dx, dz = player.x - x, player.z - z
      if dx * dx + dz * dz <= (exit.radius or 150) ^ 2 then self:exit_used(exit.at) end
    end
  end
end

-- obm.mission.define(def): a mission from a table. Returns the mission, whose
-- methods (complete_objective, complete, fail, show_exits) a mission's own
-- Lua may call. docs/modding/levels/mission-script.md lists the fields.
function M.define(def)
  local m = setmetatable({ def = def, started = false, targets = {}, exits = {} }, Mission)
  obm.on("scene_loaded", function()
    if m:active() then m:start() end
  end)
  obm.on("frame", function(dt)
    if not m:active() then return end
    if not m.started then m:start() end
    m:frame(dt)
  end)
  obm.on("actor_killed", function(actor)
    if m.started and m:active() then m:killed(actor) end
  end)
  obm.on("mission_outcome", function(kind, reason)
    if not (m.started and m:active()) then return end
    log("outcome %s %s", tostring(kind), tostring(reason))
    m.ended = true
    local on = def.on or {}
    act(m, kind == "complete" and on.complete or on.failed, { reason = reason })
  end)
  -- The message the exits' actions send (M01's PlaneExit sends M01_ExitPlane
  -- to the level control).
  local exit = def.exit or {}
  if def.exit ~= false then
    for _, msg in ipairs(list(exit.message or "M01_ExitPlane")) do
      obm.scripts.on_message(msg, function(ev)
        if m.started and m:active() then m:exit_used(ev.msg) end
      end)
    end
  end
  return m
end

return M
)LUA";

// Loads the library into the template's obm.mission (the obm table is the
// template's global "obm").
void ModLuaRegisterMissionLibrary(lua_State *L)
{
    if (luaL_loadbufferx(L, s_szMissionLibrary, sizeof(s_szMissionLibrary) - 1, "=obm.mission", "t") != LUA_OK) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "mods: the mission library does not load: %s", lua_tostring(L, -1));
        lua_pop(L, 1);
        return;
    }
    if (!ProtectedCall(L, 0, 1, "", "mission library"))
        return;
    lua_getglobal(L, "obm");
    lua_getfield(L, -1, "mission");
    lua_pushnil(L);
    while (lua_next(L, -4)) {
        lua_pushvalue(L, -2);
        lua_insert(L, -2);
        lua_settable(L, -4);
    }
    lua_pop(L, 3);
}

// --- The level mission's lifetime ---

// Removes the entries a level mission registered from one of the runtime's tables.
template <class T, class F> static void RemoveLevelEntries(T *pEntries, int32 *plCount, F IsLevel, int32 *plRemoved)
{
    int32 lKept = 0;
    for (int32 i = 0; i < *plCount; i++) {
        if (IsLevel(pEntries[i])) {
            (*plRemoved)++;
            continue;
        }
        if (lKept != i)
            pEntries[lKept] = pEntries[i];
        lKept++;
    }
    *plCount = lKept;
}

void ModLuaLevelMissionUnload()
{
    SLuaLevelMission &Mission = g_ModLua.LevelMission;
    lua_State *L = g_ModLua.L;
    if (!Mission.bLoaded || !L)
        return;
    // Not while Lua runs: a listener being called could be removed under it.
    if (g_ModLua.lCallDepth > 0) {
        Mission.bUnloadPending = true;
        return;
    }
    ModLuaTasksClearLevel();
    int32 lRemoved = 0;
    RemoveLevelEntries(g_ModLua.aListeners, &g_ModLua.lListenerCount, [L](SLuaListener &E) {
        if (E.Callback.bLevel)
            ReleaseCallback(L, &E.Callback);
        return E.Callback.bLevel; }, &lRemoved);
    RemoveLevelEntries(g_ModLua.aMsgHooks, &g_ModLua.lMsgHookCount, [L](SLuaMessageHook &E) {
        if (E.Callback.bLevel)
            ReleaseCallback(L, &E.Callback);
        return E.Callback.bLevel; }, &lRemoved);
    RemoveLevelEntries(g_ModLua.aApiHooks, &g_ModLua.lApiHookCount, [L](SLuaApiHook &E) {
        if (E.Callback.bLevel)
            ReleaseCallback(L, &E.Callback);
        return E.Callback.bLevel; }, &lRemoved);
    RemoveLevelEntries(g_ModLua.aCoroutines, &g_ModLua.lCoroutineCount, [L](SLuaCoroutineInstance &E) {
        if (E.bLevel) {
            luaL_unref(L, LUA_REGISTRYINDEX, E.lThreadRef);
            luaL_unref(L, LUA_REGISTRYINDEX, E.lSelfRef);
        }
        return E.bLevel; }, &lRemoved);
    RemoveLevelEntries(g_ModLua.aReplacements, &g_ModLua.lReplacementCount, [L](SLuaScriptReplacement &E) {
        if (E.Table.bLevel)
            ReleaseCallback(L, &E.Table);
        return E.Table.bLevel; }, &lRemoved);
    RemoveLevelEntries(g_ModLua.aDisabled, &g_ModLua.lDisabledCount, [](SLuaDisabledScript &E) { return E.bLevel; }, &lRemoved);
    RemoveLevelEntries(g_ModLua.aDebugTabs, &g_ModLua.lDebugTabCount, [L](SLuaDebugTab &E) {
        if (E.Callback.bLevel)
            ReleaseCallback(L, &E.Callback);
        return E.Callback.bLevel; }, &lRemoved);
    if (Mission.lEnvRef != LUA_NOREF && Mission.lEnvRef != LUA_REFNIL)
        luaL_unref(L, LUA_REGISTRYINDEX, Mission.lEnvRef);
    SDL_Log("mods: level mission %s of '%s' unloaded (%d registrations removed)", Mission.szFile, Mission.szLevelId,
        lRemoved);
    SDL_zero(Mission);
    Mission.lEnvRef = LUA_NOREF;
}

void ModLuaLevelMissionSceneUnloaded()
{
    if (g_ModLua.LevelMission.bLoaded && g_ModLua.LevelMission.bSceneSeen)
        ModLuaLevelMissionUnload();
}

void ModLuaLevelMissionScriptsUnloaded()
{
    if (g_ModLua.LevelMission.bLoaded)
        g_ModLua.LevelMission.bScriptsUnloaded = true;
}

void ModLuaLevelMissionEnsure(bool bSceneLoaded)
{
    lua_State *L = g_ModLua.L;
    SLuaLevelMission &Mission = g_ModLua.LevelMission;
    if (!L)
        return;
    if (Mission.bUnloadPending && g_ModLua.lCallDepth == 0)
        ModLuaLevelMissionUnload();
    // The mission of the custom level being played, when the scene loading is
    // that level's.
    const SModLevelDef *pLevel = ModManagerActiveCustomLevel();
    char szScene[128];
    char szLevelScene[128];
    szScene[0] = 0;
    if (g_pEngineData)
        SceneBaseName(g_pEngineData->GetSceneName(), szScene, sizeof(szScene));
    bool bWanted = false;
    if (pLevel && pLevel->szMission[0] && szScene[0]) {
        SceneBaseName(pLevel->szBaseScene, szLevelScene, sizeof(szLevelScene));
        bWanted = SDL_strcasecmp(szScene, szLevelScene) == 0;
    }
    if (Mission.bLoaded) {
        const bool bSame = bWanted && SDL_strcasecmp(Mission.szLevelId, pLevel->szId) == 0 &&
            SDL_strcasecmp(Mission.szScene, szScene) == 0;
        // The same scene, or the frame loop catching up with a mission that
        // loaded with the scene's scripts.
        if (bSame && (!Mission.bScriptsUnloaded || bSceneLoaded)) {
            if (bSceneLoaded)
                Mission.bSceneSeen = true;
            return;
        }
        ModLuaLevelMissionUnload();
        if (Mission.bLoaded)
            return;
    }
    if (!bWanted)
        return;
    SDL_strlcpy(Mission.szLevelId, pLevel->szId, sizeof(Mission.szLevelId));
    SDL_strlcpy(Mission.szModId, pLevel->szModId, sizeof(Mission.szModId));
    SDL_strlcpy(Mission.szScene, szScene, sizeof(Mission.szScene));
    SDL_strlcpy(Mission.szFile, pLevel->szMission, sizeof(Mission.szFile));
    Mission.bLoaded = true;
    Mission.bSceneSeen = bSceneLoaded;
    Mission.lEnvRef = LUA_NOREF;
    // A mission that fails to load stays "loaded" for its scene, so it is not
    // tried again with every script.
    const SModInfo *pMod = ModLuaFindActiveMod(pLevel->szModId);
    if (!pMod || !pMod->pPackage) {
        ReportLuaError(pLevel->szModId, "level mission", "the level's mod is not active");
        return;
    }
    SLuaModRecord *pRecord = ModLuaCreateModEnvironment(L, pMod->szId);
    if (!pRecord) {
        ReportLuaError(pMod->szId, "level mission", "too many Lua environments");
        return;
    }
    size_t lSize = 0;
    void *pCode = ModPackageReadFile(pMod->pPackage, pLevel->szMission, &lSize);
    if (!pCode) {
        ReportLuaError(pMod->szId, "level mission", "the mission file is missing from the mod");
        return;
    }
    // The mission's globals are its own; reads fall back to the mod's.
    lua_newtable(L);
    lua_newtable(L);
    lua_rawgeti(L, LUA_REGISTRYINDEX, pRecord->lEnvRef);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    lua_pushvalue(L, -1);
    Mission.lEnvRef = luaL_ref(L, LUA_REGISTRYINDEX);
    char szChunk[256];
    SDL_snprintf(szChunk, sizeof(szChunk), "@%s/%s", pMod->szId, pLevel->szMission);
    const bool bLoaded = LoadModChunk(L, static_cast<const char *>(pCode), lSize, szChunk, -1);
    SDL_free(pCode);
    lua_remove(L, -2);
    if (!bLoaded) {
        ReportLuaError(pMod->szId, "level mission", lua_tostring(L, -1));
        lua_pop(L, 1);
        return;
    }
    const bool bOuterScope = g_ModLua.bLevelScope;
    g_ModLua.bLevelScope = true;
    const bool bOk = ProtectedCall(L, 0, 0, pMod->szId, "level mission");
    g_ModLua.bLevelScope = bOuterScope;
    SDL_Log("mods: level mission %s of '%s' %s for scene %s", pLevel->szMission, pLevel->szId,
        bOk ? "loaded" : "failed", szScene);
}
