-- The Reprisal weapons mod's last stand skip prompt, which Reprisal draws as a
-- HUD element (ZFeralSkipLastStandUIGamepad). Reprisal's one-time tutorial
-- popups (the last stand's and the out-of-ammo hot-swap's) are left out.

local WHITE = 0xffffff
local BLACK = 0x060607

local SKIP_TEXT = "%s: SKIP LAST STAND" -- InGame.LastStandSkip, {ZW_START}

-- ZFeralSkipLastStandUIGamepad: the text over its background, centred at half
-- the width and 0.8 of the height, from 716 ms after the start. Reprisal draws
-- it only for a pad; on touch the touch controls' SKIP button stands in.
local function draw_skip(hud, last_stand)
  local h = hud.h
  local size = h * 0.03
  local text = string.format(SKIP_TEXT, last_stand.skip_key)
  local tw = obm.hud.text_size(size, text, true)
  local pad = h * 8 / 720
  local x, y = hud.w * 0.5 - tw * 0.5 - pad, h * 0.8
  obm.hud.rect(x, y, tw + pad * 2, size + pad * 2, BLACK, 0.6)
  obm.hud.text(x + pad, y + pad, size, WHITE, 1, text, true, false)
end

obm.on("hud_draw", function()
  local hud = obm.hud.size()
  if obm.scene.menu_open() then return end
  local last_stand = obm.player.last_stand()
  if last_stand and last_stand.skip_shown and not hud.touch then draw_skip(hud, last_stand) end
end)
