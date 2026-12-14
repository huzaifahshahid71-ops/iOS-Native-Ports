-- Model replacement and a prop.
--
-- Reads levels/m05_custom_layout.json with obm.level.load_json and replaces
-- the meshes of objects whose names contain each "match" string with the
-- crate model (obm.models.replace), then places the crate as a solid prop
-- near 47 (obm.props.spawn).

local state = {
  active = false,
  layout_title = "",
  overridden = 0,
  spawned = 0,
}

obm.on("scene_loaded", function(scene_name)
  state.active = obm.scene.is_gameplay()
  state.overridden = 0
  state.spawned = 0
  if not state.active then return end

  local layout = obm.level.load_json("levels/m05_custom_layout.json")
  if type(layout) == "table" then
    state.layout_title = layout.title or "Custom JSON Layout"
    if type(layout.model_overrides) == "table" then
      for _, ov in ipairs(layout.model_overrides) do
        if ov.match and ov.glb then
          local n = obm.models.replace(ov.match, ov.glb) or 0
          if n > 0 then
            obm.log(string.format("model demo: %s -> %s (%d meshes)", ov.match, ov.glb, n))
          end
        end
      end
    end
  end

  -- A solid crate prop near where 47 starts, turned 25 degrees.
  local p = obm.world.player()
  if p then
    if obm.props.spawn("ica_drop_crate", "assets/models/ica_crate.glb", p.x - 160, p.y + 42, p.z + 240, 0, 25, 0, 1.25, true) then
      state.spawned = 1
      obm.log(string.format("model demo: crate at (%.0f, %.0f, %.0f)", p.x - 160, p.y + 42, p.z + 240))
    end
  end
end)

obm.on("frame", function()
  if not state.active then return end
  local st = obm.models.stats()
  if st then state.overridden = st.overridden or 0 end
  state.spawned = #(obm.props.list() or {})
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local txt = string.format("GLB MODELS: %d REPLACED  -  %d PROPS  (%s)",
                            state.overridden, state.spawned, state.layout_title)
  local x = sz.w * 0.025
  local y = sz.h * 0.082
  local tw, th = obm.hud.text_size(sz.h * 0.016, txt, true)
  obm.hud.rect(x, y, tw + sz.w * 0.016, th + sz.h * 0.008, 0x060607, 0.78)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.008, 0x40c878, 1.0)
  obm.hud.text(x + sz.w * 0.008, y + sz.h * 0.004, sz.h * 0.016, 0xf2eee6, 0.95, txt, true)
end)
