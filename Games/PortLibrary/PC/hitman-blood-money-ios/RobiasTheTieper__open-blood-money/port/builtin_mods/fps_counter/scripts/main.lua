-- The frame rate in the top left corner: the frames drawn over the last half
-- second, green within 5% of the frame rate limit, yellow within 20%, red
-- below that. It sits in the corner outside the PS2 HUD's safe area, clear of
-- the action hints, and draws in menus too, as hud_draw fires every frame.

local GREEN = 0x5ad25a
local YELLOW = 0xf0c838
local RED = 0xe8343c
local BLACK = 0x060607
local WINDOW = 0.5

local frames = 0
local started = nil
local rate = nil

obm.on("hud_draw", function()
  local now = obm.time.now()
  if not started then
    started = now
    return
  end
  frames = frames + 1
  local elapsed = now - started
  if elapsed >= WINDOW then
    rate = frames / elapsed
    frames = 0
    started = now
  end
  if not rate then return end

  local limit = obm.time.frame_limit()
  local share = limit > 0 and rate / limit or 1
  local color = RED
  if share >= 0.95 then
    color = GREEN
  elseif share >= 0.80 then
    color = YELLOW
  end

  local hud = obm.hud.size()
  local size = hud.h * 0.02
  local text = string.format("%d FPS", math.floor(rate + 0.5))
  local w, h = obm.hud.text_size(size, text)
  local pad = size * 0.3
  local x = hud.h * 0.01
  local y = hud.h * 0.01
  obm.hud.rect(x, y, w + pad * 2, h + pad, BLACK, 0.55)
  obm.hud.text(x + pad, y + pad * 0.5, size, color, 1, text, true, false)
end)
