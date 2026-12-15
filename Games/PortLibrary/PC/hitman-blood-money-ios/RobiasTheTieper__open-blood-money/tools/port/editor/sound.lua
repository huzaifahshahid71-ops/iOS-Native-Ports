local emitterState = {}
local soundTime = 0
local soundTick = 0

local function reportSound(id, event)
    obm.log("editor_event sound " .. id .. " " .. math.floor(soundTime * 1000) .. " " .. event)
end

local function stopSound(id)
    local s = emitterState[id]
    if s.playing then
        if obm.audio.stop_emitter(id, editorSounds[id].fade) then reportSound(id, "stop") end
        s.playing = false
    end
end

local function setEditorSound(id, operation)
    local s = emitterState[id]
    if not s then return false end
    if operation == "sound_stop" or operation == "sound_toggle" and s.enabled then
        s.enabled = false
        stopSound(id)
    else
        if s.playing then obm.audio.stop_emitter(id) end
        s.enabled, s.playing, s.retry = true, false, 0
    end
    return true
end

local function resetSounds()
    soundTime, soundTick = 0, 0
    for id, source in pairs(editorSounds) do
        emitterState[id] = {enabled=source.enabled, playing=false, retry=0}
    end
end

resetSounds()
obm.on("scene_loaded", resetSounds)
obm.on("frame", function(dt)
    if dt <= 0 then return end
    soundTime, soundTick = soundTime + dt, soundTick + dt
    if soundTick < .1 then return end
    soundTick = 0
    local player = obm.player.get()
    if not player then return end
    for id, source in pairs(editorSounds) do
        local s = emitterState[id]
        local audible
        if source.room ~= "" then
            audible = string.lower(player.room or "") == string.lower(source.room)
        else
            local dx, dy, dz = source.x-player.x, source.y-player.y, source.z-player.z
            local range = source.range + (s.playing and 100 or 0)
            audible = dx*dx + dy*dy + dz*dz <= range*range
        end
        if not audible then
            stopSound(id)
        elseif s.enabled and not s.playing and soundTime >= s.retry then
            local resumed = source.loop and obm.audio.emitter_gain(id, source.volume, source.fade)
            local playing = resumed
            if not resumed then
                local volume = source.fade > 0 and 0 or source.volume
                if source.room ~= "" then
                    playing = obm.audio.play(source.file, volume, source.loop, id)
                else
                    playing = obm.audio.play_3d(source.file, source.x, source.y, source.z, source.range, volume, source.loop, id)
                end
                if playing and source.fade > 0 then obm.audio.emitter_gain(id, source.volume, source.fade) end
            end
            if playing then
                s.playing = true
                if not source.loop then s.enabled = false end
                reportSound(id, "play")
            else
                if s.retry == 0 then reportSound(id, "unavailable") end
                s.retry = soundTime + 2
            end
        end
    end
end)
