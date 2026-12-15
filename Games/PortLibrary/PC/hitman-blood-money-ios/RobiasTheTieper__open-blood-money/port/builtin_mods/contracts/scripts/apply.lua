-- Makes the world match a contract when the player presses START: the roles
-- on the map, 47's start and loadout, the item shuffle and the extra tools.

local Items = require("items")

local Apply = {}

-- 47's starting gear the loadout replaces; coins and binoculars stay.
local LOADOUT_REPLACES = {
  fiber_wire = true, poison = true, sedative = true, explosive = true, detonator = true, pistol = true, smg = true,
  shotgun = true, rifle = true, sniper = true, melee = true, lockpick = true, ammo = true,
}

-- Where an extra tool lies near (x, z): not through a wall from its anchor,
-- and resting on the floor.
local function ground_point(extra)
  local x, z = extra.x, extra.z
  local eye = extra.ay + 40
  local hit = obm.world.raycast(extra.ax, eye, extra.az, x, eye, z)
  if hit and not hit.is_actor then
    local dx, dz = x - extra.ax, z - extra.az
    local len = math.sqrt(dx * dx + dz * dz)
    local keep = math.max(0, hit.dist - 25) / math.max(len, 1)
    x, z = extra.ax + dx * keep, extra.az + dz * keep
  end
  local down = obm.world.raycast(x, extra.ay + 80, z, x, extra.ay - 300, z)
  local y = (down and not down.is_actor) and down.y + 2 or extra.ay
  return x, y, z
end

-- Where 47 stands beside the person whose clothes he starts in: a couple of
-- metres away, so that they do not see through him at once, on open floor
-- at their height. Eight directions are tried from the contract's angle;
-- without room in any, he stands at arm's length.
local function beside_point(start)
  local eye = start.y + 40
  for k = 0, 7 do
    local angle = start.angle + k * math.pi / 4
    local dx, dz = math.cos(angle), math.sin(angle)
    local reach = 220
    local hit = obm.world.raycast(start.x, eye, start.z, start.x + dx * reach, eye, start.z + dz * reach)
    if hit then reach = hit.dist - 40 end
    if reach >= 120 then
      local x, z = start.x + dx * reach, start.z + dz * reach
      local down = obm.world.raycast(x, start.y + 80, z, x, start.y - 120, z)
      if down and not down.is_actor and math.abs(down.y - start.y) < 50 then return x, down.y + 2, z end
    end
  end
  return start.x + math.cos(start.angle) * 60, start.y, start.z + math.sin(start.angle) * 60
end

-- The item shuffle: a random permutation of where the loose weapons and tools
-- lie (never keys, food, containers or the level's protected story items),
-- made of pairwise swaps.
local function shuffle_items(rng, level)
  local items = {}
  for _, item in ipairs(obm.world.items()) do
    if Items.loose_item_usable(item) and Items.SHUFFLE_CLASSES[item.class]
      and not Items.matches_any(item.name, level.protect) then
      items[#items + 1] = item
    end
  end
  table.sort(items, function(a, b) return a.ref < b.ref end)
  local moved = 0
  for i = #items, 2, -1 do
    local j = rng:int(1, i)
    if j ~= i and obm.world.swap_items(items[i].ref, items[j].ref) then
      items[i], items[j] = items[j], items[i]
      moved = moved + 2
    end
  end
  return math.min(moved, #items)
end

function Apply.start(contract, level, markers, rng)
  local result = { shuffled = 0, spawned = 0 }
  obm.mission.set_custom_rules(true)

  if markers ~= "custom" then
    local on_contract = {}
    for _, t in ipairs(contract.targets) do on_contract[t.ref] = true end
    for _, a in ipairs(obm.world.actors()) do
      if (a.role == "target" or a.role == "optional_target") and not on_contract[a.ref] then
        obm.world.set_actor_role(a.ref, "vip")
      end
    end
    if markers ~= "none" then
      for _, t in ipairs(contract.targets) do obm.world.set_actor_role(t.ref, "target") end
    end
  end

  local player = obm.world.player()
  if contract.start and player then
    local s = contract.start
    if s.outfit then
      result.disguised = obm.player.set_disguise(s.outfit)
      obm.world.set_pos(player.ref, beside_point(s))
    else
      obm.world.set_pos(player.ref, s.x, s.y, s.z)
    end
  end

  if contract.loadout then
    for _, item in ipairs(obm.player.inventory()) do
      if LOADOUT_REPLACES[item.class] then obm.player.remove_item(item.ref) end
    end
    for _, kit in ipairs(contract.loadout) do obm.player.give_item(kit.template) end
  end

  if contract.shuffle then result.shuffled = shuffle_items(rng, level) end
  for _, extra in ipairs(contract.extras) do
    local x, y, z = ground_point(extra)
    if obm.world.spawn_item(extra.template, x, y, z, rng:int(0, 359)) then
      result.spawned = result.spawned + 1
      if extra.pair_detonator then
        obm.world.spawn_item("Equip_BombRemote_01", x + 18, y, z + 12, rng:int(0, 359))
      end
    end
  end
  return result
end

-- What the contract set up that outlives the scene.
function Apply.stop()
  obm.actions.clear()
end

return Apply
