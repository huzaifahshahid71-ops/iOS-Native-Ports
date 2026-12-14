-- The test pass's Lua dev mode mod (lua_dev_reload), first version: counts frames and hands the count over when
-- dev mode reloads it ($TTYD_LUA_DEV_SWAP copies broken.lua, then v2.lua, over this file).
local count = 0
ttyd.on_reload(function() return {count = count, from = "v1"} end,
               function(kept) end)
ttyd.on("frame", function() count = count + 1 end)
print("lua-dev: v1 started, dev mode " .. tostring(ttyd.dev_mode()))
