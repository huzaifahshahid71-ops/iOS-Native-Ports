-- Procedural minimap symbols. All dimensions scale with the icon's side,
-- including the large and small variants of the neutral marker.
local Rules = require("reprisal_rules")
local Markers = {}
local PURE, BLACK = 0xffffff, 0x000000

-- A polygon given in units of u about x, y.
local function shape(x, y, u, pts, rgb, alpha)
  local out = {}
  for i = 1, #pts, 2 do
    out[i] = x + pts[i] * u
    out[i + 1] = y + pts[i + 1] * u
  end
  obm.hud.polygon(out, rgb, alpha)
end

-- Navigation symbols: white tiles edged in black, with black glyphs,
-- measured from Reprisal's Switch screenshots. The glyphs are in fractions
-- of the white tile's side from its top left corner. Ladders get a larger
-- tile than stairs, as in Reprisal.
local STAIRS = { 0.099, 0.904, 0.099, 0.5803, 0.3402, 0.5803, 0.3402, 0.3391, 0.5814, 0.3391, 0.5814, 0.0979,
  0.906, 0.0979, 0.906, 0.1824, 0.6659, 0.1824, 0.6659, 0.4236, 0.4247, 0.4236, 0.4247, 0.6648, 0.1835, 0.6648,
  0.1835, 0.904 }
local STAIRS_ARROWS = { x = 0.809, up = { 0.1314, 0.390, 0.607 }, down = { 0.1314, 0.726, 0.906 } }
-- A ladder's left rail with its rungs reaching into the right rail, and the
-- right rail.
local LADDER = {
  { 0.0958, 0.1002, 0.1913, 0.1002, 0.1913, 0.1951, 0.5424, 0.1951, 0.5424, 0.2901, 0.1913, 0.2901,
    0.1913, 0.4580, 0.5424, 0.4580, 0.5424, 0.5530, 0.1913, 0.5530, 0.1913, 0.7059, 0.5424, 0.7059,
    0.5424, 0.8009, 0.1913, 0.8009, 0.1913, 0.9121, 0.0958, 0.9121 },
  { 0.4946, 0.1002, 0.5901, 0.1002, 0.5901, 0.9121, 0.4946, 0.9121 },
}
local LADDER_ARROWS = { x = 0.7952, up = { 0.1209, 0.2486, 0.4322 }, down = { 0.1268, 0.5677, 0.7628 } }
-- The exit: a frame open on its right, and an arrow out through the gap.
local EXIT = {
  { 0.1149, 0.1319, 0.633, 0.1319, 0.633, 0.3521, 0.5419, 0.3521, 0.5419, 0.2181, 0.2064, 0.2181,
    0.2064, 0.7802, 0.5419, 0.7802, 0.5419, 0.667, 0.633, 0.667, 0.633, 0.8926, 0.1149, 0.8926 },
  { 0.3851, 0.443, 0.7451, 0.443, 0.7451, 0.3213, 0.9149, 0.5128, 0.7451, 0.7043, 0.7451, 0.5774, 0.3851, 0.5774 },
}

-- The white tile of half side s centred on x, y, with its black edge; returns
-- its top left corner and side.
local function nav_tile(x, y, side)
  local s, edge = 0.4 * side, 0.06 * side
  obm.hud.rect(x - s - edge, y - s - edge, 2 * (s + edge), 2 * (s + edge), BLACK, 1)
  obm.hud.rect(x - s, y - s, 2 * s, 2 * s, PURE, 1)
  return x - s, y - s, 2 * s
end

-- Up and down arrows in a tile: each half width, then the apex and base of
-- the up arrow and the base and apex of the down one.
local function tile_arrows(x0, y0, side, arrows)
  local ax = arrows.x
  local w, a, b = table.unpack(arrows.up)
  shape(x0, y0, side, { ax, a, ax + w, b, ax - w, b }, BLACK, 1)
  w, b, a = table.unpack(arrows.down)
  shape(x0, y0, side, { ax - w, b, ax + w, b, ax, a }, BLACK, 1)
end

-- A top-down car built from a symmetric body, two windows and a pair
-- of lights. In local coordinates the nose is at y = -1.
local function car_panel(right)
  local panel = {}
  for i = 1, #right do panel[i] = right[i] end
  for i = #right - 1, 1, -2 do
    panel[#panel + 1] = -right[i]
    panel[#panel + 1] = right[i + 1]
  end
  return panel
end

local CAR = {
  car_panel({ 0.25, -1, 0.38, -0.95, 0.45, -0.83, 0.45, -0.48,
    0.53, -0.42, 0.53, -0.36, 0.45, -0.39, 0.45, 0.87, 0.41, 0.96, 0.33, 1 }),
  car_panel({ 0.2, -0.45, 0.4, -0.42, 0.36, -0.15 }),
  car_panel({ 0.36, 0.41, 0.39, 0.69, 0.24, 0.71 }),
  { -0.39, -0.82, -0.25, -0.95, -0.23, -0.88, -0.35, -0.79 },
  { 0.39, -0.82, 0.25, -0.95, 0.23, -0.88, 0.35, -0.79 },
}

local function vehicle(m, side)
  -- A partially visible car is drawn once per clip row. Turn the panels once.
  if not m.car then
    m.car = {}
    for i, pts in ipairs(CAR) do
      m.car[i] = Rules.vehicle_polygon(pts, m.x, m.y, side * 0.485, m.angle)
    end
  end
  for i, pts in ipairs(m.car) do obm.hud.polygon(pts, i == 1 and BLACK or 0x6e7e8a, 1) end
end

local ELEVATOR_ARROWS = { x = 0.8, up = { 0.11, 0.22, 0.41 }, down = { 0.11, 0.54, 0.73 } }

local function tile(m, side)
  local x, y, w = nav_tile(m.x, m.y, side)
  if m.kind == "stairs" then
    shape(x, y, w, STAIRS, BLACK, 1)
    tile_arrows(x, y, w, STAIRS_ARROWS)
  elseif m.kind == "elevator" then
    -- A person inside the lift, with the travel arrows to the right.
    obm.hud.rect_outline(x + 0.09 * w, y + 0.09 * w, 0.55 * w, 0.82 * w, BLACK, 1, 0.05 * w)
    obm.hud.circle(x + 0.36 * w, y + 0.27 * w, 0.06 * w, BLACK, 1, true, nil, 12)
    shape(x, y, w, { 0.24, 0.36, 0.48, 0.36, 0.48, 0.56, 0.43, 0.56,
      0.43, 0.79, 0.38, 0.79, 0.38, 0.57, 0.34, 0.57, 0.34, 0.79, 0.29, 0.79,
      0.29, 0.56, 0.24, 0.56 }, BLACK, 1)
    tile_arrows(x, y, w, ELEVATOR_ARROWS)
  elseif m.kind == "ladder" then
    for _, pts in ipairs(LADDER) do shape(x, y, w, pts, BLACK, 1) end
    tile_arrows(x, y, w, LADDER_ARROWS)
  else
    for _, pts in ipairs(EXIT) do shape(x, y, w, pts, BLACK, 1) end
  end
end

-- Compact lettering in strokes keeps the glyphs inside the diamonds even
-- at small sizes, independently of the HUD font or language.
local function lettering(x, y, unit, strokes, rgb)
  for _, line in ipairs(strokes) do
    for i = 3, #line, 2 do
      obm.hud.line(x + line[i - 2] * unit, y + line[i - 1] * unit, x + line[i] * unit,
        y + line[i + 1] * unit, rgb, 1, math.max(1, unit * 0.85))
    end
  end
end

local HQ = {
  { -2.6, -2.5, -2.6, 2.5 }, { -0.7, -2.5, -0.7, 2.5 }, { -2.6, 0, -0.7, 0 },
  { 0.8, -2, 2.6, -2, 2.6, 2, 0.8, 2, 0.8, -2 }, { 1.7, 1, 3, 3 },
}
local ICA = {
  { -3, -3, -3, 3 }, { 0.5, -2.5, -1.5, -2.5, -1.5, 2.5, 0.5, 2.5 },
  { 1, 3, 2.2, -3, 3.5, 3 }, { 1.4, 1, 3.1, 1 },
}

local function diamond(m, side)
  local x, y, s = m.x, m.y, side * 0.49
  local border = { x, y - s, x + s, y, x, y + s, x - s, y }
  obm.hud.polygon(border, BLACK, 0.75)
  obm.hud.polygon(border, PURE, 1, false, s * 0.09)
  if m.kind == "power_switch" then
    shape(x, y, s, { -0.12, -0.5, 0.25, -0.5, 0, -0.12, 0.27, -0.12, -0.15, 0.6,
      -0.02, 0.03, -0.31, 0.03 }, PURE, 1)
  elseif m.kind == "guard_quarters" then
    shape(x, y, s, { -0.39, -0.38, 0, -0.32, 0.39, -0.38, 0.35, -0.1, 0.39, 0.12,
      0.3, 0.33, 0, 0.54, -0.3, 0.33, -0.39, 0.12, -0.35, -0.1 }, PURE, 1)
    lettering(x, y, s * 0.087, HQ, BLACK)
  elseif m.kind == "ica" then
    lettering(x, y, s * 0.115, ICA, PURE)
  else
    shape(x, y, s, { -0.14, -0.54, 0.14, -0.54, 0.07, 0.15, -0.07, 0.15 }, PURE, 1)
    obm.hud.rect(x - s * 0.11, y + s * 0.25, s * 0.22, s * 0.22, PURE, 1)
  end
end

-- The centre of a person's disc trails the map position. The separate
-- pointer curves around its edge and turns together with the disc.
local function pointer(x, y, angle, side, half, base, tip, rgb, alpha)
  local sin, cos = math.sin(angle), math.cos(angle)
  local points = { x + sin * tip * side, y - cos * tip * side }
  for i = -4, 4 do
    local u = half * i / 4
    local v = math.sqrt(base * base - u * u)
    points[#points + 1] = x + (u * cos + v * sin) * side
    points[#points + 1] = y + (u * sin - v * cos) * side
  end
  obm.hud.polygon(points, rgb, alpha)
end

local function neutral(m, side, alpha)
  local x, y = m.x - math.sin(m.angle) * side * 0.095, m.y + math.cos(m.angle) * side * 0.095
  pointer(x, y, m.angle, side, 0.16, 0.28, 0.40, PURE, alpha)
  obm.hud.circle(x, y, side * 0.22, PURE, alpha, true, nil, 24)
end

local function reticle(x, y, angle, side, rgb)
  obm.hud.circle(x, y, side * 0.24, rgb, 1, false, side * 0.042, 32)
  for k = 0, 3 do
    local a = angle + k * math.pi / 2
    local dx, dy = math.cos(a) * side, math.sin(a) * side
    obm.hud.line(x + dx * 0.115, y + dy * 0.115, x + dx * 0.29, y + dy * 0.29, rgb, 1, side * 0.044)
  end
  obm.hud.circle(x, y, side * 0.046, rgb, 1, true, nil, 12)
end

local function star(x, y, angle, side)
  local points = {}
  for i = 0, 9 do
    local a = angle + i * math.pi / 5
    local radius = side * (i % 2 == 0 and 0.275 or 0.13)
    points[#points + 1] = x - radius * math.sin(a)
    points[#points + 1] = y + radius * math.cos(a)
  end
  obm.hud.polygon(points, PURE, 1)
end

local FACE = { guard = 0xbeac44, police = 0x4461bf, target = 0xdf202f, optional_target = PURE, vip = PURE }

local function person(m, side)
  local rgb = FACE[m.role]
  local x, y = m.x - math.sin(m.angle) * side * 0.11, m.y + math.cos(m.angle) * side * 0.11
  obm.hud.circle(x, y, side * 0.38, BLACK, 0.5, true, nil, 36)
  obm.hud.circle(x, y, side * 0.36, rgb, 1, false, side * 0.026, 36)
  pointer(x, y, m.angle, side, 0.32, 0.395, 0.60, BLACK, 0.5)
  pointer(x, y, m.angle, side, 0.27, 0.425, 0.58, rgb, 1)
  if m.kind == "target" then
    reticle(x, y, m.angle, side, rgb)
  elseif m.role == "vip" then
    star(x, y, m.angle, side)
  else
    obm.hud.circle(x, y, side * 0.245, rgb, 1, true, nil, 24)
  end
end

local BODY = {
  guard = { 0x918333, 0.8 }, police = { 0x3c56ac, 0.9 }, vip = { 0x7040b8, 1 },
  target = { 0xa11b25, 0.9 }, optional_target = { 0xaaaaaa, 0.75 },
}

-- Use a single polygon so the centre of a translucent X is not double blended.
local function cross(x, y, angle, size, rgb, alpha)
  local points = {}
  local dx, dy = math.cos(angle) * size, math.sin(angle) * size
  local function vertex(u, v)
    points[#points + 1] = x + u * dx - v * dy
    points[#points + 1] = y + u * dy + v * dx
  end
  for i = 1, 4 do
    vertex(0.25, 0)
    vertex(1, 0.75)
    vertex(0.75, 1)
    dx, dy = -dy, dx
  end
  obm.hud.polygon(points, rgb, alpha)
end

local function body(m, side, alpha)
  if m.role == "civilian" then
    cross(m.x, m.y - 0.03 * side, 0, side * 0.19, PURE, alpha)
    return
  end
  local rgb, opacity = table.unpack(BODY[m.role])
  local edge = m.role == "vip" and 0.008 or 0.02
  obm.hud.circle(m.x, m.y, side * (0.36 + edge), BLACK, 0.5, false, side * (0.08 + 2 * edge), 36)
  cross(m.x, m.y, m.angle, side * 0.26, BLACK, 0.5)
  obm.hud.circle(m.x, m.y, side * 0.36, rgb, opacity, false, side * 0.08, 36)
  cross(m.x, m.y, m.angle, side * 0.24, rgb, opacity)
end

local tiles = { exit = true, ladder = true, stairs = true, elevator = true }
local diamonds = { point_of_interest = true, power_switch = true, guard_quarters = true, ica = true }

function Markers.draw(m, r, alpha)
  local side = Rules.icon_size(m.id, r)
  if Rules.neutral_icon(m.id) then
    neutral(m, side, alpha)
  elseif tiles[m.kind] then
    tile(m, side)
  elseif diamonds[m.kind] then
    diamond(m, side)
  elseif m.kind == "vehicle" then
    vehicle(m, side)
  elseif m.kind == "dead" then
    body(m, side, alpha)
  else
    person(m, side)
  end
end

-- Extent along either screen axis, for the circular clip and notch.
function Markers.reach(id, kind, r)
  local side = Rules.icon_size(id, r)
  if tiles[kind] then return side * 0.46 end
  if kind == "vehicle" then return side * 0.53 end
  if kind == "dead" then return side * 0.39 end
  return side * 0.5
end

return Markers
