local root = "port/builtin_mods/freelancer/scripts/"
package.path = root .. "?.lua;port/builtin_mods/contracts/scripts/?.lua;" .. package.path

local Run = require("run")
local Levels = require("levels")
local launcher = assert(loadfile(root .. "launcher.lua"))
local saved

local function read(key)
  if key == "slot" then return nil end
  assert(key == "run")
  return saved
end

local function write(key, run)
  assert(key == "run")
  saved = run
  return true
end

obm = { storage = { read = read, write = write } }

local function select_board(seed)
  saved = Run.new(seed)
  local first = saved.offers[1]
  assert(launcher().rows[1].label == first.name)
  launcher("choose:1")
  assert(saved.board == first and not saved.offers)
end

for seed = 1, 150 do
  select_board(seed)
  local seen = {}
  local earnings = 0
  for stage = 1, 2 do
    if stage == 2 then
      local offered = {}
      for _, board in ipairs(saved.offers) do
        local alerts = 0
        for _, job in ipairs(board.jobs) do
          assert(not seen[job.level] and not offered[job.level])
          offered[job.level] = true
          if job.alerted then alerts = alerts + 1 end
        end
        assert(alerts == 1)
      end
      launcher("choose:2")
    end
    for remaining = stage + 2, 1, -1 do
      local i = seed % remaining + 1
      local job = saved.board.jobs[i]
      local event = Run.incident(job)
      if event and job.incident ~= 2 then earnings = earnings + event.pay end
      assert(Levels[job.level] and not seen[job.level])
      seen[job.level] = true
      assert(launcher("job:" .. i).back == "open")
      assert(launcher("deploy:" .. i).mission == job.level)
      assert(launcher("resume").mission == job.level)
      assert(not Run.deploy(saved, 1))
      if remaining == 1 then
        assert(job.showdown and job.base == 25000 and not job.bonus)
        earnings = earnings + 25000
      else
        assert(not job.showdown and Run.bonuses[job.bonus])
        earnings = earnings + job.base + Run.bonuses[job.bonus].pay
      end
      Run.finish(saved, { bonus = true })
      Run.finish(saved, { bonus = true })
      assert(saved.cash == earnings and not saved.active)
      if not saved.over then launcher("continue") end
    end
  end
  assert(saved.won and saved.over and saved.cleared == 7 and saved.bonuses == 5)
  assert(launcher().heading == "VICTORY")
  launcher("new")
  assert(saved.cash == 0 and not next(saved.gear) and saved.history[1].earned == earnings)
end

select_board(19)
local stock = Run.stock(saved)
assert(not Run.buy(saved, "lockpick"))
saved.cash = 60000
assert(Run.buy(saved, "lockpick") and not Run.buy(saved, "lockpick"))
assert(saved.cash == 50000 and not Run.buy(saved, "intel"))
assert(Run.buy(saved, stock[3]) and Run.buy(saved, stock[4]))
assert(Run.pack(saved, "lockpick") and not Run.pack(saved, stock[3]))
assert(Run.buy(saved, "slot") and Run.pack(saved, stock[3]))
assert(not Run.pack(saved, stock[4]) and not Run.pack(saved, "slot"))
assert(table.concat(Run.stock(saved)) == table.concat(stock))
local balance = saved.cash
launcher("deploy:2")
launcher("abandon")
assert(saved.active == 2)
launcher("forfeit")
assert(saved.cash == balance / 2 and not saved.over)
assert(not saved.gear.lockpick and not saved.gear[stock[3]] and saved.gear[stock[4]] and saved.gear.slot)
assert(saved.board.jobs[1].alerted and saved.board.jobs[2].alerted)
launcher("continue")
launcher("deploy:1")
Run.finish(saved, { reason = "Agent 47 died" })
assert(saved.over and not saved.won and #saved.history == 1)

select_board(28)
for i = 1, 2 do
  local base = saved.board.jobs[1].base
  local incident = Run.incident(saved.board.jobs[1])
  if incident and saved.board.jobs[1].incident ~= 2 then base = base + incident.pay end
  local cash = saved.cash
  launcher("deploy:1")
  Run.finish(saved, {})
  assert(saved.cash == cash + base and saved.bonuses == 0)
  launcher("continue")
end
local balance_before_intel = saved.cash
launcher("buy:intel")
assert(saved.cash == balance_before_intel - 5000)
launcher("deploy:1")
Run.finish(saved, { refund = true })
assert(saved.cash == balance_before_intel + 25000 and not saved.gear.intel)
launcher("continue")
launcher("choose:1")
for i = 1, 3 do
  launcher("deploy:1")
  Run.finish(saved, {})
  launcher("continue")
end
launcher("deploy:1")
Run.finish(saved, { decoys = 2 })
assert(saved.won and saved.report.pay == 5000)


local Equipment = require("equipment")
local Schedule = require("schedule")
local Catalogue = require("catalogue")
local uses
local function grant(name, remaining)
  if name == "refused" then return nil, "refused" end
  uses = remaining
  return 947
end
obm.player = { grant_item = grant }
local item = { template = "CC_Syringe_Poison_01", class = "poison", type = 52, remaining = 1, ref = 31, capacity = 2 }
local portable = Equipment.export(item)
assert(not portable.ref)
local ref, issue = Equipment.import(portable, {})
assert(not ref and issue == "unavailable")
ref, issue = Equipment.import(portable, { [item.template] = { type = 1 } })
assert(not ref and issue == "incompatible")
assert(Equipment.import(portable, { [item.template] = item }) == 947 and uses == 1)
assert(Equipment.deliver({ "refused", item.template }, { refused = true, [item.template] = item }) == 947)
assert(Equipment.summary({ item, item })[item.template].quantity == 2)
assert(Equipment.summary({ item })[item.template].condition == 0.5)
assert(Equipment.available("M05", "CC_Knife_Kitchen_01"))
assert(not Equipment.available("M03", "CC_Knife_Kitchen_01"))
for level in pairs(Levels) do
  assert(Equipment.resolve(level, Run.shop.poison.templates))
  assert(Equipment.resolve(level, Run.shop.sedative.templates))
end
for _, maps in pairs(Catalogue) do
  for level in maps:gmatch("%S+") do assert(Levels[level]) end
end

select_board(15)
saved.cash = 60000
assert(launcher("shop").id == "store")
assert(launcher("buy:insurance").id == "store" and saved.gear.insurance)
launcher("buy:lockpick")
launcher("pack:lockpick")
launcher("deploy:1")
assert(launcher().rows[3].confirm)
launcher("forfeit")
assert(saved.gear.lockpick and not saved.gear.insurance)
launcher("continue")
local next_job = saved.board.jobs[1]
next_job.incident = 2
launcher("prestige:1")
assert(next_job.prestige)
launcher("deploy:1")
Run.finish(saved, { courier = true, prestige = true })
assert(saved.report.pay == next_job.base + 16000 and saved.report.extra == 4000)

local slots = { run = saved }
local function read_slot(key)
  if key == "run3" then return nil, "invalid" end
  return slots[key]
end
local function write_slot(key, value)
  slots[key] = value
  return true
end
obm.storage = { read = read_slot, write = write_slot }
assert(launcher("slots").heading == "CAMPAIGN SLOTS")
launcher("slot:2")
assert(slots.run2 ~= slots.run and slots.run2.cash == 0 and Run.key() == "run2")
assert(launcher("slot:3").rows[4].confirm and not slots.run3)
launcher("slot:1")
assert(Run.key() == "run" and slots.run == saved)

local moves = {}
local function actor(ref)
  return { dead = ref == 3 }
end
local function move(ref, x, y, z)
  moves[#moves + 1] = { ref = ref, x = x, y = y, z = z }
  return true
end
obm.ai = { go_to = move }
obm.world = { actor = actor }
local plans = {}
Schedule.meet(plans, 1, 2, { x = 0, y = 12, z = 20 }, 5, 15)
Schedule.add(plans, 3, { { x = 11 } }, 2)
Schedule.update(plans, 4)
assert(not plans[3] and #moves == 0)
Schedule.update(plans, 5)
Schedule.update(plans, 19)
assert(#moves == 2 and moves[1].x ~= moves[2].x)
Schedule.update(plans, 20)
assert(#moves == 4)
print("Freelancer tests passed")
