-- Host test of Reprisal's Instinct switch and fade
-- (port/builtin_mods/instinct/scripts/instinct_state.lua) against
-- docs/development/reprisal-differences/instinct-and-highlights.md. Run with
-- lua5.4 tools/port/tests/instinct_state_test.lua from the repository root.

package.path = "port/builtin_mods/instinct/scripts/?.lua;" .. package.path
local State = require("instinct_state")

local failures = 0

local function check(cond, what)
  if not cond then
    failures = failures + 1
    io.stderr:write("FAIL: " .. what .. "\n")
  end
end

local function near(a, b, what)
  check(math.abs(a - b) <= 1e-4, string.format("%s: %g, expected %g", what, a, b))
end

local function game(extra)
  local g = { input = true }
  for k, v in pairs(extra or {}) do g[k] = v end
  return g
end

local DT = 0.05
local sounds = {}
local function sound(on) sounds[#sounds + 1] = on end

-- Hold to use with a keyboard or gamepad, with the on and off sounds.
local s = State.new()
check(not State.step(s, game(), false, DT, sound), "off at first")
check(State.step(s, game(), true, DT, sound), "on while held")
check(State.step(s, game(), true, DT, sound), "stays on while held")
check(not State.step(s, game(), false, DT, sound), "off on release")
check(#sounds == 2 and sounds[1] == true and sounds[2] == false, "sound 0x10 on, 0x11 off")

-- The fade: linear over 0.5 s from the change, both ways.
s = State.new()
State.step(s, game(), true, DT, nil)
near(s.blend, 0, "blend on the frame of the change")
State.step(s, game(), true, 0.1, nil)
near(s.blend, 0.2, "blend after 0.1 s")
State.step(s, game(), true, 0.2, nil)
near(s.blend, 0.6, "blend after 0.3 s")
State.step(s, game(), true, 0.2, nil)
near(s.blend, 1, "blend after 0.5 s")
State.step(s, game(), false, DT, nil)
near(s.blend, 1, "blend on the frame of the release")
State.step(s, game(), false, 0.25, nil)
near(s.blend, 0.5, "blend 0.25 s after the release")
State.step(s, game(), false, 0.3, nil)
near(s.blend, 0, "blend 0.55 s after the release")

-- A paused game (no game time) takes no input and holds the fade.
s = State.new()
check(not State.step(s, game(), true, 0, nil), "no change while paused")

-- A block (a cut sequence) turns Instinct off and refuses it; a key still
-- held turns it back on when the block ends.
s = State.new()
State.step(s, game(), true, DT, nil)
check(not State.step(s, game({ cut_sequence = true }), true, DT, nil), "off in a cut sequence")
check(not State.step(s, game({ camera = true }), true, DT, nil), "refused with a special camera")
check(State.step(s, game(), true, DT, nil), "back on after the block, key held")

-- The map turns it off; the key must be pressed again.
s = State.new()
State.step(s, game(), true, DT, nil)
check(not State.step(s, game({ map = true }), true, DT, nil), "off when the map opens")
check(not State.step(s, game(), true, DT, nil), "stays off after the map, key held")
State.step(s, game(), false, DT, nil)
check(State.step(s, game(), true, DT, nil), "on with a new press")

-- Touch: each tap toggles; the pickup menu turns it off and restores it.
s = State.new()
local touch = game({ touch = true })
check(State.step(s, touch, true, DT, nil), "touch tap on")
check(State.step(s, touch, true, DT, nil), "touch stays on")
check(not State.step(s, game({ touch = true, pickup = true }), true, DT, nil), "off while the pickup menu is open")
check(State.step(s, touch, true, DT, nil), "restored when the pickup menu closes")
check(not State.step(s, touch, false, DT, nil), "touch tap off")

-- Keyboard: the pickup menu turns it off with no restore.
s = State.new()
State.step(s, game(), true, DT, nil)
State.step(s, game({ pickup = true }), true, DT, nil)
check(not State.step(s, game(), true, DT, nil), "no restore after the pickup menu on a keyboard")

-- The syringe on an item turns it off.
s = State.new()
State.step(s, game(), true, DT, nil)
check(not State.step(s, game({ injecting = true }), true, DT, nil), "off when injecting an item")

-- An inactive input control takes no request.
s = State.new()
check(not State.step(s, game({ input = false }), true, DT, nil), "no change without input")

if failures > 0 then
  io.stderr:write(failures .. " instinct state checks failed\n")
  os.exit(1)
end
print("instinct state: all checks passed")
