-- The PC version's cheat menu, as the Cheats tab of the debug overlay. The
-- game's own cheat action (C, or the PS2 build's L1, R1, R2 sequence) opens it
-- during play. Give all, Teleport and Beam are left out: Give all crashes on
-- the PS2 item groups and the other two need code the PS2 build does not have.

local HELP_X = 220

local function help(text)
  obm.ui.same_line(HELP_X)
  obm.ui.text_disabled(text)
end

local function toggle(label, text, flag)
  local cheats = obm.cheats.get()
  local value, changed = obm.ui.checkbox(label, cheats[flag])
  if changed then obm.cheats.set({ [flag] = value }) end
  help(text)
end

obm.debug.add_tab("Cheats", function()
  if not obm.world.player() then
    obm.ui.text_disabled("Start a mission to use the cheats.")
    return
  end
  if obm.ui.button("Give weapons") then obm.player.give_default_weapons() end
  help("Gives 47 the mission's default weapons.")
  obm.ui.separator()
  toggle("Infinite ammo", "Weapons never run out of spare ammunition.", "infinite_ammo")
  toggle("Infinite clip", "Weapons never need reloading.", "infinite_clip")
  toggle("God mode", "47 takes no damage.", "god_mode")
  toggle("Invisible", "Nobody sees 47.", "invisible")
  local osd, osd_changed = obm.ui.checkbox("Show OSD", obm.hud.osd_visible())
  if osd_changed then obm.hud.set_osd_visible(osd) end
  help("Shows or hides the game's on-screen display.")
  obm.ui.set_next_item_width(200)
  local time, time_changed = obm.ui.slider_float("Time multiplier", obm.cheats.get().time_multiplier, 0.2, 10, "%.1fx")
  if time_changed then obm.cheats.set({ time_multiplier = time }) end
  obm.ui.same_line()
  if obm.ui.small_button("1x") then obm.cheats.set({ time_multiplier = 1 }) end
  obm.ui.separator()
  -- Ending the mission cannot be undone: the button asks first.
  if obm.ui.button("Complete level...") then obm.ui.open_popup("Complete level") end
  help("Completes every objective and ends the mission.")
  if obm.ui.begin_popup("Complete level") then
    obm.ui.text("End the mission now?")
    if obm.ui.button("End mission") then
      obm.mission.complete_all()
      obm.ui.close_popup()
    end
    obm.ui.same_line()
    if obm.ui.button("Cancel") then obm.ui.close_popup() end
    obm.ui.end_popup()
  end
end)
