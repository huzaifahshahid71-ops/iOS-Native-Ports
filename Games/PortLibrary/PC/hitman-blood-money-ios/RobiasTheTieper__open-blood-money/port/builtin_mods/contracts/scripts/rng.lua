-- A small deterministic random number generator (SplitMix64), so a seed gives
-- the same contract on every machine. Each part of a contract draws from its
-- own stream (Rng.stream), so switching one layer off leaves the others alone.

local Rng = {}
Rng.__index = Rng

function Rng.new(seed)
  return setmetatable({ state = seed & 0xffffffffffffffff }, Rng)
end

-- A stream for one part of the contract: the seed mixed with the part's name.
function Rng.stream(seed, name)
  local h = 1469598103934665603
  for i = 1, #name do
    h = ((h ~ string.byte(name, i)) * 1099511628211) & 0xffffffffffffffff
  end
  return Rng.new(seed ~ h)
end

-- The next 32 random bits.
function Rng:next()
  self.state = self.state + 0x9E3779B97F4A7C15
  local z = self.state
  z = (z ~ (z >> 30)) * 0xBF58476D1CE4E5B9
  z = (z ~ (z >> 27)) * 0x94D049BB133111EB
  z = z ~ (z >> 31)
  return (z >> 32) & 0xffffffff
end

-- An integer from lo to hi, both included.
function Rng:int(lo, hi)
  if hi <= lo then return lo end
  return lo + self:next() % (hi - lo + 1)
end

function Rng:float()
  return self:next() / 4294967296.0
end

function Rng:chance(p)
  return self:float() < p
end

function Rng:pick(list)
  if #list == 0 then return nil end
  return list[self:int(1, #list)]
end

function Rng:shuffle(list)
  for i = #list, 2, -1 do
    local j = self:int(1, i)
    list[i], list[j] = list[j], list[i]
  end
  return list
end

-- One entry of list, each as likely as weight(entry) says (0 never).
function Rng:weighted(list, weight)
  local total = 0
  for _, entry in ipairs(list) do
    total = total + math.max(0, weight(entry))
  end
  if total <= 0 then return nil end
  local roll = self:float() * total
  for _, entry in ipairs(list) do
    roll = roll - math.max(0, weight(entry))
    if roll < 0 then return entry end
  end
  return list[#list]
end

return Rng
