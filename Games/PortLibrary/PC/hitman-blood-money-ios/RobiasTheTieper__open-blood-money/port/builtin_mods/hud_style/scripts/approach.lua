-- Moves value toward target by rate per second over seconds, never past it:
-- the Reprisal HUD's fades (reprisal.lua).

local function approach(value, target, rate, seconds)
  local step = rate * seconds
  if value < target then return math.min(value + step, target) end
  return math.max(value - step, target)
end

return approach
