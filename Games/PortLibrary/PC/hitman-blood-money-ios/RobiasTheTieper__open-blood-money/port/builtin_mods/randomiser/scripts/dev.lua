local Dev = {}

local check = nil

local function round(v) return math.floor(v * 10 + 0.5) / 10 end

local function dump(scene)
  local data = {
    scene = scene,
    player = obm.world.player(),
    actors = obm.world.actors(),
    items = obm.world.items(),
    templates = obm.world.item_templates(),
    outfits = obm.world.outfits(),
    icons = obm.world.map_icons(),
    inventory = obm.player.inventory(),
  }
  obm.storage.write("dump_" .. string.lower(scene), data)
  return data
end

-- Spread-out candidates: people's standing places, the farthest from the
-- ones already chosen first, and the map's exits.
local function spot_candidates(data)
  local list = {}
  for _, icon in ipairs(data.icons) do
    if icon.kind == "exit" then list[#list + 1] = { x = icon.x, y = icon.y, z = icon.z, kind = "exit" } end
  end
  local pool = {}
  for _, a in ipairs(data.actors) do
    if a.species == "human" and a.alive then pool[#pool + 1] = { x = a.x, y = a.y, z = a.z, room = a.room } end
  end
  local function dist2(a, b)
    local dx, dy, dz = a.x - b.x, (a.y - b.y) * 3, a.z - b.z
    return dx * dx + dy * dy + dz * dz
  end
  local p = data.player
  for _, c in ipairs(pool) do c.near = dist2(c, p) end
  for _ = 1, 24 do
    local best = nil
    for _, c in ipairs(pool) do
      if not best or c.near > best.near then best = c end
    end
    if not best or best.near < 600 * 600 then break end
    list[#list + 1] = { x = best.x + 80, y = best.y, z = best.z, kind = "spot", room = best.room }
    for _, c in ipairs(pool) do c.near = math.min(c.near, dist2(c, best)) end
  end
  return list
end

local function step_check(scene)
  if not check then return end
  local t = obm.mission.level_time()
  if t < check.next_t then return end
  local p = obm.world.player()
  if not p then return end
  local spot = check.list[check.index]
  if not spot then
    obm.storage.write("spots_" .. string.lower(scene), { start = check.start, checks = check.results })
    obm.world.set_pos(p.ref, check.start.x, check.start.y, check.start.z)
    obm.cheats.set({ god_mode = false, invisible = false })
    obm.log(string.format("spot check: %d of %d places usable", check.usable, #check.list))
    check = nil
    return
  end
  if not check.placed then
    obm.world.set_pos(p.ref, spot.x, spot.y, spot.z)
    check.placed = true
    check.next_t = t + 1.5
    return
  end
  local moved = math.abs(p.x - spot.x) + math.abs(p.z - spot.z)
  local ok = not p.trespassing and moved < 60
  if ok then check.usable = check.usable + 1 end
  check.results[#check.results + 1] = {
    kind = spot.kind, room = spot.room, x = round(spot.x), y = round(p.y), z = round(spot.z),
    trespassing = p.trespassing, moved = round(moved), usable = ok,
  }
  check.index = check.index + 1
  check.placed = false
  check.next_t = t + 0.2
end

function Dev.register(state)
  obm.debug.add_tab("Randomiser", function()
    local c = state.contract
    obm.ui.text("Phase: " .. state.phase .. "   Level: " .. tostring(state.level))
    if c then
      obm.ui.text("Code: " .. c.code)
      for _, t in ipairs(c.targets) do
        obm.ui.text_disabled(string.format("  %s [%s] %s / %s%s", t.codename, t.ref, t.method_label or "-",
          t.disguise and t.disguise.label or "-", t.dead and (t.ok and "  met" or "  dead") or ""))
      end
      for _, comp in ipairs(c.complications) do
        obm.ui.text_disabled(string.format("  %s: %s", comp.label, comp.state))
      end
    end
    obm.ui.separator()
    local p = obm.world.player()
    if p then
      obm.ui.text(string.format("47 at %.0f, %.0f, %.0f  trespassing: %s", p.x, p.y, p.z, tostring(p.trespassing)))
    end
    local scene = obm.scene.name()
    if scene == "" then return end
    if obm.ui.button("DUMP LEVEL") then
      local data = dump(scene)
      obm.log(string.format("dumped %s: %d people, %d items", scene, #data.actors, #data.items))
    end
    obm.ui.same_line()
    if obm.ui.button(check and "CHECKING..." or "CHECK SPOTS") and not check and p then
      local data = dump(scene)
      obm.cheats.set({ god_mode = true, invisible = true })
      check = { list = spot_candidates(data), index = 1, results = {}, usable = 0, next_t = 0,
                start = { x = p.x, y = p.y, z = p.z } }
    end
    obm.ui.same_line()
    if obm.ui.button("RECORD SPOT") and p then
      local key = "recorded_" .. string.lower(scene)
      local list = obm.storage.read(key)
      if type(list) ~= "table" then list = {} end
      list[#list + 1] = { x = round(p.x), y = round(p.y), z = round(p.z), trespassing = p.trespassing }
      obm.storage.write(key, list)
      obm.log(string.format("recorded spot %d at %.0f, %.0f, %.0f", #list, p.x, p.y, p.z))
    end
  end)
  obm.on("frame", function()
    if check then step_check(obm.scene.name()) end
  end)
end

return Dev
