local Catalogue = require("catalogue")
local Equipment = {}

local modifiers = {
  lockpick_time = "m_fLockPickTimeMultiplier",
  falling_damage = "m_fFallingDamageMultiplier"
}

function Equipment.available(level, template)
  local levels = Catalogue[template]
  return levels and levels:find(level, 1, true) ~= nil
end

function Equipment.resolve(level, names, live)
  for _, name in ipairs(names) do
    if live and live[name] or not live and Equipment.available(level, name) then return name end
  end
end

function Equipment.modify(ref, name, scale)
  local property = modifiers[name]
  if not property or scale <= 0 or scale > 10 then return false end
  local value = obm.world.get_prop(ref, property)
  if type(value) ~= "number" then return false end
  return obm.world.set_prop(ref, property, value * scale)
end

function Equipment.deliver(names, templates, remaining)
  local reason = "unavailable"
  for _, name in ipairs(names) do
    if templates[name] then
      local ref, error = obm.player.grant_item(name, remaining)
      if ref then return ref end
      reason = error
    end
  end
  return nil, reason
end

function Equipment.export(item)
  return { template = item.template, type = item.type, class = item.class, remaining = item.remaining }
end

function Equipment.import(saved, templates)
  local item = templates[saved.template]
  if not item then return nil, "unavailable" end
  if saved.type ~= item.type or saved.class ~= item.class then return nil, "incompatible" end
  local remaining
  if saved.class == "poison" or saved.class == "sedative" then remaining = saved.remaining end
  return obm.player.grant_item(item.name, remaining)
end

function Equipment.summary(inventory)
  local summary = {}
  for _, item in ipairs(inventory) do
    local entry = summary[item.template] or { quantity = 0, refs = {}, remaining = 0, capacity = 0 }
    entry.quantity = entry.quantity + (item.quantity or 1)
    entry.refs[#entry.refs + 1] = item.ref
    entry.remaining = entry.remaining + (item.remaining or 0)
    entry.capacity = entry.capacity + (item.capacity or 0)
    if entry.capacity > 0 then entry.condition = entry.remaining / entry.capacity end
    summary[item.template] = entry
  end
  return summary
end

return Equipment
