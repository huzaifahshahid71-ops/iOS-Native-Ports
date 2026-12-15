-- On the HUD: the dossier, the target markers, the exit guide and the
-- contract report.

local Codes = require("codes")
local Names = require("names")
local Rules = require("rules")

local Ui = {}

local BLACK = 0x060607
local WHITE = 0xf2eee6
local TARGET = 0xf04040
local YELLOW = 0xeeca4c
local GREEN = 0x40c878
local FLOOR_HEIGHT = 250

-- The dossier ---------------------------------------------------------------
--
-- A case file in the game's own manner: a dark sheet with a red rule, spaced
-- capitals for its labels, a block per target and a row per complication.
-- Everything is measured in a first pass that draws nothing, so the sheet
-- can be placed (obm.hud.place) before the second pass draws it.

local INK = 0xf2eee6
local SOFT = 0xcfc9bf
local MUTED = 0xaca69c
local DIM = 0x8a847b
local RULE = 0x35322e
local PANEL = 0x0a0a0b
local RED = 0xd0202a
local AMBER = 0xe2a93b
local MET = 0x5cc77e
local FAIL = 0xe5353e

local NOOP = setmetatable({}, { __index = function() return function() end end })
-- obm.hud while drawing, NOOP while measuring.
local G = NOOP

local function clamp01(v) return v < 0 and 0 or (v > 1 and 1 or v) end
local function ease_out(v) v = clamp01(v) return 1 - (1 - v) ^ 3 end

local function format_time(seconds)
  seconds = math.max(0, math.floor(seconds))
  return string.format("%d:%02d", seconds // 60, seconds % 60)
end

local function tw(size, text, font) return (obm.hud.text_size(size, text, font)) end

-- Capitals spread out letter by letter: the case file's labels.
local function tracked_width(size, text, track, font)
  local w = 0
  for ch in text:gmatch(utf8.charpattern) do w = w + tw(size, ch, font) + track end
  return math.max(0, w - track)
end

local function tracked(x, y, size, rgb, alpha, text, track, font)
  for ch in text:gmatch(utf8.charpattern) do
    G.text(x, y, size, rgb, alpha, ch, font, false)
    x = x + tw(size, ch, font) + track
  end
end

-- Figures in cells as wide as the widest digit, so a ticking clock keeps
-- its width.
local function digit_width(size, font)
  local w = 0
  for d = 0, 9 do w = math.max(w, tw(size, tostring(d), font)) end
  return w
end

local function tabular_width(size, text, font)
  local dw, w = digit_width(size, font), 0
  for ch in text:gmatch(utf8.charpattern) do w = w + (ch:match("%d") and dw or tw(size, ch, font)) end
  return w
end

local function tabular(x, y, size, rgb, alpha, text, font)
  local dw = digit_width(size, font)
  for ch in text:gmatch(utf8.charpattern) do
    local cw = tw(size, ch, font)
    if ch:match("%d") then
      G.text(x + (dw - cw) * 0.5, y, size, rgb, alpha, ch, font, false)
      x = x + dw
    else
      G.text(x, y, size, rgb, alpha, ch, font, false)
      x = x + cw
    end
  end
end

-- The text, cut short with dots to fit the width.
local function fit(size, text, width, font)
  if tw(size, text, font) <= width then return text end
  local cut = text
  while #cut > 1 do
    cut = cut:sub(1, utf8.offset(cut, -1) - 1):gsub("%s+$", "")
    if tw(size, cut .. "...", font) <= width then return cut .. "..." end
  end
  return cut
end

local function wrap(size, text, width, font)
  local lines, line = {}, ""
  for word in text:gmatch("%S+") do
    local try = line == "" and word or (line .. " " .. word)
    if line ~= "" and tw(size, try, font) > width then
      lines[#lines + 1] = line
      line = word
    else
      line = try
    end
  end
  if line ~= "" then lines[#lines + 1] = line end
  return lines
end

-- Glyphs ---------------------------------------------------------------------

local function glyph_check(cx, cy, r, rgb, a, th)
  G.line(cx - r * 0.55, cy + r * 0.02, cx - r * 0.12, cy + r * 0.45, rgb, a, th)
  G.line(cx - r * 0.12, cy + r * 0.45, cx + r * 0.62, cy - r * 0.42, rgb, a, th)
end

local function glyph_cross(cx, cy, r, rgb, a, th)
  G.line(cx - r * 0.45, cy - r * 0.45, cx + r * 0.45, cy + r * 0.45, rgb, a, th)
  G.line(cx + r * 0.45, cy - r * 0.45, cx - r * 0.45, cy + r * 0.45, rgb, a, th)
end

local function glyph_crosshair(cx, cy, r, rgb, a, th)
  G.circle(cx, cy, r * 0.58, rgb, a, false, th)
  G.line(cx - r, cy, cx - r * 0.3, cy, rgb, a, th)
  G.line(cx + r * 0.3, cy, cx + r, cy, rgb, a, th)
  G.line(cx, cy - r, cx, cy - r * 0.3, rgb, a, th)
  G.line(cx, cy + r * 0.3, cx, cy + r, rgb, a, th)
end

local function glyph_hazard(cx, cy, r, rgb, a, th)
  G.polygon({ cx, cy - r * 0.9, cx + r, cy + r * 0.8, cx - r, cy + r * 0.8 }, rgb, a, false, th)
  G.line(cx, cy - r * 0.3, cx, cy + r * 0.25, rgb, a, th)
  G.circle(cx, cy + r * 0.52, th * 0.7, rgb, a, true)
end

local function glyph_watch(cx, cy, r, rgb, a, th)
  G.circle(cx, cy + r * 0.1, r * 0.78, rgb, a, false, th)
  G.line(cx, cy + r * 0.1, cx, cy - r * 0.4, rgb, a, th)
  G.line(cx, cy + r * 0.1, cx + r * 0.35, cy + r * 0.3, rgb, a, th)
  G.rect(cx - r * 0.25, cy - r * 0.98, r * 0.5, th * 1.2, rgb, a)
end

local function glyph_diamond(cx, cy, r, rgb, a, filled, th)
  G.polygon({ cx, cy - r, cx + r, cy, cx, cy + r, cx - r, cy }, rgb, a, filled, th)
end

-- The kill methods' art: silhouettes drawn in a box twice as wide as it is
-- high, from points given in that box (0 to 2 across, 0 to 1 down).
local PISTOL = { 0.10, 0.20, 1.62, 0.20, 1.62, 0.47, 0.74, 0.47, 0.66, 0.64, 0.56, 0.64, 0.50, 0.94, 0.16, 0.94, 0.27, 0.47,
  0.10, 0.47 }
local LONG_GUN = { 0.00, 0.30, 0.34, 0.37, 0.52, 0.30, 1.98, 0.30, 1.98, 0.42, 1.04, 0.42, 0.95, 0.54, 0.84, 0.54, 0.80,
  0.82, 0.62, 0.82, 0.66, 0.52, 0.44, 0.56, 0.00, 0.72 }
local SHOTGUN = { 0.00, 0.34, 0.40, 0.40, 0.60, 0.34, 1.98, 0.34, 1.98, 0.48, 0.92, 0.48, 0.86, 0.58, 0.72, 0.58, 0.70,
  0.70, 0.52, 0.64, 0.00, 0.76 }
local SMG = { 0.30, 0.26, 1.60, 0.26, 1.60, 0.36, 1.90, 0.36, 1.90, 0.46, 1.08, 0.46, 1.02, 0.92, 0.86, 0.92, 0.88, 0.46,
  0.70, 0.46, 0.64, 0.80, 0.46, 0.80, 0.50, 0.46, 0.30, 0.46 }
local BLADE = { 0.72, 0.36, 1.60, 0.36, 1.96, 0.50, 1.60, 0.62, 0.72, 0.62 }

local function method_art(kind, x, y, w, h, rgb, a, th)
  local k = math.min(w / 2, h)
  local ox, oy = x + (w - k * 2) * 0.5, y + (h - k) * 0.5
  local function shape(points, filled)
    local out = {}
    for i = 1, #points, 2 do
      out[#out + 1] = ox + points[i] * k
      out[#out + 1] = oy + points[i + 1] * k
    end
    G.polygon(out, rgb, a, filled ~= false, th)
  end
  local function box(u1, v1, u2, v2, filled)
    if filled == false then
      G.rect_outline(ox + u1 * k, oy + v1 * k, (u2 - u1) * k, (v2 - v1) * k, rgb, a, th)
    else
      G.rect(ox + u1 * k, oy + v1 * k, (u2 - u1) * k, (v2 - v1) * k, rgb, a)
    end
  end
  local function seg(u1, v1, u2, v2) G.line(ox + u1 * k, oy + v1 * k, ox + u2 * k, oy + v2 * k, rgb, a, th) end
  if kind == "pistol" or kind == "firearm" then
    shape(PISTOL)
  elseif kind == "rifle" then
    shape(LONG_GUN)
  elseif kind == "sniper" then
    shape(LONG_GUN)
    box(0.78, 0.12, 1.30, 0.22)
    seg(0.95, 0.22, 0.95, 0.30)
    seg(1.15, 0.22, 1.15, 0.30)
  elseif kind == "shotgun" then
    shape(SHOTGUN)
  elseif kind == "smg" then
    shape(SMG)
  elseif kind == "melee" then
    shape(BLADE)
    box(0.60, 0.22, 0.72, 0.76)
    box(0.08, 0.40, 0.60, 0.58)
  elseif kind == "fiber_wire" then
    box(0.06, 0.22, 0.24, 0.78)
    box(1.76, 0.22, 1.94, 0.78)
    local px, py = 0.24, 0.5
    for i = 1, 10 do
      local u = 0.24 + (1.76 - 0.24) * i / 10
      local v = 0.5 + 0.32 * math.sin(math.pi * i / 10)
      seg(px, py, u, v)
      px, py = u, v
    end
  elseif kind == "poison" then
    box(0.04, 0.26, 0.12, 0.74)
    seg(0.12, 0.5, 0.46, 0.5)
    box(0.46, 0.32, 1.36, 0.68, false)
    box(0.84, 0.36, 1.32, 0.64)
    seg(1.36, 0.5, 1.96, 0.5)
  elseif kind == "explosive" then
    box(0.30, 0.34, 1.62, 0.86, false)
    seg(0.72, 0.34, 0.72, 0.86)
    seg(1.18, 0.34, 1.18, 0.86)
    seg(1.40, 0.34, 1.52, 0.06)
    G.circle(ox + 1.54 * k, oy + 0.06 * k, th * 1.1, rgb, a, true)
  elseif kind == "headshot" then
    glyph_crosshair(ox + k, oy + k * 0.5, k * 0.5, rgb, a, th)
  elseif kind == "accident" then
    glyph_hazard(ox + k, oy + k * 0.52, k * 0.48, rgb, a, th)
  elseif kind == "person" then
    G.icon("person", ox + k, oy + k * 0.5, k * 0.5, { alpha = a, color = rgb })
  elseif kind == "suit" then
    G.icon("hitman", ox + k, oy + k * 0.5, k * 0.5, { alpha = a })
  else
    glyph_diamond(ox + k, oy + k * 0.5, k * 0.3, rgb, a, true)
  end
end

local function glyph_floor_arrow(cx, cy, r, up, rgb, a)
  if up then
    G.polygon({ cx, cy - r, cx + r, cy + r * 0.7, cx - r, cy + r * 0.7 }, rgb, a, true)
  else
    G.polygon({ cx, cy + r, cx + r, cy - r * 0.7, cx - r, cy - r * 0.7 }, rgb, a, true)
  end
end

-- Layout ---------------------------------------------------------------------

local function layout(h)
  -- 1.2x the 1080p sizes: the sheet sits in a corner and is read at a glance.
  local s = h / 1080 * 1.2
  return {
    s = s, w = math.floor(372 * s + 0.5), pad = 15 * s, th = math.max(1, 1.5 * s), hair = math.max(1, s),
    label = 13 * s, track = 2.0 * s, title = 26 * s, code = 13.5 * s, name = 20 * s, sub = 14.5 * s,
    chip = 14 * s, chip_h = 24 * s, chip_pad = 6 * s, chip_art = 25 * s, comp = 16.5 * s, desc = 14 * s,
    gap = 11 * s, icon_col = 25 * s, photo_w = 51 * s, photo_h = 68 * s,
  }
end

-- A condition: the art, the label, outlined in the colour of what it is.
local function chip_width(L, chip)
  return L.chip_pad * 2 + L.th + L.chip_art + L.chip_pad * 0.8 + tw(L.chip, chip.text, true)
end

local function draw_condition(L, x, y, chip, A)
  local w = chip_width(L, chip)
  G.rect(x, y, w, L.chip_h, chip.rgb, 0.12 * A)
  G.rect(x, y, L.th * 1.4, L.chip_h, chip.rgb, 0.95 * A)
  G.rect_outline(x, y, w, L.chip_h, chip.rgb, 0.55 * A, L.hair)
  local ax = x + L.chip_pad + L.th
  method_art(chip.art, ax, y + L.chip_h * 0.22, L.chip_art, L.chip_h * 0.56, chip.dim and MUTED or SOFT, A, L.th)
  local tx = ax + L.chip_art + L.chip_pad * 0.8
  local tww, th = obm.hud.text_size(L.chip, chip.text, true)
  G.text(tx, y + (L.chip_h - th) * 0.5, L.chip, chip.dim and MUTED or INK, A, chip.text, true, false)
  if chip.strike then
    G.line(tx - 1, y + L.chip_h * 0.52, tx + tww + 1, y + L.chip_h * 0.52, FAIL, A, L.th)
  end
  return w
end

-- A stamp: spaced capitals in an outlined box, landing from a larger size
-- in its first quarter second.
local function stamp_size(L, text)
  local size = L.label * 1.05
  return tracked_width(size, text, L.track, true) + L.pad * 0.9, size * 1.75
end

local function draw_stamp(L, right, cy, text, rgb, A, age)
  local w, h = stamp_size(L, text)
  local k = ease_out((age or 1) / 0.25)
  local grow = 1 + (1 - k) * 0.6
  local a = A * (0.25 + 0.75 * k)
  local sw, sh = w * grow, h * grow
  local x, y = right - w * 0.5 - sw * 0.5, cy - sh * 0.5
  G.rect(x, y, sw, sh, rgb, 0.14 * a)
  G.rect_outline(x, y, sw, sh, rgb, 0.95 * a, L.th)
  local size = L.label * 1.05 * grow
  local tww = tracked_width(size, text, L.track * grow, true)
  local _, th = obm.hud.text_size(size, text, true)
  tracked(x + (sw - tww) * 0.5, y + (sh - th) * 0.5, size, rgb, a, text, L.track * grow, true)
end

-- Two parts of a line with a dot between, the second cut to fit.
local function draw_pair(x, y, size, rgb, a, first, second, width, font)
  first = fit(size, first, width, font)
  G.text(x, y, size, rgb, a, first, font, false)
  if not second or second == "" then return end
  local fw, fh = obm.hud.text_size(size, first, font)
  local gap = size * 0.55
  local room = width - fw - gap * 2
  if room < size * 2 then return end
  G.circle(x + fw + gap, y + fh * 0.55, size * 0.1, DIM, a, true)
  G.text(x + fw + gap * 2, y, size, rgb, a, fit(size, second, room, font), font, false)
end

-- Photographs ----------------------------------------------------------------

local PHOTO_BACK = 0x141312

-- A top to bottom fade (gradient_rect runs left to right), in strips.
local function vfade(x, y, w, h, rgb, top_a, bottom_a)
  local steps = 8
  for i = 0, steps - 1 do
    local a = top_a + (bottom_a - top_a) * (i + 0.5) / steps
    G.rect(x, y + h * i / steps, w, h / steps, rgb, a)
  end
end

-- A head and shoulders outline, for a photograph not taken (yet).
local function silhouette(x, y, w, h, rgb, a)
  local cx = x + w * 0.5
  G.polygon({ cx - w * 0.46, y + h, cx - w * 0.36, y + h * 0.66, cx - w * 0.14, y + h * 0.58, cx + w * 0.14,
    y + h * 0.58, cx + w * 0.36, y + h * 0.66, cx + w * 0.46, y + h }, rgb, a, true)
  G.circle(cx, y + h * 0.34, w * 0.2, rgb, a, true)
end

local function photo_ready(t)
  return t.photo ~= nil and obm.hud.image_ready(t.photo)
end

-- A target's photograph in its frame, washed out and marked once they are down.
local function draw_photo(L, t, x, y, w, h, A, verdict_rgb)
  G.rect(x, y, w, h, PHOTO_BACK, A)
  if photo_ready(t) then
    G.image(t.photo, x, y, w, h, A * (t.dead and 0.7 or 1))
  else
    silhouette(x + w * 0.12, y + h * 0.2, w * 0.76, h * 0.8, 0x2c2a27, A)
  end
  vfade(x, y + h * 0.55, w, h * 0.45, 0x000000, 0.0, 0.5 * A)
  if t.dead then
    G.rect(x, y, w, h, verdict_rgb, 0.12 * A)
    local r = w * 0.26
    G.circle(x + w * 0.5, y + h * 0.44, r * 1.2, 0x000000, 0.32 * A, true)
    if t.ok == false then glyph_cross(x + w * 0.5, y + h * 0.44, r, FAIL, A, L.th * 1.6)
    else glyph_check(x + w * 0.5, y + h * 0.44, r, MET, A, L.th * 1.6) end
  end
  G.rect_outline(x, y, w, h, t.dead and verdict_rgb or RULE, A, L.hair)
end

-- The sheet ------------------------------------------------------------------

local function conditions_of(state, t)
  local c = state.contract
  local list = {}
  local required = c.settings.conditions == "required"
  local base = required and RED or AMBER
  local function add(text, met, art)
    local chip = { text = text:upper(), art = art, rgb = base }
    if t.dead then
      chip.rgb = met and MET or FAIL
      chip.strike = not met
      chip.dim = not met
    end
    list[#list + 1] = chip
  end
  if t.method ~= "any" then

    add(t.method_label, Rules.method_met(t.method, t.info), t.method)
  end
  if t.disguise.kind ~= "any" then
    add(t.disguise.label, Rules.disguise_met(t.disguise, t.info), t.disguise.kind == "suit" and "suit" or "person")
  end
  return list, required
end

local function render(state, player, markers, x, y, L, A, lt, height)
  local c = state.contract
  local W, pad, s = L.w, L.pad, L.s
  local right = x + W - pad
  local inner = W - pad * 2
  local cy = y

  if height then
    G.rect(x, y, W, height, PANEL, 0.88 * A)
    G.gradient_rect(x, y, W, height, 0x1a1816, 0.0, 0.35 * A)
    G.rect_outline(x, y, W, height, RULE, 0.9 * A, L.hair)
  end

  G.rect(x, cy, W, 3 * s, RED, A)
  cy = cy + 3 * s

  -- Targets.
  cy = cy + pad * 0.85
  for i, t in ipairs(c.targets) do
    local top = cy
    local nx = x + pad + L.photo_w + 12 * s
    local width = right - nx
    local icy = cy + L.name * 0.6
    local age = t.down_time and (lt - t.down_time) or 99
    local verdict = t.dead and (t.ok == false and "MISSED" or "ELIMINATED")
    local verdict_rgb = t.ok == false and FAIL or MET

    -- The right of the name: the distance, or the verdict.
    local right_w = 0
    if t.dead then
      right_w = stamp_size(L, verdict)
      draw_stamp(L, right, icy, verdict, verdict_rgb, A, age)
    else
      local a = obm.world.actor(t.ref)
      if a and player and markers ~= "none" then
        local dx, dy, dz = a.x - player.x, a.y - player.y, a.z - player.z
        local metres = math.floor(math.sqrt(dx * dx + dy * dy + dz * dz) / 100 + 0.5)
        local text = metres .. " M"
        local dw, dh = obm.hud.text_size(L.name * 0.82, text, true)
        local arrow = math.abs(dy) > FLOOR_HEIGHT and (L.name * 0.5) or 0
        G.text(right - dw - arrow, icy - dh * 0.5, L.name * 0.82, SOFT, A, text, true, false)
        if arrow > 0 then glyph_floor_arrow(right - arrow * 0.4, icy, arrow * 0.32, dy > 0, SOFT, A) end
        right_w = dw + arrow
      end
    end

    local name = fit(L.name, t.codename:upper(), width - right_w - 8 * s, true)
    local nw, nh = obm.hud.text_size(L.name, name, true)
    G.text(nx, icy - nh * 0.5, L.name, t.dead and MUTED or INK, A, name, true, false)
    if t.dead then G.line(nx - 1, icy + s, nx + nw + 1, icy + s, MUTED, 0.8 * A, L.th) end
    cy = cy + L.name * 1.22

    if not t.dead then
      local a = obm.world.actor(t.ref)
      local area = t.last_known or (a and a.room ~= "") and Names.area(a.room) or t.area
      draw_pair(nx, cy, L.sub, MUTED, A, t.outfit_label, area, width, false)
      cy = cy + L.sub * 1.35
    end

    local chips = conditions_of(state, t)
    if #chips > 0 then
      cy = cy + 3 * s
      local cx = nx
      for _, chip in ipairs(chips) do
        local w = chip_width(L, chip)
        if cx > nx and cx + w > right then
          cx = nx
          cy = cy + L.chip_h + 4 * s
        end
        draw_condition(L, cx, cy, chip, A)
        cx = cx + w + 5 * s
      end
      cy = cy + L.chip_h
    end
    cy = math.max(cy, top + L.photo_h) + L.gap
    draw_photo(L, t, x + pad, top, L.photo_w, L.photo_h, A, verdict_rgb)

    if t.dead and age < 1.2 then
      G.rect(x + L.hair, top - 5 * s, W - L.hair * 2, cy - top, verdict_rgb, (1 - age / 1.2) * 0.22 * A)
    end
    if i < #c.targets then
      G.rect(x + pad, cy - L.gap * 0.5, inner, L.hair, RULE, 0.55 * A)
      cy = cy + 4 * s
    end
  end

  -- Complications.
  if #c.complications > 0 then
    G.rect(x + pad, cy, inner, L.hair, RULE, A)
    cy = cy + pad * 0.85
    for _, comp in ipairs(c.complications) do
      local top = cy
      local nx = x + pad + L.icon_col
      local is_broken = comp.state == "broken"
      local icx, icy = x + pad + L.icon_col * 0.38, cy + L.comp * 0.6
      local rgb = is_broken and FAIL or INK
      local left = comp.seconds and math.max(0, comp.seconds - state.elapsed)
      local urgent = left and left < 60 and not is_broken
      local pulse = urgent and (0.55 + 0.45 * math.abs(math.sin(lt * 4))) or 1

      if comp.seconds then glyph_watch(icx, icy, L.comp * 0.42, urgent and FAIL or rgb, A * pulse, L.th)
      else glyph_diamond(icx, icy, L.comp * 0.26, rgb, A, is_broken, L.th) end

      local right_w = 0
      if is_broken then
        right_w = stamp_size(L, "FAILED")
        draw_stamp(L, right, icy, "FAILED", FAIL, A, comp.broken_time and (lt - comp.broken_time) or 99)
      elseif left then
        local text = format_time(left)
        local dw, dh = obm.hud.text_size(L.comp * 1.05, text, true)
        G.text(right - dw, icy - dh * 0.5, L.comp * 1.05, urgent and FAIL or INK, A * pulse, text, true, false)
        right_w = dw
      end
      local label = fit(L.comp, comp.label:upper(), right - nx - right_w - 8 * s, true)
      local _, lh = obm.hud.text_size(L.comp, label, true)
      G.text(nx, icy - lh * 0.5, L.comp, rgb, A, label, true, false)
      cy = cy + L.comp * 1.25

      if left and not is_broken then
        local bar = 3 * s
        local frac = clamp01(left / comp.seconds)
        G.rect(nx, cy, right - nx, bar, RULE, A)
        G.rect(nx, cy, (right - nx) * frac, bar, urgent and FAIL or AMBER, A * pulse)
        cy = cy + bar + 5 * s
      end
      local note = is_broken and comp.reason and ("Broken: " .. comp.reason) or comp.desc
      if note then
        for _, line in ipairs(wrap(L.desc, note, right - nx, false)) do
          G.text(nx, cy, L.desc, is_broken and FAIL or DIM, A, line, false, false)
          cy = cy + L.desc * 1.3
        end
      end
      cy = cy + L.gap * 0.7
      local age = comp.broken_time and (lt - comp.broken_time) or 99
      if is_broken and age < 1.2 then
        G.rect(x + L.hair, top - 4 * s, W - L.hair * 2, cy - top, FAIL, (1 - age / 1.2) * 0.25 * A)
      end
    end
  end

  -- The way out, once every target is down.
  if state.all_dead then
    local sh = L.label * 1.3 + L.sub * 1.35 + 12 * s
    G.rect(x + pad, cy, inner, sh, MET, 0.10 * A)
    G.rect(x + pad, cy, 3 * s, sh, MET, A)
    G.icon("exit", x + pad + 11 * s + L.sub * 0.6, cy + sh * 0.5, L.sub * 0.62, { alpha = A })
    local tx = x + pad + 11 * s + L.sub * 1.6
    tracked(tx, cy + 6 * s, L.label, MET, A, "ALL TARGETS DOWN", L.track, true)
    G.text(tx, cy + 6 * s + L.label * 1.3, L.sub, INK, A, "Reach the marked exit and leave", false, false)
    cy = cy + sh + pad * 0.7
  end

  -- The key that hides the sheet, and the contract's code.
  G.rect(x + pad, cy, inner, L.hair, RULE, A)
  cy = cy + pad * 0.6
  local bind = obm.input.binding_info("dossier")
  local key = bind and bind.keys[1] and string.upper(bind.keys[1]) or "TAB"
  local ks = L.label * 0.95
  local kw, kh = obm.hud.text_size(ks, key, true)
  local box_w, box_h = kw + 10 * s, kh + 4 * s
  G.rect_outline(x + pad, cy, box_w, box_h, DIM, A, L.hair)
  G.text(x + pad + 5 * s, cy + 2 * s, ks, MUTED, A, key, true, false)
  tracked(x + pad + box_w + 8 * s, cy + (box_h - ks * 1.15) * 0.5, ks, DIM, A, "HIDE DOSSIER", L.track, true)
  local cs = L.label * 1.15
  tracked(right - tracked_width(cs, c.code, L.track, true), cy + (box_h - cs * 1.15) * 0.5, cs, MUTED, A, c.code,
    L.track, true)
  cy = cy + box_h + pad * 0.9
  return cy - y
end

-- The dossier at the top right, under the compass and the other mods' boxes.
function Ui.dossier(state, player, markers)
  local h = obm.hud.size().h
  local L = layout(h)
  local lt = obm.mission.level_time()
  -- Slides in once the photographs are taken and the cover card lifts.
  local shown = state.photos and state.photos.finished and (obm.time.now() - state.photos.finished) or state.elapsed or 0
  local A = ease_out(shown / 0.45)
  G = NOOP
  local height = render(state, player, markers, 0, 0, L, A, lt)
  local x, y = obm.hud.place(L.w, height, "top_right")
  G = obm.hud
  render(state, player, markers, x + (1 - A) * 28 * L.s, y, L, A, lt, height)
  G = NOOP
end


-- The card over the screen while the camera visits the targets for their
-- photographs: the contract coming in, a frame per target that fills as
-- each is taken. k is how much it shows (it fades as the dossier slides in).
function Ui.photo_cover(state, k)
  local c, p = state.contract, state.photos
  local size = obm.hud.size()
  local L = layout(size.h)
  local s, A = L.s, k
  local n = #c.targets
  local gap = 16 * s
  local slot_w = math.min(138 * s, (size.w * 0.8 - gap * (n - 1)) / math.max(n, 1))
  local slot_h = slot_w * 4 / 3
  local title = 38 * s
  local col_w = math.max(600 * s, n * slot_w + (n - 1) * gap)
  local x = (size.w - col_w) * 0.5
  local total = 3 * s + 16 * s + L.label * 1.6 + title * 1.15 + L.sub * 1.4 + 24 * s + slot_h + L.label * 1.5
    + 18 * s + 3 * s + 10 * s + L.label
  local y = (size.h - total) * 0.5
  local now = obm.time.now()
  G = obm.hud

  G.rect(0, 0, size.w, size.h, 0x070707, A)
  vfade(0, size.h * 0.5, size.w, size.h * 0.5, 0x1a1816, 0.0, 0.6 * A)

  G.rect(x, y, col_w, 3 * s, RED, A)
  y = y + 3 * s + 16 * s
  tracked(x, y, L.label, RED, A, "ICA  //  SECURE TRANSMISSION", L.track, true)
  local signal = "LIVE"
  local blink = (math.floor(now * 2) % 2 == 0) and 1 or 0.35
  local sw = tracked_width(L.label, signal, L.track, true)
  tracked(x + col_w - sw, y, L.label, MUTED, A, signal, L.track, true)
  G.circle(x + col_w - sw - 9 * s, y + L.label * 0.55, 3.5 * s, RED, A * blink, true)
  y = y + L.label * 1.6
  G.text(x, y, title, INK, A, "RECEIVING CONTRACT", "heavy", false)
  y = y + title * 1.15
  draw_pair(x, y, L.sub, SOFT, A, (c.title or "Contract"), c.code, col_w, false)
  y = y + L.sub * 1.4 + 24 * s

  -- A frame per target.
  local row_x = x + (col_w - (n * slot_w + (n - 1) * gap)) * 0.5
  local done = 0
  for i, t in ipairs(c.targets) do
    local sx = row_x + (i - 1) * (slot_w + gap)
    local current = p and p.active and p.index == i
    G.rect(sx, y, slot_w, slot_h, PHOTO_BACK, A)
    if photo_ready(t) then
      done = done + 1
      G.image(t.photo, sx, y, slot_w, slot_h, A)
      vfade(sx, y + slot_h * 0.6, slot_w, slot_h * 0.4, 0x000000, 0.0, 0.5 * A)
      G.rect_outline(sx, y, slot_w, slot_h, RULE, A, L.hair)
    else
      silhouette(sx + slot_w * 0.12, y + slot_h * 0.2, slot_w * 0.76, slot_h * 0.8, current and 0x3a3733 or 0x221f1d, A)
      if current then
        -- A scan line running down the empty frame.
        local u = (now * 1.4) % 1
        G.rect(sx, y + slot_h * u, slot_w, 2 * s, RED, 0.8 * A)
        local trail = math.min(slot_h * u, 22 * s)
        vfade(sx, y + slot_h * u - trail, slot_w, trail, RED, 0.0, 0.2 * A)
        local pulse = 0.55 + 0.45 * math.abs(math.sin(now * 5))
        G.rect_outline(sx, y, slot_w, slot_h, RED, A * pulse, L.th)
        local label = "ACQUIRING"
        local lw = tracked_width(L.label * 0.85, label, L.track * 0.8, true)
        tracked(sx + (slot_w - lw) * 0.5, y + 8 * s, L.label * 0.85, RED, A * pulse, label, L.track * 0.8, true)
      else
        G.rect_outline(sx, y, slot_w, slot_h, RULE, 0.7 * A, L.hair)
      end
    end
    local name = fit(L.label, t.codename:upper(), slot_w, true)
    G.text(sx, y + slot_h + 6 * s, L.label, photo_ready(t) and INK or DIM, A, name, true, false)
  end
  y = y + slot_h + L.label * 1.5 + 18 * s

  -- Progress, and what is happening.
  local receiving = p and p.active and p.index <= n
  local frac = (n > 0 and receiving) and done / n or 1
  G.rect(x, y, col_w, 3 * s, RULE, A)
  G.rect(x, y, col_w * frac, 3 * s, RED, A)
  y = y + 3 * s + 10 * s
  local status = receiving and string.format("ESTABLISHING VISUAL  -  TARGET %d OF %d", p.index, n)
    or "CONTRACT RECEIVED"
  tracked(x, y, L.label, MUTED, A, status, L.track, true)
  local pct = string.format("%d%%", math.floor(frac * 100 + 0.5))
  tracked(x + col_w - tracked_width(L.label, pct, L.track, true), y, L.label, SOFT, A, pct, L.track, true)
  G = NOOP
end

-- The report ----------------------------------------------------------------
--
-- The contract over: the outcome, each target's photograph with how they
-- went, the complications, the mission's figures and the key that goes back
-- to the launcher. A card over the paused game, laid out like the start card.

local function stat_value(v)
  if v == nil then return "-" end
  return tostring(v)
end

local function report_body(state, x, y, col_w, L, A, now, lock)
  local c, r = state.contract, state.report
  local s = L.s
  local n = #c.targets
  local gap = 16 * s
  local slot_w = math.min(150 * s, (col_w - gap * (n - 1)) / math.max(n, 1))
  local slot_h = slot_w * 4 / 3
  local title = 38 * s
  local top = y
  local age = now - r.shown

  G.rect(x, y, col_w, 3 * s, RED, A)
  y = y + 3 * s + 16 * s
  tracked(x, y, L.label, RED, A, "ICA  //  CONTRACT REPORT", L.track, true)
  tracked(x + col_w - tracked_width(L.label, c.code, L.track, true), y, L.label, MUTED, A, c.code, L.track, true)
  y = y + L.label * 1.6
  G.text(x, y, title, r.success and INK or FAIL, A, r.success and "CONTRACT COMPLETE" or "CONTRACT FAILED", "heavy",
    false)
  y = y + title * 1.15
  local difficulty = Codes.difficulty(c.settings.difficulty).title
  draw_pair(x, y, L.sub, SOFT, A, c.title or "Contract", difficulty, col_w, false)
  y = y + L.sub * 1.4
  if not r.success and r.reason then
    y = y + 6 * s
    for _, line in ipairs(wrap(L.desc, r.reason, col_w, false)) do
      G.text(x, y, L.desc, FAIL, A, line, false, false)
      y = y + L.desc * 1.3
    end
  end
  y = y + 24 * s

  -- The targets: photograph, name, verdict, and the conditions.
  local row_x = x + (col_w - (n * slot_w + (n - 1) * gap)) * 0.5
  local bottom = y
  for i, t in ipairs(c.targets) do
    local sx = row_x + (i - 1) * (slot_w + gap)
    local verdict, rgb
    if not t.dead then
      verdict, rgb = "AT LARGE", MUTED
    elseif t.ok == false then
      verdict, rgb = "MISSED", FAIL
    else
      verdict, rgb = "ELIMINATED", MET
    end
    draw_photo(L, t, sx, y, slot_w, slot_h, A, rgb)
    local ty = y + slot_h + 8 * s
    G.text(sx, ty, L.label, t.dead and INK or SOFT, A, fit(L.label, t.codename:upper(), slot_w, true), true, false)
    ty = ty + L.label * 1.5
    local sw, sh = stamp_size(L, verdict)
    draw_stamp(L, sx + sw, ty + sh * 0.5, verdict, rgb, A, age - 0.35 - i * 0.18)
    ty = ty + sh + 8 * s
    for _, chip in ipairs(conditions_of(state, t)) do
      local rgb_c = t.dead and chip.rgb or DIM
      G.text(sx, ty, L.desc * 0.9, rgb_c, A, fit(L.desc * 0.9, chip.text, slot_w, true), true, false)
      ty = ty + L.desc * 1.25
    end
    bottom = math.max(bottom, ty)
  end
  y = bottom + 14 * s

  -- The complications, kept or broken.
  if #c.complications > 0 then
    G.rect(x, y, col_w, L.hair, RULE, A)
    y = y + 12 * s
    for _, comp in ipairs(c.complications) do
      local broken = comp.state == "broken"
      local rgb = broken and FAIL or MET
      local icy = y + L.comp * 0.6
      if comp.seconds then glyph_watch(x + L.icon_col * 0.38, icy, L.comp * 0.42, INK, A, L.th)
      else glyph_diamond(x + L.icon_col * 0.38, icy, L.comp * 0.26, INK, A, broken, L.th) end
      local status = broken and "BROKEN" or "KEPT"
      local stw = tracked_width(L.label, status, L.track, true)
      tracked(x + col_w - stw, icy - L.label * 0.6, L.label, rgb, A, status, L.track, true)
      local label = fit(L.comp, comp.label:upper(), col_w - L.icon_col - stw - 16 * s, true)
      local _, lh = obm.hud.text_size(L.comp, label, true)
      G.text(x + L.icon_col, icy - lh * 0.5, L.comp, INK, A, label, true, false)
      y = y + L.comp * 1.6
    end
    y = y + 4 * s
  end

  -- The mission's figures.
  local live = r.live
  local stats = {
    { "TIME", format_time(r.time or 0) },
    { "RATING", live.rating and string.upper(live.rating) or "-" },
    { "SHOTS FIRED", stat_value(live.shots_fired) },
    { "WITNESSES", stat_value(live.witnesses) },
    { "BODIES FOUND", stat_value(live.bodies_found) },
    { "INNOCENTS KILLED", stat_value(live.innocents_killed) },
  }
  G.rect(x, y, col_w, L.hair, RULE, A)
  y = y + 14 * s
  local cols = 3
  local cell_w = col_w / cols
  local value = 22 * s
  local cell_h = L.label * 1.5 + value * 1.2 + 12 * s
  for i, st in ipairs(stats) do
    local cx = x + ((i - 1) % cols) * cell_w
    local cy = y + math.floor((i - 1) / cols) * cell_h
    tracked(cx, cy, L.label * 0.9, MUTED, A, st[1], L.track, true)
    G.text(cx, cy + L.label * 1.5, value, INK, A, fit(value, st[2], cell_w - 12 * s, true), true, false)
  end
  y = y + math.ceil(#stats / cols) * cell_h + 6 * s

  -- The ways on, once the report has been up long enough to read: the same
  -- contract again, or back to the launcher.
  G.rect(x, y, col_w, 3 * s, RULE, A)
  y = y + 3 * s + 12 * s
  local ready = ease_out((age - lock) / 0.3)
  local pad = obm.input.pad_connected()
  local ks = L.label * 0.95
  local ka = A * (0.25 + 0.75 * ready)
  local box_h = select(2, obm.hud.text_size(ks, "A", true)) + 4 * s
  -- A key in its box, then its action, ending at right; returns where it starts.
  local function prompt(right, key, text)
    local kw = obm.hud.text_size(ks, key, true)
    local tw2 = tracked_width(ks, text, L.track, true)
    local box_w = kw + 10 * s
    local bx = right - tw2 - 8 * s - box_w
    G.rect_outline(bx, y, box_w, box_h, ready >= 1 and INK or DIM, ka, L.hair)
    G.text(bx + 5 * s, y + 2 * s, ks, INK, ka, key, true, false)
    tracked(right - tw2, y + (box_h - ks * 1.15) * 0.5, ks, SOFT, ka, text, L.track, true)
    return bx
  end
  local left = prompt(x + col_w, pad and "A" or "ENTER", "BACK TO RANDOMISER")
  prompt(left - 28 * s, pad and "Y" or "R", "REPLAY")
  y = y + box_h
  return y - top
end

function Ui.report(state, k, lock)
  local size = obm.hud.size()
  local L = layout(size.h)
  local s = L.s
  local now = obm.time.now()
  local col_w = math.min(size.w - 40 * s, math.max(640 * s, #state.contract.targets * (150 * s + 16 * s)))
  local x = (size.w - col_w) * 0.5
  G = NOOP
  local h = report_body(state, x, 0, col_w, L, k, now, lock)
  G = obm.hud
  G.rect(0, 0, size.w, size.h, 0x070707, 0.96 * k)
  vfade(0, size.h * 0.5, size.w, size.h * 0.5, 0x1a1816, 0.0, 0.6 * k)
  local y = math.max(20 * s, (size.h - h) * 0.5) + (1 - k) * 12 * s
  report_body(state, x, y, col_w, L, k, now, lock)
  G = NOOP
end

-- The dossier folded away: a slim tab with the progress, the clock and the
-- key that opens it again. Its width is set by the longest the figures can
-- be, so it holds still as the clock runs down.
function Ui.dossier_tab(state)
  local c = state.contract
  local L = layout(obm.hud.size().h)
  local s, pad = L.s, L.pad
  local down = 0
  for _, t in ipairs(c.targets) do
    if t.dead then down = down + 1 end
  end
  local count = string.format("%d / %d", down, #c.targets)
  local timer, timer_max
  for _, comp in ipairs(c.complications) do
    if comp.seconds and comp.state ~= "broken" then
      timer = format_time(math.max(0, comp.seconds - state.elapsed))
      timer_max = format_time(comp.seconds)
    end
  end
  local bind = obm.input.binding_info("dossier")
  local key = bind and bind.keys[1] and string.upper(bind.keys[1]) or "TAB"
  local ks = L.label * 0.95
  local kw, kh = obm.hud.text_size(ks, key, true)
  local count_w = tabular_width(L.comp, string.format("%d / %d", #c.targets, #c.targets), true)
  local timer_slot = timer and math.max(tabular_width(L.comp, timer_max, true), tabular_width(L.comp, timer, true))
  local timer_w = timer and (16 * s + L.comp + timer_slot) or 0
  local width = pad + count_w + timer_w + 14 * s + kw + 10 * s + pad
  local height = 3 * s + L.comp * 1.9
  local x, y = obm.hud.place(width, height, "top_right")
  G = obm.hud
  G.rect(x, y, width, height, PANEL, 0.88)
  G.rect_outline(x, y, width, height, RULE, 0.9, L.hair)
  G.rect(x, y, width, 3 * s, RED, 1)
  local mid = y + 3 * s + (height - 3 * s) * 0.5
  local cx = x + pad
  local _, ch = obm.hud.text_size(L.comp, count, true)
  tabular(cx, mid - ch * 0.5, L.comp, down == #c.targets and MET or INK, 1, count, true)
  cx = cx + count_w
  if timer then
    cx = cx + 16 * s
    glyph_watch(cx + L.comp * 0.4, mid, L.comp * 0.4, MUTED, 1, L.th)
    cx = cx + L.comp
    tabular(cx, mid - ch * 0.5, L.comp, INK, 1, timer, true)
    cx = cx + timer_slot
  end
  cx = cx + 14 * s
  G.rect_outline(cx, mid - (kh + 4 * s) * 0.5, kw + 10 * s, kh + 4 * s, DIM, 1, L.hair)
  G.text(cx + 5 * s, mid - kh * 0.5, ks, MUTED, 1, key, true, false)
  G = NOOP
end
-- A Reprisal-style marker chip, with an arrow when the point is on another floor.
local function draw_chip(sx, sy, h, accent_rgb, label, dist_text, icon_kind, dy, alpha)
  local sz = h * 0.0175
  local pad, icon_r, gap = sz * 0.38, sz * 0.45, sz * 0.35
  local lw, lh = obm.hud.text_size(sz, label)
  local dw = obm.hud.text_size(sz, dist_text)
  local arrow_w = math.abs(dy) > FLOOR_HEIGHT and (sz * 0.7) or 0
  local width = pad + icon_r * 2 + pad + lw + gap + dw + arrow_w + pad
  local height = lh + pad * 1.1
  local rule = math.max(2, sz * 0.1)
  local x = sx - width * 0.5
  local y = sy - height - rule - h * 0.008

  obm.hud.rect(x, y, width, height, BLACK, 0.78 * alpha)
  obm.hud.rect(x, y + height, width, rule, accent_rgb, 0.95 * alpha)
  local ix, iy = x + pad + icon_r, y + height * 0.5
  if icon_kind == "target" then
    obm.hud.icon_target(ix, iy, icon_r * 0.85, alpha)
  else
    obm.hud.icon("exit", ix, iy, icon_r * 0.9, { alpha = alpha })
  end
  local tx = x + pad + icon_r * 2 + pad
  local ty = y + (height - lh) * 0.5
  obm.hud.text(tx, ty, sz, WHITE, alpha, label, true, false)
  obm.hud.text(tx + lw + gap, ty, sz, YELLOW, alpha, dist_text, true, false)
  if arrow_w > 0 then
    local ax, ay, a = tx + lw + gap + dw + arrow_w * 0.55, y + height * 0.5, sz * 0.24
    if dy > 0 then
      obm.hud.polygon({ ax, ay - a, ax + a, ay + a, ax - a, ay + a }, WHITE, 0.9 * alpha, true)
    else
      obm.hud.polygon({ ax, ay + a, ax + a, ay - a, ax - a, ay - a }, WHITE, 0.9 * alpha, true)
    end
  end
end

-- Markers over the living targets within 45 m.
function Ui.markers(state, player)
  local h = obm.hud.size().h
  for _, t in ipairs(state.contract.targets) do
    local a = not t.dead and obm.world.actor(t.ref)
    if a and a.alive then
      local dx, dy, dz = a.x - player.x, a.y - player.y, a.z - player.z
      local metres = math.sqrt(dx * dx + dy * dy + dz * dz) / 100
      local sx, sy, visible = obm.hud.world_to_screen(a.x, a.y + 205, a.z)
      if metres <= 45 and visible then
        draw_chip(sx, sy, h, TARGET, t.codename:upper(), string.format("%dM", math.floor(metres + 0.5)), "target", dy, 0.95)
      end
    end
  end
end

-- The exit to reach once the targets are down, with an edge guide when it is
-- off-screen.
function Ui.exit_marker(state, player)
  local size = obm.hud.size()
  local h = size.h
  local pose = obm.camera.get_pose()
  for _, e in ipairs(state.contract.exits) do
    local dx, dy, dz = e.x - player.x, e.y - player.y, e.z - player.z
    local metres = string.format("%dM", math.floor(math.sqrt(dx * dx + dz * dz) / 100 + 0.5))
    local sx, sy, visible = obm.hud.world_to_screen(e.x, e.y + 120, e.z)
    if visible then
      draw_chip(sx, sy, h, GREEN, "EXIT", metres, "exit", dy, 0.95)
    elseif pose then
      local rx, fz = dx * pose.rx + dz * pose.rz, dx * pose.fx + dz * pose.fz
      local len = math.sqrt(rx * rx + fz * fz)
      if len > 1 then
        local ex = size.w * 0.5 + rx / len * size.w * 0.42
        local ey = size.h * 0.5 - fz / len * size.h * 0.40
        ex = math.max(h * 0.10, math.min(size.w - h * 0.10, ex))
        ey = math.max(h * 0.12, math.min(size.h - h * 0.10, ey))
        draw_chip(ex, ey, h, GREEN, "EXIT", metres, "exit", dy, 0.8)
      end
    end
  end
end

return Ui
