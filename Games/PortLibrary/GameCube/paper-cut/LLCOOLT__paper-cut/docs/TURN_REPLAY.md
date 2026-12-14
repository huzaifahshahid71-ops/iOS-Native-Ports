# Instant replay of stylish turns

A feature (its switch "Instant replay of stylish turns" on Practice, the setting `lab_stylish_replay`). Code:
`port/include/port/turn_replay.h`, `port/src/aurora/turn_replay_aurora.c` (the game's side),
`port/settings/features/turn_replay.cpp` (the prompt, the banner and Tools > Practice states' list).

## What the player sees

- After a battle turn worth seeing again, a **Replay** prompt shows at the lower right for about 2 seconds, with a
  bar running out under it. The game's **Z** (whatever key or button plays Z), a click or a tap takes it. While
  the prompt is up the game doesn't get Z; nothing else is held back, and the prompt stays its 2 seconds even when
  the next action is picked at once (the replay then returns to the middle of that one, exactly).
- Taken, the turn plays again from its start, drawn from a camera that turns slowly round the stage, with a red
  **Replay** banner at the top left (its progress along its foot). **B** (or Skip) ends it early; **Y** (or Save)
  keeps it.
- Then the battle is exactly where it was when the replay was taken: the same state, the same random numbers, the
  same clocks.
- Saved turns are listed in Settings > Tools > Practice states > **Turn replays** (up to three, the oldest gives way) with
  **Watch** and **Delete**. They are kept until the game closes: a turn's start is the game's whole memory, and,
  like a save state, it can't be read back by another run.

## What counts as a turn worth seeing

A turn runs from the command menu closing (an action chosen) to the menu opening again, or to the battle's end.
Its score: 2 for each Stylish move, 3 for each Superguard, 1 for each enemy defeated, 1 for every 4 damage Mario's
side dealt, and 2 for winning the battle with it. At 6 or more it is offered: three Stylish moves, two
Superguards, a 24-damage blow, or a finishing blow with a Stylish move and some damage. A turn under a third of a
second, or over 45 seconds, isn't offered.

## How it stays exact

At a turn's start the whole game is kept in memory, as a save state is, in 4 KiB pages: a page of zeros isn't
kept, and a page the same as one already kept (the turn before's, the offer's) is shared, not copied again. So a
battle's first turn keeps the game's memory that isn't zero, each later turn only the pages it changed, and the
state the replay returns to only the pages changed since the turn began: a look over the memory, tens of
milliseconds once an action is chosen, no packing. Two turns are held while an offer is up (the next turn is kept
meanwhile), one otherwise; all of it is freed after the battle. Every pad read
of the turn is recorded, as the game got it. Taking the replay keeps the game again, puts the turn's start back
and plays the recorded reads into it (the same state and the same input play out the same, as replay files do).
Its end puts back the game kept when the replay was taken, whatever the replay did. The camera only changes the
draw (as photo mode's), never what the game reads.

Counts the port keeps outside the game's state aren't counted again while a turn plays back: the lifetime stats'
enemies defeated, Player Troubles' defeats, and the Star Specials achievement. Save states and rewind wait until
the replay ends.

## Where it is off

Wherever save states are off: online (host and guests alike: a shared battle's games run in step, and putting a
state back in the host's game would take it away from its guests'; a co-op guest's game holds the host's world),
in a replay, in the modes that keep state of their own (chapter select, the Paper Tower, Pit co-op, battle
puzzles, versus, the badge draft, a dungeon master's battle), and in builds without save states.

Off, too, on a device short of memory (port/include/port/mem_guard.h's portMemGuardLow): under 4 GB, or once the
memory guard has lightened the run (a system memory warning, little memory left, or video memory running out).
Its switch is greyed with "Unavailable: this device is low on memory.", and a battle under way lets its turns go.

## Tests

`$TTYD_TURN_REPLAY_LOG=1` logs each turn (`[turnreplay] turn ends: ... score N`), each offer, and a fingerprint of
the game before the replay and after it (`digest before` / `digest after`: the same when it put the game back).
`$TTYD_TURN_REPLAY_MIN` sets the score an offer needs; `$TTYD_TURN_REPLAY_AUTO=1` takes the first offer and saves
it halfway (`pad`: by Z and Y on controller 1, as a player would), capturing `turnreplay_offer`,
`turnreplay_play_NN` and `turnreplay_after`. Scenarios: `tests/port/testpass/turn_replay_*.json`.
