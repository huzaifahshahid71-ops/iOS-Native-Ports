-- Contract roulette.
--
-- Gives every target (and VIP) of the mission a random kill method and
-- disguise, plus an optional rule for the whole mission. The rules are a
-- challenge for the player; the mod does not check them. F3 spins again.

local METHODS = {
  "Fiber Wire",
  "Silenced Pistol",
  "Poison Syringe",
  "Accident Kill",
  "Melee / Blade",
  "Shotgun",
  "Sniper Rifle",
  "Explosive",
}

local DISGUISES = {
  "47's Suit Only",
  "Security Guard",
  "Civilian / Staff",
  "Any Disguise",
  "VIP / Officer",
}

local COMPLICATIONS = {
  "No Non-Target Pacifications",
  "Zero Witness Policy",
  "Leave No Evidence (Suit + Custom Gear)",
  "No Shots Missed",
  "Under 6 Minutes",
}

local state = {
  active = false,
  scene = "",
  rolls = {},
  complication = "",
  seed = 4747,
  stats = { spins = 0, completed = 0 },
}

local function next_rand()
  state.seed = (state.seed * 1664525 + 1013904223) % 4294967296
  return state.seed
end

local function pick(list)
  return list[(next_rand() % #list) + 1]
end

local function short_name(raw)
  local leaf = raw:match("([^!]+)$") or raw
  return leaf:gsub("_", " "):upper()
end

local function spin_roulette()
  state.rolls = {}
  local actors = obm.world.actors()
  for _, a in ipairs(actors) do
    if (a.role == "target" or a.role == "vip") and a.alive then
      table.insert(state.rolls, {
        ref = a.ref,
        name = short_name(a.name),
        method = pick(METHODS),
        disguise = pick(DISGUISES),
        done = false,
      })
    end
  end
  state.complication = obm.config.get("include_complications", true) and pick(COMPLICATIONS) or ""
  if #state.rolls > 0 then
    state.stats.spins = (state.stats.spins or 0) + 1
    obm.storage.write("roulette_stats", state.stats)
    obm.log(string.format("Roulette spun for %s: %d target(s), complication='%s'",
            state.scene, #state.rolls, state.complication))
  end
end

obm.on("init", function()
  local saved = obm.storage.read("roulette_stats")
  if type(saved) == "table" then
    state.stats = saved
  end
  state.seed = 4747 + (state.stats.spins or 0) * 7919
end)

obm.on("scene_loaded", function(scene_name)
  state.scene = scene_name or ""
  state.active = obm.scene.is_gameplay()
  if not state.active then return end
  for i = 1, #state.scene do
    state.seed = (state.seed * 31 + string.byte(state.scene, i)) % 4294967296
  end
  spin_roulette()
  obm.mission.show_info("ROULETTE: CHECK THE CONDITIONS (F3 SPINS AGAIN)", false)
end)

obm.on("frame", function()
  if not state.active then return end
  if #state.rolls == 0 and obm.mission.level_time() >= 0.25 then
    spin_roulette()
  end
  if obm.config.get("allow_reroll", true) and obm.input.just_pressed("F3") then
    spin_roulette()
    obm.mission.show_info("ROULETTE SPUN AGAIN", false)
  end
end)

obm.on("actor_killed", function(actor)
  if not state.active or type(actor) ~= "table" then return end
  local was_done = #state.rolls > 0
  local all_done = #state.rolls > 0
  for _, r in ipairs(state.rolls) do
    if not r.done then was_done = false end
    if r.ref == actor.ref then
      r.done = true
    end
    if not r.done then all_done = false end
  end
  -- Count the spin once, on the kill that finishes it.
  if all_done and not was_done then
    state.stats.completed = (state.stats.completed or 0) + 1
    obm.storage.write("roulette_stats", state.stats)
    obm.mission.show_info("ROULETTE TARGETS ELIMINATED (" .. tostring(state.stats.completed) .. " COMPLETED)", true)
  end
end)

obm.on("hud_draw", function()
  if not state.active or #state.rolls == 0 then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end

  local pad = sz.h * 0.016
  local w = sz.w * 0.27
  local x = sz.w * 0.025
  local y = sz.h * 0.16
  local row_h = sz.h * 0.044
  local h = sz.h * 0.068 + #state.rolls * row_h + (state.complication ~= "" and sz.h * 0.036 or 0)

  obm.hud.band(x, y, w, h, 0.90)
  local ty = y + pad * 0.65
  obm.hud.text(x + pad, ty, sz.h * 0.022, 0xc81822, 1.0,
               string.format("ROULETTE  -  %d COMPLETED", state.stats.completed or 0), true)
  ty = ty + sz.h * 0.028

  for _, r in ipairs(state.rolls) do
    local col = r.done and 0x40c878 or 0xf2eee6
    local prefix = r.done and "[DONE] " or ""
    obm.hud.text(x + pad, ty, sz.h * 0.019, col, 1.0, prefix .. r.name, true)
    ty = ty + sz.h * 0.020
    obm.hud.text(x + pad + sz.w * 0.008, ty, sz.h * 0.017, 0xeeca4c, 0.95,
                 r.method .. "  -  " .. r.disguise, false)
    ty = ty + sz.h * 0.024
  end

  if state.complication ~= "" then
    obm.hud.line(x + pad, ty, x + w - pad, ty, 0xffffff, 0.16, 1.0)
    ty = ty + sz.h * 0.007
    obm.hud.text(x + pad, ty, sz.h * 0.016, 0xf09a28, 0.95, "RULE: " .. state.complication, true)
  end
end)
