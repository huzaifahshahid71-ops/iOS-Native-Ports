-- Midnight remix.
--
-- Adds the custom level "A New Life - Midnight Op" (mod.json "levels"): M05
-- with a night colour grade and stricter guards. Guards see further, see
-- through disguises from further away and sooner, and hear shots from
-- further away (obm.difficulty), for that level only.
--
-- With "Apply Grade To All Levels" on, the chosen grade is also applied to
-- every other mission; F4 cycles the grade.

local GRADES = {
  Midnight = { r = 0.50, g = 0.68, b = 1.15, brightness = -0.07, contrast = 1.24, saturation = 1.0, bloom = 0.35, noise = 0.08 },
  Noir     = { r = 0.85, g = 0.85, b = 0.88, brightness = -0.05, contrast = 1.48, saturation = 0.2, bloom = 0.20, noise = 0.14 },
  Sunset   = { r = 1.18, g = 0.86, b = 0.62, brightness = 0.02,  contrast = 1.16, saturation = 1.1, bloom = 0.40, noise = 0.03 },
  Emerald  = { r = 0.62, g = 1.10, b = 0.86, brightness = -0.04, contrast = 1.22, saturation = 1.0, bloom = 0.25, noise = 0.05 },
}
local ORDER = { "Midnight", "Noir", "Sunset", "Emerald" }

-- Multipliers applied to the difficulty settings in effect for the level.
local SECURITY = {
  relaxed_vision_range = 1.30,
  alert_vision_range = 1.20,
  see_through_disguise_distance = 1.30,
  see_through_disguise_speed = 1.30,
  shot_hearing_range = 1.25,
}

local state = {
  active = false,
  preset = "Midnight",
  custom_level = false,
  security = false,
}

local function apply_security()
  local current = obm.difficulty.get()
  if not current then return end
  local patch = {}
  for field, mult in pairs(SECURITY) do
    if type(current[field]) == "number" then
      patch[field] = current[field] * mult
    end
  end
  obm.difficulty.set(patch)
  state.security = true
end

obm.on("scene_loaded", function()
  state.custom_level = obm.level.active() == "m05_midnight"
  state.active = obm.scene.is_gameplay() and (state.custom_level or obm.config.get("always_apply", true))
  if not state.active then
    obm.atmosphere.reset()
    return
  end
  state.preset = state.custom_level and "Midnight" or obm.config.get("preset", "Midnight")
  obm.atmosphere.set(GRADES[state.preset] or GRADES.Midnight)
  if state.custom_level then
    apply_security()
    obm.mission.show_info("A NEW LIFE - MIDNIGHT OP: SECURITY IS ON ALERT", false)
  else
    obm.mission.show_info("COLOUR GRADE: " .. string.upper(state.preset) .. " (F4 NEXT)", false)
  end
end)

-- Difficulty overrides last across scenes and are shared by every mod, so
-- remove them when the level ends. Other mods set theirs again in
-- scene_loaded, which comes after this.
obm.on("scene_unload", function()
  if state.security then
    obm.difficulty.reset()
    state.security = false
  end
end)

obm.on("frame", function()
  if not state.active then return end
  if obm.input.just_pressed("F4") then
    local next_idx = 1
    for i, name in ipairs(ORDER) do
      if name == state.preset then next_idx = (i % #ORDER) + 1 end
    end
    state.preset = ORDER[next_idx]
    obm.atmosphere.set(GRADES[state.preset])
    obm.mission.show_info("COLOUR GRADE: " .. string.upper(state.preset), false)
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  local label = state.custom_level and "MIDNIGHT OP  -  SECURITY ON ALERT"
                or ("COLOUR GRADE  -  " .. string.upper(state.preset) .. "  -  [F4] NEXT")
  local size = sz.h * 0.017
  local x = sz.w * 0.025
  local y = sz.h * 0.032
  local tw, th = obm.hud.text_size(size, label, true)
  obm.hud.rect(x, y, tw + sz.w * 0.018, th + sz.h * 0.008, 0x070a14, 0.80)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.008, 0x3c82f0, 1.0)
  obm.hud.text(x + sz.w * 0.009, y + sz.h * 0.004, size, 0x9ec4ff, 1.0, label, true)
end)
