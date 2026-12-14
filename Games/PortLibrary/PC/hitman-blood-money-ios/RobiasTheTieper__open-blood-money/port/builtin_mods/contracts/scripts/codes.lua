-- Difficulties, the settings a contract is made from, and shareable codes.
--
-- A code names everything a contract depends on, so pasting it gives the
-- same contract: BM-M05-7F3A9C-N5 is Normal on A New Life with seed 7F3A9C,
-- and its last digit, in hex, holds the switches (1 random start, 2 random
-- loadout, 4 shuffled items, 8 random exit). Complications turned off in the settings add a
-- part, BM-M05-7F3A9C-N5-084: in hex, a bit per complication in the order of
-- Rules.COMPLICATIONS (so new ones go at its end).

local Rules = require("rules")

local Codes = {}

Codes.DIFFICULTIES = {
  { id = "easy", letter = "E", title = "Easy", targets = 2, conditions = "off", complications = 0 },
  { id = "normal", letter = "N", title = "Normal", targets = 2, conditions = "off", complications = 1 },
  -- per_target: the conditions per target: 1, a method or a disguise; 2, both.
  { id = "hard", letter = "H", title = "Hard", targets = 3, conditions = "required", complications = 1, per_target = 1 },
  { id = "extreme", letter = "X", title = "Extreme", targets = 3, conditions = "required", complications = 2,
    per_target = 2 },
}

function Codes.difficulty(id)
  for _, d in ipairs(Codes.DIFFICULTIES) do
    if d.id == id then return d end
  end
  return Codes.DIFFICULTIES[2]
end

local function by_field(field, value)
  for _, d in ipairs(Codes.DIFFICULTIES) do
    if d[field] == value then return d end
  end
  return nil
end

-- The complications turned off, as a set of ids and as a code's bits.
function Codes.off_mask(off)
  local mask = 0
  for i, c in ipairs(Rules.COMPLICATIONS) do
    if off and off[c.id] then mask = mask | (1 << (i - 1)) end
  end
  return mask
end

local function off_set(mask)
  local off = {}
  for i, c in ipairs(Rules.COMPLICATIONS) do
    if mask & (1 << (i - 1)) ~= 0 then off[c.id] = true end
  end
  return off
end

-- The settings of a contract: the difficulty's, the switches (a code's last
-- digit: Codes.START, LOADOUT, ITEMS and EXIT added up), and the
-- complications turned off (a set of ids).
Codes.START, Codes.LOADOUT, Codes.ITEMS, Codes.EXIT = 1, 2, 4, 8

function Codes.settings(difficulty_id, flags, off)
  flags = flags or 0
  local d = Codes.difficulty(difficulty_id)
  return {
    difficulty = d.id, targets = d.targets, conditions = d.conditions, complications = d.complications,
    per_target = d.per_target,
    random_start = flags & Codes.START ~= 0, random_exit = flags & Codes.EXIT ~= 0,
    loadout = flags & Codes.LOADOUT ~= 0, items = flags & Codes.ITEMS ~= 0,
    off = off or {},
  }
end

-- The settings the mod's settings page holds.
function Codes.from_config(config)
  local d = by_field("title", config.get("difficulty", "Normal"))
  local off = {}
  for _, c in ipairs(Rules.COMPLICATIONS) do
    if config.get("complication_" .. c.id, true) ~= true then off[c.id] = true end
  end
  local function on(key, default) return config.get(key, default) == true end
  local flags = (on("random_start", true) and Codes.START or 0) + (on("random_exit", true) and Codes.EXIT or 0)
    + (on("random_loadout", true) and Codes.LOADOUT or 0) + (on("items", true) and Codes.ITEMS or 0)
  return Codes.settings((d or Codes.DIFFICULTIES[2]).id, flags, off)
end

function Codes.encode(level, seed, settings)
  local flags = (settings.random_start and Codes.START or 0) + (settings.random_exit and Codes.EXIT or 0)
    + (settings.loadout and Codes.LOADOUT or 0) + (settings.items and Codes.ITEMS or 0)
  local code = string.format("BM-%s-%06X-%s%X", level, seed & 0xffffff, Codes.difficulty(settings.difficulty).letter,
    flags)
  local mask = Codes.off_mask(settings.off)
  if mask ~= 0 then code = code .. string.format("-%03X", mask) end
  return code
end

-- level, seed, settings; or nil and why the code is not valid.
function Codes.decode(code)
  if type(code) ~= "string" then return nil, "no code" end
  code = code:upper():gsub("%s", "")
  local level, hex, letter, digit, rest = code:match("^BM%-(M%d%d)%-(%x%x?%x?%x?%x?%x?)%-(%u)(%x)(.*)$")
  local mask = 0
  if level and rest ~= "" then
    local bits = rest:match("^%-(%x%x?%x?)$")
    if not bits then level = nil else mask = tonumber(bits, 16) end
  end
  if not level then return nil, "a code looks like BM-M05-7F3A9C-N5" end
  local d = by_field("letter", letter)
  if not d then return nil, "unknown difficulty letter " .. letter end
  return level, tonumber(hex, 16), Codes.settings(d.id, tonumber(digit, 16), off_set(mask))
end

return Codes
