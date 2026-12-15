-- What a contract can ask for, and how the mod checks it. Every rule here is
-- one the game can observe: actor_killed reports each death's cause, whether
-- it was a headshot and 47's disguise at the time, weapon_fired reports shots,
-- and obm.rating.live() tracks the mission's statistics.

local Rules = {}

local FIREARMS = { pistol = true, smg = true, shotgun = true, rifle = true, sniper = true }

-- Kill methods.
--   needs: a weapon class 47 must be able to get (from the loadout, the
--          level's loose items or a guard), or nil.
--   only_if_present: rarer guns, asked for only when the level already has one.
Rules.METHODS = {
  { id = "any", label = "Any method", weight = 0 },
  { id = "fiber_wire", label = "Fiber wire", needs = "fiber_wire", weight = 4,
    check = function(info) return info.cause == "fiber_wire" end },
  { id = "poison", label = "Poison", needs = "poison", weight = 3,
    check = function(info) return info.cause == "poison" end },
  { id = "accident", label = "Accident", weight = 2.5,
    check = function(info) return info.accident end },
  { id = "firearm", label = "Any firearm", needs = "firearm", weight = 2.5,
    check = function(info) return FIREARMS[info.cause] == true end },
  { id = "pistol", label = "Pistol", needs = "pistol", weight = 2,
    check = function(info) return info.cause == "pistol" end },
  { id = "headshot", label = "Headshot", needs = "firearm", weight = 2,
    check = function(info) return FIREARMS[info.cause] == true and info.headshot end },
  { id = "melee", label = "Melee weapon", needs = "melee", weight = 3,
    check = function(info) return info.cause == "melee" end },
  { id = "explosive", label = "Explosive", needs = "explosive", weight = 1,
    check = function(info) return info.cause == "explosive" end },
  { id = "shotgun", label = "Shotgun", needs = "shotgun", only_if_present = true, weight = 1.2,
    check = function(info) return info.cause == "shotgun" end },
  { id = "smg", label = "Submachine gun", needs = "smg", only_if_present = true, weight = 1.2,
    check = function(info) return info.cause == "smg" end },
  { id = "rifle", label = "Assault rifle", needs = "rifle", only_if_present = true, weight = 1.2,
    check = function(info) return info.cause == "rifle" end },
  { id = "sniper", label = "Sniper rifle", needs = "sniper", only_if_present = true, weight = 1.0,
    check = function(info) return info.cause == "sniper" end },
}

function Rules.method(id)
  for _, method in ipairs(Rules.METHODS) do
    if method.id == id then return method end
  end
  return Rules.METHODS[1]
end

function Rules.method_met(method_id, info)
  local method = Rules.method(method_id)
  if not method.check then return true end
  return info ~= nil and method.check(info) == true
end

-- Disguise conditions: { kind = "any" | "suit" | "outfit", outfit = raw name }.
function Rules.disguise_met(disguise, info)
  if disguise.kind == "any" then return true end
  if not info then return false end
  if disguise.kind == "suit" then return info.disguise_suit == true end
  return info.disguise == disguise.outfit
end

local GUN_METHODS = {
  firearm = true, pistol = true, headshot = true, shotgun = true, smg = true, rifle = true, sniper = true,
}

-- Complications.
--   watch(live, base): checked twice a second; returns why it broke, or nil
--   at_exit(live): checked when 47 leaves
--   bans: kill methods or disguise kinds the rule rules out
--   clashes: complications that contradict or repeat this one
--   requires(snap): whether the level supports the rule
Rules.COMPLICATIONS = {
  { id = "no_pacify", label = "No pacifications",
    desc = "Sedate, knock out or kill no one but the targets." },
  { id = "no_witnesses", label = "No witnesses",
    desc = "No one may witness a kill or see a body being moved.",
    clashes = { silent_assassin = true },
    watch = function(live, base) return live.witnesses > base.witnesses and "a witness saw you" or nil end },
  { id = "no_bodies", label = "Bodies stay hidden",
    desc = "No body may be found.",
    clashes = { silent_assassin = true },
    watch = function(live, base) return live.bodies_found > base.bodies_found and "a body was found" or nil end },
  { id = "no_cameras", label = "Camera shy",
    desc = "Stay off the security cameras.",
    requires = function(snap)
      for _, cam in ipairs(snap.cameras or {}) do
        if cam.online then return true end
      end
      return false
    end,
    watch = function(live, base) return live.caught_on_tape > base.caught_on_tape and "caught on camera" or nil end },
  { id = "suit_only", label = "Suit only",
    desc = "Never change out of 47's suit.",
    bans = { outfit = true },
    watch = function(live, base) return live.suit_lost and not base.suit_lost and "you changed clothes" or nil end },
  { id = "no_alarms", label = "No alarms",
    desc = "Never set off an alarm.",
    watch = function(live, base) return live.alarms > base.alarms and "an alarm went off" or nil end },
  { id = "no_shots", label = "Silent hands",
    desc = "Never fire a gun.",
    bans = GUN_METHODS },
  { id = "time_limit", label = "Against the clock",
    desc = "Eliminate the targets and leave before time runs out." },
  { id = "silent_assassin", label = "Silent Assassin",
    desc = "Finish with the Silent Assassin rating.",
    clashes = { no_witnesses = true, no_bodies = true },
    at_exit = function(live) return not live.silent_assassin and "not rated Silent Assassin" or nil end },
}

function Rules.complication(id)
  for _, complication in ipairs(Rules.COMPLICATIONS) do
    if complication.id == id then return complication end
  end
  return nil
end

return Rules
