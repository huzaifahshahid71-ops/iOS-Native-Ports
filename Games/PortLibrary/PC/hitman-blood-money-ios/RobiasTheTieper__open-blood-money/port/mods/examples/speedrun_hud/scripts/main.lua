-- Speedrun timer.
--
-- Times each mission from the moment it loads, records the time of the first
-- target kill and of the last, and keeps the best "all targets" time per
-- scene in obm.storage. F2 resets the timer. The rating checklist reads
-- obm.rating.live() every frame.

local state = {
  scene = "",
  active = false,
  timer = 0.0,
  total_targets = 0,
  killed_targets = 0,
  first_kill_time = nil,
  all_targets_time = nil,
  pb = nil,
  pbs = {},
}

local function fmt_time(sec)
  if not sec or sec < 0 then return "--:--.--" end
  local mins = math.floor(sec / 60)
  local rem = sec - mins * 60
  return string.format("%02d:%05.2f", mins, rem)
end

local function fmt_delta(cur, pb)
  if not cur or not pb then return "" end
  local d = cur - pb
  if d >= 0 then
    return string.format("+%.2f", d)
  else
    return string.format("%.2f", d)
  end
end

local function load_pbs()
  local saved = obm.storage.read("pbs")
  if type(saved) == "table" then
    state.pbs = saved
  end
end

local function save_pbs()
  obm.storage.write("pbs", state.pbs)
end

-- The living targets; actor_killed counts kills of the same role.
local function count_targets()
  local n = 0
  for _, a in ipairs(obm.world.actors()) do
    if a.role == "target" and a.alive then n = n + 1 end
  end
  return n
end

obm.on("init", function()
  load_pbs()
  obm.log("speedrun timer ready (F2 resets the timer)")
end)

obm.on("scene_loaded", function(scene_name)
  state.scene = scene_name or ""
  state.active = obm.scene.is_gameplay()
  state.timer = 0.0
  state.first_kill_time = nil
  state.all_targets_time = nil
  state.killed_targets = 0
  state.total_targets = 0
  state.pb = state.pbs[state.scene]
  if not state.active then return end
  state.total_targets = count_targets()
end)

obm.on("frame", function(dt)
  if not state.active then return end
  state.timer = state.timer + (dt or 0.0)
  if state.total_targets == 0 and state.timer >= 0.25 then
    state.total_targets = count_targets()
  end
  if obm.input.just_pressed("F2") then
    state.timer = 0.0
    state.first_kill_time = nil
    state.all_targets_time = nil
    obm.mission.show_info("SPEEDRUN TIMER RESET", false)
  end
end)

obm.on("actor_killed", function(actor)
  if not state.active or type(actor) ~= "table" then return end
  if actor.role == "target" then
    state.killed_targets = state.killed_targets + 1
    if not state.first_kill_time then
      state.first_kill_time = state.timer
    end
    if state.total_targets > 0 and state.killed_targets >= state.total_targets and not state.all_targets_time then
      state.all_targets_time = state.timer
      if not state.pb or state.all_targets_time < state.pb then
        state.pb = state.all_targets_time
        state.pbs[state.scene] = state.pb
        save_pbs()
      end
    end
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end

  local show_splits = obm.config.get("show_splits", true)
  local show_sa = obm.config.get("show_sa_checklist", true)
  local corner = obm.config.get("corner", "top_right")

  local pad = sz.h * 0.016
  local w = sz.w * 0.22
  local x = (corner == "top_left") and (sz.w * 0.025) or (sz.w - w - sz.w * 0.025)
  local y = sz.h * 0.035

  local rating = obm.rating.live()
  local line_h = sz.h * 0.024
  local h = sz.h * 0.095
  if show_splits then h = h + line_h * 2.4 end
  if show_sa then h = h + line_h * 2.2 end

  obm.hud.band(x, y, w, h, 0.90)
  local ty = y + pad * 0.65

  -- Header + big clock
  obm.hud.text(x + pad, ty, sz.h * 0.018, 0xc81822, 1.0, "SPEEDRUN  -  " .. string.upper(state.scene), true)
  ty = ty + sz.h * 0.023
  local clock_str = fmt_time(state.timer)
  local clock_col = (state.pb and state.timer > state.pb) and 0xf09a28 or 0x40c878
  obm.hud.text(x + pad, ty, sz.h * 0.040, clock_col, 1.0, clock_str, true)
  if state.pb then
    local dstr = fmt_delta(state.timer, state.pb)
    local dcol = (state.timer <= state.pb) and 0x40c878 or 0xf04040
    obm.hud.text(x + w - pad - sz.w * 0.065, ty + sz.h * 0.014, sz.h * 0.020, dcol, 0.95, dstr, true)
  end
  ty = ty + sz.h * 0.044

  if show_splits then
    obm.hud.line(x + pad, ty, x + w - pad, ty, 0xffffff, 0.16, 1.0)
    ty = ty + sz.h * 0.008
    local s1 = state.first_kill_time and fmt_time(state.first_kill_time) or "--:--.--"
    local s2 = state.all_targets_time and fmt_time(state.all_targets_time) or
               string.format("%d/%d", state.killed_targets, state.total_targets)
    obm.hud.text(x + pad, ty, sz.h * 0.018, 0x9e9890, 0.95, "FIRST TARGET", true)
    obm.hud.text(x + w - pad - sz.w * 0.068, ty, sz.h * 0.018, 0xf2eee6, 0.95, s1, true)
    ty = ty + line_h
    obm.hud.text(x + pad, ty, sz.h * 0.018, 0x9e9890, 0.95, "ALL TARGETS", true)
    obm.hud.text(x + w - pad - sz.w * 0.068, ty, sz.h * 0.018, 0xeeca4c, 0.95, s2, true)
    ty = ty + line_h * 1.05
  end

  if show_sa and rating then
    obm.hud.line(x + pad, ty, x + w - pad, ty, 0xffffff, 0.16, 1.0)
    ty = ty + sz.h * 0.008
    local sa_ok = rating.silent_assassin
    local so_ok = not rating.suit_lost
    obm.hud.circle(x + pad + sz.h * 0.007, ty + sz.h * 0.009, sz.h * 0.006, sa_ok and 0x40c878 or 0xf04040, 1.0, true)
    obm.hud.text(x + pad + sz.h * 0.020, ty, sz.h * 0.018, sa_ok and 0x40c878 or 0xf04040, 1.0,
                 sa_ok and "SILENT ASSASSIN" or (rating.rating or "COMPROMISED"), true)
    ty = ty + line_h
    local badge = so_ok and "SUIT ONLY: INTACT" or "SUIT ONLY: LOST"
    obm.hud.text(x + pad, ty, sz.h * 0.017, so_ok and 0xeeca4c or 0x9e9890, 0.95, badge, true)
  end
end)
