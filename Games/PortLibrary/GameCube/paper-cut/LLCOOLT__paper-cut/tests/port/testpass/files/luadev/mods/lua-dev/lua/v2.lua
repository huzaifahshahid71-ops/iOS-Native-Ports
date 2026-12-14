-- The fixed edit (lua_dev_reload): it starts, and gets the count v1 handed over before the broken edit.
local count = 0
local from = "none"
ttyd.on_reload(function() return {count = count, from = "v2"} end,
               function(kept)
                 if kept then
                   count = kept.count
                   from = kept.from
                 end
                 print("lua-dev: v2 got count " .. count .. " from " .. from)
               end)
ttyd.on("frame", function() count = count + 1 end)
print("lua-dev: v2 started")
