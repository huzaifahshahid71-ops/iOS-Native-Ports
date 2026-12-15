-- Camera modes and a kill camera.
--
-- O cycles the camera: the game's own, over the shoulder, first person and
-- overhead, each placed every frame with obm.camera.set_override. Each kill
-- slows time to 0.28 for 2.2 s while the camera circles the body.

local MODES = { "STANDARD", "OVER THE SHOULDER", "FIRST PERSON", "OVERHEAD" }
local state = {
  active = false,
  mode = 1,
  killcam_timer = 0.0,
  killcam_pos = nil,
  killcam_angle = 0.0,
}

obm.on("scene_loaded", function(scene_name)
  state.active = obm.scene.is_gameplay()
  state.mode = 1
  state.killcam_timer = 0.0
  state.killcam_pos = nil
  obm.camera.clear_override()
  obm.time.set_scale(1.0)
  if state.active then
    obm.log("Cinematic Camera & Kill-Cam ready on " .. tostring(scene_name))
  end
end)

obm.on("actor_killed", function(actor)
  if not state.active or type(actor) ~= "table" then return end
  state.killcam_timer = 2.2
  state.killcam_pos = { x = actor.x, y = actor.y + 95, z = actor.z }
  state.killcam_angle = 0.0
  obm.time.set_scale(0.28)
end)

obm.on("frame", function(dt)
  if not state.active then return end
  local d = dt or 0.016

  if obm.input.just_pressed("O") then
    state.mode = (state.mode % #MODES) + 1
    if state.mode == 1 then obm.camera.clear_override() end
    obm.mission.show_info("CAMERA: " .. MODES[state.mode], false)
  end

  if state.killcam_timer > 0 and state.killcam_pos then
    state.killcam_timer = state.killcam_timer - d
    state.killcam_angle = state.killcam_angle + d * 1.65
    local k = state.killcam_pos
    local r = 210.0
    local cx = k.x + math.cos(state.killcam_angle) * r
    local cy = k.y + 55.0
    local cz = k.z + math.sin(state.killcam_angle) * r
    obm.camera.set_override(cx, cy, cz, k.x, k.y, k.z, 0.85)
    if state.killcam_timer <= 0 then
      state.killcam_pos = nil
      obm.time.set_scale(1.0)
      if state.mode == 1 then obm.camera.clear_override() end
    end
    return
  end

  if state.mode == 1 then return end
  local p = obm.world.player()
  local fx, _, fz = obm.player.get_forward()
  if not p or not fx then return end
  local rx, rz = fz, -fx -- right vector on XZ plane

  if state.mode == 2 then
    -- Over the shoulder
    obm.camera.set_override(p.x - fx * 155 + rx * 42, p.y + 158, p.z - fz * 155 + rz * 42,
                            p.x + fx * 350 + rx * 18, p.y + 148, p.z + fz * 350 + rz * 18, 0.92)
  elseif state.mode == 3 then
    -- First person, at head height
    obm.camera.set_override(p.x + fx * 18, p.y + 166, p.z + fz * 18,
                            p.x + fx * 420, p.y + 162, p.z + fz * 420, 1.15)
  elseif state.mode == 4 then
    -- Overhead
    obm.camera.set_override(p.x - fx * 260, p.y + 540, p.z - fz * 260,
                            p.x + fx * 60, p.y + 80, p.z + fz * 60, 1.0)
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local txt = state.killcam_timer > 0 and "KILL CAMERA  -  SLOW MOTION"
              or ("CAMERA: " .. MODES[state.mode] .. "  -  [O] NEXT")
  local tw, th = obm.hud.text_size(sz.h * 0.015, txt, true)
  local x = sz.w * 0.5 - tw * 0.5 - sz.w * 0.008
  local y = sz.h * 0.045
  obm.hud.rect(x, y, tw + sz.w * 0.016, th + sz.h * 0.008, 0x060607, 0.78)
  obm.hud.rect(x, y, tw + sz.w * 0.016, 2.0, state.killcam_timer > 0 and 0xc81822 or 0x38d0ff, 1.0)
  obm.hud.text(x + sz.w * 0.008, y + sz.h * 0.004, sz.h * 0.015, 0xf2eee6, 0.95, txt, true)
end)
