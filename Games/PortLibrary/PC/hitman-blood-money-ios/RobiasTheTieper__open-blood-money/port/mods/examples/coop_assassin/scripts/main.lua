-- Co-op partner.
--
-- Each player runs this mod with the other player's IP address in the
-- "Partner IP Address" setting and the same UDP port. Every 0.06 s the mod
-- sends 47's position to the partner, and draws the partner's last position
-- with obm.ghost.set_pose. Kills are sent too. Without networking (or until
-- the first packet arrives) the figure walks beside 47.
--
-- Networking must be allowed in Launcher > MODS (or OPENBLOOD_ALLOW_NET=1).

local SEND_INTERVAL = 0.06
local PEER_TIMEOUT = 3.0   -- seconds without a packet before falling back to solo
local GHOST_ID = "partner"
local COLOR = 0x38d0ff

local state = {
  active = false,
  net_ok = false,
  peer_ip = "127.0.0.1",
  port = 47471,
  since_packet = PEER_TIMEOUT,
  send_timer = 0.0,
  t = 0.0,
  peer_kills = 0,
}

local function has_peer()
  return state.since_packet < PEER_TIMEOUT
end

-- Accept packets only from the configured partner. Loopback is allowed for
-- testing both copies on one machine.
local function from_partner(host)
  return host == state.peer_ip or host == "127.0.0.1"
end

local function handle_packet(data)
  local sx, sy, sz = data:match("^POS ([%-%d%.]+) ([%-%d%.]+) ([%-%d%.]+)$")
  if sx then
    local x, y, z = tonumber(sx), tonumber(sy), tonumber(sz)
    if x and y and z then
      state.since_packet = 0.0
      obm.ghost.set_pose(GHOST_ID, x, y, z, "PARTNER (LAN)", COLOR)
    end
    return
  end
  local name = data:match("^KILL (.+)$")
  if name then
    state.since_packet = 0.0
    state.peer_kills = state.peer_kills + 1
    obm.mission.show_info("PARTNER ELIMINATED: " .. name, false)
  end
end

obm.on("scene_loaded", function(scene)
  state.active = obm.scene.is_gameplay()
  state.since_packet = PEER_TIMEOUT
  state.send_timer = 0.0
  state.t = 0.0
  state.peer_kills = 0
  state.net_ok = false
  if not state.active then return end

  state.peer_ip = obm.config.get("peer_ip", "127.0.0.1")
  state.port = obm.config.get("udp_port", 47471)
  if obm.net.allowed() then
    state.net_ok = obm.net.open(state.port)
    if not state.net_ok then
      obm.warn("could not open UDP port " .. state.port)
    end
  end
  obm.log(string.format("co-op on %s: partner %s:%d, network %s",
                        scene, state.peer_ip, state.port, tostring(state.net_ok)))
end)

obm.on("scene_unload", function()
  if state.net_ok then
    obm.net.close()
    state.net_ok = false
  end
end)

obm.on("actor_killed", function(actor)
  if not state.active or not state.net_ok or type(actor) ~= "table" then return end
  obm.net.send(state.peer_ip, state.port, "KILL " .. tostring(actor.name))
end)

obm.on("frame", function(dt)
  if not state.active then return end
  state.t = state.t + dt
  state.since_packet = state.since_packet + dt
  local p = obm.world.player()
  if not p then return end

  if state.net_ok then
    state.send_timer = state.send_timer + dt
    if state.send_timer >= SEND_INTERVAL then
      state.send_timer = 0.0
      obm.net.send(state.peer_ip, state.port, string.format("POS %.1f %.1f %.1f", p.x, p.y, p.z))
    end
    -- Read every waiting packet: poll returns data, host, port, or nil.
    local data, host = obm.net.poll()
    while data do
      if from_partner(host) then
        handle_packet(data)
      end
      data, host = obm.net.poll()
    end
  end

  if not has_peer() then
    -- Solo: keep the figure about 1.2 m to 47's right, swaying a little.
    local fx, _, fz = obm.player.get_forward()
    fx = fx or 0.0
    fz = fz or 1.0
    local x = p.x + fz * 115 + math.sin(state.t * 1.4) * 35
    local z = p.z - fx * 115 + math.cos(state.t * 1.4) * 35
    obm.ghost.set_pose(GHOST_ID, x, p.y, z, "PARTNER (SOLO)", COLOR)
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  local mode
  if has_peer() then
    mode = "LINKED TO " .. state.peer_ip
  elseif state.net_ok then
    mode = "WAITING FOR " .. state.peer_ip
  else
    mode = "SOLO"
  end
  local size = sz.h * 0.015
  local txt = string.format("CO-OP  -  %s  -  PARTNER KILLS: %d", mode, state.peer_kills)
  local tw, th = obm.hud.text_size(size, txt, true)
  local x = sz.w * 0.025
  local y = sz.h * 0.182
  obm.hud.rect(x, y, tw + sz.w * 0.016, th + sz.h * 0.008, 0x060607, 0.78)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.008, COLOR, 1.0)
  obm.hud.text(x + sz.w * 0.008, y + sz.h * 0.004, size, 0xf2eee6, 0.95, txt, true)
end)
