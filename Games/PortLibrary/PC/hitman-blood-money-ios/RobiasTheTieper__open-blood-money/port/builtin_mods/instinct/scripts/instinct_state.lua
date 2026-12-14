-- Reprisal's Instinct switch and picture fade, with no game calls, so the
-- host test (tools/port/tests/instinct_state_test.lua) can run it.
-- docs/development/reprisal-differences/instinct-and-highlights.md

local State = {}

-- The camera's post filter blend, linear both ways.
State.FADE_SECONDS = 0.5

function State.new()
  return {
    -- Instinct's flag, the hold latch, whether a block (a cut sequence, a
    -- scripted camera) is held.
    active = false,
    latch = false,
    blocked = false,
    was_down = false,
    -- Game time, and the game time of the last change.
    now = 0,
    changed_at = nil,
    blend = 0,
    -- Last frame's game states, which turn Instinct off as they begin.
    was = {},
    -- On touch, Instinct's state when the pickup menu opened.
    wheel_saved = nil,
  }
end

-- Reprisal's setter: turning on is refused while blocked; a change calls
-- changed(on) (the sounds) and restarts the picture's fade.
local function set_active(s, on, changed)
  on = on and not s.blocked
  if on == s.active then return end
  s.active = on
  s.changed_at = s.now
  if changed then changed(on) end
end

-- The input side of Reprisal's ZHM3InputControl::UpdateBaseActions: whether
-- the binding asks for a change. Held with a keyboard or a gamepad; on touch
-- the button fires on release, and the touch layer flips the binding with
-- each tap.
local function input_request(s, game, down)
  local request
  if game.touch then
    request = down ~= s.was_down
  else
    request = s.active ~= down
    if s.latch == down then request = false end
    s.latch = down and not s.blocked
  end
  s.was_down = down
  return request
end

-- One frame. game is obm.instinct.state() (nil without 47), down whether the
-- binding is held, dt the game time step (0 while paused). Returns whether
-- Instinct is on.
function State.step(s, game, down, dt, changed)
  s.now = s.now + (dt or 0)
  if not game then
    -- No 47 (a menu or a loading scene): off at once.
    s.active, s.changed_at, s.blend = false, nil, 0
    s.latch, s.blocked, s.was, s.wheel_saved = false, false, {}, nil
  else
    -- A block turns Instinct off and clears the latch, so a key still held
    -- turns it back on when the block ends.
    local block = game.cut_sequence or game.camera or false
    if block and not s.blocked then set_active(s, false, changed) end
    s.blocked = block
    if game.map and not s.was.map then set_active(s, false, changed) end
    if game.injecting and not s.was.injecting then set_active(s, false, changed) end
    if game.pickup and not s.was.pickup then
      if game.touch then s.wheel_saved = s.active end
      set_active(s, false, changed)
    elseif not game.pickup and s.was.pickup then
      if s.wheel_saved then set_active(s, true, changed) end
      s.wheel_saved = nil
    end
    s.was = game
    -- 47's frame update takes the request when his input control is active;
    -- a paused game runs none.
    if dt > 0 and input_request(s, game, down) and game.input then set_active(s, not s.active, changed) end
  end
  -- The picture: from the change, linear over half a second; on the frame of
  -- the change it stays where it was.
  if s.changed_at then
    local t = s.now - s.changed_at
    if t >= State.FADE_SECONDS then
      s.blend = s.active and 1 or 0
    elseif t > 0 then
      s.blend = s.active and t / State.FADE_SECONDS or 1 - t / State.FADE_SECONDS
    end
  end
  return s.active
end

return State
