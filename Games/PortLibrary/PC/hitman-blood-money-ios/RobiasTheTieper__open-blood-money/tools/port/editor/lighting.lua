local lightStates = {}

local function setEditorLight(id, operation)
    local lamp = editorLights[id]
    if not lamp then return false end
    local enabled = operation == "light_on" or operation == "light_toggle" and not lightStates[id]
    local key = lamp.key
    if not enabled then
        obm.lights.remove(key)
        lightStates[id] = false
        return true
    end
    local c, d = lamp.color, lamp.direction
    local ok
    if lamp.spot then
        ok = obm.lights.add_spot(key, lamp.x, lamp.y, lamp.z, d[1], d[2], d[3], c[1], c[2], c[3], lamp.range, lamp.cone, lamp.intensity, true)
    else
        ok = obm.lights.add_point(key, lamp.x, lamp.y, lamp.z, c[1], c[2], c[3], lamp.range, lamp.intensity, true)
    end
    if ok then lightStates[id] = true end
    return ok
end

local function resetEditorLights()
    for id, lamp in pairs(editorLights) do
        setEditorLight(id, lamp.on and "light_on" or "light_off")
    end
end

resetEditorLights()
obm.on("scene_loaded", resetEditorLights)
