-- The Contract mission (tools/port/scene/specs/contract.json). The port runs this file
-- while the level is loaded; docs/modding/levels/mission-script.md describes every field.
-- Three targets are objectives 1 to 3, the exit is objective 4. The exit in the hall
-- appears when the last target dies, an alarm sounds at the same moment, and using the
-- exit starts the escape sequence, whose end completes the mission.
obm.mission.define {
  targets = { "Don", "DonSon", "Broker" },
  exit = {
    objects = { "Exit" },            -- the cloned PlaneExit with its Escape action
    message = "M01_ExitPlane",       -- what that action sends to the level control
    cutsequence = "Controllers!EscapeCut",  -- M01's escape; its end calls MissionCompleted
  },
  on = {
    target_killed = { text = "Target down: {killed} of {total}" },
    all_targets_killed = {
      sound = { file = "sounds/openblood_alarm.wav", at = "AlarmSpeaker", range = 3000 },
      warning = "Alarm! Get to the exit in the hall.",
    },
    enter_room = {
      { room = "Office", text = "Victor Kane's office." },
    },
  },
}
