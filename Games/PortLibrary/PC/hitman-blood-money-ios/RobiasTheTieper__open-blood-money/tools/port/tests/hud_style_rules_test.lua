-- Host test of the Reprisal HUD's rules (port/builtin_mods/hud_style/scripts/reprisal_rules.lua)
-- against docs/development/reprisal-differences/hud.md. Run with
-- lua5.4 tools/port/tests/hud_style_rules_test.lua from the repository root.

package.path = "port/builtin_mods/hud_style/scripts/?.lua;" .. package.path
local Rules = require("reprisal_rules")

local failures = 0

local function check(cond, what)
  if not cond then
    failures = failures + 1
    io.stderr:write("FAIL: " .. what .. "\n")
  end
end

local function near(a, b, what, eps)
  check(math.abs(a - b) <= (eps or 1e-4), string.format("%s: %g, expected %g", what, a, b))
end

-- The hotel limousine faces the camera when its map object's -Z points
-- away from us. A quarter turn should rotate its nose around the centre.
local car = Rules.vehicle_polygon({ 0, -1, 0, 1 }, 30, 40, 10, 0)
near(car[2], 50, "hotel car nose")
near(car[4], 30, "hotel car tail")
car = Rules.vehicle_polygon({ 0, -1, 0, 1 }, 30, 40, 10, math.pi / 2)
near(car[1], 20, "turned car nose")
near(car[2], 40, "turned car height")
near(car[3], 40, "turned car tail")

local function vehicle(ref, x, fx, current)
  return { type_id = 5, kind = "vehicle", ref = ref, x = x, z = 10, fx = fx, fz = fx == 0 and 1 or 0, current = current }
end
local layers, cache = Rules.map_icons({ vehicle(9, 0, 0, true), vehicle(7, 10, 1, true), vehicle(1, 0, 0, false) }, nil, 0)
check(layers[5][1].ref == 9 and layers[5][2].ref == 7, "same-type icon order")
check(not cache[1] and #layers[5] == 2, "exclude other floors")
layers, cache = Rules.map_icons({ vehicle(9, 100, 1, true) }, cache, 0.1)
near(cache[9].x, 20, "map movement")
near(cache[9].fx, math.sin(math.pi / 10), "map facing")
layers, cache = Rules.map_icons({ vehicle(9, 100, 1, true), vehicle(7, 100, 1, true) }, cache, 0)
near(cache[9].x, 20, "map paused")
near(cache[7].x, 100, "returning icon starts at current position")
layers, cache = Rules.map_icons({ vehicle(7, 100, -1, true) }, cache, 0.25)
near(math.abs(cache[7].fz), 1, "halfway through a U-turn")

-- On the Retroid (1280 x 960, 320 dpi) the vans, road and player all
-- rotate about one point. Pixel centres below are from A New Life, with
-- the camera facing the street, then the house. No screenshots needed.
do
  local layout = Rules.layout(1280, 960, Rules.ui_scale(1280, 960), 2, false, false)
  local m = layout.minimap
  local cx, cy, r = m.x + m.w / 2, m.y + m.w * 239 / 500, m.w * 194 / 500
  near(cx, 196, "Retroid disc centre x", 0.5)
  near(cy, 757, "Retroid disc centre y", 0.5)
  near(r, 123, "Retroid disc radius", 0.5)
  for _, view in ipairs({
    { yaw = 73.7, van = { 142.5, 742.6 }, ring = { 178.3, 772.4 } },
    { yaw = 189.8, van = { 179.0, 809.9 }, ring = { 189.7, 763.7 } },
  }) do
    local yaw, direction = math.rad(view.yaw), math.rad(94.4)
    local fx, fz = math.sin(yaw), math.cos(yaw)
    local frame = Rules.map_frame(cx, cy, r, { fx = fx * 0.9, fz = fz * 0.9, rx = fz, rz = -fx })
    local u, v = frame.offset(-1814.38 - (-1938), -3145.89 - (-3682))
    near(cx + u, view.van[1], "projected van x", 1)
    near(cy + v, view.van[2], "projected van y", 1)
    local a = frame.angle(math.sin(direction), math.cos(direction))
    local x, y = Rules.player_ring(cx + frame.ox, cy + frame.oy, r, a)
    near(x, view.ring[1], "turning player x", 1)
    near(y, view.ring[2], "turning player y", 1)
  end
  local touch = Rules.layout(1280, 960, Rules.ui_scale(1280, 960), 2, true, false).minimap
  near(touch.x + touch.w, 1280 - m.x, "phone touch right inset")
  near(touch.y, m.x, "phone touch top inset")
  local wide = Rules.ui_scale(2340, 1080)
  near(Rules.layout(2340, 1080, wide, 3, true, true).minimap.x, 56.25, "wide phone touch inset")
  near(Rules.layout(2340, 1080, wide, 2, true, true).minimap.x, 40, "540 dp tablet touch inset")
  near(Rules.layout(2340, 1080, wide, 2, true, true, false).minimap.x, 56.25, "forced phone layout")
  near(Rules.layout(2340, 1080, wide, 3, true, true, true).minimap.x, 40, "forced tablet layout")
  local heli = { type_id = 22, kind = "helicopter", ref = 8, current = true }
  local animals = { type_id = 15, kind = "animal", ref = 9, current = true }
  local icons = Rules.map_icons({ heli, animals }, nil, 0)
  check(icons[22][1] == heli and icons[15][1] == animals, "vector markers include helicopter and animal")
  check(Rules.neutral_icon(22) and Rules.neutral_icon(15) and not Rules.neutral_icon(5), "neutral glyph selection")
  check(Rules.icon_rotates(15) and not Rules.icon_rotates(22), "neutral glyph rotation flags")
  near(Rules.icon_size(22, r), 2 * Rules.icon_size(15, r), "large and small neutral markers")
end

-- Partial symbols at the rim and long room names over the notch.
check(Rules.disc_box(0, 0, 10, 10, 100) == "inside", "centre visible")
check(Rules.disc_box(88, 88, 19, 19, 100) == "clip", "tile corner still on disc")
check(Rules.disc_box(110, 0, 8, 8, 100) == "outside", "beyond rim")
check(Rules.disc_box(0, 87, 32, 3, 100) == "clip", "label spans notch")
check(Rules.disc_box(0, 93, 8, 5, 100) == "outside", "hidden by notch")
local none = Rules.map_icons({ { current = true, type_id = 14, ref = 1 } }, nil, 0)
check(next(none) == nil, "unused icon has no layer")

-- Record vector calls with no image loader. ID 10 is the separate player
-- drawing, and ID 14 is CMapObject::None.
do
  local Markers = require("reprisal_markers")
  local types = {
    [0] = { "sewer" }, { "ladder" }, { "point_of_interest" }, { "power_switch" }, { "elevator" },
    { "vehicle" }, { "stairs_down" }, { "stairs_up" }, { "exit" }, { "pickup" },
    [11] = { "person", "guard" }, [12] = { "person", "civilian" }, [13] = { "target", "target" },
    [15] = { "animal" }, [16] = { "dead", "guard" }, [17] = { "dead", "civilian" },
    [18] = { "dead", "target" }, [19] = { "dead_animal" }, [20] = { "person", "police" },
    [21] = { "dead", "police" }, [22] = { "helicopter" }, [23] = { "person", "vip" },
    [24] = { "dead", "vip" }, [25] = { "stairs" }, [26] = { "ica" }, [27] = { "guard_quarters" },
    [28] = { "target", "optional_target" }, [29] = { "dead", "optional_target" },
  }
  local draws, colors, marker, extent
  local function point(x, y)
    check(math.max(math.abs(x), math.abs(y)) <= extent + 0.001, "marker bounds " .. marker.id)
  end
  local function record(kind, rgb, alpha)
    check(type(rgb) == "number" and alpha >= 0 and alpha <= 1, "marker colour and alpha")
    draws[#draws + 1] = kind
    colors[rgb] = true
  end
  local function rect(x, y, w, h, rgb, alpha)
    point(x, y)
    point(x + w, y + h)
    record("rect", rgb, alpha)
  end
  obm = { hud = {
    rect = rect, rect_outline = rect,
    line = function(x, y, u, v, rgb, alpha)
      point(x, y)
      point(u, v)
      record("line", rgb, alpha)
    end,
    circle = function(x, y, radius, rgb, alpha)
      point(x - radius, y - radius)
      point(x + radius, y + radius)
      record("circle", rgb, alpha)
    end,
    polygon = function(points, rgb, alpha)
      check(#points >= 6 and #points % 2 == 0, "valid polygon")
      for i = 1, #points, 2 do point(points[i], points[i + 1]) end
      record("polygon", rgb, alpha)
    end,
  } }
  for id = 0, 29 do
    if id ~= 10 and id ~= 14 then
      local spec = types[id]
      local alpha = Rules.icon_alpha(id)
      near(alpha, (id == 12 or id == 17) and 101 / 255 or 1, "type alpha " .. id)
      for _, angle in ipairs({ 0, math.pi / 4, math.pi / 2, math.pi }) do
        draws, colors = {}, {}
        marker = { id = id, kind = spec[1], role = spec[2], x = 0, y = 0, angle = angle }
        extent = Markers.reach(id, marker.kind, 123)
        Markers.draw(marker, 123, alpha)
        check(#draws > 0, "marker drawn " .. id)
        if id == 3 or id == 27 then check(draws[1] == "polygon", "diamond backing") end
        if id == 17 then check(#draws == 1 and draws[1] == "polygon", "civilian body X") end
        if id == 23 then check(colors[0xffffff] and draws[#draws] == "polygon", "VIP star") end
        if id == 24 then check(colors[0x7040b8], "VIP body") end
        if id == 28 then check(colors[0xffffff] and not colors[0xdf202f], "optional target reticle") end
        if id == 29 then check(colors[0xaaaaaa], "optional target body") end
      end
    end
  end
  obm = nil
end

-- Exercise the optional atlas without distributing its pixels with the tests.
do
  local draws, loads = {}, 0
  obm = { hud = {
    load_image = function()
      loads = loads + 1
      return { id = 5, w = 4032, h = 3024 }
    end,
    image_region = function(...)
      local d = { ... }
      check(d[1] == 5 and d[6] >= 0 and d[7] >= 0 and d[6] + d[8] <= 4032 and d[7] + d[9] <= 3024,
        "sprite inside atlas")
      draws[#draws + 1] = d
    end,
  } }
  local Map = require("reprisal_map")
  check(Map.available() and Map.available() and loads == 1, "load local artwork once")
  Map.marker({ id = 5, x = 70, y = 40, angle = math.pi / 2 }, 100, 1)
  near(draws[1][10], 270, "vehicle sprite follows +Z")
  near(draws[1][2] + draws[1][4] / 2, 70, "vehicle stays centred")
  Map.marker({ id = 8, x = 70, y = 40, angle = math.pi / 2 }, 100, 1)
  near(draws[2][10], 0, "exit stays upright")
  Map.marker({ id = 12, x = 0, y = 0, angle = 0 }, 100, 1)
  Map.marker({ id = 9, x = 0, y = 0, angle = 0 }, 100, 1)
  check(draws[3][6] == draws[4][6] and draws[3][7] == draws[4][7], "placeholder uses neutral artwork")
  near(draws[3][4], 0.75 * draws[1][4], "small icon scale")
  Map.player(80, 60, 100, math.pi / 2)
  near(draws[5][2] + draws[5][4] / 2, 80, "player turns around the icon centre x")
  near(draws[5][3] + draws[5][5] / 2, 60, "player turns around the icon centre y")
  for _, health in ipairs({ false, true }) do
    for level = 0, 256 do
      draws = {}
      Map.bar({ x = 0, y = 0, w = 500 }, health, 1 - level / 256, 0xffffff)
      check(#draws == (level == 256 and 0 or level == 0 and 1 or 2), "arc draw count")
      if #draws == 2 then
        near(draws[1][3] + draws[1][5], draws[2][3], "arc strip meets rest of bar")
      end
    end
  end
  obm = nil
end

-- UI scale: W / 1920 up to 16:9, else H / 1080 ((int)(1920.0f / 1.7777778f) in
-- single precision).
near(Rules.ui_scale(1920, 1080), 1, "scale 1080p")
near(Rules.ui_scale(1280, 960), 1280 / 1920, "scale 4:3")
near(Rules.ui_scale(2560, 1080), 1, "scale 21:9")
near(Rules.ui_scale(2400, 1080), 1, "scale 20:9")

-- osd.xml at 1920 x 1080 with 1 unit per dp: the minimap is clamped up to 23%.
local L = Rules.layout(1920, 1080, 1, 1, false, false)
near(L.minimap.w, 0.23 * 1080, "minimap size at 200dp")
near(L.minimap.x, 40, "minimap left")
near(L.minimap.y + L.minimap.h, 1040, "minimap bottom")
L = Rules.layout(1920, 1080, 1, 2, false, false)
near(L.minimap.w, 0.33 * 1080, "minimap size clamped down")
L = Rules.layout(1920, 1080, 1, 1.5, true, false)
near(L.minimap.x + L.minimap.w, 1880, "touch minimap right")
near(L.minimap.y, 40, "touch minimap top")
-- The bars: 7.2% of the height, aspect 3.973, centred in a group 10px in.
L = Rules.layout(1920, 1080, 1, 1, false, false)
near(L.bars.h, 77.76, "bars height")
near(L.bars.x, 10 + (384 - 3.973 * 77.76) * 0.5, "bars left")
near(L.bars.y + L.bars.h, 1058.4, "bars bottom")
near(L.trespass_icon.x, 29.2, "trespass icon left")
near(L.camera_icon.x, 125.2, "camera icon left")
near(L.trespass_icon.y + L.trespass_icon.h, L.bars.y, "icons stand on the bars")
near(L.compass.x, 1536, "compass left")
near(L.compass.h, 80, "compass height")

-- Status icons on the minimap.
local icons = Rules.minimap_status_icons(0, 0, 100, true, true)
check(#icons == 2 and icons[1].kind == "trespass" and icons[2].kind == "camera", "both status icons")
near(icons[1].x, 44.5, "pair left")
near(icons[2].x, 55.5, "pair right")
near(icons[1].y, 89, "pair height")
icons = Rules.minimap_status_icons(0, 0, 100, false, false)
check(#icons == 1 and icons[1].kind == "trespass_off", "grey trespass icon")
near(icons[1].y, 88.7, "single height")
for _, camera in ipairs({ false, true }) do
  icons = Rules.minimap_status_icons(0, 0, 100, not camera, camera)
  check(#icons == 1 and icons[1].kind == (camera and "camera" or "trespass"), "single active warning")
  near(icons[1].scale, 0.139, "single status scale")
end

-- Arc fills.
near(Rules.suspicion_fill(0), 0, "suspicion empty")
near(Rules.suspicion_fill(49.9), 0.49, "suspicion floored")
near(Rules.suspicion_fill(100), 1, "suspicion full")
near(Rules.health_fill(0.4), 0.4, "health")

-- Colour blending.
check(Rules.lerp_colour(0, Rules.ALERTED, 1) == Rules.ALERTED, "lerp end")
check(Rules.lerp_colour(Rules.ALERTED, 0, 0) == Rules.ALERTED, "lerp start")
check(Rules.lerp_colour(0, 0x7f000000, 0.5) == 0x40000000, "lerp alpha")

-- Alerts: trespassing, then the camera, then the camera clears.
local T, C = Rules.FLAG_TRESPASSING, Rules.FLAG_CAMERA
local s = Rules.new_alerts()
check(Rules.update_alerts(s, true, 0, 0, 0.016) == nil, "quiet start")
check(Rules.update_alerts(s, true, 0, T, 0.016) == Rules.SOUND_NOTICE, "trespass sound")
check(s.text == "trespassing" and s.timer == Rules.TEXT_TIME, "trespass text")
Rules.update_alerts(s, true, 0, T, 0.1)
check(s.colour == Rules.NOTICE, "ring blended in")
check(Rules.update_alerts(s, true, 0, T | C, 0.016) == Rules.SOUND_NOTICE, "camera forces an alert")
check(s.text == "camera", "camera text while trespassing goes on")
Rules.update_alerts(s, true, 0, T, 0.016)
check(s.text == "trespassing", "trespassing as soon as the camera flag clears")
-- The camera alone, then trespassing begins with it.
s = Rules.new_alerts()
Rules.update_alerts(s, true, 0, C, 0.016)
check(s.text == "camera", "camera alone")
Rules.update_alerts(s, true, 0, C | T, 0.016)
check(s.text == "trespassing", "trespassing begins with the camera on")
-- The text lasts 5 s.
for _ = 1, 51 do Rules.update_alerts(s, true, 0, C | T, 0.1) end
check(s.text == nil, "text gone after 5 s")
-- Suspicion: ALERTED, then falling to SUSPICIOUS writes no text but flashes.
s = Rules.new_alerts()
check(Rules.update_alerts(s, true, 80, 0, 0.016) == Rules.SOUND_SUSPICION, "alerted sound")
check(s.text == "alerted", "alerted text")
Rules.update_alerts(s, true, 80, 0, 1)
check(Rules.update_alerts(s, true, 60, 0, 0.016) == Rules.SOUND_SUSPICION, "falling to suspicious")
check(s.text == "alerted" and s.flash_to == Rules.SUSPICIOUS and s.flash_time == 0, "no new text, a new flash")
-- Rising from SUSPICIOUS to ALERTED writes the text.
s = Rules.new_alerts()
Rules.update_alerts(s, true, 60, 0, 1)
check(s.text == "suspicious", "suspicious text")
Rules.update_alerts(s, true, 90, 0, 0.016)
check(s.text == "alerted", "rising to alerted")
-- Clearing: the text goes and the ring and flash blend out in 0.05 s.
Rules.update_alerts(s, true, 90, 0, 1)
check(Rules.update_alerts(s, true, 10, 0, 0.016) == Rules.SOUND_CLEAR, "clear sound")
check(s.text == nil, "cleared text")
Rules.update_alerts(s, true, 10, 0, 0.06)
check(s.colour == 0 and s.flash == 0, "ring and flash out")
-- The flash: in over 0.05 s, held to 1.85 s, out by 2.65 s.
s = Rules.new_alerts()
Rules.update_alerts(s, true, 0, T, 0)
Rules.update_alerts(s, true, 0, T, 0.025)
check(s.flash == Rules.lerp_colour(0, Rules.NOTICE, 0.5), "flash half in")
Rules.update_alerts(s, true, 0, T, 1.0)
check(s.flash == Rules.NOTICE, "flash held")
Rules.update_alerts(s, true, 0, T, 1.225)
near(s.flash >> 24, 0x7f * 0.5, "flash half out", 1)
Rules.update_alerts(s, true, 0, T, 1)
check(s.flash == 0, "flash over")
-- With the alerts off nothing shows and nothing sounds.
s = Rules.new_alerts()
check(Rules.update_alerts(s, false, 90, T, 0.016) == nil and s.text == nil, "alerts off")

-- The flashing ammunition warning.
near(Rules.ammo_flash_alpha(0), 155 / 255, "flash alpha")

if failures > 0 then
  io.stderr:write(failures .. " failure(s)\n")
  os.exit(1)
end
print("hud_style rules: all passed")
