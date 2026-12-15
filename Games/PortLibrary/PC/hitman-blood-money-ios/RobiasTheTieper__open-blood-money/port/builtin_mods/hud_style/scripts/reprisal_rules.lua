-- The rules of Reprisal's HUD that need no drawing: the UI scale, the
-- osd.xml layout, the status alerts and the ammunition warning's flash, as
-- docs/development/reprisal-differences/hud.md records them. Pure functions
-- of their arguments, tested by tools/port/tests/hud_style_rules_test.lua.

local Rules = {}

-- Fitted to the van and point-of-interest positions in A New Life across
-- eight camera headings. The map turns about the player icon's centre,
-- slightly left and below the centre of the visible disc.
Rules.MAP_RANGE = 1510
function Rules.map_frame(cx, cy, radius, pose)
  local fx, fz = pose.fx, pose.fz
  local fl = math.sqrt(fx * fx + fz * fz)
  if fl > 0.0001 then fx, fz = fx / fl, fz / fl end
  local rx, rz = pose.rx, pose.rz
  local rl = math.sqrt(rx * rx + rz * rz)
  if rl > 0.0001 then rx, rz = rx / rl, rz / rl end
  local scale = radius / Rules.MAP_RANGE
  local frame = { cx = cx, cy = cy, radius = radius, ox = -0.12 * radius, oy = 0.06 * radius }
  -- A world offset from 47 as a screen offset from the disc's centre.
  function frame.offset(dx, dz)
    return frame.ox + (dx * rx + dz * rz) * scale, frame.oy - (dx * fx + dz * fz) * scale
  end
  -- A world direction as a screen angle, clockwise from up.
  function frame.angle(dx, dz)
    return math.atan(dx * rx + dz * rz, dx * fx + dz * fz)
  end
  return frame
end

-- CMapIconDraw's size and rotation flags apply even to icons which
-- Reprisal draws with the neutral marker in place of a dedicated glyph.
local placeholder = { [0] = true, [6] = true, [7] = true, [9] = true, [15] = true, [19] = true, [22] = true }

function Rules.neutral_icon(id)
  return id == 12 or placeholder[id] == true
end

function Rules.icon_rotates(id)
  return (0x2e4f43df >> id) & 1 == 0
end

-- Only Neutral and NeutralDead are faded, even when another type uses
-- the neutral artwork. These tints come from the CMapIconDraw table.
function Rules.icon_alpha(id)
  return (id == 12 or id == 17) and 0x65 / 255 or 1
end

function Rules.icon_size(id, r)
  local side = r * 0.474
  if id == 6 or id == 7 or id == 22 then return side * 1.5 end
  if id == 9 or (id >= 11 and id ~= 14) then return side * 0.75 end
  return side
end

-- The circular mask has a flat notch at the foot and two sloping sides.
Rules.NOTCH_TOP = 165 / 194
Rules.NOTCH_HALF = 44 / 194
Rules.NOTCH_SLOPE = 12 / 20

-- Axis-aligned bounds of a label or marker, relative to the disc centre.
-- A wide label can straddle the notch even with all four corners visible.
function Rules.disc_box(dx, dy, hx, hy, r)
  local x, y = math.abs(dx), math.abs(dy)
  local near_x, near_y = math.max(0, x - hx), math.max(0, y - hy)
  if near_x * near_x + near_y * near_y >= r * r then return "outside" end
  local top = Rules.NOTCH_TOP * r
  local half = Rules.NOTCH_HALF * r
  if dy - hy >= top and x + hx <= half + (dy - hy - top) * Rules.NOTCH_SLOPE then return "outside" end
  if dy + hy > top and x - hx < half + (dy + hy - top) * Rules.NOTCH_SLOPE then return "clip" end
  if (x + hx)^2 + (y + hy)^2 > r * r then return "clip" end
  return "inside"
end

-- The ring trails the centre of the icon as the player turns.
function Rules.player_ring(x, y, radius, facing)
  local offset = Rules.icon_size(10, radius) * 63 / 420
  return x - offset * math.sin(facing), y + offset * math.cos(facing)
end

-- Ground-plane equivalent of mpul. Normalise small turns and follow the
-- shortest arc for large ones so a U-turn never passes through zero.
local function map_facing(old, icon, t)
  local x, z = old.fx, old.fz
  if x == icon.fx and z == icon.fz then return x, z end
  if x == 0 and z == 0 then return icon.fx, icon.fz end
  local dot = x * icon.fx + z * icon.fz
  if dot > 0 then
    local u, v = x + (icon.fx - x) * t, z + (icon.fz - z) * t
    local length = math.sqrt(u * u + v * v)
    return u / length, v / length
  end
  local angle = math.atan(x * icon.fz - z * icon.fx, dot) * t
  local c, s = math.cos(angle), math.sin(angle)
  return x * c - z * s, x * s + z * c
end

-- CMapIconDraw keeps the previous frame's transforms by object, including
-- icons outside the disc. Use game time, so pausing also stops interpolation.
function Rules.map_icons(icons, previous, dt)
  local current, layers = {}, {}
  local t = math.min(1, 2 * dt)
  for _, icon in ipairs(icons) do
    if icon.current and icon.type_id ~= 14 then
      local old = previous and previous[icon.ref]
      if old then
        icon.x = old.x + (icon.x - old.x) * t
        icon.z = old.z + (icon.z - old.z) * t
        icon.fx, icon.fz = map_facing(old, icon, t)
      end
      current[icon.ref] = icon
      local id = icon.type_id
      if not layers[id] then layers[id] = {} end
      table.insert(layers[id], icon)
    end
  end
  return layers, current
end

-- Vehicle map objects face along local +Z in the garage and at the hotel.
-- map_icons supplies -Z, so turn the nose of the drawing through a half turn.
function Rules.vehicle_polygon(vertices, x, y, scale, angle)
  local c, s = -scale * math.cos(angle), -scale * math.sin(angle)
  local out = {}
  for i = 1, #vertices, 2 do
    local u, v = vertices[i], vertices[i + 1]
    out[i], out[i + 1] = x + u * c - v * s, y + u * s + v * c
  end
  return out
end

-- UI scale ------------------------------------------------------------------

-- TabletTargetUIWidth and PhoneTargetUIWidth from specifications.xml.
Rules.TARGET_UI_WIDTH = 1920
local PHONE_UI_WIDTH = 1366
-- DisableUIScaling (registered off).
Rules.DISABLE_UI_SCALING = false
-- Reprisal works this out in single precision: (int)(1920.0f / 1.7777778f)
-- is 1080, where doubles would give 1079.
local function single(x)
  return (string.unpack("f", string.pack("f", x)))
end
local ASPECT_16_9 = single(1.7777778)

-- The 2D GUI's scale S for a w by h screen: the GUI is designed for a
-- T x T/1.778 screen fitted inside the real one.
function Rules.ui_scale(w, h, target_width)
  if Rules.DISABLE_UI_SCALING or w <= 0 or h <= 0 then return 1 end
  local t = target_width or Rules.TARGET_UI_WIDTH
  if single(w / h) <= ASPECT_16_9 then return w / t end
  return h / math.floor(single(t / ASPECT_16_9))
end

-- osd.xml ------------------------------------------------------------------

local function clamp(v, lo, hi)
  return math.max(lo, math.min(hi, v))
end

-- The rectangles (x, y, w, h, y down) of the osd.xml elements the HUD uses on
-- a w by h screen with UI scale s and dp HUD units per Android dp. touch
-- picks the touch version (0), else the keyboard and mouse or gamepad one
-- (1, 2). mirror (the port's left-handed touch layout) moves the minimap to
-- the top left. The PC has no display cut-out, so notch_adjust does nothing.
function Rules.layout(w, h, s, dp, touch, mirror, touch_tablet)
  local L = {}
  -- MinimapGroup: 200dp high, clamped to 23-33% of the screen height, square.
  local d = clamp(200 * dp, 0.23 * h, 0.33 * h)
  -- The touch layout follows the whole window, even with a letterboxed picture.
  local phone = dp > 0 and h / dp <= 480
  if touch and touch_tablet ~= nil then phone = not touch_tablet end
  local inset = 40 * (phone and Rules.ui_scale(w, h, PHONE_UI_WIDTH) or s)
  if touch then
    local x = mirror and inset or w - inset - d
    L.minimap = { x = x, y = inset, w = d, h = d }
  else
    L.minimap = { x = inset, y = h - inset - d, w = d, h = d }
  end
  -- CompassGroup, top right: 2% down, 20% wide, 80px high. The letters'
  -- box (compass_text) starts 30px down.
  local cw = 0.2 * w
  L.compass = { x = w - cw, y = 0.02 * h, w = cw, h = 80 * s }
  L.compass_text_y = L.compass.y + 30 * s
  -- OriginalBarsGroup: 20% by 20% (30% high on a phone). original_bars is
  -- 36% of it high with an aspect of 3.973; the trespass and camera icons
  -- are 17% of its width, square.
  local gw, gh = 0.2 * w, 0.2 * h
  local bh = 0.36 * gh
  local bw = 3.973 * bh
  local side = 0.17 * gw
  if touch then
    -- Top right under the compass, the bars 90px down, mirrored; the icons
    -- 90px below a line 40% down the group.
    local gx, gy = w - gw, 0.02 * h
    L.bars = { x = gx + (gw - bw) * 0.5, y = gy + 90 * s, w = bw, h = bh, mirrored = true }
    local iy = gy + 0.4 * gh + 90 * s
    L.trespass_icon = { x = gx, y = iy, w = side, h = side }
    L.camera_icon = { x = gx + 0.22 * gw, y = iy, w = side, h = side }
  else
    -- Bottom left, 10px in and 2% up, the bars at its bottom and the icons
    -- standing on them, 5% and 30% in.
    local gx, bottom = 10 * s, h - 0.02 * h
    L.bars = { x = gx + (gw - bw) * 0.5, y = bottom - bh, w = bw, h = bh, mirrored = false }
    local iy = bottom - bh - side
    L.trespass_icon = { x = gx + 0.05 * gw, y = iy, w = side, h = side }
    L.camera_icon = { x = gx + 0.30 * gw, y = iy, w = side, h = side }
  end
  return L
end

-- Where the status icons go on the minimap element (x, y, d: its top left
-- and side): with both, two at scale 0.11 side by side; with one, one at
-- scale 0.139. Returns a list of { kind, x, y, scale }, centres y down.
function Rules.minimap_status_icons(x, y, d, trespassing, camera)
  local cx, cy = x + d * 0.5, y + d * 0.5
  if trespassing and camera then
    return {
      { kind = "trespass", x = cx - 0.055 * d, y = cy + 0.39 * d, scale = 0.11 },
      { kind = "camera", x = cx + 0.055 * d, y = cy + 0.39 * d, scale = 0.11 },
    }
  end
  local kind = camera and "camera" or (trespassing and "trespass" or "trespass_off")
  return { { kind = kind, x = cx, y = cy + 0.387 * d, scale = 0.139 } }
end

-- Arc fills -------------------------------------------------------------------

-- The part of each minimap arc shown, 0 to 1: the HUD alpha-tests the arc's
-- mask against a level of min(256, (1 - floor(suspicion) / 100) * 256) for
-- suspicion (0 to 100) and (1 - health) * 256 for health (0 to 1).
function Rules.suspicion_fill(suspicion)
  local level = math.min(256, (1 - math.floor(suspicion) / 100) * 256)
  return clamp(1 - level / 256, 0, 1)
end

function Rules.health_fill(health)
  return clamp(health, 0, 1)
end

-- Status alerts ---------------------------------------------------------------

-- Colours as Reprisal keeps them, 0xAARRGGBB.
Rules.ALERTED = 0x7fda0000
Rules.SUSPICIOUS = 0x7fe9c616
Rules.NOTICE = 0x7fffffff
-- OSD sounds: OSDSND_Hint_ExclamationMark, OSDSND_Hint and
-- OSDSND_Binocular_ZoomIn in the game's OSD sound set.
Rules.SOUND_NOTICE, Rules.SOUND_CLEAR, Rules.SOUND_SUSPICION = 18, 19, 20
Rules.TEXT_TIME = 5
Rules.BLEND_TIME = 0.05
Rules.FLASH_HOLD = 1.85
Rules.FLASH_END = 2.65

Rules.FLAG_CAMERA = 1
Rules.FLAG_TRESPASSING = 2

-- Each byte of a towards b.
function Rules.lerp_colour(a, b, t)
  t = clamp(t, 0, 1)
  local out = 0
  for shift = 0, 24, 8 do
    local x = (a >> shift) & 0xff
    local y = (b >> shift) & 0xff
    out = out | (math.floor(x + (y - x) * t + 0.5) << shift)
  end
  return out
end

function Rules.new_alerts()
  return {
    target = 0, -- the colour the ring blends to
    colour = 0, -- the ring's colour now
    from = 0,
    blend = Rules.BLEND_TIME,
    flash_from = 0,
    flash_to = 0,
    flash_time = Rules.FLASH_END,
    flash = 0, -- the screen-edge flash's colour now
    text = nil, -- the status text shown, or nil
    timer = 0,
    prev_flags = 0,
  }
end

-- What the state asks for: colour, text, sound and whether a change of flags
-- forces a new alert.
function Rules.alert_choice(enabled, suspicion, flags, prev_flags)
  if not enabled then return 0, nil, nil, false end
  if suspicion > 75 then return Rules.ALERTED, "alerted", Rules.SOUND_SUSPICION, false end
  if suspicion > 50 then return Rules.SUSPICIOUS, "suspicious", Rules.SOUND_SUSPICION, false end
  if flags == 0 then return 0, nil, Rules.SOUND_CLEAR, false end
  local text = "trespassing"
  if flags & Rules.FLAG_CAMERA ~= 0 then
    -- With the camera flag, TRESPASSING only as trespassing begins.
    if (prev_flags & Rules.FLAG_TRESPASSING) < (flags & Rules.FLAG_TRESPASSING) then
      text = "trespassing"
    else
      text = "camera"
    end
  end
  return Rules.NOTICE, text, Rules.SOUND_NOTICE, flags ~= prev_flags
end

local function flash_colour(s)
  local t = s.flash_time
  if t < Rules.BLEND_TIME then return Rules.lerp_colour(s.flash_from, s.flash_to, t / Rules.BLEND_TIME) end
  if s.flash_to == 0 then return 0 end
  if t < Rules.FLASH_HOLD then return s.flash_to end
  if t < Rules.FLASH_END then
    return Rules.lerp_colour(s.flash_to, 0, (t - Rules.FLASH_HOLD) / (Rules.FLASH_END - Rules.FLASH_HOLD))
  end
  return 0
end

-- One frame of dt seconds. flags is FLAG_TRESPASSING and FLAG_CAMERA as they
-- apply. Returns the OSD sound to play, or nil.
function Rules.update_alerts(s, enabled, suspicion, flags, dt)
  -- The text's timer, the ring's blend and the flash run on frame time.
  if s.text then
    s.timer = s.timer - dt
    if s.timer <= 0 then s.text, s.timer = nil, 0 end
  end
  s.blend = math.min(Rules.BLEND_TIME, s.blend + dt)
  s.colour = Rules.lerp_colour(s.from, s.target, s.blend / Rules.BLEND_TIME)
  s.flash_time = math.min(Rules.FLASH_END, s.flash_time + dt)
  s.flash = flash_colour(s)

  local colour, text, sound, forced = Rules.alert_choice(enabled, suspicion, flags, s.prev_flags)
  s.prev_flags = flags
  if not forced and (colour == s.target or colour == s.colour) then return nil end

  local was = s.colour
  s.from, s.target, s.blend = was, colour, 0
  -- Falling from ALERTED to SUSPICIOUS writes no new text.
  if not (colour == Rules.SUSPICIOUS and was == Rules.ALERTED) then
    if text then
      s.text, s.timer = text, Rules.TEXT_TIME
    else
      s.text, s.timer = nil, 0
    end
  end
  -- A new flash from the flash's colour now: in over 0.05 s, held until
  -- 1.85 s and out by 2.65 s; to nothing it only blends out over 0.05 s.
  s.flash_from, s.flash_to, s.flash_time = s.flash, colour, 0
  if not enabled then return nil end
  return sound
end

-- Ammunition warnings ---------------------------------------------------------

-- The warning itself is the game's (obm.player.ammo_warning,
-- ReprisalAmmoWarningRule). The flashing warning's alpha, 55 to 255 over 256, at clock t seconds.
function Rules.ammo_flash_alpha(t)
  return math.floor(155 + 100 * math.sin(6 * t)) / 255
end

return Rules
