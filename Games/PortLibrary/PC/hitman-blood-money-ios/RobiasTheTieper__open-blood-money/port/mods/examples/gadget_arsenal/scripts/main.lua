-- Weapon tuning and two gadgets.
--
-- On each mission, scales the damage and impact of every weapon template in
-- the scene (obm.weapons) and optionally tightens spread. 9 sets off a
-- concussion blast 1.8 m in front of 47 (obm.world.explode, 3 per mission);
-- 0 sends everyone within 9 m to investigate 47's position
-- (obm.world.distract, 5 per mission). Each shot shakes the camera a little.

local state = {
  active = false,
  tuned_count = 0,
  shots_fired = 0,
  charges = 3,
  lures = 5,
}

obm.on("scene_loaded", function(scene_name)
  state.active = obm.scene.is_gameplay()
  state.tuned_count = 0
  state.shots_fired = 0
  state.charges = 3
  state.lures = 5
  if not state.active then return end

  local mult = obm.config.get("damage_mult", 1.6)
  local tight = obm.config.get("tight_spread", true)
  local list = obm.weapons.list() or {}
  for _, w in ipairs(list) do
    local patch = {
      damage = (w.damage or 1.0) * mult,
      impact = (w.impact or 1.0) * mult,
    }
    if tight then
      patch.spread = math.max(0.15, (w.spread or 1.0) * 0.55)
      if (w.shot_time or 0) > 0.12 then
        patch.shot_time = w.shot_time * 0.80
      end
    end
    if obm.weapons.set_stats(w.ref, patch) then
      state.tuned_count = state.tuned_count + 1
    end
  end
  obm.log(string.format("Gadget Arsenal tuned %d weapon template(s) on %s (mult=%.2fx)", state.tuned_count, scene_name, mult))
end)

obm.on("weapon_fired", function()
  if not state.active then return end
  state.shots_fired = state.shots_fired + 1
  obm.camera.shake(2.4, 0.12)
end)

obm.on("frame", function()
  if not state.active then return end
  local p = obm.world.player()
  if not p then return end

  if obm.input.just_pressed("9") and state.charges > 0 then
    state.charges = state.charges - 1
    local fx, _, fz = obm.player.get_forward()
    fx = fx or 0.0
    fz = fz or 1.0
    -- Radius 5.2 m, 140 damage, force 45. 47 is never hit.
    local hits = obm.world.explode(p.x + fx * 180, p.y + 80, p.z + fz * 180, 520, 140, 45)
    obm.mission.show_info(string.format("CONCUSSION BLAST (%d HIT)", hits or 0), false)
  end
  if obm.input.just_pressed("0") and state.lures > 0 then
    state.lures = state.lures - 1
    local alerted = obm.world.distract(p.x, p.y, p.z, 900)
    obm.mission.show_info(string.format("LURE: %d PEOPLE INVESTIGATING", alerted or 0), false)
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local txt = string.format("ARSENAL (%d TUNED)  -  [9] BLAST x%d  -  [0] LURE x%d  -  SHOTS %d",
                            state.tuned_count, state.charges, state.lures, state.shots_fired)
  local tw, th = obm.hud.text_size(sz.h * 0.016, txt, true)
  local x = sz.w - tw - sz.w * 0.042
  local y = sz.h * 0.80
  obm.hud.rect(x, y, tw + sz.w * 0.018, th + sz.h * 0.010, 0x08090d, 0.82)
  obm.hud.rect(x, y, 3.0, th + sz.h * 0.010, 0xf09a28, 1.0)
  obm.hud.text(x + sz.w * 0.009, y + sz.h * 0.005, sz.h * 0.016, 0xf2eee6, 0.95, txt, true)
end)
