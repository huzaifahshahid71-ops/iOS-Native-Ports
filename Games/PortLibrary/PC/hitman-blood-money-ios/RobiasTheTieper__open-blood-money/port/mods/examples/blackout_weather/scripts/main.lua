-- Blackout and weather.
--
-- Starts the mission in a power cut (obm.lights.set_blackout) with rain,
-- snow or ash (obm.fx.set_weather), places a power breaker action where 47
-- starts (obm.actions, key J) that switches the blackout, and toggles a
-- flashlight with L. The flashlight is a screen glow drawn only during the
-- blackout.

local ACTION_ID = "power_breaker"
local ACTION_KEY = "J"

local state = {
  active = false,
  blackout = false,
  flashlight = true,
  weather = "rain",
  breaker = nil,        -- position of the breaker action
}

local function apply_lighting()
  obm.lights.set_blackout(state.blackout)
  obm.lights.set_flashlight(state.flashlight, 0.95)
  if state.blackout then
    obm.atmosphere.set({ r = 0.72, g = 0.80, b = 1.05, brightness = -0.04, contrast = 1.18, noise = 0.04 })
  else
    obm.atmosphere.reset()
  end
end

-- Registers (or replaces) the breaker action with a label for the current
-- state. Registering the same id again replaces the action, so the callback
-- can update its own label.
local function register_breaker()
  local b = state.breaker
  obm.actions.register(ACTION_ID, {
    label = state.blackout and "RESTORE POWER" or "CUT POWER",
    x = b.x, y = b.y, z = b.z,
    radius = 320,
    key = ACTION_KEY,
  }, function()
    state.blackout = not state.blackout
    apply_lighting()
    register_breaker()
    obm.dialogue.say("DIANA", state.blackout and "The power is off. Use the dark, 47."
                                             or "Power is back. Watch the sightlines.")
  end)
end

obm.on("scene_loaded", function(scene)
  state.active = obm.scene.is_gameplay()
  if not state.active then return end
  state.weather = obm.config.get("weather", "rain")
  state.blackout = obm.config.get("start_blackout", true)
  state.flashlight = true
  obm.fx.set_weather(state.weather, 1.0)
  apply_lighting()

  local p = obm.world.player()
  if p then
    state.breaker = { x = p.x, y = p.y, z = p.z }
    register_breaker()
  end
  obm.log(string.format("blackout on %s: weather=%s blackout=%s", scene, state.weather, tostring(state.blackout)))
end)

obm.on("frame", function()
  if not state.active then return end
  if obm.input.just_pressed("L") then
    state.flashlight = not state.flashlight
    obm.lights.set_flashlight(state.flashlight, 0.95)
    obm.mission.show_info(state.flashlight and "FLASHLIGHT ON" or "FLASHLIGHT OFF", false)
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  local size = sz.h * 0.016
  local txt = string.format("WEATHER: %s  -  POWER: %s  -  [L] LIGHT: %s",
                            string.upper(state.weather),
                            state.blackout and "OFF" or "ON",
                            state.flashlight and "ON" or "OFF")
  local tw, th = obm.hud.text_size(size, txt, true)
  local x = sz.w * 0.025
  local y = sz.h * 0.032
  obm.hud.rect(x, y, tw + sz.w * 0.016, th + sz.h * 0.008, 0x06080f, 0.82)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.008, 0x3c82f0, 1.0)
  obm.hud.text(x + sz.w * 0.008, y + sz.h * 0.004, size, 0xb8d4ff, 1.0, txt, true)
end)
