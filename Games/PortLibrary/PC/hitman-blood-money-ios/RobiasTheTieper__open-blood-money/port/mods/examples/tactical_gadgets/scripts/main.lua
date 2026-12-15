-- Dynamic lights and projectiles.
--
-- Places a warm point light near where 47 starts and moves a spotlight with
-- 47 along the camera direction every frame (obm.lights). U throws an orb
-- (obm.projectiles) that bounces off walls; an actor it hits becomes a
-- ragdoll, which kills them. N drops a banana peel: the first actor to walk
-- over it is thrown as a ragdoll too.

local state = {
  active = false,
  traps = {},
  orbs_thrown = 0,
}

obm.on("scene_loaded", function(scene_name)
  state.active = obm.scene.is_gameplay()
  state.traps = {}
  state.orbs_thrown = 0
  obm.lights.clear()
  obm.projectiles.clear()
  if not state.active then return end
  local p = obm.world.player()
  if p then
    obm.lights.add_point("ica_beacon", p.x - 110, p.y + 135, p.z + 200, 1.0, 0.75, 0.30, 750.0, 1.8)
  end
  obm.log("lights and gadgets on " .. tostring(scene_name))
end)

obm.on("frame", function()
  if not state.active then return end
  local p = obm.world.player()
  local cam = obm.camera.get_pose()
  if not p then return end

  -- The spotlight follows 47 and points where the camera looks.
  if cam then
    obm.lights.add_spot("weapon_spot", p.x, p.y + 145, p.z, cam.fx, cam.fy, cam.fz, 0.92, 0.96, 1.0, 1150.0, 28.0, 2.4)
  end

  -- U: throw an orb along the camera direction.
  if obm.input.just_pressed("U") and cam then
    state.orbs_thrown = state.orbs_thrown + 1
    obm.projectiles.spawn({
      id = "emp_" .. tostring(state.orbs_thrown),
      x = p.x + cam.fx * 45, y = p.y + 145, z = p.z + cam.fz * 45,
      vx = cam.fx * 950, vy = cam.fy * 950 + 210, vz = cam.fz * 950,
      gravity = -720, bounce = 0.55, radius = 14.0, life = 4.0, color = 0x38d0ff,
      on_hit = function(hit)
        if hit.is_actor and hit.ref and hit.ref ~= 0 then
          obm.physics.ragdoll(hit.ref, 0.0, 1.0, 0.3, 45.0)
          obm.camera.shake(4.5, 0.22)
          obm.mission.show_info("ORB HIT " .. tostring(hit.name), false)
        end
      end,
    })
  end

  -- N: drop a banana peel at 47's feet.
  if obm.input.just_pressed("N") then
    table.insert(state.traps, { x = p.x, y = p.y + 8, z = p.z, armed = true })
    obm.mission.show_info("BANANA PEEL DROPPED", false)
  end

  -- Draw the peels and check them against nearby actors.
  local actors = obm.world.actors() or {}
  for _, trap in ipairs(state.traps) do
    if trap.armed then
      obm.draw3d.box(trap.x, trap.y, trap.z, 18.0, 5.0, 10.0, 0xffe030, 0.95, false)
      obm.draw3d.circle(trap.x, trap.y + 2, trap.z, 36.0, 0xffe030, 0.65, false)
      for _, a in ipairs(actors) do
        if a.alive and math.sqrt((a.x - trap.x)^2 + (a.z - trap.z)^2) < 55 then
          trap.armed = false
          obm.physics.ragdoll(a.ref, 0.2, 1.0, 0.2, 35.0)
          obm.mission.show_info(tostring(a.name) .. " SLIPPED", false)
          break
        end
      end
    end
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local txt = string.format("LIGHTS & GADGETS  -  [U] ORB (%d)  -  [N] BANANA PEEL (%d)",
                            state.orbs_thrown, #state.traps)
  local tw, th = obm.hud.text_size(sz.h * 0.015, txt, true)
  local x = sz.w * 0.025
  local y = sz.h * 0.144
  obm.hud.rect(x, y, tw + sz.w * 0.016, th + sz.h * 0.008, 0x060607, 0.78)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.008, 0xffe030, 1.0)
  obm.hud.text(x + sz.w * 0.008, y + sz.h * 0.004, sz.h * 0.015, 0xf2eee6, 0.95, txt, true)
end)
