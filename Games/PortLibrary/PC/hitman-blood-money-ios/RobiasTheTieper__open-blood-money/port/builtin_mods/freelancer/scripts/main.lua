local Run = require("run")
local Levels = require("levels")
local Names = require("names")
local Rng = require("rng")
local Codes = require("codes")
local Generate = require("generate")
local Apply = require("apply")
local Rules = require("rules")
local Photos = require("photos")
local Ui = require("ui")

local Equipment = require("equipment")
local Schedule = require("schedule")
local save_key = Run.key()
local run = obm.storage.read(save_key)
local job = run and run.active and run.board.jobs[run.active]
local state = {}

local function mark_people()
  for _, a in ipairs(obm.world.actors()) do
    if a.alive then
      if state.marked[a.ref] then
        if a.role ~= "target" then obm.world.set_actor_role(a.ref, "target") end
      elseif a.role == "target" or a.role == "optional_target" then
        obm.world.set_actor_role(a.ref, "vip")
      end
    end
  end
end

local function assign_tell(actor, tells)
  local available = {}
  for _, name in ipairs(obm.ai.anims(actor.ref, "UpperBody") or {}) do available[name] = true end
  for i, tell in ipairs(tells) do
    if available[tell.animation] then
      table.remove(tells, i)
      Schedule.add(state.plans, actor.ref, { { animation = tell.animation, upper_body = true, delay = 24 } }, 8 + #tells)
      return tell.label
    end
  end
end

local function setup_suspects(contract)
  local pool = contract.targets
  local leader = table.remove(pool, Rng.stream(job.seed, "leader"):int(1, #pool))
  leader.codename = "Syndicate leader"
  leader.last_known = leader.area
  contract.targets = { leader }
  if #pool == 2 then
    local tells = {
      { label = "Yawns", animation = "/UpperBody/Yawn" },
      { label = "Coughs", animation = "/UpperBody/Cough" },
      { label = "Checks watch", animation = "/UpperBody/LookWatch" },
      { label = "Scratches head", animation = "/UpperBody/ScratchHead" }
    }
    Rng.stream(job.seed, "tells"):shuffle(tells)
    local clue = assign_tell(leader, tells)
    if clue then leader.codename = "Leader / " .. clue end
    for _, suspect in ipairs(pool) do
      state.decoys[suspect.ref] = true
      obm.map.add_icon("suspect_" .. suspect.ref, suspect.ref, "target", true)
      assign_tell(suspect, tells)
    end
  end
end

local function collect()
  state.courier = true
  state.envelope.label = "Envelope secured  +$4,000"
  obm.actions.unregister("envelope")
  obm.map.remove("courier")
  obm.mission.show_info("ENVELOPE SECURED   +$4,000 ON EXIT", false)
end

local function add_courier(snap, level)
  local candidates = Generate.candidates(snap, level)
  Rng.stream(job.seed, "courier"):shuffle(candidates)
  for _, actor in ipairs(candidates) do
    if not state.marked[actor.ref] and actor.role ~= "target" and actor.role ~= "optional_target" then
      obm.map.add_icon("courier", actor.ref, "point_of_interest", true)
      obm.actions.register("envelope", { label = "TAKE ENVELOPE", geom_ref = actor.ref, radius = 175,
        binding = "exit", hold = 0.6, priority = 1 }, collect)
      return
    end
  end
end

local function start()
  if state.phase ~= "pending" then return end
  local snap = Generate.snapshot()
  local settings = Codes.settings("easy", job.alerted and Codes.EXIT or 0)
  settings.targets = job.showdown and 3 or job.targets
  local level = Levels[job.level]
  local contract = Generate.build(job.level, level, snap, job.seed, settings, "$" .. job.base)
  if #contract.targets == 0 then
    obm.log("No eligible targets in " .. job.level)
    obm.mission.release(0)
    state.phase = "idle"
    obm.gamemode.quit_to_launcher()
    return
  end
  state.contract = contract
  if job.showdown then
    setup_suspects(contract)
  else
    local bonus = Run.bonuses[job.bonus]
    contract.complications[1] = {
      id = job.bonus, label = bonus.name .. "  +$" .. bonus.pay,
      seconds = job.bonus == "time_limit" and 360 or nil, desc = "Optional payout"
    }
  end
  for _, target in ipairs(contract.targets) do state.marked[target.ref] = true end
  contract.loadout = {}
  Apply.start(contract, level, "custom", Rng.stream(job.seed, "apply"))
  for _, id in ipairs(run.packed) do
    if id == "lockpick" and snap.player then
      state.delivered.lockpick = Equipment.modify(snap.player.ref, "lockpick_time", 0.5)
    else
      if run.items and run.items[id] then
        state.delivered[id] = Equipment.import(run.items[id], snap.template_set)
      else
        state.delivered[id] = Equipment.deliver(Run.shop[id].templates, snap.template_set)
      end
    end
  end
  if job.prestige then
    state.prestige = { id = "prestige", label = "Prestige  +$12,000", seconds = 240 }
    contract.complications[#contract.complications + 1] = state.prestige
  end
  if job.incident == 2 then
    state.envelope = { id = "courier", label = "Collect envelope  +$4,000" }
    contract.complications[#contract.complications + 1] = state.envelope
    add_courier(snap, level)
  end
  mark_people()
  state.base = obm.rating.live()
  state.phase = "briefing"
  Photos.take(state)
end

local function begin_play()
  state.phase = "playing"
  local leader = state.contract.targets[1]
  if job.showdown then
    if not leader.photo or not next(state.decoys) then
      state.refund = true
      for ref in pairs(state.decoys) do obm.map.remove("suspect_" .. ref) end
      state.decoys, state.plans = {}, {}
      state.marked = { [leader.ref] = true }
      leader.last_known = nil
      mark_people()
      obm.mission.show_info("LEADER MARKED ON MAP", false)
    elseif run.gear.intel then
      local binding = obm.input.binding_info("intel")
      local key = binding and binding.keys[1] or "I"
      state.contract.code = string.upper(key) .. "  INTEL"
    end
  end
  if job.prestige then obm.mission.show_info("PRESTIGE   EXTRACT IN 4 MINUTES", false) end
  for _, id in ipairs(run.packed) do
    if not state.delivered[id] then
      obm.mission.show_warning(string.upper(Run.shop[id].name) .. " UNAVAILABLE - KEPT IN RESERVE", false)
    end
  end
end

local function check_bonus(at_exit)
  if not job.bonus then return false end
  local bonus = state.contract.complications[1]
  if not bonus or bonus.state == "broken" then return false end
  local rule = Rules.complication(job.bonus)
  local live = obm.rating.live()
  local reason
  if bonus.seconds and state.elapsed >= bonus.seconds then
    reason = "time expired"
  elseif rule.watch and live and state.base then
    reason = rule.watch(live, state.base)
  elseif rule.at_exit and at_exit and live then
    reason = rule.at_exit(live)
  end
  if reason then
    bonus.state, bonus.reason = "broken", reason
    bonus.broken_time = obm.mission.level_time()
    obm.mission.show_info("BONUS LOST - " .. string.upper(reason), false)
  end
  return not reason and (bonus.seconds ~= nil or live and state.base ~= nil)
end

local function finish(reason)
  local kept, items = {}, {}
  for _, id in ipairs(run.packed) do
    if not state.delivered[id] or (id == "lockpick" and not reason) then kept[id] = true end
  end
  if not reason then
    for _, item in ipairs(obm.player.inventory()) do
      for _, id in ipairs(run.packed) do
        if state.delivered[id] == item.ref and (item.remaining ~= 0 or id == "pistol") then
          kept[id] = true
          items[id] = Equipment.export(item)
        end
      end
    end
  end
  Run.finish(run, {
    reason = reason, kept = kept, items = items, bonus = not reason and check_bonus(true),
    decoys = state.penalties, refund = state.refund, courier = state.courier,
    prestige = state.elapsed < 240
  })
  state.phase = "saving"
  for i in ipairs(state.contract.exits) do obm.actions.unregister("freelancer_exit_" .. i) end
  obm.mission.hold()
end

local function target_down(ref, by_player)
  if state.decoys[ref] then
    state.decoys[ref] = nil
    obm.map.remove("suspect_" .. ref)
    if by_player then
      state.penalties = state.penalties + 1
      obm.mission.show_warning("WRONG SUSPECT  -$10000", false)
    end
  end
  for _, target in ipairs(state.contract.targets) do
    if target.ref == ref and not target.dead then
      target.dead = true
      target.down_time = obm.mission.level_time()
      obm.mission.show_info("TARGET ELIMINATED", true)
    end
  end
end

local function leave()
  state.leaving = true
end

local function check_targets()
  mark_people()
  local done = true
  for _, target in ipairs(state.contract.targets) do
    if not target.dead then
      local actor = obm.world.actor(target.ref)
      if actor and actor.dead then target_down(target.ref, false) end
    end
    if not target.dead then done = false end
  end
  if done and not state.all_dead then
    state.all_dead = true
    for i, exit in ipairs(state.contract.exits) do
      obm.actions.register("freelancer_exit_" .. i,
        { label = "LEAVE", x = exit.x, y = exit.y, z = exit.z, radius = 320, binding = "exit" }, leave)
    end
    obm.mission.show_info("REACH THE EXIT", true)
  end
end

local function scene_loaded(scene)
  state = { phase = "idle", elapsed = 0, next_check = 0, dossier = true, delivered = {}, marked = {}, decoys = {}, plans = {}, penalties = 0 }
  if not job or not run.active or scene:lower() ~= job.level:lower() .. "_main" then
    obm.mission.release(0)
    if obm.scene.is_gameplay() then obm.gamemode.quit_to_launcher() end
    return
  end
  obm.mission.hold()
  obm.mission.set_custom_rules(true)
  state.phase = "pending"
end

local function frame()
  if state.phase == "idle" then return end
  local time = obm.mission.level_time()
  if state.phase == "briefing" and not state.photos.active then begin_play() end
  if state.phase == "saving" then
    if obm.storage.write(save_key, run) then
      state.phase = "done"
      obm.gamemode.quit_to_launcher()
    else
      obm.mission.release(0)
      state.phase = "retry"
    end
    return
  end
  if state.phase == "retry" then
    if obm.input.just_pressed("Return") or obm.input.pad_pressed("a") then state.phase = "saving" end
    return
  end
  if state.phase ~= "playing" then return end
  state.elapsed = time - state.start_time
  local player = obm.world.player()
  if player and not player.alive then return finish("Agent 47 died") end
  if obm.input.binding_pressed("dossier") then state.dossier = not state.dossier end
  if job.showdown and run.gear.intel and not state.refund and not state.intel_used and obm.input.binding_pressed("intel") then
    local leader = state.contract.targets[1]
    local actor = obm.world.actor(leader.ref)
    if actor and actor.alive then
      state.intel_used = true
      leader.last_known = Names.area(actor.room)
      state.contract.code = "$" .. job.base
      obm.mission.show_info("LEADER SEEN IN " .. string.upper(leader.last_known), true)
    end
  end
  if time >= state.next_check then
    state.next_check = time + 0.4
    if state.prestige and not state.prestige.state and state.elapsed >= state.prestige.seconds then
      state.prestige.state, state.prestige.broken_time = "broken", time
    end
    Schedule.update(state.plans, state.elapsed)
    check_bonus(false)
    check_targets()
  end
  if not state.all_dead then return end
  if state.leaving then finish() end
end

local function draw()
  if state.phase == "retry" then
    obm.hud.text(30, 60, 24, 0xffffff, 1, "SAVE FAILED   ENTER / A TO RETRY")
    return
  end
  if state.phase ~= "playing" and state.phase ~= "briefing" then return end
  local cover = Photos.cover(state)
  if cover >= 1 then return Ui.photo_cover(state, cover) end
  if not obm.hud.game_hud_shown() then return end
  local player = obm.world.player()
  local markers = not job.alerted and (not job.showdown or state.refund)
  if state.dossier then Ui.dossier(state, player, markers and "all" or "none") else Ui.dossier_tab(state) end
  if player and markers then Ui.markers(state, player) end
  if player and state.all_dead then Ui.exit_marker(state, player) end
  if cover > 0 then Ui.photo_cover(state, cover) end
end

local function killed(actor, info)
  if actor and (state.phase == "playing" or state.phase == "briefing") then target_down(actor.ref, info and info.by_47) end
end

local function unload()
  Photos.stop(state)
  state.phase = "idle"
end

local function block_ending()
  if state.phase and state.phase ~= "idle" then return obm.scripts.BLOCK end
end

obm.on("init", obm.mission.hold)
obm.on("scene_loaded", scene_loaded)
obm.on("mission_ready", start)
obm.on("scene_unload", unload)
obm.on("actor_killed", killed)
obm.on("frame", frame)
obm.on("hud_draw", draw)
obm.scripts.hook_api("Silevelcontrol__Missionfailed", block_ending)
obm.scripts.hook_api("Silevelcontrol__Missioncompleted", block_ending)
