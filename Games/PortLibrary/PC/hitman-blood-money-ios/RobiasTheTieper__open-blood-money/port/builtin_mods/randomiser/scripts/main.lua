-- Randomiser: a main mission with new targets, kill conditions and
-- complications, and optionally a random start, a random exit, a random
-- loadout and shuffled items, all from a shareable code.
--
-- A gamemode with its own entry on the launcher's main menu ("main_menu"):
-- it runs only in a game started from that page, where its settings are and
-- the mission is picked; Play and Quick Play never run it. There is no
-- window: a second into the mission the contract starts and the dossier on
-- the HUD shows it. Until the contract's card lifts, the mission is held
-- (obm.mission.hold): black, with 47's controls locked, so his default start
-- never shows. When it ends the game pauses on the contract's report, from
-- which the same contract can be replayed, or the launcher's Randomiser page
-- reached.
--
-- Phases:
--   "idle"         not in a mission
--   "unsupported"  in Death of a Showman or Requiem, which it does not play
--   "pending"      the mission loaded, waiting a second for people and map icons
--   "playing"      the contract is live
--   "report"       the contract over, its report on screen
--   "restarting"   Replay pressed, the mission loading again, held

local Codes = require("codes")
local Generate = require("generate")
local Apply = require("apply")
local Rules = require("rules")
local Rng = require("rng")
local Ui = require("ui")
local Photos = require("photos")
local Levels = require("levels")
local Dev = require("dev")

local CHECK_INTERVAL = 0.5
local EXIT_RADIUS = 320
local VANILLA_EXIT_MATCH = 650

local state = {
  phase = "idle",
  scene = nil,
  level = nil,
  contract = nil,
  -- { level, seed, settings }: the contract restarting the mission or the
  -- report's Replay replays (kept for this session only).
  last = nil,
  dossier = true,
  elapsed = 0,
  start_time = 0,
  check_timer = 0,
  sedated = {},
  all_dead = false,
  exit_reached = false,
  pending_finish = nil,
  rolls = 0,
}

local function markers_setting()
  local value = obm.config.get("markers", "Map and markers")
  if value == "None" then return "none" end
  if value == "Map only" then return "map" end
  return "all"
end

local function new_seed()
  state.rolls = state.rolls + 1
  local now = math.floor(obm.time.now() * 1000000)
  return (now ~ (state.rolls * 2654435761)) & 0xffffff
end

-- The contract for this mission: a code typed on the settings page, else
-- the one a restart or Replay replays, else a new one from the settings.
local function make_contract(snap)
  local seed, settings
  local typed = obm.config.get("seed", "")
  if typed ~= "" then
    local level, code_seed, code_settings = Codes.decode(typed)
    if level == state.level then
      seed, settings = code_seed, code_settings
    else
      obm.mission.show_warning(level and ("RANDOMISER: THE CODE IN THE SETTINGS IS FOR " .. level)
        or ("RANDOMISER: " .. string.upper(code_seed)), false)
    end
  end
  if not seed and state.last and state.last.level == state.level then
    seed, settings = state.last.seed, state.last.settings
  end
  if not seed then
    seed, settings = new_seed(), Codes.from_config(obm.config)
  end
  state.contract = Generate.build(state.level, Levels[state.level], snap, seed, settings,
    Codes.encode(state.level, seed, settings))
  state.last = { level = state.level, seed = seed, settings = settings }
  obm.log(string.format("contract %s: %d targets, %d complications", state.contract.code, #state.contract.targets,
    #state.contract.complications))
end

local function strict()
  return state.contract.settings.conditions == "required"
end

local function find_target(ref)
  for _, t in ipairs(state.contract.targets) do
    if t.ref == ref then return t end
  end
  return nil
end

local function complication(id)
  for _, c in ipairs(state.contract.complications) do
    if c.id == id then return c end
  end
  return nil
end

local function near_contract_exit(player, radius)
  if not player then return false end
  for _, e in ipairs(state.contract.exits) do
    local dx, dz = e.x - player.x, e.z - player.z
    if dx * dx + dz * dz <= radius * radius and math.abs(e.y - player.y) <= 300 then return true end
  end
  return false
end

-- Ends the contract: the game pauses on its report, and continuing goes
-- back to the launcher. The game's own mission complete and failed never
-- come: its endings stay blocked (custom rules) until the scene goes.
local REPORT_LOCK = 1.2

local function confirm_pressed()
  return obm.input.just_pressed("Return") or obm.input.just_pressed("Keypad Enter")
    or obm.input.just_pressed("Space") or obm.input.pad_pressed("a") or obm.input.pad_pressed("start")
end

local function replay_pressed()
  return obm.input.just_pressed("R") or obm.input.pad_pressed("y")
end

-- The same contract again: the mission restarts held, and state.last (kept
-- for this session) gives it the same seed and settings.
local function replay()
  state.phase = "restarting"
  obm.hud.set_osd_visible(true)
  obm.mission.hold()
  if not obm.mission.restart() then
    obm.mission.release(0)
    obm.gamemode.quit_to_launcher()
  end
end

local function finish(success, reason)
  if state.phase ~= "playing" then return end
  state.phase = "report"
  obm.log(string.format("contract %s %s%s", state.contract.code, success and "completed" or "failed",
    reason and (": " .. reason) or ""))
  state.report = {
    success = success,
    reason = reason,
    time = state.elapsed,
    live = obm.rating.live() or {},
    shown = obm.time.now(),
  }
  Photos.stop(state)
  obm.mission.release(0)
  obm.actions.clear()
  obm.time.pause(true)
  obm.hud.set_osd_visible(false)
  obm.task.run(function()
    obm.task.wait_real(REPORT_LOCK)
    while state.phase == "report" do
      if confirm_pressed() then
        obm.gamemode.quit_to_launcher()
        return
      end
      if replay_pressed() then
        replay()
        return
      end
      obm.task.wait_frames(1)
    end
  end)
end

local function fail_soon(reason)
  state.pending_finish = state.pending_finish or reason
end

-- A complication broke: the contract fails.
local function break_rule(id, reason)
  local comp = complication(id)
  if not comp or comp.state == "broken" then return end
  comp.state = "broken"
  comp.reason = reason
  comp.broken_time = obm.mission.level_time()
  fail_soon(comp.label .. ": " .. reason)
end

local function on_target_down(t, info)
  t.dead = true
  t.down_time = obm.mission.level_time()
  t.info = info
  t.ok = Rules.method_met(t.method, info) and Rules.disguise_met(t.disguise, info)
  if not t.ok and strict() then
    fail_soon(t.codename .. " was not killed as required")
  elseif t.method ~= "any" or t.disguise.kind ~= "any" then
    obm.mission.show_info(t.ok and "TARGET DOWN - CONDITIONS MET" or "TARGET DOWN - CONDITIONS MISSED", true)
  else
    obm.mission.show_info("TARGET ELIMINATED", true)
  end
end

local function all_targets_dead()
  for _, t in ipairs(state.contract.targets) do
    if not t.dead then return false end
  end
  return true
end

local function start_contract()
  make_contract(Generate.snapshot())
  local result = Apply.start(state.contract, Levels[state.level], markers_setting(),
    Rng.stream(state.contract.seed, "apply"))
  obm.log(string.format("contract started: %d items moved, %d placed", result.shuffled, result.spawned))
  local start = state.contract.start
  if start and start.outfit then
    if result.disguised then
      obm.mission.show_info("YOU START AS " .. string.upper(start.outfit_label), true)
    else
      obm.log("could not put 47 in " .. start.outfit)
    end
  end
  state.phase = "playing"
  state.start_time = obm.mission.level_time()
  state.elapsed = 0
  state.all_dead = false
  state.exit_reached = false
  state.pending_finish = nil
  state.base_live = obm.rating.live()
  state.sedated = {}
  for _, a in ipairs(obm.world.actors()) do
    if a.sedated then state.sedated[a.ref] = true end
  end
  local n = #state.contract.targets
  obm.mission.show_info(string.format("RANDOMISER: %d TARGET%s", n, n == 1 and "" or "S"), false)
  Photos.take(state)
end

-- The level's scripts give people roles as they go, so the contract's are
-- applied again every check.
local function keep_roles()
  if markers_setting() == "none" then return end
  for _, t in ipairs(state.contract.targets) do
    local a = not t.dead and obm.world.actor(t.ref)
    if a and a.alive and a.role ~= "target" then obm.world.set_actor_role(t.ref, "target") end
  end
  for _, a in ipairs(obm.world.actors()) do
    if a.alive and (a.role == "target" or a.role == "optional_target") and not find_target(a.ref) then
      obm.world.set_actor_role(a.ref, "vip")
    end
  end
end

-- Rules checked twice a second.
local function check_rules()
  keep_roles()
  local live = obm.rating.live()
  if live then
    for _, comp in ipairs(state.contract.complications) do
      local def = Rules.complication(comp.id)
      local reason = def.watch and comp.state ~= "broken" and def.watch(live, state.base_live or live)
      if reason then break_rule(comp.id, reason) end
    end
  end
  if complication("no_pacify") then
    for _, a in ipairs(obm.world.actors()) do
      if a.sedated and not state.sedated[a.ref] and not find_target(a.ref) then
        break_rule("no_pacify", "someone was knocked out")
      end
    end
  end
  -- A target that died without a kill report (a fall, someone else).
  for _, t in ipairs(state.contract.targets) do
    local a = not t.dead and obm.world.actor(t.ref)
    if a and a.dead then on_target_down(t, nil) end
  end
end

-- 47 left: the rules checked at the exit, then the outcome.
local function leave()
  local live = obm.rating.live() or {}
  for _, comp in ipairs(state.contract.complications) do
    local def = Rules.complication(comp.id)
    local reason = def.at_exit and comp.state ~= "broken" and def.at_exit(live)
    if reason then break_rule(comp.id, reason) end
  end
  local reason = state.pending_finish
  state.pending_finish = nil
  finish(reason == nil, reason)
end

-- Events -----------------------------------------------------------------

-- Held from the start, as a scene can draw a frame before scene_loaded: the
-- hold covers only gameplay scenes, and a scene the Randomiser does not play
-- lets it go.
obm.on("init", function()
  Dev.register(state)
  obm.mission.hold()
end)

obm.on("scene_loaded", function(scene)
  state.scene = scene
  state.level = scene:match("^(M%d%d)_[Mm]ain$")
  state.phase = "idle"
  state.notice_shown = false
  if state.level and Levels[state.level] then
    state.phase = "pending"
    obm.mission.hold()
    return
  end
  obm.mission.release(0)
  if state.level then state.phase = "unsupported" end
end)

-- The next scene (a restart from the pause menu, say) opens held.
obm.on("scene_unload", function()
  Apply.stop()
  Photos.stop(state)
  state.phase = "idle"
  obm.mission.hold()
end)

obm.on("actor_killed", function(actor, info)
  if state.phase ~= "playing" or type(actor) ~= "table" then return end
  local t = find_target(actor.ref)
  if t then
    if not t.dead then on_target_down(t, info) end
  elseif info and info.by_47 and actor.species == "human" then
    break_rule("no_pacify", "someone else died")
  end
end)

obm.on("weapon_fired", function()
  if state.phase == "playing" then break_rule("no_shots", "you fired a gun") end
end)

obm.on("frame", function(dt)
  if state.phase == "unsupported" then
    if not state.notice_shown and obm.mission.level_time() >= 1.5 then
      state.notice_shown = true
      obm.mission.show_info("RANDOMISER: PLAY A MAIN MISSION (A VINTAGE YEAR TO AMENDMENT XXV)", false)
    end
    return
  end
  if state.phase == "pending" then
    -- People get their roles in the level's first moments, and the pause
    -- map's icons (which tell who is in play) appear once the game runs.
    local t = obm.mission.level_time()
    local people = false
    for _, icon in ipairs(obm.world.map_icons()) do
      if icon.kind == "person" then people = true break end
    end
    if #obm.world.actors() > 0 and t >= 1.0 and (people or t >= 4.0) then start_contract() end
    return
  end
  if state.phase ~= "playing" then return end

  if obm.input.binding_pressed("dossier") then state.dossier = not state.dossier end
  state.elapsed = obm.mission.level_time() - state.start_time
  local player = obm.world.player()
  if player and not player.alive then
    finish(false, "Agent 47 died")
    return
  end
  if state.pending_finish then
    finish(false, state.pending_finish)
    return
  end
  state.check_timer = state.check_timer - dt
  if state.check_timer <= 0 then
    state.check_timer = CHECK_INTERVAL
    check_rules()
  end
  local limit = complication("time_limit")
  if limit and state.elapsed > limit.seconds then break_rule("time_limit", "time ran out") end

  if not state.all_dead and all_targets_dead() then
    state.all_dead = true
    for i, e in ipairs(state.contract.exits) do
      obm.actions.register("randomiser_exit_" .. i,
        { label = "LEAVE", x = e.x, y = e.y, z = e.z, radius = EXIT_RADIUS, key = "E" },
        function() state.exit_reached = true end)
    end
    obm.mission.show_info("ALL TARGETS DOWN - REACH THE EXIT", true)
  end
  -- Test captures (OPENBLOOD_HUD_PREVIEW=1) leave on reaching the exit.
  if state.all_dead and player and obm.hud.preview() and near_contract_exit(player, EXIT_RADIUS) then
    state.exit_reached = true
  end
  if state.exit_reached then
    state.exit_reached = false
    if state.all_dead then leave() else obm.mission.show_warning("THE TARGETS ARE STILL ALIVE", true) end
  end
end)

obm.on("hud_draw", function()
  if state.phase == "report" then
    Ui.report(state, math.min(1, (obm.time.now() - state.report.shown) / 0.4), REPORT_LOCK)
    return
  end
  if state.phase ~= "playing" then return end
  -- While the camera visits the targets for their photographs.
  local cover = Photos.cover(state)
  if cover >= 1 then
    Ui.photo_cover(state, cover)
    return
  end
  if not obm.hud.game_hud_shown() then return end
  local player = obm.world.player()
  local markers = markers_setting()
  if state.dossier then Ui.dossier(state, player, markers) else Ui.dossier_tab(state) end
  if player and markers == "all" then Ui.markers(state, player) end
  if player and state.all_dead then Ui.exit_marker(state, player) end
  if cover > 0 then Ui.photo_cover(state, cover) end
end)

-- The level's own endings: its targets are not the contract's. Its exits
-- count once the targets are down (with a set exit, only that one).
obm.scripts.hook_api("Silevelcontrol__Missionfailed", function()
  if state.phase == "playing" or state.phase == "report" or state.phase == "restarting" then return obm.scripts.BLOCK end
  return nil
end)

obm.scripts.hook_api("Silevelcontrol__Missioncompleted", function()
  if state.phase == "report" or state.phase == "restarting" then return obm.scripts.BLOCK end
  if state.phase ~= "playing" then return nil end
  if not state.contract.settings.random_exit or near_contract_exit(obm.world.player(), VANILLA_EXIT_MATCH) then
    state.exit_reached = true
  elseif state.all_dead then
    obm.mission.show_warning("WRONG EXIT - REACH THE MARKED EXIT", true)
  end
  return obm.scripts.BLOCK
end)

obm.scripts.on_message("*", function(ev)
  if state.phase == "idle" or state.phase == "pending" or state.phase == "unsupported" then return true end
  local msg = string.lower(ev.msg or "")
  return not (msg == "allobjectivescomplete" or msg:find("missioncomplete", 1, true))
end)
