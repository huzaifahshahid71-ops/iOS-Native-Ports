# BBESTATE: a large bloodbath map

`BBESTATE.MAP` goes in the game folder (Android: `NotBlood` in the main storage). Pick it under
MULTIPLAYER → USER MAP (or `< USER MAP >` for single player).

About 47,600 x 37,900 map units, 504 sectors, 33 doors, 15 lifts, 3 secrets, 8 bloodbath starts, no enemies.

- **Great Garden** (centre, open sky): a stepped dais with an obelisk, low hedges and flower beds,
  four small houses (a door and three jump-through windows each), two towers with lifts up to a
  crenellated top.
- **Manor** (north): a great hall with 3 lifts up to a gallery, stairs in both wings, and a long
  balcony plus two ledges 1280 above the garden, for high-ground camping.
- **West**: a long cloister corridor, a chapel with an altar and two side galleries (4 lifts), catacombs,
  an ossuary and an outer corridor.
- **East**: a courtyard with a 2048-high watchtower, two barracks houses and a raised terrace (stairs
  and a lift), a storehouse with crates you can jump onto, and roofless ruins.
- **South**: a graveyard with a sunken amphitheatre pit (stairs on two sides, 2 lifts out), two
  mausoleums, two bell towers with lifts, and rows of headstones.
- **Secrets**: behind the great hall's dais, behind the chapel altar and behind the terrace. They
  look like the wall around them; press Use on them.

Rebuild: `python3 gen_bbestate.py && node build_map.js` (the JSON opens in Blood Map Maker too),
`node walk_checks.js` (lifts, stairs, windows and doors in the map maker's walkthrough),
`python3 render_top.py` (top view).
