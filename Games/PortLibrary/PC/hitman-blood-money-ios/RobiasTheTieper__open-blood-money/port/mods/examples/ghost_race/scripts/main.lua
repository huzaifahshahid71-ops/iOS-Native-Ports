-- Ghost race.
--
-- Recording starts when a mission loads. F7 ends the run: its time is
-- compared with the best time stored for this scene, and only a faster run
-- replaces the stored ghost. The best ghost is played back every time the
-- mission loads. A recording holds at most 6 minutes (3,600 frames at
-- 0.1 s); a longer run keeps its first 6 minutes as the ghost.
--
-- With mod networking allowed, 47's position is also sent to the rival's
-- machine and the rival is drawn as a second figure.

local SEND_INTERVAL = 0.05

local state = {
  active = false,
  scene = "",
  recording = false,
  run_clock = 0.0,      -- seconds since this attempt started
  best_time = nil,      -- seconds, or nil when no run has been saved
  net_ok = false,
  peer_ip = "127.0.0.1",
  port = 47470,
  send_timer = 0.0,
}

local function storage_key()
  return "ghost_" .. state.scene
end

-- Saved as { time = seconds, frames = { {t, x, y, z}, ... } }.
local function load_best()
  local saved = obm.storage.read(storage_key())
  if type(saved) == "table" and type(saved.time) == "number"
     and type(saved.frames) == "table" and #saved.frames >= 2 then
    return saved
  end
  return nil
end

local function play_best(best)
  obm.ghost.play("best", best.frames, { label = string.format("BEST %.1fs", best.time), color = 0x38d0ff, loop = true })
end

local function start_attempt()
  obm.ghost.start_record()
  state.recording = true
  state.run_clock = 0.0
end

local function finish_run()
  local frames = obm.ghost.stop_record()
  state.recording = false
  local run_time = state.run_clock
  if #frames < 2 then
    obm.mission.show_warning("RUN TOO SHORT TO SAVE")
  elseif state.best_time == nil or run_time < state.best_time then
    local best = { time = run_time, frames = frames }
    obm.storage.write(storage_key(), best)
    state.best_time = run_time
    play_best(best)
    obm.mission.show_info(string.format("NEW BEST: %.1f S", run_time), false)
  else
    obm.mission.show_info(string.format("%.1f S - BEST IS STILL %.1f S", run_time, state.best_time), false)
  end
  start_attempt()
end

obm.on("scene_loaded", function(scene)
  state.scene = scene
  state.active = obm.scene.is_gameplay()
  state.recording = false
  state.best_time = nil
  state.net_ok = false
  if not state.active then return end

  local best = load_best()
  if best then
    state.best_time = best.time
    play_best(best)
  end
  start_attempt()

  state.peer_ip = obm.config.get("peer_ip", "127.0.0.1")
  state.port = obm.config.get("lan_port", 47470)
  if obm.net.allowed() then
    state.net_ok = obm.net.open(state.port)
  end
end)

obm.on("scene_unload", function()
  if state.net_ok then
    obm.net.close()
    state.net_ok = false
  end
end)

obm.on("frame", function(dt)
  if not state.active then return end
  state.run_clock = state.run_clock + dt
  if state.recording and obm.input.just_pressed("F7") then
    finish_run()
  end

  if state.net_ok then
    state.send_timer = state.send_timer + dt
    local p = obm.world.player()
    if p and state.send_timer >= SEND_INTERVAL then
      state.send_timer = 0.0
      obm.net.send(state.peer_ip, state.port, string.format("POSE %.1f %.1f %.1f", p.x, p.y, p.z))
    end
    -- poll returns data, host, port for each waiting packet, then nil.
    local data, host = obm.net.poll()
    while data do
      if host == state.peer_ip or host == "127.0.0.1" then
        local sx, sy, sz = data:match("^POSE ([%-%d%.]+) ([%-%d%.]+) ([%-%d%.]+)$")
        if sx then
          local x, y, z = tonumber(sx), tonumber(sy), tonumber(sz)
          if x and y and z then
            obm.ghost.set_pose("rival", x, y, z, "RIVAL", 0xf04040)
          end
        end
      end
      data, host = obm.net.poll()
    end
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  local size = sz.h * 0.016
  local best = state.best_time and string.format("BEST %.1f S", state.best_time) or "NO BEST YET"
  local net = state.net_ok and ("LAN: " .. state.peer_ip) or "LAN: OFF"
  local txt = string.format("GHOST RACE  -  RUN %.1f S  -  %s  -  [F7] FINISH RUN  -  %s",
                            state.run_clock, best, net)
  local tw, th = obm.hud.text_size(size, txt, true)
  local x = sz.w * 0.025
  local y = sz.h * 0.130
  obm.hud.rect(x, y, tw + sz.w * 0.016, th + sz.h * 0.008, 0x060a12, 0.80)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.008, 0x38d0ff, 1.0)
  obm.hud.text(x + sz.w * 0.008, y + sz.h * 0.004, size, 0x9be6ff, 1.0, txt, true)
end)
