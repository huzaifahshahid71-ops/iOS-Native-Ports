-- The targets' photographs for the dossier: at the start of the contract the
-- camera visits each target in turn, behind a cover card on the HUD, and a
-- head and shoulders crop of the picture is kept (obm.hud.snapshot).

local Photos = {}

-- Head height above an actor's position, the camera's distance from the face
-- and its horizontal field of view: a head and shoulders frame in a 3:4 crop
-- of the middle of the picture.
local HEAD = 162
local LOOK = 155
local DIST = 165
local FOV = 34
local CAPSULE = 45
-- Frames for the game camera to settle in a new room and the textures to
-- stream before the picture is taken.
local SETTLE_FRAMES = 8
-- Ways round the face to try, in degrees from straight ahead, when the front
-- is blocked.
local ANGLES = { 0, 30, -30, 60, -60, 100, -100, 150, -150, 180 }
local MAX_W, MAX_H = 240, 320
-- Real seconds: each target's frame at least, and the card held once all
-- are in, so it reads as a transmission rather than a flash.
local MIN_PER_TARGET = 0.45
local HOLD = 0.8

-- The camera for a target's portrait: in front of the face, or turned round
-- until nothing stands between the camera and the head.
local function camera_for(ref)
  local a = obm.world.actor(ref)
  if not a then return nil end
  local fx, _, fz = obm.ai.get_forward(ref)
  fx, fz = fx or 0, fz or 1
  local len = math.sqrt(fx * fx + fz * fz)
  if len < 0.01 then fx, fz, len = 0, 1, 1 end
  fx, fz = fx / len, fz / len
  local hx, hy, hz = a.x, a.y + HEAD, a.z
  local best, best_dist
  for _, deg in ipairs(ANGLES) do
    local r = math.rad(deg)
    local dx = fx * math.cos(r) - fz * math.sin(r)
    local dz = fx * math.sin(r) + fz * math.cos(r)
    local sx, sz = hx + dx * CAPSULE, hz + dz * CAPSULE
    local hit = obm.world.raycast(sx, hy, sz, hx + dx * DIST, hy, hz + dz * DIST)
    local free = hit and (CAPSULE + hit.dist) or DIST
    if not hit then return hx + dx * DIST, hy, hz + dz * DIST, hx, a.y + LOOK, hz end
    if not best_dist or free > best_dist then best, best_dist = { dx, dz }, free end
  end
  -- Everything is close: as far as the clearest way allows.
  local d = math.max(CAPSULE + 10, best_dist - 15)
  return hx + best[1] * d, hy, hz + best[2] * d, hx, a.y + LOOK, hz
end

function Photos.capture(ref, id)
  local actor = obm.world.actor(ref)
  local camera = obm.camera.get_pose()
  if not actor or not camera then return nil, "no_view" end
  local x, y, visible = obm.hud.world_to_screen(actor.x, actor.y + LOOK, actor.z)
  local _, top = obm.hud.world_to_screen(actor.x, actor.y + LOOK + 32, actor.z)
  if not visible or not top or y - top < 14 then return nil, "out_of_frame" end
  local hit = obm.world.raycast(camera.x, camera.y, camera.z, actor.x, actor.y + HEAD, actor.z)
  if hit and hit.ref ~= ref and hit.ref ~= obm.world.player().ref then return nil, "occluded" end
  local h = (y - top) * 2
  local w = h * 0.75
  local size = obm.hud.size()
  if x < w / 2 or x + w / 2 > size.w or top + h > size.h then return nil, "clipped" end
  return obm.hud.snapshot(id, x - w / 2, top, w, h, { max_w = MAX_W, max_h = MAX_H, levels = true })
end

-- Takes the photographs as a task; state.photos tracks it for the cover card.
function Photos.take(state)
  local targets = state.contract.targets
  state.photos = { active = true, index = 0, count = #targets, finished = nil }
  obm.task.run(function()
    local osd = obm.hud.osd_visible()
    obm.hud.set_osd_visible(false)
    for i, t in ipairs(targets) do
      state.photos.index = i
      local began = obm.time.now()
      local a = obm.world.actor(t.ref)
      if a and a.alive then
        local pose
        for _ = 1, SETTLE_FRAMES do
          -- Again each frame, as the target may walk.
          local px, py, pz, tx, ty, tz = camera_for(t.ref)
          if px then
            pose = true
            obm.camera.set_override(px, py, pz, tx, ty, tz, 1.0, { render_only = true, horizontal_fov = FOV })
          end
          obm.task.wait_frames(1)
        end
        if pose then
          local size = obm.hud.size()
          local h = size.h * 0.86
          local w = h * 0.75
          local image = obm.hud.snapshot("target" .. i, (size.w - w) * 0.5, (size.h - h) * 0.5, w, h,
            { max_w = MAX_W, max_h = MAX_H, levels = true })
          if image then
            -- Taken at the start of the next frame, from the picture this
            -- one draws.
            for _ = 1, 4 do
              obm.task.wait_frames(1)
              if obm.hud.image_ready(image.id) then break end
            end
            if obm.hud.image_ready(image.id) then t.photo = image.id end
          end
        end
      end
      obm.task.wait_real(math.max(0, MIN_PER_TARGET - (obm.time.now() - began)))
    end
    obm.camera.clear_override()
    obm.hud.set_osd_visible(osd)
    -- The game camera back behind 47 before the card lifts.
    obm.task.wait_frames(3)
    state.photos.index = #targets + 1
    obm.task.wait_real(HOLD)
    -- The mission's hold ends under the card, whose fade then shows the game.
    obm.mission.release(0)
    state.photos.active = false
    -- The contract's clock starts as the card lifts.
    state.start_time = obm.mission.level_time()
    state.photos.finished = obm.time.now()
  end)
end

-- How much the cover card shows: 1 while the camera is away, fading after.
function Photos.cover(state)
  local p = state.photos
  if not p then return 0 end
  if p.active then return 1 end
  local k = 1 - (obm.time.now() - (p.finished or 0)) / 0.5
  return k > 0 and k or 0
end

function Photos.stop(state)
  if state.photos and state.photos.active then
    obm.camera.clear_override()
    obm.hud.set_osd_visible(true)
  end
  state.photos = nil
end

return Photos
