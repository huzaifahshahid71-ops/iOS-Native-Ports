local Levels = require("levels")
local Rng = require("rng")

local Run = {}

Run.bonuses = {
  no_witnesses = { name = "No witnesses", pay = 5000 },
  no_alarms = { name = "No alarms", pay = 5000 },
  no_bodies = { name = "Bodies stay hidden", pay = 6500 },
  suit_only = { name = "Suit only", pay = 8000 },
  time_limit = { name = "Under 6 minutes", pay = 8000 },
  silent_assassin = { name = "Silent Assassin", pay = 10000 }
}

Run.shop = {
  lockpick = { name = "Improved lockpick", price = 10000, templates = {}, help = "Halves the time spent picking locks while packed." },
  slot = { name = "Second equipment slot", price = 15000 },
  insurance = { name = "Gear insurance", price = 7500, help = "Protect packed gear on the next job, even if you fail." },
  intel = { name = "Leader intel", price = 5000 },
  sedative = { name = "Sedative", price = 4500, templates = { "CC_Syringe_Anastetic_01" } },
  poison = { name = "Poison", price = 6000, templates = { "CC_Syringe_Poison_01" } },
  pistol = { name = "Pistol", price = 8500, templates = { "Custom_Pistol", "Gun_HKusp_01" } },
  melee = { name = "Kitchen knife", price = 3000, templates = { "CC_Knife_Kitchen_01" } }
}

local syndicates = {
  { name = "The Board", style = "Discretion", bonuses = { "suit_only", "no_witnesses", "silent_assassin" } },
  { name = "The Exchange", style = "Speed", bonuses = { "time_limit", "no_alarms" } },
  { name = "The Union", style = "Leave no trace", bonuses = { "no_bodies", "no_witnesses", "no_alarms" } }
}

local incidents = {
  { name = "Rush job", pay = 3000, help = "Extra pay for this assignment." },
  { name = "Courier", pay = 4000, help = "Collect the courier's envelope and extract." },
  { name = "Agency rebate", pay = 2500, help = "Cash towards supplies after extraction." }
}

function Run.incident(job)
  return incidents[job.incident]
end

function Run.key()
  local slot = obm.storage.read("slot")
  return slot == 2 and "run2" or slot == 3 and "run3" or "run"
end

local function offers(run)
  local rng = Rng.stream(run.seed, "board" .. run.stage)
  local maps = {}
  for id in pairs(Levels) do
    if not run.used[id] then maps[#maps + 1] = id end
  end
  table.sort(maps)
  rng:shuffle(maps)
  local types = { 1, 2, 3 }
  rng:shuffle(types)
  run.offers = {}
  for i = 1, 2 do
    local group = syndicates[types[i]]
    local board = { name = group.name, style = group.style, jobs = {} }
    local bonuses = {}
    for j, id in ipairs(group.bonuses) do bonuses[j] = id end
    rng:shuffle(bonuses)
    local alert = run.stage == 2 and rng:int(1, 4)
    for j = 1, run.stage + 2 do
      local count = rng:int(1, 2) + run.stage - 1
      local roll = Rng.stream(run.seed, "incident" .. maps[#maps]):int(1, 6)
      board.jobs[j] = {
        incident = roll <= #incidents and roll or nil,
        level = table.remove(maps), seed = rng:int(1, 0xffffff), targets = count,
        base = 5000 + count * 5000, bonus = bonuses[1 + (j - 1) % #bonuses], alerted = j == alert
      }
    end
    run.offers[i] = board
  end
end

function Run.new(seed, history)
  local run = {
    seed = seed, stage = 1, cash = 0, earned = 0, bonuses = 0, cleared = 0,
    used = {}, gear = {}, packed = {}, history = history or {}
  }
  offers(run)
  return run
end

function Run.stock(run)
  local pool = { "pistol", "melee", "sedative", "poison" }
  local rng = Rng.stream(run.seed, "shop" .. run.stage .. #run.board.jobs)
  rng:shuffle(pool)
  local stock = { "lockpick", "slot", pool[1], pool[2], "insurance" }
  if #run.board.jobs == 1 then stock[#stock + 1] = "intel" end
  return stock
end

function Run.buy(run, id)
  local item = Run.shop[id]
  if not item or run.gear[id] or run.cash < item.price then return false end
  for _, key in ipairs(Run.stock(run)) do
    if id == key then
      run.cash = run.cash - item.price
      run.gear[id] = true
      return true
    end
  end
  return false
end

function Run.pack(run, id)
  if not run.gear[id] or not Run.shop[id].templates then return false end
  for i, key in ipairs(run.packed) do
    if key == id then
      table.remove(run.packed, i)
      return true
    end
  end
  if #run.packed >= (run.gear.slot and 2 or 1) then return false end
  run.packed[#run.packed + 1] = id
  return true
end

function Run.deploy(run, index)
  if run.active or not run.board or not run.board.jobs[index] then return false end
  run.active = index
  return true
end

function Run.finish(run, result)
  if not run.active then return end
  local job = table.remove(run.board.jobs, run.active)
  run.active = nil
  run.used[job.level] = true
  local report = { level = job.level, reason = result.reason, lost = {}, bonus = 0, penalty = 0, refund = 0 }
  run.report = report
  run.items = run.items or {}
  local insured = run.gear.insurance
  run.gear.insurance = nil
  for _, id in ipairs(run.packed) do
    if result.items and result.items[id] then
      run.items[id] = result.items[id]
    elseif not insured and not (result.kept and result.kept[id]) then
      run.items[id] = nil
      run.gear[id] = nil
      report.lost[#report.lost + 1] = Run.shop[id].name
    end
  end
  run.packed = {}
  if job.showdown and run.gear.intel then
    if result.refund then report.refund = Run.shop.intel.price end
    run.gear.intel = nil
  end
  if result.reason then
    report.pay = -math.floor(run.cash / 2)
    run.over = job.alerted or job.showdown
    for _, remaining in ipairs(run.board.jobs) do remaining.alerted = true end
  else
    if job.bonus and result.bonus then
      report.bonus = Run.bonuses[job.bonus].pay
      run.bonuses = run.bonuses + 1
    end
    local incident = Run.incident(job)
    if incident and (job.incident ~= 2 or result.courier) then report.extra = incident.pay end
    if job.prestige and result.prestige then report.prestige = 12000 end
    report.penalty = (result.decoys or 0) * 10000
    report.pay = math.max(0, job.base + report.bonus + (report.extra or 0) + (report.prestige or 0) - report.penalty)
    run.cleared = run.cleared + 1
    run.earned = run.earned + report.pay
    if job.showdown then
      if run.stage == 2 then
        run.over, run.won = true, true
      else
        run.stage, run.board = 2, nil
        offers(run)
      end
    end
  end
  run.cash = run.cash + report.pay + report.refund
  if run.over then
    table.insert(run.history, 1, { won = run.won or false, earned = run.earned, cleared = run.cleared, bonuses = run.bonuses })
    run.history[11] = nil
  elseif run.board and #run.board.jobs == 1 then
    local last = run.board.jobs[1]
    last.incident = nil
    last.showdown, last.base, last.bonus, last.targets = true, 25000, nil, 1
  end
end

return Run
