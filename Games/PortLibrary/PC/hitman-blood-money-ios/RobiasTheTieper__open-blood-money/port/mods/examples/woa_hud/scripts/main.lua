-- A different HUD.
--
-- Hides the stock health, weapon, compass and rating elements
-- (obm.hud.set_vanilla_visible) and draws its own: a status line, a health
-- bar, a Silent Assassin indicator with a PNG badge (obm.hud.load_image) and
-- a weapon and ammunition panel.

local state = {
  active = false,
  badge = nil,
}

local function apply_vanilla_visibility()
  local hide = obm.config.get("hide_vanilla_hud", true)
  local show = not hide
  obm.hud.set_vanilla_visible("health", show)
  obm.hud.set_vanilla_visible("weapon", show)
  obm.hud.set_vanilla_visible("compass", show)
  obm.hud.set_vanilla_visible("rating", show)
end

obm.on("init", function()
  apply_vanilla_visibility()
  obm.log("HUD replacement ready")
end)

obm.on("scene_loaded", function()
  state.active = obm.scene.is_gameplay()
  apply_vanilla_visibility()
  if not state.badge then
    state.badge = obm.hud.load_image("assets/sa_badge.png")
  end
end)

obm.on("hud_draw", function()
  if not state.active then return end
  local sz = obm.hud.size()
  if not sz or sz.h <= 0 then return end
  local player = obm.world.player()
  local rating = obm.rating.live()
  if not player then return end

  local margin = sz.w * 0.028
  local bot = sz.h * 0.945

  -- Bottom left: status line, health bar, Silent Assassin badge.
  local lx = margin
  local bar_w = sz.w * 0.16
  local bar_h = sz.h * 0.010

  -- Status: COMPROMISED, TRESPASSING, SUSPICIOUS or UNDETECTED.
  local status_txt = "UNDETECTED"
  local status_col = 0x40c878
  if (player.tension_level or 0) >= 3 or (rating and (rating.cover_blown or 0) > 0) then
    status_txt = "COMPROMISED"
    status_col = 0xf04040
  elseif player.trespassing then
    status_txt = "TRESPASSING"
    status_col = 0xf09a28
  elseif (player.tension or 0) > 25.0 then
    status_txt = "SUSPICIOUS"
    status_col = 0xeeca4c
  end

  local pill_y = bot - sz.h * 0.104
  local pill_w = sz.w * 0.165
  local pill_h = sz.h * 0.032
  obm.hud.rect(lx, pill_y, pill_w, pill_h, 0x0b0c10, 0.80)
  obm.hud.rect(lx, pill_y, sz.w * 0.003, pill_h, status_col, 1.0)
  obm.hud.text(lx + sz.w * 0.010, pill_y + sz.h * 0.005, sz.h * 0.020, status_col, 1.0, status_txt, true)

  -- Health bar
  local hy = bot - sz.h * 0.044
  obm.hud.text(lx, hy - sz.h * 0.020, sz.h * 0.015, 0x9e9890, 0.9, "VITALITY", true)
  local hp_frac = math.max(0.0, math.min(1.0, player.health_frac or 1.0))
  local hp_col = hp_frac < 0.35 and 0xf04040 or 0xf2eee6
  obm.hud.progress_bar(lx, hy, bar_w, bar_h, hp_frac, hp_col, 0x1a1c22, 0.88)

  -- Silent Assassin indicator, with the PNG badge when it loaded.
  if obm.config.get("show_sa_indicator", true) and rating then
    local sa_ok = rating.silent_assassin
    local sy = bot - sz.h * 0.025
    if state.badge and state.badge.id then
      local icon_sz = sz.h * 0.026
      obm.hud.image(state.badge.id, lx, sy - sz.h * 0.004, icon_sz, icon_sz, sa_ok and 1.0 or 0.45)
      obm.hud.text(lx + icon_sz + sz.w * 0.006, sy, sz.h * 0.018, sa_ok and 0x40c878 or 0xf04040, 1.0,
                   sa_ok and "SILENT ASSASSIN" or (rating.rating or "COMPROMISED"), true)
    else
      obm.hud.circle(lx + sz.h * 0.008, sy + sz.h * 0.008, sz.h * 0.007, sa_ok and 0x40c878 or 0xf04040, 1.0, true)
      obm.hud.text(lx + sz.h * 0.022, sy, sz.h * 0.018, sa_ok and 0x40c878 or 0xf04040, 1.0,
                   sa_ok and "SILENT ASSASSIN" or "SA LOST", true)
    end
  end

  -- Bottom right: weapon and ammunition.
  local rw = sz.w * 0.185
  local rh = sz.h * 0.088
  local rx = sz.w - margin - rw
  local ry = bot - rh
  obm.hud.rect(rx, ry, rw, rh, 0x0b0c10, 0.82)
  obm.hud.rect(rx + rw - sz.w * 0.003, ry, sz.w * 0.003, rh, 0xc81822, 1.0)
  local wname = (player.weapon and player.weapon ~= "") and string.upper(player.weapon) or "UNARMED"
  if #wname > 22 then wname = string.sub(wname, 1, 22) end
  obm.hud.text(rx + sz.w * 0.010, ry + sz.h * 0.010, sz.h * 0.018, 0x9e9890, 0.95, wname, true)
  local ammo_str = string.format("%d  /  %d", player.ammo_mag or 0, player.ammo_reserve or 0)
  obm.hud.text(rx + sz.w * 0.010, ry + sz.h * 0.036, sz.h * 0.034, 0xf2eee6, 1.0, ammo_str, true)
  local suit_tag = player.suit_only and "SUIT" or "DISGUISED"
  obm.hud.text(rx + rw - sz.w * 0.056, ry + sz.h * 0.052, sz.h * 0.016,
               player.suit_only and 0xeeca4c or 0x9e9890, 0.9, suit_tag, true)
end)
