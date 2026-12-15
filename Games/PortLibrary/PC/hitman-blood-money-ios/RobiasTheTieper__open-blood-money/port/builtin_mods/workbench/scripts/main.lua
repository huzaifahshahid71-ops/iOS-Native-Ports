local Catalogue = require("catalogue")
local Generate = require("generate")
local Levels = require("levels")
local Validate = require("validate")
local Schedule = require("schedule")
local Photos = require("photos")
local ui = obm.ui
local sections = { "People", "Items", "Map and rooms", "Placements", "Events", "Seed tests" }
local kinds = { "Spawn", "Interaction", "Patrol", "Meeting" }
local tab, index, kind = 1, 1, 1
local filter, message = "", ""
local points, events, plans = {}, {}, {}
local selected, partner, test, tracing, preview, portrait
local level, key, model

local function loaded(scene)
  level = scene:upper():match("^(M%d%d)_MAIN$")
  key = "points_" .. scene:gsub("[^%w_]", "_"):sub(1, 48)
  points = obm.storage.read(key) or {}
  selected, partner, test, portrait = nil, nil, nil, nil
  plans, message, index, model = {}, "", 1, nil
end

local function trace(name, ...)
  if name == "frame" or name == "hud_draw" or name == "ui_draw" then return end
  local data = obm.json.encode({ ... }) or ""
  table.insert(events, 1, string.format("%.2f  %s  %s", obm.mission.level_time(), name, data:sub(1, 300)))
  events[41] = nil
end

local function listed(items)
  local names, matches = {}, {}
  for _, item in ipairs(items) do
    local name = (item.name or item.kind or item.text or "") .. "   " .. (item.room or item.class or item.role or "")
    if name:lower():find(filter:lower(), 1, true) then
      names[#names + 1] = name
      matches[#matches + 1] = item
    end
  end
  if #names == 0 then ui.text("No matches") return end
  index = ui.combo("Object", math.min(index, #names), names)
  return matches[index]
end

local function people(p)
  local actor = listed(obm.world.actors())
  if not actor then return end
  selected = actor.ref
  ui.text_wrapped(obm.json.encode(actor))
  ui.text_wrapped(obm.json.encode(obm.ai.observe(selected) or {}))
  ui.text_wrapped(obm.json.encode(obm.ai.state(selected) or {}))
  if ui.button("Select meeting partner") then partner = selected end
  ui.same_line()
  if ui.button("Capture visible portrait") then
    portrait, message = Photos.capture(selected, "inspection")
    message = message or "Portrait captured"
  end
  if ui.button("Walk here") then message = obm.ai.go_to(selected, p.x, p.y, p.z) and "Walking" or "No path" end
  ui.same_line()
  if ui.button("Stop patrol") then
    plans[selected] = nil
    obm.ai.clear_patrol(selected)
    obm.ai.stop(selected)
  end
end

local function equipment(p)
  model = nil
  local item = listed(obm.world.item_templates())
  if not item then return end
  ui.text_wrapped(obm.json.encode(item))
  model = item.name
  ui.text_wrapped("Catalogue   " .. (Catalogue[item.name] or "Unlisted"))
  if ui.button("Give to player") then
    local ref, error = obm.player.grant_item(item.name)
    message = ref and "Delivered " .. ref or error
  end
  ui.same_line()
  if ui.button("Place here") then
    local ref = obm.world.spawn_item(item.name, p.x, p.y + 10, p.z)
    message = ref and "Placed " .. tostring(ref) or "Placement failed"
  end
  for _, entry in ipairs(obm.player.inventory()) do
    if entry.template == item.name then ui.text_wrapped(obm.json.encode(entry)) end
  end
end

local function map(p)
  local room = obm.world.room_at(p.x, p.y, p.z)
  ui.text_wrapped(obm.json.encode(room or {}))
  local icons = obm.world.map_icons({ navigation = true })
  for _, entry in ipairs(obm.world.rooms()) do icons[#icons + 1] = entry end
  for _, label in ipairs(obm.world.map_labels()) do icons[#icons + 1] = label end
  local icon = listed(icons)
  if icon then ui.text_wrapped(obm.json.encode(icon)) end
end

local function interacted()
  obm.mission.show_info("TEST INTERACTION", false)
end

local function placements(p)
  kind = ui.combo("Kind", kind, kinds)
  if ui.button("Record here") then
    points[#points + 1] = { x = p.x, y = p.y, z = p.z, kind = kinds[kind], radius = 180, wait = 2 }
    index = #points
  end
  ui.same_line()
  if ui.button("Save") then message = obm.storage.write(key, points) and "Saved " .. key or "Write failed" end
  ui.same_line()
  if ui.button("Copy JSON") then ui.copy_to_clipboard(obm.json.encode(points, true)) end
  preview = ui.checkbox("Draw points in game", preview or false)
  if #points == 0 then return end
  local names, route = {}, {}
  for i, point in ipairs(points) do
    names[i] = string.format("%d   %s   %.0f, %.0f, %.0f", i, point.kind, point.x, point.y, point.z)
    if point.kind == "Patrol" then route[#route + 1] = point end
  end
  index = ui.combo("Point", math.min(index, #points), names)
  local point = points[index]
  if point.kind == "Interaction" then point.radius = ui.slider_int("Radius", point.radius, 30, 600) end
  if point.kind == "Patrol" then point.wait = ui.slider_int("Wait", point.wait, 0, 60) end
  if ui.button("Move here") then point.x, point.y, point.z = p.x, p.y, p.z end
  ui.same_line()
  if ui.button("Visit") then obm.world.set_pos(p.ref, point.x, point.y, point.z) end
  ui.same_line()
  if ui.button("Remove") then table.remove(points, index) return end
  if point.kind == "Interaction" and ui.button("Test interaction here") then
    obm.actions.register("workbench", { label = "TEST", x = point.x, y = point.y, z = point.z, radius = point.radius }, interacted)
  end
  if ui.button("Remove test interaction") then obm.actions.unregister("workbench") end
  if selected and #route >= 2 and #route <= 12 and ui.button("Test selected person's patrol") then
    message = obm.ai.set_patrol(selected, route, 140, { pathfind = true }) and "Patrolling" or "No route"
  end
  if selected and partner and selected ~= partner and point.kind == "Meeting" and ui.button("Test meeting") then
    Schedule.meet(plans, selected, partner, point, obm.mission.level_time(), 30)
    message = "Meeting every 30 seconds"
  end
end

local function inspect_events()
  if ui.button(tracing and "Stop recording" or "Record events") then
    tracing = not tracing
    if tracing then obm.on("*", trace) else obm.off("*", trace) end
  end
  ui.same_line()
  if ui.button("Clear") then events = {} end
  for _, event in ipairs(events) do
    if event:lower():find(filter:lower(), 1, true) then ui.text_wrapped(event) end
  end
end

local function seeds()
  if not Levels[level] then ui.text("No contract data for this map") return end
  if ui.button("Check 1,024 seeds") then test = { snap = Generate.snapshot(), seed = 0 } end
  if not test then return end
  ui.text(test.seed .. " / 1024   " .. (test.code or ""))
  if test.failure then
    ui.text(test.failure)
    if ui.button("Copy failing code") then ui.copy_to_clipboard(test.code) end
  elseif test.seed < 1024 and ui.button("Stop") then test = nil end
end

local function draw()
  local p = obm.world.player()
  if not p or not key then ui.text("Load a mission first") return end
  local choice = ui.combo("Inspect", tab, sections)
  if choice ~= tab then tab, index, filter, message = choice, 1, "", "" end
  if tab ~= 4 and tab ~= 6 then filter = ui.input_text("Filter", filter) end
  if ui.button("Export scene") then
    local data = Generate.snapshot()
    data.template_set = nil
    data.scene = obm.scene.name()
    message = obm.storage.write("dump_" .. key:sub(8):lower(), data) and "Exported" or "Export failed"
  end
  ui.same_line()
  ui.text(message)
  ui.separator()
  if tab == 1 then people(p)
  elseif tab == 2 then equipment(p)
  elseif tab == 3 then map(p)
  elseif tab == 4 then placements(p)
  elseif tab == 5 then inspect_events()
  else seeds() end
end

local function frame()
  if next(plans) then Schedule.update(plans, obm.mission.level_time()) end
  if test and not test.failure and test.seed < 1024 then
    test.code, test.failure = Validate.seed(level, test.snap, test.seed)
    if not test.failure then test.seed = test.seed + 1 end
  end
end

local function hud()
  if obm.debug.is_open() then
    local size = obm.hud.size()
    if portrait and tab == 1 then obm.hud.image(portrait.id, size.w - 170, size.h - 220, 150, 200) end
    if model and tab == 2 then obm.hud.item_silhouette(size.w - 135, size.h - 120, 230, 160, model, 1) end
  end
  if not preview then return end
  for i, point in ipairs(points) do
    local x, y = obm.hud.world_to_screen(point.x, point.y + 30, point.z)
    if x then
      obm.hud.circle(x, y, 5, 0xfcca49, 1)
      obm.hud.text(x + 10, y, 16, 0xffffff, 1, i .. " " .. point.kind)
    end
  end
end

obm.on("scene_loaded", loaded)
obm.on("frame", frame)
obm.on("hud_draw", hud)
obm.debug.add_tab("Workbench", draw)
