-- Prop editor.
--
-- F10 opens a Dear ImGui window (obm.ui) that places .glb props in the
-- mission. "Spawn crate" puts a crate 2 m in front of 47; Previous and Next
-- step through every prop in the scene (obm.props.list(), which includes
-- other mods' props), and the sliders move, turn and scale the selected one.
-- "Save layout" stores this editor's props per scene in obm.storage; they are
-- placed again the next time the scene loads.

local GLB = "assets/models/editor_crate.glb"
local ID_PREFIX = "editor_"   -- props this mod owns and saves

local state = {
  active = false,
  scene = "",
  open = false,
  selected_id = nil,   -- id of the selected prop, nil for none
  counter = 1,
}

local function owned(id)
  return id:sub(1, #ID_PREFIX) == ID_PREFIX
end

-- The props in the scene and the index of the selected one.
local function current_props()
  local props = obm.props.list()
  local index = nil
  for i, p in ipairs(props) do
    if p.id == state.selected_id then index = i end
  end
  return props, index
end

local function select_step(step)
  local props, index = current_props()
  if #props == 0 then
    state.selected_id = nil
    return
  end
  index = index or 0
  index = ((index - 1 + step) % #props) + 1
  state.selected_id = props[index].id
end

local function spawn_crate()
  local pl = obm.world.player()
  if not pl then return end
  local fx, _, fz = obm.player.get_forward()
  fx = fx or 0.0
  fz = fz or 1.0
  local id
  repeat
    id = string.format("%s%03d", ID_PREFIX, state.counter)
    state.counter = state.counter + 1
    local exists = false
    for _, p in ipairs(obm.props.list()) do
      if p.id == id then exists = true end
    end
  until not exists
  if obm.props.spawn(id, GLB, pl.x + fx * 200, pl.y + 40, pl.z + fz * 200, 0, 0, 0, 1.15, true) then
    state.selected_id = id
  else
    obm.mission.show_warning("COULD NOT PLACE THE PROP")
  end
end

local function save_layout()
  local layout = {}
  for _, p in ipairs(obm.props.list()) do
    if owned(p.id) then layout[#layout + 1] = p end
  end
  obm.storage.write("layout_" .. state.scene, layout)
  obm.mission.show_info(string.format("SAVED %d PROPS", #layout), false)
end

local function load_layout()
  local saved = obm.storage.read("layout_" .. state.scene)
  if type(saved) ~= "table" then return 0 end
  for _, p in ipairs(saved) do
    if type(p.id) == "string" and owned(p.id) then
      obm.props.spawn(p.id, p.glb or GLB, p.x, p.y, p.z, p.rx or 0, p.ry or 0, p.rz or 0, p.scale or 1.0, p.solid ~= false)
    end
  end
  return #saved
end

obm.on("scene_loaded", function(scene)
  state.scene = scene
  state.active = obm.scene.is_gameplay()
  state.selected_id = nil
  state.counter = 1
  state.open = false
  obm.ui.set_visible(false)
  if not state.active then return end
  local count = load_layout()
  state.open = obm.config.get("open_on_load", false)
  obm.ui.set_visible(state.open)
  obm.log(string.format("prop editor on %s: %d saved props, F10 opens the editor", scene, count))
end)

obm.on("frame", function()
  if not state.active then return end
  if obm.input.just_pressed("F10") then
    state.open = not state.open
    obm.ui.set_visible(state.open)
  end
end)

obm.on("ui_draw", function()
  if not state.active or not state.open then return end
  if obm.ui.begin_window("Prop Editor  [F10]", 36, 90, 400, 440) then
    local props, index = current_props()
    obm.ui.text(string.format("Scene: %s    Props: %d", state.scene, #props))
    if obm.ui.button("Spawn crate") then
      spawn_crate()
      props, index = current_props()
    end
    obm.ui.same_line()
    if obm.ui.button("Save layout") then
      save_layout()
    end
    obm.ui.separator()

    if obm.ui.button("Previous") then select_step(-1) end
    obm.ui.same_line()
    if obm.ui.button("Next") then select_step(1) end
    props, index = current_props()

    local cur = index and props[index]
    if cur then
      obm.ui.text(string.format("Selected %d of %d: %s%s", index, #props, cur.id,
                                owned(cur.id) and "" or " (not saved by this editor)"))
      local changed = false
      local v, ch
      v, ch = obm.ui.slider_float("X", cur.x, cur.x - 500, cur.x + 500)
      if ch then cur.x = v changed = true end
      v, ch = obm.ui.slider_float("Y", cur.y, cur.y - 300, cur.y + 300)
      if ch then cur.y = v changed = true end
      v, ch = obm.ui.slider_float("Z", cur.z, cur.z - 500, cur.z + 500)
      if ch then cur.z = v changed = true end
      v, ch = obm.ui.slider_float("Yaw (degrees)", cur.ry, -180, 180)
      if ch then cur.ry = v changed = true end
      v, ch = obm.ui.slider_float("Scale", cur.scale, 0.25, 4.0)
      if ch then cur.scale = v changed = true end
      v, ch = obm.ui.checkbox("Solid", cur.solid)
      if ch then cur.solid = v changed = true end
      if changed then
        obm.props.set_transform(cur.id, cur.x, cur.y, cur.z, cur.rx, cur.ry, cur.rz, cur.scale, cur.solid)
      end
      if obm.ui.button("Delete selected") then
        obm.props.remove(cur.id)
        state.selected_id = nil
        select_step(0)
      end
    else
      obm.ui.text("No prop selected. Spawn a crate, or press Next.")
    end
  end
  obm.ui.end_window()
end)

obm.on("hud_draw", function()
  if not state.active or state.open then return end
  local sz = obm.hud.size()
  local size = sz.h * 0.015
  local txt = string.format("PROP EDITOR  -  [F10] OPEN  -  %d PROPS IN SCENE", #obm.props.list())
  local tw, th = obm.hud.text_size(size, txt, true)
  local x = sz.w * 0.025
  local y = sz.h * 0.955 - th
  obm.hud.rect(x, y, tw + sz.w * 0.014, th + sz.h * 0.006, 0x060607, 0.72)
  obm.hud.text(x + sz.w * 0.007, y + sz.h * 0.003, size, 0x9e9890, 0.95, txt, true)
end)
