-- Reprisal's interaction highlights (ZGui's frame update in Reprisal): the
-- object the camera gazes at and the pickup menu's choice, each a faint white
-- cover inside a white outline. The gaze itself, which also chooses the
-- action offered, is the port's (obm.gaze, the "gaze" option).
-- docs/development/reprisal-differences/instinct-and-highlights.md

-- Reprisal's 0x3fffffff fill and 0xffffffff outline.
local FILL = { 1, 1, 1, 0.247 }
local OUTLINE = { 1, 1, 1, 1 }

local function overlay(ref, subobjects)
  if ref then obm.fx.highlight_overlay(ref, FILL, OUTLINE, subobjects) end
end

obm.on("frame", function()
  if not obm.hud.game_hud_shown() then return end
  local outline = obm.config.get("outline")
  local gaze = obm.config.get("gaze")
  if not outline and not gaze then return end
  -- The gazed object (UseGazeHighlight with EnableGazeInteractions).
  local gazed, target, subobjects
  if gaze then gazed, target, subobjects = obm.gaze.target() end
  if gaze and outline then overlay(target, subobjects) end
  -- The pickup menu's choice: while it is open, or with the gaze highlight
  -- when the menu offers the gazed object's pickup (Reprisal lists only the
  -- gazed object's pickups).
  local pickup, open = obm.gaze.pickup()
  if pickup and (open or (gaze and outline and pickup == gazed)) then overlay(pickup) end
end)

-- A small ring on the object of the prompt (the port's own hint).
local function prompt_target()
  if obm.hud.game_hud_shown() then
    local refs = obm.player.interaction_targets()
    return refs and refs[1]
  end
end

obm.on("hud_draw", function()
  if not obm.config.get("reticle") then return end
  local ref = prompt_target()
  if not ref then return end
  local x, y, z = obm.world.get_pos(ref, true)
  if not x then return end
  local sx, sy, visible = obm.hud.world_to_screen(x, y, z)
  if visible then
    local r = math.max(3, obm.hud.size().h * 0.005)
    obm.hud.circle(sx, sy, r + 1, 0x151515, 0.9, false, 1.5, 20)
    obm.hud.circle(sx, sy, r, 0xffffff, 0.95, false, 1.5, 20)
  end
end)
