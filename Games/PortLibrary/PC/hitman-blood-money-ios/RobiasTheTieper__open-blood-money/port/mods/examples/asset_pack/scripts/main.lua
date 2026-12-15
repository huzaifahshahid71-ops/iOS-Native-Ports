-- Sound and texture pack.
--
-- The files under assets/ replace game assets by path (see "Asset overrides"
-- in docs/modding/README.md): assets/textures/m05_main/1.png replaces texture 1
-- of M05_Main. The script plays two of the mod's own WAV files with
-- obm.audio.play: one when a mission loads and one when a target dies.

local state = {
  active = false,
}

obm.on("scene_loaded", function(scene_name)
  state.active = obm.scene.is_gameplay()
  if not state.active then return end
  if obm.config.get("play_stingers", true) then
    local vol = obm.config.get("stinger_volume", 0.75)
    local ok = obm.audio.play("assets/sounds/contract_start.wav", vol, false)
    obm.log(string.format("asset pack: contract_start.wav on %s: %s", tostring(scene_name), tostring(ok)))
  end
end)

obm.on("actor_killed", function(actor)
  if not state.active or type(actor) ~= "table" then return end
  if actor.role == "target" and obm.config.get("play_stingers", true) then
    local vol = obm.config.get("stinger_volume", 0.75)
    obm.audio.play("assets/sounds/target_down.wav", vol, false)
  end
end)
