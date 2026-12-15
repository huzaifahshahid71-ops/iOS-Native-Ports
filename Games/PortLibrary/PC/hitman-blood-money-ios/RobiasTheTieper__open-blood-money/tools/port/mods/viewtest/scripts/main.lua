-- Test harness for the scene scripts' 64-bit view fixes (docs/development/port/native-scripts.md).
-- After the briefing it puts 47 in front of one actor after another, guards first, so that their
-- perception, trespass warnings, access checks and combat run, and it makes a noise there.
-- Deterministic: the order is the order of obm.world.actors().
local frame = 0
local start = tonumber(os and os.getenv and os.getenv("VIEWTEST_START") or "") or 450
local every = tonumber(os and os.getenv and os.getenv("VIEWTEST_EVERY") or "") or 150
local targets = nil
local index = 0

local function pick()
  local guards, others = {}, {}
  for _, a in ipairs(obm.world.actors() or {}) do
    if a.alive and a.species == "human" then
      if a.role == "guard" or a.role == "police" then
        guards[#guards + 1] = a.ref
      else
        others[#others + 1] = a.ref
      end
    end
  end
  for _, r in ipairs(others) do guards[#guards + 1] = r end
  return guards
end

obm.on("scene_loaded", function(name)
  frame = 0
  targets = nil
  index = 0
  obm.log("scene " .. tostring(name))
end)

obm.on("frame", function(dt)
  frame = frame + 1
  if frame < start or (frame - start) % every ~= 0 then
    return
  end
  if not targets then
    targets = pick()
    obm.log("viewtest: " .. #targets .. " actors")
  end
  index = index + 1
  local ref = targets[index]
  if not ref then
    return
  end
  local a = obm.world.actor(ref)
  local p = obm.world.player()
  if not a or not p or not a.alive then
    return
  end
  obm.world.set_pos(p.ref, a.x + 120, a.y, a.z)
  obm.world.distract(a.x + 120, a.y, a.z, 400)
  local q = obm.world.player()
  obm.log(string.format("viewtest %d: 47 at %s (%s, %s), trespassing %s", index, tostring(ref), tostring(a.name),
    tostring(a.role), tostring(q and q.trespassing)))
end)
