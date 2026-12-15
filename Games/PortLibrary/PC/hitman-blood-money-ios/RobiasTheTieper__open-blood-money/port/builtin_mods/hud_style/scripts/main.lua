-- HUD style dispatcher: switches cleanly between Original Blood Money (mod
-- inactive) and Reprisal (scripts/reprisal.lua), restoring stock HUD
-- visibility on switch or shutdown.

local Reprisal = require("reprisal")

local active_style = nil

local function restore_vanilla()
  obm.hud.set_vanilla_visible("health", true)
  obm.hud.set_vanilla_visible("compass", true)
  obm.hud.set_vanilla_visible("weapon", true)
  obm.hud.set_vanilla_visible("actions", true)
  obm.hud.set_vanilla_visible("rating", true)
  obm.hud.set_vanilla_visible("info", true)
end

local function current_style()
  return obm.config.get("style", "Original")
end

obm.on("frame", function(dt)
  local style = current_style()
  if style ~= active_style then
    Reprisal.reset_map()
    restore_vanilla()
    active_style = style
  end
  if style == "Reprisal" then
    Reprisal.frame(dt)
  end
end)

obm.on("hud_draw", function()
  local style = current_style()
  if style == "Reprisal" then
    Reprisal.hud_draw()
  end
end)

obm.on("scene_unload", Reprisal.reset_map)

obm.on("shutdown", function()
  restore_vanilla()
end)

require("reprisal_prompts") -- the Reprisal weapons mod's skip prompt, over the HUD
