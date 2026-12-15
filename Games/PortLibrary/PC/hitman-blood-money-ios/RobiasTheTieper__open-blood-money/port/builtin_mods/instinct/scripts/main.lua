-- Instinct mode, as Feral's Hitman: Blood Money - Reprisal has it
-- (docs/development/reprisal-differences/instinct-and-highlights.md).
-- Hold the binding (a tap of the touch button toggles it): time runs at 70 %
-- at once, the picture fades to grey over half a second, the music quietens,
-- the game's sounds lose their highs, and Reprisal's Instinct sounds play.
-- Within 1000 units of 47 (origin to origin) targets and VIPs are
-- highlighted in dark red, guards and police in dark grey, and Reprisal's
-- tracked objects (anything with an action, security cameras, explosives and
-- bomb places, and the climbable drainpipes and windows of Reprisal's
-- overrides file) in khaki. Instinct is refused during cut sequences and the
-- special cameras, and turned off by the map, the pickup menu and the
-- syringe used on an item (scripts/instinct_state.lua).
--
-- The highlights are the port's highlight renderer (obm.fx.highlight_overlay),
-- drawn after the grey picture so they keep their colours; obm.instinct
-- chooses the objects.

local State = require("instinct_state")

-- Reprisal's preference defaults.
-- InstinctModeRange is unset in Reprisal: the static 1000 units (10 m).
local RANGE = 1000
-- InstinctModeTimeMultiplier.
local TIME_SCALE = 0.7
-- InstinctModeMusicVolumePercent, faded over a twentieth of a second.
local MUSIC = 0.5
local DUCK_SECONDS = 0.05
-- InstinctModeLowpassPercent.
local HIGHS = 0.67
-- InstinctModeGenericVolumePercent: these sound objects of M01.
local GENERIC = 0.4
local M01_EMITTERS = { "CelloMusic", "Mulher_Dulce_YardMusic", "Waterfall", "WaterfallRumble", "Waterfall_Extra" }
-- InstinctModeHipHopVolumePercent: every sound object of M00 named HipHop.
local HIPHOP = 0.2

-- Reprisal's colours (0xAARRGGBB words), red, green, blue and alpha from 0 to 1.
local TARGET = { fill = { 0.176, 0.071, 0.063, 0.851 }, outline = { 0.549, 0.118, 0.110, 1.0 } }
local GUARD = { fill = { 0.133, 0.133, 0.133, 0.851 }, outline = { 0.812, 0.812, 0.812, 1.0 } }
local OBJECT = { fill = { 0.522, 0.502, 0.384, 0.851 }, outline = { 0.776, 0.765, 0.678, 1.0 } }
local CATEGORY = { object = OBJECT, climbable = OBJECT }

local instinct = State.new()
-- How far the music is lowered (0 to 1), and whether the sounds are changed.
local duck = 0
local ducked = false
local highs_low = false
-- VIPs seen alive: Reprisal never removes a VIP's highlight, so a dead VIP keeps it.
local vips = {}

obm.on("scene_loaded", function()
  instinct = State.new()
  vips = {}
end)

local function approach(value, target, rate, dt)
  local step = rate * dt
  if value < target then return math.min(value + step, target) end
  return math.max(value - step, target)
end

local function distance(a, b)
  local dx, dy, dz = a.x - b.x, a.y - b.y, a.z - b.z
  return math.sqrt(dx * dx + dy * dy + dz * dz)
end

-- The level's own music emitters Instinct lowers further: M01's named ones
-- and M00's HipHop.
local function level_emitters(on)
  local scene = string.upper(obm.scene.name() or "")
  if scene:find("^M01") then
    local list = {}
    for i, name in ipairs(M01_EMITTERS) do list[i] = { name, volume = on and GENERIC or 1 } end
    return list
  elseif scene:find("^M00") then
    return { { "HipHop", volume = on and HIPHOP or 1, all = true } }
  end
end

local function overlay(ref, colours, subobjects)
  obm.fx.highlight_overlay(ref, colours.fill, colours.outline, subobjects)
end

-- Targets first, then guards, then objects nearest first: the first highlight
-- of a geom is the one drawn, and the renderer takes only so many.
local function highlight(player)
  local guards = {}
  for _, actor in ipairs(obm.world.actors()) do
    local role = actor.role
    if role == "vip" and actor.alive then vips[actor.ref] = true end
    if distance(actor, player) < RANGE then
      if vips[actor.ref] or (actor.alive and (role == "target" or role == "optional_target" or role == "vip")) then
        overlay(actor.ref, TARGET)
      elseif actor.alive and (role == "guard" or role == "police") then
        guards[#guards + 1] = actor.ref
      end
    end
  end
  for _, ref in ipairs(guards) do overlay(ref, GUARD) end
  -- An override of Reprisal's file may name some mesh sub-objects only.
  for _, object in ipairs(obm.instinct.objects(RANGE)) do
    overlay(object.ref, CATEGORY[object.category] or OBJECT, object.subobjects)
  end
end

obm.on("frame", function(dt)
  dt = dt or 0
  local player = obm.world.player()
  local game = player and obm.instinct.state()
  local active = State.step(instinct, game, obm.input.binding_down("instinct"), dt, obm.instinct.sound)
  -- The time cap applies at once; slower scales of other code still win.
  obm.time.set_scale_cap(active and TIME_SCALE or 1)
  -- The music fades at its own rate; the highs and the level's emitters
  -- change at once.
  duck = approach(duck, active and 1 or 0, 1 / DUCK_SECONDS, dt)
  if active ~= highs_low then
    obm.audio.set_high_gain(active and HIGHS or 1)
    highs_low = active
  end
  if duck > 0 or ducked then
    local music = 1 - (1 - MUSIC) * duck
    obm.audio.duck_music(music, music)
    local emitters = level_emitters(active)
    if emitters then obm.instinct.duck_emitters(emitters, music, music) end
    ducked = duck > 0
  end
  if instinct.blend > 0 and player then
    obm.fx.set_highlight_style({ saturation = 1 - instinct.blend, occluder = player.ref, pulse = 0 })
  end
  if active and player then highlight(player) end
end)
