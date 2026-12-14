-- Tag: an example Lua party mode (docs/LUA_MODDING.md, "Party modes online").
-- The host's game runs it (frame); every player's game reports where its
-- Mario stands (report) and draws the mode from the host's state (hud).
-- Play it on one map: online co-op keeps everyone in the host's world.

local LENGTH = 180      -- seconds
local REACH = 60        -- how near counts as a touch (the field's units)
local HEIGHT = 80       -- and how far above or below
local SAFE = 2          -- seconds before the new "it" can tag back

-- the host's own counting, never sent: each player's time as it (fractions too), and the last frame's clock
local held = {}
local last = 0

local function clock(seconds)
  local s = math.max(0, math.floor(seconds))
  return string.format("%d:%02d", s // 60, s % 60)
end

party.mode{
  id = "tag",
  name = "Tag",
  rules = "One player is it: touch another player to pass it on. After three minutes, whoever was it the least "
    .. "wins. Play on the same map.",
  players = 2,
  report_every = 10,

  start = function(players)
    held = {}
    last = 0
    local secs = {}
    for _, p in ipairs(players) do
      held[p] = 0
      secs[p] = 0
    end
    return {it = players[math.random(#players)], since = 0, left = LENGTH, secs = secs, tags = 0}
  end,

  report = function()
    local x, y, z = player.pos()
    return {map = map.name(), x = math.floor(x), y = math.floor(y), z = math.floor(z)}
  end,

  frame = function(state, reports, seconds)
    local dt = seconds - last
    last = seconds
    held[state.it] = (held[state.it] or 0) + dt
    -- (whole seconds in the state: it changes about once a second, so it's sent about once a second)
    state.secs[state.it] = math.floor(held[state.it])
    state.left = math.max(0, LENGTH - math.floor(seconds))
    local it = reports[state.it]
    if it and seconds - state.since >= SAFE then
      for _, p in ipairs(party.players()) do
        local r = reports[p]
        if p ~= state.it and r and r.map == it.map then
          local dx, dz = r.x - it.x, r.z - it.z
          if dx * dx + dz * dz <= REACH * REACH and math.abs(r.y - it.y) <= HEIGHT then
            state.it = p
            state.since = seconds
            state.tags = state.tags + 1
            break
          end
        end
      end
    end
    if seconds >= LENGTH then
      local rows = {}
      for _, p in ipairs(party.players()) do
        rows[#rows + 1] = {player = p, score = math.floor(held[p] or 0), text = "seconds as it"}
      end
      table.sort(rows, function(a, b)
        return a.score < b.score
      end)
      party.finish(rows)
    end
    return state
  end,

  hud = function(state, me)
    if state.it == nil then
      return
    end
    local mine = state.it == me
    hud.rect(8, 8, 260, 54)
    hud.text(16, 12, mine and "Tag: you're it!" or ("Tag: " .. party.name(state.it) .. " is it"), 18,
             mine and 0xFF7060FF or 0xFFFFFFFF)
    hud.text(16, 36, clock(state.left) .. " left   you were it " .. ((state.secs or {})[me] or 0) .. " s", 14)
  end,
}
