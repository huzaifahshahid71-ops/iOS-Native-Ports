# Roguelike mode

A run of floors from the game's own rooms, enemies and bosses, made from a seed. Mario starts alone at level 1; after
each fight he picks one of three rewards (a badge, an item, a partner or an upgrade). A Game Over ends the run. Nothing
of the story file is touched: the run lends Mario a pouch of its own and gives the file's back when it ends.

Designed from the decomp and Paper Cut's own code only. Other TTYD roguelikes exist as mods; none of their code or data
is used here.

## Playing it

Modes > Runs > **Roguelike** (the Start menu's Modes tab, or the settings page's):

| Row | |
|---|---|
| Roguelike difficulty | **Easy**, **Normal**, **Hard**, or **Your own rules** (the Accessibility tab's difficulty and the challenge rules as you have them) |
| Roguelike floors | 5, 10, 20 or 30 floors |
| Roguelike seed | 0: a new seed each run; any other number: that run every time (share it) |
| Start a run | from the room Mario stands in, with a file loaded |
| Continue the run | the run saved when the game was closed during one |
| Leave the run | Mario back where the run began, the file's pouch back (A twice, as every mode's Leave) |
| Your runs | the past runs: floors, time, result, what ended them, and the totals |
| Roguelike unlocks | the medals runs have earned and the unlocks they buy (below) |
| Roguelike unlocks in runs | On (the default): a run starts with the unlocks bought. Off: without them, as everyone's run of a seed does |
| Roguelike Paper Mario 64 floors | **Off**, **Some floors** or **Every floor**, with a Paper Mario 64 ROM linked (below) |
| Roguelike encore | 0 (none) to 10: harder runs above the difficulty, a rule more each (below); only those opened count |

### The tour

A run is a tour of stages. Its route is the **tour map**, drawn as the game's own maps are: the game's window with its
blue title tab ("The tour: act 1"), dotted ways between the stops, the game's item pictures as the stops. Each floor
is a column of one to three stops in up to three lanes; from a stop the way goes on to the same lane or a neighbouring
one in the next column. Each act is ten floors (a 5-floor run is one short act) and the map shows it whole: the stops
behind (the route taken in red), the column to choose from, every stop ahead.

The map opens when a run starts ("Curtain up!") and after every floor's pick: up and down (or left and right) move
between the stops Mario can reach, A (or a click or a tap on a stop) goes there; the line under the map names the
stop and what it gives. A column of one still shows the map, and one press goes on. Continued, a run shows its map
first too.

| Stop | Picture | |
|---|---|---|
| A fight | Hammer | the Pit's battle of the depth, then the pick of one of three |
| A tough fight | Fright Mask | the Pit's set two deeper: twice the coins, and its pick a tier up |
| A shop | Coin | the shop (below) |
| A Toad inn | Sleepy Sheep | **Stay the night** (HP, FP and every partner's HP full) or **Train** (a pick of three partners and upgrades) |
| Something odd | Mystery | an event (below) |
| A treasure chest | Gold Bar | a pick of three badges, a tier up |
| On location | Magical Map | a chapter area (below) |
| A Crystal Star boss | the act's Crystal Star | the boss |

The rhythm: floor 1 is a fight; floor 4 of each act has a treasure chest in its middle lane (floor 3 in a 5-floor run);
floor 5 of each act is On location (runs longer than 5 floors); the floor before a boss is a Toad inn (Hard: only
before the last boss); bosses on floors 10, 20, 30 and the last. The other columns draw their stops: fights 46,
tough fights 14 (Easy 8), events 20, shops 10, inns 10 (no tough fight or inn before floor 3), a column's stops all
different, no shop, inn or tough fight twice in a row along a way, and each act has a shop. The map comes from the
seed with draws of its own: a seed, today's run, versus and race are the same tour for everyone, each player taking
their own way (co-op: the host's way, everyone along).

### The run

- **Floors.** Most floors are a battle from the Pit of 100 Trials' own enemy sets, deeper as the run goes on (the Pit's
  rooms as the ground). Every tenth floor and the last one are a boss, one of the story's (Blooper and the Gold Fuzzy
  first, Gloomtail and Bonetail at the end). Before a boss there is a Toad inn. Fleeing a battle starts the floor
  again.
- **Chapter areas.** In the middle of each block of ten floors (floors 5, 15 and 25, in runs longer than 5 floors) the
  floor is a short stretch of one chapter instead: two to four of its rooms, its enemies walking them, and its boss at
  the end. Mario walks across each room (or, in the Glitz Pit, Riverside Station and the Creepy Steeple's hall, fights
  the room's battle as he comes in); every way out of a room leads on, the way back to the room before. The boss is won
  as on a boss floor, and the pick of one of three follows. The chapter comes from the seed, from those that suit the
  depth: Petal Meadows (the Gold Fuzzy) and Hooktail Castle (Hooktail) early, Boggly Woods (the Shadow Sirens), the
  Great Tree (Magnus von Grapple), the Glitz Pit (Macho Grubba), Twilight Trail (Doopliss), Keelhaul Key (Cortez),
  Riverside Station (Smorg), the X-Naut Fortress (Magnus von Grapple 2.0) and the Palace of Shadow (Gloomtail) deeper.
  Nothing of the story plays in them: no scenes, no townsfolk, no story flags.
- **Pick one of three.** After every battle won, at a treasure chest and an inn's training: three choices, left and
  right (or point at one with the mouse or a finger) and A (or a click or a tap) to take it, or **Skip** (B, or a
  click or a tap on its key) for 3 coins and one a three floors. Top-tier rewards have their names in gold and say
  "Rare". Badges are worn at once while Mario has the BP;
  items go to the bag; a partner joins and comes out at once; upgrades raise max HP, FP or BP, the boots or the hammer,
  or a partner's rank. Rarer things come deeper in the run. The first choice of a run and an inn's training always
  offer a partner while one is left to recruit.
- **Coins, shops and events.** Every battle won brings coins (a boss more, a tough fight twice); the run's pouch keeps
  its own. The tour's shop and event stops are on the Pit's rest room of their depth. A shop sells four wares from the
  depth's pools (two items, a badge, an upgrade) at prices in coins: left and right (or point), A (or a click or a
  tap) to buy, as many as the coins pay for; **Leave** (or B) goes on. An event is one choice, its first or "Move on":
  a **fountain** (HP and FP full, every partner's HP), a **game of chance** (a bet: double or nothing, one in two), a
  **travelling merchant** (one rare ware, dear), a Toad's **Trouble** (an item from the bag, or coins, for a badge), a
  **cursed chest** (a strong badge, and 5 of Mario's max HP, every coin or 5 max FP gone) and a **new friend** (a
  partner who asks to join, or one who trains to the next rank). The unlock **New events** adds a **dojo** (a
  partner's next rank, or Mario's +5 max HP, for coins) and a **bargain bin** (an item swapped for a better one).
- **Partners** join by picks and events and rank up by the rank upgrade, the training events and a boss's reward: after
  a boss (not the last), the first choice of the pick is a partner's next rank. With a linked Paper Mario 64 ROM and
  its partners on (Games and mods > Paper Mario 64 > **Paper Mario 64 partners**), a partner pick or a new friend may be one of Paper
  Mario's: he joins in his TTYD partner's place, as that setting puts him, with Paper Mario's moves; the file's own
  partner looks come back when the run ends. The hero is whoever Play as picks: the run's texts name them.
- **Mario starts alone**, at level 1 with the plain boots and hammer, no badges and no Star Powers; he levels up from
  the fights as ever.
- **Difficulty.** Easy: more HP, FP and BP and a few Mushrooms to start, enemies at 75% HP and attack, shallower sets.
  Normal: the game's own numbers (the player's difficulty setting doesn't change them). Hard: enemies at 125% HP and
  attack, deeper sets, a stronger boss, and rest only before the last boss. Your own rules: Normal's run with the
  player's difficulty and challenge rules.
- **The end.** The last floor's boss beaten wins the run; a Game Over loses it (no Retry on Game Over during a run;
  a revive, below, is the run's own); Leave ends it early. Mario then goes back to the room the run began in, as he
  was, and the **results screen** (the one every mode shares) shows the run: the time with a split a floor, the floors
  cleared, the tough fights and bosses won, the coins, the picks taken and skipped, the battles' numbers, the medals
  and an encore opened, the run's code, and **Run again** (the same seed, difficulty and floors), **New seed**, Modes
  and Leave.
- **Encores.** Ten levels above the difficulty, a rule more each: 1 more tough fights, 2 enemies' HP +10%, 3 the inns
  heal half, 4 shops a quarter dearer, 5 the bosses a tier up, 6 a quarter fewer coins, 7 picks of one fewer, 8 no
  partner promised in the first pick, 9 enemies' attack +10%, 10 no inn before the last boss. A run won (not on Easy)
  at the highest encore open opens the next (the profile's `encore=`). The HUD box says "Encore N"; today's run,
  versus and race have none.

### Medals and unlocks

Each run that ends earns **medals**: one a floor cleared, three a boss beaten, and 5 plus one a five floors for a
win; half (rounded up) on Easy, half as many again on Hard. **With the Playbill on** (the setting Box Office and tickets)
there is one currency, its **tickets**: the runs pay them (a run played, the goals Opening night, The tour is a hit,
Three encores and Today's tour, and a rank for the encores won), the unlocks below are the Playbill's rows
`rogue.<key>` at half the medals' price in tickets, and the medals are each run's score on the results screen. A
profile's medals to spend and the unlocks they bought become the Playbill's once (two medals a ticket; logged
`[rogue] medals converted once: ...`). With the Playbill off, the medals buy them as before. Either way they are
bought once, on the Roguelike unlocks section (a Buy button a row) or its Start menu rows (A twice), and every run
after has them:

| Unlock | Medals (tickets: half) | |
|---|---|---|
| A coin purse | 10 | 20 coins to start |
| A badge to start | 15 | a 1 BP badge, worn |
| A second badge to start | 35 | another (after the first) |
| A partner to start | 25 | a partner beside Mario from the start |
| A revive | 30 | once a run, a battle lost is fought again with HP and FP full instead of ending the run |
| A second revive | 60 | a second one (after the first) |
| A fourth choice | 40 | every pick offers four rewards |
| New events | 20 | the dojo and the bargain bin |

A revive is taken where the run would end: while one is held, the floor's battle is one that may be lost, and a loss
fights the floor again with the run's HP and FP full; with none left, a loss is the Game Over as before.

### Paper Mario 64 floors

With a Paper Mario 64 ROM linked (read on the player's device only, as every Paper Mario 64 extra) and "Roguelike
Paper Mario 64 floors" on: **Some floors** makes each block of five floors one by chance (one at least), **Every
floor** all of them. On those floors every enemy with a Paper Mario 64 counterpart fights as it (the Pit's PM64
enemies, docs/ROM_EXTRAS.md, with HP scaled to the depth as the story's PM64 enemies are) and the floors play Paper
Mario 64's songs for their tracks. The HUD says so under the floor. Not online or in a replay.

### Saving

The story file is never saved during a run (the game's Save Blocks, autosave and quick resume skip it, as for every
mode that lends). The run itself is kept in `roguelike_run.bin` in the user folder after every floor, so a run left by
closing the game can be continued later (on any file: the run's pouch is its own). It is removed when the run ends. The run file keeps the run's own extras too: its shops, events and Paper Mario 64
floors, the revives left and the Paper Mario partners worn.

The run profile is `roguelike_profile.txt` in the user folder (`medals=`, `earned=`, `unlocks=` the keys bought),
never a story save.

Each run that ends is added to `roguelike_history.txt` in the user folder, a line each:
`2|<day>|<seed>|<difficulty>|<floors>|<floor reached>|<won/lost/left>|<ms>|<level>|<cause tag>|<cause>|<picks>`.

## Seed codes and the daily run

Modes > Runs > **Roguelike: seeds and online** (and the Start menu's Modes tab, the same rows):

- **This run's code** (`ABC-DEF`): the seed, difficulty and floors of the run the settings make (a seed other than
  0), with **Copy the code**. **Use this code** (typed on the page, or on the Start menu's own letter grid by
  controller or touch) and **Paste a code** set the three settings from a friend's code; a mistyped code is refused
  (it carries a check). Six letters of `0-9A-Z` without I, L, O and U (an O read as 0, an I or L as 1).
- **Start today's run**: the same run for everyone that day (UTC): the day's seed, Normal, 10 floors. Its board is
  Modes > Runs > **Leaderboards**, **Roguelike daily run**: **Restart and record a run** starts the game again from where you
  are and today's run in the field; when it ends, won or lost, the recording is saved with its score. The deepest
  floor ranks first, then the fastest. **Check and upload** plays it back and sends it only when it plays out the
  same, as every board's runs are checked. While recording (and in its playback), the picks are by controller or
  keyboard: the pointer isn't recorded in a replay. A run left early isn't for the board. A replay played back
  never touches the run kept to continue or the history.

## Online

The run plays over state sync ([STATE_SYNC.md](STATE_SYNC.md)), from the room the players are in:

- **Co-op (playing together).** The host's **Start a run** is everyone's: one run, the host's seed and settings.
  The guests' games go along onto every floor as they follow the host anywhere; each floor's battle is a shared
  battle (each guest's floor puts its own hidden stand-in there for the invitation, as the modes' maps do). Each
  guest's game shows the host's floor over the picture and its pick of one of three. The pick is Mario's player's
  (seat 1), the rule for every choice playing together: a controller already plays the host's controller 1, and a
  click or tap on the pick in a guest's game is sent to the host. With three or four players (online or on one
  computer) the picks take turns instead, one draft each in seat order ("3P picks this reward."): that player's
  controller, click or tap picks. A guest's own Start is refused ("The host starts
  the run: everyone comes along."); only the host leaves it. Each guest lends its pouch for the run (the host's
  progress it keeps is never touched) and has it back when the run ends.
- **Versus** and **Race** (the host's rows): every game starts the same run (the seed, difficulty and floors of the
  host's settings) and each player plays their own, side by side. Nobody follows anyone meanwhile (it's a party
  game: each floor is that player's own, no shared battles, no ghosts). Each game shows the others' floors, times
  and ends over the picture. In a race the first run won ends everyone else's. When every run is over, the room is
  the adventure together again.
- **Who can.** A run together needs every player's game to have the roguelike online: each game says so to the
  others now and then; the host's start is refused until everyone has ("Every player needs a game with the
  roguelike online."). An older game ignores the words (the protocol is the same), and can't load the run's
  floors, so it would never follow.
- **Join, leave, come back.** A guest that joins mid-run (or comes back after a drop) follows the run from the
  host's next word (every two seconds, with the run's pouch). A guest that leaves: the host plays on. The host gone:
  each guest keeps the run while it waits for the host (the room's two minutes), then has its own pouch back. A
  game over in a shared battle is everyone's (the room's rule), and ends the run. A guest's pouch that drifted from
  the host's word is put back and logged (`[roguenet] desync: ... healed`), as the room's own drift is.

How: `port/src/aurora/rogue_net_aurora.c`. Its words go through the host as one message type of the party modes'
range (`statesync_modes_pc.inc`'s `M_ROGUE`: origin, target, kind, payload): hello, a versus start, a run's state
(its floor, time, end, the draft's choices and cursor; a co-op host's with the run's pouch), Mario's player's pick.
The floor word every game sends (`modeFloor`) is 3000 + the floor for a run together and 4000 + 100 player + floor
for one's own, so a versus player's floor is never "the same room" as another's.

Tests: `TTYD_ROGUE_NET=<coop|versus|race>,<seed>,<floors>,<difficulty>` (the host, once linked, every player's
hello in, and free 700 frames), `TTYD_ROGUE_NET=daily` (today's run), `TTYD_ROGUE_CODE=<code>` (a code read and
written back, logged). Scenarios: `moderun_rogue_daily`, `mp_online_rogue_coop3` (a third player joining mid-run),
`mp_online_rogue_coop_drop2` (a guest offline mid-run and back), `mp_online_rogue_versus2`, `mp_online_rogue_race2`.

## How it works

`port/src/aurora/rogue_aurora.c` (the run), `rogue_draft_aurora.c` (pick one of three), `rogue_save_aurora.c` (the run
file and the history), `rogue_chapters_aurora.c` (the chapter areas), `port/include/port/rogue.h`, the page `port/settings/features/rogue.cpp`. The later pieces:
`rogue_meta_aurora.c` (the profile, the unlocks, revives, which floors are shops, events and PM64 floors),
`rogue_shop_aurora.c` (coins, the shop and event windows), `rogue_pm64_aurora.c` (Paper Mario 64 partners and floors),
`rogue_meta.h` (their hooks, a line each in the run and the draft), `port/include/port/rogue_meta.h` and the page
`port/settings/features/rogue_meta.cpp` (the unlocks, the two settings, the coins and revives over the picture).

### The run loop

1. **Start** (the page or the Start menu, done on the game's frame once the menu is closed and Mario is free): the
   file's pouch and Mario's partner out are kept; the run's pouch is put in (level 1, the difficulty's HP, FP and BP,
   every partner left, no badges, the plain gear by `portModeLendGear`); the floors are planned from the seed; the room
   and Mario's spot are kept to come back to.
2. **A floor** is one of the run's own maps (`portModsAddHostMap`, as the modes' maps are): the Pit's rooms `jon_g0`
   to `jon_g5` (the files of `jon_00` to `jon_05`, so the map change loads the Pit's REL and its battle table), and a
   map per boss in its area (`hei_g0` reads `hei_10`: the area's REL and battle table). The map's only script starts the
   floor's battle on a hidden stand-in NPC (`evt_npc_set_battle_info`, `evt_npc_battle_start`), as the other modes do.
3. **After the battle** (won): the field's controls are off and the draft shows over the room until a pick; then the
   run is saved and the next floor's map is loaded. Lost: the Game Over ends the run. Fled: the same floor again.
4. **The end**: the file's pouch and partner back, the history line written, the run file removed, Mario back in his
   room and spot.

### The data

- **The plan** (`RoguePlan`, from the seed by `PortSeedRand`, port/include/port/date_seed.h; never the game's rand):
  per floor its kind (battle, rest, boss), its map and its battle table entry.
- **Battle floors**: `btlsetup_jon_tbl`'s sets of five (entry `1 + 5s + k`: the Pit's floors `10s+1` to `10s+9`).
  The set by floor: Easy `(f-1)/4` up to 6, Normal `(f-1)/3` up to 8, Hard `(f-1)/3 + 1` up to 9.
- **Bosses** by tier (`f/10`, Hard one more, at most 4): 0 Blooper, Gold Fuzzy; 1 Hooktail, the Shadow Sirens;
  2 Magnus von Grapple, Macho Grubba, Doopliss; 3 Cortez, Smorg, Magnus 2.0; 4 Gloomtail, Bonetail.
- **The draft pools** (`rogue_draft_aurora.c`): items in three tiers (Mushrooms and Fire Flowers; Super Shrooms,
  Maple Syrup, Thunder Rage; Ultra Shrooms, Jammin' Jelly, Shooting Stars, Life Shrooms), badges by BP (1, up to 3,
  any; the cut and unused ones out), partners not yet in the party, upgrades (+5 HP, +5 FP, +3 BP, Super and Ultra
  boots and hammer, a partner's rank). The tier by depth: floors 1-7, 8-17, 18 on; the draw leans to the top tier
  reached.
- **The run state** (`RogueSave`): a version, the seed, the difficulty, floors, the floor, the picks taken, the time so
  far and the run's whole pouch.

### Chapter areas

`port/src/aurora/rogue_chapters_aurora.c`. A floor of kind `ROGUE_AREA` is one of a chapter's stretches, picked after the
rest of the plan with draws of its own (seed and floor), so the other floors are the same as without areas. Floors 5,
15 and 25 that would be battles become areas, from the stretches whose depth range holds the floor's Pit set. Areas
are planned before shops and events, which take only battle floors, so an area wins a floor both would want; the
shops' and events' draws stay their own (they choose among the battle floors left). An area is never a Paper Mario 64
floor: it keeps its chapter's enemies and music.

- **The rooms** are maps of the run's own (`hei_c0` reads `hei_05` ...), so the room's scripts, NPCs and setup-file
  enemies never run and no story flag is read or set: the ground only. The init script gives the room its ways
  (`BeroEntry` on the room's own hit objects: the way in back to the room before, by its way out, or this room again;
  every other way on to the next room, or from the last to the boss's map) and its music.
- **Walking rooms** are the Paper Tower's corridor rooms, each crossed with only its ground (no field ability). Their
  enemies are made as a setup file's are (`setupDataBase`): the tribe by model and first pose (`npcTribe`), the AI by
  its init script (`npc_ai_type_table`), the battle an entry of the area's own table, placed a third and two thirds of
  the way from the way in to the way out, on the ground below (an enemy with no ground there is left out). Defeated,
  they are gone for the visit; nothing is recorded.
- **Fight rooms** (rooms whose way across needs the story's objects: the Glitz Pit's arena, Riverside Station, the
  Creepy Steeple's hall): one of the room's battles (by the seed, floor and room) on a hidden stand-in once Mario is in
  and free; won, the next room; fled, the room again.
- **The battles** leave out enemies the plain boots and hammer can't hurt (Clefts, Moon Clefts, Iron Clefts, spiked
  fliers). The boss's room is the boss floor's map: `evt_rogue_floor` fights the area's boss there and the draft
  follows, as on a boss floor. A run continued from the file starts the area from its first room.
- **Online co-op**: a guest's game follows the host's room moves as on any floor; its room script finds the room by
  the map's name (each room's map is one stretch's own, so it needs no plan of its own), and gives the room the same
  ways and field enemies; in a fight room it only puts the hidden stand-in there, which the host's shared battle's
  invitation names.

### Hooks into the rest of Paper Cut

Kept to a few lines in shared files:

| File | What |
|---|---|
| `port/src/aurora/modes_aurora.c` | `portRogueInit()` at start; `portModeLending()` counts a run (pouch and map lent) |
| `port/src/aurora/mode_leave_aurora.c` | the run in Leave's list ("Leave the run") |
| `port/src/common/gameplus_pc.c` | no Retry on Game Over during a run (`portRogueNoRetry`, weak: 0 off Aurora) |
| `port/settings/settings_layout.cpp` | the rows' places in the Modes tab |
| `port/src/common/pm64_music_pc.c` | a run's Paper Mario 64 floor's songs (`portPm64MusicForced`, weak: -1 off Aurora) |

## What plugs in later

Each later piece adds to the files above, not to the shared ones:

- **Chapter areas (R3), shops, events, partners, the profile (R5, R6, R7)**: done (above).
- **Seeds, the daily run and its board, online runs (R9, R10)**: done (above).
- **PM64 floors (R12)**: done (above). Next: Paper Mario 64's bosses on a PM64 block's boss floor (the boss rush's
  `evt_pm64boss_battle`).
- **Achievements and stats (R11 later).** The history already keeps what is needed: runs, wins, best floor, causes of
  defeat, the picks.

## Tests

`TTYD_ROGUE_TEST=<seed>,<floors>,<difficulty>[,<max HP>]` starts a run 700 frames after the `TTYD_MAP` warp settles
(difficulty 0 Easy, 1 Normal, 2 Hard, 3 your own rules; max HP for a run meant to be lost). `TTYD_ROGUE_PICK=<n>`: the
draft takes its own pick after n frames (a partner first, then an upgrade, a badge, an item). `TTYD_ROGUE_EXIT=<n>`:
exit n frames after the run ends. `TTYD_ROGUE_AREA=<chapter 1-8>[,<which>]`: the run's first floor is that chapter's
area (its first, or its n-th from 0). Scenarios: `tests/port/testpass/moderun_rogue_win.json` (a seeded 5-floor run won)
`moderun_rogue_gameover.json` (a run lost on its first floor) and `moderun_rogue_area_ch1.json` to
`moderun_rogue_area_ch8.json` (a one-floor run that is one chapter's area: its rooms walked or fought across with
`tests/port/input/rogue_area_ch<n>.txt`, its enemies fought, its boss won).

The later pieces: `TTYD_ROGUE_FLOORS=<floor>:shop|event[:<event>]|pm64|battle,...` makes those floors so (battle: as planned; events: 0
fountain, 1 game of chance, 2 merchant, 3 Trouble, 4 cursed chest, 5 new friend, 6 dojo, 7 bargain bin);
`TTYD_ROGUE_MEDALS=<n>` sets the profile's medals and `TTYD_ROGUE_UNLOCK=<key>,...` buys those unlocks at start
(`coin_purse`, `start_badge`, `start_badge2`, `start_partner`, `revive`, `revive2`, `fourth_choice`, `new_events`);
`TTYD_ROGUE_PICK` also makes a shop buy what it can and leave, and an event take its first choice when it can;
`TTYD_ROGUE_PM64_PARTNER=1` makes every partner draw a Paper Mario one (with the ROM). `TTYD_ROGUE_PICK` also
takes the tour map's way (straight on) and `TTYD_ROGUE_ROUTE=<stops in order of liking: fight, tough, shop, inn, odd,
treasure>` steers it; `TTYD_ROGUE_ENCORE=<n>` makes the run's encore n, open or not. The tour's scenarios are
written by `tools/port/gen_rogue_tour_scenarios.py` (`lab_rogue_tour_*`: a run by each device, looks in each
language and at 4:3, 16:9 and 21:9). Scenarios:
`moderun_rogue_shop_events.json` (a shop and six events, coins, medals), `moderun_rogue_unlocks.json` (every start
unlock, four choices, the cursed chest, dojo and bargain bin), `moderun_rogue_revive.json` (a revive taken, then the
Game Over) and `moderun_rogue_pm64.json` (with the ROM: every floor Paper Mario 64's, a Paper Mario partner).
