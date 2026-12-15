local Schedule = {}

function Schedule.add(list, ref, steps, now)
  if #steps == 0 then return end
  list[ref] = { steps = steps, index = 1, due = now }
end

function Schedule.meet(list, first, second, spot, now, interval)
  for i, ref in ipairs({ first, second }) do
    local x = spot.x + (i == 1 and -65 or 65)
    Schedule.add(list, ref, { { x = x, y = spot.y, z = spot.z, delay = interval } }, now)
  end
end

function Schedule.update(list, now)
  for ref, plan in pairs(list) do
    if now >= plan.due then
      local actor = obm.world.actor(ref)
      if not actor or actor.dead then
        list[ref] = nil
      elseif actor.sedated then
        plan.due = now + 2
      else
        local step = plan.steps[plan.index]
        if step.x then
          plan.ok = obm.ai.go_to(ref, step.x, step.y, step.z, step.run or false)
        elseif step.animation then
          plan.ok = obm.ai.play_anim(ref, step.animation, { upper_body = step.upper_body or false })
        end
        plan.due = now + (step.delay or 10)
        plan.index = plan.index % #plan.steps + 1
      end
    end
  end
end

return Schedule
