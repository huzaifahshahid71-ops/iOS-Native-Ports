-- The test pass's Lua party mode (tests/port/testpass/online_lua_party_*.json): "quick" counts the host's frames
-- that had every player's report, sends the count in its state, and ends after three seconds with a row a player
-- (its score: how many reports came from them). Each step is printed, so the scenario's log checks see it.

local seenState, seenReports = false, {}

party.mode{
  id = "quick",
  name = "Quick test",
  rules = "Three seconds, then results.",
  players = 2,
  report_every = 6,

  start = function(players)
    print("quick: start with " .. #players .. " players")
    seenReports = {}
    return {n = 0}
  end,

  report = function()
    local x, y, z = player.pos()
    return {me = party.me(), map = map.name(), x = math.floor(x)}
  end,

  frame = function(state, reports, seconds)
    local all = true
    for _, p in ipairs(party.players()) do
      if reports[p] == nil then
        all = false
      elseif not seenReports[p] then
        seenReports[p] = true
        print("quick: player " .. p .. "'s report came, from map " .. tostring(reports[p].map))
      end
    end
    if all then
      state.n = state.n + 1
    end
    if seconds >= 3 then
      local rows = {}
      for _, p in ipairs(party.players()) do
        rows[#rows + 1] = {player = p, score = p == party.me() and 1 or 2, text = "test"}
      end
      print("quick: finish after " .. state.n .. " frames with every report")
      party.finish(rows)
    end
    return state
  end,

  hud = function(state, me)
    if not seenState and not party.host() and (state.n or 0) > 0 then
      seenState = true
      print("quick: this guest drew the host's state (player " .. me .. ")")
    end
  end,
}
