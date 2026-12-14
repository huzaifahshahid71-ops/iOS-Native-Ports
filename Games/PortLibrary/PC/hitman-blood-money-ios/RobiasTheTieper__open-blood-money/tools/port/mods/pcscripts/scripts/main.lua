-- Test harness for the PC version's level-script changes (pc_scripts; docs/development/port/
-- native-scripts.md, "Script patches", and pc-data.md, "Scene scripts with the PC data").
-- It logs, with the frame since the scene loaded, the messages and interface calls the five
-- changes make, and from frame 600 sets up a situation, by the scene:
--   M03    kills the second target, then sends the level control evm03_singerdead and
--          evm03_exitboxenter, so the PC's exit action and its killing of the first target show
--   M02    kills the actor nearest 47 (blood for the decal change), then alarms the grotto bunny
--          and sends her evm02_trygovson, which the PC sends her again 20 s later while she is busy
--   M10    sends the scientist starttomove at 80 s and from 120 s m10_checksuitcase every
--          30 s, which starts his suitcase inspection once he waits for it
--   others kills the actor nearest 47, so blood decals come into other actors' view
-- Run with OPENBLOOD_MODS_DIR=tools/port/mods, OPENBLOOD_ENABLE_MOD=pcscripts, OPENBLOOD_ONLY_MODS=1.
local frame = 0
local action = ""
local start = 600

local function log(fmt, ...)
  obm.log(string.format("pcscripts %d (%.2f s): " .. fmt, frame, obm.mission.level_time() or 0, ...))
end

local function name_of(ref)
  local a = obm.world.actor(ref)
  return a and a.name or tostring(ref)
end

local messages = { "evm02_trygovson", "evm03_exitboxenter", "evm03_singerdead", "actionshow", "characterkilled",
  "m10_checksuitcase", "m10_getoutofcar", "starttomove", "m10_stopfollow", "m10_scientistarrived", "decalvisible" }
for _, m in ipairs(messages) do
  obm.scripts.on_message(m, function(ev)
    log("message %s to %s (%s)", m, name_of(ev.target), tostring(ev.script))
  end)
end

local calls = {
  { "Zhm3Actor__Disabledrag" },
  { "Zgeom__Copyobjectposdir", "M10_M10_Scientist" },
  { "Zhm3Actor__Removedecal" },
  { "Zhm3Actor__Die" },
  { "Silevelcontrol__Completeobjective" },
  { "Silevelcontrol__Remove_Existing_Eventcam" },
}
for _, c in ipairs(calls) do
  local ok = pcall(function()
    local function hook(call)
      local args = {}
      for i, v in ipairs(call.args or {}) do
        args[i] = tostring(v)
      end
      log("call %s from %s on %s (%s)", call.api, tostring(call.script), name_of(call.object), table.concat(args, ", "))
      return nil
    end
    if c[2] then
      obm.scripts.hook_api(c[1], { script = c[2] }, hook)
    else
      obm.scripts.hook_api(c[1], hook)
    end
  end)
  if not ok then
    log("no interface %s", c[1])
  end
end

local function script_object(name)
  for _, s in ipairs(obm.scripts.list() or {}) do
    if s.script == name then
      return s.ref
    end
  end
  return nil
end

local function targets()
  local list = {}
  for _, a in ipairs(obm.world.actors() or {}) do
    if a.role == "target" then
      list[#list + 1] = a
    end
  end
  return list
end

obm.on("scene_loaded", function(name)
  frame = 0
  local scene = string.lower(tostring(name))
  action = string.find(scene, "m03", 1, true) and "m03" or string.find(scene, "m02", 1, true) and "m02" or
    string.find(scene, "m10", 1, true) and "m10" or "decal"
  log("scene %s, action %s", tostring(name), action)
end)

local steps = {}

steps.m03 = function(step)
  local control = script_object("M03_M03_Levelcontrol")
  if step == 0 then
    for _, a in ipairs(targets()) do
      log("target %s %s alive %s", tostring(a.ref), tostring(a.name), tostring(a.alive))
    end
    -- The second target is the one that is not the singer.
    local second = "ambassador"
    for _, a in ipairs(targets()) do
      if string.find(string.lower(a.name), second, 1, true) then
        log("killing %s", a.name)
        obm.physics.ragdoll(a.ref)
      end
    end
  elseif step == 1 and control then
    log("sending evm03_singerdead to %s", tostring(control))
    obm.scripts.send(control, "evm03_singerdead")
  elseif step == 2 and control then
    log("sending evm03_exitboxenter to %s", tostring(control))
    obm.scripts.send(control, "evm03_exitboxenter")
  elseif step == 3 then
    for _, a in ipairs(targets()) do
      log("target %s %s alive %s", tostring(a.ref), tostring(a.name), tostring(a.alive))
    end
  end
end

steps.decal = function(step)
  if step ~= 0 then
    return
  end
  local p = obm.world.player()
  local best, distance = nil, nil
  for _, a in ipairs(obm.world.actors() or {}) do
    if a.alive and a.species == "human" and p then
      local d = (a.x - p.x) ^ 2 + (a.z - p.z) ^ 2
      if not distance or d < distance then
        best, distance = a, d
      end
    end
  end
  if best then
    log("killing %s", best.name)
    obm.physics.ragdoll(best.ref)
  end
end

local function nearest(x, z, skip)
  local best, distance = nil, nil
  for _, a in ipairs(obm.world.actors() or {}) do
    if a.alive and a.species == "human" and a.ref ~= skip then
      local d = (a.x - x) ^ 2 + (a.z - z) ^ 2
      if not distance or d < distance then
        best, distance = a, d
      end
    end
  end
  return best
end

-- The grotto bunny: 47 appears next to her and someone dies in front of her, then
-- evm02_trygovson arrives three times, about 1 s, 10 s and 20 s later.
steps.m02 = function(step)
  if step == 0 then
    steps.decal(0)
    return
  elseif step ~= 1 and step ~= 1.2 and step ~= 3 and step ~= 5 then
    return
  end
  local bunny = obm.mission.actor("Actors!Specials!GrothoBunny!grothobunny")
  local a = bunny and obm.world.actor(bunny)
  if not a then
    log("no grotto bunny")
    return
  end
  if step == 1 then
    local p = obm.world.player()
    if p then
      obm.world.set_pos(p.ref, a.x + 60, a.y, a.z)
    end
    local victim = nearest(a.x, a.z, bunny)
    if victim then
      log("killing %s next to %s", victim.name, a.name)
      obm.physics.ragdoll(victim.ref)
    end
  else
    -- The first request sends her to her seat; the later ones find her sitting.
    log("sending evm02_trygovson to %s", a.name)
    obm.scripts.send(bunny, "evm02_trygovson")
  end
end

steps.m10 = function(step)
  local scientist = obm.mission.actor("Actors!Specials!Scientist")
  if step == 12 and scientist then
    -- Out of the car he waits for this before he sends his bodyguards off and walks to
    -- the meeting spot, where he waits for the suitcase.
    log("sending starttomove to the scientist")
    obm.scripts.send(scientist, "starttomove")
  end
  if step < 20 or step % 6 ~= 0 then
    return
  end
  if scientist then
    log("sending m10_checksuitcase to the scientist")
    obm.scripts.send(scientist, "m10_checksuitcase")
  end
end

obm.on("frame", function(dt)
  frame = frame + 1
  local run = steps[action]
  if run and frame >= start and (frame - start) % 150 == 0 then
    run((frame - start) // 150)
  elseif run and frame == start + 180 then
    run(1.2)
  end
end)
