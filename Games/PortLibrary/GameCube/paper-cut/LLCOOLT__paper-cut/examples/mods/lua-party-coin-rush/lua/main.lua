-- Coin rush: an example Lua party mode (docs/LUA_MODDING.md, "Party modes online").
-- Two minutes, each player in their own game (apart: nobody follows the host,
-- and what anyone picks up isn't shared while it runs): every coin picked up
-- counts, spending doesn't take any back. Each game reports its count to the
-- host's, which keeps the score and ends it.

local LENGTH = 120 -- seconds

-- this game's own count (every player's game keeps its own)
local gained, last, lastSeconds = 0, nil, math.huge

local function clock(seconds)
  local s = math.max(0, math.floor(seconds))
  return string.format("%d:%02d", s // 60, s % 60)
end

party.mode{
  id = "coin-rush",
  name = "Coin rush",
  rules = "Two minutes, each in your own game: pick up as many coins as you can. Coins you had before don't "
    .. "count, and spending them takes none back.",
  players = 2,
  apart = true,
  report_every = 30,

  start = function(players)
    local coins = {}
    for _, p in ipairs(players) do
      coins[p] = 0
    end
    return {left = LENGTH, coins = coins}
  end,

  report = function()
    local seconds = party.seconds()
    local coins = player.stats().coins
    if last == nil or seconds < lastSeconds then
      gained, last = 0, coins -- (a new rush: counted from here)
    end
    lastSeconds = seconds
    if coins > last then
      gained = gained + (coins - last)
    end
    last = coins
    return {coins = gained}
  end,

  frame = function(state, reports, seconds)
    for p, r in pairs(reports) do
      if type(r) == "table" and type(r.coins) == "number" then
        state.coins[p] = math.floor(r.coins)
      end
    end
    state.left = math.max(0, LENGTH - math.floor(seconds))
    if seconds >= LENGTH then
      local rows = {}
      for _, p in ipairs(party.players()) do
        rows[#rows + 1] = {player = p, score = state.coins[p] or 0, text = "coins"}
      end
      table.sort(rows, function(a, b)
        return a.score > b.score
      end)
      party.finish(rows)
    end
    return state
  end,

  hud = function(state, me)
    if state.coins == nil then
      return
    end
    local best, bestCoins = nil, -1
    for p, c in pairs(state.coins) do
      if c > bestCoins or (c == bestCoins and best ~= nil and p < best) then
        best, bestCoins = p, c
      end
    end
    hud.rect(8, 8, 260, 54)
    hud.text(16, 12, "Coin rush: " .. clock(state.left or 0) .. " left", 18, 0xFFE070FF)
    local line = "You: " .. (state.coins[me] or 0)
    if best ~= nil and best ~= me then
      line = line .. "   Best: " .. party.name(best) .. " " .. bestCoins
    end
    hud.text(16, 36, line, 14)
  end,
}
