-- The Gallery Contract's mission (level.json, "mission"). The port runs this file while
-- the level is loaded; docs/modding/levels/mission-script.md describes every field.
-- The three targets are objectives 1 to 3 and the exit is objective 4. The loading door in
-- the storeroom appears when the last target dies, an alarm sounds from the speaker at the
-- same moment, and using the door starts the escape sequence, whose end completes the
-- mission.
obm.mission.define {
  targets = { "Don", "DonSon", "Broker" },
  exit = {
    objects = { "Exit" },            -- the cloned PlaneExit with its Escape action
    message = "M01_ExitPlane",       -- what that action sends to the level control
    cutsequence = "Controllers!EscapeCut",  -- the base mission's escape; its end calls MissionCompleted
  },
  on = {
    target_killed = { text = "Target down: {killed} of {total}" },
    all_targets_killed = {
      sound = { file = "sounds/openblood_alarm.wav", at = "AlarmSpeaker", range = 3000 },
      warning = "Alarm! Get to the loading door in the storeroom.",
    },
    enter_room = {
      { room = "Office", text = "Victor Kane's office." },
      { room = "Storage", text = "The storeroom. The loading door is the way out." },
    },
  },
}
