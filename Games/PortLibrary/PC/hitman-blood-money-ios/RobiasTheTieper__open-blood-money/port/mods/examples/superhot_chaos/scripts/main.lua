-- Time scale, ragdolls, a patrol and dialogue.
--
-- Two time modes (setting "mode"): Superhot slows time to 0.14 while 47
-- stands still; BulletTime slows it to 0.3, switched with the [ key. The ]
-- key throws a living person within 6 m as a ragdoll, which kills them
-- (obm.physics.ragdoll). The nearest person gets a two-point patrol
-- (obm.ai.set_patrol), and a handler line is shown with obm.dialogue.say.

local state = {
  active = false,
  bullet_time = false,
  mode = "Superhot",
  last_x = nil,
  last_z = nil,
  scale = 1.0,
  elapsed = 0.0,
}

obm.on("scene_loaded", function(scene_name)
  state.active = obm.scene.is_gameplay()
  state.bullet_time = false
  state.last_x = nil
  state.last_z = nil
  state.scale = 1.0
  state.elapsed = 0.0
  state.mode = obm.config.get("mode", "Superhot")
  if not state.active then return end

  obm.camera.set_fov(obm.config.get("fov_boost", 1.15))
  obm.dialogue.say("ICA HANDLER", state.mode == "Superhot" and "Time moves when you move, 47. The [ key switches to bullet time."
                                  or "The [ key switches bullet time on and off, 47.", "", 6.0)

  -- Give the nearest person a two-point patrol.
  local actors = obm.world.actors()
  local p = obm.world.player()
  if p and #actors > 0 then
    local nearest = nil
    local best = 1e9
    for _, a in ipairs(actors) do
      if a.alive and a.species == "human" then
        local d = math.sqrt((a.x - p.x)^2 + (a.z - p.z)^2)
        if d < best then best = d nearest = a end
      end
    end
    if nearest then
      obm.ai.set_patrol(nearest.ref, {
        { x = nearest.x, y = nearest.y, z = nearest.z, wait = 1.0 },
        { x = nearest.x + 180, y = nearest.y, z = nearest.z + 120, wait = 1.0 },
      }, 130.0)
      obm.log("Assigned custom patrol to " .. tostring(nearest.name))
    end
  end
end)

obm.on("frame", function(dt)
  if not state.active then return end
  state.elapsed = state.elapsed + (dt or 0.016)
  local p = obm.world.player()
  if not p then return end

  if obm.input.just_pressed("[") then
    if state.mode == "Superhot" then
      state.mode = "BulletTime"
      state.bullet_time = true
    else
      state.bullet_time = not state.bullet_time
    end
    obm.dialogue.say("CHRONOS", state.bullet_time and "Bullet time on." or "Normal time restored.", "", 2.5)
  end

  if obm.input.just_pressed("]") then
    local actors = obm.world.actors()
    for _, a in ipairs(actors) do
      if a.alive and math.sqrt((a.x - p.x)^2 + (a.z - p.z)^2) < 600 then
        obm.physics.ragdoll(a.ref, 0.0, 1.0, 0.5, 45.0)
        obm.camera.shake(6.0, 0.3)
        break
      end
    end
  end

  if state.mode == "Superhot" then
    local moving = false
    if state.last_x then
      local dist = math.sqrt((p.x - state.last_x)^2 + (p.z - state.last_z)^2)
      moving = dist > 0.6
    end
    state.last_x, state.last_z = p.x, p.z
    -- Let the mission intro fade-in finish at normal speed before engaging slow-motion.
    if state.elapsed < 1.6 then
      state.scale = 1.0
    else
      state.scale = moving and 1.0 or 0.14
    end
  else
    state.scale = state.bullet_time and 0.30 or 1.0
  end
  obm.time.set_scale(state.scale)
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local txt = string.format("%s  -  TIME %.2fX  -  [ KEY: BULLET TIME  -  ] KEY: RAGDOLL",
                            string.upper(state.mode), state.scale)
  local tw, th = obm.hud.text_size(sz.h * 0.017, txt, true)
  local x = sz.w * 0.5 - tw * 0.5 - sz.w * 0.010
  local y = sz.h * 0.014
  obm.hud.rect(x, y, tw + sz.w * 0.020, th + sz.h * 0.008, 0x060607, 0.80)
  obm.hud.rect(x, y + th + sz.h * 0.006, tw + sz.w * 0.020, 2.0, state.scale < 0.5 and 0x38d0ff or 0xc81822, 1.0)
  obm.hud.text(x + sz.w * 0.010, y + sz.h * 0.004, sz.h * 0.017, 0xf2eee6, 1.0, txt, true)
end)
