local Run = require("run")
local Levels = require("levels")
local action = ... or "open"
local Equipment = require("equipment")
local slot = tonumber(action:match("^slot:([123])$"))
if slot then
  assert(obm.storage.write("slot", slot))
  action = "open"
end
local save_key = Run.key()
local run, status = obm.storage.read(save_key)
local page = { title = "Freelancer", rows = {} }

local function money(n)
  local digits = tostring(math.floor(math.abs(n))):reverse():gsub("(%d%d%d)", "%1,"):reverse():gsub("^,", "")
  return (n < 0 and "-$" or "$") .. digits
end

local function row(label, value, id, help, enabled)
  local entry = { label = label, value = value, action = id, help = help, enabled = enabled }
  page.rows[#page.rows + 1] = entry
  return entry
end

local function save()
  assert(obm.storage.write(save_key, run), "Could not save this run")
end

local function jobs(board, selectable)
  for i, job in ipairs(board.jobs) do
    local level = Levels[job.level]
    local bonus = Run.bonuses[job.bonus]
    local label = (job.alerted and "! " or "") .. level.title
    local count = job.showdown and "Showdown" or job.targets .. (job.targets == 1 and " target" or " targets")
    local help = job.alerted and "Alerted. One exit, no HUD markers. Failure ends the run."
      or job.showdown and "Identify the leader. Failure ends the run." or "Review the contract before deploying."
    local card = row(label, count .. "    " .. money(job.base), selectable and "job:" .. i or nil, help)
    if selectable then
      local exits = job.alerted and "1 exit" or #level.exits .. (#level.exits == 1 and " exit" or " exits")
      card.image, card.detail = job.level, exits
      if bonus then card.value = card.value .. "    " .. bonus.name .. " +" .. money(bonus.pay) end
    end
  end
end

local function kit()
  local names = {}
  for _, id in ipairs(run.packed) do names[#names + 1] = Run.shop[id].name end
  return #names > 0 and table.concat(names, ", ") or "Empty"
end

if action == "slots" or status == "invalid" and action ~= "reset" then
  page.heading = "CAMPAIGN SLOTS"
  page.description = "Each slot has its own money, loadout and history."
  if status ~= "invalid" then page.back = "open" end
  for i, key in ipairs({ "run", "run2", "run3" }) do
    local data, problem = obm.storage.read(key)
    local label = data and (data.won and "Victory" or data.over and "Run ended" or data.cleared .. "/7   " .. money(data.cash))
      or problem == "invalid" and "Unreadable" or "Start fresh"
    row("Slot " .. i .. (key == save_key and "   /   Current" or ""), label, "slot:" .. i)
  end
  if status == "invalid" then
    page.description = "Both saves for this slot are unreadable. Select another slot or reset this one."
    row("Reset current slot", nil, "reset").confirm = "Discard unreadable campaign?"
  end
  return page
end

if not run or action == "new" or action == "reset" then
  run = Run.new(math.random(1, 0x7fffffff), run and run.history)
  save()
end

local cmd, key = action:match("^(%a+):(.+)$")
local index = tonumber(key)
if action == "continue" then
  run.report = nil
  save()
elseif cmd == "choose" and run.offers then
  run.board = assert(run.offers[index])
  run.offers = nil
  save()
elseif cmd == "buy" then
  if Run.buy(run, key) then save() end
  action = "shop"
elseif cmd == "pack" then
  if Run.pack(run, key) then save() end
  action = "shop"
elseif cmd == "prestige" then
  local job = run.board.jobs[index]
  job.prestige = not job.prestige
  save()
  cmd = "job"
elseif cmd == "deploy" and Run.deploy(run, index) then
  save()
  return { mission = run.board.jobs[index].level, quick_loadout = false, notoriety = 0 }
elseif action == "resume" and run.active then
  return { mission = run.board.jobs[run.active].level, quick_loadout = false, notoriety = 0 }
elseif action == "forfeit" and run.active then
  Run.finish(run, { reason = "Abandoned" })
  save()
end

page.progress = run.cleared / 7
if action == "history" then
  page.heading, page.back = "RUN HISTORY", "open"
  page.description = "The last ten runs, newest first. Earnings include bonuses."
  row("Return", nil, "open")
  for i, h in ipairs(run.history) do
    row(i .. (h.won and "   Won" or "   Failed") .. "    " .. h.cleared .. "/7 cleared", money(h.earned))
  end
elseif run.report then
  local report = run.report
  page.heading = run.won and "VICTORY" or run.over and "RUN ENDED" or report.reason and "JOB FAILED" or "EXTRACTED"
  page.description = Levels[report.level].title .. "\n\n" .. (report.reason or "Contract complete.")
  if run.over then
    page.description = page.description .. "\n\nYour next run starts with empty pockets."
  elseif report.reason then
    page.description = page.description .. "\n\nThe remaining locations are alerted. Another failure ends the run."
  end
  row("Contract total", money(report.pay))
  if report.bonus > 0 then row("Included bonus", money(report.bonus)) end
  if report.extra then row("Incident payout", money(report.extra)) end
  if report.prestige then row("Prestige", money(report.prestige)) end
  if report.penalty > 0 then row("Wrong suspects", money(-report.penalty)) end
  if report.refund > 0 then row("Intel refund", money(report.refund)) end
  if #report.lost > 0 then row("Gear lost", table.concat(report.lost, ", ")) end
  row("Balance", money(run.cash))
  row("Run earnings", money(run.earned))
  row("Locations cleared", run.cleared .. " / 7")
  row("Bonuses earned", tostring(run.bonuses))
  if run.over then
    row("New run", nil, "new")
    row("Run history", nil, "history")
  else
    row("Continue", nil, "continue")
  end
elseif run.active then
  local job = run.board.jobs[run.active]
  page.heading = "IN PROGRESS"
  page.description = Levels[job.level].title .. "\n\nRestart this job with the same targets and equipment. Abandoning counts as a failure."
  row("Loadout", kit())
  row("Resume contract", nil, "resume")
  local abandon = row("Abandon contract", nil, "forfeit")
  abandon.confirm = (job.showdown or job.alerted) and "End this run?" or "Forfeit half your cash?"
elseif run.offers then
  page.heading = "SYNDICATE " .. run.stage .. " / 2"
  page.description = "Pick a syndicate, then tackle its locations in any order. The last becomes the showdown.\n\nCash and gear carry over to the next syndicate. An exclamation mark indicates an alerted location."
  for i, board in ipairs(run.offers) do
    row(board.name, board.style, "choose:" .. i, "Commit to this route. You can shop and choose the first job next.")
    jobs(board, false)
  end
  if #run.history > 0 then row("Run history", nil, "history") end
elseif action == "shop" then
  page.id = "store"
  page.back, page.heading = "open", money(run.cash)
  page.description = "Buy equipment, then select it below to pack it. Carried gear is at risk. Stock rotates after each job. Intel and extra capacity apply automatically."
  local tab = row("Contracts", nil, "open")
  tab.tab, tab.columns = true, 2
  tab = row("Agency store", nil, "shop")
  tab.tab, tab.columns, tab.selected, tab.focus = true, 2, true, true
  for _, id in ipairs(Run.stock(run)) do
    local item = Run.shop[id]
    local card = row(item.name, run.gear[id] and "Owned" or money(item.price), "buy:" .. id,
      id == "intel" and "One update on the leader's area during the showdown." or item.help or "Buy for this run.",
      not run.gear[id] and run.cash >= item.price)
    card.columns = 2
    if item.templates and #item.templates > 0 then
      card.model = item.templates[1]
      local maps = {}
      for _, job in ipairs(run.board.jobs) do
        if Equipment.resolve(job.level, item.templates) then maps[#maps + 1] = Levels[job.level].title end
      end
      if #maps < #run.board.jobs then
        card.help = #maps > 0 and "Available on " .. table.concat(maps, ", ") or "Unavailable on this board."
        if #maps == 0 then card.enabled = false end
      end
    end
  end
  local slots = run.gear.slot and 2 or 1
  row("Loadout   " .. #run.packed .. " / " .. slots)
  for _, id in ipairs({ "lockpick", "pistol", "melee", "sedative", "poison" }) do
    if run.gear[id] then
      local packed = run.packed[1] == id or run.packed[2] == id
      local label = packed and "Packed" or "Reserve"
      local item = run.items and run.items[id]
      if item and item.remaining and (id == "poison" or id == "sedative") then
        label = label .. "   " .. item.remaining .. "/2 uses"
      end
      local card = row(Run.shop[id].name, label, "pack:" .. id,
        "Select to pack or unpack.", packed or #run.packed < slots)
      card.columns, card.selected = 2, packed
      card.model = Run.shop[id].templates[1]
    end
  end
elseif cmd == "job" then
  local job = run.board.jobs[index]
  local level = Levels[job.level]
  page.id = "job" .. index
  page.back, page.heading = "open", job.showdown and "SHOWDOWN" or "BRIEFING"
  page.description = job.showdown and "Match the photo to one of three suspects. Each wrong suspect costs $10,000." or "Eliminate the targets and leave. Missing the bonus only costs the extra pay."
  if job.alerted then page.description = page.description .. "\n\nAlerted. One exit and no HUD markers." end
  if job.alerted or job.showdown then page.description = page.description .. "\n\nFailure ends your run." end
  row(level.title, money(job.base))
  if job.bonus then
    local bonus = Run.bonuses[job.bonus]
    row(bonus.name, "+" .. money(bonus.pay))
  end
  local incident = Run.incident(job)
  if incident then
    row(incident.name, "+" .. money(incident.pay))
    page.description = page.description .. "\n\n" .. incident.help
  end
  row("Loadout", kit())
  if run.gear.insurance then row("Gear insurance", "Covered") end
  for _, id in ipairs(run.packed) do
    local item = Run.shop[id]
    local templates = run.items and run.items[id] and { run.items[id].template } or item.templates
    if #templates > 0 and not Equipment.resolve(job.level, templates) then
      row(item.name, "Unavailable, kept in reserve")
    end
  end
  if run.gear.intel then row("Intel", "Available") end
  row("Deploy", nil, "deploy:" .. index, "Commit your loadout and start this job.")
  row("Prestige / Under 4 minutes", job.prestige and "On    +$12,000" or "Off", "prestige:" .. index,
    "Extract within four minutes for an extra $12,000.")
  row("Shop and loadout", money(run.cash), "shop")
  row("Back to contracts", nil, "open")
else
  page.heading = money(run.cash)
  page.description = run.board.name .. "   /   " .. run.stage .. " of 2\n\nLoadout\n" .. kit() .. "\n\nLeave your preferred showdown map until last. Alerted locations (!) have one exit. Failing there or in a showdown ends the run."
  local tab = row("Contracts", nil, "open")
  tab.tab, tab.columns, tab.selected = true, 2, true
  tab = row("Shop and loadout", nil, "shop", "Buy and pack equipment for the next job.")
  tab.tab, tab.columns = true, 2
  jobs(run.board, true)
end

if not page.back then row("Campaign slots", save_key == "run" and "1" or save_key:sub(-1), "slots") end
if status == "recovered" then page.description = "Recovered from backup.\n\n" .. page.description end
return page
