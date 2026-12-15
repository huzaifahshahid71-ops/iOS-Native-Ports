-- The live rating: a small band at the top centre, level with the PS2 button
-- hints (the compass holds the top right): the rating in white, Suit Only in
-- yellow (grey once lost). Full strength for four seconds after it changes,
-- then the words step back a little; the band stays solid so they read over
-- bright scenes. With Rating details, what is costing it underneath.
--
-- A HUD mod can hide it and draw the rating itself:
-- obm.hud.set_vanilla_visible("rating", false), as the Reprisal HUD mod does.

local BLACK = 0x060607
local WHITE = 0xf2eee6
local MUTED = 0x9e9890
local RED = 0xc81822
local YELLOW = 0xeeca4c
local REASON = 0xd0c8c0

local shown = ""
local changed_at = 0

local function draw_band(cx, top, size, rating, suit_lost)
  local suit = suit_lost and "SUIT ONLY LOST" or "SUIT ONLY"
  local now = obm.time.now()
  local key = rating .. "|" .. suit
  if key ~= shown then
    shown = key
    changed_at = now
  end
  local age = now - changed_at
  local alpha = 1 - 0.15 * math.max(0, math.min(1, (age - 4) / 0.5))
  local gap = size * 1.2
  local rating_w, rating_h = obm.hud.text_size(size, rating)
  local suit_w = obm.hud.text_size(size, suit)
  local pad = size * 0.6
  local width = rating_w + gap + suit_w + pad * 2
  local rule = math.max(1, size * 0.1)
  local left = cx - width * 0.5
  local bottom = top + rating_h + pad * 0.7 + rule
  obm.hud.rect(left, top, width, bottom - top, BLACK, 0.75)
  obm.hud.rect(left, bottom - rule, width, rule, RED, 1)
  -- The words centred in the band, with a thin divider between them.
  local text_x = left + (width - (rating_w + gap + suit_w)) * 0.5
  local text_y = top + pad * 0.35
  obm.hud.text(text_x, text_y, size, WHITE, alpha, rating, true, false)
  local divider = text_x + rating_w + gap * 0.5
  obm.hud.line(divider, text_y + rating_h * 0.18, divider, text_y + rating_h * 0.82, WHITE, 0.35 * alpha, 1)
  obm.hud.text(text_x + rating_w + gap, text_y, size, suit_lost and MUTED or YELLOW, alpha, suit, true, false)
  return bottom
end

obm.on("hud_draw", function()
  if not obm.hud.vanilla_visible("rating") then return end
  local live = obm.rating.live()
  if not live or live.rating == "N/A" then return end
  local hud = obm.hud.size()
  local cx = hud.w * 0.5
  local y = draw_band(cx, hud.h * 0.045, hud.h * 0.025, live.rating, live.suit_lost)
  if not obm.config.get("details") then return end
  -- What is costing it, one small centred line each under the band.
  local size = hud.h * 0.0155
  y = y + size * 0.4
  for _, reason in ipairs(live.reasons) do
    local line = reason.name .. "  " .. reason.count
    local w = obm.hud.text_size(size, line)
    local x = cx - w * 0.5
    obm.hud.text(x + 1, y + 1, size, BLACK, 0.7, line, true, false)
    obm.hud.text(x, y, size, REASON, 0.85, line, true, false)
    y = y + size * 1.25
  end
end)
