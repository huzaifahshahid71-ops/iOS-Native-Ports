-- Post-process shader presets.
--
-- Applies one of the built-in full-screen shaders (obm.shader.set_preset) when
-- a mission loads; Insert steps through them.

local MODES = { "thermal", "nightvision", "sincity", "crt", "sonar", "comic", "none" }
local LABELS = {
  thermal = "THERMAL",
  nightvision = "NIGHT VISION",
  sincity = "SIN CITY",
  crt = "CRT",
  sonar = "SONAR",
  comic = "COMIC",
  none = "NONE",
}

local state = {
  active = false,
  idx = 1,
}

local function apply_mode()
  local m = MODES[state.idx]
  if m == "none" then
    obm.shader.clear()
  else
    obm.shader.set_preset(m)
  end
  obm.log("shader: " .. m)
end

obm.on("scene_loaded", function()
  state.active = obm.scene.is_gameplay()
  if not state.active then return end
  local def = obm.config.get("default_vision", "thermal")
  state.idx = 1
  for i, m in ipairs(MODES) do
    if m == def then state.idx = i break end
  end
  apply_mode()
end)

obm.on("frame", function()
  if not state.active then return end
  if obm.input.just_pressed("Insert") then
    state.idx = (state.idx % #MODES) + 1
    apply_mode()
    obm.mission.show_info("OPTICS: " .. LABELS[MODES[state.idx]], false)
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local m = MODES[state.idx]
  if m == "none" then return end
  local txt = "OPTICS: " .. LABELS[m] .. "   -   [INSERT] NEXT"
  local tw, th = obm.hud.text_size(sz.h * 0.017, txt, true)
  local x = sz.w - tw - sz.w * 0.040
  local y = sz.h * 0.032
  obm.hud.rect(x, y, tw + sz.w * 0.018, th + sz.h * 0.008, 0x060607, 0.80)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.008, m == "nightvision" and 0x40c878 or 0xf09a28, 1.0)
  obm.hud.text(x + sz.w * 0.009, y + sz.h * 0.004, sz.h * 0.017, 0xf2eee6, 1.0, txt, true)
end)
