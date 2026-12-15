# Freelancer for Open Blood Money

Playable prototype

Start broke. Pick a syndicate, choose which job to take first and spend the proceeds on later jobs. **The location you leave until last becomes the showdown.** All planning, shopping and debriefing happens in the launcher. Only missions load a level.

## A seven-mission run

Offer two syndicates at a time. Show their locations and the kinds of work they pay extra for. One might favour staying in your suit and avoiding witnesses. The other pays for speed and avoiding alarms. Pick one and its board is fixed.

The first syndicate has three locations. Beat its leader and choose between two tougher syndicates with four locations each. Draw from the [eleven main missions](builtin_mods/contracts/scripts/levels.lua) without repeating a map during a run. Cash and equipment carry into the second board. Beat the second leader to win.

## Your first decision

The board shows your balance, equipment and every remaining offer. You can compare jobs and change your loadout until you press **Deploy**.

| Location | Targets | Base pay | Optional bonus | Exits |
| --- | ---: | ---: | --- | ---: |
| A New Life | 1 | $10,000 | $5,000 for no witnesses | 2 |
| Curtains Down | 1 | $10,000 | $8,000 for suit only | 1 |
| A Vintage Year | 2 | $15,000 | $5,000 for no alarms | 2 |

Take A New Life first and earn the full $15,000. You can buy a reusable improved lockpick for $10,000 to help with Suit Only at the opera, or spend $15,000 for a second equipment slot for the rest of the run. Miss the bonus and you can still afford the lockpick.

Alternatively, take the vineyard first to guarantee the slot upgrade if you extract. That leaves you a choice of two showdown maps. Saving the opera means giving up its $8,000 bonus and facing the leader on a map with one exit.

## Between jobs

- **Report.** Pay on extraction. Breaking a bonus crosses it off the dossier and leaves the base pay intact. Show earnings, lost gear and the new balance.
- **Shop.** The lockpick and slot upgrade stay in stock. Insurance costs $7,500 and protects the next loadout once. Rotate two other offers after each job. Before a showdown, $5,000 buys a one-time update on the leader's whereabouts.
- **Loadout.** Start with one slot. Keep reusable items you bring back. Items left in reserve stay safe during missions. Syringes retain their remaining doses. The briefing flags equipment unavailable at that location. You can always deploy for free.
- **Side jobs.** A marked courier carries a $4,000 envelope. Hold the exit binding nearby and extract to collect it. Other offers add a rush payment or agency rebate. Toggle the prestige objective in the briefing for $12,000 if you extract within four minutes.

## Stakes

A failed ordinary job pays nothing. Lose carried gear and half your cash, cross off that location and put the rest of the board on alert. Alerted jobs have one designated exit and no HUD target markers. The second board starts with one alerted location. Show the risk before deployment. **Fail an alerted job or any showdown and the run ends.**

On a showdown, the regular offer becomes a $25,000 leader contract. Three suspects share the same map icon. Match the dossier photo and last known area to the right person. Watch for the recurring gesture in the dossier. A suspect may yawn, cough, check their watch or scratch their head. A wrong suspect costs $10,000 from the payout. If the photo or lineup fails, mark the leader and refund intel.

The first showdown finances the next board. The final report records total earnings, bonuses and maps cleared. Win or lose, keep the run history and reset cash, gear and upgrades.

## Running the mod

Select **Freelancer** or launch with `--launcher mode:openblood.freelancer`. All eleven main missions are in the pool. Use **Tab** for the dossier, **I** for purchased intel and **E** at a marked exit to collect payment. The improved lockpick halves the lockpicking time. If a level lacks an item you packed, the mod keeps it in reserve.

The [launcher script](builtin_mods/freelancer/scripts/launcher.lua) and [mission script](builtin_mods/freelancer/scripts/main.lua) share [campaign rules](builtin_mods/freelancer/scripts/run.lua) and three campaign slots in `mod_saves/openblood.freelancer.run/`. The first keeps the original `run.json`. Each slot keeps a backup. Leaving mid-job lets you resume from its start or abandon it. The launcher shows the last ten runs.

The [launcher API](../docs/modding/manifest.md#lua-launcher-pages) supplies menu rows and starts missions for any gamemode. Both mods import level data, generation, equipment, portraits and the dossier from the [contract library](builtin_mods/contracts/scripts) through `entry.library`. Run [the campaign tests](../tools/port/tests/freelancer_test.lua) with Lua 5.4 or 5.5 from the repository root.

## World of Assassination references

IOI describes [choosing the final location](https://ioi.dk/hitman/game-modes), [planning around gear and objectives](https://ioi.dk/hitman/blogs/freelancer-you-are-in-control), [base pay and suspect penalties](https://ioi.dk/hitman/blogs/2023/freelancer-from-ctt-to-launch) and [what survives a failed campaign](https://ioi.dk/hitman/blogs/2023/freelancer-difficulty-and-the-persistency-rules-of-freelancer-tools). The shorter campaign, dollar prices and full reset are proposals for this port.
