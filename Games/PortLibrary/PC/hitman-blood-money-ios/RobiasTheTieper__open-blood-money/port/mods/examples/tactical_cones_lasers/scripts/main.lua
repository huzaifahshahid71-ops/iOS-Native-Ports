-- Vision cones, a tripwire and a blink teleport.
--
-- Draws a cone on the ground in front of up to 12 people within 18 m
-- (obm.draw3d.cone, red for targets, amber for enforcers), a laser tripwire
-- 2.6 m along +Z from where 47 starts that sends everyone within 12 m to
-- investigate when 47 crosses it, and a marker where the camera points
-- (obm.world.raycast). End moves 47 to the marker.

local state = {
  active = false,
  laser = nil,
  tripped = false,
  blink_cd = 0.0,
}

obm.on("scene_loaded", function(scene_name)
  state.active = obm.scene.is_gameplay()
  state.laser = nil
  state.tripped = false
  state.blink_cd = 0.0
  if not state.active then return end
  local p = obm.world.player()
  if p then
    -- A tripwire 3.8 m wide, 2.6 m along +Z from the start.
    state.laser = {
      x1 = p.x - 190, y1 = p.y + 75, z1 = p.z + 260,
      x2 = p.x + 190, y2 = p.y + 75, z2 = p.z + 260,
    }
  end
  obm.log("Tactical 3D Cones & Laser Tripwire active on " .. tostring(scene_name))
end)

obm.on("frame", function(dt)
  if not state.active then return end
  if state.blink_cd > 0 then state.blink_cd = math.max(0, state.blink_cd - (dt or 0.016)) end
  local p = obm.world.player()
  if not p then return end

  -- 1. Cones for up to 12 people within 18 m.
  local actors = obm.world.actors() or {}
  local drawn = 0
  for _, a in ipairs(actors) do
    if a.alive and a.species == "human" and drawn < 12 then
      local d = math.sqrt((a.x - p.x)^2 + (a.z - p.z)^2)
      if d < 1800 then
        local fx, _, fz = obm.ai.get_forward(a.ref)
        if fx then
          local col = (a.role == "target") and 0xe02828 or (obm.ai.is_enforcer(a.ref) and 0xf0b020 or 0x38e070)
          obm.draw3d.cone(a.x, a.y + 8, a.z, fx, 0.0, fz, 420.0, 32.0, col, 0.58, false)
          drawn = drawn + 1
        end
      end
    end
  end

  -- 2. The tripwire.
  if state.laser then
    local L = state.laser
    local col = state.tripped and 0xffaa00 or 0xff1e24
    obm.draw3d.line(L.x1, L.y1, L.z1, L.x2, L.y2, L.z2, col, 1.0, false)
    obm.draw3d.line(L.x1, L.y1 - 24, L.z1, L.x2, L.y2 - 24, L.z2, col, 0.7, false)
    obm.draw3d.sphere(L.x1, L.y1, L.z1, 8.0, col, 0.95, false)
    obm.draw3d.sphere(L.x2, L.y2, L.z2, 8.0, col, 0.95, false)
    if not state.tripped then
      local mx, mz = (L.x1 + L.x2) * 0.5, (L.z1 + L.z2) * 0.5
      if math.abs(p.z - mz) < 28 and math.abs(p.x - mx) < 185 then
        state.tripped = true
        obm.world.distract(p.x, p.y, p.z, 1200)
        obm.camera.shake(6.0, 0.35)
        obm.mission.show_warning("TRIPWIRE TRIGGERED")
      end
    end
  end

  -- 3. Blink marker and the End key.
  local cam = obm.camera.get_pose()
  if cam then
    local hit = obm.world.raycast(cam.x, cam.y, cam.z, cam.x + cam.fx * 2400, cam.y + cam.fy * 2400, cam.z + cam.fz * 2400)
    if hit then
      obm.draw3d.circle(hit.x, hit.y + 6, hit.z, 34.0, 0x38d0ff, 0.85, false)
      if obm.input.just_pressed("End") and state.blink_cd <= 0 then
        obm.world.set_pos(p.ref, hit.x, hit.y + 4, hit.z)
        obm.camera.shake(3.0, 0.14)
        state.blink_cd = 0.6
        obm.mission.show_info("BLINK", false)
      end
    end
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local txt = "CONES & TRIPWIRE  -  [END] BLINK  -  TRIPWIRE: " .. (state.tripped and "TRIPPED" or "ARMED")
  local tw, th = obm.hud.text_size(sz.h * 0.015, txt, true)
  local x = sz.w * 0.025
  local y = sz.h * 0.068
  obm.hud.rect(x, y, tw + sz.w * 0.016, th + sz.h * 0.008, 0x060607, 0.78)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.008, state.tripped and 0xe02828 or 0x38e070, 1.0)
  obm.hud.text(x + sz.w * 0.008, y + sz.h * 0.004, sz.h * 0.015, 0xf2eee6, 0.95, txt, true)
end)
