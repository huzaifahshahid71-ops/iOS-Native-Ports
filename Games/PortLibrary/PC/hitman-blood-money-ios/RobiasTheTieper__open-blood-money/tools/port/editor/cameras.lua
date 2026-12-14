local activeCamera
local cameraTime = 0
local pendingCamera = startCamera
local function cameraEvent(id, name)
    obm.log("editor_event camera " .. id .. " " .. math.floor(cameraTime * 1000) .. " " .. name)
end

local function endCamera(reason)
    if not activeCamera then return end
    obm.camera.clear_override()
    if activeCamera.hud ~= nil then obm.hud.set_osd_visible(activeCamera.hud) end
    cameraEvent(activeCamera.id, reason)
    activeCamera = nil
end

local function setEditorCamera(id, action)
    local data = editorCameras[id]
    if not data then return false end
    if action == "camera_stop" then
        if activeCamera and activeCamera.id == id then endCamera("stop") end
        return true
    end
    endCamera("replaced")
    activeCamera = { id = id, data = data, elapsed = 0, key = 1, skipHeld = obm.input.is_down("Backspace") }
    if data.hideHud then
        activeCamera.hud = obm.hud.osd_visible()
        obm.hud.set_osd_visible(false)
    end
    cameraEvent(id, "start")
    return true
end

local function cameraPose(shot, dt)
    shot.elapsed = shot.elapsed + dt
    local keys = shot.data.keys
    while shot.elapsed >= keys[shot.key].seconds do
        shot.elapsed = shot.elapsed - keys[shot.key].seconds
        if shot.key == #keys then endCamera("end") return end
        shot.key = shot.key + 1
        cameraEvent(shot.id, "key " .. shot.key)
    end
    local a = keys[shot.key]
    local b = keys[shot.key+1] or a
    local t = shot.elapsed / a.seconds
    if a.blend == "cut" then t = 0
    elseif a.blend ~= "linear" then t = t*t*(3-2*t) end
    local x, y, z = a.x+(b.x-a.x)*t, a.y+(b.y-a.y)*t, a.z+(b.z-a.z)*t
    local tilt = math.rad(a.tilt+(b.tilt-a.tilt)*t)
    local pan = math.rad(a.pan+((b.pan-a.pan+180)%360-180)*t)
    local tx, ty, tz = x-math.sin(pan)*math.cos(tilt)*100, y+math.sin(tilt)*100, z+math.cos(pan)*math.cos(tilt)*100
    local track = shot.data.track
    if track ~= "" then
        local actor
        if track == "player" then actor = obm.player.get()
        else
            shot.ref = shot.ref or obm.mission.actor(track)
            if shot.ref then actor = obm.world.actor(shot.ref) end
        end
        if actor then tx, ty, tz = actor.x, actor.y+135, actor.z end
    end
    obm.camera.set_override(x,y,z,tx,ty,tz,1,{move_camera=true, horizontal_fov=a.fov+(b.fov-a.fov)*t})
end

obm.on("scene_loaded", function()
    endCamera("reset")
    pendingCamera, cameraTime = startCamera, 0
end)
obm.on("scene_unload", function() endCamera("unload") end)
obm.on("mission_outcome", function() pendingCamera = "" endCamera("outcome") end)
obm.on("frame", function(dt)
    if dt <= 0 or not obm.player.get() or obm.scene.menu_open() then return end
    cameraTime = cameraTime + dt
    if pendingCamera ~= "" and (not editorContract or editorContract.started) then
        setEditorCamera(pendingCamera,"camera_play")
        pendingCamera = ""
    end
    if not activeCamera then return end
    local pressed = obm.input.is_down("Backspace")
    if activeCamera.data.skippable and pressed and not activeCamera.skipHeld then endCamera("skip") return end
    activeCamera.skipHeld = pressed
    cameraPose(activeCamera, dt)
end)
