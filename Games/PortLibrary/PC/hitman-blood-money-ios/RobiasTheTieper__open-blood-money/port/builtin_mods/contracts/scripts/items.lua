-- The level's loose weapons and tools, as the item shuffle (apply.lua) and
-- the generator's extra tools (generate.lua) both see them.

local Items = {}

-- The classes the shuffle moves, and that extra tools are laid beside.
Items.SHUFFLE_CLASSES = {
  pistol = true, smg = true, shotgun = true, rifle = true, sniper = true, melee = true, poison = true,
  sedative = true, explosive = true, lockpick = true, equipment = true, ammo = true,
}

function Items.matches_any(name, patterns)
  for _, pattern in ipairs(patterns or {}) do
    if name:find(pattern) then return true end
  end
  return false
end

-- Loose items that lie in the level, reachable.
function Items.loose_item_usable(item)
  return not item.owned and item.state == 1 and not (item.x == 0 and item.z == 0)
    and not item.name:find("Controllers!", 1, true)
end

return Items
