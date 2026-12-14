-- Difficulty rebalance.
--
-- Overrides the AI and damage values of the difficulty settings with
-- obm.difficulty.set: a preset (Master, Realism, Purist) for perception and
-- gunfire, plus the settings for 47's hitpoints, vision range and enemy
-- headshots. The overrides are applied at startup and on every scene load,
-- and 47's health is set to the chosen hitpoints when a mission starts.

local PRESETS = {
  Master = {
    see_dist = 0.85,
    see_speed = 1.25,
    accuracy = 1.45,
    rof = 1.20,
    hearing = 28.0,
    fov_relaxed = 75.0,
    fov_alert = 135.0,
    guard_hp = 55,
  },
  Realism = {
    see_dist = 1.15,
    see_speed = 1.65,
    accuracy = 1.90,
    rof = 1.45,
    hearing = 34.0,
    fov_relaxed = 85.0,
    fov_alert = 145.0,
    guard_hp = 30,
  },
  Purist = {
    see_dist = 1.40,
    see_speed = 2.10,
    accuracy = 2.25,
    rof = 1.60,
    hearing = 40.0,
    fov_relaxed = 95.0,
    fov_alert = 155.0,
    guard_hp = 60,
  },
}

local state = {
  active = false,
  preset = "Master",
  applied_hp = 35,
  applied_vision = 1.35,
}

local function apply_rebalance()
  local preset_name = obm.config.get("preset", "Master")
  local p = PRESETS[preset_name] or PRESETS.Master
  local hp = obm.config.get("hitman_hp", 35)
  local vmult = obm.config.get("vision_mult", 1.35)
  local headshots = obm.config.get("headshots_lethal", true)

  state.preset = preset_name
  state.applied_hp = hp
  state.applied_vision = vmult

  obm.difficulty.set({
    see_through_disguise_distance = p.see_dist,
    see_through_disguise_speed = p.see_speed,
    accuracy_modifier = p.accuracy,
    rof_multiplier = p.rof,
    shot_hearing_range = p.hearing,
    scream_hearing_range = 11.0,
    footsteps_behind_range = 3.5,
    relaxed_vision_range = 3000.0 * vmult,
    alert_vision_range = 5000.0 * vmult,
    relaxed_fov = p.fov_relaxed,
    alert_fov = p.fov_alert,
    hitman_hp = hp,
    guard_hp = p.guard_hp,
    headshots_against_hitman = headshots,
  })
  obm.log(string.format("rebalance: preset=%s hp=%d vision=%.2fx headshots=%s",
          preset_name, hp, vmult, tostring(headshots)))
end

obm.on("init", function()
  apply_rebalance()
end)

obm.on("scene_loaded", function()
  state.active = obm.scene.is_gameplay()
  apply_rebalance()
  if not state.active then return end
  obm.player.set_health(state.applied_hp)
  local d = obm.difficulty.get()
  if d then
    obm.log(string.format("difficulty in effect: hitman_hp=%d relaxed_vision=%.0f accuracy=%.2f",
            d.hitman_hp or 0, d.relaxed_vision_range or 0, d.accuracy_modifier or 0))
  end
  obm.mission.show_info(string.format("%s MODE ACTIVE (47 HP: %d)", string.upper(state.preset), state.applied_hp), false)
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local tag = string.format("%s MODE  -  HP %d  -  VISION %.1fX",
                            string.upper(state.preset), state.applied_hp, state.applied_vision)
  local tw, th = obm.hud.text_size(sz.h * 0.017, tag, true)
  local x = sz.w * 0.5 - tw * 0.5 - sz.w * 0.01
  local y = sz.h * 0.012
  obm.hud.rect(x, y, tw + sz.w * 0.02, th + sz.h * 0.008, 0x060607, 0.72)
  obm.hud.rect(x, y + th + sz.h * 0.006, tw + sz.w * 0.02, 2.0, 0xc81822, 0.9)
  obm.hud.text(x + sz.w * 0.01, y + sz.h * 0.004, sz.h * 0.017, 0xeeca4c, 0.95, tag, true)
end)
