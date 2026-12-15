-- Mission stats: the current rating, Suit Only and the end-of-mission
-- statistics as they stand, in a compact dark panel of two columns at the
-- side of the screen, between the action hints and the health display. The
-- numbers come from obm.rating.live(), the same counters the end-of-mission
-- screen reads; the people still alive are counted from obm.world.actors()
-- twice a second. A statistic above zero is highlighted; People alive is
-- highlighted only when it reaches zero. The mission time sits at the top
-- right: obm.mission.game_time(), the game's own mission clock as the
-- end-of-mission screen shows it, so it stops while the game is paused.

local BLACK = 0x060607
local WHITE = 0xf2eee6
local MUTED = 0x9e9890
local YELLOW = 0xeeca4c

-- Label and field of obm.rating.live(), in the end-of-mission screen's order
-- of weight; "alive" is counted here.
local ROWS = {
  { "Witnesses", "witnesses" },
  { "Bodies found", "bodies_found" },
  { "Caught on camera", "caught_on_tape" },
  { "Covers blown", "cover_blown" },
  { "Frisks failed", "frisk_failed" },
  { "Alarms", "alarms" },
  { "Items left on level", "items_left" },
  { "Enemies killed", "enemies_killed" },
  { "Enemies wounded", "enemies_wounded" },
  { "Policemen killed", "police_killed" },
  { "Policemen wounded", "police_wounded" },
  { "Innocents killed", "innocents_killed" },
  { "Innocents wounded", "innocents_wounded" },
  { "People alive", "alive" },
}

local alive = 0
local counted_at = -1

-- m:ss.cc, or h:mm:ss.cc from an hour.
local function format_time(seconds)
  local hundredths = math.floor(seconds * 100 + 0.5)
  local h = hundredths // 360000
  local m = (hundredths // 6000) % 60
  local s = (hundredths // 100) % 60
  local c = hundredths % 100
  if h > 0 then
    return string.format("%d:%02d:%02d.%02d", h, m, s, c)
  end
  return string.format("%d:%02d.%02d", m, s, c)
end

local function count_alive()
  local now = obm.time.now()
  if counted_at >= 0 and now - counted_at < 0.5 then return alive end
  counted_at = now
  alive = 0
  for _, actor in ipairs(obm.world.actors()) do
    if actor.alive then alive = alive + 1 end
  end
  return alive
end

obm.on("scene_loaded", function()
  counted_at = -1
end)

obm.on("hud_draw", function()
  if not obm.hud.game_hud_shown() then return end
  local live = obm.rating.live()
  if not live then return end
  local hud = obm.hud.size()
  if not hud or hud.h <= 0 then return end
  local hide_zero = obm.config.get("hide_zero", false)

  local entries = {}
  for _, row in ipairs(ROWS) do
    local key = row[2]
    -- Each statistic has its own setting, stat_<field>.
    if obm.config.get("stat_" .. key, true) then
      local value = key == "alive" and count_alive() or (live[key] or 0)
      local highlight = (key == "alive") and value == 0 or (key ~= "alive" and value > 0)
      -- People alive is a count, not a cost: it always shows.
      if not hide_zero or value > 0 or key == "alive" then
        entries[#entries + 1] = { label = row[1], value = value, highlight = highlight }
      end
    end
  end

  local size = hud.h * 0.0168
  local line = size * 1.18
  local pad = hud.h * 0.01
  local title_size = hud.h * 0.024
  local suit_size = hud.h * 0.0135
  local rating = live.rating ~= "N/A" and live.rating or "NO RATING YET"
  local suit = live.suit_lost and "SUIT ONLY LOST" or "SUIT ONLY"

  -- Two columns, each as wide as its longest label plus room for the number.
  local rows = math.ceil(#entries / 2)
  local value_w = obm.hud.text_size(size, "000")
  local gap = size * 0.9
  local label_w = 0
  for _, entry in ipairs(entries) do
    label_w = math.max(label_w, (obm.hud.text_size(size, entry.label)))
  end
  local column_w = label_w + gap + value_w
  local column_gap = size * 1.6
  local title_w, title_h = obm.hud.text_size(title_size, rating)
  local _, suit_h = obm.hud.text_size(suit_size, suit)
  -- The time is measured as zeros so the panel keeps its width as it runs.
  local time = obm.config.get("show_time", true) and format_time(obm.mission.game_time()) or nil
  local time_w = time and obm.hud.text_size(title_size, (time:gsub("%d", "0"))) or 0
  local header_w = title_w + (time and time_w + column_gap or 0)
  local width = math.max(column_w * 2 + column_gap, header_w) + pad * 2
  local height = pad + title_h + suit_h + pad * 0.7 + rows * line + pad * 0.6

  -- Placed with the other mods' boxes, clear of the game's HUD.
  local corner = obm.config.get("position", "Left") == "Right" and "top_right" or "top_left"
  local left, top = obm.hud.place(width, height, corner)

  obm.hud.rect(left, top, width, height, BLACK, 0.7)
  local x = left + pad
  local y = top + pad * 0.7
  obm.hud.text(x, y, title_size, WHITE, 1, rating, true, false)
  if time then
    obm.hud.text(left + width - pad - time_w, y, title_size, WHITE, 1, time, true, false)
  end
  y = y + title_h
  obm.hud.text(x, y, suit_size, live.suit_lost and MUTED or YELLOW, 1, suit, true, false)
  y = y + suit_h + pad * 0.35
  obm.hud.line(x, y, left + width - pad, y, WHITE, 0.15, 1)
  y = y + pad * 0.35

  for i, entry in ipairs(entries) do
    local column = (i - 1) // rows
    local row = (i - 1) % rows
    local cx = x + column * (column_w + column_gap)
    local cy = y + row * line
    local text = tostring(entry.value)
    local w = obm.hud.text_size(size, text)
    local label_colour = entry.highlight and WHITE or MUTED
    local value_colour = entry.highlight and YELLOW or MUTED
    obm.hud.text(cx, cy, size, label_colour, entry.highlight and 1 or 0.85, entry.label, true, false)
    obm.hud.text(cx + column_w - w, cy, size, value_colour, 1, text, true, false)
  end
end)
