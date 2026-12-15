local inside = {}
local fired = {}
local actors = {}
local waiting = {}
local pending = {}
local prompt, promptBlock
local doors
local remaining = 0
local elapsed = 0
local active = true
local gated = false

local function clearPrompt()
    if prompt then
        obm.actions.unregister("ed." .. prompt.id)
        prompt, promptBlock = nil, nil
    end
end

local function reset()
    clearPrompt()
    inside, fired, actors, doors = {}, {}, {}, nil
    pending, waiting = {}, {}
    remaining, elapsed, active = 0, 0, true
    for _, t in ipairs(triggers) do
        if t.effect == "required" then remaining = remaining + 1 end
    end
    gated = remaining > 0
end

local function reached(t, p)
    local dx, dz = p.x - t.x, p.z - t.z
    return p.y >= t.y - 2 and p.y <= t.y + t.height and
           math.abs(dx * t.cosine + dz * t.sine) <= t.length and
           math.abs(dz * t.cosine - dx * t.sine) <= t.width
end

local function apply(a, subject)
    if a.outfit then return obm.player.set_disguise(a.outfit) end
    if a.camera then return setEditorCamera(a.camera, a.effect) end
    if a.sound then return setEditorSound(a.sound, a.effect) end
    if a.light then return setEditorLight(a.light, a.effect) end
    if a.door then
        if not doors then
            doors = {}
            if obm.world.door then
                for _, door in ipairs(obm.world.doors()) do doors[door.name] = door.ref end
            end
        end
        if a.stockDoor and obm.world.door and not doors[a.door] then doors[a.door] = obm.world.ref(a.door) end
        return doors[a.door] and obm.world.set_door(doors[a.door], a.effect, actors[subject]) or false
    end
end

local function output(t, slot)
    local a = t.outputs[slot]
    local changed = apply(a,t.subject)
    obm.log("editor_event output " .. t.id .. " " .. math.floor(elapsed*1000) .. " " .. slot .. (changed and " applied" or " failed"))
end

local function eligible(t)
    return active and (not t.requires or fired[t.requires]) and not (t.once and fired[t.id]) and not waiting[t.id]
end

local function fire(t)
    fired[t.id] = true
    local changed = apply(t,t.subject)
    local result = changed == nil and "" or changed and " applied" or " failed"
    if changed == false then obm.warn("Trigger action failed for " .. t.id) end
    obm.log("editor_event trigger " .. t.id .. " " .. math.floor(elapsed * 1000) .. result)
    if t.objective then
        editorContract:complete_objective(t.objective)
        if t.effect == "required" then remaining = remaining - 1 end
        obm.mission.say(t.text)
    elseif t.effect == "fail" then
        active = false
        obm.mission.say(t.text, "warning")
        obm.mission.fail(t.locale)
        return
    else
        obm.mission.say(t.text, changed ~= nil and "info" or t.effect)
    end
    for slot, a in ipairs(t.outputs or {}) do
        if a.delay == 0 then
            output(t,slot)
        else
            waiting[t.id] = (waiting[t.id] or 0) + 1
            pending[#pending+1] = {at=elapsed+a.delay, trigger=t, slot=slot}
        end
    end
end

local function updateOutputs()
    if #pending == 0 then return end
    local later = {}
    for _, job in ipairs(pending) do
        if elapsed >= job.at then
            output(job.trigger,job.slot)
            local id = job.trigger.id
            waiting[id] = waiting[id] - 1
            if waiting[id] == 0 then waiting[id] = nil end
        else
            later[#later+1] = job
        end
    end
    pending = later
end

local function missingCredential(t, gear)
    if t.requiredItem then
        if not gear.items then
            gear.items = {}
            for _, item in ipairs(obm.player.inventory()) do gear.items[item.template] = true end
        end
        if not gear.items[t.requiredItem] then return "Needs " .. t.itemLabel end
    end
    if t.requiredOutfit then
        if gear.outfit == nil then gear.outfit = obm.player.outfit() or false end
        local name = gear.outfit and gear.outfit.name or ""
        if name:sub(1,#t.requiredOutfit) ~= t.requiredOutfit then return "Wear " .. t.outfitLabel end
    end
end

local function offer(t, blocked)
    if prompt == t and promptBlock == blocked then return end
    clearPrompt()
    if not t then return end
    local options = {label=blocked or t.prompt,key=t.key,x=t.x,y=t.y,z=t.z,radius=math.sqrt(t.width^2+t.length^2+t.height^2)+4}
    if obm.actions.register("ed." .. t.id, options, function()
        local p = obm.player.get()
        if prompt ~= t or not eligible(t) or not p or obm.scene.menu_open() or not reached(t,p) then return end
        local reason = missingCredential(t,{})
        if reason then
            obm.log("editor_event denied " .. t.id .. " " .. math.floor(elapsed*1000) .. " " .. reason)
            obm.mission.say(reason, "warning")
        else
            fire(t)
        end
    end) then prompt, promptBlock = t, blocked end
end

local function finish()
    active = false
    clearPrompt()
    waiting, pending = {}, {}
end

reset()
obm.on("scene_loaded", reset)
obm.on("scene_unload", finish)
obm.on("mission_outcome", finish)
obm.on("frame", function(dt)
    if not active or dt <= 0 or (editorContract and not editorContract.started) or obm.scene.menu_open() then
        clearPrompt()
        return
    end
    local player = obm.player.get()
    if not player then clearPrompt() return end
    elapsed = elapsed + dt
    updateOutputs()
    local poses = {[""] = player}
    local nearest, distance, blocked
    local gear = {}
    for i, t in ipairs(triggers) do
        if eligible(t) then
            if poses[t.subject] == nil then
                actors[t.subject] = actors[t.subject] or obm.mission.actor(t.subject)
                local a = actors[t.subject] and obm.world.actor(actors[t.subject])
                poses[t.subject] = a and a.alive and a or false
            end
            if poses[t.subject] then
                local now = reached(t, poses[t.subject])
                local missing = (now or inside[i]) and missingCredential(t,gear) or nil
                if t.prompt then
                    if now then
                        local d = (player.x-t.x)^2 + (player.y-t.y)^2 + (player.z-t.z)^2
                        if not distance or d < distance then nearest, distance, blocked = t, d, missing end
                    end
                elseif not missing and (now and not inside[i] and not t.leave or not now and inside[i] and t.leave) then
                    fire(t)
                end
                inside[i] = now and (t.leave or not missing)
                if not active then clearPrompt() return end
            end
        end
    end
    offer(nearest, blocked)
    if gated and editorContract.all_dead and remaining == 0 then editorContract:show_exits() end
end)

if gated then
    obm.scripts.on_message("M01_ExitPlane", function(event)
        if active and remaining == 0 and editorContract.started then
            editorContract:exit_used(event.msg)
        end
    end)
end
