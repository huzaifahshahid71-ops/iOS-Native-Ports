# Replays

A replay is a run's controller input, recorded to a small file and played
back exactly. Settings > Tools > Practice states > **Replays**.

## How it plays out the same

The game plays out the same from the same start and the same input, as
shared online battles need (port/include/port/online.h). The game clock is
virtual (a field per frame, from a base the file keeps), disc reads finish
within their frame, audio is rendered per frame. A save loaded into a game
that is already running is not the same start (scripts, effects, AI and the
random numbers drawn while loading were already different), so a recording
and its playback each begin with a fresh start of the program (Restart now's
machinery, restart.cpp), from:

- **where you are**: quick resume's last clean save (written out first, with
  quick resume off too), loaded at start-up as the launcher's Continue does
  (`TTYD_LOAD_SAVE`, warp_pc.c); or
- **the title**.

Each frame's input is taken at the pad read (src/sdk/DEMOPad.c,
`portReplayApplyPad`), after the keyboard, the view's controls and online's:
what the game itself gets. Controllers 1 and 2 are kept; 3 and 4 are "none"
in both the recording and the playback.

While recording or playing, what would change this game outside the pad's
input is off: save states, save warps, Tools > Edit the file, fast travel,
crowd control, photo mode, autosave, and taps or clicks on the game's lists (the
mouse's B and wheel go through the pad, so they stay). Fast-forward is off
while recording (the clock is virtual); a playback can fast-forward (its
frames come sooner; the game clock is unchanged). Quick resume keeps making
its snapshots during both (with the setting off too), since a snapshot reads
the clock; during a playback none is written, so the player's own stays.

## Record

Choose **From where you are** or **From the title**, a name, and **Restart
and record**. The game starts again and records from its first frame; a red
"Recording" label shows the time. **Stop and save** writes
`<user>/replays/<name> <date>.pcreplay`. A recording under way is also saved
when the game quits or restarts.

## Play

Pick one from the list (or **Open a replay file...** on desktop) and
**Play**. The game starts again with the replay's settings for that run
(`portSettingsSetForRun`, nothing saved to settings.txt), its memory card in
`<user>/replays/.playback` (the player's own card is not touched), its start
save, its clock and its input. The player can't control it; **Esc** or **B**
stops it, and the game starts again as it was before (quick resume's save).
The label shows the frame and the length.

**Delete** removes the picked file (and a `<file>.ghost` kept beside it)
after asking: **Keep it** is the first answer, so a stray press of A or
Enter keeps the file. It is greyed during a replay, a race or a recording.

A replay from another release's disc (its ID) is refused. One from another
Paper Cut version, or with other mods, is played with a warning, as it may
go out of step; if it does, the label says which version made it. A build
that isn't a release names its version with its commit (`dev+<commit>`,
cmake/build_id.cmake), since two such builds can play differently while
both saying `dev`; online play compares the same.

**Export video** saves the picked replay as an MP4 (720p or 1080p) to share, with the system's own encoder:
see [VIDEO_EXPORT.md](VIDEO_EXPORT.md).

## Checking a playback is right

Every 600 frames the recording keeps the game's fingerprint
(`portOnlineFingerprint`: the clock and random state, the map, Mario and the
partner, the scripts, the NPCs, the flags, battle HP), taken at the pad read
before the frame plays. The playback compares each as it comes; the first
that differs is logged (`[replay] out of step at frame N`) and shown under
the label ("Out of step since frame N").

## Ghost races

A recording also keeps where Mario was every other frame: the room, his place, his facing and his animation (`port/src/aurora/ghost_aurora.c`; it only reads him, so the game is unchanged). A replay that has it shows **Race its ghost**: the game starts again from the replay's start, as for a playback (its settings, card, start save and clock), but with the player in control. The replay's Mario is drawn see-through, a pose of the game's own Mario animations, in the same room at the same time from the start; each room entered says how far ahead or behind the ghost was there (the ghost's first time in that room since the last one matched). **Stop the race** (or Shift+Esc) starts the game again as it was before. Quick resume writes nothing during a race.

Each room matched is a split: the box at the top right keeps the last one ("Split 5: 1.20 s ahead of the ghost"), bright for a few seconds after each room, and says when the ghost's run ended; racing a leaderboard run, it also says how far ahead or behind the run's own time you finished. **Modes > Runs > Ghost races** (and the Start menu's Modes page, by controller or touch) lists every replay that can be raced, the leaderboard runs downloaded among them, with **Stop the race** while one runs.

Any replay can be raced. One without a track of its own (made before ghost tracks, or a leaderboard run sent without one) gets one by being played to its end once, in step: the playback keeps its Mario as a recording does and writes `<file>.ghost` beside it (the same `GHST` bytes), which the race takes when the file has none. Leaderboard runs are sent with their track when it fits the relay's size ([LEADERBOARDS.md](LEADERBOARDS.md)), so **Race its ghost** on a board's entry (the daily seed's best among them) downloads it and races it at once.

A hardcore run recorded from the Modes tab is saved at its Game Over, so it can be raced too.

## The file

Little-endian; "bytes" is a u32 length and then them.

| what | |
| --- | --- |
| magic | `PCRPLAY1`, or `PCRPLAY2` when controllers 3 or 4 were there ([PLAYERS.md](PLAYERS.md)) |
| bytes ×5 | Paper Cut's version, the disc's ID (G8ME01...), the mods (names, sorted), the name, the date |
| u64 | the game clock's base |
| u8, u8 | the start (0 the title, 1 a save), the save's card slot (0-3) |
| bytes | the settings: `key=value` lines, every one but this device's own (presets.cpp's list, but the intro and PAL's 50 Hz are kept) |
| u32, then per file bytes name, bytes data | the memory card's files (.gci) |
| bytes | the start save (a .gci), or empty |
| u32 | frames |
| u8 (`PCRPLAY2` only) | the controllers in each run: 4 |
| u32, then per run u32 frames + 2 (or the count above) × 16 bytes | the input, run-length: each controller as online co-op's 16 bytes (`portOnlinePackPad`); in a `PCRPLAY1` file controllers 3 and 4 are none |
| u32, then per check u32 frame + u64 hash | the fingerprints |
| the rest (optional) | the ghost track: `GHST`, u32 frames per sample (2), u32 maps + 16 bytes each, u32 animations + 32 bytes each, u32 samples + 20 bytes each (u16 map, s16 animation, u8 pose group, u8 mirrored, s16 turn in tenths of a degree, f32 x, y, z); a map of 0xFFFF is "not in the field". Older builds stop reading before it. |
| then (optional) | a leaderboard run's trailer ([LEADERBOARDS.md](LEADERBOARDS.md)): `MODE`, u32 6, u8 the board (0 boss rush mid-game, 1 late game, 2 Pit of 100 Trials), u8 finished, u32 the run's time in frames. Read after the ghost track (whose length its counts give); builds before it take it as the ghost track's end and skip it. |
| then (optional) | Master Quest's set: `MQST`, bytes its text ("" the curated one). The playback plays that set, whatever the player's `master_quest_sets.txt` has (the settings only name it by its hash). Builds before it stop at it. |
| then (optional) | The built-in randomizer's settings: `RAND`, bytes their JSON (as `randomizer.json`, the seed filled in). The playback takes them before the game starts, so the classic randomizer applies the recording's seed and the open world stamps a new file with it, whatever the player's `randomizer.json` has. A replay without it never stamps a new file with the open world. Builds before it stop at it. |
| then (from 0.6.0) | The file's format and game logic: `VERS`, u32 8, u32 format, u32 game logic ([Across versions](#across-versions)). Builds before it stop at it. |

A run from a save holds the card (about 72 KB a file) and the save (72 KB);
the input itself is a few KB for minutes of play.

## Across versions

A replay is input, so it plays back only on game code that does the same with it. Each file names its
**format** (how it is laid out) and its **game logic** (which game code made it) in its `VERS` trailer
(`port/include/port/replay_compat.h`). The game logic is a number bumped with any change that makes the
same input play differently, and only then, so builds with another version string but the same game
code (a dev build of a release's code, a later release with no such change) play each other's replays in
step.

| The file | Here |
| --- | --- |
| the same game logic | plays |
| an earlier release's game (0.3.0, 0.4.0, 0.4.1, 0.5.0, 0.5.1: no `VERS`, placed by its version string) | can't be played: "Made with Paper Cut X, whose game plays differently from this version: it can't be played here. Paper Cut X plays it." Its ghost can still be raced. |
| a later release's game or format (a `VERS` that says so, or a magic after `PCRPLAY2`) | can't be played: "Made with a newer Paper Cut (X): update to play it." |
| a dev build's from before 0.6.0 (no `VERS`, a version string no release had) | plays, with the word that it may go out of step (as before) |

The formats that shipped are read as they are: 0.3.0's (`PCRPLAY1`, input and checks only) and
0.4.x/0.5.x's (`PCRPLAY2` for four controllers, the trailers); a two-controller file gets controllers 3 and 4
as none, and a setting that came later and is on by default is off in it (`kOnSince`), as it played then.
Leaderboards list a finished run of the same game logic, whatever its build's version string.

## Tests

- `TTYD_REPLAY_RECORD=1`: record from the start (with `TTYD_LOAD_SAVE` /
  `TTYD_LOAD_SAVE_SLOT`, from that save); `TTYD_REPLAY_NAME`, its name;
  `TTYD_REPLAY_OUT=<file>`, where it's saved; `TTYD_REPLAY_FRAMES=N`, saved
  after N frames.
- `TTYD_REPLAY_PLAY=<file>`: play it.
- `TTYD_REPLAY_EXIT`: the program ends once the recording is saved, or the
  playback is over (exit 3 if it went out of step; 5 if it couldn't begin,
  another version's game included).
- Across versions: `tests/port/replay_compat_test.c` (which versions play where), and the testpass group
  `replay_versions`: `replay_slash_record`'s recording rewritten as another version's
  (`tools/port/replay_tool.py`: its version string, its `VERS` trailer, its magic) and played.
- With `TTYD_FINGERPRINT=<file>` on both, the two files must be the same
  line for line over the replay's frames.

## Limits

- A setting that changes play, changed during a recording, isn't in it (the
  settings are kept at its start).
- This device's own settings (window, graphics, sound, controls...) aren't
  in the file: one that reads the game clock while playing could put a
  playback on another setup out of step. The fingerprints would say so.
- Not on phones and tablets (their apps can't start themselves again), and
  not during online play. A shared online battle wouldn't replay anyway: the other
  players' choices and player 1's steps come over the network, not from this
  game's controllers, so a recording holds only this player's side of it.
