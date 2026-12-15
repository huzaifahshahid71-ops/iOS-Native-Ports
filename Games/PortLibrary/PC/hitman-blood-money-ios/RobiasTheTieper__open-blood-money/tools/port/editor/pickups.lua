local placedPickups = {}
local spawnPickups = true
local pickupElapsed = 0
local nextInventoryCheck = 0

obm.on("scene_loaded", function()
    placedPickups = {}
    spawnPickups = true
    pickupElapsed, nextInventoryCheck = 0, 0
end)

obm.on("scene_unload", function()
    placedPickups = {}
    spawnPickups = false
end)

obm.on("frame", function(dt)
    if dt <= 0 or (editorContract and not editorContract.started) or obm.scene.menu_open() then return end
    if not obm.player.get() then return end
    pickupElapsed = pickupElapsed + dt
    if spawnPickups then
        spawnPickups = false
        for _, item in ipairs(pickups) do
            local ref = obm.world.spawn_item(item.template, item.x, item.y, item.z, item.yaw)
            if ref then
                placedPickups[ref] = item.id
                obm.log("editor_event placed " .. item.id .. " " .. math.floor(pickupElapsed*1000))
            else
                obm.warn("Could not place " .. item.template .. " for " .. item.id)
            end
        end
    end
    if next(placedPickups) and pickupElapsed >= nextInventoryCheck then
        nextInventoryCheck = pickupElapsed + 0.2
        for _, item in ipairs(obm.player.inventory()) do
            local id = placedPickups[item.ref]
            if id then
                obm.log("editor_event pickup " .. id .. " " .. math.floor(pickupElapsed*1000))
                placedPickups[item.ref] = nil
            end
        end
    end
end)
