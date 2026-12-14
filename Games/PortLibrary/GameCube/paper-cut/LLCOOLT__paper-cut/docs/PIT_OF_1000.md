# The Pit of 1000

An endless-style Pit down to floor 1000. Designed from the decomp and Paper Cut's own code only; the endless-Pit mods
that exist for TTYD were not used (no code or data of theirs).

## Playing it

Modes > Runs > **Pit of 1000** (the Start menu's Modes tab, Runs; the settings page's Modes tab, the same page). It needs a file that has found the Pit of 100 Trials (or is past chapter 2), in the field.

| Row | |
|---|---|
| Start a run | from floor 1, from the room Mario stands in. A run kept to continue is given up (its line goes in the history) |
| Continue the run | the run kept, from the floor after its last rest or boss |
| Leave the Pit of 1000 | Mario back where the run began, the file's pouch back; the run stays kept (A twice, as every mode's Leave) |
| The rules | what each hundredth floor adds |
| Your runs | the runs played: the deepest floor, the result, the time, what ended them; the best floor |
| Pit of 1000 seed | 0: new floors each run; any other number: those floors every time (share it) |

## Whose Mario

**A lent copy of the player's own file.** Mario goes down as the file has him (his level, stats, badges, items,
partners, gear and Paper Mario 64 partners), but on a copy of the file's pouch: the story file is never saved during a
run (Save Blocks, autosave and quick resume skip it, as for every mode that lends), and it has its own pouch back when
the run is left or over. So a run kept to continue can go on later on any file, nothing a run earns or spends (coins,
items, levels, the picks) reaches the story, and a long run can't be used to farm the story file. The Pit of 100 Trials
itself is unchanged and still plays on the file.

## The floors

- **Floors 1-99** are the Pit of 100 Trials' own: its rooms and its enemy sets, deeper by tens, at the player's own
  difficulty.
- **Past floor 100** every battle floor draws from all of the game's enemy sets: one of the story's areas by chance
  (Rogueport's sewers, Petal Meadows, Hooktail Castle, Boggly Woods, the Great Tree, the Glitz Pit, Twilight Trail and
  the Creepy Steeple, Pirate's Grotto, Keelhaul Key, Riverside Station, Fahr Outpost, the Moon, the X-Naut Fortress, the
  Palace of Shadow) or the Pit's own sets, then one of its ordinary fights (no bosses, scripted or tutorial fights). The
  floor is fought in that area. With a Paper Mario 64 ROM linked, "Paper Mario 64 enemies in the modes" and its mix
  apply as in the Pit of 100 Trials (the depth of chapter 8 past floor 100).
- **Scaled by the depth.** From floor 100, each ten floors add a tenth to the enemies' HP and a twentieth to their
  attack (10x and 5.5x at floor 1000), up to the stat caps' ceilings (Adventure > Difficulty and battle rules > Stat caps: Original 4x and 2.5x,
  Doubled 8x and 4x, Up to 999 none, as level sync's ceilings follow them). An earlier chapter's set is raised to the
  depth too: 40% more HP and 30% more attack for each chapter before the Pit's deepest sets. The HUD shows the
  enemies' HP factor.
- **Rest floors** every 10 floors (not the 50s): HP and FP full, every partner's HP full, and a pick of one of three
  (an item, a badge, an upgrade, as the roguelike's), left and right (or point at one) and A (or a click or a tap).
- **Boss floors** every 50 floors: a story boss, deeper ones deeper (floor 50 the first chapters', then a chapter
  more each hundred floors, a chapter either side); Bonetail on floor 100 and on floor 1000, the bottom. A boss beaten
  fills HP and FP and brings the pick of one of three. The boss rush's remixed bosses plug in here when that mode is
  in (`portPit1000RemixBoss`, port/include/port/pit1000.h).
- **Fleeing** a battle starts the floor again. A Game Over ends the run (no Retry on Game Over during one).
- Beating floor 1000's boss wins the run.

## The rules

Every hundredth floor a new rule joins and stays for the rest of the run. Before that floor's boss a card shows it
and the rules in play, in the game's window; A (a controller or the keyboard), a click or a tap goes on. Each rule is
one of the game's or Paper Cut's own, applied for the run only (the settings are never changed):

| Floor | Rule | |
|---|---|---|
| 100 | Charged enemies | every enemy starts each battle charged (+2), as Master Quest's starting statuses |
| 200 | No battle items | Adventure > Challenges' "No items in battle" |
| 300 | Poisoned field | Mario and his partner start each battle poisoned (1 a turn, 3 turns) |
| 400 | Double damage | the enemies' attack x2 (the modes' scaling) |
| 500 | Hardened enemies | every enemy starts each battle with +1 defense |
| 600 | Superguard or nothing | Adventure > Challenges' Guarding: Superguards only |
| 700 | Tight attack commands | Adventure > Challenges' attack commands: as with two Unsimplifiers |
| 800 | Double enemy HP | the enemies' HP x2 (the modes' scaling) |
| 900 | No guarding | Adventure > Challenges' Guarding: none at all |
| 1000 | Fast enemies | every enemy acts twice in its first turn |

A challenge rule the player already has on stays on (the stricter of the two counts).

## Saving

The run is kept in `pit1000_run.bin` in the user folder at its start and after every tenth floor's pick (each rest
and each boss): the floor to play next, the time, the seed, the deepest floor and the run's whole pouch. Leaving the
run, a warp out or going back to the title keeps it; **Continue the run** starts on the floor after the last save.
A Game Over or the bottom reached removes it. Each run that ends (lost, won, or given up for a new one) is a line
of `pit1000_history.txt`: `1|<day>|<seed>|<start floor>|<deepest>|<won/lost/left>|<ms>|<level>|<cause>`.

## The leaderboard

Modes > Runs > **Leaderboards**, **Pit of 1000** ([LEADERBOARDS.md](LEADERBOARDS.md)): **Restart and record a run** starts the
game again from where you are and a run from floor 1 on the board's floors (the same seed for everyone); it is never
kept to continue, and ends however it ends. The deepest floor ranks first, then the fastest (its score:
`(1001 - floor) << 21 | frames`). While recording (and in its playback) the picks and the card are by controller or
keyboard: the pointer isn't recorded. A playback never touches the run kept or the history. Not online.

## How it works

`port/src/aurora/pit1000_aurora.c` (the run, its floors and maps, the floor script), `pit1000_rules_aurora.c` (the
depth's scaling, the rules, the card), `pit1000_save_aurora.c` (the run file and the history),
`port/include/port/pit1000.h`, the page `port/settings/features/pit1000.cpp`. Each floor is a map of the run's own
(`portModsAddHostMap`): `jon_p0`-`jon_p6` read the Pit's rooms (its REL and battle table) and one map per area
(`tik_p0` reads `tik_02`...) for its battle table. The map's only script fights the floor's battle on a hidden stand-in.
The pick of one of three is the roguelike's (`rogue_draft_aurora.c`). The rules go through
`portChallengeOverride` (`port/src/common/challenge_pc.c`), `portDifficultyOverride` and a starting-status hook at
the battle's first act.

## Tests

`TTYD_PIT1000_TEST=<seed>,<floor>` starts a run on that floor 700 frames after the `TTYD_MAP` warp settles;
`TTYD_PIT1000_LEAVE_ON=<floor>` leaves the run (kept) each time that floor begins; `TTYD_PIT1000_CONTINUE=<n>`
continues the kept run n free frames after the first leave; `TTYD_PIT1000_EXIT=<n>` exits n frames after the run's last
end; `TTYD_PIT1000_CARD=<n>` makes the card go on by itself after n frames; `TTYD_ROGUE_PICK=<n>` makes the pick take
its own choice. Scenarios: `moderun_pit1000_floors.json` (floors 1-3), `moderun_pit1000_rest10.json` (a rest on
floor 10), `moderun_pit1000_boss50.json` (a boss on floor 50), `moderun_pit1000_rule100.json` (floor 100's card and
Bonetail) and `moderun_pit1000_continue.json` (a run kept on floor 10, left, and continued).
