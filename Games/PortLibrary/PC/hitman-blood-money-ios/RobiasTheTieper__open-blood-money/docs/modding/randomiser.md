# The Randomiser

`port/builtin_mods/randomiser` is a built-in gamemode with its own **RANDOMISER** entry on the launcher's main menu. It plays one of the eleven main missions (A Vintage Year to Amendment XXV) with new targets, kill conditions and complications, and optionally a random start, a random exit, a random loadout and shuffled items. It runs only in a game started from that entry: Play, Quick Play and Contracts are never randomised. Everything comes from a seed, and a short code such as `BM-M05-7F3A9C-N5` gives the same contract on every machine, so players can share and race it.

It follows the Hitman community's Roulette (a kill method and a disguise per target, plus complications), but it checks every rule it sets, and only asks for what the game can detect and the level can provide.

## Playing

Choose **RANDOMISER** on the launcher's main menu. Its page has the **Difficulty** (Easy, Normal, Hard, Extreme), **Seed (optional)**, **Customise**, and Quick Play's **START MISSION** bar, which it opens on (`P` or the pad's `Start` presses it too). Start begins a new contract on a random enabled mission, or, with a seed, that contract on its mission, with Quick Play's loadout and notoriety; under the bar, the mission a seed plays, CHECK THE SEED for one that does not read, or NO MISSIONS ENABLED. **Customise** opens a page with **OPTIONS** (**Random start**, **Random exit**, **Random loadout** and **Shuffled items**, all enabled by default, the **Target markers**, and the **Game difficulty**, Quick Play's), **MISSIONS**, which enables or disables each mission for Start's pick, and **COMPLICATIONS**, which enables or disables each complication for new contracts; its sidebar says what the page does. There is no window in the game: the mission opens black (held with `obm.mission.hold`, 47's controls locked, so his usual start never shows), a second in the contract comes in on a card that photographs each target (the camera visits them, out of sight behind the card), then the card lifts on 47 at his start and the contract starts. The Randomiser keeps running in that game until you quit to the launcher, so a mission started from the game's own menus in between is randomised too.

- The **dossier** (top right, under the compass; `Tab` / `RANDOMISER DOSSIER` folds it to a slim tab with the targets down and the clock) is the contract's case file: the targets, each with its photograph, outfit, live area and distance (with an arrow when on another floor) and its kill conditions as tags with the method's silhouette, stamped ELIMINATED or MISSED (and the photograph checked or crossed) as they fall; and the complications, with a draining bar and the time left for Against the clock, stamped FAILED with the reason when broken. Once every target is down it says to reach the exit. Its foot gives the key that folds it and the contract's code.
- With **Target markers** on, targets within 45 m are marked with their distance and an arrow when they are on another floor.
- Once every target is down, the exit is marked (with an edge guide when it is off-screen), and **LEAVE** (`E`) there ends the contract. Without **Random exit**, any of the mission's exits will do; with it, only the set exit, and the mission's other exits are refused.
- When the contract ends, completed or failed (a broken complication, a required condition missed, 47 dead), the game pauses on the contract's report: the outcome and the reason for a failure, each target's photograph with how they went (ELIMINATED, MISSED or AT LARGE) and their conditions, the complications kept or broken, and the time, rating, shots fired, witnesses, bodies found and innocents killed. `R` or the pad's `Y` then replays the same contract (the mission restarts, held black until its card lifts), and `Enter`, `Space` or the pad's `A` goes back to the launcher's Randomiser page. The game's own mission complete and mission failed never come.

Restarting the mission from the pause menu replays the same contract, even after it ends; a mission started again from the launcher gets a new one, unless **Seed** names it. A contract does not count as the mission completed in the campaign. Turn the mod off to play the missions as they are.

## Difficulty

| Difficulty | Targets | Kill conditions | Complications |
| --- | --- | --- | --- |
| Easy | 2 | none | none |
| Normal | 2 | none | 1 |
| Hard | 3 | one per target, a kill method or a disguise; required: missing one fails the contract | 1 |
| Extreme | 3 | two per target, a kill method and a disguise (only the method when the complications leave no way to get an outfit); required | 2 |

A complication is always required: breaking it fails the contract at once.

## What changes, and how it is checked

| Part | What the mod does | What the game reports |
| --- | --- | --- |
| Targets | Picks living people from the pause map's icons, spread over rooms, 8 m apart and in different outfits where possible; the story's targets step back to ordinary people | `actor_killed` |
| Kill method | Fiber wire, poison, accident, any firearm, pistol, headshot, melee or explosive, plus shotgun, submachine gun, assault rifle and sniper rifle when the level already has one | `actor_killed`'s `cause` and `headshot` |
| Disguise | 47's suit, or an outfit someone other than the target wears | `actor_killed`'s `disguise` |
| Complications | No pacifications, no witnesses, bodies stay hidden, camera shy (levels with cameras only), suit only, no alarms, silent hands, against the clock, Silent Assassin | The live rating statistics, `actor_killed`, `weapon_fired`, the actors' `sedated` flag |
| Random start | 47 starts in the outfit of someone in play, a couple of metres from them (a waiter in the kitchen, a guard at his post), away from the targets and the cameras: an outfit is picked first, so the many guards do not crowd out the rest, then one of its wearers. The change is instant, so his suit is not left anywhere: such a contract has no Suit only and no condition to kill in his suit, nor one to kill in the outfit he starts in. With no one to stand in for, one of the level's start spots in his suit | |
| Random exit | One set exit, away from where 47 starts | The LEAVE action at the exit |
| Random loadout | Replaces 47's weapons and tools with what the conditions need and one or two more (a detonator with a remote mine; no gun with Silent hands) | |
| Shuffled items | Shuffles where the loose weapons and tools lie (never keys, food, containers or the level's story items), and lays the tools the conditions need, and a few more, beside them | |

Contradictory rules are never paired: no gun kill with Silent hands, no outfit with Suit only, no Suit only or suit condition after a start in disguise, no Silent Assassin with No witnesses or Bodies stay hidden, no Camera shy on levels without cameras.

## Codes

`BM-<mission>-<seed>-<difficulty><switches>`: `BM-M05-7F3A9C-N5` is Normal (`E`, `N`, `H` or `X`) on A New Life with seed `7F3A9C`; the last digit, in hex, adds 1 for a random start, 2 for a random loadout, 4 for shuffled items and 8 for a random exit (`BM-M05-7F3A9C-XF` has all four). With complications disabled, a last part holds them in hex, a bit each in the order of `Rules.COMPLICATIONS` (1 No pacifications, 2 No witnesses, 4 Bodies stay hidden, 8 Camera shy, 10 Suit only, 20 No alarms, 40 Silent hands, 80 Against the clock, 100 Silent Assassin): `BM-M05-7F3A9C-H5-030` is Hard without Suit only and No alarms. A code keeps its own complications whatever the settings say. Each part of a contract draws from its own random stream (`scripts/rng.lua`), so a code gives the same contract on every machine. `tools/port/tests/randomiser_test.lua` checks that codes round-trip and that contracts keep these rules on every level.

## Level data

`scripts/levels.lua` holds the curated part of each mission: its title, the base of the time limit, names for its exits and start rooms (such as *Seaplane Hangar* or *Underground Parking Garage*), people never to pick (`exclude`: those in a vehicle, a locked cell or a moving float) and story items the shuffle leaves alone (`protect`). `scripts/levels_generated.lua` holds 47's start, the map's exits and the start spots.

The Randomiser tab of the F10 or Shift+F1 overlay makes that data:

1. **DUMP LEVEL** stores the scene's people, items, item templates, outfits and map icons.
2. **CHECK SPOTS** dumps the level too, then teleports 47 (in god mode and invisible) to the map's exits and to up to 24 spread-out places where people stand, and stores which of those are not trespassing in his suit.
3. **RECORD SPOT** adds where 47 stands.

They write to `mod_saves/openblood.randomiser/` in the user directory, and `tools/port/randomiser_levels.py <that folder>` writes `port/builtin_mods/contracts/scripts/levels_generated.lua` from them.

## Testing

Start directly into the Randomiser with `--mission 1 --gamemode openblood.randomiser` (`OPENBLOOD_GAMEMODE` does the same), as its main-menu entry does; `OPENBLOOD_LAUNCHER_PLAY=randomiser` presses the page's START MISSION, so a scripted run tests the mission pick; `OPENBLOOD_LAUNCHER_SCREEN=randomiser` opens its page in a launcher capture, and `OPENBLOOD_LAUNCHER_TAB=customise` with it its Customise page. With `OPENBLOOD_HUD_PREVIEW=1` (the port's switch for test captures) 47 leaves when he stands at the exit, so a scripted run can play a contract from start to end. The **Seed** setting picks a fixed contract (`--set mods.configs.openblood.randomiser.seed=BM-M01-00ABCD-NF`).

A scripted run sees the report, then can end it with `obm.gamemode.quit_to_launcher()` from the debug server, or replay it as Replay does with `obm.mission.hold()` and `obm.mission.restart()` (the report's keys are read from the keyboard and pad, which the input script does not press).
