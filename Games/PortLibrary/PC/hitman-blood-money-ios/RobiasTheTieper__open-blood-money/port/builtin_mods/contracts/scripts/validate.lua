local Codes = require("codes")
local Generate = require("generate")
local Levels = require("levels")
local Validate = {}

function Validate.seed(level, snap, seed)
  local difficulty = Codes.DIFFICULTIES[1 + seed % #Codes.DIFFICULTIES]
  local settings = Codes.settings(difficulty.id, (seed // 4) % 16)
  local code = Codes.encode(level, seed, settings)
  local contract = Generate.build(level, Levels[level], snap, seed, settings, code)
  if #contract.targets ~= settings.targets then return code, "Missing targets" end
  if #contract.exits == 0 then return code, "No exit" end
  local seen = {}
  for _, actor in ipairs(contract.targets) do
    if seen[actor.ref] then return code, "Duplicate target" end
    seen[actor.ref] = true
  end
  for _, item in ipairs(contract.loadout or {}) do
    if not snap.template_set[item.template] then return code, "Missing " .. item.template end
  end
  for _, item in ipairs(contract.extras) do
    if not snap.template_set[item.template] then return code, "Missing " .. item.template end
  end
  return code
end

return Validate
