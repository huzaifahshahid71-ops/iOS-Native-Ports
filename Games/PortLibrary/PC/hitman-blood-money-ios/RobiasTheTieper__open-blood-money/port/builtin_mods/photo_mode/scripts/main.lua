-- Photo mode: the binding (F8) pauses the game and its sound, hides the HUD and
-- frees the camera. WASD or the left stick move it, the mouse or the right
-- stick look, Space and left Ctrl (or the shoulder buttons) rise and descend,
-- left Shift goes faster. The binding again, a menu or a scene change returns
-- to the game camera.

local SPEED = 300
local FAST = 4
local MOUSE_TURN = 0.003
local STICK_TURN = 2
local PITCH_LIMIT = 1.5

local active = false
local saved_osd = true
local x, y, z, yaw, pitch = 0, 0, 0, 0, 0

local function key(name)
  return obm.input.is_down(name) and 1 or 0
end

local function pad(name)
  return obm.input.pad_down(name) and 1 or 0
end

local function leave()
  if not active then return end
  active = false
  obm.camera.clear_override()
  obm.time.pause(false)
  obm.hud.set_osd_visible(saved_osd)
end

local function enter()
  local player = obm.world.player()
  local pose = obm.camera.get_pose()
  if not player or not player.alive or not pose or obm.movies.playing() or obm.scene.menu_open() then return end
  active = true
  x, y, z = pose.x, pose.y, pose.z
  yaw = math.atan(pose.fx, pose.fz)
  pitch = math.asin(math.max(-1, math.min(1, pose.fy)))
  saved_osd = obm.hud.osd_visible()
  obm.hud.set_osd_visible(false)
  obm.time.pause(true)
end

-- Moves the free camera by this frame's input, in real time (the game is paused).
local function fly()
  local dt = math.min(obm.time.real_dt(), 0.1)
  local mx, my = obm.input.mouse_delta()
  yaw = yaw + mx * MOUSE_TURN + obm.input.pad_axis("rightx") * STICK_TURN * dt
  pitch = pitch - my * MOUSE_TURN - obm.input.pad_axis("righty") * STICK_TURN * dt
  pitch = math.max(-PITCH_LIMIT, math.min(PITCH_LIMIT, pitch))
  local forward = key("W") - key("S") - obm.input.pad_axis("lefty")
  local right = key("D") - key("A") + obm.input.pad_axis("leftx")
  local up = key("Space") - key("Left Ctrl") + pad("rightshoulder") - pad("leftshoulder")
  local step = SPEED * dt * (obm.input.is_down("Left Shift") and FAST or 1)
  local dx, dy, dz = math.sin(yaw) * math.cos(pitch), math.sin(pitch), math.cos(yaw) * math.cos(pitch)
  -- Right is level: the direction turned a quarter about the up axis.
  local rx, rz = math.cos(yaw), -math.sin(yaw)
  x = x + (dx * forward + rx * right) * step
  y = y + dy * forward * step + up * step
  z = z + (dz * forward + rz * right) * step
  obm.camera.set_override(x, y, z, x + dx, y + dy, z + dz, 1.0, { move_camera = true })
end

obm.on("frame", function()
  local pressed = obm.input.binding_pressed("toggle")
  if active then
    if pressed or obm.scene.menu_open() or not obm.world.player() then
      leave()
    else
      fly()
    end
  elseif pressed then
    enter()
    if active then fly() end
  end
end)

obm.on("scene_unload", function()
  leave()
end)
