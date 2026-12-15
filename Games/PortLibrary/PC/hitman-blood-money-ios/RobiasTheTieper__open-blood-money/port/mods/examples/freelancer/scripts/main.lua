-- Freelancer (a gamemode).
--
-- The Hideout is the hub. Home opens the contract board (an obm.ui window):
-- three contracts on random missions, and a shop where Merces buy gear. In a
-- mission the contract marks random targets; the mod ends the mission itself
-- (obm.mission.set_custom_rules):
--
--   * all contract targets dead: the payout is added and the mission completes;
--   * 47 dies: the contract fails (in hardcore mode the unspent Merces and
--     the tier are lost).
--
-- Each completed contract raises the tier. At tier 4 the contract is a
-- Showdown: one leader, not marked on the map; the board only tells the room
-- the leader was in when the mission started.
--
-- Bought gear is handed out two seconds into every mission with
-- obm.player.give_item. The game adds an item only if its template is loaded
-- in that mission's scene, so not every item is available everywhere.

-- Scene folders follow the disc, not the campaign order
-- (src/hitman3/levelcontrol/levellinking.cpp).
local MISSIONS = {
  { scene = "M01/M01_Main", name = "A Vintage Year" },
  { scene = "M03/M03_Main", name = "Curtains Down" },
  { scene = "M04/M04_Main", name = "Flatline" },
  { scene = "M05/M05_Main", name = "A New Life" },
  { scene = "M06/M06_Main", name = "The Murder of Crows" },
  { scene = "M02/M02_Main", name = "You Better Watch Out" },
  { scene = "M08/M08_Main", name = "Death on the Mississippi" },
  { scene = "M09/M09_Main", name = "Till Death Do Us Part" },
  { scene = "M10/M10_Main", name = "A House of Cards" },
  { scene = "M11/M11_Main", name = "A Dance with the Devil" },
  { scene = "M12/M12_Main", name = "Amendment XXV" },
}

local PRESTIGE = {
  { id = "sa", label = "Silent Assassin", bonus = 2500 },
  { id = "so", label = "Suit Only", bonus = 2000 },
  { id = "fast", label = "Under 4:00", bonus = 1800 },
  { id = "clean", label = "No Witnesses", bonus = 1500 },
}

-- template: the item template name passed to obm.player.give_item.
local SHOP = {
  { id = "lockpick", name = "Lockpick", template = "Equip_LockPick_01", cost = 2000 },
  { id = "sedative", name = "Sedative Syringe", template = "CC_Syringe_Anastetic_01", cost = 1500 },
  { id = "poison", name = "Poison Syringe", template = "CC_Syringe_Poison_01", cost = 2500 },
  { id = "vest", name = "Kevlar Vest", template = "Equip_KevlarVest_01", cost = 3500 },
}

local MAX_TIER = 4
local GEAR_DELAY = 2.0      -- seconds into the mission before gear is handed out
local COMPLETE_DELAY = 3.0  -- seconds between the last kill and the mission's end

local state = {
  profile = nil,
  board = {},
  scene = "",
  in_hideout = false,
  in_mission = false,
  board_open = false,
  targets = {},
  contract = nil,
  gear_given = false,
  complete_timer = nil,     -- counts down once the contract is done
  ended = false,
  seed = 9001,
}

local function is_active()
  return obm.gamemode.active() == "freelancer"
end

local function rng()
  state.seed = (state.seed * 1664525 + 1013904223) % 4294967296
  return state.seed
end

local function short_name(raw)
  local leaf = raw:match("([^!]+)$") or raw
  return (leaf:gsub("_", " "):upper())
end

local function save_profile()
  obm.storage.write("campaign", state.profile)
end

local function new_profile()
  return {
    merces = obm.config.get("starting_merces", 5000),
    tier = 1,
    contracts_done = 0,
    campaigns_won = 0,
    gear = {},
    active_contract = nil,
  }
end

local function load_profile()
  local p = obm.storage.read("campaign")
  if type(p) ~= "table" or type(p.merces) ~= "number" then
    p = new_profile()
  end
  p.gear = p.gear or {}
  p.tier = math.max(1, math.min(MAX_TIER, p.tier or 1))
  state.profile = p
  state.seed = 4700 + (p.contracts_done or 0) * 1337 + p.merces
  save_profile()
end

local function generate_board()
  state.board = {}
  local showdown = state.profile.tier >= MAX_TIER
  local used = {}
  for slot = 1, 3 do
    local idx = (rng() % #MISSIONS) + 1
    while used[idx] do idx = (idx % #MISSIONS) + 1 end
    used[idx] = true
    state.board[slot] = {
      scene = MISSIONS[idx].scene,
      name = MISSIONS[idx].name,
      targets = showdown and 1 or math.min(4, state.profile.tier + 1),
      showdown = showdown,
      payout = showdown and 6000 or (1500 + state.profile.tier * 750),
      prestige = PRESTIGE[(rng() % #PRESTIGE) + 1],
    }
  end
end

local function launch_contract(slot)
  local c = state.board[slot]
  if not c then return end
  state.profile.active_contract = c
  save_profile()
  state.board_open = false
  obm.ui.set_visible(false)
  obm.log(string.format("deploying: tier %d contract on %s", state.profile.tier, c.scene))
  obm.scene.load(c.scene)
end

local function buy(gear)
  if state.profile.gear[gear.id] then return end
  if state.profile.merces < gear.cost then
    obm.mission.show_warning(string.format("NEED %d MERCES FOR THE %s", gear.cost, string.upper(gear.name)))
    return
  end
  state.profile.merces = state.profile.merces - gear.cost
  state.profile.gear[gear.id] = true
  save_profile()
  obm.mission.show_info(string.format("BOUGHT %s (-%d M)", string.upper(gear.name), gear.cost), false)
end

local function give_gear()
  for _, g in ipairs(SHOP) do
    if state.profile.gear[g.id] then
      obm.player.give_item(g.template)
    end
  end
end

local function setup_contract()
  state.targets = {}
  state.gear_given = false
  state.complete_timer = nil
  state.ended = false
  obm.mission.set_custom_rules(true)

  local c = state.profile.active_contract
  if not c then
    -- Started a mission directly: make a contract for it.
    c = {
      scene = state.scene,
      name = state.scene,
      targets = math.min(3, state.profile.tier + 1),
      showdown = state.profile.tier >= MAX_TIER,
      payout = 2500,
      prestige = PRESTIGE[1],
    }
    state.profile.active_contract = c
    save_profile()
  end
  state.contract = c

  -- Candidates: every living human. Stock targets become civilians, so the
  -- map only marks this contract's targets.
  local pool = {}
  for _, a in ipairs(obm.world.actors()) do
    if a.species == "human" and a.alive then
      if a.role == "target" or a.role == "optional_target" then
        obm.world.set_actor_role(a.ref, "civilian")
      end
      pool[#pool + 1] = a
    end
  end
  for i = #pool, 2, -1 do
    local j = (rng() % i) + 1
    pool[i], pool[j] = pool[j], pool[i]
  end

  for i = 1, math.min(c.targets or 2, #pool) do
    local a = pool[i]
    local target = { ref = a.ref, name = short_name(a.name), alive = true }
    if c.showdown then
      -- The leader stays unmarked; the player gets the room as a lead.
      target.name = "THE LEADER"
      target.lead = (a.room ~= "" and a.room) or "unknown"
    else
      obm.world.set_actor_role(a.ref, "target")
    end
    state.targets[#state.targets + 1] = target
  end

  if #state.targets == 0 then
    -- Nobody to target: give the mission back to its own rules.
    obm.mission.set_custom_rules(false)
    state.in_mission = false
    return
  end
  local kind = c.showdown and "SHOWDOWN" or string.format("TIER %d", state.profile.tier)
  obm.mission.show_info(string.format("FREELANCER %s: %d TARGET(S)", kind, #state.targets), false)
end

local function prestige_met(prestige)
  local rating = obm.rating.live()
  if not prestige or not rating then return false end
  if prestige.id == "sa" then return rating.silent_assassin end
  if prestige.id == "so" then return not rating.suit_lost end
  if prestige.id == "clean" then return (rating.witnesses or 0) == 0 end
  if prestige.id == "fast" then return obm.mission.level_time() < 240.0 end
  return false
end

local function contract_done()
  local c = state.contract
  local earn = c.payout or 2000
  if prestige_met(c.prestige) then
    earn = earn + c.prestige.bonus
  end
  local p = state.profile
  p.merces = p.merces + earn
  p.contracts_done = (p.contracts_done or 0) + 1
  if p.tier >= MAX_TIER then
    p.campaigns_won = (p.campaigns_won or 0) + 1
    p.tier = 1
  else
    p.tier = p.tier + 1
  end
  p.active_contract = nil
  save_profile()
  obm.mission.show_info(string.format("CONTRACT COMPLETE: +%d MERCES", earn), true)
  state.complete_timer = COMPLETE_DELAY
end

local function contract_failed()
  local p = state.profile
  p.active_contract = nil
  if obm.config.get("hardcore_mode", false) then
    p.merces = 0
    p.tier = 1
  end
  save_profile()
  obm.mission.fail("Contract failed: Agent 47 was killed")
end

obm.on("init", function()
  if not is_active() then return end
  load_profile()
  generate_board()
end)

obm.on("scene_loaded", function(scene)
  if not is_active() then return end
  if not state.profile then load_profile() end
  state.scene = scene
  state.in_hideout = string.lower(scene):find("hideout", 1, true) ~= nil
  state.in_mission = obm.scene.is_gameplay()
  state.board_open = false
  obm.ui.set_visible(false)
  if state.in_hideout then
    generate_board()
    obm.mission.show_info("FREELANCER: PRESS HOME FOR THE CONTRACT BOARD", false)
  elseif state.in_mission then
    setup_contract()
  end
end)

obm.on("actor_killed", function(actor)
  if not state.in_mission or state.ended or type(actor) ~= "table" then return end
  local remaining = 0
  for _, t in ipairs(state.targets) do
    if t.ref == actor.ref then t.alive = false end
    if t.alive then remaining = remaining + 1 end
  end
  if remaining == 0 and not state.complete_timer then
    contract_done()
  end
end)

obm.on("frame", function(dt)
  if not is_active() or not state.profile then return end

  if state.in_hideout and obm.input.just_pressed("Home") then
    state.board_open = not state.board_open
    obm.ui.set_visible(state.board_open)
  end

  if not state.in_mission or state.ended then return end

  if not state.gear_given and obm.mission.level_time() >= GEAR_DELAY then
    state.gear_given = true
    give_gear()
  end

  if state.complete_timer then
    state.complete_timer = state.complete_timer - dt
    if state.complete_timer <= 0 then
      state.ended = true
      obm.mission.complete()
    end
    return
  end

  local p = obm.world.player()
  if p and not p.alive then
    state.ended = true
    contract_failed()
  end
end)

obm.on("ui_draw", function()
  if not state.board_open or not state.profile then return end
  local p = state.profile
  if obm.ui.begin_window("Freelancer Contract Board  [Home]", 60, 80, 460, 480) then
    obm.ui.text(string.format("Merces: %d    Tier: %d/%d    Contracts: %d    Campaigns won: %d",
                              p.merces, p.tier, MAX_TIER, p.contracts_done or 0, p.campaigns_won or 0))
    obm.ui.separator()
    for slot, c in ipairs(state.board) do
      local kind = c.showdown and "SHOWDOWN" or string.format("%d target(s)", c.targets)
      obm.ui.text(string.format("%d. %s - %s, %d M", slot, c.name, kind, c.payout))
      obm.ui.text(string.format("   Prestige: %s (+%d M)", c.prestige.label, c.prestige.bonus))
      if obm.ui.button("Deploy##" .. slot) then
        launch_contract(slot)
      end
    end
    if obm.ui.button("New contracts") then
      generate_board()
    end
    obm.ui.separator()
    obm.ui.text("Gear (handed out at the start of each mission):")
    for _, g in ipairs(SHOP) do
      if p.gear[g.id] then
        obm.ui.text(string.format("  %s - owned", g.name))
      else
        obm.ui.text(string.format("  %s - %d M", g.name, g.cost))
        obm.ui.same_line()
        if obm.ui.button("Buy##" .. g.id) then
          buy(g)
        end
      end
    end
    obm.ui.separator()
    if obm.ui.button("Close") then
      state.board_open = false
      obm.ui.set_visible(false)
    end
  end
  obm.ui.end_window()
end)

obm.on("hud_draw", function()
  if not is_active() or not state.profile then return end
  local sz = obm.hud.size()
  local pad = sz.h * 0.018

  if state.in_hideout then
    if state.board_open then return end
    local txt = string.format("FREELANCER  -  %d MERCES  -  TIER %d/%d  -  [HOME] CONTRACT BOARD",
                              state.profile.merces, state.profile.tier, MAX_TIER)
    local size = sz.h * 0.020
    local tw, th = obm.hud.text_size(size, txt, true)
    obm.hud.band(sz.w * 0.03, sz.h * 0.06, tw + pad * 2, th + pad, 0.92)
    obm.hud.text(sz.w * 0.03 + pad, sz.h * 0.06 + pad * 0.5, size, 0xeeca4c, 1.0, txt, true)
    return
  end

  if not state.in_mission or #state.targets == 0 then return end
  local c = state.contract or {}
  local w = sz.w * 0.26
  local h = sz.h * 0.11 + #state.targets * sz.h * 0.028
  local x = sz.w - w - sz.w * 0.025
  local y = sz.h * 0.04
  obm.hud.band(x, y, w, h, 0.90)
  local ty = y + pad * 0.7
  local title = c.showdown and "FREELANCER SHOWDOWN" or string.format("FREELANCER TIER %d", state.profile.tier)
  obm.hud.text(x + pad, ty, sz.h * 0.022, 0xc81822, 1.0, string.format("%s  -  %d M", title, state.profile.merces), true)
  ty = ty + sz.h * 0.028
  for _, t in ipairs(state.targets) do
    local label = t.name
    if t.lead and t.alive then
      label = label .. "  (LAST SEEN: " .. string.upper(t.lead) .. ")"
    elseif not t.alive then
      label = label .. "  [DONE]"
    end
    obm.hud.text(x + pad, ty, sz.h * 0.019, t.alive and 0xf04040 or 0x40c878, 1.0, label, true)
    ty = ty + sz.h * 0.027
  end
  if c.prestige then
    obm.hud.text(x + pad, ty, sz.h * 0.017, 0xeeca4c, 0.95,
                 string.format("PRESTIGE: %s (+%d M)", c.prestige.label, c.prestige.bonus), true)
  end
end)
