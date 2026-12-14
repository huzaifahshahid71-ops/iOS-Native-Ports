-- Enforcers, remote hacking and an ally.
--
-- Marks up to six people as enforcers: guards and police, and the first
-- three people found (obm.ai.set_enforcer: a dot that turns amber and red as
-- the port's suspicion meter fills while 47 is in front of them). H
-- switches off an online security camera within 12 m, or else opens or
-- closes the nearest door within 9 m. Y makes the nearest person an ally who
-- follows 47 (obm.ai.make_ally).

local state = {
  active = false,
  enforcers = 0,
  allies = 0,
  doors = 0,
  cams = 0,
}

obm.on("scene_loaded", function(scene_name)
  state.active = obm.scene.is_gameplay()
  state.enforcers = 0
  state.allies = 0
  if not state.active then return end

  local actors = obm.world.actors() or {}
  for _, a in ipairs(actors) do
    if a.alive and a.species == "human" and state.enforcers < 6 then
      if a.role == "guard" or a.role == "police" or string.find(string.lower(a.name or ""), "guard") or state.enforcers < 3 then
        obm.ai.set_enforcer(a.ref, true)
        state.enforcers = state.enforcers + 1
      end
    end
  end
  state.doors = #(obm.world.doors() or {})
  state.cams = #(obm.world.cameras() or {})
  obm.log(string.format("Enforcer/Hacker active on %s: %d enforcers, %d doors, %d cameras",
                        scene_name, state.enforcers, state.doors, state.cams))
end)

obm.on("frame", function()
  if not state.active then return end
  local p = obm.world.player()
  if not p then return end

  -- H: an online camera in range, or else the nearest door.
  if obm.input.just_pressed("H") then
    local hacked = false
    for _, c in ipairs(obm.world.cameras() or {}) do
      local d = math.sqrt((c.x - p.x)^2 + (c.z - p.z)^2)
      if c.online and d < 1200 then
        obm.world.set_camera_disabled(c.ref, true)
        obm.mission.show_info("CAMERA OFFLINE: " .. tostring(c.name), false)
        hacked = true
        break
      end
    end
    if not hacked then
      local bestD, bestDoor = 900, nil
      for _, dr in ipairs(obm.world.doors() or {}) do
        local d = math.sqrt((dr.x - p.x)^2 + (dr.z - p.z)^2)
        if d < bestD then bestD = d bestDoor = dr end
      end
      if bestDoor then
        obm.world.set_door(bestDoor.ref, bestDoor.open and "close" or "open")
        obm.mission.show_info("DOOR HACKED: " .. tostring(bestDoor.name), false)
        hacked = true
      end
    end
    if not hacked then
      obm.mission.show_info("NO HACKABLE DOOR OR CAMERA IN RANGE", false)
    end
  end

  -- Y: the nearest person who is not an ally yet.
  if obm.input.just_pressed("Y") then
    local bestD, bestA = 900, nil
    for _, a in ipairs(obm.world.actors() or {}) do
      if a.alive and a.species == "human" and not obm.ai.is_ally(a.ref) then
        local d = math.sqrt((a.x - p.x)^2 + (a.z - p.z)^2)
        if d < bestD then bestD = d bestA = a end
      end
    end
    if bestA then
      obm.ai.make_ally(bestA.ref, true)
      state.allies = state.allies + 1
      obm.mission.show_info("NEW ALLY: " .. tostring(bestA.name), false)
    end
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local txt = string.format("ENFORCERS: %d  -  ALLIES: %d  -  [H] HACK (%d DOORS, %d CAMERAS)  -  [Y] RECRUIT ALLY",
                            state.enforcers, state.allies, state.doors, state.cams)
  local tw, th = obm.hud.text_size(sz.h * 0.015, txt, true)
  local x = sz.w * 0.025
  local y = sz.h * 0.106
  obm.hud.rect(x, y, tw + sz.w * 0.016, th + sz.h * 0.008, 0x060607, 0.78)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.008, 0x38d0ff, 1.0)
  obm.hud.text(x + sz.w * 0.008, y + sz.h * 0.004, sz.h * 0.015, 0xf2eee6, 0.95, txt, true)
end)
