local root = assert(arg[1], "Pass a trusted mod's scripts folder and the actions to preview")
local library = arg[2] or "port/builtin_mods/contracts/scripts"
package.path = root .. "/?.lua;" .. library .. "/?.lua;" .. package.path
local launcher = assert(loadfile(root .. "/launcher.lua"))
local saves = {}

local function read(key)
  return saves[key]
end

local function write(key, value)
  saves[key] = value
  return true
end

local function delete(key)
  saves[key] = nil
  return true
end

local function keys()
  local list = {}
  for key in pairs(saves) do list[#list + 1] = key end
  table.sort(list)
  return list
end

obm = { storage = { read = read, write = write, delete = delete, keys = keys } }
math.randomseed(tonumber(os.getenv("OBM_PREVIEW_SEED")) or 1)
local page = launcher()
for i = 3, #arg do
  local action = arg[i]
  local found = page.back == action
  for _, row in ipairs(page.rows) do
    if row.action == action and row.enabled ~= false then found = true end
  end
  assert(found, "Unavailable action " .. action)
  page = launcher(action)
end
if page.mission then
  print("Launch " .. page.mission)
  return
end
print(page.title, page.heading or "")
print(page.description or "")
for _, row in ipairs(page.rows) do
  print(row.enabled == false and "-" or row.selected and "*" or " ", row.label, row.value or "", row.detail or "", row.action or "")
end
