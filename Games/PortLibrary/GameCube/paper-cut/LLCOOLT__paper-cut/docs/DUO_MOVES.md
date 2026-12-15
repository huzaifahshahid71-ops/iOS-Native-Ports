# Duo moves

Team attacks for Mario and the partner: both their moves of the turn spent on one attack, each with its own action command, both at once. Built from the game's own animations: one for every partner from the start, a second at Ultra rank.

The setting is Multiplayer → Brothers and teams → **Duo moves**: **Off** (the default), **Co-op and versus** (with a second player in co-op, online and in versus fights) or **Always** (in one-player games too). Online, the host's setting is the game's, as for every setting that changes play.

## How they play (0.6.0)

Each move plays the way the Bros. Attacks do ([BROTHERS.md](BROTHERS.md#bros-attacks)): no meter and no command bar. The press lives in the action. A cue pops up over Mario or the partner as their moment comes (one player: {A} for Mario, {B} for the partner; two players: each their own {A}), and each press drives the next bit of choreography. One launches or carries the other, and the next takes off as the last lands. Every hit has a squash and a hit-stop, ratings climb from Nice to Excellent, a run that's all good gets a punch-in, and both finish with a shared victory hop. Each partner moves in their own way: Koops' shell, Yoshi's flutter, Flurrie's wind, Vivian's shadow and fire, Bobbery's fuse and blast, Ms. Mowz's slap. The damage and FP are what they were: the hero's hit and the partner's hit, each from its own press. Online, each beat is judged on its own player's screen (Mario's player for his cues, the partner's for theirs) and sent, and the other games wait for it. The "Command" columns below say what each move was before.

## Where they are

| The move's Mario half | Listed |
|---|---|
| A stomp | at the end of Mario's Jump list |
| A hammer swing | at the end of Mario's Hammer list |
| Either | at the end of the partner's own moves |

Whoever picks it, the other's move this turn goes with it: a duo move is greyed out when the other has already moved this turn or can't (asleep, stopped, frozen, knocked out; Mario veiled, the partner flipped over, a command blocked). Its FP come from the shared pool, as every move's. When Mario has only his plain Jump or Hammer, the list opens anyway so the duo moves can be picked.

## The moves

| Partner | Move | FP | Mario | The partner | Command |
|---|---|---|---|---|---|
| Goombella | Twin Bonk | 3 | stomps | headbonks a beat later | timed |
| Koops | Shell Stomp | 3 | stomps | his shell slams in at the same moment | timed |
| Yoshi | Flutter Drop | 3 | stomps | ground-pounds a beat first | timed |
| Flurrie | Cloud Crush | 4 | stomps | body-slams | mash |
| Vivian | Shade Smash | 3 | hammers | Shade Fist a beat later; a good one can burn | timed |
| Bobbery | Blast Bounce | 4 | stomps | blows up (an explosion) | mash |
| Ms. Mowz | Slap Smash | 3 | hammers | slaps a beat first | timed |

Once a partner is **Ultra rank**, a second, stronger move joins its first:

| Partner | Move | FP | Mario | The partner | Command | A good command can |
|---|---|---|---|---|---|---|
| Goombella | Bonk Barrage | 6 | stomps | headbonks | mash | leave it dizzy |
| Koops | Shell Quake | 6 | hammers | his shell slams in at once | timed | leave it dizzy |
| Yoshi | Yoshi Rush | 6 | stomps | ground-pounds | mash | |
| Flurrie | Gale Crush | 6 | stomps | body-slams a beat later | timed | put it to sleep |
| Vivian | Inferno Smash | 6 | hammers | Shade Fist | mash | burn it |
| Bobbery | Mega Blast | 7 | stomps | blows up at the same moment | timed | |
| Ms. Mowz | Dizzy Smash | 6 | hammers | slaps a beat first | timed | leave it dizzy |

### A job each (the setting Duo moves with a job each)

With **Duo moves with a job each** on, every partner's pair of duo moves gets a role in the battle, said in its help. Same moves, same commands, same players; the job is added to the hits:

| Partner | Base move | Ultra move |
|---|---|---|
| Goombella | finds the weak spot: her bonk pierces Defense | pierces Defense, can daze |
| Koops | cracks armour: Defense -1 for two turns; the shell is safe from front spikes | flips shells, Defense -1 |
| Yoshi | never misses (Dodgy, veils, luck), reaches fliers | never misses, Attack -1 for two turns |
| Flurrie | knocks winged enemies to the ground | knocks them down, can put them to sleep |
| Vivian | fire, for icy enemies; burns | fire that can't be guarded; burns |
| Bobbery | flips shells and what a bomb flips; safe from fiery and explosive counters | the same, and pierces Defense |
| Ms. Mowz | a good command is a Stylish: the crowd's Star Power | Star Power, can leave it dizzy |

Each half's command is also judged in the [action-command dojo](DOJO.md) as **Team attacks**.

Brothers mode's Luigi has the brothers' own team moves, the Bros. list ([BROTHERS.md](BROTHERS.md#bros-attacks)). In a versus fight Luigi's side has the partner moves with Luigi as the hero.

Each hit's power comes from Mario's boots or hammer and the partner's rank, plus 1 for a good command and 1 more for one right on time; the partner's hit gets 1 more when both commands were good. Badges count as for the hero's or partner's own moves (Power Plus, Charge, Jumpman and Hammerman, and the rest).

## The command

Two bars come up low on the screen, Mario's on top and the partner's below, each with its button.

- **Timed**: a mark runs along each bar to a line; press as it reaches the line, which is the moment that one lands its hit. The green zone is the window, and a press right on the line counts as perfect. Pressing well before the window is a miss.
- **Mash**: both mash for a moment and the bars fill; past the white tick is good, full is perfect. Then both attack.

Who presses what:

- **Two players** (co-op with a second controller, or online): player 1 plays Mario's bar and player 2 the partner's, both on A. Online each half is judged on its own player's screen; neither hits until both are judged, and they land in the same order on every game, so the hits and the enemy's HP are the same everywhere however slow the connection.
- **One player** (Always without a second player, and each side of a versus fight): A for Mario and B for the partner, as in the Mario & Luigi games.

Accessibility → Action commands → **Action commands: attacks** counts here too: **Wider windows** doubles the windows and lowers the mashing's marks, **Automatic** plays both perfectly. The Simplifier badge widens the window of the one wearing it, and an Auto Command badge ([DIRECTORS_CUT.md](DIRECTORS_CUT.md)) plays its wearer's half. Accessibility → Mashing and speed → **Hold instead of mashing** works for the mashing.

**Faster action commands** (Accessibility → Action commands → inside Action commands: attacks, off by default) brings back the quick timings of 0.6.0 for Bros. Attacks, team attacks and the Paper Mario 64 partners' moves: less time to see each press coming and tighter windows. Off, each beat gives a fair warning before it, made for people's reaction time.
